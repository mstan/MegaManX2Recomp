/* CAM013/016, NET022/030: a bounded real-native independent-view gate.
 * Existing stage1 enrollment supplies the source. Only the camera policy,
 * presentation seat and matched damage protection are prerequisites. Native
 * inputs create movement, cameras, allocation, resource phases and pixels.
 * NET030 also bypasses physical backtracking at one authored resource plane;
 * its explicit position/Y-hold prerequisite supplies no phase or upload.
 * The opt-in NET021 case below adds one diagonal caller; later rooms and
 * encounter pans remain separate. */
enum { COOP_VIEW_SAMPLES=6,COOP_VIEW_STEP=64 };
typedef struct CoopNativeViewPicture {int x,y;unsigned chr,palette;uint32_t pixels[256*224];} CoopNativeViewPicture;
static CoopNativeViewPicture coop_view_original[COOP_VIEW_SAMPLES];
static unsigned coop_view_native_seen,coop_view_native_bad;
static unsigned coop_view_effects_seen;
static bool coop_view_resource_span,coop_view_chr_span,coop_view_mixed_xy;
static bool coop_view_resource_stock;
static int coop_view_resource_hover_seat=-1;
enum { COOP_RESOURCE_WEST_X=2304-32,COOP_RESOURCE_WEST_Y=384-17 };
static CoopNativeViewPicture coop_view_resource_still[COOP_VIEW_SAMPLES];
static uint16_t coop_view_chr_before[4416/2],coop_view_chr_after[4416/2];
static bool coop_view_chr_after_seen;
static uint16_t coop_view_animation_colors[2][7];
static unsigned coop_view_animation_seen;
static uint8_t coop_view_resource_mask[2][COOP_VIEW_SAMPLES][256*224];
static bool coop_view_resource_control[2][COOP_VIEW_SAMPLES];
static void coop_view_resource_protect(CpuState *cpu,uint32_t pc) {
  if(!coop_view_resource_span && !coop_view_chr_span && !coop_view_mixed_xy)return;
  unsigned at=pc&65535;
  if(at!=0x9428 && (at!=0x94c3 || cpu->D!=X2_COOP_BODY ||
      (!coop_view_resource_stock && X2CoopRuntimeController()->pass)))return;
  /* Entry9428 precedes native PEA09D8/PLD and core9430; D is still the
   * caller. Clear both bodies because the partner redirects straight to9430.
   * 943C..9443 must fold native88 into8A with the approach bit clear so
   * actual input/Fire remains available. At final94C3 the core has captured
   * the partner/restored primary/pass0; its earlier redirect skips us.
   * Arm both only then: D752 reads body88/8A, not28, before hostile contact.
   * Only native body state carries protection across rollback; no HP changes. */
  for(unsigned seat=0;seat<(coop_view_resource_stock?1u:2u);++seat) {
    uint8_t *b=coop_view_resource_stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
    if(at==0x9428)b[0x88]&=127;else b[0x88]|=128;
  }
}
static bool coop_native_idle_ready(void) {
  if(g_ram[0xd1]!=4 || g_ram[0xd2]!=4 || g_ram[0x1f24] || g_ram[0x1f2b] || g_ram[0x1f63])return false;
  for(unsigned seat=0;seat<2;++seat) {
    const X2CoopPlayer *p=&coop_context.players[seat];const uint8_t *b=coop_hurt_body(seat);
    if(p->status!=X2_COOP_ALIVE || p->transport.phase || b[1]!=2 || b[2] ||
        !(b[0x27]&127) || b[0x6e] || b[0xa3] || !((b[0x2b]|b[0x2c])&4))return false;
  }
  return true;
}
static void coop_native_idle_state(const char *name,unsigned ticks,bool stock) {
  printf("Native control readiness: name=%s ticks=%u stock=%u current=%u anchor=%u scene=%u/%u locks=%02x/%02x/%02x camera=%u,%u current_limits=%u/%u/%u/%u target_limits=%u/%u/%u/%u\n",
      name,ticks,stock,coop_context.current,coop_context.anchor,g_ram[0xd1],g_ram[0xd2],g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f63],
      coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),coop_word(g_ram+0x1e66),coop_word(g_ram+0x1e68),coop_word(g_ram+0x1e6a),coop_word(g_ram+0x1e6c),
      coop_word(g_ram+0x1e6e),coop_word(g_ram+0x1e70),coop_word(g_ram+0x1e78),coop_word(g_ram+0x1e7e));
  for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
    const X2CoopPlayer *p=&coop_context.players[seat];const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
    printf("Native control body: name=%s seat=%u status=%d phase=%d mode=%02x/%02x/%02x HP=%u ground=%02x/%02x forced=%02x/%02x xy=%u,%u\n",
        name,seat,stock?-1:(int)p->status,stock?-1:(int)p->transport.phase,b[1],b[2],b[3],b[0x27]&127,b[0x2b],b[0x2c],b[0x6e],b[0xa3],coop_word(b+5),coop_word(b+8));
  }
  fflush(stdout);
}
static unsigned coop_view_resource_animation(unsigned phase,unsigned *source) {
  if(phase!=1 || g_ram[0x1fad]!=1)return 0;
  const uint8_t *rom=g_snes->cart->rom;size_t bank=5u*32768u;
  /* Class33/sub1E:01:F200 ->08:C956 selects05:8110 through05:803C.
   * Header8E/07 names only CGRAM71..77. FramesEA1E/EA2C each last8
   * native animation calls;00/FFF9 loops. C92B decrements the real timer,
   * C9A3 writes0300+X andC9B2 requests its NMI upload throughA1. */
  if(coop_word(rom+bank+0x3c)!=0x8110 || rom[bank+0x110]!=0x8e || rom[bank+0x111]!=7 ||
      rom[bank+0x112]!=8 || rom[bank+0x115]!=8 || rom[bank+0x118] || coop_word(rom+bank+0x119)!=0xfff9)return 0;
  for(unsigned d=0x1818;d<0x1d18;d+=32) {
    unsigned pointer=coop_word(g_ram+d+0x14);
    if(!g_ram[d] || g_ram[d+10]!=0x33 || g_ram[d+11]!=0x1e || g_ram[d+1]!=4 ||
        g_ram[d+0x0f]!=0x8e || g_ram[d+0x18]!=7 || g_ram[d+0x13]>8 ||
        (pointer!=0x8112 && pointer!=0x8115))continue;
    for(unsigned frame=0;frame<2;++frame) {
      unsigned a=coop_word(rom+bank+0x113+frame*3);bool equal=a==(frame?0xea2c:0xea1e);
      for(unsigned i=0;equal && i<7;++i) {
        unsigned expected=coop_word(rom+bank+(a&32767)+i*2)&32767,index=71+i;
        equal=(g_ppu->cgram[index]&32767)==expected && (coop_word(g_ram+0x300+index*2)&32767)==expected;
      }
      /* The presented NMI palette can precede a live CPU script advance.
       * Require one whole authored frame, never seven independent colors. */
      if(equal){*source=a;return d;}
    }
  }
  return 0;
}
static void coop_view_resource_capture_animation(void) {
  if(!coop_view_resource_span || g_ram[0x1f1a]!=1 || g_ram[0xd1]!=4 || g_ram[0xd2]!=4)return;
  unsigned source=0;
  if(coop_view_resource_animation(1,&source)) {
    unsigned frame=source==0xea2c;
    /* Store actual completed native colors, never manufacture a palette from
     * the script pointer. The ordinary source approach supplies both frames. */
    memcpy(coop_view_animation_colors[frame],g_ppu->cgram+71,sizeof(coop_view_animation_colors[frame]));
    coop_view_animation_seen|=1u<<frame;
  }
}
static void coop_view_resource_palette(unsigned phase) {
  static const unsigned source[2][3]={{0xcf80,0xcfa0,0xcfe0},{0xd600,0xd560,0xd5e0}};
  static const unsigned destination[3]={16,32,64};
  bool equal=phase<2 && g_ram[0x1f1a]==phase && !g_ram[0xa1];
  const uint8_t *rom=g_snes->cart->rom;
  unsigned animation_source=0,animation=coop_view_resource_animation(phase,&animation_source),animated_colors=0;
  unsigned different=0,first=~0u,expected=0,actual=0,shadow=0,upload=0;
  for(unsigned group=0;phase<2 && group<3;++group)for(unsigned i=0;i<16;++i) {
    unsigned a=5u*32768u+(source[phase][group]&32767u)+i*2,index=destination[group]+i;
    if(animation && index>=71 && index<78){++animated_colors;continue;}
    unsigned want=coop_word(rom+a)&32767,got=g_ppu->cgram[index]&32767;
    if(want!=got){++different;if(first==~0u){first=index;expected=want;actual=got;
      shadow=coop_word(g_ram+0x300+index*2);upload=coop_word(g_ram+0x500+index*2);}}
  }
  equal&=!different;
  if(!equal)printf("Native resource palette first difference: count=%u index=%u ROM=%04x CGRAM=%04x RAM0300=%04x RAM0500=%04x\n",different,first,expected,actual,shadow,upload);
  printf("Native resource palette: roster=%u expected=%u actual=%u pending=%u native48=%u static=%u animated=%u controller=%04x animation_source=05:%04x\n",coop_context.players[0].character,phase,g_ram[0x1f1a],g_ram[0xa1],equal,48-animated_colors,animated_colors,animation,animation_source);
  check(equal,"all48 actual native colors match their static source or the one source-proven seven-color animation frame after NMI completion");
}
static void coop_view_resource_prepare(void) {
  /* Unmodified native06:A4C5+$1CE is the original stage1 checkpoint east
   * of29:D7D3. Its authored1808..3312/256..256 bounds avoid skipping the
   * actual preceding EF86/EF9C shaft unlocks. No camera/phase/VRAM/stream
   * result or terrain field is supplied. */
  check(g_ram[0x1fad]==1,"resource span reuses only the actual stage1 map");
  memset(g_ram+0x1f00,0,0x50);g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;
  g_ram[0x1fae]=0;g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;coop_checkpoint=1;
  check(interp_bridge_add_pre_opcode_hook(0x009fe9,coop_checkpoint_assist),"resource span selects its unmodified original checkpoint");
  g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
  unsigned tick=0;
  for(;tick<3000;++tick) {
    frame(0);coop_view_resource_capture_animation();
    /* Native stage_player_ready permits action22. ALIVE can therefore
     * precede the primary arrival and the second body's initialization.
     * Wait for both actual idle/grounded controllers, as the qualified
     * full-armor setup does, before freezing a resource-control source. */
    if(coop_checkpoint<0 && coop_native_idle_ready() && !g_ram[0xa1])break;
  }
  for(unsigned settle=0;settle<8;++settle){frame(0);coop_view_resource_capture_animation();}
  coop_native_idle_state("resource-source",tick,false);
  /* The ordinary rectangle ends at Y+16. The native floor query samples
   * the next pixel, Y+17; Y+16 is correctly clear above a flat floor. */
  int floor[2];for(unsigned seat=0;seat<2;++seat)floor[seat]=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,
      coop_word(coop_hurt_body(seat)+5),coop_word(coop_hurt_body(seat)+8)+17);
  printf("Native resource checkpoint: ticks=%u body=%u,%u/%u,%u camera=%u,%u palette=%u ground=%02x/%02x floor=%02x/%02x\n",tick,
      coop_word(coop_hurt_body(0)+5),coop_word(coop_hurt_body(0)+8),coop_word(coop_hurt_body(1)+5),coop_word(coop_hurt_body(1)+8),
      coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),g_ram[0x1f1a],
      coop_hurt_body(0)[0x2b],coop_hurt_body(1)[0x2b],floor[0],floor[1]);
  check(tick<3000 && coop_native_idle_ready() && g_ram[0x1fb4]==1 && coop_word(coop_hurt_body(0)+5)>2304 &&
      (coop_hurt_body(0)[0x2b]&4) && (coop_hurt_body(1)[0x2b]&4) &&
      floor[0]>0 && floor[0]<0x3e && floor[1]>0 && floor[1]<0x3e,
      "actual native checkpoint supplies living grounded bodies east of the authored palette boundary");
  coop_view_resource_palette(1);
  check(coop_view_animation_seen==3,"both counterfactual palette frames were actually presented by the native animation controller during the unchanged source approach");
}
static void coop_view_chr_prepare(void) {
  /* Unmodified stage0/checkpoint1 (06:A57C) starts4288/512, camera4160/512,
   * west of actual29:D49A class16/01 at4672/640. This bypasses the earlier
   * scripted bike; normal arrival/enrollment, camera and uploads stay native. */
  memset(g_ram+0x1f00,0,0x50);g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;
  g_ram[0x1fad]=0;g_ram[0x1fae]=0;g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;coop_checkpoint=1;
  check(interp_bridge_add_pre_opcode_hook(0x009fe9,coop_checkpoint_assist),"CHR span selects its unmodified original checkpoint");
  g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
  unsigned tick=0;for(;tick<3000;++tick){frame(0);if(coop_checkpoint<0 && coop_native_idle_ready())break;}
  for(unsigned settle=0;settle<8;++settle)frame(0);
  coop_native_idle_state("CHR-source",tick,false);
  const uint8_t *r=g_snes->cart->rom+0x29u*32768+(0xd49a&32767);
  check(tick<3000 && coop_native_idle_ready() && !g_ram[0x1fad] && g_ram[0x1fb4]==1 && !g_ram[0x1f19] &&
      coop_word(coop_hurt_body(0)+5)<4672 && coop_word(coop_hurt_body(1)+5)<4672 &&
      r[0]==2 && r[3]==0x16 && r[4]==1 && (coop_word(r+5)&8191)==4672 && coop_word(r+1)==640,
      "actual normal intro checkpoint supplies both living controllers west of its authored CHR plane");
  check(!g_ram[0x50] && !g_ram[0xa4],"the original CHR0 source has no unfinished upload before the native boundary");
  memcpy(coop_view_chr_before,g_ppu->vram+0x2700,sizeof(coop_view_chr_before));
}
static void coop_view_chr_upload(void) {
  const uint8_t *rom=g_snes->cart->rom,*list=rom+6u*32768+(0x9db0&32767);
  /* FDD1 sets1F19=1 and callsB0E1. Its nativeB101 list waits while
   * 1F38>=$40, queues chunks<=$0400 throughA4/0500 and yields815F for NMI.
   * Require the completed4416-byte2B:AD60 ->VRAM2700 upload, not just1F19. */
  bool source=coop_word(list)==4416 && coop_word(list+2)==0x2700 &&
      coop_word(list+4)==0xad60 && list[6]==0x2b && !coop_word(list+9);
  unsigned different=0,first=0,changed=0;
  for(unsigned i=0;i<4416;i+=2) {
    changed+=g_ppu->vram[0x2700+i/2]!=coop_view_chr_before[i/2];
    if(g_ppu->vram[0x2700+i/2]!=coop_word(rom+0x2bu*32768+(0xad60&32767)+i)){if(!different)first=i;++different;}
  }
  printf("Native CHR source contrast: roster=%u actual_changed_words=%u/%u\n",coop_context.players[0].character,changed,4416/2);
  printf("Native CHR upload: roster=%u phase=%u list=06:9DB0 source=%u bytes=4416 different_words=%u first_VRAM=%04x expected=%04x actual=%04x queueA4=%u admission1F38=%u\n",
      coop_context.players[0].character,g_ram[0x1f19],source,different,0x2700+first/2,
      coop_word(rom+0x2bu*32768+(0xad60&32767)+first),g_ppu->vram[0x2700+first/2],g_ram[0xa4],g_ram[0x1f38]);
  check(source && g_ram[0x1f19]==1 && !different && changed,"actual original CHR boundary changes its earlier source and completes every native queued VRAM word");
  memcpy(coop_view_chr_after,g_ppu->vram+0x2700,sizeof(coop_view_chr_after));coop_view_chr_after_seen=true;
}
static bool coop_view_resource_west_visible(bool stock,unsigned owner) {
  int x=coop_word(g_ram+0x1e5d),y=coop_word(g_ram+0x1e60);
  if(!stock){X2CoopView v=X2CoopViewsForPlayer(g_ram,&coop_context,owner,false);x=v.x;y=v.y;}
  return COOP_RESOURCE_WEST_X-12>=x && COOP_RESOURCE_WEST_X+12<x+256 &&
      COOP_RESOURCE_WEST_Y-20>=y && COOP_RESOURCE_WEST_Y+16<y+224;
}
static void coop_view_resource_cross(bool stock,unsigned owner,unsigned tick) {
  const uint8_t *r=g_snes->cart->rom+0x29u*32768+(0xd7d3&32767);
  uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(owner);
  /* 29:D7D3 is17/01 at2304,384. FD77 uses06:F1BA=05: body X,
   * not camera X or body Y. FD4F's west-side change invokesFDDF's high
   * nibble0 and realB1A8/NMI. Prepare one clear point two tiles west,
   * with the ordinary lower edge one pixel above the authored Y plane.
   * Physical backtracking/standing and transition timing are bypassed. */
  check(r[0]==2 && coop_word(r+1)==384 && r[3]==0x17 && r[4]==1 && (coop_word(r+5)&8191)==2304 &&
      coop_view_resource_west_visible(stock,owner) && b[1]==2 && b[2]!=0x0c && (b[0x27]&127) && !b[0x6e] && !b[0xa3],
      "resource position prerequisite retains its authored record, actual view and living native controller");
  bool clear=true;int first_x=0,first_y=0,first_type=0;
  for(int y=-20;y<=16;++y)for(int x=-10;x<=10;x+=5) {
    int type=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,COOP_RESOURCE_WEST_X+x,COOP_RESOURCE_WEST_Y+y);
    if(type && clear){clear=false;first_x=COOP_RESOURCE_WEST_X+x;first_y=COOP_RESOURCE_WEST_Y+y;first_type=type;}
  }
  if(!clear)printf("Native resource west prerequisite blocked: stock=%u tick=%u point=%d,%d class=%02x\n",stock,tick,first_x,first_y,first_type);
  check(clear,"the single source-derived west position has a clear actual native body footprint");
  coop_place(b,COOP_RESOURCE_WEST_X,COOP_RESOURCE_WEST_Y);
  b[4]=b[7]=0;memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);
  coop_view_resource_hover_seat=(int)owner;
  printf("Native resource position bypass: stock=%u owner=%u tick=%u body=%u,%u palette_before=%u camera=%u,%u\n",
      stock,owner,tick,coop_word(b+5),coop_word(b+8),g_ram[0x1f1a],coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));
}
static void coop_view_resource_hold_y(bool stock) {
  if(!coop_view_resource_span || coop_view_resource_hover_seat<0)return;
  uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body((unsigned)coop_view_resource_hover_seat);
  /* Raster-only approach: native Left still owns X and its velocity. */
  b[7]=0;b[8]=(uint8_t)COOP_RESOURCE_WEST_Y;b[9]=(uint8_t)(COOP_RESOURCE_WEST_Y>>8);
  memcpy(b+0x24,b+8,2);memset(b+0x1c,0,2);
}
static bool coop_view_resource_preserved(const uint8_t hp[2],const uint16_t energy[2][9],unsigned lives) {
  for(unsigned seat=0;seat<2;++seat) {
    const uint8_t *b=coop_hurt_body(seat);
    if((b[0x27]&127)!=hp[seat]) {
      printf("Native resource first conservation difference: stock=%u seat=%u HP=%u/%u mode=%02x/%02x/%02x protection88/8A=%02x/%02x xy=%u,%u\n",
          coop_view_resource_stock,seat,b[0x27]&127,hp[seat],b[1],b[2],b[3],b[0x88],b[0x8a],coop_word(b+5),coop_word(b+8));return false;
    }
    const uint8_t *e=seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
    for(unsigned i=0;i<9;++i) {
      unsigned now=coop_word(e+i*2)&0x3fff,want=energy[seat][i];
      if(now!=want) {
        unsigned high=(now&255)==(want&255);
        printf("Native resource first conservation difference: stock=%u seat=%u energy_byte=%u expected=%02x actual=%02x\n",
            coop_view_resource_stock,seat,i*2+high,(want>>(high*8))&255,(now>>(high*8))&255);return false;
      }
    }
  }
  if(g_ram[0x1fb3]!=lives){printf("Native resource first conservation difference: stock=%u lives=%u/%u\n",coop_view_resource_stock,g_ram[0x1fb3],lives);return false;}
  return true;
}
static void coop_view_native_step(unsigned input,bool stock) {
  if(stock){coop_view_resource_hold_y(true);g_ram[X2_COOP_BODY+0x28]=128;frame(input);return;}
  for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;
  unsigned prior=coop_item_probe_slot,world=coop_world_updates,hardware=0;coop_item_probe_slot=~0u;
  do{coop_view_resource_hold_y(false);frame(input);++hardware;}while(coop_world_updates==world && hardware<16);
  coop_item_probe_slot=prior;
  check(coop_world_updates==world+1,"independent gate advances one actual native world update");
}
static unsigned coop_view_native_input(unsigned tick) {
  return (coop_view_resource_span?SNES_PAD_LEFT:SNES_PAD_RIGHT)|((tick%48)<16?SNES_PAD_B:0)|((tick%24)<2?SNES_PAD_Y:0);
}
static void coop_view_native_picture(CoopNativeViewPicture *out,int seat) {
  uint8_t enabled[2],windowed[2],math=g_ppu->cgadsub,select=g_ppu->cgwsel;
  memcpy(enabled,g_ppu->screenEnabled,2);memcpy(windowed,g_ppu->screenWindowed,2);
  /* Isolate the real BG1 scanout, retaining native CHR, palette, brightness
   * and scroll. World objects differ legitimately with a second AI target. */
  g_ppu->screenEnabled[0]=1;g_ppu->screenEnabled[1]=0;
  g_ppu->screenWindowed[0]=g_ppu->screenWindowed[1]=0;g_ppu->cgadsub=g_ppu->cgwsel=0;
  X2Display_SetPresentationSeat(seat);
  int x=coop_word(g_ram+0x1e5d),y=coop_word(g_ram+0x1e60),vx=x,vy=y;
  if(seat>=0)check(X2CoopRuntimePresentationView((unsigned)seat,&vx,&vy),"native independent sample has an actual authored view");
  out->x=X2Display_ExpandStageScroll((uint16_t)x,g_ppu->hScroll[0])+vx-x;
  out->y=X2Display_ExpandStageScroll((uint16_t)y,g_ppu->vScroll[0])+vy-y+1;
  out->chr=g_ram[0x1f19];out->palette=g_ram[0x1f1a];X2DrawPpuFrame();
  for(unsigned row=0;row<224;++row)memcpy(out->pixels+row*256,
      g_ppu->renderBuffer+(size_t)row*g_ppu->renderPitch+g_ppu->extraLeftRight*4,256*4);
  memcpy(g_ppu->screenEnabled,enabled,2);memcpy(g_ppu->screenWindowed,windowed,2);
  g_ppu->cgadsub=math;g_ppu->cgwsel=select;
}
static void coop_view_resource_scratch(Ppu *copy,Dma *dma,const Ppu *original,const Dma *original_dma,
    unsigned layer,const uint16_t *words,const uint16_t *colors,uint8_t *buffer,uint32_t *pixels) {
  /* Reuse the actual title raster/HDMA against copied PPU/DMA and a disposable
   * pixel surface. No native frame, resource phase, RAM or result is advanced.
   * Only these copied resource words differ in the counterfactual redraw. */
  *copy=*original;*dma=*original_dma;
  if(words)memcpy(copy->vram+0x2700,words,sizeof(coop_view_chr_before));
  if(colors)memcpy(copy->cgram+71,colors,sizeof(coop_view_animation_colors[0]));
  copy->screenEnabled[0]=(uint8_t)(1u<<layer);copy->screenEnabled[1]=0;
  copy->screenWindowed[0]=copy->screenWindowed[1]=0;copy->cgadsub=copy->cgwsel=0;
  PpuBeginDrawing(copy,buffer,original->renderPitch,original->renderFlags);
  PpuClearOverlayBindings(copy);
  Ppu *live=g_ppu,*snes_ppu=g_snes->ppu;Dma *live_dma=g_dma,*snes_dma=g_snes->dma;
  g_ppu=g_snes->ppu=copy;g_dma=g_snes->dma=dma;
  X2DrawPpuFrame();
  for(unsigned row=0;row<224;++row)memcpy(pixels+row*256,buffer+(size_t)row*copy->renderPitch+copy->extraLeftRight*4,256*4);
  g_ppu=live;g_snes->ppu=snes_ppu;g_dma=live_dma;g_snes->dma=snes_dma;
}
static void coop_view_resource_reference(CoopNativeViewPicture *out,unsigned sample,bool stationary,uint8_t *before,uint8_t *after,size_t cap) {
  static Ppu original,copy,port_control;static Dma original_dma,copy_dma;
  static uint32_t unchanged[256*224],different[256*224];
  original=*g_ppu;original_dma=*g_dma;coop_view_native_picture(out,-1);
  check(!original.renderVram,"native original sensitivity reference reads its actual copied VRAM");
  size_t bn=RtlNetplaySnapshotToMemory(before,cap);check(bn,"resource sensitivity keeps its actual original canonical source");
  uint8_t *buffer=calloc(224,original.renderPitch);check(buffer!=NULL,"resource sensitivity allocates one disposable native raster buffer");
  coop_view_resource_scratch(&copy,&copy_dma,&original,&original_dma,0,NULL,NULL,buffer,unchanged);
  check(!memcmp(unchanged,out->pixels,sizeof(unchanged)),"unchanged copied PPU and native HDMA redraw the exact original resource picture");
  if(!stationary && !sample) {
    /* The optimized PPU reads VRAM bits and CGRAM directly; its only color
     * cache is the5-bit brightness multiplier. Validate this scratch path
     * independently on one actually visible final-line palette index, using
     * another color already present in the native PPU. Real CGRAM-port writes
     * on a non-machine PPU must give the same pixels as a direct copied word.
     * Never change a resource phase, live PPU, game result or acceptance mask. */
    unsigned at=kPpuExtraLeftRight+128,pixel=copy.bgBuffers[0].data[at],index=pixel&255;
    uint16_t color=PpuPixelColor(&copy,pixel,at);unsigned rgb=copy.brightnessMult[color&31]<<16|
        copy.brightnessMult[(color>>5)&31]<<8|copy.brightnessMult[(color>>10)&31];
    check(rgb==(out->pixels[223*256+128]&0xffffff),"existing PPU raster identifies the actual original visible palette word at128,223");
    unsigned other=0;
    for(;other<128;++other) {
      unsigned c=original.cgram[other],v=copy.brightnessMult[c&31]<<16|
          copy.brightnessMult[(c>>5)&31]<<8|copy.brightnessMult[(c>>10)&31];
      if(v!=rgb)break;
    }
    check(other<128,"scratch control has another actually observed native background color");
    port_control=original;port_control.cgram[index]=original.cgram[other];
    coop_view_resource_scratch(&copy,&copy_dma,&port_control,&original_dma,0,NULL,NULL,buffer,different);
    unsigned changed=0;for(unsigned i=0;i<256*224;++i)changed+=(out->pixels[i]&0xffffff)!=(different[i]&0xffffff);
    port_control=original;ppu_write(&port_control,0x21,(uint8_t)index);
    ppu_write(&port_control,0x22,(uint8_t)original.cgram[other]);ppu_write(&port_control,0x22,(uint8_t)(original.cgram[other]>>8));
    coop_view_resource_scratch(&copy,&copy_dma,&port_control,&original_dma,0,NULL,NULL,buffer,unchanged);
    printf("Native sensitivity API control: roster=%u CHR=%u pixel=128,223 layer=%u CGRAM=%u color=%04x RGB=%06x other_CGRAM=%u other_color=%04x direct_pixels=%u port_RGB=%06x\n",
        coop_context.players[0].character,coop_view_chr_span,(pixel>>8)&15,index,color,rgb,other,original.cgram[other],changed,unchanged[223*256+128]&0xffffff);
    check(changed && !memcmp(different,unchanged,sizeof(different)) && (unchanged[223*256+128]&0xffffff)!=rgb,
        "copied native resource changes are visible and exactly match the real CGRAM-port raster without cache invalidation");
  }
  const uint16_t *words=NULL,*colors=NULL;unsigned animation=~0u;
  if(coop_view_chr_span) {
    if(out->chr==1)words=coop_view_chr_before;
    else if(out->chr==0 && coop_view_chr_after_seen)words=coop_view_chr_after;
  } else if(out->palette==1) {
    for(unsigned i=0;i<2;++i)if((coop_view_animation_seen&(1u<<i)) &&
        !memcmp(original.cgram+71,coop_view_animation_colors[i],sizeof(coop_view_animation_colors[i])))animation=i;
    check(animation<2 && coop_view_animation_seen==3,"the original sample retains its actually observed time-matched native animation frame");
    colors=coop_view_animation_colors[animation^1];
  }
  unsigned full=0,central=0;
  if(words || colors) {
    coop_view_resource_control[stationary][sample]=true;
    coop_view_resource_scratch(&copy,&copy_dma,&original,&original_dma,0,words,colors,buffer,different);
    for(unsigned y=0;y<224;++y)for(unsigned x=0;x<256;++x) {
      unsigned i=y*256+x;bool changed=(out->pixels[i]&0xffffff)!=(different[i]&0xffffff);
      coop_view_resource_mask[stationary][sample][i]=(uint8_t)changed;full+=changed;
      if(x>=32 && x<224 && y>=48 && y<192)central+=changed;
    }
    if(colors && !central) {
      coop_view_resource_scratch(&copy,&copy_dma,&original,&original_dma,1,NULL,NULL,buffer,unchanged);
      const Ppu *bg2_ppu=&copy;
      unsigned pixel=copy.bgBuffers[0].data[kPpuExtraLeftRight+128],index=pixel&255;
      printf("Native animation current BG2 source: stationary=%u sample=%u pixel=128,223 layer=%u CGRAM=%u color=%04x RGB=%06x tilebase=%04x tilemap=%04x\n",
          stationary,sample,(pixel>>8)&15,index,copy.cgram[index],unchanged[223*256+128]&0xffffff,PPU_bgTileAdr(bg2_ppu,1),PPU_bgTilemapAdr(bg2_ppu,1));
      coop_view_resource_scratch(&copy,&copy_dma,&original,&original_dma,1,NULL,colors,buffer,different);
      unsigned bg2=0;for(unsigned y=48;y<192;++y)for(unsigned x=32;x<224;++x)bg2+=(unchanged[y*256+x]&0xffffff)!=(different[y*256+x]&0xffffff);
      printf("Native animation sensitivity layer: stationary=%u sample=%u BG1_full=%u BG1_mask=%u BG2_mask=%u frame=05:%04x other=05:%04x\n",
          stationary,sample,full,central,bg2,animation?0xea2c:0xea1e,animation?0xea1e:0xea2c);
    }
  }
  printf("Native resource sensitivity: roster=%u CHR=%u stationary=%u sample=%u phase=%u control=%u full_pixels=%u mask_pixels=%u\n",
      coop_context.players[0].character,coop_view_chr_span,stationary,sample,coop_view_chr_span?out->chr:out->palette,words || colors,full,central);
  free(buffer);size_t an=RtlNetplaySnapshotToMemory(after,cap);check(an,"resource sensitivity restores its live original canonical state");
  same(before,RtlNetplaySnapshotHashedBytes(bn),after,RtlNetplaySnapshotHashedBytes(an),"scratch resource-only redraws preserve the complete actual native canonical source");
}
static void coop_view_native_replay(unsigned caster,unsigned tick) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap),*expected=malloc(cap),*actual=malloc(cap);
  check(source && expected && actual,"independent native replay buffers allocate");
  size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"separated native views save their actual history");
  uint8_t history[X2_COOP_VIEW_STATE_BYTES];X2CoopViewsSave(history);
  bool effects=getenv("MMX2_INDEPENDENT_EFFECTS_PROBE")!=NULL;
  uint8_t native_effects[24][2][X2_COOP_SHOT_BYTES+X2_COOP_AUX_BYTES],hp[2],reserves[2][X2_COOP_ENERGY_BYTES];
  unsigned lives=g_ram[0x1fb3];
  for(unsigned seat=0;seat<2;++seat) {
    const uint8_t *energy=seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
    hp[seat]=coop_hurt_body(seat)[0x27]&127;memcpy(reserves[seat],energy,sizeof(reserves[seat]));
    if(effects)check(!coop_hurt_body(seat)[0x33],"separated effects prerequisite retains both native free Busters");
  }
  uint64_t pictures[2]={0},en=0;
  for(unsigned branch=0;branch<2;++branch) {
    check(RtlLoadSnapshotFromMemory(source,n),"separated native view history restores");
    if(branch)X2CoopViewsConfigure(true);
    uint8_t restored[X2_COOP_VIEW_STATE_BYTES];X2CoopViewsSave(restored);
    check(!memcmp(history,restored,sizeof(history)),"enabling a restored view preserves actual native pan/bounds/visit history");
    unsigned live[2]={0},exclusive[2]={0},submitted[2]={0};
    for(unsigned step=0;step<24;++step) {
      X2Display_SetPresentationSeat(branch?(int)(step&1):(int)caster);
      unsigned input=coop_view_native_input(tick+step)<<(caster*12);
      if(effects && step<2)input|=SNES_PAD_Y<<((caster^1)*12);
      coop_view_native_step(input,false);
      if(branch)for(unsigned draw=0;draw<2;++draw){X2Display_SetPresentationSeat((int)draw);X2DrawPpuFrame();}
      if(effects) {
        for(unsigned seat=0;seat<2;++seat) {
          uint8_t owned[X2_COOP_SHOT_BYTES+X2_COOP_AUX_BYTES];
          for(unsigned slot=0;slot<9;++slot) {
            const uint8_t *p=coop_hurt_owned_shot(seat,X2_COOP_SHOTS+slot*64);memcpy(owned+slot*64,p,64);
            /* E02/E128's actual normal Fire pellet is native class00. */
            if(!p[0] || p[10])continue;
            ++live[seat];X2CoopView own=X2CoopViewsForPlayer(g_ram,&coop_context,seat,false),other=X2CoopViewsForPlayer(g_ram,&coop_context,seat^1,false);
            int x=coop_word(p+5),y=coop_word(p+8);
            exclusive[seat]+=(x>=own.x && x<own.x+256 && y>=own.y && y<own.y+224) &&
                !(x>=other.x && x<other.x+256 && y>=other.y && y<other.y+224);
          }
          const uint8_t *aux=seat==coop_context.current?g_ram+X2_COOP_AUX:coop_context.players[seat].auxiliaries;
          memcpy(owned+X2_COOP_SHOT_BYTES,aux,X2_COOP_AUX_BYTES);
          if(!branch)memcpy(native_effects[step][seat],owned,sizeof(owned));
          else same(native_effects[step][seat],sizeof(owned),owned,sizeof(owned),"every actual native shot and auxiliary lifetime/phase is independent of displayed seat and redraw count");
        }
        const X2CoopWorldDrawList *world=X2CoopRuntimeVisibleWorld();
        for(unsigned i=0;i<world->count;++i) {
          const X2CoopWorldDraw *q=&world->actors[i];unsigned d=coop_word(q->address);
          if(d<X2_COOP_SHOTS || d>=X2_COOP_SHOTS+X2_COOP_SHOT_BYTES || (d-X2_COOP_SHOTS)%64 || !q->body[0] || q->body[10])continue;
          check(q->owner>=1 && q->owner<=2,"actual native visible Buster submission retains a valid creator tag");++submitted[q->owner-1];
        }
      }
    }
    if(effects) {
      for(unsigned seat=0;seat<2;++seat) {
        const uint8_t *energy=seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
        printf("Separated native owned effects: roster=%u branch=%u owner=%u live=%u creator_only=%u native_submissions=%u\n",coop_context.players[0].character,branch,seat,live[seat],exclusive[seat],submitted[seat]);
        check(live[seat] && exclusive[seat] && submitted[seat],"both actual Fire inputs positively produce live owner-bound native effects in their distinct simulation views");
        check((coop_hurt_body(seat)[0x27]&127)==hp[seat] && !memcmp(energy,reserves[seat],sizeof(reserves[seat])),"separated native free Fire preserves both personal HP and weapon reserves");
      }
      check(g_ram[0x1fb3]==lives,"separated native effects preserve team lives");
    }
    if(!branch){en=RtlNetplaySnapshotToMemory(expected,cap);check(en,"native independent expected future saves");}
    else{size_t an=RtlNetplaySnapshotToMemory(actual,cap);check(an,"native independent redrawn future saves");
      same(expected,RtlNetplaySnapshotHashedBytes(en),actual,RtlNetplaySnapshotHashedBytes(an),"displayed peer and redraw count preserve the actual native rollback future");}
    for(unsigned seat=0;seat<2;++seat){X2Display_SetPresentationSeat((int)seat);X2DrawPpuFrame();uint64_t hash=coop_render_picture_hash();
      if(!branch)pictures[seat]=hash;else check(pictures[seat]==hash,"restored independent views reproduce both actual native pictures");}
  }
  if(effects)coop_view_effects_seen|=1u<<coop_context.players[0].character;
  check(RtlLoadSnapshotFromMemory(source,n),"native view replay returns to its separated source");free(source);free(expected);free(actual);
}
static void coop_independent_native_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap),*before=malloc(cap),*after=malloc(cap);
  check(source && before && after,"native independent gate buffers allocate");
  size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"native independent gate retains its untouched stage1 source");
  coop_view_resource_span=getenv("MMX2_RESOURCE_SPAN_PROBE")!=NULL;
  coop_view_chr_span=getenv("MMX2_CHR_SPAN_PROBE")!=NULL;
  check(!coop_view_resource_span || !coop_view_chr_span,"palette and nonempty CHR spans use their separate authored originals");
  bool spans=coop_view_resource_span || coop_view_chr_span;
  coop_view_animation_seen=0;coop_view_chr_after_seen=false;
  memset(coop_view_resource_mask,0,sizeof(coop_view_resource_mask));memset(coop_view_resource_control,0,sizeof(coop_view_resource_control));
  coop_view_resource_stock=false;
  if(spans)check(interp_bridge_add_pre_opcode_hook(0x089428,coop_view_resource_protect) &&
      interp_bridge_add_pre_opcode_hook(0x0894c3,coop_view_resource_protect),"resource approaches bracket native damage protection around both completed controllers without blocking Fire");
  coop_view_resource_hover_seat=-1;
  uint8_t *entry=NULL;size_t entry_n=0;
  if(spans) {
    entry=malloc(cap);check(entry!=NULL,"resource span keeps its caller's original source");memcpy(entry,source,n);entry_n=n;
    if(coop_view_chr_span)coop_view_chr_prepare();else coop_view_resource_prepare();
    n=RtlSaveSnapshotToMemory(source,cap);check(n,"actual original resource checkpoint saves");
  }
  unsigned x=coop_context.players[0].character==X2_COOP_X?0:1,other=x^1,origin=coop_word(coop_hurt_body(x)+5),reference_move=0,reference_pan=0,resource_cross_tick=~0u,resource_approach_move=0;
  uint8_t resource_hp[2];uint16_t resource_energy[2][9];unsigned resource_lives=g_ram[0x1fb3];
  if(spans)for(unsigned seat=0;seat<2;++seat) {
    resource_hp[seat]=coop_hurt_body(seat)[0x27]&127;
    const uint8_t *e=seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
    for(unsigned i=0;i<9;++i)resource_energy[seat][i]=(uint16_t)(coop_word(e+i*2)&0x3fff);
  }
  int prior_renderer=snesrecomp_desktop_new_renderer();snesrecomp_desktop_set_new_renderer(1);
  check(X2Display_SetFixedAspect("native"),"native independent gate fixes the agreed geometry");
  check(X2CoopContextSelect(&coop_context,g_ram,x),"independent positive projects native X");coop_context.anchor=(uint8_t)x;
  check(X2CoopRuntimeDetach(),"independent positive executes original single-player code");X2CoopViewsConfigure(false);X2Display_SetPresentationSeat(-1);
  coop_view_resource_stock=true;
  coop_view_native_step(0,true);
  for(unsigned tick=0;tick<=(COOP_VIEW_SAMPLES-1)*COOP_VIEW_STEP;++tick) {
    if(!(tick%COOP_VIEW_STEP)) {
      if(spans)coop_view_resource_reference(&coop_view_original[tick/COOP_VIEW_STEP],tick/COOP_VIEW_STEP,false,before,after,cap);
      else coop_view_native_picture(&coop_view_original[tick/COOP_VIEW_STEP],-1);
    }
    if(tick<(COOP_VIEW_SAMPLES-1)*COOP_VIEW_STEP) {
      if(coop_view_resource_span && resource_cross_tick==~0u && coop_view_resource_west_visible(true,x)) {
        resource_approach_move=origin-coop_word(g_ram+X2_COOP_BODY+5);
        coop_view_resource_cross(true,x,tick);resource_cross_tick=tick;origin=coop_word(g_ram+X2_COOP_BODY+5);
      }
      coop_view_native_step(coop_view_native_input(tick),true);
    }
  }
  coop_view_resource_hover_seat=-1;
  reference_move=coop_view_resource_span?resource_approach_move+origin-coop_word(g_ram+X2_COOP_BODY+5):coop_word(g_ram+X2_COOP_BODY+5)-origin;
  reference_pan=(unsigned)(coop_view_resource_span?coop_view_original[0].x-coop_view_original[COOP_VIEW_SAMPLES-1].x:coop_view_original[COOP_VIEW_SAMPLES-1].x-coop_view_original[0].x);
  printf("Native independent original prerequisite: roster=%u Xseat=%u move=%u pan=%u source=%d,%d..%d,%d phases=%u/%u..%u/%u\n",coop_context.players[0].character,x,reference_move,reference_pan,coop_view_original[0].x,coop_view_original[0].y,coop_view_original[5].x,coop_view_original[5].y,coop_view_original[0].chr,coop_view_original[0].palette,coop_view_original[5].chr,coop_view_original[5].palette);
  check(reference_move>=192 && reference_pan>=64 && reference_pan<4096,coop_view_resource_span?
      "genuine original Left movement excluding the position bypass and native camera pan remain positive":
      "genuine original inputs traverse native terrain and move its camera before candidate decisions");
  if(coop_view_resource_span) {
    if(resource_cross_tick==~0u || coop_view_original[COOP_VIEW_SAMPLES-1].palette!=0) {
      coop_native_idle_state("resource-phase-after-position-approach",(COOP_VIEW_SAMPLES-1)*COOP_VIEW_STEP,true);
      for(unsigned d=0x1d18;d<0x1e58;d+=16)if(g_ram[d] && g_ram[d+10]==0x17 && g_ram[d+11]==1) {
        unsigned f=coop_word(g_ram+d+12);bool stream=f>=0xfa02 && f<=0xfffb;
        printf("Native resource phase controller: slot=%04x mode=%02x/%02x/%02x xy=%u,%u stream=%04x flag=%02x record=29:%04x palette=%u pending=%u\n",
            d,g_ram[d],g_ram[d+1],g_ram[d+2],coop_word(g_ram+d+5),coop_word(g_ram+d+8),f,stream?g_ram[f]:0,stream?coop_word(g_ram+f+3):0,g_ram[0x1f1a],g_ram[0xa1]);
      }
    }
    check(resource_cross_tick!=~0u && coop_view_original[0].palette==1 && coop_view_original[COOP_VIEW_SAMPLES-1].palette==0 &&
        coop_word(g_ram+X2_COOP_BODY+5)<COOP_RESOURCE_WEST_X && g_ram[X2_COOP_BODY+1]==2 && g_ram[X2_COOP_BODY+2]!=0x0c && (g_ram[X2_COOP_BODY+0x27]&127),
        "original resource controller earns palette1 to0 after the explicit position prerequisite and subsequent real Left movement");
    coop_view_resource_palette(0);
    check(coop_view_resource_preserved(resource_hp,resource_energy,resource_lives),"original resource position approach preserves both private HP, all eighteen meter bytes and shared lives");
  }
  if(coop_view_chr_span) {
    check(coop_view_original[0].chr==0 && coop_view_original[COOP_VIEW_SAMPLES-1].chr==1 && coop_word(g_ram+X2_COOP_BODY+5)>4672,
        "actual original Right input crosses29:D49A and selects its nonempty CHR1 source");
    coop_view_chr_upload();
    check(coop_view_resource_preserved(resource_hp,resource_energy,resource_lives),"original CHR crossing preserves both private HP, all eighteen meter bytes and shared lives");
  }
  if(spans) {
    check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets) && RtlLoadSnapshotFromMemory(source,n) &&
        X2CoopContextSelect(&coop_context,g_ram,x),"stationary resource control restores the identical native source");
    coop_context.anchor=(uint8_t)x;
    check(X2CoopRuntimeDetach(),"stationary resource control uses original single-player simulation");
    X2CoopViewsConfigure(false);X2Display_SetPresentationSeat(-1);coop_view_native_step(0,true);
    for(unsigned tick=0;tick<=(COOP_VIEW_SAMPLES-1)*COOP_VIEW_STEP;++tick) {
      if(!(tick%COOP_VIEW_STEP))coop_view_resource_reference(&coop_view_resource_still[tick/COOP_VIEW_STEP],tick/COOP_VIEW_STEP,true,before,after,cap);
      if(tick<(COOP_VIEW_SAMPLES-1)*COOP_VIEW_STEP)coop_view_native_step(0,true);
    }
    if(coop_view_chr_span)check(!g_ram[0x1f19],"stationary original west control retains actual CHR0");
    else coop_view_resource_palette(1);
  }
  check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"independent original positive restores co-op attachment");
  check(RtlLoadSnapshotFromMemory(source,n),"independent candidate restores exactly the original input source");
  coop_view_resource_stock=false;
  X2CoopViewsConfigure(true);X2Display_SetPresentationSeat((int)x);coop_view_native_step(0,false);
  unsigned stationary=coop_word(coop_hurt_body(other)+5),split=0,compared=0,differences=0,opaque=0,phases=0,sensitive=0,opposite_sensitive=0,opposite_controls=0,native_x_body=0;
  for(unsigned tick=0;tick<=(COOP_VIEW_SAMPLES-1)*COOP_VIEW_STEP;++tick) {
    check(coop_context.players[x].status==X2_COOP_ALIVE && coop_context.players[other].status==X2_COOP_ALIVE,"real independent route retains both actual players");
    const X2CoopWorldDrawList *world=X2CoopRuntimeVisibleWorld();
    for(unsigned i=0;i<world->count;++i)if(coop_word(world->actors[i].address)==X2_COOP_BODY &&
        world->actors[i].owner==x+1 && world->actors[i].body[0xe])++native_x_body;
    int vx[2],vy[2];for(unsigned seat=0;seat<2;++seat)check(X2CoopRuntimePresentationView(seat,&vx[seat],&vy[seat]),"both native independent seats have actual view histories");
    unsigned distance=(unsigned)abs(vx[0]-vx[1]);if(distance>split)split=distance;
    if(!(tick%COOP_VIEW_STEP)) {
      CoopNativeViewPicture candidate,still;const CoopNativeViewPicture *reference=&coop_view_original[tick/COOP_VIEW_STEP];
      size_t bn=RtlNetplaySnapshotToMemory(before,cap);check(bn,"native display-seat source snapshots");
      coop_view_native_picture(&candidate,(int)x);
      if(spans)coop_view_native_picture(&still,(int)other);
      else {X2Display_SetPresentationSeat((int)other);X2DrawPpuFrame();}
      X2Display_SetPresentationSeat((int)x);
      size_t an=RtlNetplaySnapshotToMemory(after,cap);check(an,"native display-seat result snapshots");
      same(before,RtlNetplaySnapshotHashedBytes(bn),after,RtlNetplaySnapshotHashedBytes(an),"rendering either actual seat never writes native simulation state");
      unsigned sample=0,bad=0,visible=0,moving_sensitive=0,still_sensitive=0,index=tick/COOP_VIEW_STEP;
      for(int row=48;row<192;++row)for(int col=32;col<224;++col) {
        int rx=candidate.x+col-reference->x,ry=candidate.y+row-reference->y;
        if(rx<32 || rx>=224 || ry<48 || ry>=192)continue;
        if(coop_view_resource_span && ((candidate.x+col>=2304)?1u:0u)!=reference->palette)continue;
        if(coop_view_chr_span && ((candidate.x+col>=4672)?1u:0u)!=reference->chr)continue;
        uint32_t a=candidate.pixels[row*256+col]&0xffffff,b=reference->pixels[ry*256+rx]&0xffffff;
        ++sample;bad+=a!=b;visible+=b!=0;
        if(spans)moving_sensitive+=coop_view_resource_mask[0][index][ry*256+rx];
      }
      unsigned current_phase=g_ram[coop_view_chr_span?0x1f19:0x1f1a],moving_phase=coop_view_chr_span?reference->chr:reference->palette;
      bool moving_opposite=spans && coop_view_resource_control[0][index] && moving_phase!=current_phase;
      opposite_controls+=moving_opposite;opposite_sensitive+=moving_opposite?moving_sensitive:0;
      if(spans) {
        const CoopNativeViewPicture *east=&coop_view_resource_still[tick/COOP_VIEW_STEP];
        unsigned east_samples=0,east_bad=0;
        for(int row=48;row<192;++row)for(int col=32;col<224;++col) {
          int rx=still.x+col-east->x,ry=still.y+row-east->y;
          if(rx<32 || rx>=224 || ry<48 || ry>=192 ||
              (coop_view_chr_span?still.x+col>=4672:still.x+col<2304))continue;
          ++east_samples;east_bad+=(still.pixels[row*256+col]&0xffffff)!=(east->pixels[ry*256+rx]&0xffffff);
          still_sensitive+=coop_view_resource_mask[1][index][ry*256+rx];
        }
        printf("Native stationary resource span: roster=%u CHR=%u tick=%u source=%d,%d actual=%d,%d global_phase=%u expected_phase=%u compared=%u different=%u\n",
            coop_context.players[0].character,coop_view_chr_span,tick,east->x,east->y,still.x,still.y,
            g_ram[coop_view_chr_span?0x1f19:0x1f1a],coop_view_chr_span?east->chr:east->palette,east_samples,east_bad);
        check((coop_view_chr_span?east->chr==0:east->palette==1) && east_samples>=4096 && !east_bad,
            "stationary independent resource span retains all original source pixels while the remote player crosses its authored phase plane");
        bool opposite=coop_view_resource_control[1][index] && (coop_view_chr_span?east->chr:east->palette)!=current_phase;
        opposite_controls+=opposite;opposite_sensitive+=opposite?still_sensitive:0;
        printf("Native compared resource sensitivity: roster=%u CHR=%u tick=%u moving=%u stationary=%u opposite_phase=%u\n",
            coop_context.players[0].character,coop_view_chr_span,tick,moving_sensitive,still_sensitive,(moving_opposite?moving_sensitive:0)+(opposite?still_sensitive:0));
        sensitive+=moving_sensitive+still_sensitive;
      }
      phases|=1u<<(reference->chr&15);phases|=1u<<(16+(reference->palette&15));compared+=sample;differences+=bad;opaque+=visible;
      printf("Native independent source sample: roster=%u Xseat=%u tick=%u source=%d,%d/%d,%d camera=%d,%d/%d,%d split=%u phases=%u/%u native_live=%u/%u compared=%u nonblack=%u different=%u\n",coop_context.players[0].character,x,tick,reference->x,reference->y,candidate.x,candidate.y,vx[0],vy[0],vx[1],vy[1],split,reference->chr,reference->palette,candidate.chr,candidate.palette,sample,visible,bad);
      if(tick && sample<4096)coop_view_native_bad|=1u<<(coop_context.players[0].character*3);
      if(bad)coop_view_native_bad|=2u<<(coop_context.players[0].character*3);
      if(tick==COOP_VIEW_STEP*3)coop_view_native_replay(x,tick);
    }
    if(tick<(COOP_VIEW_SAMPLES-1)*COOP_VIEW_STEP) {
      if(coop_view_resource_span && tick==resource_cross_tick)coop_view_resource_cross(false,x,tick);
      coop_view_native_step(coop_view_native_input(tick)<<(x*12),false);
    }
  }
  if(coop_view_resource_span) {
    check(coop_word(coop_hurt_body(x)+5)<COOP_RESOURCE_WEST_X && coop_word(coop_hurt_body(other)+5)>2304 &&
        (phases&(1u<<16)) && (phases&(1u<<17)),"both actual independent bodies retain opposite source spans after the genuine native palette transition");
  }
  if(coop_view_chr_span)check(coop_word(coop_hurt_body(x)+5)>4672 && coop_word(coop_hurt_body(other)+5)<4672 && (phases&1) && (phases&2),
      "both independent bodies retain opposite authored CHR spans after the actual original upload control");
  if(spans) {
    check(coop_view_resource_preserved(resource_hp,resource_energy,resource_lives),"independent resource approach preserves both private HP, all eighteen meter bytes and shared lives");
    printf("Native resource sensitivity decision: roster=%u CHR=%u compared_sensitive=%u opposite_controls=%u opposite_sensitive=%u\n",
        coop_context.players[0].character,coop_view_chr_span,sensitive,opposite_controls,opposite_sensitive);
    coop_view_native_replay(x,COOP_VIEW_SAMPLES*COOP_VIEW_STEP);
    check(sensitive && (!opposite_controls || opposite_sensitive),"actual compared source pixels positively distinguish the observed resource bytes, including applicable opposite-phase spans");
  }
  unsigned drift=(unsigned)abs((int)coop_word(coop_hurt_body(other)+5)-(int)stationary);
  check(native_x_body,"actual DMA-visible independent primitives include the native X body as well as its armor");
  printf("Native independent view decision: roster=%u Xseat=%u split=%u stationary_drift=%u compared=%u nonblack=%u different=%u phase_mask=%08x failures=%x\n",coop_context.players[0].character,x,split,drift,compared,opaque,differences,phases,coop_view_native_bad);
  if(split<64 || drift>8 || compared<4096*COOP_VIEW_SAMPLES || opaque<4096)coop_view_native_bad|=4u<<(coop_context.players[0].character*3);
  coop_view_native_seen|=1u<<coop_context.players[0].character;
  X2Display_SetPresentationSeat(-1);X2CoopViewsConfigure(false);snesrecomp_desktop_set_new_renderer(prior_renderer);
  check(X2Display_SetFixedAspect(NULL),"independent gate restores adaptive default presentation");
  check(RtlLoadSnapshotFromMemory(source,n),"independent gate restores its untouched native source");
  if(entry){check(RtlLoadSnapshotFromMemory(entry,entry_n),"resource span restores its caller's original stage source");free(entry);}
  coop_view_resource_hover_seat=-1;coop_view_resource_stock=false;coop_view_resource_span=coop_view_chr_span=false;PreparePpuFrame();free(source);free(before);free(after);
}

/* NET021/025/026/028, CAM008: one actual visible native retry-scan hostile
 * selected by its original Buster HP hit on the qualified input route.
 * No record/visit/result flag is set. The rejected D637 case is not reused.
 * This horizontal-gap case does not qualify diagonal or one-shot controllers. */
static unsigned coop_visit_seen;
static struct {unsigned active,flag,pending,s,d,outside,calls,outside_returns,bad,mixed,hp;} coop_visit_cull;
static struct {CoopRetryRecord record;unsigned caster,births,bad_births,culling,cull_returns,hold,xy[2][2];} coop_visit_mixed;
static bool coop_visit_inside(int x,int y,bool stock,int seat);
/* DAE5's free-slot search clears no old actor bytes. Keep the last actual
 * allocator caller and its stream recipe separately: +0C alone can survive
 * reuse by an unstreamed native child. DD51's JSL00:DA70 returns at DD55;
 * successful DAFF has its native DD54 return address on the stack. DD55's
 * success path initializes that allocation at DD5E..DD92. Observe this common
 * allocator gateway: original DCE9 may run AOT, which does not call the DD95
 * opcode hook. Confirm the actual initialized record before counting a birth;
 * unknown provenance must still fail rather than hide a possible live actor. */
static bool coop_visit_alloc_active;
static struct {unsigned caller,parent,stream,record,constructed;} coop_visit_alloc[15];
static void coop_visit_alloc_observe(CpuState *cpu,uint32_t pc) {
  unsigned d=cpu->X;
  if(!coop_visit_alloc_active || d<0xd18 || d>=0x10d8 || (d-0xd18)%64)return;
  unsigned i=(d-0xd18)/64;
  unsigned s=cpu->S;
  coop_visit_alloc[i].caller=g_ram[(s+1)&65535]|(unsigned)g_ram[(s+2)&65535]<<8|(unsigned)g_ram[(s+3)&65535]<<16;
  coop_visit_alloc[i].parent=cpu->D;
  coop_visit_alloc[i].stream=coop_visit_alloc[i].record=coop_visit_alloc[i].constructed=0;
  if((coop_visit_alloc[i].caller&0x7fffff)==0x00dd54) {
    unsigned flag=coop_word(g_ram+0x14),record=coop_word(g_ram+0x18);
    check(cpu->D==0 && cpu->DB==0x29 && flag>=0xfa00 && flag<=0xfffb &&
        record>=0x8000 && coop_word(g_ram+flag+3)==record,
        "the successful native stream allocation retains its actual WRAM entry and ROM29 recipe");
    coop_visit_alloc[i].stream=flag;coop_visit_alloc[i].record=record;
    if(coop_view_mixed_xy && record==coop_visit_mixed.record.rom && flag==coop_visit_mixed.record.ram) {
      ++coop_visit_mixed.births;
      coop_visit_mixed.bad_births+=!coop_visit_inside((int)coop_visit_mixed.record.x,(int)coop_visit_mixed.record.y,false,-1);
    }
  }
  (void)pc;
}
static struct {
  bool active,pending;unsigned d,s,shot,hp;
  CoopRetryRecord candidate,hit;
} coop_visit_hit;
static void coop_visit_hit_observe(CpuState *cpu,uint32_t pc) {
  if(!coop_visit_hit.active || coop_visit_hit.hit.rom)return;
  unsigned at=pc&0x7fffff,d=cpu->D,shot=cpu->X;
  if(at==0x08da9b) {
    coop_visit_hit.pending=false;
    if(d<0xd18 || d>=0x10d8 || (d-0xd18)%64 || !(g_ram[d+0x27]&127) ||
        shot<X2_COOP_SHOTS || shot>=X2_COOP_SHOTS+X2_COOP_SHOT_BYTES || (shot-X2_COOP_SHOTS)%64 ||
        !g_ram[shot] || g_ram[shot+10]!=g_snes->cart->rom[6u*32768u+(0xaf22u&32767u)] || g_ram[X2_COOP_BODY+0x33])return;
    unsigned flag=coop_word(g_ram+d+12);if(flag<0xf800 || flag>0xfffa)return;
    unsigned record=coop_word(g_ram+flag+3);if(record==0xd637)return;
    /*08:B862..B86A reads06:AF22[body59>>1] for the normal Buster;
     * weapon0 then jumps directly toB926, bypassing the AF61 dispatch.
     * Reuse the allocation/visible-rectangle/ROM identity decoder. DA9B
     * is reached only after the real projectile overlap succeeded. */
    unsigned wanted=coop_retry_wanted;coop_retry_wanted=record;coop_retry_record=(CoopRetryRecord){0};
    coop_retry_sample();coop_retry_wanted=wanted;
    if(coop_retry_record.slot!=d)return;
    coop_visit_hit.candidate=coop_retry_record;coop_visit_hit.d=d;coop_visit_hit.s=cpu->S;
    coop_visit_hit.shot=shot;coop_visit_hit.hp=g_ram[d+0x27]&127;coop_visit_hit.pending=true;
  } else if(at==0x08db78 && coop_visit_hit.pending && cpu->D==coop_visit_hit.d && cpu->S==coop_visit_hit.s) {
    coop_visit_hit.pending=false;
    if((g_ram[d+0x27]&127)>=coop_visit_hit.hp || !(g_ram[d+0x27]&128) || coop_word(g_ram+0x1f30)!=coop_visit_hit.shot)return;
    coop_visit_hit.hit=coop_visit_hit.candidate;
    printf("Original visible visit Buster hit: record=29:%04x flag=%04x slot=%04x class=%02x/%02x spawn=%u,%u HP=%u->%u shot=%04x camera=%u,%u\n",
        coop_visit_hit.hit.rom,coop_visit_hit.hit.ram,d,coop_visit_hit.hit.kind,coop_visit_hit.hit.sub,
        coop_visit_hit.hit.x,coop_visit_hit.hit.y,coop_visit_hit.hp,g_ram[d+0x27]&127,coop_visit_hit.shot,
        coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));
  }
}
static bool coop_visit_inside(int x,int y,bool stock,int seat) {
  if(stock){int dx=x-(int)coop_word(g_ram+0x1e5d),dy=y-(int)coop_word(g_ram+0x1e60);return dx>=-64 && dx<320 && dy>=-64 && dy<288;}
  for(unsigned i=0;i<2;++i){if(seat>=0 && i!=(unsigned)seat)continue;
    X2CoopView v=X2CoopViewsForPlayer(g_ram,&coop_context,i,false);int dx=x-v.x,dy=y-v.y;
    if(dx>=-64 && dx<320 && dy>=-64 && dy<288)return true;}
  return false;
}
static bool coop_visit_cross_xy(int x,int y) {
  X2CoopView a=X2CoopViewsForPlayer(g_ram,&coop_context,coop_visit_mixed.caster,false),
      b=X2CoopViewsForPlayer(g_ram,&coop_context,coop_visit_mixed.caster^1,false);
  return x-a.x>=-64 && x-a.x<320 && !(y-a.y>=-64 && y-a.y<288) &&
      !(x-b.x>=-64 && x-b.x<320) && y-b.y>=-64 && y-b.y<288;
}
static unsigned coop_visit_count(CoopRetryRecord r,unsigned *slot) {
  unsigned count=0;
  for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && coop_word(g_ram+d+12)==r.ram) {
    unsigned i=(d-0xd18)/64;
    check(coop_visit_alloc[i].caller || coop_visit_alloc[i].stream,
        "a candidate record pointer has actual native allocation or stream-construction provenance");
    if(coop_visit_alloc[i].stream!=r.ram || coop_visit_alloc[i].record!=r.rom) {
      check(coop_visit_alloc[i].caller && !coop_visit_alloc[i].stream,
          "a stale record pointer belongs to an observed unstreamed native allocation");
      continue;
    }
    if(!coop_visit_alloc[i].constructed) {
      check((g_ram[r.ram]&1) && g_ram[d+10]==r.kind && g_ram[d+11]==r.sub,
          "the observed native stream allocation actually initializes its selected record and live entry");
      coop_visit_alloc[i].constructed=1;
      printf("Native visit stream birth: slot=%04x alloc_return=%06x parent=%04x flag=%04x record=29:%04x class=%02x/%02x\n",
          d,coop_visit_alloc[i].caller,coop_visit_alloc[i].parent,r.ram,r.rom,g_ram[d+10],g_ram[d+11]);
    }
    ++count;if(slot)*slot=d;
  }
  return count;
}
static void coop_visit_cull_observe(CpuState *cpu,uint32_t pc) {
  if(!coop_visit_cull.active)return;unsigned at=pc&0xffffff,d=cpu->D;
  if(at==0x00d813){if(d<0xd18 || d>=0x10d8 || (d-0xd18)%64 || !g_ram[d] || coop_word(g_ram+d+12)!=coop_visit_cull.flag ||
      coop_visit_alloc[(d-0xd18)/64].stream!=coop_visit_cull.flag)return;
    coop_visit_cull.pending=1;coop_visit_cull.s=cpu->S;coop_visit_cull.d=d;
    coop_visit_cull.outside=!coop_visit_inside((int)coop_word(g_ram+d+5),(int)coop_word(g_ram+d+8),false,-1);
    coop_visit_cull.mixed=coop_view_mixed_xy && coop_visit_mixed.culling && coop_visit_cross_xy((int)coop_word(g_ram+d+5),(int)coop_word(g_ram+d+8));
    coop_visit_cull.hp=g_ram[d+0x27]&127;return;}
  if(at!=0x00d831 || !coop_visit_cull.pending || d!=coop_visit_cull.d || cpu->S!=coop_visit_cull.s)return;
  coop_visit_cull.pending=0;++coop_visit_cull.calls;
  coop_visit_cull.bad+=(cpu->_flag_C!=0)!=coop_visit_cull.outside;
  coop_visit_cull.outside_returns+=coop_visit_cull.outside && cpu->_flag_C;
  if(coop_visit_cull.outside && cpu->_flag_C && coop_visit_cull.mixed && coop_visit_cull.hp)++coop_visit_mixed.cull_returns;
}
static void coop_visit_register(void) {
  check(interp_bridge_add_pre_opcode_hook(0x00d813,coop_visit_cull_observe) &&
      interp_bridge_add_pre_opcode_hook(0x00d831,coop_visit_cull_observe) &&
      interp_bridge_add_pre_opcode_hook(0x00daff,coop_visit_alloc_observe),"visit gate observes existing native culling and successful stream-allocation gateways");
}
static void coop_visit_walk(unsigned input,unsigned tick,bool stock,unsigned caster) {
  unsigned pad=input|((tick%48)<16?SNES_PAD_B:0);coop_view_native_step(pad<<(stock?0:caster*12),stock);
}
static void coop_visit_sample(bool stock,unsigned caster) {
  if(stock){coop_retry_sample();return;}
  /* A non-anchor X reaches this record in his own authored view. Retain the
   * original decoder and exact visible rectangle without moving native WRAM. */
  X2CoopView view=X2CoopViewsForPlayer(g_ram,&coop_context,caster,false);
  coop_retry_sample_view(view.x,view.y);
}
static bool coop_visit_approach(bool stock,unsigned caster,CoopRetryRecord reference) {
  coop_retry_wanted=reference.rom;coop_retry_record=(CoopRetryRecord){0};
  for(unsigned tick=0;tick<300 && !coop_retry_record.rom;++tick){coop_visit_sample(stock,caster);if(!coop_retry_record.rom)coop_visit_walk(SNES_PAD_RIGHT,tick,stock,caster);}
  coop_visit_sample(stock,caster);
  if(!coop_retry_record.rom) {
    unsigned flag=reference.ram;const X2CoopViewState *history=X2CoopViewsState();
    X2CoopView views[2]={X2CoopViewsForPlayer(g_ram,&coop_context,0,false),X2CoopViewsForPlayer(g_ram,&coop_context,1,false)};
    printf("Native visit approach failure: roster=%u stock=%u caster=%u current=%u anchor=%u record=29:%04x flag=%04x bytes=%02x/%02x/%02x/%02x/%02x seen=%u canonical=%u,%u views=%d,%d/%d,%d history=%u/%u/%u/%u stage=%u mode=%02x/%02x resume=%06x D=%04x S=%04x\n",
        coop_context.players[0].character,stock,caster,coop_context.current,coop_context.anchor,reference.rom,flag,
        g_ram[flag],g_ram[flag+1],g_ram[flag+2],g_ram[flag+3],g_ram[flag+4],X2CoopViewsSeen(flag),
        coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),views[0].x,views[0].y,views[1].x,views[1].y,
        history->initialized,history->stage,history->valid,history->camera_valid,g_ram[0x1fad],g_ram[0xd1],g_ram[0xd2],interp_bridge_lle_resume_pc(),g_cpu.D,g_cpu.S);
    for(unsigned seat=0;seat<2;++seat) {
      const X2CoopPlayer *p=&coop_context.players[seat];const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:p->body;
      printf("Native visit approach body: seat=%u character=%u status=%u HP=%02x mode=%02x/%02x/%02x/%02x xy=%u,%u byte2A=%02x transport=%u\n",
          seat,p->character,p->status,b[0x27],b[0],b[1],b[2],b[3],coop_word(b+5),coop_word(b+8),b[0x2a],p->transport.phase);
    }
    for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d]) {
      unsigned i=(d-0xd18)/64,f=coop_word(g_ram+d+12),r=f>=0xfa00 && f<=0xfffb?coop_word(g_ram+f+3):0;
      int dx=(int)coop_word(g_ram+d+5)-(int)coop_word(g_ram+0x1e5d),dy=(int)coop_word(g_ram+d+8)-(int)coop_word(g_ram+0x1e60);
      int vx=(int)coop_word(g_ram+d+5)-views[caster].x,vy=(int)coop_word(g_ram+d+8)-views[caster].y;
      printf("Native visit approach slot: slot=%04x mode=%02x/%02x/%02x/%02x class=%02x/%02x HP=%02x visible=%02x xy=%u,%u pointer=%04x record=29:%04x canonical_visible=%u caster_visible=%u alloc_return=%06x parent=%04x birth_flag=%04x birth_record=%04x\n",
          d,g_ram[d],g_ram[d+1],g_ram[d+2],g_ram[d+3],g_ram[d+10],g_ram[d+11],g_ram[d+0x27],g_ram[d+14],coop_word(g_ram+d+5),coop_word(g_ram+d+8),f,r,
          dx>=32 && dx<=224 && dy>=32 && dy<=192,vx>=32 && vx<=224 && vy>=32 && vy<=192,
          coop_visit_alloc[i].caller,coop_visit_alloc[i].parent,coop_visit_alloc[i].stream,coop_visit_alloc[i].record);
    }
    fflush(stdout);
  }
  return coop_retry_record.rom!=0;
}
static unsigned coop_visit_leave(CoopRetryRecord r,bool stock,unsigned caster) {
  unsigned tick=0,last_hp=0,started_live=coop_visit_count(r,NULL);for(;tick<380;++tick){unsigned slot=0,count=coop_visit_count(r,&slot);
    if(count>1)break;if(count)last_hp=g_ram[slot+0x27]&127;
    if(!coop_visit_inside((int)r.x,(int)r.y,stock,-1) && !count && !(g_ram[r.ram]&1))break;
    coop_visit_walk(SNES_PAD_RIGHT,tick,stock,caster);
  }
  printf("Native visit departure: roster=%u stock=%u ticks=%u flag=%02x live=%u record_inside=%u last_HP=%u camera=%u,%u\n",coop_context.players[0].character,stock,tick,g_ram[r.ram],coop_visit_count(r,NULL),coop_visit_inside((int)r.x,(int)r.y,stock,-1),last_hp,coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));
  if(tick>=380 || coop_visit_count(r,NULL)) {
    X2CoopView a=X2CoopViewsForPlayer(g_ram,&coop_context,0,false),b=X2CoopViewsForPlayer(g_ram,&coop_context,1,false);
    printf("Native visit departure identity: record=29:%04x class=%02x/%02x flag=%04x bytes=%02x/%02x/%02x/%02x/%02x seen=%u views=%d,%d/%d,%d resume=%06x D=%04x S=%04x cull=%u/%u/%u\n",
        r.rom,r.kind,r.sub,r.ram,g_ram[r.ram],g_ram[r.ram+1],g_ram[r.ram+2],g_ram[r.ram+3],g_ram[r.ram+4],X2CoopViewsSeen(r.ram),
        a.x,a.y,b.x,b.y,interp_bridge_lle_resume_pc(),g_cpu.D,g_cpu.S,coop_visit_cull.calls,coop_visit_cull.outside_returns,coop_visit_cull.bad);
    for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && coop_word(g_ram+d+12)==r.ram) {
      unsigned i=(d-0xd18)/64;
      printf("Native visit counted slot: slot=%04x mode=%02x/%02x/%02x/%02x class=%02x/%02x HP=%02x visible=%02x box=%04x xy=%u,%u prior=%u,%u own_inside=%u alloc_return=%06x alloc_parent=%04x constructor_flag=%04x constructor_record=%04x raw=",
          d,g_ram[d],g_ram[d+1],g_ram[d+2],g_ram[d+3],g_ram[d+10],g_ram[d+11],g_ram[d+0x27],g_ram[d+14],coop_word(g_ram+d+0x20),
          coop_word(g_ram+d+5),coop_word(g_ram+d+8),coop_word(g_ram+d+0x22),coop_word(g_ram+d+0x24),
          coop_visit_inside((int)coop_word(g_ram+d+5),(int)coop_word(g_ram+d+8),stock,-1),coop_visit_alloc[i].caller,coop_visit_alloc[i].parent,coop_visit_alloc[i].stream,coop_visit_alloc[i].record);
      for(unsigned k=0;k<64;++k)printf("%02x",g_ram[d+k]);putchar('\n');
    }
    fflush(stdout);
  }
  check(tick<380 && (!started_live || last_hp) && !coop_visit_count(r,NULL) && !(g_ram[r.ram]&1) && !coop_visit_inside((int)r.x,(int)r.y,stock,-1),
      "no-Fire native departure retires the living record outside every actual activation rectangle");return tick;
}
static void coop_visit_return(CoopRetryRecord r,bool stock,unsigned caster) {
  unsigned tick=0;for(;tick<380 && !coop_visit_count(r,NULL);++tick)coop_visit_walk(SNES_PAD_LEFT,tick,stock,caster);
  unsigned slot=0,count=coop_visit_count(r,&slot);
  printf("Native visit reentry: roster=%u stock=%u ticks=%u flag=%02x live=%u slot=%04x HP=%u\n",coop_context.players[0].character,stock,tick,g_ram[r.ram],count,slot,slot?g_ram[slot+0x27]&127:0);
  check(tick<380 && count==1 && (g_ram[r.ram]&1),"actual native leave/reentry reallocates exactly the same authored record");
}
static unsigned coop_visit_kill(CoopRetryRecord r,bool stock,unsigned caster,unsigned ground) {
  unsigned slot=0,count=coop_visit_count(r,&slot),initial=slot?g_ram[slot+0x27]&127:0,lowest=initial,tick=0,inside=1;
  check(count==1 && initial,"native visit retirement starts with one genuinely living hostile");
  for(;tick<300 && coop_visit_count(r,&slot);++tick){
    if(coop_visit_count(r,NULL)!=1)break;
    const uint8_t *e=g_ram+slot;inside&=coop_visit_inside((int)coop_word(e+5),(int)coop_word(e+8),stock,-1);
    unsigned hp=e[0x27]&127;if(hp<lowest)lowest=hp;
    uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
    coop_place(body,r.x-96,ground);memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);memset(body+0x1a,0,4);body[0x28]=128;
    const uint8_t *eb=g_snes->cart->rom+0x30000+(coop_word(e+0x20)&32767);
    int ex=(int)coop_word(e+5)+(e[0x11]&64?-(int8_t)eb[0]:(int8_t)eb[0]),ey=(int)coop_word(e+8)+(int8_t)eb[1];
    /* Align actual emitted bullets with the real hostile's native box. Only
     * positions are assisted; HP, contact returns and retirement stay native. */
    for(unsigned i=0;i<9;++i){uint8_t *shot=stock?g_ram+X2_COOP_SHOTS+i*64:coop_hurt_owned_shot(caster,X2_COOP_SHOTS+i*64);
      if(!shot[0] || !coop_word(shot+0x20))continue;const uint8_t *sb=g_snes->cart->rom+0x30000+(coop_word(shot+0x20)&32767);
      coop_place(shot,(unsigned)(ex-(shot[0x11]&64?-(int8_t)sb[0]:(int8_t)sb[0])),(unsigned)(ey-(int8_t)sb[1]));}
    unsigned pad=(tick%12)==0?SNES_PAD_RIGHT|SNES_PAD_Y:0;coop_view_native_step(pad<<(stock?0:caster*12),stock);
    hp=g_ram[slot+0x27]&127;if(hp<lowest)lowest=hp;
  }
  printf("Native visit real retirement: roster=%u stock=%u ticks=%u HP=%u->%u remained_inside=%u flag=%02x live=%u\n",coop_context.players[0].character,stock,tick,initial,lowest,inside,g_ram[r.ram],coop_visit_count(r,NULL));
  check(tick<300 && lowest<initial && inside && !coop_visit_count(r,NULL) && !(g_ram[r.ram]&1) && coop_visit_inside((int)r.x,(int)r.y,stock,-1),
      "actual Buster contact retires the record while its authored point remains in view");return g_ram[r.ram];
}
static void coop_visit_energy(uint16_t out[2][9],bool stock,unsigned caster) {
  for(unsigned seat=0;seat<2;++seat){const uint8_t *e=stock?(seat==caster?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy):
      (seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy);
    for(unsigned i=0;i<9;++i)out[seat][i]=(uint16_t)(coop_word(e+i*2)&0x3fff);}
}
/* NET021 only: extend the accepted D646 caller with one diagonal case.
 * No new scene, native flags/actors, camera origin or cull result is supplied. */
static void coop_visit_mixed_position(CpuState *cpu,uint32_t pc) {
  if(!coop_view_mixed_xy || !coop_visit_mixed.hold || (pc&0x7fffff)!=0x0894c3 ||
      cpu->D!=X2_COOP_BODY || X2CoopRuntimeController()->pass)return;
  for(unsigned seat=0;seat<2;++seat) {
    uint8_t *b=coop_hurt_body(seat);coop_place(b,coop_visit_mixed.xy[seat][0],coop_visit_mixed.xy[seat][1]);
    memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
  }
}
static void coop_visit_mixed_follow(unsigned phase) {
  unsigned a=coop_visit_mixed.caster,b=a^1;CoopRetryRecord r=coop_visit_mixed.record;
  coop_visit_mixed.xy[a][0]=phase?640:128;coop_visit_mixed.xy[b][0]=phase?1280:128;
  coop_visit_mixed.xy[a][1]=phase==3?943:608;coop_visit_mixed.xy[b][1]=phase>=2?943:608;
  unsigned tick=0;
  for(;tick<300;++tick) {
    coop_view_native_step(0,false);
    if(phase<3 && !coop_visit_mixed.culling)check(!coop_visit_mixed.births && !coop_visit_count(r,NULL) && !(g_ram[r.ram]&1),
        "the authored record never allocates during the position-only outside-view approach");
    X2CoopView va=X2CoopViewsForPlayer(g_ram,&coop_context,a,false),vb=X2CoopViewsForPlayer(g_ram,&coop_context,b,false);
    bool upper=va.y==512 && vb.y==512;
    bool xsplit=(int)r.x-va.x>=-64 && (int)r.x-va.x<320 && (int)r.x-vb.x< -64;
    if((!phase && upper) || (phase==1 && upper && xsplit) ||
        (phase==2 && va.y==512 && vb.y==760 && coop_visit_cross_xy((int)r.x,(int)r.y)) ||
        (phase==3 && coop_visit_inside((int)r.x,(int)r.y,false,(int)a) &&
         !coop_visit_inside((int)r.x,(int)r.y,false,(int)b) && coop_visit_count(r,NULL)==1))break;
  }
  X2CoopView va=X2CoopViewsForPlayer(g_ram,&coop_context,a,false),vb=X2CoopViewsForPlayer(g_ram,&coop_context,b,false);
  printf("Native mixed XY formation: roster=%u phase=%u ticks=%u record=%u,%u views=%d,%d/%d,%d X_A=%u Y_A=%u X_B=%u Y_B=%u births=%u\n",
      coop_context.players[0].character,phase,tick,r.x,r.y,va.x,va.y,vb.x,vb.y,
      (int)r.x-va.x>=-64 && (int)r.x-va.x<320,(int)r.y-va.y>=-64 && (int)r.y-va.y<288,
      (int)r.x-vb.x>=-64 && (int)r.x-vb.x<320,(int)r.y-vb.y>=-64 && (int)r.y-vb.y<288,coop_visit_mixed.births);
  check(tick<300,"actual native per-view follow earns the one source-derived diagonal configuration within the accepted route budget");
  const X2CoopViewState *v=X2CoopViewsState();
  check(v->stage==1 && v->valid==3 && v->camera_valid==3 &&
      va.x>=v->current[a][0] && va.x<=v->current[a][1] && va.y>=v->current[a][2] && va.y<=v->current[a][3] &&
      vb.x>=v->current[b][0] && vb.x<=v->current[b][1] && vb.y>=v->current[b][2] && vb.y<=v->current[b][3],
      "both observed native origins remain within their actual authored stage1 limits");
}
static void coop_independent_mixed_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);check(saved!=NULL,"one mixed XY source allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n,"one mixed XY case preserves its untouched native source");
  const char *aspect=X2Display_GetFixedAspect();bool independent=X2CoopViewsIndependent();int presentation=X2Display_PresentationSeat();
  unsigned caster=coop_context.players[0].character==X2_COOP_X?0:1;
  const uint8_t *rom=g_snes->cart->rom,*d=rom+0x29u*32768u+(0xd646u&32767u);
  CoopRetryRecord r={0xd646,0,0,d[3],d[4],coop_word(d+5)&8191,coop_word(d+1)&8191};
  check(g_ram[0x1fad]==1 && d[0]==3 && r.kind==0x11 && !r.sub && r.x==643 && r.y==880,
      "mixed XY reuses the accepted native D646 hostile with X at+5 and Y at+1");
  unsigned column=r.x/32,first=coop_word(g_ram+0xf800+column*2),end=coop_word(g_ram+0xf802+column*2),found=0;
  check(first>=0xfa02 && end<=0xfffc && end>=first && !((end-first)%5),"D646 uses its existing native WRAM column records");
  for(unsigned flag=first;flag<end;flag+=5)if(coop_word(g_ram+flag+3)==r.rom){r.ram=flag;++found;}
  check(found==1 && !(g_ram[r.ram]&1) && !X2CoopViewsSeen(r.ram),"the exact native record starts genuinely unallocated and unvisited");
  uint8_t flags[5],hp[2]={coop_hurt_body(0)[0x27]&127,coop_hurt_body(1)[0x27]&127};memcpy(flags,g_ram+r.ram,5);
  uint16_t energy[2][9];coop_visit_energy(energy,false,caster);unsigned lives=g_ram[0x1fb3];
  memset(&coop_visit_mixed,0,sizeof(coop_visit_mixed));coop_visit_mixed.record=r;coop_visit_mixed.caster=caster;coop_visit_mixed.hold=1;
  memset(coop_visit_alloc,0,sizeof(coop_visit_alloc));coop_visit_alloc_active=true;
  memset(&coop_visit_cull,0,sizeof(coop_visit_cull));coop_visit_cull.active=1;coop_visit_cull.flag=r.ram;
  check(interp_bridge_add_pre_opcode_hook(0x089428,coop_view_resource_protect) &&
      interp_bridge_add_pre_opcode_hook(0x0894c3,coop_view_resource_protect) &&
      interp_bridge_add_pre_opcode_hook(0x0894c3,coop_visit_mixed_position),"mixed XY reuses completed-controller position and native approach-protection boundaries");
  check(X2Display_SetFixedAspect("native"),"mixed XY uses the existing native-width view contract");
  X2Display_SetPresentationSeat(-1);X2CoopViewsConfigure(true);coop_view_mixed_xy=true;
  /* First raise BOTH views while recordX is outside. Move horizontally only
   * after both Y origins are512, then lower just the far-east view to760. */
  for(unsigned phase=0;phase<3;++phase) {
    coop_visit_mixed_follow(phase);
    check(coop_view_resource_preserved(hp,energy,lives),"position-only diagonal approach preserves private HP/all meters/lives");
  }
  for(unsigned tick=0;tick<24;++tick) {
    coop_view_native_step(0,false);
    check(coop_visit_cross_xy((int)r.x,(int)r.y) && !coop_visit_mixed.births && !coop_visit_count(r,NULL) && !memcmp(flags,g_ram+r.ram,5) && !X2CoopViewsSeen(r.ram),
        "positive cross-axis membership outside BOTH full rectangles never causes a first allocation or visit");
  }
  coop_visit_mixed_follow(3);unsigned slot=0;
  check(coop_visit_mixed.births==1 && !coop_visit_mixed.bad_births && coop_visit_count(r,&slot)==1 && (g_ram[slot+0x27]&127),
      "one actual full view admits exactly one genuinely living native stream birth");
  coop_visit_alloc_active=false;coop_visit_cull.active=0;
  coop_combat_replay("living diagonal admission retains its complete eight-frame canonical future");
  coop_visit_alloc_active=true;coop_visit_cull.active=1;coop_visit_mixed.culling=1;
  coop_visit_mixed_follow(2);
  unsigned leave=0;for(;leave<380 && coop_visit_count(r,NULL);++leave)coop_view_native_step(0,false);
  check(leave<380 && coop_visit_mixed.cull_returns==1 && !coop_visit_cull.bad && !coop_visit_count(r,NULL) &&
      !memcmp(flags,g_ram+r.ram,5) && !X2CoopViewsSeen(r.ram),
      "the living native hostile actually culls in the mixed XY gap with its original flags and finite pool restored");
  for(unsigned tick=0;tick<24;++tick){coop_view_native_step(0,false);check(coop_visit_mixed.births==1 && !coop_visit_count(r,NULL) && !memcmp(flags,g_ram+r.ram,5),
      "mixed XY departure remains absent without a false reentry");}
  coop_visit_alloc_active=false;coop_visit_cull.active=0;
  coop_combat_replay("actual mixed-gap cull and visit rearm retain their eight-frame canonical future");
  coop_visit_alloc_active=true;coop_visit_cull.active=1;coop_visit_mixed.culling=0;
  coop_visit_mixed_follow(3);
  check(coop_visit_mixed.births==2 && !coop_visit_mixed.bad_births && coop_visit_count(r,&slot)==1 && (g_ram[slot+0x27]&127) && (g_ram[r.ram]&1),
      "actual full-view reentry produces exactly one new native living allocation");
  check(coop_view_resource_preserved(hp,energy,lives),"diagonal admission/cull/reentry preserves both private HP/all meters/lives");
  printf("Native mixed XY decision: roster=%u record=29:%04x births=%u bad_births=%u live_mixed_cull_returns=%u cull_bad=%u final_live=%u\n",
      coop_context.players[0].character,r.rom,coop_visit_mixed.births,coop_visit_mixed.bad_births,coop_visit_mixed.cull_returns,coop_visit_cull.bad,coop_visit_count(r,NULL));
  coop_view_mixed_xy=false;coop_visit_mixed.hold=0;coop_visit_alloc_active=false;coop_visit_cull.active=0;
  coop_visit_seen|=1u<<coop_context.players[0].character;
  X2CoopViewsConfigure(independent);X2Display_SetPresentationSeat(presentation);check(X2Display_SetFixedAspect(aspect),"mixed XY restores its caller presentation policy");
  check(RtlLoadSnapshotFromMemory(saved,n),"mixed XY restores its complete untouched source");PreparePpuFrame();free(saved);
}
static void coop_independent_visit_check(void) {
  if(getenv("MMX2_INDEPENDENT_MIXED_XY_PROBE")){coop_independent_mixed_check();return;}
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap),*original=malloc(cap);check(source && original,"single native visit candidate source allocates");
  size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"single native visit candidate source saves");
  unsigned caster=coop_context.players[0].character==X2_COOP_X?0:1,other=caster^1,ground=coop_word(coop_hurt_body(caster)+8),lives=g_ram[0x1fb3];
  CoopRetryRecord reference={0};unsigned native_dead_flag=0;
  bool routing=X2CoopControllerRoutingEnabled();
  check(X2Display_SetFixedAspect("native"),"visit gate uses the actual agreed native-width rectangles");
  for(unsigned lane=0;lane<2;++lane){bool stock=!lane;check(RtlLoadSnapshotFromMemory(source,n),"visit lane restores untouched stage1 source");
    memset(coop_visit_alloc,0,sizeof(coop_visit_alloc));coop_visit_alloc_active=true;
    X2Display_SetPresentationSeat(-1);X2CoopViewsConfigure(!stock);
    if(stock){check(X2CoopContextSelect(&coop_context,g_ram,caster),"visit original projects native X");coop_context.anchor=(uint8_t)caster;check(X2CoopRuntimeDetach(),"visit prerequisite runs original single-player code");}
    if(stock) {
      X2CoopControllerSetRoutingEnabled(true);
      check(interp_bridge_add_pre_opcode_hook(0x08da9b,coop_visit_hit_observe) && interp_bridge_add_pre_opcode_hook(0x08db78,coop_visit_hit_observe),
          "visit original reuses actual native projectile-overlap and damage-return gateways");
      size_t on=RtlSaveSnapshotToMemory(original,cap);check(on,"original visit discovery source saves without an assigned actor or flag");
      memset(&coop_visit_hit,0,sizeof(coop_visit_hit));coop_visit_hit.active=true;
      unsigned tick=0;
      for(;tick<(COOP_VIEW_SAMPLES-1)*COOP_VIEW_STEP && !coop_visit_hit.hit.rom;++tick)
        coop_view_native_step(coop_view_native_input(tick),true);
      coop_visit_hit.active=false;reference=coop_visit_hit.hit;
      printf("Original visible visit prerequisite: roster=%u qualified_route_updates=%u record=%04x\n",coop_context.players[0].character,tick,reference.rom);
      check(reference.rom,"the qualified original input route supplies one visible native retry hostile with a real Buster HP hit");
      check(RtlLoadSnapshotFromMemory(original,on),"visit gate restores its untouched original source after positive hit discovery");
      memset(coop_visit_alloc,0,sizeof(coop_visit_alloc));
      X2CoopControllerSetRoutingEnabled(true);
    }
    coop_view_native_step(0,stock);check(coop_visit_approach(stock,caster,reference),"the actual original-hit candidate genuinely allocates and becomes visible");
    CoopRetryRecord r=coop_retry_record;
    check(coop_retry_same(r,reference),"visit lane allocates the exact original Buster-hit record without supplying a flag");
    check(coop_visit_count(r,NULL)==1 && (g_ram[r.ram]&1),"the selected record occupies exactly one finite native actor slot");
    memset(&coop_visit_cull,0,sizeof(coop_visit_cull));coop_visit_cull.active=!stock;coop_visit_cull.flag=r.ram;
    if(!stock)check(coop_visit_inside((int)r.x,(int)r.y,false,(int)caster) && !coop_visit_inside((int)r.x,(int)r.y,false,(int)other),"the real authored record is reached by one seat's activation rectangle only");
    coop_visit_leave(r,stock,caster);
    unsigned gap=0;
    if(!stock){X2CoopView a=X2CoopViewsForPlayer(g_ram,&coop_context,0,false),b=X2CoopViewsForPlayer(g_ram,&coop_context,1,false);if(a.x>b.x){X2CoopView t=a;a=b;b=t;}
      gap=r.x>=(unsigned)(a.x+320) && (int)r.x<b.x-64 && (int)r.y>=a.y-64 && (int)r.y<a.y+288 && (int)r.y>=b.y-64 && (int)r.y<b.y+288;
      printf("Native visit actual gap: roster=%u record=%u,%u views=%d,%d/%d,%d gap=%u\n",coop_context.players[0].character,r.x,r.y,a.x,a.y,b.x,b.y,gap);check(gap,"two genuine native views place the original record in their empty horizontal gap");}
    for(unsigned tick=0;tick<120;++tick){coop_view_native_step(0,stock);check(!coop_visit_count(r,NULL) && !(g_ram[r.ram]&1),"a record outside the union stays absent with finite native residency");}
    if(!stock)check(!X2CoopViewsSeen(r.ram),"leaving both real rectangles rearms rollback-owned visit history");
    coop_visit_return(r,stock,caster);
    uint16_t energy_before[2][9],energy_after[2][9];coop_visit_energy(energy_before,stock,caster);
    unsigned dead_flag=coop_visit_kill(r,stock,caster,ground);if(stock)native_dead_flag=dead_flag;else check(dead_flag==native_dead_flag,"independent retirement retains the original complete record flag");
    for(unsigned tick=0;tick<120;++tick){coop_view_native_step(0,stock);check(coop_visit_inside((int)r.x,(int)r.y,stock,-1) && !coop_visit_count(r,NULL) && g_ram[r.ram]==dead_flag,"stationary real views cannot respawn the natively defeated record");}
    coop_visit_energy(energy_after,stock,caster);check(!memcmp(energy_before,energy_after,sizeof(energy_before)),"real free-Buster retirement and stationary visits preserve both personal weapon reserves");
    if(!stock){check(X2CoopViewsSeen(r.ram),"a real visited defeat retains history until both views leave");coop_visit_cull.active=0;coop_visit_alloc_active=false;coop_combat_replay("actual independent defeated-record visits survive rollback");coop_visit_alloc_active=true;coop_visit_cull.active=1;}
    coop_visit_leave(r,stock,caster);coop_visit_return(r,stock,caster);
    check(g_ram[0x1fb3]==lives,"native record visits preserve team lives");
    printf("Native independent visit decision: roster=%u stock=%u record=29:%04x flag=%04x gap=%u cull_calls=%u outside_returns=%u cull_bad=%u final_live=%u\n",coop_context.players[0].character,stock,r.rom,r.ram,gap,coop_visit_cull.calls,coop_visit_cull.outside_returns,coop_visit_cull.bad,coop_visit_count(r,NULL));
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original one-candidate prerequisite completes before independent decisions");
    else{check(coop_visit_cull.calls && coop_visit_cull.outside_returns && !coop_visit_cull.bad,"actual native culling uses the full rectangle union and really retires outside actors");coop_visit_seen|=1u<<coop_context.players[0].character;}
    coop_visit_cull.active=0;coop_visit_alloc_active=false;
  }
  X2CoopViewsConfigure(false);X2Display_SetPresentationSeat(-1);check(X2Display_SetFixedAspect(NULL),"visit candidate restores adaptive offline presentation");
  check(RtlLoadSnapshotFromMemory(source,n),"visit candidate restores its untouched native source");X2CoopControllerSetRoutingEnabled(routing);PreparePpuFrame();free(source);free(original);
}
