/* WPN-010: matched X/original and Zero/quiet-counterpart controls.
 * Compare actual native orbit state without forcing X muzzle offsets on Zero. */
typedef struct BubbleOwnerSample {
  uint16_t mask,energy;uint8_t weapon,kind[9],facing[9],mode[9][4];
  int16_t x[9],y[9];uint16_t box[9];
} BubbleOwnerSample;
static void coop_bubble_sample(BubbleOwnerSample *s,unsigned seat,bool stock) {
  memset(s,0,sizeof(*s));const uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
  const uint8_t *energy=stock || seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
  s->energy=(uint16_t)(coop_word(energy+2)&0x3fff);s->weapon=body[0x33];
  for(unsigned i=0;i<9;++i) {
    const uint8_t *p=stock?g_ram+X2_COOP_SHOTS+i*64:coop_hurt_owned_shot(seat,X2_COOP_SHOTS+i*64);
    if(!p[0])continue;
    s->mask|=(uint16_t)(1u<<i);s->kind[i]=p[10];s->facing[i]=p[0x11]&64;memcpy(s->mode[i],p,4);
    s->x[i]=(int16_t)(coop_word(p+5)-coop_word(body+5));s->y[i]=(int16_t)(coop_word(p+8)-coop_word(body+8));
    s->box[i]=(uint16_t)coop_word(p+0x20);
  }
}
static void coop_bubble_enemy_place(unsigned enemy,unsigned caster,bool stock,bool contact) {
  if(!enemy || !contact)return;
  uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
  for(unsigned i=0;i<9;++i) {
    const uint8_t *shot=stock?g_ram+X2_COOP_SHOTS+i*64:coop_hurt_owned_shot(caster,X2_COOP_SHOTS+i*64);
    if(!shot[0] || shot[10]!=17 || shot[1]<8 || !coop_word(shot+0x20) ||
        abs((int)coop_word(shot+5)-(int)coop_word(body+5))>64 ||
        abs((int)coop_word(shot+8)-(int)coop_word(body+8))>64)continue;
    const uint8_t *sb=g_snes->cart->rom+0x30000+(coop_word(shot+0x20)&32767);
    const uint8_t *eb=g_snes->cart->rom+0x30000+(coop_word(g_ram+enemy+0x20)&32767);
    int sx=coop_word(shot+5)+(shot[0x11]&64?-(int8_t)sb[0]:(int8_t)sb[0]);
    int sy=coop_word(shot+8)+(int8_t)sb[1];
    int ex=coop_word(g_ram+enemy+5)+(g_ram[enemy+0x11]&64?-(int8_t)eb[0]:(int8_t)eb[0]);
    int ey=coop_word(g_ram+enemy+8)+(int8_t)eb[1];
    coop_place(body,coop_word(body+5)+ex-sx,coop_word(body+8)+ey-sy);
    memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);break;
  }
}
static unsigned coop_bubble_precharge_fail;
/* A second caster consumes the same retail RNG, so its random normal-bubble
 * velocities/retention times need not leave the same endpoint slot mask as
 * an isolated caster. Observe each real native pass before projection changes
 * and validate its actual shared-history inputs and owned retirement instead. */
static struct {
  unsigned active,inflight,seat,s,pending,bad,charged,object,object_s,object_active,seed,energy,parent_count,normal_retired;
  unsigned passes[2],births[2],timers[2],retired[2],rng[2];
  unsigned charged_births[2],charged_rng[2],delays[2],segments[2],geometry[2],charged_retired[2];
  uint8_t before[X2_COOP_SHOT_BYTES],other[X2_COOP_SHOT_BYTES],other_mask;
  uint8_t object_before[64],birth_before[X2_COOP_SHOT_BYTES];
  uint16_t other_energy;
} coop_bubble_trace;
static unsigned coop_bubble_rng_previous(unsigned seed) {
  /* Inverse of the original $08:CB42 byte-mixing step at $09D6/$09D7. */
  unsigned hi=seed>>8,lo=((seed&255)-hi)&255;
  return lo|(((hi-(lo*3>>8))*171&255)<<8);
}
static unsigned coop_bubble_rom_word(CpuState *cpu,unsigned address) {
  return cart_read(g_snes->cart,cpu->DB,(uint16_t)address)|
      (unsigned)cart_read(g_snes->cart,cpu->DB,(uint16_t)(address+1))<<8;
}
static unsigned coop_bubble_position(const uint8_t *b,unsigned a){return b[a]|(unsigned)b[a+1]<<8|(unsigned)b[a+2]<<16;}
static bool coop_bubble_parent(unsigned d){return d>=X2_COOP_SHOTS && d<X2_COOP_SHOTS+X2_COOP_SHOT_BYTES && !((d-X2_COOP_SHOTS)%64);}
static void coop_bubble_charged_object(CpuState *cpu,unsigned seat) {
  const uint8_t *a=coop_bubble_trace.object_before,*b=g_ram+coop_bubble_trace.object;
  unsigned energy_now=coop_word(g_ram+X2_COOP_ENERGY+2)&0x3fff;
  if(a[10]!=17){
    if(a[10]==8 && a[1]==10) {
      if(b[0])coop_bubble_trace.bad|=8;
      else coop_bubble_trace.normal_retired|=1u<<((coop_bubble_trace.object-X2_COOP_SHOTS)/64);
    }
    if(energy_now!=coop_bubble_trace.energy)coop_bubble_trace.bad|=1024;return;
  }
  if(a[11] && energy_now!=coop_bubble_trace.energy)coop_bubble_trace.bad|=1024;
  if(!a[11]) {
    unsigned births=0;
    for(unsigned i=0;i<9;++i){const uint8_t *old=coop_bubble_trace.birth_before+i*64,*child=g_ram+X2_COOP_SHOTS+i*64;
      if(old[0] || !child[0] || child[10]!=17 || !child[11])continue;
      ++births;++coop_bubble_trace.charged_births[seat];unsigned seed=coop_word(g_ram+0x9d6);
      bool matches=child[0x37]==(seed&63) && coop_bubble_rng_previous(seed)==coop_bubble_trace.seed;
      coop_bubble_trace.charged_rng[seat]+=(unsigned)matches;
      if(!matches || coop_bubble_trace.charged_births[seat]==1)
        printf("Bubble actual charged birth: roster=%u seat=%u parent=%04x child=%u RNG=%04x->%04x delay=%u/%u matches=%u\n",
            coop_context.players[0].character,seat,coop_bubble_trace.object,i,coop_bubble_trace.seed,seed,child[0x37],seed&63,matches);
      if(!matches || child[11]>7 || child[0x18]!=child[11]*2 ||
          coop_word(child+0xc)!=coop_bubble_trace.object || coop_word(child+5)!=((coop_word(b+5)+8)&65535) ||
          coop_word(child+8)!=((coop_word(b+8)+16)&65535))coop_bubble_trace.bad|=512;
    }
    unsigned energy=coop_word(g_ram+X2_COOP_ENERGY+2)&0x3fff;
    unsigned expected=coop_bubble_trace.energy>births*32?coop_bubble_trace.energy-births*32:0;
    if(births>1 || energy!=expected)coop_bubble_trace.bad|=1024;
    /* Native01:9F35 clears the count, then falls through9F70 into the
     * actual first allocation before returning. Include that real birth. */
    if((a[1]==4 && b[0]) || (!a[1] && (b[1]!=2 || b[0x37]!=births)) ||
        (a[1]==2 && b[0] && b[0x37]!=(uint8_t)(a[0x37]+births)))coop_bubble_trace.bad|=1024;
    if(b[0] && (coop_word(b+5)!=coop_word(g_ram+X2_COOP_BODY+5) ||
        coop_word(b+8)!=coop_word(g_ram+X2_COOP_BODY+8)))coop_bubble_trace.bad|=4096;
    return;
  }
  if(a[1]==10){unsigned parent=coop_word(a+0xc);++coop_bubble_trace.charged_retired[seat];
    if(b[0] || !coop_bubble_parent(parent) || g_ram[parent+0x37]!=(uint8_t)(coop_bubble_trace.parent_count-1))coop_bubble_trace.bad|=2048;return;}
  if(!b[0] || b[10]!=17 || b[11]!=a[11] || b[0x38]!=a[0x38] || coop_word(b+0xc)!=coop_word(a+0xc)){
    coop_bubble_trace.bad|=2048;return;
  }
  unsigned parent=coop_word(a+0xc);if(!coop_bubble_parent(parent)){coop_bubble_trace.bad|=4096;return;}
  unsigned x=coop_bubble_position(a,4),y=coop_bubble_position(a,7),pointer=coop_word(a+0x39);
  unsigned timer=a[0x37],duration=a[0x3b],flags=a[0x12],vx=coop_word(a+0x1a),vy=coop_word(a+0x1c),mode=a[1],phase=a[2];
  if(!a[1]) {
    pointer=coop_bubble_rom_word(cpu,0xb84f+(a[11]-1)*2);mode=2;phase=0;
    duration=cart_read(g_snes->cart,cpu->DB,(uint16_t)pointer);flags=cart_read(g_snes->cart,cpu->DB,(uint16_t)(pointer+1));
    vx=coop_bubble_rom_word(cpu,pointer+2);vy=coop_bubble_rom_word(cpu,pointer+4);pointer=(pointer+6)&65535;
    if(coop_word(b+0x20)!=0xb83d || coop_word(b+0x31)!=0x9d7a)coop_bubble_trace.bad|=4096;
  }else if(a[1]==2) {
    const uint8_t *p=g_ram+parent;
    x=(x+((uint32_t)(uint16_t)(coop_word(p+5)-coop_word(p+0x22))<<8))&0xffffff;
    y=(y+((uint32_t)(uint16_t)(coop_word(p+8)-coop_word(p+0x24))<<8))&0xffffff;
    if(!phase){++coop_bubble_trace.delays[seat];timer=(timer-1)&255;if(!timer)phase=2;}
    else if(phase==2){++coop_bubble_trace.segments[seat];duration=(duration-1)&255;
      if(!duration){duration=cart_read(g_snes->cart,cpu->DB,(uint16_t)pointer);
        if(!duration)mode=10;
        else{flags=cart_read(g_snes->cart,cpu->DB,(uint16_t)(pointer+1));vx=coop_bubble_rom_word(cpu,pointer+2);vy=coop_bubble_rom_word(cpu,pointer+4);pointer=(pointer+6)&65535;}}
      x=(x+(int16_t)vx)&0xffffff;y=(y-(int16_t)vy)&0xffffff;
    }else if(phase!=4)coop_bubble_trace.bad|=4096;
  }else{
    /* Native contact/burst animation owns these states; contact qualification
     * separately requires a real hostile hit. No orbit step executes here. */
    if(a[1]==4 || a[1]==6 || (a[1]==8 && !a[2])){mode=8;phase=2;}
    else if(a[1]==8 && a[2]==2)mode=(int8_t)a[0xf]<0?10:8;
    else coop_bubble_trace.bad|=4096;
  }
  ++coop_bubble_trace.geometry[seat];
  if(coop_bubble_position(b,4)!=x || coop_bubble_position(b,7)!=y || b[0x37]!=timer || b[0x3b]!=duration ||
      b[0x12]!=flags || coop_word(b+0x1a)!=vx || coop_word(b+0x1c)!=vy || coop_word(b+0x39)!=pointer || b[1]!=mode || b[2]!=phase){
    if(!(coop_bubble_trace.bad&8192))printf("Bubble charged first native step mismatch: roster=%u seat=%u slot=%04x pass=%u before=%u/%u after=%u/%u expected=%u/%u xyz=%06x,%06x/%06x,%06x delay=%u/%u duration=%u/%u script=%04x/%04x velocity=%04x,%04x/%04x,%04x\n",
        coop_context.players[0].character,seat,coop_bubble_trace.object,coop_bubble_trace.passes[seat],a[1],a[2],b[1],b[2],mode,phase,
        coop_bubble_position(b,4),coop_bubble_position(b,7),x,y,b[0x37],timer,b[0x3b],duration,coop_word(b+0x39),pointer,coop_word(b+0x1a),coop_word(b+0x1c),vx,vy);
    coop_bubble_trace.bad|=8192;
  }
}
static void coop_bubble_native_trace(CpuState *cpu,uint32_t pc) {
  if(!coop_bubble_trace.active || !X2CoopRuntimeActive())return;
  unsigned seat=coop_context.current,at=pc&0xffffff;
  if(at==0x00d0a0) {
    if(coop_bubble_trace.inflight){coop_bubble_trace.bad|=1;return;}
    coop_bubble_trace.inflight=1;coop_bubble_trace.seat=seat;coop_bubble_trace.s=cpu->S;coop_bubble_trace.pending=0;coop_bubble_trace.normal_retired=0;
    memcpy(coop_bubble_trace.before,g_ram+X2_COOP_SHOTS,X2_COOP_SHOT_BYTES);
    memcpy(coop_bubble_trace.other,coop_context.players[seat^1].shots,X2_COOP_SHOT_BYTES);
    coop_bubble_trace.other_mask=coop_context.players[seat^1].projectile_mask;
    coop_bubble_trace.other_energy=(uint16_t)(coop_word(coop_context.players[seat^1].energy+2)&0x3fff);
    for(unsigned i=0;i<9;++i){const uint8_t *b=g_ram+X2_COOP_SHOTS+i*64;
      if(b[0] && b[10]==8 && !b[1])coop_bubble_trace.pending|=1u<<i;}
    return;
  }
  if(!coop_bubble_trace.inflight || seat!=coop_bubble_trace.seat)return;
  if(coop_bubble_trace.charged && at==0x00d0f0 && coop_bubble_parent(cpu->D)){
    coop_bubble_trace.object=cpu->D;coop_bubble_trace.object_s=cpu->S;coop_bubble_trace.object_active=1;
    memcpy(coop_bubble_trace.object_before,g_ram+cpu->D,64);
    memcpy(coop_bubble_trace.birth_before,g_ram+X2_COOP_SHOTS,X2_COOP_SHOT_BYTES);
    coop_bubble_trace.seed=coop_word(g_ram+0x9d6);coop_bubble_trace.energy=coop_word(g_ram+X2_COOP_ENERGY+2)&0x3fff;
    unsigned parent=coop_word(g_ram+cpu->D+0xc);coop_bubble_trace.parent_count=coop_bubble_parent(parent)?g_ram[parent+0x37]:0;return;
  }
  if(coop_bubble_trace.charged && at==0x00d0af && coop_bubble_trace.object_active){
    if(cpu->S!=(uint16_t)(coop_bubble_trace.object_s+2) || cpu->D!=coop_bubble_trace.object)coop_bubble_trace.bad|=16384;
    else coop_bubble_charged_object(cpu,seat);
    coop_bubble_trace.object_active=0;return;
  }
  if(at==0x08c9b9) {
    if(cpu->D<X2_COOP_SHOTS || cpu->D>=X2_COOP_SHOTS+X2_COOP_SHOT_BYTES || (cpu->D-X2_COOP_SHOTS)%64)return;
    unsigned slot=(cpu->D-X2_COOP_SHOTS)/64,bit=1u<<slot;const uint8_t *b=g_ram+cpu->D;
    if(!(coop_bubble_trace.pending&bit) || b[10]!=8 || b[1]!=2)return;
    coop_bubble_trace.pending&=~bit;
    /* 01:9037,9062,9071 call the real shared RNG; 9075 selects the variant,
     * then C690/C9B8 submit its actual pose. No RNG/trajectory is supplied. */
    unsigned r3=coop_word(g_ram+0x9d6),r2=coop_bubble_rng_previous(r3),r1=coop_bubble_rng_previous(r2);
    int delta=(int16_t)(coop_word(g_ram+0x9fa)-coop_word(g_ram+0x9dd));if(delta<0)delta=-delta;
    unsigned motion=(((unsigned)delta<<8)|((unsigned)delta>>8))&65535;
    unsigned speed=((motion>>1)+256+(r1&255))&65535;if(!(b[0x11]&64))speed=(-speed)&65535;
    unsigned variant=cart_read(g_snes->cart,cpu->DB,(uint16_t)(0xb6b2+(r3&15)));
    bool matches=coop_word(b+0x1a)==speed && coop_word(b+0x1c)==0 && coop_word(b+0x1e)==12 &&
        b[0x37]==6+(r2&15) && b[11]==variant;
    ++coop_bubble_trace.births[seat];coop_bubble_trace.rng[seat]+=(unsigned)matches;
    if(!matches || coop_bubble_trace.births[seat]==1)
      printf("Bubble actual native birth: roster=%u seat=%u slot=%u RNG=%04x/%04x/%04x speed=%04x/%04x timer=%u/%u variant=%u/%u matches=%u\n",
          coop_context.players[0].character,seat,slot,r1,r2,r3,coop_word(b+0x1a),speed,b[0x37],6+(r2&15),b[11],variant,matches);
    if(!matches)coop_bubble_trace.bad|=2;return;
  }
  if(at!=0x00d0c1 || cpu->S!=coop_bubble_trace.s)return;
  ++coop_bubble_trace.passes[seat];unsigned mask=0,live=0;
  for(unsigned i=0;i<9;++i) {
    const uint8_t *before=coop_bubble_trace.before+i*64,*b=g_ram+X2_COOP_SHOTS+i*64;
    if(b[0] && (b[10]==8 || (b[10]==17 && !b[11])))++live;
    if(b[0] && (b[10]==8 || (b[10]==17 && b[11]))) {
      unsigned bit=b[0x38];
      if((bit && ((bit&1) || (bit&(bit-1)) || (mask&bit))) || (!bit && b[1]!=10))coop_bubble_trace.bad|=4;
      mask|=bit;
    }
    if(!before[0] || before[10]!=8 || !before[1])continue;
    if(before[1]==10){
      ++coop_bubble_trace.retired[seat];
      /* A later native charged parent can reuse a just-retired lower slot
       * during this same loop. Require its actual post-dispatch retirement,
       * before that valid allocation, rather than a free slot at loop end. */
      bool retired=coop_bubble_trace.charged?(coop_bubble_trace.normal_retired&(1u<<i))!=0:!b[0];
      if(!retired)coop_bubble_trace.bad|=8;
      else if(coop_bubble_trace.charged && b[0])printf("Bubble native same-pass slot reuse: roster=%u seat=%u slot=%u retired_kind=%u replacement_kind=%u replacement_mode=%u/%u\n",
          coop_context.players[0].character,seat,i,before[10],b[10],b[1],b[2]);
      continue;
    }
    if(!b[0] || b[10]!=8 || b[0x38]!=before[0x38]){coop_bubble_trace.bad|=16;continue;}
    unsigned timer=before[0x37];
    if(before[1]==2 && before[2]==6){++coop_bubble_trace.timers[seat];timer=(timer-1)&255;
      if(!timer && (b[1]!=8 || b[2]))coop_bubble_trace.bad|=32;}
    if(b[0x37]!=timer)coop_bubble_trace.bad|=64;
  }
  if(mask!=g_ram[0x1f64] || live!=g_ram[X2_COOP_BODY+0x35])coop_bubble_trace.bad|=128;
  if(coop_bubble_trace.other_mask!=coop_context.players[seat^1].projectile_mask ||
      coop_bubble_trace.other_energy!=(coop_word(coop_context.players[seat^1].energy+2)&0x3fff) ||
      memcmp(coop_bubble_trace.other,coop_context.players[seat^1].shots,X2_COOP_SHOT_BYTES))coop_bubble_trace.bad|=256;
  coop_bubble_trace.inflight=0;
}
static void coop_bubble_trace_register(void) {
  check(interp_bridge_add_pre_opcode_hook(0x00d0a0,coop_bubble_native_trace) &&
      interp_bridge_add_pre_opcode_hook(0x00d0c1,coop_bubble_native_trace) &&
      interp_bridge_add_pre_opcode_hook(0x00d0f0,coop_bubble_native_trace) &&
      interp_bridge_add_pre_opcode_hook(0x00d0af,coop_bubble_native_trace) &&
      interp_bridge_add_pre_opcode_hook(0x08c9b9,coop_bubble_native_trace),"Bubble observes existing native pass and pose-upload boundaries before owner restoration");
}
static void coop_bubble_owner_check(unsigned enemy) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  BubbleOwnerSample *expected=calloc(2u*960,sizeof(*expected));
  check(saved && expected,"native Bubble owner comparison allocates");size_t n=RtlSaveSnapshotToMemory(saved,cap);
  check(n,"native Bubble owner source saves");
  unsigned base_x[2]={coop_word(coop_hurt_body(0)+5),coop_word(coop_hurt_body(1)+5)};
  unsigned base_y[2]={coop_word(coop_hurt_body(0)+8),coop_word(coop_hurt_body(1)+8)};
  BubbleOwnerSample prepared[2];
  bool precharge=getenv("MMX2_BUBBLE_PRECHARGE_PROBE")!=NULL;
  for(unsigned scene=0;scene<5;++scene) {
    unsigned caster=scene==4?0:scene/2,lane=scene==4?2:scene%2;
    if(enemy && scene==4)continue;
    check(RtlLoadSnapshotFromMemory(saved,n),"native Bubble lane restores the same original room");
    bool stock=lane==0 && coop_context.players[caster].character==X2_COOP_X,dual=scene==4;
    for(unsigned seat=0;seat<2;++seat) {
      check(X2CoopContextSelect(&coop_context,g_ram,seat),"Bubble prerequisite projects native inventory");
      for(unsigned i=0;i<16;i+=2) {g_ram[X2_COOP_ENERGY+i]=0;g_ram[X2_COOP_ENERGY+i+1]=0xdc;}
      g_ram[X2_COOP_ENERGY+3]=0xc4; /* Small real reserve reaches native depletion in this bounded run. */
      g_ram[X2_COOP_BODY+0x28]=128;
    }
    check(X2CoopContextSelect(&coop_context,g_ram,coop_context.anchor),"Bubble prerequisite restores the actual world owner");g_ram[0x1fd0]|=2;
    unsigned casters=dual?3:1u<<caster;
    for(unsigned select=0;select<2;++select) {
      coop_bubble_enemy_place(enemy,caster,false,false);
      frame((casters&1?SNES_PAD_R:0)|(casters&2?SNES_PAD_R<<12:0));
      for(unsigned tick=0;tick<40;++tick) {coop_bubble_enemy_place(enemy,caster,false,false);frame(0);}
    }
    for(unsigned seat=0;seat<2;++seat)if(casters&(1u<<seat))
      check(coop_hurt_body(seat)[0x33]==4,"native weapon-cycle input selects Bubble Splash for its caster");
    if(stock) {
      check(X2CoopContextSelect(&coop_context,g_ram,caster),"original reference projects the identical prepared X caster");
      coop_context.anchor=(uint8_t)caster;
      check(X2CoopRuntimeDetach(),"Bubble reference uses original single-player weapon code");
    }
    unsigned fire=stock?SNES_PAD_Y:(casters&1?SNES_PAD_Y:0)|(casters&2?SNES_PAD_Y<<12:0);
    memset(&coop_bubble_trace,0,sizeof(coop_bubble_trace));coop_bubble_trace.active=precharge && !stock;
    unsigned held_ticks=0;
    for(unsigned tick=0;tick<600 && ((stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster))[0x57]<200 || (dual && coop_hurt_body(1)[0x57]<200));++tick) {
      g_ram[X2_COOP_BODY+0x28]=128;if(!stock)coop_hurt_body(1)[0x28]=128;
      coop_bubble_enemy_place(enemy,caster,stock,false);frame(fire);++held_ticks;
      if(dual && (tick==0 || tick==200 || tick==400 || tick==599))
        printf("Bubble dual held input: tick=%u clocks=%u/%u input=%04x/%04x actions=%04x/%04x energy=%04x/%04x masks=%03x/%03x\n",
            tick,coop_hurt_body(0)[0x57],coop_hurt_body(1)[0x57],coop_context.players[0].input,coop_context.players[1].input,
            coop_word(coop_hurt_body(0)+0x36),coop_word(coop_hurt_body(1)+0x36),
            coop_word(coop_context.current==0?g_ram+X2_COOP_ENERGY+2:coop_context.players[0].energy+2)&0x3fff,
            coop_word(coop_context.current==1?g_ram+X2_COOP_ENERGY+2:coop_context.players[1].energy+2)&0x3fff,
            coop_pool_mask(0,false),coop_pool_mask(1,false));
    }
    for(unsigned seat=0;seat<(stock?1u:2u);++seat)if(stock || (casters&(1u<<seat)))
      check((stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x57]>=192,"native held input reaches genuine charged Bubble readiness");
    printf("Bubble genuine pre-release: roster=%u scene=%u held=%u clocks=%u/%u\n",
        coop_context.players[0].character,scene,held_ticks,(stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster))[0x57],stock?0:coop_hurt_body(caster^1)[0x57]);
    coop_bubble_trace.active=0;
    if(!lane)coop_bubble_sample(prepared+caster,caster,stock);
    if(precharge) {
      for(unsigned seat=0;seat<(stock?1u:2u);++seat)if(stock || (casters&(1u<<seat))) {
        BubbleOwnerSample actual;coop_bubble_sample(&actual,seat,stock);
        unsigned owner=stock?caster:seat;
        printf("Bubble matched held-charge: roster=%u scene=%u seat=%u original=%u clock=%u input=%04x energy=%04x/%04x mask=%03x/%03x\n",
            coop_context.players[0].character,scene,owner,stock,(stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x57],
            coop_word((stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))+0x36),actual.energy,prepared[owner].energy,actual.mask,prepared[owner].mask);
        if(actual.energy!=prepared[owner].energy || (!dual && actual.mask!=prepared[owner].mask))
          coop_bubble_precharge_fail|=1u<<(coop_context.players[0].character*2+seat);
        if(!stock){
          bool reached=coop_bubble_trace.passes[seat]>=192 && coop_bubble_trace.births[seat] &&
              coop_bubble_trace.births[seat]==coop_bubble_trace.rng[seat] && coop_bubble_trace.timers[seat] && coop_bubble_trace.retired[seat];
          printf("Bubble native shared-history decision: roster=%u scene=%u seat=%u passes=%u births=%u RNG_matches=%u timed_updates=%u retired=%u oracle_bad=%x reached=%u endpoint_mask=%03x isolated_mask=%03x\n",
              coop_context.players[0].character,scene,seat,coop_bubble_trace.passes[seat],coop_bubble_trace.births[seat],coop_bubble_trace.rng[seat],coop_bubble_trace.timers[seat],coop_bubble_trace.retired[seat],coop_bubble_trace.bad,reached,actual.mask,prepared[owner].mask);
          if(!reached || coop_bubble_trace.bad)coop_bubble_precharge_fail|=1u<<(coop_context.players[0].character*2+seat);
        }
      }
      if(dual)coop_combat_replay("simultaneous held native Bubble inputs and reserve state survive actual rollback");
      if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"held Bubble reference restores its co-op attachment");
      continue;
    }
    unsigned active[2]={0},other_changed=0,peak[2]={0},initial_hp=g_ram[enemy+0x27]&127,hit=0;
    memset(&coop_bubble_trace,0,sizeof(coop_bubble_trace));coop_bubble_trace.active=dual;coop_bubble_trace.charged=dual;
    if(enemy)check(initial_hp && g_ram[enemy],"charged shield target retains its genuine native HP through preparation");
    coop_item_probe_slot=~0u;coop_world_updates=0;
    for(unsigned tick=0;tick<960;++tick) {
      for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
        uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
        int dx=(tick/16)&1?8:0;if(!stock && !(casters&(1u<<seat)))dx=-(int)dx;
        unsigned source=stock?caster:seat;
        coop_place(b,base_x[source]+dx,base_y[source]);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);b[0x28]=128;
      }
      BubbleOwnerSample before;coop_bubble_sample(&before,caster,stock);
      unsigned input=before.energy && tick>=240 && tick%16==0?(stock?SNES_PAD_Y:SNES_PAD_Y<<(caster*12)):0;
      if(dual && tick>=240 && tick%16==0) {
        BubbleOwnerSample other;coop_bubble_sample(&other,1,false);if(other.energy)input|=SNES_PAD_Y<<12;
      }
      if(lane==1 && (tick==40 || tick==80))input|=SNES_PAD_R<<((caster^1)*12);
      coop_bubble_enemy_place(enemy,caster,stock,tick>=120 && !hit);
      if(enemy && !hit && tick==120) {
        printf("Bubble contact prerequisite: roster=%u caster=%u lane=%u tick=%u target=%04x live=%u mode=%u/%u kind=%u HP=%u xy=%u,%u body=%u,%u camera=%u,%u\n",
            coop_context.players[0].character,caster,lane,tick,enemy,g_ram[enemy],g_ram[enemy+1],g_ram[enemy+2],g_ram[enemy+10],g_ram[enemy+0x27]&127,
            coop_word(g_ram+enemy+5),coop_word(g_ram+enemy+8),coop_word((stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster))+5),
            coop_word((stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster))+8),coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));
      }
      unsigned world=coop_world_updates;
      do {frame(input);}while(coop_world_updates==world);
      if(coop_world_updates!=world+1)check(false,"Bubble comparison samples one native world-start interval");
      if(enemy && g_ram[enemy] && (g_ram[enemy+0x27]&127)<initial_hp) {
        if(!hit)printf("Bubble real shield hit: roster=%u caster=%u lane=%u tick=%u HP=%u->%u mode=%u/%u\n",
            coop_context.players[0].character,caster,lane,tick,initial_hp,g_ram[enemy+0x27]&127,g_ram[enemy+1],g_ram[enemy+2]);
        hit=1;
      }
      for(unsigned seat=0;seat<(stock?1u:2u);++seat)if(stock || (casters&(1u<<seat))) {
        BubbleOwnerSample sample;coop_bubble_sample(&sample,seat,stock);
        active[seat]+=sample.mask!=0;unsigned count=coop_pool_count(sample.mask);if(count>peak[seat])peak[seat]=count;
        const BubbleOwnerSample *reference=expected+(dual?seat:caster)*960+tick;
        if(!lane)expected[caster*960+tick]=sample;
        else if(!enemy && !dual) {
          if(memcmp(&sample,reference,sizeof(sample))) {
            printf("Bubble owner mismatch: roster=%u lane=%u seat=%u tick=%u mask=%03x/%03x energy=%04x/%04x weapon=%u/%u xy0=%d,%d/%d,%d\n",
                coop_context.players[0].character,lane,seat,tick,sample.mask,reference->mask,sample.energy,reference->energy,
                sample.weapon,reference->weapon,sample.x[0],sample.y[0],reference->x[0],reference->y[0]);
            for(unsigned i=0;i<9;++i)if((sample.mask|reference->mask)&(1u<<i))
              printf("Bubble actual slot: slot=%u kind=%u/%u facing=%02x/%02x mode=%u,%u,%u,%u/%u,%u,%u,%u xy=%d,%d/%d,%d box=%04x/%04x body=%02x/%02x\n",
                  i,sample.kind[i],reference->kind[i],sample.facing[i],reference->facing[i],
                  sample.mode[i][0],sample.mode[i][1],sample.mode[i][2],sample.mode[i][3],reference->mode[i][0],reference->mode[i][1],reference->mode[i][2],reference->mode[i][3],
                  sample.x[i],sample.y[i],reference->x[i],reference->y[i],sample.box[i],reference->box[i],
                  coop_hurt_body(seat)[2],coop_hurt_body(seat)[3]);
          }
          if(memcmp(&sample,reference,sizeof(sample)))check(false,"charged Bubble geometry, native phases, reserve and lifetime stay with their creator");
        }
      }
      if(lane==1 && tick==60)other_changed=coop_hurt_body(caster^1)[0x33]!=0;
      if(lane && tick==100) {
        unsigned world=coop_world_updates,observing=coop_bubble_trace.active;coop_bubble_trace.active=0;
        coop_combat_replay("active creator-owned Bubble state survives actual rollback");coop_bubble_trace.active=observing;coop_world_updates=world;
      }
    }
    coop_item_probe_slot=0;
    coop_bubble_trace.active=0;
    printf("Bubble owner decision: roster=%u lane=%u stock=%u dual=%u caster=%u active=%u/%u peak=%u/%u other_changed=%u final_weapon=%u final_energy=%04x final_mask=%03x native_hit=%u native_HP=%u/%u\n",
        coop_context.players[0].character,lane,stock,dual,caster,active[0],active[1],peak[0],peak[1],other_changed,
        (stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster))[0x33],expected[caster*960+959].energy,expected[caster*960+959].mask,hit,initial_hp,enemy?g_ram[enemy+0x27]&127:0);
    check(active[stock?0:caster]>0 && peak[stock?0:caster]>1,"actual charged Bubble creates the native multi-projectile effect");
    BubbleOwnerSample last;coop_bubble_sample(&last,caster,stock);
    if(enemy)check(hit,"actual native shield contact damages the real hostile without supplying a damage result");
    check(!last.energy && !last.mask,"native reserve depletion retires the charged shield and its projectiles");
    if(!stock && !dual) {
      BubbleOwnerSample other;coop_bubble_sample(&other,caster^1,false);
      check(other.energy==0x0400 && !other.mask,"native charged shield spends only its creator reserve and leaves the counterpart pool unused");
    }
    if(dual) {
      coop_bubble_sample(&last,1,false);
      check(active[1] && peak[1]>1 && !last.energy && !last.mask,"both genuinely simultaneous shields retain private motion, depletion and retirement");
      for(unsigned seat=0;seat<2;++seat){
        printf("Bubble charged shared-history decision: roster=%u seat=%u passes=%u births=%u RNG_matches=%u delay_updates=%u script_updates=%u geometry=%u retired=%u oracle_bad=%x\n",
            coop_context.players[0].character,seat,coop_bubble_trace.passes[seat],coop_bubble_trace.charged_births[seat],coop_bubble_trace.charged_rng[seat],
            coop_bubble_trace.delays[seat],coop_bubble_trace.segments[seat],coop_bubble_trace.geometry[seat],coop_bubble_trace.charged_retired[seat],coop_bubble_trace.bad);
        check(coop_bubble_trace.passes[seat]>=900 && coop_bubble_trace.charged_births[seat]>1 &&
            coop_bubble_trace.charged_births[seat]==coop_bubble_trace.charged_rng[seat] && coop_bubble_trace.delays[seat] &&
            coop_bubble_trace.segments[seat] && coop_bubble_trace.geometry[seat] && coop_bubble_trace.charged_retired[seat] && !coop_bubble_trace.bad,
            "simultaneous charged Bubble follows its actual native RNG, source geometry, reserve, private-pool cadence and retirement");
      }
    }
    if(lane==1)check(other_changed,"counterpart really changes its own weapon during the active shield");
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original Bubble comparison restores co-op attachment");
  }
  check(RtlLoadSnapshotFromMemory(saved,n),"Bubble owner comparison restores its untouched native source");free(saved);free(expected);
}
