/* LIF-002: real Select requests over the authored arm-room gap / body-room
 * low clearance. No terrain, roster, transport or landing result is supplied. */
static unsigned coop_join_clearance_bad,coop_join_clearance_seen;
static unsigned coop_join_damage_x,coop_join_damage_y,coop_join_damage_class;
static void coop_join_damage_guard(void) {
  for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+0x26] && !(g_ram[d+0x26]&128))coop_place(g_ram+d,6000,coop_word(g_ram+d+8));
  for(unsigned d=0x1318;d<0x1518;d+=64)if(g_ram[d])coop_place(g_ram+d,6000,coop_word(g_ram+d+8));
}
static void coop_join_damage_reference(const void *source,size_t n) {
  coop_join_damage_class=(unsigned)strtoul(getenv("MMX2_JOIN_HAZARD_CLASS"),NULL,16);
  check(coop_join_damage_class==0x3e || coop_join_damage_class==0x3f,"hazard join selects a native floor damage class");
  coop_join_damage_x=coop_join_damage_y=0;
  unsigned right=coop_word(g_ram+0x1e68)+208,bottom=coop_word(g_ram+0x1e6c)+224;
  if(right>8192)right=8192;if(bottom>8192)bottom=8192;
  for(unsigned y=(coop_word(g_ram+0x1e6a)+96+15)&~15u;y<bottom && !coop_join_damage_y;y+=16)
    for(unsigned x=120;x<right;x+=16) {
      if(X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,x,y)!=(int)coop_join_damage_class)continue;
      bool clear=true;for(int dy=-40;dy<0;dy+=8)for(int dx=-8;dx<=8;dx+=8)
        clear=clear && X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,x+dx,y+dy)==0;
      if(clear) {coop_join_damage_x=x;coop_join_damage_y=y;break;}
    }
  printf("Native hazardous join target: class=%02x xy=%u,%u bounds=%u/%u/%u/%u\n",coop_join_damage_class,coop_join_damage_x,coop_join_damage_y,coop_word(g_ram+0x1e66),coop_word(g_ram+0x1e68),coop_word(g_ram+0x1e6a),coop_word(g_ram+0x1e6c));
  check(coop_join_damage_y,"one actual authored damage-floor tile with clear approach exists in the loaded stage bounds");
  unsigned x=coop_context.players[0].character==X2_COOP_X?0:1;
  check(X2CoopContextSelect(&coop_context,g_ram,x),"original hazardous floor control projects native X");coop_context.anchor=(uint8_t)x;
  check(X2CoopRuntimeDetach(),"hazardous floor contact reference runs detached original gameplay");
  unsigned warm=0;
  for(;warm<240;++warm) {
    uint8_t *b=g_ram+X2_COOP_BODY;coop_place(b,coop_join_damage_x,coop_join_damage_y-40);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x28]=128;
    coop_join_damage_guard();frame(0);
    int sx=(int)coop_word(b+5)-(int)coop_word(g_ram+0x1e5d),sy=(int)coop_word(b+8)-(int)coop_word(g_ram+0x1e60);
    if(sx>=24 && sx<232 && sy>=32 && sy<192)break;
  }
  check(warm<240,"actual native camera presents the original damage-floor contact control");
  uint8_t *b=g_ram+X2_COOP_BODY;b[0x27]=5;b[0x28]=0;unsigned hit=0;
  for(;hit<120 && (b[0x27]&127)==5;++hit) {coop_join_damage_guard();frame(0);}
  printf("Native hazardous floor positive: class=%02x target=%u,%u warm=%u contact=%u actual=%u,%u HP=%u action=%02x/%02x\n",coop_join_damage_class,coop_join_damage_x,coop_join_damage_y,warm,hit,coop_word(b+5),coop_word(b+8),b[0x27]&127,b[2],b[3]);
  check(hit<120 && (b[0x27]&127)<5 && (coop_join_damage_class!=0x3f || !(b[0x27]&127)),"original physics positively damages or kills through the actual authored floor without a supplied contact result");
  check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets) && RtlLoadSnapshotFromMemory(source,n),"original damage-floor contact restores the untouched co-op room");
}
static void coop_join_clearance_hold(unsigned owner,unsigned kind) {
  uint8_t *b=coop_hurt_body(owner);
  coop_place(b,kind==2?coop_join_damage_x-32:kind?1384:1392,kind==2?coop_join_damage_y-32:kind?943:616);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
  memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x28]=128;
}
static void coop_join_clearance_check(unsigned kind) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap),*absent=malloc(cap);
  check(source && absent,"actual join-clearance comparison allocates");
  size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"original authored join-clearance scene saves");
  if(kind==2)coop_join_damage_reference(source,n);
  for(unsigned seat=0;seat<2;++seat) {
    check(RtlLoadSnapshotFromMemory(source,n),"unsafe join case restores both genuinely enrolled seats");
    unsigned owner=seat^1,lives=g_ram[0x1fb3],held=0;
    uint8_t energy[2][X2_COOP_ENERGY_BYTES];unsigned hp[2];
    for(unsigned p=0;p<2;++p) {coop_hurt_body(p)[0x27]=(uint8_t)(128|(p?9:5));coop_hurt_body(p)[0x28]=128;}
    X2CoopContextCapture(&coop_context,g_ram);
    for(unsigned p=0;p<2;++p) {hp[p]=coop_hurt_body(p)[0x27]&127;memcpy(energy[p],coop_context.players[p].energy,X2_COOP_ENERGY_BYTES);}
    frame(0);
    for(;held<180 && coop_context.players[seat].status==X2_COOP_ALIVE;++held) {
      for(unsigned p=0;p<2;++p)coop_hurt_body(p)[0x28]=128;
      frame(SNES_PAD_SELECT<<(seat*12));
    }
    check(held<180 && coop_context.players[seat].status==X2_COOP_ABSENT && coop_context.anchor==owner,"actual Select withdraws only the tested joining seat");
    unsigned beam=0;for(;beam<180 && coop_context.players[seat].transport.phase;++beam) {coop_hurt_body(owner)[0x28]=128;frame(0);}
    check(beam<180,"original voluntary departure completes before join requests");
    frame(0);frame(0);size_t an=RtlSaveSnapshotToMemory(absent,cap);check(an,"actual absent and armed seat saves");
    uint16_t wx=0,wy=0;bool safe=X2CoopFindLanding(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,coop_context.players[seat].character,&wx,&wy);
    printf("Native join-clearance positive source: kind=%u roster=%u seat=%u safe=%u landing=%u,%u owner=%u body=%u,%u\n",kind,coop_context.players[0].character,seat,safe,wx,wy,owner,coop_word(coop_hurt_body(owner)+5),coop_word(coop_hurt_body(owner)+8));
    /* The body-room source is already obstructed. Reuse both-seat/roster
     * positive Select controls from the unchanged arm-room lane; do not
     * require this unsafe authored location to become a safe join. */
    unsigned admitted=0;
    if(!kind) {
      check(safe,"same actual absent seat has a valid native-ground positive control");
      for(;admitted<32 && coop_context.players[seat].status==X2_COOP_ABSENT;++admitted) {coop_hurt_body(owner)[0x28]=128;frame(SNES_PAD_SELECT<<(seat*12));}
      check(admitted<32 && coop_context.players[seat].status==X2_COOP_ALIVE && coop_context.players[seat].transport.phase==4,"identical Select positively starts real safe enrollment before the negative comparison");
      coop_combat_replay("actual safe join control retains canonical rollback");
    }
    check(RtlLoadSnapshotFromMemory(absent,an),"negative geometry restores the identical absent seat and genuine request arming");
    unsigned settled=0;
    for(;settled<180;++settled) {
      coop_join_clearance_hold(owner,kind);frame(0);
      const uint8_t *b=coop_hurt_body(owner);unsigned cy=coop_word(g_ram+0x1e60),cx=coop_word(g_ram+0x1e5d),x=coop_word(b+5),y=coop_word(b+8);
      if(x>=cx+80 && x+80<cx+256 && y>=cy+48 && y+32<cy+224)break;
    }
    const uint8_t *b=coop_hurt_body(owner);unsigned x=coop_word(b+5),y=coop_word(b+8);
    int foot=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,x,y+17),head=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,x,y-20);
    safe=X2CoopFindLanding(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,coop_context.players[seat].character,&wx,&wy);
    printf("Native join-clearance negative prerequisite: kind=%u roster=%u seat=%u settled=%u owner=%u xy=%u,%u camera=%u,%u foot=%02x head=%02x candidate=%u at=%u,%u action=%02x/%02x forced=%02x locks=%02x/%02x/%02x\n",kind,coop_context.players[0].character,seat,settled,owner,x,y,coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),foot,head,safe,wx,wy,b[2],b[3],b[0xa3],g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f63]);
    check(settled<180 && (kind==2 || !safe) && !g_ram[0x1f24] && !g_ram[0x1f2b] && !g_ram[0x1f63] && !b[0x6e] && !b[0xa3],"actual visible hazard geometry retains ordinary rejoin eligibility");
    if(kind==2)check(X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,x+32,y+32)==(int)coop_join_damage_class,"first native candidate column really contains the independently verified damage floor");
    else if(kind)check((foot>=0x34 && foot<=0x3d) && head>=0x33,"actual low passage has native floor and blocking upper clearance");
    else check(foot==0,"actual authored pit has no native floor at the owner's feet");
    unsigned blocked=0,before_clear=0,after_clear=0,joined=0,unsafe=0;
    for(unsigned tick=0;tick<64;++tick) {
      coop_join_clearance_hold(owner,kind);
      before_clear+=X2CoopFindLanding(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,coop_context.players[seat].character,&wx,&wy);
      frame(SNES_PAD_SELECT<<(seat*12));
      after_clear+=X2CoopFindLanding(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,coop_context.players[seat].character,&wx,&wy);
      blocked+=coop_context.players[seat].status==X2_COOP_ABSENT && !coop_context.players[seat].transport.phase;
      if(kind==2 && coop_context.players[seat].status!=X2_COOP_ABSENT) {
        ++joined;const uint8_t *p=coop_hurt_body(seat);int floor=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,coop_word(p+5),coop_word(p+8)+16),foot=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,coop_word(p+5),coop_word(p+8)+17);
        if(joined==1)printf("Native hazard-alternative arrival: class=%02x roster=%u seat=%u xy=%u,%u floor=%02x foot=%02x phase=%u\n",coop_join_damage_class,coop_context.players[0].character,seat,coop_word(p+5),coop_word(p+8),floor,foot,coop_context.players[seat].transport.phase);
        unsafe+=floor==0x3e || floor==0x3f || foot==0x3e || foot==0x3f || floor<0 || foot<0 || (joined==1 && !floor) || coop_context.players[seat].status!=X2_COOP_ALIVE;
      }
      if(tick==32)coop_combat_replay("actual refused hazardous Select join retains canonical rollback");
    }
    if(kind!=2)check(!before_clear && !after_clear,"all real hazardous requests retain the negative native landing prerequisite");
    X2CoopContextCapture(&coop_context,g_ram);bool resources=true;
    for(unsigned p=0;p<2;++p)resources=resources && (coop_hurt_body(p)[0x27]&127)==hp[p] && !memcmp(energy[p],coop_context.players[p].energy,X2_COOP_ENERGY_BYTES);
    printf("Native join-clearance decision: kind=%u roster=%u seat=%u positive=%u requests=64 blocked=%u candidates=%u/%u owner=%u lives=%u/%u resources=%u\n",kind,coop_context.players[0].character,seat,admitted,blocked,before_clear,after_clear,coop_context.anchor,g_ram[0x1fb3],lives,resources);
    if(kind==2)printf("Native damage-floor join decision: class=%02x roster=%u seat=%u joined_samples=%u unsafe_samples=%u\n",coop_join_damage_class,coop_context.players[0].character,seat,joined,unsafe);
    if((kind==2?unsafe!=0:blocked!=64) || (kind!=2 && coop_context.anchor!=owner) || coop_context.players[owner].status!=X2_COOP_ALIVE || g_ram[0x1fb3]!=lives || !resources)coop_join_clearance_bad|=1u<<(coop_context.players[0].character*2+seat);
    coop_join_clearance_seen|=1u<<(coop_context.players[0].character*2+seat);
  }
  check(RtlLoadSnapshotFromMemory(source,n),"join-clearance comparison restores original authored content");free(source);free(absent);
}
