/* LIF-002: actual living spike approach. The one-way mode records only
 * applicability/landing: dispatch through D432 alone does not establish
 * transient or unsafe support and supplies no join-refusal requirement.
 * E151 supplies the original spike positive; do not repeat its damage matrix.
 * Position, initial velocity and a single in-bounds camera placement prepare
 * the approach. Native terrain, ground, phases, death and transport are never
 * assigned, and measured bodies are not held in place or protected. */
static unsigned coop_join_hazard_seen[2],coop_join_hazard_bad[2];
static bool coop_join_hazard_clear(unsigned x,unsigned floor) {
  for(int y=(int)floor-44;y<(int)floor;++y)for(int dx=-10;dx<=10;dx+=5) {
    int t=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,(int)x+dx,y);
    if(t<0 || t>=0x33)return false;
  }
  return true;
}
static void coop_join_hazard_approach(unsigned owner,unsigned x,unsigned floor,unsigned kind) {
  uint8_t *b=coop_hurt_body(owner);coop_place(b,x,floor-(kind?40:16));
  memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x28]=0;
  int camera=(int)x-128,min=(int)coop_word(g_ram+0x1e66),max=(int)coop_word(g_ram+0x1e68);
  if(camera<min)camera=min;if(camera>max)camera=max;
  /* E151's damage witness is offscreen. Set only the initial view/previous
   * view inside unchanged native bounds, so viewport exclusion cannot masquerade
   * as rejection of a hazardous landing. Subsequent camera motion is native. */
  g_ram[0x1e5d]=(uint8_t)camera;g_ram[0x1e5e]=(uint8_t)(camera>>8);
  g_ram[0x1e7a]=(uint8_t)camera;g_ram[0x1e7b]=(uint8_t)(camera>>8);
}
static unsigned coop_join_hazard_landing(unsigned owner,bool stock,unsigned floor) {
  bool air=false;
  for(unsigned tick=1;tick<=64;++tick) {
    coop_charged_native_frame(0,8);
    const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(owner);
    unsigned ground=(b[0x2b]|b[0x2c])&4,y=coop_word(b+8);
    if(!ground)air=true;
    if(air && ground && y+20>=floor && y+10<=floor && (b[0x27]&127))return tick;
  }
  return 0;
}
static bool coop_join_hazard_resources(unsigned lives,const unsigned hp[2],const uint8_t reserve[2][X2_COOP_ENERGY_BYTES]) {
  X2CoopContextCapture(&coop_context,g_ram);bool ok=g_ram[0x1fb3]==lives;
  for(unsigned p=0;p<2;++p)ok=ok && (coop_hurt_body(p)[0x27]&127)==hp[p] &&
      !memcmp(reserve[p],coop_context.players[p].energy,X2_COOP_ENERGY_BYTES);
  return ok;
}
static void coop_join_hazard_check(unsigned kind) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap),*absent=malloc(cap);
  check(source && absent,"hazard enrollment reuses current native snapshot buffers");
  size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"loaded native hazard scene saves");
  unsigned sx=6744,sy=4704,cells=0;
  if(kind) {
    const uint8_t *rom=g_snes->cart->rom;size_t table=8u*32768u+(0xd1aa&32767);
    check(coop_word(rom+table+0x39*2)==0xd432 && coop_word(rom+table+0x3a*2)==0xd432,
        "original X2 identifies39/3A through the actual same one-way floor handler");
    unsigned left=coop_word(g_ram+0x1e66),right=coop_word(g_ram+0x1e68)+256;
    unsigned top=coop_word(g_ram+0x1e6a),bottom=coop_word(g_ram+0x1e6c)+224,best=~0u;
    if(right>8192)right=8192;if(bottom>8192)bottom=8192;sx=sy=0;
    /* One bounded inspection of the actual loaded content table. Pick the
     * nearest genuine one-way tile with clear original standing space; if
     * its original landing or join prerequisite fails, stop this candidate. */
    for(unsigned y=(top+63)&~15u;y+16<bottom;y+=16)for(unsigned x=(left+95)&~15u;x+80<right;x+=16) {
      unsigned px=x+8;int type=X2CoopTerrainClass(g_ram,rom,g_snes->cart->romImageSize,px,y);
      if(type!=0x39 && type!=0x3a)continue;++cells;
      if(!coop_join_hazard_clear(px,y))continue;
      unsigned distance=(unsigned)(abs((int)px-(int)coop_word(g_ram+X2_COOP_BODY+5))+
          abs((int)y-(int)coop_word(g_ram+X2_COOP_BODY+8)));
      if(distance<best) {best=distance;sx=px;sy=y;}
    }
    printf("Native one-way join source: roster=%u cells=%u xy=%u,%u distance=%u\n",coop_context.players[0].character,cells,sx,sy,best);
    check(sx && sy,"loaded leg-room content has a genuine clear one-way source; no other stage or coordinate hunt");
  }
  int type=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,sx,sy);
  check(kind?(type==0x39 || type==0x3a):type==0x3f,
      "spike enrollment reuses E151's exact actual native hazard cell");
  for(unsigned seat=0;seat<2;++seat) {
    check(RtlLoadSnapshotFromMemory(source,n),"hazard join case restores both genuinely enrolled actors");
    unsigned owner=seat^1,lives=g_ram[0x1fb3],hp[2],held=0;uint8_t reserve[2][X2_COOP_ENERGY_BYTES];
    for(unsigned p=0;p<2;++p) {coop_hurt_body(p)[0x27]=(uint8_t)(128|(p==owner?5:9));coop_hurt_body(p)[0x28]=128;}
    /* Fresh enrollment clears Select's armed edge. As in the capsule-absent
     * driver, observe a real release before starting either seat's hold. */
    coop_charged_native_frame(0,8);
    for(;held<180 && coop_context.players[seat].status==X2_COOP_ALIVE;++held) {
      for(unsigned p=0;p<2;++p)coop_hurt_body(p)[0x28]=128;
      coop_charged_native_frame(SNES_PAD_SELECT<<(seat*12),8);
    }
    bool withdrawn=held<180 && coop_context.players[seat].status==X2_COOP_ABSENT && coop_context.anchor==owner;
    if(!withdrawn) {
      const uint8_t *a=coop_hurt_body(0),*b=coop_hurt_body(1);
      size_t bytes=X2CoopRuntimeStateSave(absent,cap),cc=X2CoopContextSize();
      unsigned scene=bytes>cc+180?absent[cc+180]:255;
      printf("Native hazard withdrawal prerequisite: kind=%u roster=%u seat=%u held=%u status=%u/%u HP=%u/%u action=%02x/%02x,%02x/%02x A3=%02x/%02x hold=%02x/%02x transport=%u/%u scene=%02x locks=%02x/%02x/%02x mode=%u/%u/%u owner=%u menu=%u pilot=%02x/%02x/%02x input=%03x/%03x\n",
          kind,coop_context.players[0].character,seat,held,coop_context.players[0].status,coop_context.players[1].status,a[0x27]&127,b[0x27]&127,a[2],a[3],b[2],b[3],a[0xa3],b[0xa3],a[0x6e],b[0x6e],coop_context.players[0].transport.phase,coop_context.players[1].transport.phase,scene,g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f63],g_ram[0xd0],g_ram[0xd1],g_ram[0xd2],coop_context.anchor,X2CoopRuntimeMenuOwner(),g_ram[0xcc8],g_ram[0xcd2],g_ram[0xcd8],RtlGetPadState(0),RtlGetPadState(1));
    }
    check(withdrawn,
        "real Select withdraws the tested seat before unsafe enrollment requests");
    unsigned departed=0;for(;departed<180 && coop_context.players[seat].transport.phase;++departed) {
      coop_hurt_body(owner)[0x28]=128;coop_charged_native_frame(0,8);
    }
    check(departed<180,"actual voluntary departure completes");
    coop_charged_native_frame(0,8);coop_charged_native_frame(0,8);X2CoopContextCapture(&coop_context,g_ram);
    for(unsigned p=0;p<2;++p) {hp[p]=coop_hurt_body(p)[0x27]&127;memcpy(reserve[p],coop_context.players[p].energy,X2_COOP_ENERGY_BYTES);}
    size_t an=RtlSaveSnapshotToMemory(absent,cap);check(an,"actual absent and released-input source saves");
    uint16_t wx=0,wy=0;
    check(X2CoopFindLanding(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,coop_context.players[seat].character,&wx,&wy),
        "identical genuinely armed absent seat has actual safe native ground before hazard comparison");
    unsigned admitted=0;for(;admitted<32 && coop_context.players[seat].status==X2_COOP_ABSENT;++admitted) {
      coop_hurt_body(owner)[0x28]=128;coop_charged_native_frame(SNES_PAD_SELECT<<(seat*12),8);
    }
    check(admitted<32 && coop_context.players[seat].status==X2_COOP_ALIVE && coop_context.players[seat].transport.phase==4 &&
        coop_join_hazard_resources(lives,hp,reserve),"same actual Select starts safe admission with injured HP, reserves and lives retained");
    unsigned world=coop_world_updates;coop_combat_replay("actual safe admission before hazardous comparison survives rollback");coop_world_updates=world;
    check(RtlLoadSnapshotFromMemory(absent,an),"hazard approach restores that same armed absent seat");
    unsigned original_land=0,cooperative_land=0,original_y=0;
    if(kind) {
      coop_join_hazard_approach(owner,sx,sy,kind);X2ZeroGeometry shape={0};
      bool zero=coop_context.players[owner].character==X2_COOP_ZERO;
      check(X2CoopRuntimeDetach() && X2ZeroGeometryInit(&shape,g_snes->cart->rom,g_snes->cart->romImageSize) &&
          X2ZeroGeometrySelect(&shape,zero),"one-way source first uses detached native controls and original character geometry");
      X2CoopControllerSetRoutingEnabled(true);
      original_land=coop_join_hazard_landing(owner,true,sy);original_y=coop_word(g_ram+X2_COOP_BODY+8);
      printf("Native one-way original landing: roster=%u owner=%u steps=%u xy=%u,%u flags=%02x/%02x HP=%u\n",coop_context.players[0].character,owner,original_land,coop_word(g_ram+X2_COOP_BODY+5),original_y,g_ram[X2_COOP_BODY+0x2b],g_ram[X2_COOP_BODY+0x2c],g_ram[X2_COOP_BODY+0x27]&127);
      check(original_land,"actual original fall reaches genuine one-way support before any co-op verdict");
      check(X2ZeroGeometrySelect(&shape,false) && X2CoopRuntimeAttach(&coop_context,coop_zero_assets) &&
          RtlLoadSnapshotFromMemory(absent,an),"one-way original control restores exact cooperative source");
      coop_join_hazard_approach(owner,sx,sy,kind);cooperative_land=coop_join_hazard_landing(owner,false,sy);
      check(cooperative_land && coop_word(coop_hurt_body(owner)+8)==original_y,
          "actual co-op body naturally lands at the original one-way support height without supplied ground flags");
      bool candidate=X2CoopFindLanding(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,
          coop_context.players[seat].character,&wx,&wy);
      printf("Native one-way applicability only: roster=%u seat=%u original_land=%u cooperative_land=%u height=%u candidate=%u at=%u,%u; stable one-way support is not established transient and no unsafe-join verdict is asserted\n",
          coop_context.players[0].character,seat,original_land,cooperative_land,original_y,candidate,wx,wy);
      coop_join_hazard_seen[kind]|=1u<<(coop_context.players[0].character*2+seat);
      continue;
    } else coop_join_hazard_approach(owner,sx,sy,kind);
    an=RtlSaveSnapshotToMemory(absent,cap);check(an,"genuinely living prepared hazard source saves");
    unsigned refused=0;
    for(unsigned age=0;age<4;++age) {
      check(RtlLoadSnapshotFromMemory(absent,an),"independent real request restores the same living armed source");
      for(unsigned step=0;step<age;++step)coop_charged_native_frame(0,8);
      const uint8_t *b=coop_hurt_body(owner);unsigned x=coop_word(b+5),y=coop_word(b+8),cx=coop_word(g_ram+0x1e5d),cy=coop_word(g_ram+0x1e60),hazards=0;
      bool candidate=X2CoopFindLanding(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,coop_context.players[seat].character,&wx,&wy);
      const int gaps[]={32,-32,48,-48,64,-64};
      for(unsigned i=0;i<6;++i) {
        unsigned px=x+gaps[i];int t=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,px,sy);
        hazards+=(kind?(t==0x39 || t==0x3a):t==0x3f) && coop_join_hazard_clear(px,sy);
      }
      printf("Native hazardous join prerequisite: kind=%u roster=%u seat=%u age=%u owner=%u xy=%u,%u camera=%u,%u foot=%02x nearby_hazards=%u candidate=%u at=%u,%u HP=%u action=%02x/%02x forced=%02x locks=%02x/%02x/%02x\n",kind,coop_context.players[0].character,seat,age,owner,x,y,cx,cy,X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,x,y+17),hazards,candidate,wx,wy,b[0x27]&127,b[2],b[3],b[0xa3],g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f63]);
      check(!candidate,"fixed hazard source has no alternate real safe landing; an available safe candidate rejects this fixture, not the product");
      check(hazards && x>=cx+76 && x+76<cx+256 && y>=cy+44 && y+40<cy+224 &&
          coop_context.players[owner].status==X2_COOP_ALIVE && (b[0x27]&127)==hp[owner] &&
          !b[0xa3] && !b[0x6e] && !g_ram[0x1f24] && !g_ram[0x1f2b] && !g_ram[0x1f63],
          "actual living hazard approach has visible candidate columns and no unrelated script/refill admission lock");
      coop_charged_native_frame(SNES_PAD_SELECT<<(seat*12),8);
      check(coop_context.players[owner].status==X2_COOP_ALIVE &&
          (coop_hurt_body(owner)[0x27]&127)==hp[owner],
          "request remains inside the genuine pre-fatal living interval; natural death rejects a late fixture sample, not the join implementation");
      bool ok=coop_context.players[seat].status==X2_COOP_ABSENT && !coop_context.players[seat].transport.phase &&
          coop_context.players[owner].status==X2_COOP_ALIVE && coop_context.anchor==owner && coop_join_hazard_resources(lives,hp,reserve);
      refused+=ok;if(!ok)coop_join_hazard_bad[kind]|=1u<<(coop_context.players[0].character*2+seat);
      if(age==1) {world=coop_world_updates;coop_combat_replay("actual living hazardous refusal preserves canonical rollback");coop_world_updates=world;}
    }
    printf("Native hazardous join decision: kind=%u roster=%u seat=%u admitted=%u requests=4 refused=%u original_land=%u cooperative_land=%u lives=%u/%u\n",kind,coop_context.players[0].character,seat,admitted,refused,original_land,cooperative_land,g_ram[0x1fb3],lives);
    coop_join_hazard_seen[kind]|=1u<<(coop_context.players[0].character*2+seat);
  }
  check(RtlLoadSnapshotFromMemory(source,n),"hazardous join comparison restores original gameplay");free(source);free(absent);
}
