/* ZER-011/025/026: one source-derived stage1 corridor. This is not the
 * rejected1384/943 solid volume. At1408..1439 the roof ends at1168 and
 * native floor starts1200, with clear approach/openings on both sides.
 * Ground Dash's actual CE4C side rows are Y-1,Y-10,Y+8, not the upward
 * CD95 ceiling query. Imported standing's upper side row is Y-18. */
static unsigned coop_roof_bad,coop_roof_seen;
static uint8_t *coop_roof_body(unsigned caster,bool stock) {return stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);}
static int coop_roof_tile(int x,int y) {return X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,x,y);}
static bool coop_roof_inside(const uint8_t *b) {
  unsigned x=coop_word(b+5);return x>=1414 && x<=1433 && coop_word(b+8)==1183;
}
static bool coop_roof_standing(const uint8_t *b) {
  int x=(int)coop_word(b+5),y=(int)coop_word(b+8);
  for(int dx=-6;dx<=6;dx+=6)for(int dy=-26;dy<=-18;dy+=8) {
    int type=coop_roof_tile(x+dx,y+dy);if(type>=0x33 && type<=0x3d)return true;
  }
  return false;
}
static bool coop_roof_short(const uint8_t *b) {
  return b[1]==2 && b[2]==0x14 && coop_word(b+0x20)==0xb045 && (b[0x2b]&4);
}
static void coop_roof_resources(unsigned caster,bool stock,const uint8_t hp[2],
    const uint8_t energy[2][X2_COOP_ENERGY_BYTES],unsigned lives) {
  check(g_ram[0x1fb3]==lives,"actual roof controls preserve shared lives");
  for(unsigned seat=stock?caster:0;seat<(stock?caster+1:2);++seat) {
    const uint8_t *b=coop_roof_body(seat,stock);
    const uint8_t *e=stock || seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
    check((b[0x27]&127)==hp[seat] && !memcmp(e,energy[seat],X2_COOP_ENERGY_BYTES),
        "actual roof traversal and control preserve private HP and all eighteen energy bytes");
  }
}
static void coop_roof_step(unsigned caster,bool stock,unsigned input) {
  for(unsigned seat=0;seat<(stock?1u:2u);++seat)coop_roof_body(seat,stock)[0x28]=128;
  frame(input<<((stock?0:caster)*12));
}
static void coop_roof_admission_state(unsigned caster,bool stock,unsigned step,unsigned wanted) {
  const uint8_t *b=coop_roof_body(caster,stock);
  printf("Native roof viewport admission: roster=%u caster=%u stock=%u step=%u wantedY=%u xy=%u,%u HP=%u action=%02x/%02x ground=%02x camera=%u,%u limits=%u/%u/%u/%u targets=%u/%u/%u/%u native_fatal_Y=%u floor=%02x\n",
      coop_context.players[0].character,caster,stock,step,wanted,coop_word(b+5),coop_word(b+8),b[0x27]&127,b[2],b[3],b[0x2b],
      coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),coop_word(g_ram+0x1e66),coop_word(g_ram+0x1e68),coop_word(g_ram+0x1e6a),coop_word(g_ram+0x1e6c),
      coop_word(g_ram+0x1e6e),coop_word(g_ram+0x1e70),coop_word(g_ram+0x1e78),coop_word(g_ram+0x1e7e),coop_word(g_ram+0x1e6c)+256,coop_roof_tile(1456,1200));
}
static void coop_roof_open_shaft(unsigned caster) {
  /* Reuse E149's original upper landing, actual walking/turnaround and
   * normal Wheel. The shaft's EF6F body rectangle lies INSIDE the intact
   * class64 column; it is not a legal position prerequisite until real
   * CBE5 destruction has incremented and cleared those five native cells. */
  coop_charged_native_inventory(8);coop_charged_native_select(8,caster,true);
  coop_wheel_hold_x=1384;coop_wheel_hold_y=900;
  coop_wheel_float(caster,true);coop_charged_native_frame(SNES_PAD_RIGHT,8);
  coop_wheel_float(caster,true);coop_charged_native_frame(0,8);
  unsigned settled=0;
  for(;settled<120 && !(g_ram[X2_COOP_BODY+0x2b]&4);++settled)coop_charged_native_frame(0,8);
  for(unsigned warm=0;warm<60;++warm)coop_charged_native_frame(0,8);
  unsigned walked=0;
  for(;walked<120 && coop_word(g_ram+X2_COOP_BODY+5)>1320;++walked)coop_charged_native_frame(SNES_PAD_LEFT,8);
  for(unsigned tick=0;tick<12;++tick)coop_charged_native_frame(tick<4?SNES_PAD_RIGHT:0,8);
  uint8_t *b=g_ram+X2_COOP_BODY;
  check(settled<120 && walked<120 && b[1]==2 && (b[0x27]&127) && (b[0x2b]&4) && (b[0x69]&64) &&
      coop_word(b+8)==895 && !g_ram[0x1f24] && !g_ram[0x1f2b] && !g_ram[0x1f63],
      "roof shaft prerequisite reuses the actual original grounded Wheel firing approach");
  coop_wheel_hold_x=coop_word(b+5);coop_wheel_hold_y=coop_word(b+8);
  unsigned cells[5],words[5],reserve=coop_word(g_ram+X2_COOP_ENERGY+6)&0x3fff,casts=0,cleared=0;
  for(unsigned i=0;i<5;++i){cells[i]=coop_wheel_cell(1384,912+i*16);words[i]=coop_word(g_ram+cells[i]);
    check(coop_roof_tile(1384,912+i*16)==0x34,"native roof shaft still owns each intact original breakable cell before Fire");}
  /* E149's actual single Wheel opens the upper THREE rows of this five-row
   * column (six cells across both columns). It does not clear all five.
   * Approach the newly exposed native floor before a subsequent real cast;
   * neither the remaining cells nor a grounded/support result is supplied. */
  for(;casts<3 && cleared<5;++casts) {
    if(casts) {
      unsigned first=0;while(first<5 && !coop_roof_tile(1384,912+first*16))++first;
      check(first<5,"another native Wheel has a remaining original shaft floor");
      coop_wheel_hold_x=1384;coop_wheel_hold_y=912+first*16-18;
      coop_wheel_float(caster,true);coop_charged_native_frame(0,8);
      unsigned settle=0;
      for(;settle<120;++settle) {
        coop_charged_native_frame(0,8);
        if((b[0x2b]&4) && coop_word(b+8)==912+first*16-17)break;
      }
      check(settle<120,"original physics lands on the next exposed intact shaft floor before another Fire");
      coop_wheel_hold_x=coop_word(b+5);coop_wheel_hold_y=coop_word(b+8);
    }
    unsigned seen=0,live=0,before=cleared;
    for(unsigned tick=0;tick<512;++tick) {
      coop_wheel_float(caster,true);coop_charged_native_frame(tick?0:SNES_PAD_Y,8);live=0;
      for(unsigned i=0;i<9;++i){const uint8_t *p=g_ram+X2_COOP_SHOTS+i*64;live+=p[0] && p[10]==0x0a;}
      seen|=live!=0;
    }
    cleared=0;
    for(unsigned i=0;i<5;++i) {
      bool air=!coop_roof_tile(1384,912+i*16);cleared+=air;
      check(coop_word(g_ram+cells[i])==(uint16_t)(words[i]+air),"every shaft cell retains its actual native one-time destruction response");
    }
    printf("Native roof shaft opening: roster=%u original_X=%u cast=%u Wheel_seen=%u retired=%u cleared=%u/5 reserve=%04x/%04x camera=%u,%u\n",
        coop_context.players[0].character,caster,casts+1,seen,!live,cleared,reserve,coop_word(g_ram+X2_COOP_ENERGY+6)&0x3fff,
        coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));
    check(seen && !live && cleared>before && (coop_word(g_ram+X2_COOP_ENERGY+6)&0x3fff)==reserve-(casts+1)*0x100,
        "each original Wheel opens further intact shaft cells, spends its own native unit and retires");
  }
  check(cleared==5,"actual original Wheel casts open all five shaft rows before room admission");
  unsigned cycle=0;
  for(;cycle<10 && b[0x33];++cycle){coop_charged_native_frame(SNES_PAD_R,8);for(unsigned tick=0;tick<3;++tick)coop_charged_native_frame(0,8);}
  check(!b[0x33],"actual native shoulder input restores Buster after the shaft-opening prerequisite");
}
static void coop_roof_admit(unsigned caster,bool stock) {
  unsigned y=coop_word(coop_roof_body(caster,stock)+8),step=0;
  coop_roof_admission_state(caster,stock,step,y);
  for(;step<180;++step) {
    /* Native00:E0CF..E0F7 kills at current Ymax+256, even if a lower native
     * target has not yet reached that current limit. Let the original camera
     * and its authored bounds follow position-only sixteen-pixel waypoints.
     * Supply no camera, limit, action, velocity, support or HP result. */
    unsigned safe=coop_word(g_ram+0x1e6c)+240,next=y+16;
    check(safe>=y,"native camera admission never crosses its actual fatal lower boundary");
    if(next>1183)next=1183;if(next>safe)next=safe;
    bool advanced=next!=y;y=next;
    /* 29:D6F2/id00:05 ->02:EF6F requires1376<=X<1408,944<=Y<976:
     * native target maxY1024 and X1280..1408. Below it,29:D731/id00:21
     * ->F081 requires the same X and1120<=Y<1152, target minY1024.
     * Stay in the genuinely opened shaft until BOTH native room commands
     * have executed. X1456 skips those rectangles and cannot unlock it. */
    bool unlocked=coop_word(g_ram+0x1e7e)==1024 && coop_word(g_ram+0x1e78)==1024;
    for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
      uint8_t *b=coop_roof_body(stock?caster:seat,stock);coop_place(b,unlocked?1456:1384,y);
      memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
    }
    frame(0);const uint8_t *body=coop_roof_body(caster,stock);
    bool healthy=(body[0x27]&127)!=0 && body[2]!=0x0c;
    if(!stock)healthy&=coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE;
    if(advanced || !healthy || step==179)coop_roof_admission_state(caster,stock,step+1,y);
    check(healthy,"position-only viewport admission preserves actual living native controllers");
    bool idle=true;
    for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
      const uint8_t *b=coop_roof_body(stock?caster:seat,stock);
      idle&=b[1]==2 && !b[2] && (b[0x2b]&4) && coop_word(b+5)==1456 && coop_word(b+8)==1183;
    }
    unsigned cy=coop_word(g_ram+0x1e60);
    if(y==1183 && idle && cy<=1157 && cy+224>=1200 &&
        !g_ram[0x1f24] && !g_ram[0x1f2b] && !g_ram[0x1f63])break;
  }
  coop_roof_admission_state(caster,stock,step,y);
  check(step<180,"the original camera and actual healthy grounded entry admit the same authored roof before dash input");
}
static void coop_low_roof_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap),*entered=malloc(cap),*caller=malloc(cap);
  check(source && entered && caller,"single authored roof comparison allocates its ordinary snapshots");
  size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"roof comparison saves the unchanged E172 grounded source");
  memcpy(caller,source,n);size_t caller_n=n;
  unsigned roster=coop_context.players[0].character,xseat=roster==X2_COOP_X?0:1;
  check(g_ram[0x1fad]==1,"roof comparison uses the documented stage1 body-room map");
  /* Verify the one authored shape directly; this does not search for another
   * coordinate or require the inapplicable upward-ceiling-clear proxy. */
  bool geometry=true;
  for(int x=1408;x<1440;++x) {
    geometry&=coop_roof_tile(x,1152)==0x3b && coop_roof_tile(x,1200)==0x3b;
    for(int y=1168;y<1200;++y)geometry&=coop_roof_tile(x,y)==0;
  }
  check(geometry,"one authored corridor retains its native solid roof, floor and thirty-two-pixel horizontal clearance");
  for(int x=1450;x<=1462;++x)for(int y=1157;y<1200;++y)
    geometry&=coop_roof_tile(x,y)==0;
  check(geometry,"single right entrance has genuine full standing clearance");
  check(coop_roof_tile(1392,1200)==0x3b && coop_roof_tile(1456,1200)==0x3b,
      "both authored corridor openings retain native floor");
  unsigned setup_hp[2]={coop_hurt_body(0)[0x27]&127,coop_hurt_body(1)[0x27]&127},setup_lives=g_ram[0x1fb3];
  /* Prepare this original world once, before the three unchanged Dash
   * comparisons. Earlier Wheel inventory/traversal is bypassed; destruction,
   * both room-limit commands, original camera follow and floor remain native.
   * Preserve class64's actual authored position and constructor. */
  for(unsigned d=0xd18;d<0x1518;d+=64)if(g_ram[d] && g_ram[d+0x26] && g_ram[d+10]!=0x64)
    coop_place(g_ram+d,coop_word(g_ram+0x1e5d)+1024,coop_word(g_ram+d+8));
  check(X2CoopContextSelect(&coop_context,g_ram,xseat),"roof shaft prerequisite projects the actual original X");coop_context.anchor=(uint8_t)xseat;
  check(X2CoopRuntimeDetach(),"native Wheel and room-unlock prerequisite execute original single-player code");X2CoopControllerSetRoutingEnabled(true);
  coop_roof_open_shaft(xseat);coop_roof_admit(xseat,true);
  check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"actual original lower-room source restores co-op attachment");
  uint8_t *other=coop_hurt_body(xseat^1);coop_place(other,1456,1183);other[4]=other[7]=0;
  memcpy(other+0x22,other+5,2);memcpy(other+0x24,other+8,2);memset(other+0x1a,0,4);
  frame(0);
  check((coop_hurt_body(0)[0x27]&127)==setup_hp[0] && (coop_hurt_body(1)[0x27]&127)==setup_hp[1] && g_ram[0x1fb3]==setup_lives,
      "original shaft destruction and native room admission preserve both earlier HP values and shared lives");
  n=RtlSaveSnapshotToMemory(source,cap);check(n,"actual opened shaft and natively admitted lower room save before Dash comparisons");
  unsigned original_traversed=0;
  for(unsigned lane=0;lane<3;++lane) {
    bool stock=lane==0;unsigned caster=lane<2?xseat:xseat^1;
    check(RtlLoadSnapshotFromMemory(source,n),"roof lane restores the same qualified original dash source");
    check(!coop_hurt_body(0)[0x33] && !coop_hurt_body(1)[0x33],"roof input source retains E172's native buster selection");
    for(unsigned d=0xd18;d<0x1518;d+=64)if(g_ram[d] && g_ram[d+0x26] && g_ram[d+10]!=0x64)
      coop_place(g_ram+d,coop_word(g_ram+0x1e5d)+1024,coop_word(g_ram+d+8));
    if(stock) {
      check(X2CoopContextSelect(&coop_context,g_ram,caster),"original roof control projects native X");coop_context.anchor=(uint8_t)caster;
      check(X2CoopRuntimeDetach(),"roof prerequisite runs the detached original controller");X2CoopControllerSetRoutingEnabled(true);
    } else check(original_traversed,"original native X qualifies the corridor before either co-op character");
    uint8_t hp[2]={0},energy[2][X2_COOP_ENERGY_BYTES]={{0}};unsigned lives=g_ram[0x1fb3];
    for(unsigned seat=stock?caster:0;seat<(stock?caster+1:2);++seat) {
      hp[seat]=coop_roof_body(seat,stock)[0x27]&127;
      memcpy(energy[seat],stock || seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES);
    }
    coop_roof_admit(caster,stock);coop_roof_resources(caster,stock,hp,energy,lives);
    /* E172's exact six preparation frames and twelve-frame dash-input
     * budget now run at the genuinely camera-admitted, standing-clear entry.
     * Observe native14 before entering the roof; no dash result is supplied. */
    for(unsigned tick=0;tick<6;++tick)coop_roof_step(caster,stock,tick<4?SNES_PAD_LEFT:0);
    check(!(coop_roof_body(caster,stock)[0x69]&64),"real E172 preparation turns the actual roof entrant left");
    unsigned acquired=0;
    for(;acquired<12;++acquired) {
      coop_roof_step(caster,stock,SNES_PAD_A|SNES_PAD_LEFT);const uint8_t *b=coop_roof_body(caster,stock);
      if(coop_roof_short(b) && (int16_t)coop_word(b+0x1a)<=-0x300)break;
    }
    const uint8_t *body=coop_roof_body(caster,stock);
    printf("Native roof actual dash prerequisite: roster=%u caster=%u stock=%u input_frames=%u action=%02x/%02x box=%04x ground=%02x facing=%02x VX=%04x xy=%u,%u\n",
        roster,caster,stock,acquired+1,body[2],body[3],coop_word(body+0x20),body[0x2b],body[0x69],coop_word(body+0x1a),coop_word(body+5),coop_word(body+8));
    check(acquired<12,"the exact E172 real dash input supplies native14/B045 before the roof approach");
    check(coop_word(body+5)>=1446 && coop_word(body+8)==1183,
        "genuine fresh native14 is observed in clear space before the authored roof edge");
    unsigned approach=0;
    for(;approach<32;++approach) {
      coop_roof_step(caster,stock,SNES_PAD_A|SNES_PAD_LEFT);body=coop_roof_body(caster,stock);
      if(coop_roof_inside(body))break;
    }
    body=coop_roof_body(caster,stock);
    printf("Native roof actual entry: roster=%u caster=%u stock=%u steps=%u xy=%u,%u action=%02x/%02x box=%04x standing_blocked=%u side=%02x/%02x/%02x\n",
        roster,caster,stock,approach,coop_word(body+5),coop_word(body+8),body[2],body[3],coop_word(body+0x20),coop_roof_standing(body),
        coop_roof_tile((int)coop_word(body+5)-6,1182),coop_roof_tile((int)coop_word(body+5)-6,1173),coop_roof_tile((int)coop_word(body+5)-6,1191));
    check(approach<32 && coop_roof_short(body) && coop_roof_standing(body),
        "actual native dash enters the authored roof with short side clearance and blocked standing rows");
    size_t en=RtlSaveSnapshotToMemory(entered,cap);check(en,"actual entered dash saves without supplying a slide state");
    unsigned through=0;
    for(;through<32 && coop_word(coop_roof_body(caster,stock)+5)+6>=1408;++through)
      coop_roof_step(caster,stock,SNES_PAD_A|SNES_PAD_LEFT);
    body=coop_roof_body(caster,stock);
    printf("Native roof actual traversal: roster=%u caster=%u stock=%u steps=%u xy=%u,%u action=%02x/%02x box=%04x VX=%04x\n",
        roster,caster,stock,through,coop_word(body+5),coop_word(body+8),body[2],body[3],coop_word(body+0x20),coop_word(body+0x1a));
    check(through<32 && coop_word(body+5)+6<1408 && coop_word(body+8)==1183,
        "original-positive native controls genuinely traverse and leave the low corridor");
    coop_roof_resources(caster,stock,hp,energy,lives);if(stock)original_traversed=1;
    for(unsigned branch=0;branch<2;++branch) {
      check(RtlLoadSnapshotFromMemory(entered,en),"roof control branch restores the actually entered native dash");
      unsigned states=0,lost_short=0,stopped=0,wall_stopped=0,turned=0,steps=0;
      for(;steps<8;++steps) {
        body=coop_roof_body(caster,stock);
        /* Stop before a further neutral update could leave the short roof.
         * C2ED's actual release/reverse test leads to BA72's native20 and
         * 9D85's standing recovery. Never manufacture zero velocity or14. */
        if(!branch && coop_word(body+5)<=1418)break;
        coop_roof_step(caster,stock,branch?(SNES_PAD_A|SNES_PAD_RIGHT):0);body=coop_roof_body(caster,stock);
        states|=body[2]==0x14?1:body[2]==0x18?2:body[2]==0x20?4:8;
        if(coop_roof_standing(body))lost_short+=!coop_roof_short(body);
        stopped=coop_roof_inside(body) && !coop_word(body+0x1a);
        wall_stopped=stopped && (body[0x5e]&3) && coop_roof_standing(body);
        turned=(body[0x69]&64) && (int16_t)coop_word(body+0x1a)>=0x300 && coop_roof_short(body);
        if((!branch && stopped) || (branch && turned))break;
      }
      body=coop_roof_body(caster,stock);
      printf("Native roof control decision: roster=%u caster=%u stock=%u branch=%s steps=%u xy=%u,%u action=%02x/%02x box=%04x ground=%02x facing=%02x VX=%04x standing_blocked=%u states_14_18_20_other=%x lost_short=%u stopped_inside=%u wall_stopped_inside=%u turned=%u\n",
          roster,caster,stock,branch?"reverse":"release",steps,coop_word(body+5),coop_word(body+8),body[2],body[3],coop_word(body+0x20),body[0x2b],body[0x69],coop_word(body+0x1a),coop_roof_standing(body),states,lost_short,stopped,wall_stopped,turned);
      if(stock && !branch)check(stopped && coop_roof_standing(body),
          "actual original release stops inside the roof before any imported slide decision");
      if(!stock && coop_context.players[caster].character==X2_COOP_ZERO &&
          (lost_short || (branch && !turned)))coop_roof_bad|=1u<<(roster*2+branch);
      coop_roof_resources(caster,stock,hp,energy,lives);
      if(!stock)coop_combat_replay("actual roof entry, control and native recovery preserve eight-frame canonical rollback");
    }
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original roof prerequisite restores the co-op attachment");
    else coop_roof_seen|=1u<<(roster*2+caster);
  }
  check(RtlLoadSnapshotFromMemory(caller,caller_n),"single authored roof check restores its original grounded source");free(source);free(entered);free(caller);
}
