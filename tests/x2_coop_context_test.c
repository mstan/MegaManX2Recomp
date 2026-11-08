#include "x2_coop_context.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(x) do { if(!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x);exit(1); } } while(0)
static unsigned word(const uint8_t *p) {return p[0]|(unsigned)p[1]<<8;}
static int owned(unsigned a) {
  return (a>=X2_COOP_BODY && a<X2_COOP_AUX+X2_COOP_AUX_BYTES) ||
         (a>=X2_COOP_SHOTS && a<X2_COOP_SHOTS+X2_COOP_SHOT_BYTES) ||
         (a>=X2_COOP_ENERGY && a<X2_COOP_ENERGY+X2_COOP_ENERGY_BYTES) || a==0x1f1e || a==0x1f64;
}
int main(void) {
  static uint8_t ram[0x20000],original[0x20000],payload[8192],again[8192];
  X2CoopContext state;
  for (unsigned roster=0;roster<2;++roster) {
    for(unsigned i=0;i<sizeof(ram);++i) ram[i]=(uint8_t)(i*71+i/256);
    ram[0x1f64]=0x40;
    memcpy(original,ram,sizeof(ram));
    CHECK(!X2CoopContextInit(&state,ram,2));
    CHECK(X2CoopContextInit(&state,ram,roster));
    CHECK(X2CoopContextValid(&state));
    CHECK(!memcmp(ram,original,sizeof(ram)));
    CHECK(state.players[1].status==X2_COOP_ABSENT);
    CHECK(!X2CoopContextSelect(&state,ram,1));
    CHECK(!memcmp(ram,original,sizeof(ram)));
    /* A lifecycle owner has independently placed/enrolled the second body. */
    X2CoopPlayer *p=&state.players[1];
    memset(p->body,0x22,sizeof(p->body));memset(p->auxiliaries,0x33,sizeof(p->auxiliaries));
    memset(p->shots,0x44,sizeof(p->shots));memset(p->energy,0x15,sizeof(p->energy));
    p->status=X2_COOP_ALIVE;p->shot_command=0xa5;p->weapon_lock=3;p->projectile_mask=0x40;
    CHECK(X2CoopContextSelect(&state,ram,1));
    CHECK(state.current==1 && ram[X2_COOP_BODY]==0x22 && ram[X2_COOP_SHOTS]==0x44);
    CHECK(ram[0x1f1e]==0xa5);
    CHECK(ram[0x1f64]==0x40);
    for(unsigned i=0;i<sizeof(ram);++i) if(!owned(i)) CHECK(ram[i]==original[i]);
    for(unsigned i=0;i<16;++i)
      CHECK(ram[X2_COOP_ENERGY+i]==(0x15|((i&1)?original[X2_COOP_ENERGY+i]&192:0)));
    ram[X2_COOP_BODY+0x27]=17;ram[X2_COOP_SHOTS+9]=77;
    /* The same native slot bit may be live in both private pools. Retiring
     * P2's slot must preserve P1's allocation and survive canonical state. */
    ram[0x1f64]&=(uint8_t)~0x40;
    /* Acquisition while P2 is projected must not disappear when P1 returns. */
    ram[X2_COOP_ENERGY+1]|=128;
    CHECK(X2CoopContextSelect(&state,ram,0));
    CHECK(!memcmp(ram+X2_COOP_BODY,original+X2_COOP_BODY,X2_COOP_BODY_BYTES));
    CHECK(ram[0x1f1e]==original[0x1f1e]);
    CHECK(ram[0x1f64]==0x40 && state.players[1].projectile_mask==0);
    CHECK(ram[X2_COOP_ENERGY+1]&128);
    CHECK(X2CoopContextSelect(&state,ram,1));
    CHECK(ram[X2_COOP_BODY+0x27]==17 && ram[X2_COOP_SHOTS+9]==77);
    CHECK(ram[0x1f64]==0);
    CHECK(state.players[0].character==roster && state.players[1].character==(roster^1));
    X2CoopContextCapture(&state,ram);
    size_t size=X2CoopContextSave(&state,payload,sizeof(payload));
    CHECK(size==X2CoopContextSize());
    X2CoopContext restored={0};
    CHECK(X2CoopContextLoad(&restored,payload,size));
    CHECK(restored.players[0].projectile_mask==0x40 && restored.players[1].projectile_mask==0);
    CHECK(X2CoopContextSave(&restored,again,sizeof(again))==size);
    CHECK(!memcmp(payload,again,size));
    /* Active beams retain subpixel flight and phase through current-build
     * snapshots; malformed transport must reject transactionally. */
    for(unsigned phase=1;phase<=5;++phase) {
      X2CoopContext beam=restored,loaded;
      beam.players[1].transport=(X2CoopTransport){.phase=(uint8_t)phase,
        .tick=phase==1 || phase==5?3:0,.y=phase==2 || phase==4?-217:0,.fraction=phase==2?90:0};
      CHECK(X2CoopContextSave(&beam,again,sizeof(again))==size);
      CHECK(X2CoopContextLoad(&loaded,again,size));
      CHECK(loaded.players[1].transport.y==beam.players[1].transport.y && loaded.players[1].transport.phase==phase &&
          loaded.players[1].transport.tick==beam.players[1].transport.tick && loaded.players[1].transport.fraction==(phase==2?90:0));
      for(unsigned field=0;field<5;++field) {
        size_t at=size-5+field;uint8_t old=again[at];again[at]=field==1?128:255;
        /* FF is a legal negative Y byte and legal flight fraction. */
        if(field==1 || field==2 || field==3 || (field==4 && phase!=2)) {
          X2CoopContext prior=loaded;
          CHECK(!X2CoopContextLoad(&loaded,again,size));
          CHECK(!memcmp(&loaded,&prior,sizeof(loaded)));
        }
        again[at]=old;
      }
      beam.players[1].status=X2_COOP_FALLEN;CHECK(!X2CoopContextValid(&beam));
      beam.players[1].status=X2_COOP_ABSENT;
      CHECK(X2CoopContextValid(&beam)==(phase<=2));
      if(phase<=2) {
        CHECK(X2CoopContextSave(&beam,again,sizeof(again))==size && X2CoopContextLoad(&loaded,again,size));
        CHECK(loaded.players[1].status==X2_COOP_ABSENT && loaded.players[1].transport.phase==phase);
      }
    }
    X2CoopContext before=restored;
    CHECK(!X2CoopContextLoad(&restored,payload,size-1));
    CHECK(!X2CoopContextLoad(&restored,payload,size+1));
    for(unsigned i=0;i<8;++i) {
      uint8_t old=payload[i];payload[i]=255;
      CHECK(!X2CoopContextLoad(&restored,payload,size));payload[i]=old;
      CHECK(!memcmp(&restored,&before,sizeof(restored)));
    }
    restored.players[0].input=4096;
    CHECK(!X2CoopContextValid(&restored));
    CHECK(!X2CoopContextSave(&restored,again,sizeof(again)));
    restored=before;CHECK(X2CoopContextSelect(&restored,ram,0));
    restored.players[1].status=X2_COOP_FALLEN;
    CHECK(!X2CoopContextSelect(&restored,ram,1));
    CHECK(!X2CoopContextSelectFallen(&restored,ram,0));
    CHECK(X2CoopContextSelectFallen(&restored,ram,1));
    CHECK(restored.players[1].status==X2_COOP_FALLEN && ram[X2_COOP_BODY+0x27]==17);
    CHECK(X2CoopContextSelect(&restored,ram,0));
    restored.players[1].status=X2_COOP_ABSENT;
    CHECK(!X2CoopContextSelectFallen(&restored,ram,1));
  }
  /* Fixed physical expectations are independent of the mapper's conversion. */
  const uint8_t masks[6]={0x40,0x80,0x20,8,4,0x10};
  const uint16_t expected[12]={0x8000,0x4000,0,0,0x0800,0x0400,
                              0x0200,0x0100,0x0080,0x1000,0x0020,0x0010};
  for(unsigned pad=0;pad<4096;++pad) {
    unsigned actions=0;
    for(unsigned bit=0;bit<12;++bit) if(pad&(1u<<bit)) actions|=expected[bit];
    CHECK(X2CoopActions((uint16_t)pad,masks)==actions);
  }
  uint8_t compound[6]={0};compound[0]=0xc0;
  CHECK(!X2CoopActions(1,compound) && !X2CoopActions(2,compound));
  CHECK(X2CoopActions(3,compound)==0x4000);
  CHECK(X2CoopActions(4095,(const uint8_t[6]){0,0,0,0,0,0})==0x0f00);
  uint8_t body[X2_COOP_BODY_BYTES]={0};
  X2CoopApplyActions(body,0x8100,0x0100);
  CHECK(word(body+0x36)==0x8100 && word(body+0x38)==0x0100 && word(body+0x3a)==0x8000);
  X2CoopApplyActions(body,0x0100,0x8100);
  CHECK(word(body+0x3a)==0);
  puts("X2 contexts: both rosters, ownership isolation, shared unlocks, transactional state and 4096 input combinations passed");
  return 0;
}
