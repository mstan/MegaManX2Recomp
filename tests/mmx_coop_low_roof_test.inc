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
/* The earlier breakable column and shaft route are explicit prerequisites
 * bypassed by position only. The tested lower roof and its control results
 * remain native. Place after the earlier terrain work so an intact column
 * cannot eject the approach before02:EB53 reads the real body coordinates. */
static struct {unsigned active,y,placements;} coop_roof_route;
static void coop_roof_route_position(CpuState *cpu,uint32_t pc) {
  if(!coop_roof_route.active || (pc&0x7fffff)!=0x0894c3 || cpu->D!=X2_COOP_BODY)return;
  check(!X2CoopRuntimeAttached(),"earlier roof-route bypass runs only in the detached original prerequisite");
  uint8_t *b=g_ram+X2_COOP_BODY;coop_place(b,1384,coop_roof_route.y);
  memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);++coop_roof_route.placements;
}
static bool coop_roof_upper_targets(void) {
  return coop_word(g_ram+0x1e7e)==1024 && coop_word(g_ram+0x1e6e)==1280 && coop_word(g_ram+0x1e70)==1408;
}
static void coop_roof_approach_region(unsigned caster) {
  if(coop_roof_upper_targets())return;
  check(!X2CoopRuntimeAttached(),"the earlier EF6F approach remains an original-only position prerequisite");
  /* DE9E..DEB7 requests bodyX minus the actual right deadzone; DE7F..DE8F
   * clips each native camera step by1E64. The initial bounds admit this
   * target. Add one update for the first completed-controller placement and
   * one for the newly streamed region's next actor update (CE73 actors run
   * before CF26's streamer). This is earlier-route preparation, not Dash. */
  unsigned start=coop_word(g_ram+0x1e5d),zone=coop_word(g_ram+0x1e86),rate=coop_word(g_ram+0x1e64);
  check(rate && zone<1384,"the actual native camera supplies its positive tracking rate and right deadzone");
  unsigned target=1384-zone;
  check(target>=coop_word(g_ram+0x1e66) && target<=coop_word(g_ram+0x1e68),
      "the earlier region approach's native camera target lies within its untouched current bounds");
  unsigned distance=start>target?start-target:target-start,budget=(distance+rate-1)/rate+2,step=0;
  coop_roof_route.y=959;coop_roof_route.active=1;coop_roof_route.placements=0;
  for(;step<budget && !coop_roof_upper_targets();++step) {
    check(959<=coop_word(g_ram+0x1e6c)+240,"the fixed earlier-route point stays above the actual native fatal boundary");
    coop_charged_native_frame(0,8);
    const uint8_t *b=coop_roof_body(caster,true);
    check(b[1]==2 && (b[0x27]&127) && b[2]!=0x0c,"source-distance-bounded original camera approach preserves the living controller");
  }
  coop_roof_route.active=0;
  printf("Native roof EF6F approach: roster=%u updates=%u/%u start_cameraX=%u wanted_cameraX=%u distance=%u native_tracking=%u actual_cameraX=%u actual_body=%u,%u targets=%u/%u/%u\n",
      coop_context.players[0].character,step,budget,start,target,distance,rate,coop_word(g_ram+0x1e5d),
      coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8),coop_word(g_ram+0x1e6e),coop_word(g_ram+0x1e70),coop_word(g_ram+0x1e7e));fflush(stdout);
  check(coop_roof_upper_targets(),"the finite earlier-route camera approach actually earns EF6F before lower-roof admission starts");
}
static void coop_roof_admit(unsigned caster,bool stock) {
  unsigned step=0,y=coop_word(coop_roof_body(caster,stock)+8);
  bool upper=coop_roof_upper_targets(),lower=upper && coop_word(g_ram+0x1e78)==1024,entry=false;
  coop_roof_route.active=coop_roof_route.placements=0;
  if(!lower)check(stock && !X2CoopRuntimeAttached(),"native original alone prepares the bypassed earlier route before matched roof controls");
  coop_roof_admission_state(caster,stock,step,y);
  for(;step<180;++step) {
    /* EF6F's fixed1384/959 lies in1376<=X<1408,944<=Y<976. Its real
     * commands2E/60/71 write maxY1024 and X1280..1408. F081's1384/1136
     * lies in1120<=Y<1152; command23 writes minY1024. EB53 checks only
     * actual body coordinates, never column destruction. Supply no command,
     * tile, camera, limit, action, velocity, support, HP or result byte. */
    unsigned safe=coop_word(g_ram+0x1e6c)+240;
    /* Original E09E..E0B0 clamps bodyX to currentXmax+248; E0B3..E0CC
     * enforces currentXmin+8. A legal target alone does not admit entry while
     * the original bounds are still panning. Place once only after it fits. */
    bool x_admits=1456>=coop_word(g_ram+0x1e66)+8 && 1456<=coop_word(g_ram+0x1e68)+248;
    if(!lower || (!entry && (safe<1183 || !x_admits))) {
      y=upper && safe>=1136?1136:959;
      check(y<=safe,"position-only route bypass stays above the actual native Ymax-plus256 fatal boundary");
      coop_roof_route.y=y;coop_roof_route.active=1;
    } else {
      coop_roof_route.active=0;
      if(!entry) {
        y=1183;
        for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
          uint8_t *b=coop_roof_body(stock?caster:seat,stock);coop_place(b,1456,y);
          memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
        }
        entry=true; /* Position only, then release all assistance to physics. */
      }
    }
    frame(0);const uint8_t *body=coop_roof_body(caster,stock);
    bool healthy=(body[0x27]&127)!=0 && body[2]!=0x0c;
    if(!stock)healthy&=coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE;
    if(!upper && coop_roof_upper_targets()) {
      upper=true;
      printf("Native roof prior-route bypass: roster=%u stock=%u step=%u region=EF6F target_maxY=%u target_X=%u/%u actual_xy=%u,%u\n",
          coop_context.players[0].character,stock,step+1,coop_word(g_ram+0x1e7e),coop_word(g_ram+0x1e6e),coop_word(g_ram+0x1e70),coop_word(body+5),coop_word(body+8));
    }
    if(upper && !lower && coop_word(g_ram+0x1e78)==1024) {
      lower=true;
      printf("Native roof prior-route bypass: roster=%u stock=%u step=%u region=F081 target_minY=%u actual_xy=%u,%u\n",
          coop_context.players[0].character,stock,step+1,coop_word(g_ram+0x1e78),coop_word(body+5),coop_word(body+8));
    }
    if(step==0 || !healthy || step==179)coop_roof_admission_state(caster,stock,step+1,y);
    check(healthy,"position-only earlier-route bypass and camera admission preserve actual living native controllers");
    bool idle=true;
    for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
      const uint8_t *b=coop_roof_body(stock?caster:seat,stock);
      idle&=b[1]==2 && !b[2] && (b[0x2b]&4) && coop_word(b+5)==1456 && coop_word(b+8)==1183;
    }
    unsigned cy=coop_word(g_ram+0x1e60);
    if(upper && lower && entry && !coop_roof_route.active && idle && cy<=1157 && cy+224>=1200 &&
        !g_ram[0x1f24] && !g_ram[0x1f2b] && !g_ram[0x1f63])break;
  }
  coop_roof_route.active=0;
  printf("Native roof prior-route bypass decision: roster=%u stock=%u upper_command=%u lower_command=%u position_calls=%u entry_released=%u steps=%u/180\n",
      coop_context.players[0].character,stock,upper,lower,coop_roof_route.placements,entry,step);
  coop_roof_admission_state(caster,stock,step,y);
  check(step<180 && !coop_roof_route.active,"native commands and camera admit a healthy actual grounded clear entry with all position assistance off before Dash");
}
static void coop_roof_functional(const void *source,size_t n,void *stopped,size_t capacity) {
  unsigned roster=coop_context.players[0].character,caster=roster==X2_COOP_ZERO?0:1,other=caster^1;
  check(RtlLoadSnapshotFromMemory(source,n),"functional Zero roof check restores the genuinely admitted co-op source");
  uint8_t hp[2]={coop_hurt_body(0)[0x27]&127,coop_hurt_body(1)[0x27]&127},energy[2][X2_COOP_ENERGY_BYTES];
  unsigned lives=g_ram[0x1fb3],other_x=coop_word(coop_hurt_body(other)+5),other_y=coop_word(coop_hurt_body(other)+8);
  for(unsigned seat=0;seat<2;++seat)memcpy(energy[seat],seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES);
  /* Reuse the clear entry and real directional preparation. From here only
   * ordinary inputs advance either body; no motion/action/support is supplied. */
  for(unsigned tick=0;tick<6;++tick)frame((tick<4?SNES_PAD_LEFT:0)<<(caster*12));
  unsigned entry=0;const uint8_t *b=coop_hurt_body(caster);
  for(;entry<32;++entry) {
    frame((SNES_PAD_A|SNES_PAD_LEFT)<<(caster*12));b=coop_hurt_body(caster);
    unsigned x=coop_word(b+5);if(x>=1418 && x<=1430 && coop_roof_short(b))break;
  }
  printf("Functional Zero roof entry: roster=%u caster=%u ticks=%u XY=%u,%u action=%02x/%02x box=%04x VX=%d ground=%02x/%02x standing_blocked=%u\n",
      roster,caster,entry,coop_word(b+5),coop_word(b+8),b[2],b[3],coop_word(b+0x20),(int16_t)coop_word(b+0x1a),b[0x2b],b[0x2c],coop_roof_standing(b));fflush(stdout);
  check(entry<32 && coop_word(b+8)==1183 && coop_roof_standing(b),"actual Zero Left+Dash enters the real low roof before functional stop/restart checks");
  for(unsigned tick=0;tick<8;++tick)frame(0);b=coop_hurt_body(caster);
  printf("Functional Zero roof stop: roster=%u caster=%u XY=%u,%u action=%02x/%02x box=%04x VX=%d facing=%02x ground=%02x/%02x\n",
      roster,caster,coop_word(b+5),coop_word(b+8),b[2],b[3],coop_word(b+0x20),(int16_t)coop_word(b+0x1a),b[0x69],b[0x2b],b[0x2c]);fflush(stdout);
  check(coop_roof_inside(b) && coop_roof_short(b) && coop_roof_standing(b) && !coop_word(b+0x1a),
      "released ordinary input naturally stops Zero inside the roof while retaining native14/B045 short grounded clearance");
  coop_roof_resources(caster,false,hp,energy,lives);
  size_t sn=RtlSaveSnapshotToMemory(stopped,capacity);check(sn,"the naturally stopped short Zero saves through the ordinary current-build path");
  coop_combat_replay("naturally stopped short Zero retains its eight-frame canonical rollback future");
  for(unsigned branch=0;branch<2;++branch) {
    check(RtlLoadSnapshotFromMemory(stopped,sn),"functional escape/turn restores the actual stopped current-build Zero state");
    unsigned start_x=coop_word(coop_hurt_body(caster)+5),direction=branch?SNES_PAD_RIGHT:SNES_PAD_LEFT,escape=0,correct_motion=0;
    for(;escape<32;++escape) {
      frame(direction<<(caster*12));b=coop_hurt_body(caster);
      int vx=(int16_t)coop_word(b+0x1a);unsigned x=coop_word(b+5);
      correct_motion|=branch?x>start_x && vx>0 && (b[0x69]&64):x<start_x && vx<0 && !(b[0x69]&64);
      check(!coop_roof_standing(b) || coop_roof_short(b),"normal restart and reversal never restore tall standing inside the actual roof");
      if((branch?x>=1446:x+6<1408) && coop_word(b+8)==1183)break;
    }
    unsigned recovery=0;
    for(;recovery<24;++recovery) {
      frame(0);b=coop_hurt_body(caster);
      if(b[1]==2 && !b[2] && b[3]==2 && coop_word(b+0x20)==0xa153 &&
          ((b[0x2b]|b[0x2c])&4) && !coop_word(b+0x1a) && !coop_roof_standing(b))break;
    }
    printf("Functional Zero roof escape: roster=%u caster=%u direction=%s steps=%u motion=%u recovery=%u XY=%u,%u action=%02x/%02x box=%04x VX=%d facing=%02x ground=%02x/%02x\n",
        roster,caster,branch?"right-turn":"left-restart",escape,correct_motion,recovery,coop_word(b+5),coop_word(b+8),b[2],b[3],coop_word(b+0x20),(int16_t)coop_word(b+0x1a),b[0x69],b[0x2b],b[0x2c]);fflush(stdout);
    check(escape<32 && correct_motion && recovery<24 && coop_word(b+8)==1183,
        "held direction alone restarts or reverses the stopped slide, escapes the roof and legally recovers full standing");
    check(coop_word(coop_hurt_body(other)+5)==other_x && coop_word(coop_hurt_body(other)+8)==other_y &&
        coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,
        "Zero roof controls preserve the uncommanded teammate's position and both living seats");
    coop_roof_resources(caster,false,hp,energy,lives);
  }
  coop_roof_seen|=1u<<(roster*2+caster);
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
  uint8_t setup_hp[2]={coop_hurt_body(0)[0x27]&127,coop_hurt_body(1)[0x27]&127},setup_energy[2][X2_COOP_ENERGY_BYTES];
  unsigned setup_lives=g_ram[0x1fb3];
  for(unsigned seat=0;seat<2;++seat)memcpy(setup_energy[seat],seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES);
  check(interp_bridge_add_pre_opcode_hook(0x0894c3,coop_roof_route_position),"position-only earlier-route bypass uses the existing completed native controller boundary");
  check(interp_bridge_add_pre_opcode_hook(0x00ce73,coop_item_update_observe),"earlier camera preparation reuses actual native world updates for its source-distance bound");
  /* Prepare once with an explicit earlier-column/shaft ROUTE BYPASS. This
   * claims no destruction or earlier route traversal. Both native region
   * commands, original camera follow and the lower roof stay real. No
   * class64 actor, tile change or route-clearance result is supplied. */
  for(unsigned d=0xd18;d<0x1518;d+=64)if(g_ram[d] && g_ram[d+0x26] && g_ram[d+10]!=0x64)
    coop_place(g_ram+d,coop_word(g_ram+0x1e5d)+1024,coop_word(g_ram+d+8));
  check(X2CoopContextSelect(&coop_context,g_ram,xseat),"roof route prerequisite projects the actual original X");coop_context.anchor=(uint8_t)xseat;
  check(X2CoopRuntimeDetach(),"position-only route bypass and native room commands execute original single-player code");X2CoopControllerSetRoutingEnabled(true);
  coop_roof_approach_region(xseat);coop_roof_admit(xseat,true);coop_roof_resources(xseat,true,setup_hp,setup_energy,setup_lives);
  check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"actual original lower-room source restores co-op attachment");
  uint8_t *other=coop_hurt_body(xseat^1);coop_place(other,1456,1183);other[4]=other[7]=0;
  memcpy(other+0x22,other+5,2);memcpy(other+0x24,other+8,2);
  frame(0);
  coop_roof_resources(xseat,false,setup_hp,setup_energy,setup_lives);
  n=RtlSaveSnapshotToMemory(source,cap);check(n,"position-only prior-route bypass and genuinely admitted lower room save before unchanged Dash comparisons");
  if(coop_human_scene_export("low-roof")) {
    check(RtlLoadSnapshotFromMemory(caller,caller_n),"human roof source restores its original caller");
    free(source);free(entered);free(caller);return;
  }
  if(getenv("MMX2_ZERO_ROOF_FUNCTIONAL_PROBE")) {
    coop_roof_functional(source,n,entered,cap);
    check(RtlLoadSnapshotFromMemory(caller,caller_n),"functional roof qualification restores its untouched caller");
    free(source);free(entered);free(caller);return;
  }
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
