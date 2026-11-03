#include "x2_coop_controller.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if(!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x);exit(1); } } while(0)
int main(void) {
  static uint8_t ram[0x20000];
  for(unsigned roster=0;roster<2;++roster)for(unsigned primary=0;primary<2;++primary) {
    unsigned secondary=primary^1;
    memset(ram,0,sizeof(ram));
    X2CoopContext s;
    CHECK(X2CoopContextInit(&s,ram,roster));
    s.players[1].status=X2_COOP_ALIVE;
    CHECK(X2CoopContextSelect(&s,ram,primary));s.anchor=(uint8_t)primary;
    s.players[secondary].input=1; /* B -> configured jump */
    ram[0xffc1]=0x80;
    s.players[secondary].body[5]=80;s.players[secondary].body[8]=100;
    s.players[secondary].body[0x22]=3;s.players[secondary].body[0x24]=4;
    ram[0x1f2b]=(uint8_t)roster;
    X2CoopController p={0};
    CpuState c={0};c.D=X2_COOP_BODY;c.S=0x01f0;c.P=0x30;c.A=5;c.X=6;c.Y=7;
    c.PB=roster?0x88:8;
    cpu_p_to_mirrors(&c);c.master_cycles=100;c.cycles=20;
    CHECK(!X2CoopControllerBoundary(&p,&s,&c,ram,0x889430,true));
    CHECK(p.pass==1 && c.S==0x1f0);
    /* Native first-player routine has returned, using its own body/shots. */
    ram[X2_COOP_BODY+5]=40;ram[X2_COOP_BODY+0x27]=21;
    ram[X2_COOP_SHOTS]=1;ram[0x1f1e]=9;
    c.A=0x88;c.X=0x22;c.Y=0x33;c.master_cycles=200;c.cycles=30;
    CHECK(X2CoopControllerBoundary(&p,&s,&c,ram,0x8894c3,true)==((int)c.PB<<16|0x9430));
    CHECK(p.pass==2 && s.current==secondary && c.S==0x1f0);
    CHECK(c.A==5 && c.X==6 && c.Y==7 && c.master_cycles==200 && c.cycles==30);
    CHECK(ram[X2_COOP_BODY+5]==80 && ram[X2_COOP_BODY+0x22]==(roster?3:80));
    CHECK(ram[X2_COOP_BODY+0x24]==(roster?4:100) && !ram[0x1f1e] && !ram[X2_COOP_SHOTS]);
    CHECK(ram[X2_COOP_BODY+0x37]==0x80 && ram[X2_COOP_BODY+0x3b]==0x80);
    CHECK(!X2CoopControllerBoundary(&p,&s,&c,ram,0x089430,true));
    ram[X2_COOP_BODY+5]=84;ram[X2_COOP_BODY+0x27]=12;
    ram[X2_COOP_BODY+0x2c]=0x80;ram[X2_COOP_SHOTS]=2;ram[0x1f1e]=7;
    c.A=0xee;c.master_cycles=300;c.cycles=40;
    CHECK(!X2CoopControllerBoundary(&p,&s,&c,ram,0x0894c3,true));
    CHECK(!p.pass && s.current==primary && c.S==0x1f0 && c.A==0x88 && c.X==0x22 && c.Y==0x33);
    CHECK(c.master_cycles==300 && c.cycles==40);
    CHECK(ram[X2_COOP_BODY+5]==40 && ram[X2_COOP_BODY+0x27]==21 && ram[X2_COOP_SHOTS]==1 && ram[0x1f1e]==9);
    CHECK(s.players[secondary].body[5]==84 && s.players[secondary].body[0x27]==12 && !s.players[secondary].body[0x2c] && s.players[secondary].shots[0]==2);
    CHECK(!X2CoopControllerBoundary(&p,&s,&c,ram,0x089430,false));
    CHECK(!X2CoopControllerBoundary(&p,&s,&c,ram,0x0894c3,false));
    CHECK(!p.pass && s.current==primary && s.players[secondary].status==X2_COOP_ALIVE &&
          s.players[secondary].body[5]==84 && s.players[secondary].body[0x27]==12);
    /* A corpse keeps the full retail epilogue, not a live action mapper.
     * The primary may itself be the canonical final victim during retry. */
    for(unsigned wipe=0;wipe<2;++wipe) {
      s.players[primary].status=wipe?X2_COOP_FALLEN:X2_COOP_ALIVE;
      s.players[secondary].status=X2_COOP_FALLEN;
      s.players[secondary].previous_actions=0x1234;
      s.players[secondary].body[0x36]=0x78;s.players[secondary].body[0x37]=0x56;
      ram[0x1f63]=1; /* A shared recorded-input flag cannot revive the corpse. */
      CHECK(!X2CoopControllerBoundary(&p,&s,&c,ram,0x089430,X2_COOP_PARTNER_DEATH));
      CHECK(X2CoopControllerBoundary(&p,&s,&c,ram,0x0894c3,X2_COOP_PARTNER_DEATH)==((int)c.PB<<16|0x9430));
      CHECK(p.pass==3 && s.current==secondary && s.players[secondary].status==X2_COOP_FALLEN);
      CHECK(ram[X2_COOP_BODY+0x36]==0x78 && ram[X2_COOP_BODY+0x37]==0x56 && s.players[secondary].previous_actions==0x1234);
      CHECK(!X2CoopControllerBoundary(&p,&s,&c,ram,0x089430,X2_COOP_PARTNER_DEATH));
      CHECK(!X2CoopControllerBoundary(&p,&s,&c,ram,0x0894c3,X2_COOP_PARTNER_DEATH));
      CHECK(!p.pass && s.current==primary && s.players[primary].status==(wipe?X2_COOP_FALLEN:X2_COOP_ALIVE));
    }
    CHECK(X2CoopControllerBoundary(&p,&s,&c,ram,0x089430,X2_COOP_PARTNER_PARKED)==-1);
    s.players[primary].status=s.players[secondary].status=X2_COOP_ALIVE;ram[0x1f63]=0;
    /* A secondary collector freezes the ordinary primary without mapping
     * held controls or disturbing the balanced original return frame. */
    unsigned held=s.players[primary].previous_actions;
    uint8_t actions[6];memcpy(actions,ram+X2_COOP_BODY+0x36,6);
    CHECK(X2CoopControllerBoundary(&p,&s,&c,ram,0x089430,X2_COOP_PRIMARY_PAUSED)==((int)c.PB<<16|0x94c3));
    CHECK(p.pass==1 && s.current==primary && held==s.players[primary].previous_actions &&
          !memcmp(actions,ram+X2_COOP_BODY+0x36,6));
    CHECK(!X2CoopControllerBoundary(&p,&s,&c,ram,0x0894c3,X2_COOP_PRIMARY_PAUSED));
    CHECK(!p.pass && s.current==primary);
    /* Reject an unbalanced guest frame without hiding it by restoring S. */
    CHECK(!X2CoopControllerBoundary(&p,&s,&c,ram,0x089430,true));
    c.S--;
    CHECK(X2CoopControllerBoundary(&p,&s,&c,ram,0x0894c3,true)==-1);
    CHECK(c.S==0x1ef && p.pass==1);
  }
  puts("X2 native boundary adapter: both rosters, one stack frame, independent input/body/shots, return registers and monotonic clocks passed (component test)");
  return 0;
}
