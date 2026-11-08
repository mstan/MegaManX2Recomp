/* WPN-003: observe native entry/terminal exits before the co-op adapter can
 * project the other owner. These counters never influence guest execution. */
typedef struct CoopFirstScan {
  unsigned active,stock,enemy,allow_retry,pending[2],stack[2],immune[2],row[2],caller[2];
  unsigned entries[2],misses[2],spent[2],immune_spent[2],bad_retry,last_exit[2],zero_response[2],deflect_response[2],bad_return;
  unsigned return_check,return_pc,return_s,return_a,return_v,return_owner;
} CoopFirstScan;
static CoopFirstScan coop_first_scan;
static unsigned coop_first_return_missing;
static void coop_first_scan_observe(CpuState *cpu,uint32_t pc) {
  CoopFirstScan *q=&coop_first_scan;unsigned at=pc&65535;
  if(!q->active || cpu->D!=q->enemy)return;
  unsigned seat=q->stock?0:coop_context.current,anchor=q->stock?0:coop_context.anchor;
  if(at==0xd79a) {
    if(seat==anchor)q->allow_retry=0;
    else {q->bad_retry+=!q->allow_retry;q->allow_retry=0;}
    ++q->entries[seat];q->pending[seat]=1;q->stack[seat]=cpu->S;
    q->caller[seat]=((g_ram[(cpu->S+1)&65535]|(unsigned)g_ram[(cpu->S+2)&65535]<<8)+1)&65535;
    q->caller[seat]|=(unsigned)g_ram[(cpu->S+3)&65535]<<16;
    q->immune[seat]=(g_ram[q->enemy+0x27]&128)!=0 || g_ram[q->enemy+0x35]!=0;q->row[seat]=g_ram[q->enemy+0x28];return;
  }
  if(!q->pending[seat] || q->stack[seat]!=cpu->S)return;
  q->pending[seat]=0;q->last_exit[seat]=at;
  q->return_check=at!=0xd7d4;q->return_pc=at;q->return_s=cpu->S;q->return_a=cpu->A&255;q->return_v=cpu->_flag_V!=0;q->return_owner=seat;
  if(at==0xd7d4)++q->misses[seat];
  else {
    ++q->spent[seat];q->immune_spent[seat]+=q->immune[seat];
    unsigned shot=coop_word(g_ram+0x1f30);
    if(shot>=X2_COOP_SHOTS && shot<X2_COOP_SHOTS+X2_COOP_SHOT_BYTES && !((shot-X2_COOP_SHOTS)%64)) {
      size_t base=(cpu->DB&127)*32768u+(0xf3a4&32767u);
      if(base+q->row[seat]*2+2<=g_snes->cart->romImageSize) {
        const uint8_t *rom=g_snes->cart->rom;size_t at=base+coop_word(rom+base+q->row[seat]*2)+g_ram[shot+10];
        if(at<g_snes->cart->romImageSize){q->zero_response[seat]+=rom[at]==0;q->deflect_response[seat]+=rom[at]==128;}
      }
    }
  }
  if(seat==anchor)q->allow_retry=at==0xd7d4;
}
static void coop_first_scan_after(CpuState *cpu,uint32_t pc) {
  CoopFirstScan *q=&coop_first_scan;
  if(!q->active || !q->return_check || cpu->D!=q->enemy || (pc&65535)!=q->return_pc || cpu->S!=q->return_s)return;
  q->return_check=0;
  if((cpu->A&255)!=q->return_a || (cpu->_flag_V!=0)!=q->return_v) {
    ++q->bad_return;coop_first_return_missing=1;
    printf("Native first-contact caller mismatch: roster=%u stock=%u owner=%u exit=%04x caller=%06x native_A/V=%02x/%u returned_A/V=%02x/%u\n",coop_context.players[0].character,q->stock,q->return_owner,q->return_pc,q->caller[q->return_owner],q->return_a,q->return_v,cpu->A&255,cpu->_flag_V!=0);
  }
}
static void coop_first_scan_register_after(void) {
  const unsigned pcs[]={0xd962,0xda14,0xda6e,0xda71,0xda97,0xda9a,0xdb78};
  for(unsigned i=0;i<sizeof(pcs)/sizeof(pcs[0]);++i)check(interp_bridge_add_pre_opcode_hook(0x080000|pcs[i],coop_first_scan_after),"native caller return observation registers after the ownership adapter");
}
static void coop_first_scan_register(void) {
  const unsigned pcs[]={0xd79a,0xd7d4,0xd962,0xda14,0xda6e,0xda71,0xda97,0xda9a,0xdb78};
  for(unsigned i=0;i<sizeof(pcs)/sizeof(pcs[0]);++i)check(interp_bridge_add_pre_opcode_hook(0x080000|pcs[i],coop_first_scan_observe),"native first-contact observer registers before ownership projection");
}
static void coop_first_shot_model(uint8_t out[2][12],bool stock,int shooter) {
  static const unsigned fields[]={0,1,2,3,10,0x20,0x21,0x1a,0x1b,0x1c,0x1d,0x30};
  memset(out,0,24);
  /* Native scan order is world-owner pool, then counterpart after a miss;
   * chronological launch order cannot choose the first-contact winner. */
  for(unsigned order=0;order<(shooter<0?2u:1u);++order) {
    const uint8_t *b=stock?g_ram+X2_COOP_SHOTS+order*64:coop_hurt_owned_shot(shooter<0?coop_context.anchor^order:(unsigned)shooter,X2_COOP_SHOTS);
    if(b[0])for(unsigned k=0;k<12;++k)out[order][k]=b[fields[k]];
  }
}
/* DMG-017: the same two native bullets from one original owner or two co-op
 * owners must produce the same shared enemy HP/immunity history. */
static unsigned coop_hit_bullets(bool stock) {
  unsigned count=0;
  for(unsigned seat=0;seat<(stock?1u:2u);++seat)for(unsigned i=0;i<9;++i) {
    const uint8_t *b=stock?g_ram+X2_COOP_SHOTS+i*64:coop_hurt_owned_shot(seat,X2_COOP_SHOTS+i*64);
    count+=b[0]!=0;
  }
  return count;
}
static void coop_hit_place(unsigned enemy,bool stock,bool aim) {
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
}
static void coop_hit_frame(unsigned enemy,unsigned input,bool stock,bool aim) {
  coop_hit_place(enemy,stock,aim);frame(input);
}
static void coop_shared_hit_check(const void *ready,size_t n,unsigned enemy) {
  uint8_t expected[96][4],shot_expected[96][2][12];unsigned reference_damage=0;
  bool first_contact=getenv("MMX2_FIRST_CONTACT_PROBE")!=NULL;
  unsigned weapon=getenv("MMX2_FIRST_CONTACT_WEAPON")?(unsigned)atoi(getenv("MMX2_FIRST_CONTACT_WEAPON")):0;
  check(!weapon || (first_contact && weapon==2 && g_ram[enemy+10]==0x11 && g_ram[enemy+0x28]==2),"reflection uses the actual initialized class11/row2 target");
  for(unsigned lane=0;lane<3;++lane) {
    check(RtlLoadSnapshotFromMemory(ready,n),"shared enemy hit lane restores the same actual hostile");
    bool stock=lane==0;unsigned first=lane==2?1:0,initial=g_ram[enemy+0x27]&127;
    check(initial && !coop_hit_bullets(false),"real shared-hit source has positive native enemy HP and no supplied shots");
    if(weapon) {
      unsigned anchor=coop_context.anchor;
      for(unsigned seat=0;seat<2;++seat) {
        check(X2CoopContextSelect(&coop_context,g_ram,seat),"reflection prerequisite selects each actual owner inventory");
        g_ram[X2_COOP_ENERGY]=0;g_ram[X2_COOP_ENERGY+1]=0xdc;
        g_ram[X2_COOP_BODY+0x33]=(uint8_t)weapon;g_ram[X2_COOP_BODY+0x67]=g_snes->cart->rom[0x32f56+weapon/2];
      }
      check(X2CoopContextSelect(&coop_context,g_ram,anchor),"reflection prerequisite restores world ownership");
    }
    if(stock){check(X2CoopRuntimeDetach(),"two-shot reference uses the original single-player collision path");if(first_contact)X2CoopControllerSetRoutingEnabled(true);}
    for(unsigned tick=0;tick<24;++tick) {
      unsigned fire=tick==0?SNES_PAD_Y<<(first*12):!weapon && tick==12?SNES_PAD_Y<<((stock?0:first^1)*12):0;
      coop_hit_frame(enemy,fire,stock,false);
    }
    printf("shared hit actual preparation: roster=%u lane=%u stock=%u first=%u bullets=%u enemyHP=%u/%u\n",
        coop_context.players[0].character,lane,stock,first,coop_hit_bullets(stock),g_ram[enemy+0x27]&127,initial);
    check(coop_hit_bullets(stock)==(weapon?1u:2u) && (g_ram[enemy+0x27]&127)==initial,
        "genuine native projectiles wait away from the untouched original enemy under the supported original fire schedule");
    coop_item_probe_slot=~0u;coop_world_updates=0;unsigned drops=0,last=initial,replayed=0,immune_samples=0,blocked_samples=0;
    memset(&coop_first_scan,0,sizeof(coop_first_scan));coop_first_scan.active=first_contact;coop_first_scan.stock=stock;coop_first_scan.enemy=enemy;
    for(unsigned tick=0;tick<96;++tick) {
      unsigned world=coop_world_updates;
      do {coop_hit_frame(enemy,0,stock,true);}while(coop_world_updates==world);
      check(coop_world_updates==world+1,"shared hit samples align to actual single native world updates");
      /* Original03:B62B sets the live boss flash/invulnerability timer35 to
       *3C;03:B505 decrements it. Byte28 selects the damage-response table. */
      unsigned raw_hp=g_ram[enemy+0x27],hp=raw_hp&127,hit_state=g_ram[enemy+0x28],cooldown=g_ram[enemy+0x35];
      if(weapon)for(unsigned order=0;order<2;++order) {
        const uint8_t *p=stock?g_ram+X2_COOP_SHOTS+order*64:coop_hurt_owned_shot(coop_context.anchor^order,X2_COOP_SHOTS);
        blocked_samples+=p[0] && p[1]==4 && p[0x30];
      }
      if(first_contact) {
        uint8_t model[2][12];coop_first_shot_model(model,stock,weapon?(int)first:-1);
        if(stock)memcpy(shot_expected[tick],model,sizeof(model));
        else if(memcmp(shot_expected[tick],model,sizeof(model))) {
          printf("Native first-contact projectile mismatch: roster=%u lane=%u world=%u\n",coop_context.players[0].character,lane,tick+1);
          for(unsigned owner=0;owner<2;++owner){printf("native scan-order model %u expected/actual:",owner);for(unsigned k=0;k<12;++k)printf(" %02x/%02x",shot_expected[tick][owner][k],model[owner][k]);puts("");}
          same(shot_expected[tick],sizeof(model),model,sizeof(model),"native projectile reaction/lifecycle/velocity matches the original opportunity");
        }
      }
      immune_samples+=hp && ((raw_hp&128) || cooldown);
      if(stock && hp<last) {
        printf("native shared-hit response: world=%u HP=%u->%u actor26..3F=",tick+1,last,hp);
        for(unsigned i=0x26;i<0x40;++i)printf("%02x",g_ram[enemy+i]);puts("");
      }
      drops+=hp<last;last=hp;
      if(stock) {expected[tick][0]=(uint8_t)raw_hp;expected[tick][1]=(uint8_t)hit_state;expected[tick][2]=(uint8_t)cooldown;expected[tick][3]=g_ram[enemy+1];}
      else {
        if(raw_hp!=expected[tick][0] || hit_state!=expected[tick][1] || cooldown!=expected[tick][2] || g_ram[enemy+1]!=expected[tick][3])
          printf("shared hit mismatch: roster=%u lane=%u world=%u HPbyte=%u/%u hit=%u/%u cooldown=%u/%u\n",
              coop_context.players[0].character,lane,tick+1,raw_hp,expected[tick][0],hit_state,expected[tick][1],cooldown,expected[tick][2]);
        check(raw_hp==expected[tick][0] && hit_state==expected[tick][1] && cooldown==expected[tick][2] && g_ram[enemy+1]==expected[tick][3],
            "two co-op attackers preserve original shared HP and immunity on every native world update");
        if(!replayed && (hp<initial || blocked_samples)) {
          unsigned observed=coop_world_updates;
          coop_first_scan.active=0;
          coop_combat_replay("actual simultaneous native hits and shared enemy history survive rollback");
          coop_first_scan.active=first_contact;
          coop_world_updates=observed;replayed=1;
        }
      }
    }
    coop_first_scan.active=0;
    if(first_contact) {
      printf("Native first-contact decision: roster=%u lane=%u stock=%u entries=%u/%u misses=%u/%u spent=%u/%u immune_spent=%u/%u bad_retry=%u exits=%04x/%04x zero=%u/%u deflect80=%u/%u blocked_samples=%u bad_return=%u\n",coop_context.players[0].character,lane,stock,coop_first_scan.entries[0],coop_first_scan.entries[1],coop_first_scan.misses[0],coop_first_scan.misses[1],coop_first_scan.spent[0],coop_first_scan.spent[1],coop_first_scan.immune_spent[0],coop_first_scan.immune_spent[1],coop_first_scan.bad_retry,coop_first_scan.last_exit[0],coop_first_scan.last_exit[1],coop_first_scan.zero_response[0],coop_first_scan.zero_response[1],coop_first_scan.deflect_response[0],coop_first_scan.deflect_response[1],blocked_samples,coop_first_scan.bad_return);
      check(!coop_first_scan.bad_retry && coop_first_scan.spent[0]+coop_first_scan.spent[1],"real native hits consume their first-contact opportunity; counterpart scans follow only actual misses");
    }
    coop_item_probe_slot=0;
    printf("shared enemy hit decision: roster=%u lane=%u stock=%u first=%u HP=%u->%u drops=%u native_damage=%u live_immunity_samples=%u\n",
        coop_context.players[0].character,lane,stock,first,initial,last,drops,initial-last,immune_samples);
    if(weapon)check(last==initial && !drops && blocked_samples && coop_first_scan.deflect_response[0]+coop_first_scan.deflect_response[1],"actual native80 deflection blocks the projectile without damaging the enemy or supplying reaction flags");
    else check(last<initial && drops,"actual offensive contact applies native damage without supplying a result");
    if(initial>2)check(immune_samples,"actual live native immunity is exercised before comparing shared hit histories");
    if(stock) {
      reference_damage=initial-last;
      check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"shared-hit original reference restores co-op attachment");
    } else check(replayed && initial-last==reference_damage,"both native attack orders retain original damage and hit-state history with real rollback");
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"shared enemy hit comparison restores the untouched encounter");
}
