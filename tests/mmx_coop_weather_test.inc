/* CAM-011: one authored stage2 weather region. Original type1/class19 record
 * 29:DAE5 dispatches00:F754 ->07:F6C9. FF03/06:E91B selects only state8 for
 * 1312<X<=1984,Y<1024 (06:E938[8..11]). X128 selects only state0; waiting
 * there is not a weather prerequisite. Position/velocity hover retains this
 * raster-only source during approach, weather waits and actual withdrawal.
 * Native terrain, queue, weather state, camera, PPU and pixels stay native.
 * Standing, enrollment and personal wind/force behavior are not tested. */
static unsigned coop_weather_bad,coop_weather_seen;
static unsigned coop_weather_slot;
static bool coop_weather_hover;
static unsigned coop_weather_hover_y;
static uint8_t *coop_weather_body(unsigned seat,bool stock){return stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);}
static bool coop_weather_active(void) {
  unsigned backdrop=coop_word(g_ram+coop_weather_slot+0x0c);
  return g_ram[0x1cda3]==8 && g_ram[coop_weather_slot+2]==8 &&
      backdrop>=0xd18 && backdrop<0x10d8 && (backdrop-0xd18)%64==0 && g_ram[backdrop] &&
      g_ram[backdrop+10]==2 && g_ram[backdrop+11]==2 && g_ram[backdrop+1]==2 &&
      /* Native weather permits the independent BG2 enable bit. Original
       * state8 actually reaches main1B as its backdrop/scroll runs. */
      (g_ppu->screenEnabled[0]&0x1d)==0x19 && g_ppu->screenEnabled[1]==4 &&
      PPU_mathEnabled(g_ppu)==0x13;
}
static void coop_weather_frame(unsigned input,bool stock) {
  for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
    if(!stock && (coop_context.players[seat].status!=X2_COOP_ALIVE || coop_context.players[seat].transport.phase))continue;
    uint8_t *b=coop_weather_body(seat,stock);
    if(coop_weather_hover) {
      coop_place(b,1648-seat*16,coop_weather_hover_y);
      memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);
    }
    b[0x28]=128;
  }
  frame(input);
}
static void coop_weather_owner_frame(unsigned input){coop_weather_frame(input,false);}
static void coop_weather_prepare(bool stock) {
  coop_weather_slot=0;
  for(unsigned tick=0;tick<120 && !coop_weather_slot;++tick) {
    for(unsigned d=0x1818;d<0x1d18;d+=32)if(g_ram[d] && g_ram[d+10]==0x19) {
      unsigned flag=coop_word(g_ram+d+12);
      if(flag>=0xfa02 && flag<=0xfffa && coop_word(g_ram+flag+3)==0xdae5)coop_weather_slot=d;
    }
    if(!coop_weather_slot)coop_weather_frame(0,stock);
  }
  check(coop_weather_slot,"original stage2 actually allocates the authored DAE5 weather controller");
  unsigned reference_y=coop_word(coop_weather_body(0,stock)+8),approach=0;
  enum {WEATHER_CAMERA_APPROACH=256};
  check(reference_y<1024,"the original checkpoint is below the authored weather region's height limit");
  coop_weather_hover_y=reference_y;coop_weather_hover=true;
  /* Camera/stream traversal is an approach bypass. Hold only actual body
   * positions until native camera follow exposes the one selected region.
   * No camera/limit/queue/controller/PPU/weather result is assigned. */
  /* The exact trace advances eight camera pixels per call: the entry at
   * X16 needs about178 calls to expose this region. The former128-call
   * setup stopped at X1040 despite a valid2304 limit. */
  for(;approach<WEATHER_CAMERA_APPROACH;++approach) {
    unsigned camera=coop_word(g_ram+0x1e5d);
    if(camera<=1604 && camera+256>1692)break;
    coop_weather_frame(0,stock);
  }
  printf("Native weather region approach: roster=%u stock=%u calls=%u reference=%u,%u camera=%u,%u controller=%04x state=%u/%u\n",
      coop_context.players[0].character,stock,approach,1648,reference_y,coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),coop_weather_slot,g_ram[coop_weather_slot+2],g_ram[coop_weather_slot+3]);fflush(stdout);
  coop_native_idle_state("weather-approach",approach,stock);
  check(approach<WEATHER_CAMERA_APPROACH,"actual native camera reaches the source-defined weather region without supplied camera state");
  /* The already admitted raster source is held explicitly in the region.
   * A clear standing floor is unrelated to the BG3/viewport decision; do not
   * turn this source into a terrain search or manufacture support flags. */
  for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
    uint8_t *b=coop_weather_body(seat,stock);
    check(b[1]==2 && b[2]<=0x0a && !(b[2]&1) && (b[0x27]&127) &&
        (stock || (coop_context.players[seat].status==X2_COOP_ALIVE && !coop_context.players[seat].transport.phase)),
        "the raster-only weather source retains actual living ordinary controllers");
    check(coop_word(b+5)>1312 && coop_word(b+5)<=1984 && coop_word(b+8)<1024,
        "actual hovered bodies remain inside the original authored weather rectangle");
    b[0x27]=(uint8_t)(128|(seat?9:5)); /* Injured HP is only a retention prerequisite. */
  }
}
static void coop_weather_wait(unsigned owner,bool stock) {
  unsigned active=0,changed=0,last=0,tick=0;
  for(;tick<1200;++tick) {
    coop_weather_frame(0,stock);
    const uint8_t *b=coop_weather_body(stock?0:owner,stock);
    check(g_ram[0xd1]==4 && g_ram[0xd2]==4 && b[1]==2 && b[2]!=0x0c && b[2]!=0x0e && (b[0x27]&127) &&
        (stock || coop_context.players[owner].status==X2_COOP_ALIVE),"actual weather subject remains living gameplay during the raster-only hover");
    if(coop_weather_active()) {unsigned scroll=g_ppu->hScroll[2]|(unsigned)g_ppu->vScroll[2]<<16;changed+=active && scroll!=last;last=scroll;++active;}
    if(active>=16 && changed && coop_weather_active() && (stock || coop_context.anchor==owner))break;
  }
  printf("Native weather prerequisite: roster=%u stock=%u owner=%u ticks=%u active=%u changed=%u controller=%04x state=%u/%u actual=%u backdrop=%04x main=%02x sub=%02x math=%02x scroll=%u/%u body=%u,%u\n",coop_context.players[0].character,stock,owner,tick,active,changed,coop_weather_slot,g_ram[coop_weather_slot+2],g_ram[coop_weather_slot+3],g_ram[0x1cda3],coop_word(g_ram+coop_weather_slot+0x0c),g_ppu->screenEnabled[0],g_ppu->screenEnabled[1],PPU_mathEnabled(g_ppu),g_ppu->hScroll[2],g_ppu->vScroll[2],coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8));fflush(stdout);
  check(tick<1200,"actual native stage reaches a moving color-math BG3 overlay with the requested co-op owner");
}
static void coop_weather_picture_check(unsigned owner,bool stock) {
  const size_t cap=2u*1024u*1024u;uint8_t *frozen=malloc(cap),*ram=malloc(0x20000),*before=malloc(cap),*after=malloc(cap);uint32_t *pictures[4];
  check(frozen && ram && before && after,"native weather comparison allocates");size_t n=RtlSaveSnapshotToMemory(frozen,cap);check(n,"actual native moving-weather frame saves");
  unsigned widths[4]={0},lefts[4]={0},hud_x[4]={0};uint8_t hud[64*96]={0};int prior_mask=g_snes_ppu_dbg_layer_mask;
  for(unsigned lane=0;lane<4;++lane) {
    check(RtlLoadSnapshotFromMemory(frozen,n),"weather controls restore one identical real native frame");
    check(X2Display_SetFixedAspect(lane<2?"native":NULL),"weather comparison selects native or adaptive host viewport");g_last_drawable_width=1600;g_last_drawable_height=720;
    memcpy(ram,g_ram,0x20000);PreparePpuFrame();MmxBeginFrame(0);
    unsigned width=256+g_ppu->extraLeftRight*2,left=g_ppu->extraLeftRight;check(width==(lane<2?256u:428u),"weather decision uses the actual native/adaptive framebuffer");
    check(g_ppu->wsLayerRepeat&4,"real native overlay signature activates the existing weather margin policy");
    g_snes_ppu_dbg_layer_mask=prior_mask&((lane&1)?~4:~0);
    size_t bn=RtlNetplaySnapshotToMemory(before,cap);uint64_t cpu_before[16],cpu_after[16];coop_render_cpu_sample(cpu_before);check(bn,"weather raster source canonical state saves");
    X2DrawPpuFrame();size_t an=RtlNetplaySnapshotToMemory(after,cap);coop_render_cpu_sample(cpu_after);check(an,"weather raster result canonical state saves");
    same(before,RtlNetplaySnapshotHashedBytes(bn),after,RtlNetplaySnapshotHashedBytes(an),"weather viewport raster preserves the complete canonical simulation prefix");
    check(!memcmp(cpu_before,cpu_after,sizeof(cpu_before)),"weather raster preserves actual native CPU/register/clock state");
    check(!memcmp(ram,g_ram,0x20000),"weather viewport and layer controls leave all guest RAM untouched");
    widths[lane]=width;lefts[lane]=left;pictures[lane]=malloc((size_t)width*224*4);check(pictures[lane]!=NULL,"actual native weather pixels allocate");
    for(unsigned y=0;y<224;++y)memcpy(pictures[lane]+(size_t)y*width,g_ppu->renderBuffer+(size_t)y*g_ppu->renderPitch,width*4);
    bool found=false;for(size_t i=0;i<g_ppu->extraObjectCount;++i) {const PpuExtraObject *o=&g_ppu->extraObjects[i];
      if(o->width==64 && o->height==96 && !o->oamSlot && o->order==1) {found=true;hud_x[lane]=o->x+left;if(!lane)for(unsigned y=0;y<96;++y)for(unsigned x=0;x<64;++x)hud[y*64+x]=(o->pixels[y*o->stride+x]&32768)!=0;}
    }
    if(!stock)check(found && hud_x[lane]+64<=width,"actual co-op HUD is present and bounded in the native weather comparison");
  }
  g_snes_ppu_dbg_layer_mask=prior_mask;
  unsigned center=0,native_effect=0,west=0,east=0,hud_effect=0,hud_shift=0,hud_opaque=0;
  for(unsigned y=0;y<224;++y)for(unsigned x=0;x<256;++x) {
    bool excluded=y<96 && x>=8 && x<80;
    if(!excluded)center+=pictures[0][y*widths[0]+x]!=pictures[2][y*widths[2]+x+lefts[2]];
    if(y>=96)native_effect+=pictures[0][y*widths[0]+x]!=pictures[1][y*widths[1]+x];
  }
  for(unsigned y=96;y<224;++y)for(unsigned x=0;x<lefts[2];++x) {west+=pictures[2][y*widths[2]+x]!=pictures[3][y*widths[3]+x];unsigned right=lefts[2]+256+x;east+=pictures[2][y*widths[2]+right]!=pictures[3][y*widths[3]+right];}
  for(unsigned y=0;y<96;++y)for(unsigned x=0;x<64;++x)if(!stock && hud[y*64+x]) {
    ++hud_opaque;uint32_t native=pictures[0][y*widths[0]+hud_x[0]+x],wide=pictures[2][y*widths[2]+hud_x[2]+x];
    hud_effect+=native!=pictures[1][y*widths[1]+hud_x[1]+x] || wide!=pictures[3][y*widths[3]+hud_x[3]+x];hud_shift+=native!=wide;
  }
  printf("Native weather composition decision: roster=%u stock=%u owner=%u native_effect=%u west=%u east=%u center_diff=%u hud_opaque=%u hud_weather_diff=%u hud_view_diff=%u widths=%u/%u\n",coop_context.players[0].character,stock,owner,native_effect,west,east,center,hud_opaque,hud_effect,hud_shift,widths[0],widths[2]);
  check(native_effect && west && east && (stock || hud_opaque),"actual native weather visibly contributes in the center and both adaptive margins");
  if(stock)check(!center,"original moving weather preserves exact native center pixels under actual adaptive width");
  else if(center || hud_effect || hud_shift)coop_weather_bad|=1u<<coop_context.players[0].character;
  check(RtlLoadSnapshotFromMemory(frozen,n),"weather comparison restores native simulation after presentation controls");X2Display_SetFixedAspect(NULL);
  if(!stock)coop_combat_replay("actual moving weather and co-op viewport retain canonical rollback");
  for(unsigned lane=0;lane<4;++lane)free(pictures[lane]);free(ram);free(frozen);free(before);free(after);
}
static void coop_weather_check(void) {
  int dw=g_last_drawable_width,dh=g_last_drawable_height;unsigned lives=g_ram[0x1fb3];
  coop_weather_hover=false;
  check(X2Display_SetFixedAspect(NULL),"actual weather check uses adaptive offline view");g_last_drawable_width=1600;g_last_drawable_height=720;
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap);check(source!=NULL,"weather source allocates");
  /* ALIVE alone includes the primary action22 arrival. Do not detach and
   * pin that unfinished body at its beam Y; first observe both ordinary
   * idle/grounded controllers and their released native input guards. */
  unsigned ready=0;for(;ready<180 && !coop_native_idle_ready();++ready)coop_weather_frame(0,false);
  coop_native_idle_state("weather-source",ready,false);
  check(ready<180 && coop_native_idle_ready(),"actual original stage naturally releases both grounded controllers before weather controls");
  size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"actual clear-weather entry source saves");
  for(unsigned lane=0;lane<2;++lane) {
    bool stock=!lane;check(RtlLoadSnapshotFromMemory(source,n),"authored weather lane restores identical original stage2 entry");
    coop_weather_hover=false;
    if(stock) {
      unsigned x=coop_context.players[0].character==X2_COOP_X?0:1;
      check(X2CoopContextSelect(&coop_context,g_ram,x),"original weather control projects native X");coop_context.anchor=(uint8_t)x;
      check(X2CoopRuntimeDetach(),"authored weather prerequisite runs original single-player code");X2CoopControllerSetRoutingEnabled(true);
    }
    coop_weather_prepare(stock);
    uint8_t energy[2][X2_COOP_ENERGY_BYTES];if(!stock)X2CoopContextCapture(&coop_context,g_ram);
    for(unsigned seat=0;seat<(stock?1u:2u);++seat)memcpy(energy[seat],stock?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES);
    coop_weather_wait(0,stock);coop_weather_picture_check(0,stock);
    if(stock) {
      check(!memcmp(energy[0],g_ram+X2_COOP_ENERGY,X2_COOP_ENERGY_BYTES) && (g_ram[X2_COOP_BODY+0x27]&127)==5 && g_ram[0x1fb3]==lives,
          "actual original weather retains injured HP, native reserves and team lives");
      check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original active-weather positive restores co-op attachment");
    }
    else {
      coop_retry_owner_with_frame(1,coop_weather_owner_frame);coop_weather_wait(1,false);coop_weather_picture_check(1,false);
      X2CoopContextCapture(&coop_context,g_ram);
      for(unsigned seat=0;seat<2;++seat)check(!memcmp(energy[seat],coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES) &&
          (coop_context.players[seat].body[0x27]&127)==(seat?9:5),"actual weather and withdrawal retain both injured private inventories");
    }
  }
  check(g_ram[0x1fb3]==lives,"native weather and actual world-owner transfer preserve team lives");
  coop_weather_hover=false;
  coop_weather_seen|=1u<<coop_context.players[0].character;check(RtlLoadSnapshotFromMemory(source,n),"weather check restores its untouched clear-weather entry");free(source);
  g_last_drawable_width=dw;g_last_drawable_height=dh;X2Display_SetFixedAspect(NULL);
}
