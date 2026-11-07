/* WPN-027 remaining functional checks. Reuse the native initialized hostile,
 * charge clock observation, nine-slot model and positive contact positioning.
 * Existing E113 pictures/R refusal are not repeated. */
static void coop_charged_mine_check(const void *ready,size_t n,unsigned enemy) {
  enum { TICKS=512 };
  CoopMineSample expected[TICKS];uint8_t hp_expected[TICKS][2];
  unsigned caster=coop_context.players[0].character==X2_COOP_X?0:1;
  for(unsigned contact=0;contact<2;++contact)for(unsigned lane=0;lane<2;++lane) {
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
      body[0x28]=128;coop_charged_native_frame(SNES_PAD_Y<<shift,14);++updates;
    }
    printf("Charged Mine functional hold: roster=%u stock=%u contact=%u updates=%u charge=%u/%u\n",coop_context.players[0].character,stock,contact,updates,body[0x57],body[0x58]);
    check(coop_charged_native_ready(body,14),"real held Fire reaches native charged Mine readiness");
    X2CoopContextCapture(&coop_context,g_ram);
    uint8_t other_energy[X2_COOP_ENERGY_BYTES];
    if(!stock)memcpy(other_energy,coop_context.players[caster^1].energy,sizeof(other_energy));
    unsigned initial=g_ram[enemy+0x27]&127,min_hp=initial,live=0,charged=0,retired=0,mismatch=0,first=~0u,replayed=0;
    for(unsigned tick=0;tick<TICKS;++tick) {
      unsigned prior=coop_item_probe_slot,world=coop_world_updates,hardware=0;coop_item_probe_slot=~0u;
      do {
        body[0x28]=128;
        if(contact && tick==16)coop_hit_frame(enemy,0,stock,true);else frame(0);
        ++hardware;
      }while(coop_world_updates==world && hardware<16);
      coop_item_probe_slot=prior;
      if(coop_world_updates!=world+1)check(false,"charged Mine response samples one actual native world update");
      CoopMineSample actual=coop_mine_sample(caster,stock);
      unsigned hp=g_ram[enemy+0x27]&127;if(hp<min_hp)min_hp=hp;
      live+=actual.mask!=0;retired+=tick>=384 && !actual.mask;
      for(unsigned slot=0;slot<9;++slot)if((actual.mask&(1u<<slot)) && actual.shot[slot][10]==0x16)++charged;
      if(stock){expected[tick]=actual;hp_expected[tick][0]=(uint8_t)hp;hp_expected[tick][1]=g_ram[enemy+1];}
      else if(memcmp(&actual,&expected[tick],sizeof(actual)) || hp!=hp_expected[tick][0] || g_ram[enemy+1]!=hp_expected[tick][1]) {
        if(first==~0u) {
          first=tick;printf("Charged Mine functional mismatch: roster=%u contact=%u world=%u mask=%03x/%03x energy=%04x/%04x HP=%u/%u\n",coop_context.players[0].character,contact,tick+1,actual.mask,expected[tick].mask,actual.energy,expected[tick].energy,hp,hp_expected[tick][0]);
          for(unsigned slot=0;slot<9;++slot)for(unsigned k=0;k<24;++k)if(actual.shot[slot][k]!=expected[tick].shot[slot][k])printf("Charged Mine model difference: slot=%u field_index=%u original=%02x private=%02x\n",slot,k,expected[tick].shot[slot][k],actual.shot[slot][k]);
        }
        ++mismatch;
      }
      if(!stock && (tick==24 || tick==384)) {
        unsigned observed=coop_world_updates;coop_combat_replay("charged Mine active/contact/retired state retains its exact native future across rollback");coop_world_updates=observed;++replayed;
      }
    }
    printf("Charged Mine functional decision: roster=%u stock=%u caster=%u contact=%u live=%u class16=%u retired=%u HP=%u/%u mismatch=%u replayed=%u\n",coop_context.players[0].character,stock,caster,contact,live,charged,retired,initial,min_hp,mismatch,replayed);
    /* 08:E5E6 retires on native visibility loss; a contact-stopped Mine
     * may remain in this bounded arena. Require natural free-flight retirement
     * and exact original presence/response history for the contact lane. */
    check(live && charged && (contact || retired),"actual charged Mine emits its native family with original retirement behavior");
    if(contact)check(initial>8 && min_hp>0 && min_hp<initial,"actual charged Mine contact damages the real native hostile");
    check(!mismatch,"either X seat preserves original charged Mine models, reserve, enemy damage and lifecycle");
    if(!stock) {
      X2CoopContextCapture(&coop_context,g_ram);
      check(!memcmp(other_energy,coop_context.players[caster^1].energy,sizeof(other_energy)) && !coop_mine_sample(caster^1,false).mask,"charged Mine damage/retirement preserve counterpart inventory and its empty pool");
    }
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"charged Mine original control restores co-op");
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"charged Mine restores untouched source gameplay");
}
