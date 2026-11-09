/* LIF-017: real active attacks precede original stage initialization and
 * one-life retry. Loader/zero-HP prerequisites never supply reset results. */
static unsigned coop_stage_initial_weapon[2],coop_stage_initial_aux[2];
static unsigned coop_stage_aux_mask(unsigned seat,bool stock) {
  const uint8_t *p=stock || seat==coop_context.current?g_ram+X2_COOP_AUX:coop_context.players[seat].auxiliaries;
  unsigned mask=0;for(unsigned i=0;i<15;++i)if(p[i*32])mask|=1u<<i;return mask;
}
static void coop_stage_reset_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap),*busy=malloc(cap);
  check(source && busy,"native stage reset comparison allocates");size_t n=RtlSaveSnapshotToMemory(source,cap);
  check(n,"native stage reset source saves");unsigned x=coop_context.players[0].character==X2_COOP_X?0:1,zero=x^1;
  for(unsigned seat=0;seat<2;++seat) {
    check(X2CoopContextSelect(&coop_context,g_ram,seat),"reset prerequisite projects actual inventory");
    for(unsigned i=0;i<16;i+=2) {g_ram[X2_COOP_ENERGY+i]=0;g_ram[X2_COOP_ENERGY+i+1]=0xdc;}
  }
  check(X2CoopContextSelect(&coop_context,g_ram,coop_context.anchor),"reset prerequisite restores actual world ownership");g_ram[0x1fd0]|=2;
  for(unsigned choice=0;choice<5;++choice) {frame(SNES_PAD_R<<(x*12));for(unsigned tick=0;tick<40;++tick)frame(0);}
  check(coop_hurt_body(x)[0x33]==10,"original shoulder input selects a nondefault native weapon before reset");
  for(unsigned tick=0;tick<201;++tick) {coop_hurt_body(0)[0x28]=coop_hurt_body(1)[0x28]=128;frame(SNES_PAD_Y|(SNES_PAD_Y<<12));}
  for(unsigned tick=0;tick<8;++tick)frame(0);
  check(coop_hurt_shot_mask(x) && coop_context.players[zero].zero_combat.burst,
      "actual native charged slicers and original Zero burst are pending before initialization");
  size_t bn=RtlSaveSnapshotToMemory(busy,cap);check(bn,"actual pending attacks save");
  for(unsigned path=0;path<2;++path)for(unsigned lane=0;lane<(coop_context.players[0].character==X2_COOP_X?2u:1u);++lane) {
    bool stock=coop_context.players[0].character==X2_COOP_X && lane==0;
    check(RtlLoadSnapshotFromMemory(busy,bn),"stage reset lane restores genuine pending attacks");unsigned lives=g_ram[0x1fb3],stage=path?g_ram[0x1fad]:2;
    if(stock) {check(X2CoopContextSelect(&coop_context,g_ram,x),"native initialization reference projects actual X");coop_context.anchor=(uint8_t)x;check(X2CoopRuntimeDetach(),"stage initializer reference uses original single-player code");}
    if(!path) {
      g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;g_ram[0x1fad]=(uint8_t)stage;g_ram[0x1fae]=0;g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;coop_checkpoint=0;
      check(interp_bridge_add_pre_opcode_hook(0x009fe9,coop_checkpoint_assist),"stage reset uses the original checkpoint loader");
      g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
    } else {
      /* HP0 prepares a team-wipe reset, not proof of a particular fatal hit.
       * The native death controller, decrement and loader produce retry. */
      coop_checkpoint=-1;
      if(stock)g_ram[X2_COOP_BODY+0x27]=0;else for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x27]=0;
    }
    unsigned elapsed=0,beam[2]={0},early_standing=0,missing_beam=0;
    for(;elapsed<2400;++elapsed) {
      frame(0);bool ready=g_ram[0x1fad]==stage && g_ram[0xd1]==4 && g_ram[0xd2]==4 && (!path || g_ram[0x1fb3]+1==lives);
      if(!stock && g_ram[0x1fad]==stage && g_ram[0xd1]==4 && g_ram[0xd2]==4 && X2CoopRuntimeActive()) {
        for(unsigned seat=0;seat<2;++seat) {
          const uint8_t *b=coop_hurt_body(seat);const X2CoopPlayer *p=&coop_context.players[seat];
          if(p->status==X2_COOP_ALIVE && b[2]==0x22) {
            ++beam[seat];
            if(p->character==X2_COOP_ZERO && b[0xe] && !p->zero_animation.valid)++missing_beam;
          }
        }
        early_standing+=coop_hurt_body(0)[2]==0x22 && coop_hurt_body(0)[3]<4 && coop_context.players[1].status==X2_COOP_ALIVE &&
            coop_hurt_body(1)[0xe] && coop_hurt_body(1)[2]!=0x22;
      }
      for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
        const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
        ready&=b[1]==2 && (b[0x27]&127) && !b[2] && (b[0x2b]&4) && (stock || (coop_context.players[seat].status==X2_COOP_ALIVE && !coop_context.players[seat].transport.phase));
      }
      if(ready)break;
    }
    check(elapsed<2400,"original stage initializer or one-life retry supplies both controlled grounded actors");
    if(!stock) {
      printf("Native party arrival: roster=%u path=%u beam=%u/%u early_standing=%u missing_zero=%u\n",
          coop_context.players[0].character,path,beam[0],beam[1],early_standing,missing_beam);
      check(beam[0] && beam[1] && !early_standing && !missing_beam,
          "both roster members finish native beam arrival without exposing an early standing partner");
    }
    for(unsigned tick=0;tick<12;++tick)frame(0);
    if(stock) {coop_stage_initial_weapon[path]=g_ram[X2_COOP_BODY+0x33];coop_stage_initial_aux[path]=coop_stage_aux_mask(0,true);}
    for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
      const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);unsigned mask=0;
      for(unsigned i=0;i<9;++i)if((stock?g_ram+X2_COOP_SHOTS+i*64:coop_hurt_owned_shot(seat,X2_COOP_SHOTS+i*64))[0])mask|=1u<<i;
      check(!mask && !b[0x35] && b[0x33]==coop_stage_initial_weapon[path],"both owners discard old native attacks/counts and match the original initial weapon");
      unsigned expected=coop_stage_initial_aux[path];if(!stock && coop_context.players[seat].character==X2_COOP_ZERO)expected&=~7u;
      check(coop_stage_aux_mask(seat,stock)==expected,"stage-owned auxiliary effects match the original initializer, with imported Zero armor excluded");
      if(!stock) {X2CoopPlayer *p=&coop_context.players[seat];X2ZeroCombat cleared={0};
        check(!p->shot_command && !p->weapon_lock && !memcmp(&p->zero_combat,&cleared,sizeof(cleared)),"native initialization clears private fire locks and every stale Zero combat phase");
        if(p->character==X2_COOP_ZERO)check(p->zero_animation.valid && b[0x6f]==0x49,"new stage selects the original idle graph rather than the previous attack pose cache");
      }
    }
    check(g_ram[0x1fb3]==lives-(path?1u:0u),"native initialization retains the original zero-or-one life contract");
    printf("Native stage reset: roster=%u path=%u stock=%u elapsed=%u stage=%u initial_weapon=%u aux=%04x lives=%u/%u\n",
        coop_context.players[0].character,path,stock,elapsed,stage,coop_stage_initial_weapon[path],coop_stage_initial_aux[path],g_ram[0x1fb3],lives);
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"native reset reference restores co-op attachment");
    else {
      coop_combat_replay("reinitialized private attacks/poses and native initial weapon survive actual rollback");
      frame(SNES_PAD_Y|(SNES_PAD_Y<<12));for(unsigned tick=0;tick<5;++tick)frame(0);
      for(unsigned seat=0;seat<2;++seat) {unsigned opaque=0;shot_picture(seat,&opaque);check(opaque==36,"first post-reset buster uses the native small projectile without old charged growth pixels");}
    }
  }
  check(RtlLoadSnapshotFromMemory(source,n),"stage reset restores its untouched original source");free(source);free(busy);
}
