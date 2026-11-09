/* OBJ-008: earn the original Serges machine's stationary standable ledge.
 * The initial DB5B body moves after partial cannon destruction but does not
 * call support. Only the final native cannon defeat changes it to DB5F and
 * stationary phase4 (03:D308..D33D -> D362 RTS). Never manufacture a moving
 * standable phase. Approach/protection/cannon HP1 and hit alignment are
 * prerequisites; actual shots, deaths/count, ledge, landing and carry stay
 * native. This tests this authored caller, not all boss/enemy applicability. */
static unsigned coop_machine_slot,coop_machine_active,coop_machine_stock,coop_machine_protect,coop_machine_hp_seen;
static unsigned coop_machine_top[2],coop_machine_aligned[2],coop_machine_carry[2],coop_machine_moved[2],coop_machine_bad;
static unsigned coop_machine_pending[2],coop_machine_expected[2][2],coop_machine_top_pending[2];
static unsigned coop_machine_seen,coop_machine_updates,coop_machine_last_world,coop_machine_duplicate;
static unsigned coop_machine_platform(unsigned subtype) {
  for(unsigned d=0x1518;d<0x1818;d+=48)if(g_ram[d] && g_ram[d+10]==0x17 && g_ram[d+11]==subtype &&
      ((!g_ram[d+1] && g_ram[d+2]==2) || g_ram[d+1]==2) && coop_word(g_ram+d+0x20)==0xe714)return d;
  return 0;
}
static int coop_machine_platform_top(unsigned d) {
  unsigned box=coop_word(g_ram+d+0x20);const uint8_t *b=g_snes->cart->rom+6u*32768u+(box&32767);
  return (int)coop_word(g_ram+d+8)+(g_ram[d+0x11]&128?-(int8_t)b[1]:(int8_t)b[1])-b[3];
}
static void coop_machine_above_platform(uint8_t *body,unsigned d,int dx) {
  /* Verified X and imported Zero normal collision feet are bodyY+13.
   * Only current/previous positions bypass approach; native gravity,
   * contact/carry, action, HP, support, camera and results stay untouched. */
  coop_place(body,(unsigned)((int)coop_word(g_ram+d+5)+dx),(unsigned)(coop_machine_platform_top(d)-19));
  memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);
}
static unsigned coop_machine_intro_owner(unsigned machine) {
  if(machine<0xd18 || machine>=0x10d8 || (machine-0xd18)%64 ||
      !g_ram[machine] || g_ram[machine+10]!=0x61 || g_ram[machine+11] ||
      coop_word(g_ram+machine+0x20)!=0xdb5b || g_ram[0x1f53]!=4 ||
      g_ram[0x1fad]!=10 || g_ram[0x1fae]!=1 || g_ram[0x1fb4]!=1 ||
      coop_word(g_ram+0x1e5d)!=0x0a80)return 0;
  /* Native03:D240..D25A admits the actual0A80 camera, enters00/06 and
   * calls08:DCDD. Command9E becomes action1E through9611..962D; A73E
   * initializes grounded phase04. This is the authored standing script. */
  if(!g_ram[machine+1] && g_ram[machine+2]==6 && !g_ram[0x1cd94])return 1;
  if(g_ram[machine+1]!=2 || g_ram[machine+2])return 0;
  unsigned serges=coop_word(g_ram+0x1f1f);
  if(serges<0xd18 || serges>=0x10d8 || (serges-0xd18)%64 ||
      !g_ram[serges] || g_ram[serges+10]!=0x63 || g_ram[serges+11])return 0;
  /* ParentD27F..D28A supplies CD94=1. Actual02:CD0E..CD26 records this
   * controller in1F1F and starts00/04's native health fill. CD5E..CD6C
   * then supplies CD94=2 and calls08:DD02 to queue the ordinary00 action. */
  if(g_ram[0x1cd94]==1 && !g_ram[serges+1] && g_ram[serges+2]==4 &&
      g_ram[serges+0x33] && g_ram[serges+0x33]<=0x3c && (g_ram[serges+0x27]&127)<=32)return 2;
  if(g_ram[0x1cd94]==2 && g_ram[serges+1]==2 && !g_ram[serges+2] &&
      (g_ram[serges+0x27]&127)==32)return 3;
  return 0;
}
static bool coop_machine_live_in_intro(bool stock,unsigned intro_machine) {
  if(g_ram[0xd0]!=2 || g_ram[0xd1]!=4 || g_ram[0xd2]!=4 || g_ram[0x1f24] || g_ram[0x1f2b])return false;
  if(!stock && !X2CoopRuntimeActive())return false;
  for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
    const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
    /* Native0A dispatches to9979: phase00 initializes landing and phase02
     * performs its ordinary Fire/recovery countdown. It is live control;
     * death0C, hurt0E and unrelated scripts remain excluded. Actual platform
     * support is established separately below, never inferred from mode. */
    bool ordinary=b[2]<=0x0a && !(b[2]&1) && (b[2]!=0x0a || b[3]==0 || b[3]==2);
    unsigned owner=intro_machine?coop_machine_intro_owner(intro_machine):0;
    bool intro=b[2]==0x1e && b[3]==4 && (b[0x5e]&4) &&
        ((owner && owner<3 && b[0x6e]==0x80) || (owner==3 && !b[0x6e] && b[0xa3]==0x80));
    if(b[1]!=2 || (!ordinary && !intro) || !(b[0x27]&127) || (!stock &&
        (coop_context.players[seat].status!=X2_COOP_ALIVE || coop_context.players[seat].transport.phase)))return false;
  }
  return true;
}
static bool coop_machine_live(bool stock) {return coop_machine_live_in_intro(stock,0);}
static bool coop_machine_fire_ready(bool stock,unsigned shooter) {
  const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(shooter);
  /* DD02 must really release control, and the next native controller must
   * initialize ordinary idle/fall/landing before any cannon HP prerequisite.
   * Grounded idle96D1 reaches Fire96DA; fall98CD and landing999B also fire. */
  return coop_machine_live(stock) && b[3]==2 && !b[0x6e] && !(b[0xa3]&128) &&
      !g_ram[0x1f63] && !(coop_word(b+0x36)&0x4000) && !(coop_word(b+0x3a)&0x4000) &&
      ((b[2]==0 && ((b[0x2b]|b[0x2c])&4)) || b[2]==8 || b[2]==0x0a);
}
static unsigned coop_machine_cannons(unsigned machine) {
  unsigned mask=0;for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x61 && g_ram[d+11]==2 &&
      coop_word(g_ram+d+0x34)==machine && g_ram[d+0x36]<8 && !(g_ram[d+0x36]&1) &&
      g_ram[d+1]==2 && (g_ram[d+0x27]&127)==32)mask|=1u<<(g_ram[d+0x36]/2);
  return mask;
}
static unsigned coop_machine_checkpoint_prepare(void) {
  /* Dispatch immediately after the original checkpoint loader, before the
   * generic boss fixture's240 Right calls can walk into this platform room.
   * The original parent creates its four real item17 supports. Actual top
   * contact in02:E187/E19A then writes both camera targets0A80 atE19E..E1A6.
   * Never synthesize that pan, an actor, a living status or a room floor. */
  const uint8_t *rom=g_snes->cart->rom,*record=rom+0x29u*32768u+(0xfa19u&32767u);
  unsigned record_x=coop_word(record+5)&8191,record_y=coop_word(record+1)&8191;
  unsigned approach_x=coop_word(rom+6u*32768u+(0xdb90u&32767u));
  check((record[0]&15)==3 && record[3]==0x61 && !record[4] && approach_x>record_x,
      "native FA19 parent record and03:D1AA/06:DB90 first-platform spawn supply the approach coordinates");
  unsigned machine=0,platform=0,tick=0,held=0,prebirth=0,birth=~0u,platform_birth=~0u;
  uint16_t checkpoint_y[2]={0};bool checkpoint_height=false;
  for(;tick<600;++tick) {
    if(g_ram[X2_COOP_BODY+1]==2 && g_ram[X2_COOP_BODY+2]==0x0c)break;
    machine=0;
    for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x61 && !g_ram[d+11]){machine=d;break;}
    if(machine && birth==~0u)birth=tick;
    /* The first authored support remains behind the machine's advancing
     * left edge. Later supports can be destroyed by02:E1AB..E1C5 as the
     * cannons fall; do not strand the prerequisite on that moving edge. */
    platform=coop_machine_platform(0);
    if(platform && platform_birth==~0u)platform_birth=tick;
    bool both_alive=coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE;
    bool prepared=machine && platform && coop_machine_cannons(machine)==15 &&
        both_alive;
    if(platform && both_alive) {
      /* Position-only hold is an explicit approach/initialization bypass,
       * not evidence of standing. Let the native camera/limits finish before
       * releasing the body above the actual currently visible platform. */
      unsigned x=coop_word(g_ram+platform+5),cx=coop_word(g_ram+0x1e5d),cy=coop_word(g_ram+0x1e60);
      int top=coop_machine_platform_top(platform);
      bool approached=held!=0;
      for(unsigned seat=0;seat<2;++seat) {
        const uint8_t *b=coop_hurt_body(seat);
        approached=approached && abs((int)coop_word(b+5)-(int)x)<=20 && abs((int)coop_word(b+8)+13-top)<=32;
      }
      if(prepared && approached && coop_machine_live(false) && x>=cx+12 && x+12<cx+256 && top-44>=(int)cy && top<(int)cy+224 &&
          !X2CoopRuntimeController()->pass)break;
      for(unsigned seat=0;seat<2;++seat)coop_machine_above_platform(coop_hurt_body(seat),platform,seat?-4:4);
      ++held;
    } else if(!platform && coop_machine_live(false)) {
      /* Waiting for actor birth at the untouched checkpoint is circular:
       * FA19 is beyond its initial activation window. Bypass approach using
       * the original first-platform spawn X, preserving each body's actual
       * checkpoint height. Only the real camera/streamer can admit actors.
       * Switch immediately to the actual box-derived placement at birth. */
      if(!checkpoint_height) {
        bool grounded=true;for(unsigned seat=0;seat<2;++seat)grounded=grounded && ((coop_hurt_body(seat)[0x2b]|coop_hurt_body(seat)[0x2c])&4);
        if(grounded) {
          for(unsigned seat=0;seat<2;++seat)checkpoint_y[seat]=(uint16_t)coop_word(coop_hurt_body(seat)+8);
          checkpoint_height=true;
          printf("Native machine authored birth approach: roster=%u parent_record=29:fa19 parent_xy=%u,%u first_platform_spawn=06:db90/%u actual_checkpoint_y=%u/%u camera=%u,%u\n",
              coop_context.players[0].character,record_x,record_y,approach_x,checkpoint_y[0],checkpoint_y[1],coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));fflush(stdout);
        }
      }
      if(checkpoint_height) {
        for(unsigned seat=0;seat<2;++seat) {
          uint8_t *b=coop_hurt_body(seat);coop_place(b,(unsigned)((int)approach_x+(seat?-4:4)),checkpoint_y[seat]);
          memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
        }
        ++prebirth;
      }
    }
    frame(0);
  }
  printf("Native machine early checkpoint: roster=%u calls=%u held=%u prebirth=%u parent_birth=%u platform_birth=%u stage=%u variant=%u checkpoint=%u mode=%02x/%02x/%02x/%02x body=%02x/%02x/%02x HP=%u machine=%04x platform=%04x cannons=%x camera=%u,%u resume=%06x\n",
      coop_context.players[0].character,tick,held,prebirth,birth,platform_birth,g_ram[0x1fad],g_ram[0x1fae],g_ram[0x1fb4],g_ram[0xd0],g_ram[0xd1],g_ram[0xd2],g_ram[0xd3],
      g_ram[X2_COOP_BODY+1],g_ram[X2_COOP_BODY+2],g_ram[X2_COOP_BODY+3],g_ram[X2_COOP_BODY+0x27]&127,machine,platform,machine?coop_machine_cannons(machine):0,
      coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),interp_bridge_lle_resume_pc());fflush(stdout);
  check(tick<600 && machine && platform && coop_machine_cannons(machine)==15 && coop_machine_live(false),
      "actual early checkpoint supplies living native controllers and initialized authored machine/platform/cannons before any flat approach");
  /* Release all position assistance. Real gravity and the actual platform
   * must establish support before an original cannon or ledge decision. */
  for(unsigned i=0;i<16;++i) {
    bool live=coop_machine_live(false);
    if(!live) {
      printf("Native machine released-control rejection: step=%u mode=%02x/%02x/%02x/%02x locks=%02x/%02x active=%u current=%u anchor=%u machine=%04x platform=%04x resume=%06x D=%04x S=%04x\n",
          i,g_ram[0xd0],g_ram[0xd1],g_ram[0xd2],g_ram[0xd3],g_ram[0x1f24],g_ram[0x1f2b],X2CoopRuntimeActive(),coop_context.current,coop_context.anchor,machine,platform,interp_bridge_lle_resume_pc(),g_cpu.D,g_cpu.S);
      for(unsigned seat=0;seat<2;++seat) {
        const uint8_t *b=coop_hurt_body(seat);
        printf("Native machine released-control body: seat=%u status=%u transport=%u body=%02x/%02x/%02x HP=%u support=%02x/%02x xy=%u,%u actual_platform_top=%d\n",
            seat,coop_context.players[seat].status,coop_context.players[seat].transport.phase,b[1],b[2],b[3],b[0x27]&127,b[0x2b],b[0x2c],coop_word(b+5),coop_word(b+8),coop_machine_platform_top(platform));
      }
      fflush(stdout);
    }
    check(live,"released platform setup remains actual live native4/4 gameplay");
    coop_charged_native_frame(0,8);
  }
  for(unsigned seat=0;seat<2;++seat) {
    const uint8_t *b=coop_hurt_body(seat);
    check(coop_machine_live(false) && ((b[0x2b]|b[0x2c])&4) &&
        abs((int)coop_word(b+8)+13-coop_machine_platform_top(platform))<=2 &&
        abs((int)coop_word(b+5)-(int)coop_word(g_ram+platform+5))<=20,
        "released native gravity/contact actually supports each living body on the authored platform");
  }
  return machine;
}
static void coop_machine_aim(unsigned gun,bool stock) {
  /* The existing hit helper also moves players beside its target. That is
   * unsuitable above this room's hazards: retain actual supported bodies
   * and align only already-emitted projectiles with the real native boxes. */
  const uint8_t *e=g_ram+gun,*rom=g_snes->cart->rom,*eb=rom+0x30000+(coop_word(e+0x20)&32767);
  int ex=(int)coop_word(e+5)+(e[0x11]&64?-(int8_t)eb[0]:(int8_t)eb[0]),ey=(int)coop_word(e+8)+(int8_t)eb[1];
  for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
    (stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
    for(unsigned i=0;i<9;++i) {
      uint8_t *b=stock?g_ram+X2_COOP_SHOTS+i*64:coop_hurt_owned_shot(seat,X2_COOP_SHOTS+i*64);
      if(!b[0] || !coop_word(b+0x20))continue;
      const uint8_t *sb=rom+0x30000+(coop_word(b+0x20)&32767);
      coop_place(b,(unsigned)(ex-(b[0x11]&64?-(int8_t)sb[0]:(int8_t)sb[0])),(unsigned)(ey-(int8_t)sb[1]));
    }
  }
}
static void coop_machine_observe(CpuState *cpu,uint32_t pc) {
  unsigned at=pc&65535;
  if(coop_machine_protect && (at==0x9428 || (at==0x94c3 && cpu->D==X2_COOP_BODY &&
      (coop_machine_stock || !X2CoopRuntimeController()->pass)))) {
    /* Native03:D290 supports through DB8B, restores DB5F, then D2C6
     * calls D752 against the overlapping hostile body. D752 reads88/8A,
     * not28. Clear88 before9430's projection/943C's input fold, then arm
     * both actual bodies only after the final completed94C3 controller.
     * CC7F/CD2E support/carry do not read these protection bytes. */
    for(unsigned seat=0;seat<(coop_machine_stock?1u:2u);++seat) {
      uint8_t *b=coop_machine_stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      if(at==0x9428)b[0x88]&=127;else b[0x88]|=128;
    }
    return;
  }
  if(!coop_machine_active || cpu->D!=coop_machine_slot)return;
  unsigned seat=coop_machine_stock?0:coop_context.current;
  if(at==0xcce7) {++coop_machine_top[seat];coop_machine_top_pending[seat]=1;}
  if(at==0xcd2e) {
    ++coop_machine_carry[seat];coop_machine_pending[seat]=1;
    int dx=(int16_t)(coop_word(g_ram+cpu->D+5)-coop_word(g_ram+cpu->D+0x22));
    int dy=(int16_t)(coop_word(g_ram+cpu->D+8)-coop_word(g_ram+cpu->D+0x24));
    coop_machine_moved[seat]+=dx!=0 || dy!=0;
    coop_machine_expected[seat][0]=(uint16_t)(coop_word(g_ram+X2_COOP_BODY+5)+dx);
    coop_machine_expected[seat][1]=(uint16_t)(coop_word(g_ram+X2_COOP_BODY+8)+dy);
  }
  if(at==0xd1d0 || at==0xd1f4) {
    /* Shared helper returns can redirect to the second rider before later
     * hooks run. The existing native parent return is after both completed
     * helpers; read each actual entry's body, including private copies. */
    if(coop_machine_updates && coop_machine_last_world==coop_world_updates)++coop_machine_duplicate;
    coop_machine_last_world=coop_world_updates;++coop_machine_updates;
    int top=(int)coop_word(g_ram+cpu->D+8)+(g_ram[cpu->D+0x11]&128?-84:84)-8;
    for(seat=0;seat<(coop_machine_stock?1u:2u);++seat) {
      const uint8_t *b=coop_machine_stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      if(!(coop_machine_hp_seen&(1u<<seat)) && (b[0x27]&127)!=(seat?9u:5u)) {
        coop_machine_hp_seen|=1u<<seat;
        printf("Native machine rider first HP change: stock=%u seat=%u completed=%u world=%u body=%02x/%02x/%02x HP=%u/%u protection28/88/8A=%02x/%02x/%02x freeze1F27=%02x xy=%u,%u machine=%04x mode=%02x/%02x box=%04x damage26=%02x\n",
            coop_machine_stock,seat,coop_machine_updates,coop_world_updates,b[1],b[2],b[3],b[0x27]&127,seat?9u:5u,
            b[0x28],b[0x88],b[0x8a],g_ram[0x1f27],coop_word(b+5),coop_word(b+8),cpu->D,g_ram[cpu->D+1],g_ram[cpu->D+2],coop_word(g_ram+cpu->D+0x20),g_ram[cpu->D+0x26]);
      }
      if(coop_machine_top_pending[seat]) {
        coop_machine_aligned[seat]+=abs((int)coop_word(b+8)+13-top)<=2;
        coop_machine_top_pending[seat]=0;
      }
      if(coop_machine_pending[seat]) {
        check(coop_word(b+5)==coop_machine_expected[seat][0] && coop_word(b+8)==coop_machine_expected[seat][1],
            "completed native parent retains each actual rider's exact current-minus-previous displacement");
        coop_machine_pending[seat]=0;
      }
    }
  }
}
static struct {unsigned armed,end,returned;} coop_machine_spc_exit;
static void coop_machine_spc_return(CpuState *cpu,uint32_t pc) {
  if(!coop_machine_spc_exit.armed || (pc&0x7fffff)!=0x008456)return;
  unsigned stack=(cpu->S+1)&65535,ret=g_ram[stack]|((unsigned)g_ram[(stack+1)&65535]<<8);
  /* 8465 uploads instruments through8495 (return8497), then writes FFFD
   * and tail-jumps837B for the final track. Only that final RTS returns8462.
   * 8447 already acknowledged its zero-count header before844E/8452 set
   * X/Y8 and FFFE=1. A later NMI may replace the scratch source pointer. */
  if(ret!=0x8461)return;
  printf("Native machine SPC final return: track=%02x ready=%02x D=%04x X=%04x Y=%04x A=%04x stack_return=%04x source=%02x:%04x end=%06x\n",
      g_ram[0xfffd],g_ram[0xfffe],cpu->D,cpu->X,cpu->Y,cpu->A,ret,g_ram[0x12],coop_word(g_ram+0x10),coop_machine_spc_exit.end);fflush(stdout);
  check(!cpu->D && !cpu->X && cpu->Y==(coop_machine_spc_exit.end&255) && (cpu->A&255)==1 &&
      g_ram[0xfffd]==0x1b && g_ram[0xfffe]==1,"actual final1B zero-header echo reaches its native return after all declared upload bytes");
  ++coop_machine_spc_exit.returned;
}
static bool coop_machine_spc_cursor(const unsigned begin[6],const unsigned end[6],unsigned *position) {
  unsigned pc=interp_bridge_lle_resume_pc()&0x7fffff;
  /* 838F/839E already initialized Y/bank12 before83B2..83CE's native
   * request/ready handshake. At83C8, Y is the next stream's genuine start;
   * X can still beFFFF until8413 loads that stream's first block count. */
  if(pc<0x0083b2 || pc>0x008456 || g_cpu.D || coop_word(g_ram+0x10)!=0x8000 || g_cpu.Y>=0x8000)return false;
  unsigned source=(unsigned)g_ram[0x12]*32768+g_cpu.Y,prefix=0;
  for(unsigned i=0;i<6;++i) {
    if(source>=begin[i] && source<=end[i]) {*position=prefix+source-begin[i];return true;}
    prefix+=end[i]-begin[i];
  }
  return false;
}
static void coop_machine_release_frame(bool stock,unsigned machine) {
  unsigned pc=interp_bridge_lle_resume_pc()&0x7fffff;
  /* Native02:CD6C has queued ordinary control before CD76 requests music1B.
   * Only this already-running, genuinely earned upload is a prerequisite;
   * every ordinary world step keeps the existing16-hardware-frame guard. */
  if(pc<0x0083b2 || pc>0x008456 || coop_machine_intro_owner(machine)!=3 || !coop_machine_live_in_intro(stock,machine)) {
    coop_charged_native_frame(0,8);return;
  }
  const uint8_t *rom=g_snes->cart->rom;size_t size=g_snes->cart->romImageSize;
  static const uint8_t ids[]={0x4e,0x4f,0x50,0x54,0x55,0x1b};
  unsigned map=rom[6u*32768u+0x77+0x1b];const uint8_t *request=rom+6u*32768u+0x87+map;
  check(request[0]==0x1b && !memcmp(request+1,ids,5) && request[6]==255,
      "native Serges music1B declares the actual five instrument uploads and final track");
  unsigned begin[6],end[6],total=0;
  for(unsigned i=0;i<6;++i) {
    const uint8_t *entry=rom+9u*32768u+ids[i]*3;
    unsigned cursor=((unsigned)entry[2]+9)*32768+(coop_word(entry)&32767);begin[i]=cursor;
    /* 8405..8432 reads count/destination headers. Each positive count owns
     * exactly that many bytes; the zero-count header ends its native stream. */
    for(;;) {
      check(cursor<=size && size-cursor>=4,"native music stream header stays inside the actual ROM");
      unsigned count=coop_word(rom+cursor);cursor+=4;
      check(count<=size-cursor,"native music block's declared bytes stay inside the actual ROM");
      if(!count)break;cursor+=count;
    }
    end[i]=cursor;total+=cursor-begin[i];
  }
  check(total==0x3e00,"actual Serges music streams provide the finite3E00-byte upload prerequisite");
  unsigned position=0;
  check(coop_machine_spc_cursor(begin,end,&position),"actual native SPC cursor belongs to the declared Serges transaction");
  unsigned start=position,remaining=total-position,hardware=0,world=coop_world_updates,prior=coop_item_probe_slot;
  check(interp_bridge_add_pre_opcode_hook(0x008456,coop_machine_spc_return),"the already-running native uploader observes its exact final return boundary");
  coop_machine_spc_exit.armed=1;coop_machine_spc_exit.end=end[5];coop_machine_spc_exit.returned=0;
  coop_item_probe_slot=~0u;
  while(hardware<remaining && position<total && coop_world_updates==world) {
    frame(0);++hardware;
    check(coop_world_updates==world || coop_world_updates==world+1,"music prerequisite never skips an actual native world");
    pc=interp_bridge_lle_resume_pc()&0x7fffff;
    /* The genuine final return can occur before this hardware frame ends
     * inside NMI. Only its exact observed native boundary ends the cursor
     * prerequisite; an arbitrary outside PC or ready byte cannot do so. */
    if(coop_machine_spc_exit.returned) {position=total;break;}
    unsigned next=0;bool progress=coop_machine_spc_cursor(begin,end,&next) && next>position && next<=total;
    if(!progress)printf("Native machine SPC prerequisite rejection: hardware=%u cursor=%u/%u next=%u PC=%06x X=%04x Y=%04x pointer=%02x:%04x\n",
        hardware,position,total,next,pc,g_cpu.X,g_cpu.Y,g_ram[0x12],coop_word(g_ram+0x10));
    check(progress,"each added native upload frame advances its finite declared source cursor");position=next;
  }
  coop_item_probe_slot=prior;
  printf("Native machine SPC prerequisite: roster=%u stock=%u hardware=%u source_bytes=%u/%u world=%u/%u PC=%06x\n",
      coop_context.players[0].character,stock,hardware,position-start,total-start,world,coop_world_updates,interp_bridge_lle_resume_pc());fflush(stdout);
  /* A fully read final header may still await its native echo/RTS. The
   * unchanged ordinary16-frame guard must finish that protocol and one world.
   * If the draining frame already reached that world, count it only once. */
  check(position==total && g_ram[0xfffd]==0x1b,"native Serges upload reaches its final declared track without supplied completion");
  if(coop_world_updates==world)coop_charged_native_frame(0,8);
  else check(coop_world_updates==world+1,"completed native upload supplies exactly one world update");
  check(coop_machine_spc_exit.returned==1,"the genuine final SPC return and the unchanged ordinary guard finish one native world");
  coop_machine_spc_exit.armed=0;
}
static void coop_machine_earn_ledge(bool stock,unsigned machine) {
  unsigned shooter=coop_context.players[0].character==X2_COOP_X?0:1;
  unsigned approach=0;
  check(coop_machine_live(stock),"original machine starts from an actually living normal native stage/controller");
  /* Genuine native platform contact supplies the0A80 pan. Remain on that
   * actual support while the original phase6 countdown finishes; no flat
   * Right path, position hold or health/controller result is supplied here. */
  for(;approach<512 && g_ram[machine+1]!=2;++approach) {
    for(unsigned s=0;s<(stock?1u:2u);++s)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(s))[0x28]=128;
    bool live=coop_machine_live_in_intro(stock,machine);
    if(!live) {
      printf("Native machine intro live rejection: roster=%u stock=%u updates=%u scene=%02x/%02x locks=%02x/%02x parent=%04x mode=%02x/%02x camera=%u,%u\n",
          coop_context.players[0].character,stock,approach,g_ram[0xd1],g_ram[0xd2],g_ram[0x1f24],g_ram[0x1f2b],machine,g_ram[machine+1],g_ram[machine+2],coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));
      for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
        const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
        printf("Native machine intro body: seat=%u body=%02x/%02x/%02x HP=%u support=%02x/%02x protection28/88/8A=%02x/%02x/%02x script6E/A3/A5=%02x/%02x/%02x xy=%u,%u\n",
            seat,b[1],b[2],b[3],b[0x27]&127,b[0x2b],b[0x2c],b[0x28],b[0x88],b[0x8a],b[0x6e],b[0xa3],b[0xa5],coop_word(b+5),coop_word(b+8));
      }
      fflush(stdout);
    }
    check(live,"native intro retains actual living gameplay after position assistance is released");
    coop_charged_native_frame(0,8);
  }
  printf("Native machine intro prerequisite: roster=%u stock=%u updates=%u mode=%u/%u camera=%u,%u count=%u box=%04x\n",
      coop_context.players[0].character,stock,approach,g_ram[machine+1],g_ram[machine+2],
      coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),g_ram[0x1f53],coop_word(g_ram+machine+0x20));fflush(stdout);
  check(approach<512 && g_ram[machine] && g_ram[machine+1]==2 && g_ram[0x1f53]==4 &&
      coop_word(g_ram+machine+0x20)==0xdb5b,"native intro finishes with four genuinely live cannons and the original nonstandable body");
  /* Parent activation starts the separate Serges health-fill intro. CD20's
   * 3C delay plus CD46's2-count steps through20HP and the release check,
   * with two controller boundaries, bounds actual control release at128.
   * Never treat parent activation alone as native Fire readiness. */
  const unsigned release_budget=0x3c+2*(0x20+1)+2;
  unsigned release=0;
  uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(shooter);
  for(;release<release_budget && !coop_machine_fire_ready(stock,shooter);++release) {
    check(coop_machine_live_in_intro(stock,machine),"only the actual machine/Serges intro or queued native release may precede ordinary Fire readiness");
    for(unsigned s=0;s<(stock?1u:2u);++s)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(s))[0x28]=128;
    coop_machine_release_frame(stock,machine);
  }
  unsigned serges=coop_word(g_ram+0x1f1f);
  printf("Native machine control release: roster=%u stock=%u updates=%u/%u CD94=%02x serges=%04x mode=%02x/%02x HP=%u timer=%02x body=%02x/%02x/%02x script6E/A3/A5=%02x/%02x/%02x\n",
      coop_context.players[0].character,stock,release,release_budget,g_ram[0x1cd94],serges,
      g_ram[serges+1],g_ram[serges+2],g_ram[serges+0x27]&127,g_ram[serges+0x33],
      body[1],body[2],body[3],body[0x6e],body[0xa3],body[0xa5]);fflush(stdout);
  check(release<release_budget && coop_machine_fire_ready(stock,shooter),
      "native Serges intro actually releases and initializes ordinary Fire control before cannon killing hits");
  check(body[0x33]==0,"machine prerequisite uses the actual selected free Buster");
  for(unsigned part=0;part<4;++part) {
    unsigned gun=0;
    for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x61 && g_ram[d+11]==2 &&
        coop_word(g_ram+d+0x34)==machine && g_ram[d+0x36]==part*2)gun=d;
    check(gun && g_ram[gun+1]==2 && (g_ram[gun+0x27]&127)==32,
        "original parent actually owns the next initialized full-HP cannon");
    unsigned before=g_ram[0x1f53],killed=0,tick=0;
    g_ram[gun+0x27]=1; /* Killing-hit prerequisite only. */
    for(;tick<512 && g_ram[0x1f53]==before;++tick) {
      unsigned old=g_ram[gun+0x27]&127;
      /* Reuse the accepted actual-projectile alignment; supply no actor,
       * projectile, immunity, death, count or parent phase/result. */
      unsigned pad=tick%12==0?SNES_PAD_Y:0;
      coop_machine_aim(gun,stock);
      coop_charged_native_frame(pad<<((stock?0:shooter)*12),8);
      if(g_ram[gun] && g_ram[gun+10]==0x61 && g_ram[gun+11]==2)
        killed+=old==1 && !(g_ram[gun+0x27]&127);
    }
    printf("Native machine earned cannon: roster=%u stock=%u part=%u slot=%04x updates=%u actual_kill=%u count=%u/%u phase=%u/%u box=%04x\n",
        coop_context.players[0].character,stock,part,gun,tick,killed,g_ram[0x1f53],before,g_ram[machine+1],g_ram[machine+2],coop_word(g_ram+machine+0x20));fflush(stdout);
    check(tick<512 && killed && g_ram[0x1f53]+1==before,
        "genuine native Buster killing hit retires exactly one cannon through its original count transition");
  }
  unsigned settled=0;
  for(;settled<128 && (g_ram[machine+2]!=4 || coop_word(g_ram+machine+0x20)!=0xdb5f);++settled) {
    for(unsigned s=0;s<(stock?1u:2u);++s)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(s))[0x28]=128;
    coop_charged_native_frame(0,8);
  }
  check(settled<128 && !g_ram[0x1f53] && g_ram[machine+1]==2 && g_ram[machine+2]==4 &&
      coop_word(g_ram+machine+0x20)==0xdb5f,"four actual cannon defeats earn the original stationary standable ledge");
}
static void coop_machine_rider_check(const void *source,size_t n,unsigned machine) {
  check(interp_bridge_add_pre_opcode_hook(0x089428,coop_machine_observe) &&
      interp_bridge_add_pre_opcode_hook(0x0894c3,coop_machine_observe),"machine rider protection reuses native controller entry and final completed return without suppressing input");
  check(interp_bridge_add_pre_opcode_hook(0x08cce7,coop_machine_observe) &&
      interp_bridge_add_pre_opcode_hook(0x08cd2e,coop_machine_observe) &&
      interp_bridge_add_pre_opcode_hook(0x00d1d0,coop_machine_observe) &&
      interp_bridge_add_pre_opcode_hook(0x00d1f4,coop_machine_observe),"machine check observes existing top/carry entries and actual completed parent returns");
  check(g_ram[0x1fad]==10 && g_ram[0x1fae]==1 && g_ram[0x1fb4]==1 &&
      g_ram[machine] && g_ram[machine+10]==0x61 && !g_ram[machine+11],
      "authored fortress checkpoint allocated the original Serges parent");
  check(X2Display_SetFixedAspect("native"),"earned machine controls use the actual native room width");
  for(unsigned lane=0;lane<6;++lane) {
    check(RtlLoadSnapshotFromMemory(source,n),"machine rider restores the same native encounter");
    bool stock=lane<2;unsigned mask=stock?1:lane==2?1:lane==3?2:lane==4?3:0;
    X2ZeroGeometry shape={0};
    if(stock) {
      check(X2CoopRuntimeDetach(),"machine positive control uses detached original execution");
      check(X2ZeroGeometryInit(&shape,g_snes->cart->rom,g_snes->cart->romImageSize) &&
          X2ZeroGeometrySelect(&shape,lane==1),"machine positive selects original X or verified X3 Zero geometry");
      X2CoopControllerSetRoutingEnabled(true);
    }
    coop_machine_earn_ledge(stock,machine);
    for(unsigned settle=0;settle<8;++settle) {
      for(unsigned seat=0;seat<(stock?1u:2u);++seat)
        (stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
      coop_charged_native_frame(0,8);
    }
    unsigned mx=coop_word(g_ram+machine+5),my=coop_word(g_ram+machine+8);
    printf("Native machine prerequisite: roster=%u lane=%u mask=%u machine=%04x state=%u/%u box=%04x xy=%u,%u camera=%u,%u\n",
        coop_context.players[0].character,lane,mask,machine,g_ram[machine+1],g_ram[machine+2],coop_word(g_ram+machine+0x20),mx,my,
        coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));
    check(coop_word(g_ram+machine+0x20)==0xdb5f,"native living machine actually selects its authored standable ledge path");
    unsigned lives=g_ram[0x1fb3],old_probe=coop_item_probe_slot;
    coop_machine_stock=stock;coop_machine_protect=1;coop_machine_hp_seen=0;
    uint8_t energy[2][X2_COOP_ENERGY_BYTES];unsigned start_body[2][2];
    if(!stock)X2CoopContextCapture(&coop_context,g_ram);
    for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
      uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      if(!stock)memcpy(energy[seat],coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES);
      b[0x27]=(uint8_t)(128|(seat?9:5));b[0x28]=128;
      b[0x88]|=128; /* Cover an already-started hardware tail before9428. */
      if(mask&(1u<<seat)) {
        /* DB8B is {0,+84,53,8}; native feet=bodyY+13. Respect the
         * actual actor's vertical orientation when finding its top.
         * Start six pixels above that surface, with no support/ground seed. */
        int top=(int)my+(g_ram[machine+0x11]&128?-84:84)-8;
        coop_place(b,mx+(seat?4:-4),(unsigned)(top-19));memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
        memset(b+0x1a,0,4);b[4]=b[7]=0;
      } else {
        unsigned support=coop_machine_platform(0);
        /* After all cannon defeats the parent supplies CD94=3. The original
         * item17 starts vertical travel only for2 (02:E1D8..E205), so this
         * authored support stays stationary without any supplied phase. */
        check(support && g_ram[support+1]==2 && !g_ram[support+2] && g_ram[0x1cd94]==3 &&
            abs((int)coop_word(g_ram+support+5)-(int)mx)>=80,
            "native cannon aftermath supplies a genuinely stationary separated non-rider platform");
        coop_machine_above_platform(b,support,seat?-4:4);memset(b+0x1a,0,4);
      }
      start_body[seat][0]=coop_word(b+5);start_body[seat][1]=coop_word(b+8);
    }
    memset(coop_machine_top,0,sizeof(coop_machine_top));memset(coop_machine_carry,0,sizeof(coop_machine_carry));
    memset(coop_machine_aligned,0,sizeof(coop_machine_aligned));memset(coop_machine_moved,0,sizeof(coop_machine_moved));
    memset(coop_machine_pending,0,sizeof(coop_machine_pending));memset(coop_machine_top_pending,0,sizeof(coop_machine_top_pending));
    /* Real neutral controllers establish ground/support after the one
     * formation placement, rather than supplying those result flags. */
    for(unsigned tick=0;tick<8;++tick) {
      for(unsigned s=0;s<(stock?1u:2u);++s)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(s))[0x28]=128;
      coop_charged_native_frame(0,8);
    }
    for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
      const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      if(!(mask&(1u<<seat)))check(((b[0x2b]|b[0x2c])&4) && !b[2],"actual neutral control settles the non-rider on its stationary authored support");
      start_body[seat][0]=coop_word(b+5);start_body[seat][1]=coop_word(b+8);
    }
    coop_machine_slot=machine;coop_machine_stock=stock;coop_machine_active=1;coop_item_probe_slot=machine;
    coop_machine_updates=coop_machine_duplicate=0;coop_machine_last_world=~0u;
    unsigned world=coop_world_updates,start_x=mx,start_y=my;
    for(unsigned tick=0;tick<240 && coop_machine_updates<96;++tick) {
      for(unsigned seat=0;seat<(stock?1u:2u);++seat)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
      frame(0);
    }
    coop_machine_active=0;coop_item_probe_slot=old_probe;
    if(!stock)X2CoopContextCapture(&coop_context,g_ram);
    unsigned updates=coop_machine_updates,starts=coop_world_updates-world;
    bool bad=updates!=96 || starts<95 || starts>97 || coop_machine_duplicate || g_ram[0x1fb3]!=lives || !g_ram[machine];
    for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
      const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      bool rider=(mask&(1u<<seat))!=0;
      if(rider?(coop_machine_top[seat]<16 || coop_machine_aligned[seat]<16 || coop_machine_carry[seat]<16):
          (coop_machine_top[seat] || coop_machine_carry[seat] || coop_word(b+5)!=start_body[seat][0] || coop_word(b+8)!=start_body[seat][1]))bad=true;
      if(coop_machine_moved[seat] || coop_word(g_ram+machine+5)!=start_x || coop_word(g_ram+machine+8)!=start_y)bad=true;
      if((b[0x27]&127)!=(seat?9:5) || (!stock && (coop_context.players[seat].status!=X2_COOP_ALIVE || memcmp(energy[seat],coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES))))bad=true;
      printf("Native machine rider: roster=%u lane=%u mask=%u seat=%u completed=%u world_starts=%u duplicate=%u top=%u aligned=%u carry=%u moving_carry=%u machine_delta=%d,%d body=%u,%u HP=%u lives=%u/%u\n",
          coop_context.players[0].character,lane,mask,seat,updates,starts,coop_machine_duplicate,coop_machine_top[seat],coop_machine_aligned[seat],coop_machine_carry[seat],coop_machine_moved[seat],
          (int)coop_word(g_ram+machine+5)-(int)start_x,(int)coop_word(g_ram+machine+8)-(int)start_y,
          coop_word(b+5),coop_word(b+8),b[0x27]&127,g_ram[0x1fb3],lives);
    }
    if(stock) {
      check(!bad,"original X and Zero positively land on the earned stationary ledge and retain its exact zero carry");
      check(X2ZeroGeometrySelect(&shape,false) && X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"machine reference restores co-op attachment");
    } else {
      if(bad)coop_machine_bad|=1u<<(coop_context.players[0].character*4+lane-2);
      coop_combat_replay("actual machine rider ownership and native motion retain canonical rollback");
    }
    coop_machine_protect=0;
  }
  coop_machine_seen|=1u<<coop_context.players[0].character;
  printf("Native earned machine decision: roster=%u seen=%u; DB5F phase4 has native zero displacement, not a moving-platform claim\n",coop_context.players[0].character,coop_machine_seen);
  check(X2Display_SetFixedAspect(NULL),"earned machine restores adaptive offline aspect");
  check(RtlLoadSnapshotFromMemory(source,n),"machine rider restores the original encounter");
}
