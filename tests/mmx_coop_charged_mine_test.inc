/* WPN-027 remaining functional checks. Reuse the native initialized hostile,
 * charge clock observation, nine-slot model and positive contact positioning.
 * Existing E113 pictures/R refusal are not repeated. */
static void coop_charged_mine_check(const void *ready,size_t n,unsigned enemy) {
  enum { TICKS=512 };
  CoopMineSample expected[TICKS];uint8_t hp_expected[TICKS][2],counter_expected[TICKS][2];
  unsigned caster=coop_context.players[0].character==X2_COOP_X?0:1;
  for(unsigned contact=0;contact<3;++contact)for(unsigned lane=0;lane<2;++lane) {
    bool stock=!lane;
    check(RtlLoadSnapshotFromMemory(ready,n),"charged Mine restores the actual initialized hostile and original RNG");
    coop_mine_prepare();coop_charged_native_armor();
    if(stock) {
      check(X2CoopContextSelect(&coop_context,g_ram,caster),"charged Mine original projects the same X owner");
      coop_context.anchor=(uint8_t)caster;check(X2CoopRuntimeDetach(),"charged Mine functional control uses detached original code");
    }
    unsigned shift=stock?0:caster*12;
    uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
    unsigned updates=0;
    while(updates<600 && !coop_charged_native_ready(body,14)) {
      for(unsigned seat=0;seat<(stock?1u:2u);++seat)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
      coop_charged_native_frame(SNES_PAD_Y<<shift,14);++updates;
      body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
    }
    printf("Charged Mine functional hold: roster=%u stock=%u contact=%u updates=%u charge=%u/%u\n",coop_context.players[0].character,stock,contact,updates,body[0x57],body[0x58]);
    check(coop_charged_native_ready(body,14),"real held Fire reaches native charged Mine readiness");
    X2CoopContextCapture(&coop_context,g_ram);
    uint8_t other_energy[X2_COOP_ENERGY_BYTES];
    if(!stock)memcpy(other_energy,coop_context.players[caster^1].energy,sizeof(other_energy));
    unsigned actor_hp=body[0x27]&127,hurt=0,recoil=0,lives=g_ram[0x1fb3];
    unsigned initial=g_ram[enemy+0x27]&127,min_hp=initial,live=0,charged=0,retired=0,mismatch=0,first=~0u,replayed=0;
    for(unsigned tick=0;tick<TICKS;++tick) {
      unsigned prior=coop_item_probe_slot,world=coop_world_updates,hardware=0;coop_item_probe_slot=~0u;
      do {
        body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
        for(unsigned seat=0;seat<(stock?1u:2u);++seat)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
        if(contact==2 && tick>=16 && tick<88 && !hurt) {
          coop_place(body,coop_word(g_ram+enemy+5),coop_word(g_ram+enemy+8)+14);
          memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);body[0x28]=0;
        }
        if(contact==1 && tick==16)coop_hit_frame(enemy,0,stock,true);else frame(0);
        ++hardware;
      }while(coop_world_updates==world && hardware<16);
      coop_item_probe_slot=prior;
      if(coop_world_updates!=world+1)check(false,"charged Mine response samples one actual native world update");
      /* A native pass may suspend with either owner projected. Never keep a
       * private-body pointer across a frame or rollback ownership swap. */
      body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
      CoopMineSample actual=coop_mine_sample(caster,stock);
      hurt|=(body[0x27]&127)<actor_hp;recoil+=body[2]==0x0e;
      unsigned hp=g_ram[enemy+0x27]&127;if(hp<min_hp)min_hp=hp;
      live+=actual.mask!=0;retired+=tick>=384 && !actual.mask;
      for(unsigned slot=0;slot<9;++slot)if((actual.mask&(1u<<slot)) && actual.shot[slot][10]==0x16)++charged;
      if(stock){expected[tick]=actual;hp_expected[tick][0]=(uint8_t)hp;hp_expected[tick][1]=g_ram[enemy+1];counter_expected[tick][0]=body[0x35];counter_expected[tick][1]=body[0x7d];}
      else if(memcmp(&actual,&expected[tick],sizeof(actual)) || hp!=hp_expected[tick][0] || g_ram[enemy+1]!=hp_expected[tick][1] || body[0x35]!=counter_expected[tick][0] || body[0x7d]!=counter_expected[tick][1]) {
        if(first==~0u) {
          first=tick;printf("Charged Mine functional mismatch: roster=%u contact=%u world=%u mask=%03x/%03x energy=%04x/%04x HP=%u/%u\n",coop_context.players[0].character,contact,tick+1,actual.mask,expected[tick].mask,actual.energy,expected[tick].energy,hp,hp_expected[tick][0]);
          printf("Charged Mine owner counter observation: world=%u 35=%u/%u 7d=%u/%u current=%u anchor=%u\n",tick+1,body[0x35],counter_expected[tick][0],body[0x7d],counter_expected[tick][1],coop_context.current,coop_context.anchor);
          for(unsigned slot=0;slot<9;++slot)for(unsigned k=0;k<24;++k)if(actual.shot[slot][k]!=expected[tick].shot[slot][k])printf("Charged Mine model difference: slot=%u field_index=%u original=%02x private=%02x\n",slot,k,expected[tick].shot[slot][k],actual.shot[slot][k]);
        }
        ++mismatch;
      }
      if(!stock && (tick==24 || tick==384)) {
        unsigned observed=coop_world_updates;coop_combat_replay("charged Mine active/contact/retired state retains its exact native future across rollback");coop_world_updates=observed;++replayed;
      }
    }
    printf("Charged Mine functional decision: roster=%u stock=%u caster=%u contact=%u live=%u class16=%u retired=%u HP=%u/%u mismatch=%u replayed=%u\n",coop_context.players[0].character,stock,caster,contact,live,charged,retired,initial,min_hp,mismatch,replayed);
    /* 08:E5E6 retires on native visibility loss; a contact-positioned Mine
     * may remain in this bounded arena. Require natural free-flight retirement
     * and exact original presence/response history for the contact lane. */
    check(live && charged && (contact || retired),"actual charged Mine emits its native family with original retirement behavior");
    if(contact==2) {
      printf("Charged Mine native hurt: roster=%u stock=%u HP=%u/%u hurt=%u recoil=%u lives=%u/%u\n",coop_context.players[0].character,stock,actor_hp,body[0x27]&127,hurt,recoil,g_ram[0x1fb3],lives);
      check(hurt && recoil && g_ram[0x1fb3]==lives,"charged Mine cancellation comparison reaches genuine native hurt without a death/retry");
    }
    if(contact==1)check(initial>8 && min_hp>0 && min_hp<initial,"actual charged Mine contact damages the real native hostile");
    check(!mismatch,"either X seat preserves original charged Mine models, reserve, enemy damage and lifecycle");
    if(contact!=1) {
      coop_charged_native_frame(SNES_PAD_R<<shift,14);
      for(unsigned tick=0;tick<3;++tick)coop_charged_native_frame(0,14);
      body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
      printf("Charged Mine retired switch: roster=%u stock=%u contact=%u weapon=%u counters=%u/%u\n",coop_context.players[0].character,stock,contact,body[0x33],body[0x35],body[0x7d]);
      check(!body[0x33] && !body[0x35] && !body[0x7d],"native charged Mine retirement releases its owner counters and actual shoulder selection");
    }
    if(!stock) {
      X2CoopContextCapture(&coop_context,g_ram);
      check(!memcmp(other_energy,coop_context.players[caster^1].energy,sizeof(other_energy)) && !coop_mine_sample(caster^1,false).mask,"charged Mine damage/retirement preserve counterpart inventory and its empty pool");
      if(contact==1) {
        check(coop_mine_sample(caster,false).mask && coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,"withdrawal starts with a genuinely active charged Mine and two living actors");
        uint8_t personal[X2_COOP_ENERGY_BYTES];memcpy(personal,coop_context.players[caster].energy,sizeof(personal));
        for(unsigned tick=0;tick<90;++tick) {
          coop_hurt_body(0)[0x28]=coop_hurt_body(1)[0x28]=128;coop_charged_native_frame(SNES_PAD_SELECT<<(caster*12),14);
        }
        X2CoopContextCapture(&coop_context,g_ram);
        printf("Charged Mine native withdrawal: roster=%u caster=%u status=%u/%u phase=%u pool=%03x anchor=%u lives=%u/%u\n",coop_context.players[0].character,caster,coop_context.players[0].status,coop_context.players[1].status,coop_context.players[caster].transport.phase,coop_mine_sample(caster,false).mask,coop_context.anchor,g_ram[0x1fb3],lives);
        check(coop_context.players[caster].status==X2_COOP_ABSENT && coop_context.players[caster^1].status==X2_COOP_ALIVE && coop_context.anchor==(caster^1) && !coop_mine_sample(caster,false).mask && !memcmp(personal,coop_context.players[caster].energy,sizeof(personal)) && !memcmp(other_energy,coop_context.players[caster^1].energy,sizeof(other_energy)) && g_ram[0x1fb3]==lives,"actual charged Mine withdrawal clears only its owner pool and retains both reserves, survivor and team lives");
        coop_combat_replay("charged Mine withdrawal and native owner cleanup survive actual rollback");
      }
    }
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"charged Mine original control restores co-op");
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"charged Mine restores untouched source gameplay");
}
