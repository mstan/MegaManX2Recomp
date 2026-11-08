/* DMG-011 head-only subset: the loaded native enemy and original collision
 * routine decide contact. Position/protection prerequisites isolate geometry. */
static unsigned coop_head_seen;
static bool coop_head_active;
static bool coop_head_stock;
static unsigned coop_head_victim,coop_head_enemy,coop_head_calls,coop_head_only,coop_head_clear,coop_head_band;
static void coop_head_contact_observe(CpuState *cpu,uint32_t pc) {
  (void)pc;
  if(!coop_head_active || cpu->D!=coop_head_enemy || cpu->X!=X2_COOP_BODY)return;
  if(!coop_head_stock && coop_context.current!=coop_head_victim)return;
  unsigned eb=coop_word(g_ram+cpu->D+0x20),pb=coop_word(g_ram+X2_COOP_BODY+0x20);
  const uint8_t *rom=g_snes->cart->rom;
  check(eb>=0x8000 && pb>=0x8000,"actual head contact uses native ROM collision boxes");
  const uint8_t *e=rom+0x30000+(eb&32767),*p=rom+0x30000+(pb&32767);
  int ey=(int)coop_word(g_ram+cpu->D+8)+(g_ram[cpu->D+0x11]&128?-(int8_t)e[1]:(int8_t)e[1]);
  int py=(int)coop_word(g_ram+X2_COOP_BODY+8),bottom=ey+e[3],top=py+(int8_t)p[1]-p[3];
  ++coop_head_calls;
  coop_head_band+=bottom>=py-23 && bottom<py-15;
  coop_head_only+=bottom>=top && bottom<py-15;
  coop_head_clear+=bottom<top;
}
static void coop_head_contact_check(const void *ready,size_t n,unsigned enemy) {
  check(interp_bridge_add_pre_opcode_hook(0x08d865,coop_head_contact_observe),"actual native head-contact observation registers");
  for(unsigned seat=0;seat<2;++seat) {
    unsigned damage[3]={0},calls[3]={0},head[3]={0},clear[3]={0};
    for(unsigned lane=0;lane<3;++lane) {
      check(RtlLoadSnapshotFromMemory(ready,n),"head-contact lane restores one actual loaded enemy");
      uint8_t body[0x110];memcpy(body,coop_hurt_body(seat),sizeof(body));
      X2ZeroGeometry shape={0};
      if(lane<2) {
        check(X2CoopRuntimeDetach(),"head-contact reference uses the original native controller");
        check(X2ZeroGeometryInit(&shape,g_snes->cart->rom,g_snes->cart->romImageSize) && X2ZeroGeometrySelect(&shape,lane==1),"native reference selects independently verified X or X3 Zero geometry");
        memcpy(g_ram+X2_COOP_BODY,body,sizeof(body));X2CoopControllerSetRoutingEnabled(true);
      }
      uint8_t *b=lane<2?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      b[0x27]=(uint8_t)(128|g_ram[0x1fd1]);b[0x28]=0;
      unsigned hp=b[0x27]&127,lives=g_ram[0x1fb3],peer_hp=coop_hurt_body(seat^1)[0x27]&127;
      coop_head_stock=lane<2;coop_head_victim=seat;
      coop_head_enemy=enemy;coop_head_calls=coop_head_only=coop_head_clear=coop_head_band=0;coop_head_active=true;
      unsigned ticks=0;
      for(;ticks<32;++ticks) {
        check(g_ram[enemy] && g_ram[enemy+0x26] && !(g_ram[enemy+0x26]&128),"head contact retains its original damaging enemy");
        unsigned box=coop_word(g_ram+enemy+0x20);check(box>=0x8000,"head-contact source has a native box");
        const uint8_t *e=g_snes->cart->rom+0x30000+(box&32767);
        int ex=(int)coop_word(g_ram+enemy+5)+(g_ram[enemy+0x11]&64?-(int8_t)e[0]:(int8_t)e[0]);
        int ey=(int)coop_word(g_ram+enemy+8)+(g_ram[enemy+0x11]&128?-(int8_t)e[1]:(int8_t)e[1]);
        b=lane<2?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
        coop_place(b,(unsigned)ex,(unsigned)(ey+e[3]+19));memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;
        if(lane==2) {
          uint8_t *peer=coop_hurt_body(seat^1);coop_place(peer,(unsigned)(ex-96),(unsigned)ey);peer[0x28]=128;
        }
        frame(0);
        b=lane<2?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
        if((b[0x27]&127)<hp || coop_head_calls>=8)break;
      }
      coop_head_active=false;damage[lane]=hp-(b[0x27]&127);calls[lane]=coop_head_calls;head[lane]=coop_head_only;clear[lane]=coop_head_clear;
      printf("Native head-only contact: roster=%u seat=%u lane=%u ticks=%u source=%04x class=%02x box=%04x calls=%u band=%u head_only=%u clear=%u damage=%u action=%02x/%02x lives=%u/%u\n",coop_context.players[0].character,seat,lane,ticks,enemy,g_ram[enemy+10],coop_word(g_ram+enemy+0x20),calls[lane],coop_head_band,head[lane],clear[lane],damage[lane],b[2],b[3],g_ram[0x1fb3],lives);
      check(calls[lane] && coop_head_band==calls[lane] && g_ram[0x1fb3]==lives,"head-contact opportunities stay inside the native X/Zero extra-head band without team-life loss");
      if(lane<2) {
        check(X2ZeroGeometrySelect(&shape,false) && X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"head-contact reference restores ordinary co-op attachment");
      } else {
        check((coop_hurt_body(seat^1)[0x27]&127)==peer_hp && coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,"head-only contact leaves the separated teammate alive and unhurt");
        coop_combat_replay("actual head-only contact and native hurt retain canonical rollback");
      }
    }
    check(!damage[0] && clear[0] && damage[1] && head[1],"native positive Zero and negative X controls establish genuine extra-head-only contact");
    bool zero=coop_context.players[seat].character==X2_COOP_ZERO;
    check(damage[2]==damage[zero?1:0] && (zero?head[2]:clear[2]),"either co-op seat uses its own actual X or original Zero head geometry");
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"head-contact check restores its original stage");
  coop_head_seen|=1u<<coop_context.players[0].character;
}
