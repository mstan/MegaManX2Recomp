/* WPN-033: real Crystal Hunter contact must create the native support. */
static unsigned coop_crystal_rider_slot,coop_crystal_rider_stock,coop_crystal_rider_active;
static unsigned coop_crystal_rider_top[2],coop_crystal_rider_carry[2],coop_crystal_rider_missing;
static int coop_crystal_original_top;
static void coop_crystal_rider_observe(CpuState *cpu,uint32_t pc) {
  if(!coop_crystal_rider_active || cpu->D!=coop_crystal_rider_slot)return;
  unsigned seat=coop_crystal_rider_stock?0:coop_context.current;
  if((pc&65535)==0xcce7) {
    ++coop_crystal_rider_top[seat];
    if(coop_crystal_rider_stock)coop_crystal_original_top=(int)coop_word(g_ram+X2_COOP_BODY+8)-(int)coop_word(g_ram+cpu->D+8);
  }
  if((pc&65535)==0xcd2e)++coop_crystal_rider_carry[seat];
}
static void coop_crystal_rider_check(const void *ready,size_t n,unsigned enemy) {
  check(interp_bridge_add_pre_opcode_hook(0x08cce7,coop_crystal_rider_observe) &&
        interp_bridge_add_pre_opcode_hook(0x08cd2e,coop_crystal_rider_observe),"real Crystal support result observation registers");
  /* The first stage enemy is class11/damage row2: its original Crystal
   * reaction is80 (reflection). Use authored29:D911 class10/sub00 instead;
   * its original initializer selects row1, which accepts native damage.
   * Reuse the established checkpoint position fixture, restoring the ROM
   * bytes before observing any firing/contact/support result. */
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap);check(source!=NULL,"authored Crystal source allocates");
  uint8_t *rom=g_snes->cart->rom;size_t event=0x29u*32768u+(0xd911u&32767u),directory=6u*32768u+(0xa4c5u&32767u);
  const uint8_t *record=rom+event;check(record[0]==3 && record[3]==0x10 && !record[4],"Crystal target is an actual original stage1 event descriptor");
  unsigned sx=coop_word(record+5)&8191,sy=coop_word(record+1)&8191;
  unsigned offset=coop_word(rom+directory+coop_word(rom+directory+2));
  uint8_t *checkpoint=rom+directory+offset,original[31];memcpy(original,checkpoint,sizeof(original));
  unsigned positions[][2]={{4,sx-64},{6,sy-80},{8,sx-128},{10,sy-112}};
  for(unsigned i=0;i<4;++i){unsigned at=positions[i][0],value=positions[i][1];checkpoint[at]=(uint8_t)value;checkpoint[at+1]=(uint8_t)(value>>8);}
  for(unsigned axis=0;axis<2;++axis) {
    unsigned camera=axis?sy-112:sx-128,at=16+axis*4;
    if(coop_word(checkpoint+at)>camera){checkpoint[at]=(uint8_t)camera;checkpoint[at+1]=(uint8_t)(camera>>8);}
    if(coop_word(checkpoint+at+2)<camera){checkpoint[at+2]=(uint8_t)camera;checkpoint[at+3]=(uint8_t)(camera>>8);}
  }
  memset(g_ram+0x1f00,0,0x50);g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;g_ram[0x1fad]=1;g_ram[0x1fae]=0;g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;
  coop_checkpoint=0;check(interp_bridge_add_pre_opcode_hook(0x009fe9,coop_checkpoint_assist),"Crystal target uses the actual native checkpoint loader");
  g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;enemy=0;
  for(unsigned tick=0;tick<3000;++tick) {
    for(unsigned seat=0;seat<2;++seat)if(coop_context.players[seat].status==X2_COOP_ALIVE)coop_hurt_body(seat)[0x28]=128;
    frame(0);
    if(coop_checkpoint<0 && g_ram[0xd1]==4 && g_ram[0xd2]==4)break;
  }
  for(unsigned tick=0;tick<300 && !enemy;++tick) {
    for(unsigned seat=0;seat<2;++seat)if(coop_context.players[seat].status==X2_COOP_ALIVE)coop_hurt_body(seat)[0x28]=128;
    frame(0);
    for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x10 && g_ram[d+0x28]==1) {
      unsigned flag=coop_word(g_ram+d+0x0c);
      if(flag>=0xdc50 && flag<0xfffc && coop_word(g_ram+flag+3)==0xd911)enemy=d;
    }
    for(unsigned seat=0;seat<2;++seat) {
      const uint8_t *b=coop_hurt_body(seat);
      if(coop_context.players[seat].status!=X2_COOP_ALIVE || coop_context.players[seat].transport.phase || b[1]!=2 || b[2]>=0x3e)enemy=0;
    }
  }
  memcpy(checkpoint,original,sizeof(original));
  printf("Authored Crystal freeze target: roster=%u record=29:D911 slot=%04x class=%02x HP=%u row=%u seats=%u/%u camera=%u,%u\n",coop_context.players[0].character,enemy,enemy?g_ram[enemy+10]:0,enemy?g_ram[enemy+0x27]&127:0,enemy?g_ram[enemy+0x28]:0,coop_context.players[0].status,coop_context.players[1].status,coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));
  check(enemy && (g_ram[enemy+0x27]&127)>1 && coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,
      "authored vulnerable native enemy and both real enrolled players are present before Crystal contact");
  size_t sn=RtlSaveSnapshotToMemory(source,cap);check(sn,"authored unfrozen Crystal source saves after restoring the private position record");
  unsigned x=coop_context.players[0].character==X2_COOP_X?0:1;
  for(unsigned lane=0;lane<5;++lane) {
    bool stock=!lane;if(stock && coop_context.players[0].character!=X2_COOP_X)continue;
    unsigned caster=stock?x:(lane-1)/2,rider=stock?0:((lane-1)&1?caster^1:caster);
    check(RtlLoadSnapshotFromMemory(source,sn),"native Crystal rider case restores the actual authored unfrozen enemy");
    for(unsigned seat=0;seat<2;++seat) {
      check(X2CoopContextSelect(&coop_context,g_ram,seat),"Crystal prerequisite projects the native inventory");
      for(unsigned i=0;i<16;i+=2){g_ram[X2_COOP_ENERGY+i]=0;g_ram[X2_COOP_ENERGY+i+1]=0xdc;}
    }
    /* Reuse the accepted weapon fixture's selection prerequisite. This
     * criterion tests the resulting support, not shoulder-button cycling. */
    check(X2CoopContextSelect(&coop_context,g_ram,caster),"Crystal prerequisite selects its caster context");
    g_ram[X2_COOP_BODY+0x33]=2;g_ram[X2_COOP_BODY+0x67]=rom[0x32f57];
    check(X2CoopContextSelect(&coop_context,g_ram,coop_context.anchor),"Crystal prerequisite restores the native world owner");
    if(stock){check(X2CoopContextSelect(&coop_context,g_ram,caster),"original Crystal control selects native X");coop_context.anchor=(uint8_t)caster;check(X2CoopRuntimeDetach(),"Crystal support control runs original single-player code");}
    unsigned block=0,emitted=0,reserve=coop_crystal_energy(caster,stock),initial_hp=g_ram[enemy+0x27]&127;
    for(unsigned tick=0;tick<120 && !block;++tick) {
      coop_hit_frame(enemy,!emitted && tick<8?SNES_PAD_Y<<(stock?0:caster*12):0,stock,true);
      for(unsigned i=0;i<9;++i) {
        const uint8_t *p=stock?g_ram+X2_COOP_SHOTS+i*64:coop_hurt_owned_shot(caster,X2_COOP_SHOTS+i*64);
        if(p[0] && p[10]==7)emitted=1;
        if(p[0] && p[10]==7 && (tick<8 || tick==31 || tick==63 || tick==119))
          printf("Crystal actual freeze prerequisite: stock=%u roster=%u caster=%u tick=%u slot=%04x mode=%u/%u/%u link=%04x enemy=%04x live=%u HP=%u\n",stock,coop_context.players[0].character,caster,tick,X2_COOP_SHOTS+i*64,p[1],p[2],p[3],coop_word(p+0x38),enemy,g_ram[enemy],g_ram[enemy+0x27]&127);
        if(p[0] && p[10]==7 && p[1]==8 && coop_word(p+0x38)==enemy)block=X2_COOP_SHOTS+i*64;
      }
    }
    printf("Native Crystal creation: stock=%u roster=%u caster=%u emitted=%u block=%04x reserve=%04x->%04x enemyHP=%u->%u\n",stock,coop_context.players[0].character,caster,emitted,block,reserve,coop_crystal_energy(caster,stock),initial_hp,g_ram[enemy+0x27]&127);
    if(!emitted) {
      const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
      printf("Native Crystal input prerequisite: movie=%02x state=%02x/%02x player=%02x/%02x/%02x weapon=%02x dispatch=%02x held=%04x edge=%04x locks=%02x/%02x/%02x/%02x/%02x/%02x masks=%02x/%02x/%02x/%02x/%02x/%02x reserve=%04x\n",g_ram[0x1f63],g_ram[0xd1],g_ram[0xd2],b[1],b[2],b[3],b[0x33],b[0x67],coop_word(b+0x36),coop_word(b+0x3a),b[0x35],b[0x6e],b[0x7e],b[0xab],g_ram[0x1f24],g_ram[0x1f2b],g_ram[0xffc0],g_ram[0xffc1],g_ram[0xffc2],g_ram[0xffc3],g_ram[0xffc4],g_ram[0xffc5],coop_crystal_energy(caster,stock));
    }
    check(emitted && coop_crystal_energy(caster,stock)<reserve,"real native Fire creates class07 and spends its caster reserve");
    check(block,"real original Crystal contact creates its linked frozen-enemy support without supplied result flags");
    uint8_t *p=stock?g_ram+block:coop_hurt_owned_shot(caster,block);
    unsigned bx=coop_word(p+5),by=coop_word(p+8);
    for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
      uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      coop_place(b,seat==rider?bx:bx-80,seat==rider?by-80:coop_word(b+8));
      memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);
    }
    coop_crystal_rider_slot=block;coop_crystal_rider_stock=stock;coop_crystal_rider_active=1;
    memset(coop_crystal_rider_top,0,sizeof(coop_crystal_rider_top));memset(coop_crystal_rider_carry,0,sizeof(coop_crystal_rider_carry));
    unsigned eligible=0,landed=0,retained=0;int min_dy=999,max_dy=-999;unsigned start_x=0,block_x=0;
    for(unsigned tick=0;tick<80;++tick) {
      p=stock?g_ram+block:coop_hurt_owned_shot(caster,block);
      if(!p[0] || p[10]!=7 || p[1]!=8)break;
      uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(rider);
      /* Horizontal approach only, until the first actual top contact. The
       * fall and every subsequent carry update remain entirely native. */
      if(!landed){b[5]=p[5];b[6]=p[6];memcpy(b+0x22,b+5,2);}
      for(unsigned seat=0;seat<(stock?1u:2u);++seat)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
      frame(0);p=stock?g_ram+block:coop_hurt_owned_shot(caster,block);b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(rider);
      int dy=(int)coop_word(b+8)-(int)coop_word(p+8);if(dy<min_dy)min_dy=dy;if(dy>max_dy)max_dy=dy;
      eligible+=abs((int)coop_word(b+5)-(int)coop_word(p+5))<=8 && abs(dy-coop_crystal_original_top)<=10;
      if(coop_crystal_rider_top[rider] && !landed){landed=tick+1;start_x=coop_word(b+5);block_x=coop_word(p+5);}
      if(landed) {
        retained+=abs(dy-coop_crystal_original_top)<=2 && (b[0x2b]&4);
        if(tick+1>=landed+12)break;
      }
    }
    coop_crystal_rider_active=0;p=stock?g_ram+block:coop_hurt_owned_shot(caster,block);
    const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(rider);
    printf("Native Crystal rider decision: stock=%u roster=%u caster=%u rider=%u block=%04x top=%u/%u carry=%u/%u landed=%u retained=%u eligible=%u relativeY=%d..%d original_top=%d delta=%d/%d\n",stock,coop_context.players[0].character,caster,rider,block,coop_crystal_rider_top[0],coop_crystal_rider_top[1],coop_crystal_rider_carry[0],coop_crystal_rider_carry[1],landed,retained,eligible,min_dy,max_dy,coop_crystal_original_top,landed?(int)coop_word(b+5)-(int)start_x:0,landed?(int)coop_word(p+5)-(int)block_x:0);
    if(stock) {
      check(landed && retained>=8 && coop_crystal_rider_top[0],"original native Crystal support genuinely catches and retains its falling rider");
      check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original Crystal support control restores co-op attachment");
    } else {
      check(eligible,"co-op rider genuinely crosses the original support height within its native horizontal footprint");
      if(!landed || retained<8 || !coop_crystal_rider_top[rider])coop_crystal_rider_missing|=1u<<(coop_context.players[0].character*4+lane-1);
      coop_combat_replay("actual frozen enemy support and rider ownership survive rollback");
    }
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"Crystal support comparison restores its unfrozen source");free(source);
}
