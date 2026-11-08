/* OBJ-006: original small-pool items own their boarding and carry results.
 * Item17's bounded case covers its native mode0/2 horizontal approach, whose
 * E13B support/carry precedes the separate parent-controlled mode2 path.
 * Only descriptor, initial approach, inventory and protection are prepared. */
static unsigned coop_lift_slot,coop_lift_contacts,coop_lift_updates;
static unsigned coop_lift_seen,coop_lift_bad;
static void coop_lift_observe(CpuState *cpu,uint32_t pc) {
  if(!coop_lift_slot || cpu->D!=coop_lift_slot)return;
  if((pc&65535)==0xcfb0)++coop_lift_updates;
  else coop_lift_contacts|=1u<<(X2CoopRuntimeAttached()?coop_context.current:0);
}
static void coop_lift_check(void) {
  const char *selection=getenv("MMX2_LIFT_ITEM");unsigned kind=selection?(unsigned)strtoul(selection,NULL,16):0x12;
  check(kind==0x12 || kind==0x17,"custom lift selects only existing native item12 or17");
  if(kind==0x17) {
    const uint8_t *r=g_snes->cart->rom+2u*32768u;
    check(coop_word(r+(0xe0eb&32767))==0xe0f1 && coop_word(r+(0xe0ed&32767))==0xe175 &&
        coop_word(r+(0xe0ef&32767))==0xe247 && coop_word(r+(0xe0f8&32767))==0xe13b &&
        r[0xe13f&32767]==0x22 && coop_word(r+(0xe140&32767))==0xcc7f && r[0xe142&32767]==8 &&
        r[0xe151&32767]==0x22 && coop_word(r+(0xe152&32767))==0xcd2e && r[0xe154&32767]==8,
        "original item17 dispatch explicitly supports and carries during initial approach; parent-controlled live state is a distinct entry");
  }
  check(interp_bridge_add_pre_opcode_hook(0x00cfb0,coop_lift_observe) &&
      interp_bridge_add_pre_opcode_hook(0x08cce7,coop_lift_observe),
      "custom lift observes existing completed-item and genuine top-contact boundaries");
  check(interp_bridge_add_pre_opcode_hook(0x00ce73,coop_item_update_observe),
      "custom lift observes one original shared world update");
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap);
  check(source!=NULL,"custom lift source allocates");
  size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"custom lift saves actual loaded gameplay");
  unsigned original_motion[2]={0},original_contacts[2]={0},original_carried[2]={0};
  for(unsigned lane=0;lane<6;++lane) {
    bool stock=lane<2;unsigned mask=stock?1:lane-2;
    check(RtlLoadSnapshotFromMemory(source,n),"custom lift restores identical native scene for each control");
    X2ZeroGeometry shape={0};
    if(stock) {
      unsigned seat=coop_context.players[0].character==(lane?X2_COOP_ZERO:X2_COOP_X)?0:1;
      check(X2CoopContextSelect(&coop_context,g_ram,seat),"custom lift original reference selects its actual character");
      coop_context.anchor=(uint8_t)seat;
      check(X2CoopRuntimeDetach(),"custom lift reference runs original single-player controller");
      check(X2ZeroGeometryInit(&shape,g_snes->cart->rom,g_snes->cart->romImageSize) &&
          X2ZeroGeometrySelect(&shape,lane==1),"custom lift original reference uses X or imported Zero geometry");
      X2CoopControllerSetRoutingEnabled(true);
    }
    unsigned d=0;for(unsigned slot=0x1518;slot<0x1818;slot+=48)if(!g_ram[slot]) {d=slot;break;}
    check(d,"custom lift has a free native small-item descriptor");
    memset(g_ram+d,0,48);g_ram[d]=1;g_ram[d+10]=(uint8_t)kind;coop_place(g_ram+d,160,892);
    for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
      uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      coop_place(b,64,943);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
      memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x27]=(uint8_t)(128|(seat?9:5));b[0x28]=128;
    }
    coop_lift_slot=d;coop_lift_contacts=coop_lift_updates=0;
    coop_charged_native_frame(0,8);
    printf("Native lift init: item=%02x roster=%u lane=%u slot=%04x live=%u mode=%u/%u xy=%u,%u box=%04x graphics=%02x/%02x\n",
        kind,coop_context.players[0].character,lane,d,g_ram[d],g_ram[d+1],g_ram[d+2],coop_word(g_ram+d+5),coop_word(g_ram+d+8),coop_word(g_ram+d+0x20),g_ram[d+0x18],g_ram[d+0x11]);fflush(stdout);
    if(kind==0x17) {
      check(g_ram[d] && !g_ram[d+1] && g_ram[d+2]==2 && coop_word(g_ram+d+8)==892 &&
          coop_word(g_ram+d+0x20)==0xe714 && coop_word(g_ram+d+0x26)==892 && coop_word(g_ram+d+0x1a)==0xff00,
          "original02:E0FA supplies item17 approach phase, rectangle, saved height and horizontal speed");
      printf("Native item17 source: box=06:E714 targetX=%u sourceX=%u cache=%02x/%02x; initial approach only, parent-controlled mode2 remains separate\n",
          coop_word(g_snes->cart->rom+6u*32768u+(0xe71e&32767)),coop_word(g_ram+d+5),g_ram[0x18293],g_ram[0x18393]);
    } else check(g_ram[d] && g_ram[d+1]==2 && coop_word(g_ram+d+8)==980 &&
        coop_word(g_ram+d+0x20)==0xe6ba,"original custom lift constructor supplies native position and collision rectangle");
    unsigned cache=kind==0x17?0x93:0x58;
    check(g_ram[0x18200+cache]!=0xff && g_ram[0x18300+cache]!=0xff,
        "custom lift original graphics caches are actually loaded in the selected scene");
    for(unsigned seat=0;seat<(stock?1u:2u);++seat)if(mask&(1u<<seat)) {
      uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      coop_place(b,160+(seat?4:0),871);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
      memset(b+0x1a,0,4);b[4]=b[7]=0;
    }
    unsigned lives=g_ram[0x1fb3],motion=0,contacts=0,carried[2]={0},first=~0u;
    uint8_t reserves[2][X2_COOP_ENERGY_BYTES];
    if(!stock) {X2CoopContextCapture(&coop_context,g_ram);for(unsigned p=0;p<2;++p)memcpy(reserves[p],coop_context.players[p].energy,X2_COOP_ENERGY_BYTES);}
    for(unsigned tick=0;tick<(kind==0x17?8u:40u) && (kind==0x17 || motion<4);++tick) {
      unsigned old=coop_word(g_ram+d+8),old_x=coop_word(g_ram+d+5),bx[2]={0},by[2]={0},updates=coop_lift_updates;
      for(unsigned seat=0;seat<(stock?1u:2u);++seat) {uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);bx[seat]=coop_word(b+5);by[seat]=coop_word(b+8);b[0x28]=128;}
      coop_lift_contacts=0;coop_charged_native_frame(0,8);
      int dx=(int)coop_word(g_ram+d+5)-(int)old_x,dy=(int)coop_word(g_ram+d+8)-(int)old;
      bool moving=dy || (kind==0x17 && dx);contacts|=coop_lift_contacts;
      check(coop_lift_updates==updates+1 && g_ram[d],"custom lift updates once and remains natively active");
      if(kind==0x17)check(!g_ram[d+1] && g_ram[d+2]==2,"bounded item17 remains in its genuine native initial approach without supplying parent or phase state");
      if(moving) {if(first==~0u)first=tick;++motion;}
      for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
        const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
        int delta=(int)coop_word(b+8)-(int)by[seat];
        if(moving && (mask&(1u<<seat)) && delta==dy &&
            (kind!=0x17 || (int)coop_word(b+5)-(int)bx[seat]==dx))++carried[seat];
        if(!stock && !(mask&(1u<<seat)) && (coop_word(b+5)!=64 || coop_word(b+8)!=943))coop_lift_bad|=1u<<coop_context.players[0].character;
      }
      if(tick<3 || moving)printf("Native lift frame: item=%02x roster=%u lane=%u tick=%u phase=%u actor_xy=%u,%u delta=%d,%d bodies=%u/%u contacts=%u carried=%u/%u\n",kind,coop_context.players[0].character,lane,tick,g_ram[d+2],coop_word(g_ram+d+5),coop_word(g_ram+d+8),dx,dy,coop_word(g_ram+X2_COOP_BODY+8),stock?0:coop_word(coop_hurt_body(coop_context.current^1)+8),coop_lift_contacts,carried[0],carried[1]);
    }
    printf("Native lift decision: item=%02x roster=%u lane=%u mask=%u first=%u motion=%u contacts=%u carried=%u/%u phase=%u\n",kind,coop_context.players[0].character,lane,mask,first,motion,contacts,carried[0],carried[1],g_ram[d+2]);fflush(stdout);
    coop_lift_slot=0;
    if(stock) {
      check(motion>=4 && contacts && (kind==0x17?carried[0]>=4:carried[0]==motion),
          "original custom lift genuinely boards and carries the native character before any co-op verdict");
      original_motion[lane]=motion;original_contacts[lane]=contacts;original_carried[lane]=carried[0];
      check(X2ZeroGeometrySelect(&shape,false) && X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"custom lift reference restores co-op geometry and attachment");
    } else {
      bool match=kind==0x17?(motion==original_motion[0] && motion==original_motion[1] && contacts==mask):
          (mask?(motion==original_motion[0] && contacts==mask):!motion);
      for(unsigned seat=0;seat<2;++seat) {
        unsigned expected=kind==0x17?original_carried[coop_context.players[seat].character]:motion;
        match=match && carried[seat]==((mask&(1u<<seat))?expected:0);
        match=match && (coop_hurt_body(seat)[0x27]&127)==(seat?9:5) && coop_context.players[seat].status==X2_COOP_ALIVE;
      }
      X2CoopContextCapture(&coop_context,g_ram);
      for(unsigned seat=0;seat<2;++seat)match=match && !memcmp(reserves[seat],coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES);
      match=match && g_ram[0x1fb3]==lives && original_contacts[1];
      if(!match)coop_lift_bad|=1u<<coop_context.players[0].character;
      coop_combat_replay("actual native custom-lift boarding/carry preserves canonical rollback");
    }
  }
  coop_lift_seen|=1u<<coop_context.players[0].character;
  check(RtlLoadSnapshotFromMemory(source,n),"custom lift restores unchanged native scene");free(source);
}
