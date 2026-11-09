static CoopMineSample coop_charged_contact_sample(unsigned caster,bool stock,unsigned weapon) {
  CoopMineSample sample=coop_mine_sample(caster,stock);
  const uint8_t *energy=stock || caster==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[caster].energy;
  sample.energy=(uint16_t)(coop_word(energy+weapon-2)&0x3fff);return sample;
}
enum {COOP_CHARGED_CONTACT_TICKS=512};
/* A hardware frame can stop inside the native world update. Observe the
 * CE73..CF4E interval. Free-flight approaches use its entry; Chain/Burner
 * use the actual offensive overlap entry after their owned update. */
static struct {
  unsigned active,pending,complete,starts,enemy,caster,stock,weapon,approached,scan_snapshot;
  CoopMineSample sample[COOP_CHARGED_CONTACT_TICKS];
  uint8_t hp[COOP_CHARGED_CONTACT_TICKS],mode[COOP_CHARGED_CONTACT_TICKS],counters[COOP_CHARGED_CONTACT_TICKS][2];
} coop_charged_contact;
static bool coop_charged_post_update_approach(CpuState *cpu) {
  unsigned caster=coop_charged_contact.caster,enemy=coop_charged_contact.enemy;
  bool stock=coop_charged_contact.stock!=0,chain=coop_charged_contact.weapon==12;
  if(cpu->D!=enemy || (!stock && coop_context.current!=caster) || (cpu->DB&127)!=6 ||
      cpu->X<X2_COOP_SHOTS || cpu->X>=X2_COOP_SHOTS+X2_COOP_SHOT_BYTES || (cpu->X-X2_COOP_SHOTS)%64)return false;
  unsigned caller=((g_ram[(cpu->S+1)&65535]+((unsigned)g_ram[(cpu->S+2)&65535]<<8)+1)&65535)|
      ((unsigned)g_ram[(cpu->S+3)&65535]<<16);
  const uint8_t *body=g_ram+X2_COOP_BODY,*a=g_ram+cpu->X,*rom=g_snes->cart->rom;
  uint8_t *e=g_ram+enemy;
  /* D7B6 admits only an actual offensive30=0 shot, then D7BB calls D865.
   * Burner B0CD/B10C supplies BA39 and its genuine5C/5E owner. Charged
   * Chain01:A6CE clears30 and installs BA17 before mode2; A733 then runs
   * its native flight. Do not move either creator or projectile, and do not
   * align before that update can change the actual tip position. */
  if((caller&0x7fffff)!=0x08d7bf || (!chain && body[2]!=0x5c && body[2]!=0x5e) ||
      !a[0] || a[1]!=2 || a[10]!=(chain?0x15:0x17) || a[0x30] || coop_word(a+0x20)!=(chain?0xba17:0xba39) ||
      !e[0] || e[0x28]!=0x16 || !coop_word(e+0x20))return false;
  const uint8_t *eb=rom+0x30000+(coop_word(e+0x20)&32767),*ab=rom+0x30000+(coop_word(a+0x20)&32767);
  int ax=(int)coop_word(a+5)+(a[0x11]&64?-(int8_t)ab[0]:(int8_t)ab[0]),ay=(int)coop_word(a+8)+(int8_t)ab[1];
  int x=ax-(e[0x11]&64?-(int8_t)eb[0]:(int8_t)eb[0]),y=ay-(int8_t)eb[1];
  printf("Native charged %s contact entry: stock=%u roster=%u caster=%u world=%u caller=%06x action=%02x/%02x aura=%04x box=%04x target=%04x/%04x response_row=%02x target_xy=%u,%u approach=%d,%d\n",
      chain?"Chain":"Burner",stock,coop_context.players[0].character,caster,coop_charged_contact.complete,caller,body[2],body[3],cpu->X,coop_word(a+0x20),
      enemy,coop_word(e+0x20),e[0x28],coop_word(e+5),coop_word(e+8),x,y);
  /* D875..D88B next reads these two actual positions; D8BD..D93A applies
   * exactly the signed offsets above. Change only this existing enemy's XY.
   * Native03:AAE7 installs row0x16;06:F3A4 gives delta0337, class15
   * response01 and class17 response06. Native overlap/damage decide. */
  coop_place(e,(unsigned)x,(unsigned)y);return true;
}
static bool coop_charged_silk_approach(void) {
  unsigned caster=coop_charged_contact.caster,pieces=0,flight=0;bool stock=coop_charged_contact.stock!=0;
  for(unsigned i=0;i<9;++i) {
    const uint8_t *a=stock?g_ram+X2_COOP_SHOTS+i*64:coop_hurt_owned_shot(caster,X2_COOP_SHOTS+i*64);
    if(!a[0] || a[10]!=0x20 || a[0x38]!=2)continue;++pieces;
    /* Actual A413 release selects04. A247's native first update clears30,
     * initializes real flight and debits the native reserve. A held collector
     * or an uninitialized descriptor is not a damage prerequisite. */
    flight+=a[1]==2 && a[2]==4 && a[3]==1 && !a[0x30] && coop_word(a+0x20)!=0;
  }
  if(pieces!=8 || !flight)return false;
  printf("Native charged Silk contact prerequisite: roster=%u stock=%u caster=%u world=%u material=%u native_pieces=%u flight=%u target=%04x\n",
      coop_context.players[0].character,stock,caster,coop_charged_contact.complete,g_ram[0x1f1b],pieces,flight,coop_charged_contact.enemy);
  coop_hit_place(coop_charged_contact.enemy,stock,true);return true;
}
static void coop_charged_contact_observe(CpuState *cpu,uint32_t pc) {
  if(!coop_charged_contact.active || coop_charged_contact.complete>=COOP_CHARGED_CONTACT_TICKS)return;
  if((pc&0x7fffff)==0x08d79a) {
    if(coop_charged_contact.weapon!=16 || coop_charged_contact.scan_snapshot || cpu->D!=coop_charged_contact.enemy)return;
    unsigned live=0;
    for(unsigned i=0;i<9;++i) {
      const uint8_t *a=g_ram+X2_COOP_SHOTS+i*64;
      live+=a[0] && a[10]==0x17;
    }
    if(!live)return;
    /* Observe before D79A's HP/30/0E exits. Do not reuse any D865 admission
     * predicate: this snapshot must also explain why native never calls it. */
    coop_charged_contact.scan_snapshot=1;
    unsigned caller=((g_ram[(cpu->S+1)&65535]+((unsigned)g_ram[(cpu->S+2)&65535]<<8)+1)&65535)|
        ((unsigned)g_ram[(cpu->S+3)&65535]<<16);
    const uint8_t *b=g_ram+X2_COOP_BODY,*e=g_ram+coop_charged_contact.enemy;
    const uint8_t *owner=coop_charged_contact.stock?b:coop_hurt_body(coop_charged_contact.caster);
    printf("Native charged Burner first target scan: stock=%u roster=%u caster=%u current=%u anchor=%u world=%u pending=%u DB=%02x D=%04x X=%04x S=%04x caller=%06x action=%02x/%02x body6e=%02x caster_action=%02x/%02x caster6e=%02x limit1f40=%04x target=%02x/%02x/%02x/%02x HP27=%02x flag30=%02x visible0e=%02x row28=%02x box=%04x xy=%u,%u\n",
        coop_charged_contact.stock,coop_context.players[0].character,coop_charged_contact.caster,coop_context.current,coop_context.anchor,
        coop_charged_contact.complete,coop_charged_contact.pending,cpu->DB,cpu->D,cpu->X,cpu->S,caller,
        b[2],b[3],b[0x6e],owner[2],owner[3],owner[0x6e],coop_word(g_ram+0x1f40),
        e[0],e[1],e[2],e[3],e[0x27],e[0x30],e[0x0e],e[0x28],coop_word(e+0x20),coop_word(e+5),coop_word(e+8));
    for(unsigned i=0;i<9;++i) {
      const uint8_t *a=g_ram+X2_COOP_SHOTS+i*64;
      if(a[0] && a[10]==0x17)printf("Native charged Burner first scan aura: slot=%04x state=%02x/%02x/%02x/%02x class=%02x flag30=%02x box=%04x xy=%u,%u\n",
          X2_COOP_SHOTS+i*64,a[0],a[1],a[2],a[3],a[10],a[0x30],coop_word(a+0x20),coop_word(a+5),coop_word(a+8));
    }
  } else if((pc&0x7fffff)==0x08d865) {
    if((coop_charged_contact.weapon==12 || coop_charged_contact.weapon==16) && coop_charged_contact.pending && !coop_charged_contact.approached &&
        coop_charged_post_update_approach(cpu))coop_charged_contact.approached=1;
  } else if((pc&0x7fffff)==0x00ce73) {
    check(!coop_charged_contact.pending,"charged contact begins one actual native world interval");
    coop_charged_contact.pending=1;++coop_charged_contact.starts;
    if(coop_charged_contact.weapon==6) {
      if(!coop_charged_contact.approached && coop_charged_silk_approach())coop_charged_contact.approached=1;
    } else if(coop_charged_contact.weapon!=12 && coop_charged_contact.weapon!=16) {
      if(coop_charged_contact.complete==16)
        coop_hit_place(coop_charged_contact.enemy,coop_charged_contact.stock,true);
    }
  } else if((pc&0x7fffff)==0x00cf4e && coop_charged_contact.pending) {
    unsigned caster=coop_charged_contact.caster,tick=coop_charged_contact.complete;bool stock=coop_charged_contact.stock!=0;
    const uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
    coop_charged_contact.sample[tick]=coop_charged_contact_sample(caster,stock,coop_charged_contact.weapon);
    coop_charged_contact.hp[tick]=g_ram[coop_charged_contact.enemy+0x27]&127;
    coop_charged_contact.mode[tick]=g_ram[coop_charged_contact.enemy+1];
    coop_charged_contact.counters[tick][0]=body[0x35];coop_charged_contact.counters[tick][1]=body[0x7d];
    coop_charged_contact.pending=0;++coop_charged_contact.complete;
  }
}
/* WPN-027 remaining functional checks. Reuse the native initialized hostile,
 * charge clock observation, nine-slot model and positive contact positioning.
 * Existing E113 pictures/R refusal are not repeated. */
static void coop_charged_mine_check(const void *ready,size_t n,unsigned enemy) {
  enum { TICKS=COOP_CHARGED_CONTACT_TICKS };
  CoopMineSample expected[TICKS];uint8_t hp_expected[TICKS][2],counter_expected[TICKS][2];
  unsigned caster=coop_context.players[0].character==X2_COOP_X?0:1;
  const char *requested=getenv("MMX2_CHARGED_CONTACT_WEAPON");
  unsigned weapon=requested?(unsigned)atoi(requested):14,family=weapon==6?0x20:15+weapon/2;
  check(weapon==6 || weapon==8 || weapon==10 || weapon==12 || weapon==14 || weapon==16,"charged hostile contact reuses only native Silk, Wheel, Slicer, Chain, Mine or Burner");
  bool damage_only=weapon!=14;
  if(damage_only)check(interp_bridge_add_pre_opcode_hook(0x00ce73,coop_charged_contact_observe) &&
      interp_bridge_add_pre_opcode_hook(0x00cf4e,coop_charged_contact_observe),
      "charged damage reuses actual native world entry and completed return boundaries");
  if(weapon==16) {
    check(interp_bridge_add_pre_opcode_hook(0x08d79a,coop_charged_contact_observe),
        "charged Burner observes its first actual target scan without filtering native admission");
  }
  if(weapon==12 || weapon==16)check(interp_bridge_add_pre_opcode_hook(0x08d865,coop_charged_contact_observe),
      "charged Chain/Burner uses the existing actual native offensive-overlap entry after its owned update");
  /* WPN-015/018/021 retain their already qualified art/control jobs. Slicer's
   * native class14 has its B9F1 box and active flight at tick16; the existing
   * Cocoon row16/class14 response is01. Reuse this one hostile-contact lane,
   * keeping Mine's full existing scope. */
  for(unsigned contact=damage_only?1:0;contact<(damage_only?2u:3u);++contact)for(unsigned lane=0;lane<2;++lane) {
    bool stock=!lane;
    check(RtlLoadSnapshotFromMemory(ready,n),"charged Mine restores the actual initialized hostile and original RNG");
    coop_mine_prepare();coop_charged_native_armor();
    /* Same material2 room prerequisite as E126/E162. Native B990/A1B7 must
     * choose class20 and initialize every collector; no actor is supplied. */
    if(weapon==6)g_ram[0x1f1b]=2;
    if(damage_only) {
      unsigned anchor=coop_context.anchor;
      check(X2CoopContextSelect(&coop_context,g_ram,caster),"charged contact projects its actual X inventory");
      coop_charged_native_inventory(weapon);
      check(X2CoopContextSelect(&coop_context,g_ram,anchor),"charged contact restores native world ownership");
      coop_charged_native_select(weapon,caster,false);
    }
    if(stock) {
      check(X2CoopContextSelect(&coop_context,g_ram,caster),"charged Mine original projects the same X owner");
      coop_context.anchor=(uint8_t)caster;check(X2CoopRuntimeDetach(),"charged Mine functional control uses detached original code");
      /* The Chain/Burner approach observes native D79A/D865 opcodes. Detachment
       * disables compiled-entry routing; retain original execution with
       * those existing native boundaries observable, as other originals do. */
      if(damage_only && (weapon==12 || weapon==16))X2CoopControllerSetRoutingEnabled(true);
    }
    unsigned shift=stock?0:caster*12;
    uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
    unsigned updates=0;
    while(updates<600 && (!coop_charged_native_ready(body,weapon) || (damage_only && weapon!=6 && (body[0x35] || body[0x7d])))) {
      for(unsigned seat=0;seat<(stock?1u:2u);++seat)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
      coop_charged_native_frame(SNES_PAD_Y<<shift,weapon);++updates;
      body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
    }
    printf("Charged special functional hold: weapon=%u roster=%u stock=%u contact=%u updates=%u charge=%u/%u\n",weapon,coop_context.players[0].character,stock,contact,updates,body[0x57],body[0x58]);
    check(coop_charged_native_ready(body,weapon),"real held Fire reaches native charged special readiness");
    if(damage_only && weapon!=6)check(!body[0x35] && !body[0x7d] && !coop_mine_sample(caster,stock).mask,
        "native normal cast retires before the charged damage-only release");
    X2CoopContextCapture(&coop_context,g_ram);
    uint8_t other_energy[X2_COOP_ENERGY_BYTES];
    if(!stock)memcpy(other_energy,coop_context.players[caster^1].energy,sizeof(other_energy));
    unsigned chain_other_hp=stock?0:coop_hurt_body(caster^1)[0x27]&127;
    uint16_t chain_energy[9];
    if(weapon==12) {
      const uint8_t *e=stock || caster==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[caster].energy;
      for(unsigned i=0;i<9;++i)chain_energy[i]=(uint16_t)(coop_word(e+i*2)&0x3fff);
    }
    unsigned actor_hp=body[0x27]&127,hurt=0,recoil=0,lives=g_ram[0x1fb3];
    unsigned initial=g_ram[enemy+0x27]&127,min_hp=initial,live=0,charged=0,retired=0,mismatch=0,first=~0u,replayed=0;
    if(damage_only) {
      memset(&coop_charged_contact,0,sizeof(coop_charged_contact));coop_charged_contact.active=1;
      coop_charged_contact.enemy=enemy;coop_charged_contact.caster=caster;
      coop_charged_contact.stock=stock;coop_charged_contact.weapon=weapon;
    }
    for(unsigned tick=0;tick<TICKS;++tick) {
      unsigned prior=coop_item_probe_slot,world=coop_world_updates,hardware=0;coop_item_probe_slot=~0u;
      do {
        if(damage_only && coop_charged_contact.complete>tick)break;
        body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
        for(unsigned seat=0;seat<(stock?1u:2u);++seat)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
        if(contact==2 && tick>=16 && tick<88 && !hurt) {
          coop_place(body,coop_word(g_ram+enemy+5),coop_word(g_ram+enemy+8)+14);
          memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);body[0x28]=0;
        }
        /* E126/E162 hold the real8C/08 Silk collector for64 additional
         * completed worlds, then release the gathered attack. */
        unsigned input=weapon==6 && tick<64?SNES_PAD_Y<<shift:0;
        if(!damage_only && contact==1 && tick==16)coop_hit_frame(enemy,0,stock,true);else frame(input);
        ++hardware;
      }while((damage_only?coop_charged_contact.complete<=tick:coop_world_updates==world) && hardware<16);
      coop_item_probe_slot=prior;
      if(damage_only)check(coop_charged_contact.complete>tick,
          "charged damage samples one fully completed native world with its contact assist applied once");
      else if(coop_world_updates!=world+1)check(false,"charged Mine response samples one actual native world update");
      /* A native pass may suspend with either owner projected. Never keep a
       * private-body pointer across a frame or rollback ownership swap. */
      body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
      CoopMineSample actual=damage_only?coop_charged_contact.sample[tick]:coop_charged_contact_sample(caster,stock,weapon);
      hurt|=(body[0x27]&127)<actor_hp;recoil+=body[2]==0x0e;
      unsigned hp=damage_only?coop_charged_contact.hp[tick]:g_ram[enemy+0x27]&127;if(hp<min_hp)min_hp=hp;
      unsigned mode=damage_only?coop_charged_contact.mode[tick]:g_ram[enemy+1];
      unsigned count35=damage_only?coop_charged_contact.counters[tick][0]:body[0x35];
      unsigned count7d=damage_only?coop_charged_contact.counters[tick][1]:body[0x7d];
      live+=actual.mask!=0;retired+=tick>=384 && !actual.mask;
      for(unsigned slot=0;slot<9;++slot)if((actual.mask&(1u<<slot)) && actual.shot[slot][10]==family)++charged;
      if(stock){expected[tick]=actual;hp_expected[tick][0]=(uint8_t)hp;hp_expected[tick][1]=(uint8_t)mode;counter_expected[tick][0]=(uint8_t)count35;counter_expected[tick][1]=(uint8_t)count7d;}
      else if(memcmp(&actual,&expected[tick],sizeof(actual)) || hp!=hp_expected[tick][0] || mode!=hp_expected[tick][1] || count35!=counter_expected[tick][0] || count7d!=counter_expected[tick][1]) {
        if(first==~0u) {
          first=tick;printf("Charged special functional mismatch: weapon=%u roster=%u contact=%u world=%u mask=%03x/%03x energy=%04x/%04x HP=%u/%u\n",weapon,coop_context.players[0].character,contact,tick+1,actual.mask,expected[tick].mask,actual.energy,expected[tick].energy,hp,hp_expected[tick][0]);
          printf("Charged Mine owner counter observation: world=%u 35=%u/%u 7d=%u/%u current=%u anchor=%u\n",tick+1,count35,counter_expected[tick][0],count7d,counter_expected[tick][1],coop_context.current,coop_context.anchor);
          for(unsigned slot=0;slot<9;++slot)for(unsigned k=0;k<24;++k)if(actual.shot[slot][k]!=expected[tick].shot[slot][k])printf("Charged Mine model difference: slot=%u field_index=%u original=%02x private=%02x\n",slot,k,expected[tick].shot[slot][k],actual.shot[slot][k]);
        }
        ++mismatch;
      }
      if(!stock && (tick==24 || tick==384)) {
        coop_charged_contact.active=0;
        unsigned observed=coop_world_updates;coop_combat_replay("charged special active/contact/retired state retains its exact native future across rollback");coop_world_updates=observed;++replayed;
        if(damage_only)coop_charged_contact.active=1;
      }
    }
    coop_charged_contact.active=0;
    if(damage_only)check(coop_charged_contact.starts==TICKS && coop_charged_contact.complete==TICKS,
        "charged damage retains every one of its512 actual consecutive native world completions");
    if(weapon==16)check(coop_charged_contact.approached,
        "original charged Burner genuinely enters offensive overlap with its initialized aura before any damage verdict");
    if(weapon==12)check(coop_charged_contact.approached,
        "original charged Chain genuinely enters offensive overlap with its initialized native BA17 tip before any damage verdict");
    if(weapon==6)check(coop_charged_contact.approached,
        "original charged Silk genuinely releases eight native material2 pieces into offensive flight before contact");
    printf("Charged special functional decision: weapon=%u family=%02x roster=%u stock=%u caster=%u contact=%u live=%u charged=%u retired=%u HP=%u/%u mismatch=%u replayed=%u\n",weapon,family,coop_context.players[0].character,stock,caster,contact,live,charged,retired,initial,min_hp,mismatch,replayed);
    /* 08:E5E6 retires on native visibility loss; a contact-positioned Mine
     * may remain in this bounded arena. Require natural free-flight retirement
     * and exact original presence/response history for the contact lane. */
    check(live && charged && (contact || retired),"actual charged special emits its native family with original retirement behavior");
    if(contact==2) {
      printf("Charged Mine native hurt: roster=%u stock=%u HP=%u/%u hurt=%u recoil=%u lives=%u/%u\n",coop_context.players[0].character,stock,actor_hp,body[0x27]&127,hurt,recoil,g_ram[0x1fb3],lives);
      check(hurt && recoil && g_ram[0x1fb3]==lives,"charged Mine cancellation comparison reaches genuine native hurt without a death/retry");
    }
    if(contact==1)check(initial>8 && min_hp>0 && min_hp<initial,"actual charged special contact damages the real native hostile");
    check(!mismatch,"either X seat preserves original charged special models, reserve, enemy damage and lifecycle");
    if(weapon==12) {
      body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
      const uint8_t *e=stock || caster==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[caster].energy;
      bool untouched=true;for(unsigned i=0;i<9;++i)if(i*2!=weapon-2 && (coop_word(e+i*2)&0x3fff)!=chain_energy[i])untouched=false;
      printf("Native charged Chain resource decision: roster=%u stock=%u caster_HP=%u/%u other_HP=%u/%u untouched_meters=%u lives=%u/%u\n",
          coop_context.players[0].character,stock,body[0x27]&127,actor_hp,stock?0:coop_hurt_body(caster^1)[0x27]&127,chain_other_hp,untouched,g_ram[0x1fb3],lives);
      check((body[0x27]&127)==actor_hp && untouched && g_ram[0x1fb3]==lives && (stock ||
          (coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE && (coop_hurt_body(caster^1)[0x27]&127)==chain_other_hp)),
          "native charged Chain contact retains private HP, all other meters and team lives alongside its exact selected-meter history");
    }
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
      if(contact==1 && !damage_only) {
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
