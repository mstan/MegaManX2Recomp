/* DMG-017: the same two native bullets from one original owner or two co-op
 * owners must produce the same shared enemy HP/immunity history. */
static bool coop_shared_hit_observing;
static unsigned coop_shared_hit_actor,coop_shared_hit_responses,coop_shared_hit_requested_damage;
static void coop_shared_hit_observe(CpuState *cpu,uint32_t pc) {
  (void)pc;
  if(coop_shared_hit_observing && cpu->D==coop_shared_hit_actor) {
    ++coop_shared_hit_responses;
    unsigned value=cpu->A&255;if(value && value<128)coop_shared_hit_requested_damage+=value;
  }
}
static unsigned coop_hit_bullets(bool stock) {
  unsigned count=0;
  for(unsigned seat=0;seat<(stock?1u:2u);++seat)for(unsigned i=0;i<9;++i) {
    const uint8_t *b=stock?g_ram+X2_COOP_SHOTS+i*64:coop_hurt_owned_shot(seat,X2_COOP_SHOTS+i*64);
    count+=b[0]!=0;
  }
  return count;
}
static void coop_hit_frame(unsigned enemy,unsigned input,bool stock,bool aim) {
  const uint8_t *e=g_ram+enemy;unsigned box=coop_word(e+0x20);
  const uint8_t *eb=g_snes->cart->rom+0x30000+(box&32767);
  int ex=(int)coop_word(e+5)+(e[0x11]&64?-(int8_t)eb[0]:(int8_t)eb[0]);
  int ey=(int)coop_word(e+8)+(int8_t)eb[1];
  for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
    uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
    coop_place(body,coop_word(e+5)-80-seat*32,coop_word(body+8));body[0x28]=128;
    for(unsigned i=0;i<9;++i) {
      uint8_t *b=stock?g_ram+X2_COOP_SHOTS+i*64:coop_hurt_owned_shot(seat,X2_COOP_SHOTS+i*64);
      if(!b[0])continue;
      if(aim && coop_word(b+0x20)) {
        const uint8_t *sb=g_snes->cart->rom+0x30000+(coop_word(b+0x20)&32767);
        coop_place(b,(unsigned)(ex-(b[0x11]&64?-(int8_t)sb[0]:(int8_t)sb[0])),(unsigned)(ey-(int8_t)sb[1]));
      } else coop_place(b,coop_word(e+5)-128,coop_word(e+8));
    }
  }
  frame(input);
}
static void coop_shared_hit_check(const void *ready,size_t n,unsigned enemy) {
  uint8_t expected[96][3];unsigned reference_damage=0,reference_responses=0,reference_requested=0;
  check(interp_bridge_add_pre_opcode_hook(0x08dad7,coop_shared_hit_observe),"shared hit counts the actual original damage-response entry");
  for(unsigned lane=0;lane<3;++lane) {
    check(RtlLoadSnapshotFromMemory(ready,n),"shared enemy hit lane restores the same actual hostile");
    bool stock=lane==0;unsigned first=lane==2?1:0,initial=g_ram[enemy+0x27]&127;
    check(initial && !coop_hit_bullets(false),"real shared-hit source has positive native enemy HP and no supplied shots");
    if(stock)check(X2CoopRuntimeDetach(),"two-shot reference uses the original single-player collision path");
    for(unsigned tick=0;tick<24;++tick) {
      unsigned fire=tick==0?SNES_PAD_Y<<(first*12):tick==12?SNES_PAD_Y<<((stock?0:first^1)*12):0;
      coop_hit_frame(enemy,fire,stock,false);
    }
    printf("shared hit actual preparation: roster=%u lane=%u stock=%u first=%u bullets=%u enemyHP=%u/%u\n",
        coop_context.players[0].character,lane,stock,first,coop_hit_bullets(stock),g_ram[enemy+0x27]&127,initial);
    check(coop_hit_bullets(stock)==2 && (g_ram[enemy+0x27]&127)==initial,
        "two genuine native bullets wait away from the untouched original enemy");
    coop_item_probe_slot=~0u;coop_world_updates=0;unsigned drops=0,last=initial,replayed=0,immune_samples=0;
    coop_shared_hit_actor=enemy;coop_shared_hit_responses=coop_shared_hit_requested_damage=0;coop_shared_hit_observing=true;
    for(unsigned tick=0;tick<96;++tick) {
      unsigned world=coop_world_updates;
      do {coop_hit_frame(enemy,0,stock,true);}while(coop_world_updates==world);
      check(coop_world_updates==world+1,"shared hit samples align to actual single native world updates");
      unsigned raw_hp=g_ram[enemy+0x27],hp=raw_hp&127,hit_state=g_ram[enemy+0x28],cooldown=g_ram[enemy+0x30];
      immune_samples+=hp && ((raw_hp&128) || cooldown);
      if(stock && hp<last) {
        printf("native shared-hit response: world=%u HP=%u->%u actor26..3F=",tick+1,last,hp);
        for(unsigned i=0x26;i<0x40;++i)printf("%02x",g_ram[enemy+i]);puts("");
      }
      drops+=hp<last;last=hp;
      if(stock) {expected[tick][0]=(uint8_t)raw_hp;expected[tick][1]=(uint8_t)hit_state;expected[tick][2]=(uint8_t)cooldown;}
      else {
        if(raw_hp!=expected[tick][0] || hit_state!=expected[tick][1] || cooldown!=expected[tick][2])
          printf("shared hit mismatch: roster=%u lane=%u world=%u HPbyte=%u/%u hit=%u/%u cooldown=%u/%u\n",
              coop_context.players[0].character,lane,tick+1,raw_hp,expected[tick][0],hit_state,expected[tick][1],cooldown,expected[tick][2]);
        check(raw_hp==expected[tick][0] && hit_state==expected[tick][1] && cooldown==expected[tick][2],
            "two co-op attackers preserve original shared HP and immunity on every native world update");
        if(!replayed && hp<initial) {
          unsigned observed=coop_world_updates;coop_shared_hit_observing=false;
          coop_combat_replay("actual simultaneous native hits and shared enemy history survive rollback");
          coop_shared_hit_observing=true;coop_world_updates=observed;replayed=1;
        }
      }
    }
    coop_item_probe_slot=0;coop_shared_hit_observing=false;
    printf("shared enemy hit decision: roster=%u lane=%u stock=%u first=%u HP=%u->%u drops=%u native_damage=%u live_immunity_samples=%u responses=%u requested_damage=%u\n",
        coop_context.players[0].character,lane,stock,first,initial,last,drops,initial-last,immune_samples,coop_shared_hit_responses,coop_shared_hit_requested_damage);
    check(last<initial && drops,"actual offensive contact applies native damage without supplying a result");
    check(coop_shared_hit_responses && coop_shared_hit_requested_damage,"actual native damage processing is observed independently of actor death fields");
    if(initial>2)check(immune_samples,"actual live native immunity is exercised before comparing shared hit histories");
    if(stock) {
      reference_damage=initial-last;reference_responses=coop_shared_hit_responses;reference_requested=coop_shared_hit_requested_damage;
      check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"shared-hit original reference restores co-op attachment");
    } else check(replayed && initial-last==reference_damage && coop_shared_hit_responses==reference_responses &&
        coop_shared_hit_requested_damage==reference_requested,"both native attack orders retain original damage/response counts and real hit rollback");
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"shared enemy hit comparison restores the untouched encounter");
}
