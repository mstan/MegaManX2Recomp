/* CAM-011: native stage2 overlay, actual owner transfer, and the real host
 * viewport/compositor. Layer removal is a display-only comparison control. */
static unsigned coop_weather_bad,coop_weather_seen;
static bool coop_weather_active(void) {return g_ppu->screenEnabled[1]==4 && !(g_ppu->screenEnabled[0]&4) && PPU_mathEnabled(g_ppu);}
static void coop_weather_frame(unsigned input) {
  for(unsigned seat=0;seat<2;++seat)if(coop_context.players[seat].status==X2_COOP_ALIVE)coop_hurt_body(seat)[0x28]=128;
  frame(input);
}
static void coop_weather_wait(unsigned owner) {
  unsigned active=0,changed=0,last=0,tick=0;
  for(;tick<1200;++tick) {
    coop_weather_frame(0);
    if(coop_weather_active()) {unsigned scroll=g_ppu->hScroll[2]|(unsigned)g_ppu->vScroll[2]<<16;changed+=active && scroll!=last;last=scroll;++active;}
    if(active>=16 && changed && coop_weather_active() && coop_context.players[1].status==X2_COOP_ALIVE && coop_context.anchor==owner)break;
  }
  printf("Native weather prerequisite: roster=%u owner=%u ticks=%u active=%u changed=%u main=%02x sub=%02x math=%02x scroll=%u/%u body=%u,%u\n",coop_context.players[0].character,owner,tick,active,changed,g_ppu->screenEnabled[0],g_ppu->screenEnabled[1],PPU_mathEnabled(g_ppu),g_ppu->hScroll[2],g_ppu->vScroll[2],coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8));
  check(tick<1200,"actual native stage reaches a moving color-math BG3 overlay with the requested co-op owner");
}
static void coop_weather_picture_check(unsigned owner) {
  const size_t cap=2u*1024u*1024u;uint8_t *frozen=malloc(cap),*ram=malloc(0x20000);uint32_t *pictures[4];
  check(frozen && ram,"native weather comparison allocates");size_t n=RtlSaveSnapshotToMemory(frozen,cap);check(n,"actual native moving-weather frame saves");
  unsigned widths[4]={0},lefts[4]={0},hud_x[4]={0};uint8_t hud[64*96]={0};int prior_mask=g_snes_ppu_dbg_layer_mask;
  for(unsigned lane=0;lane<4;++lane) {
    check(RtlLoadSnapshotFromMemory(frozen,n),"weather controls restore one identical real native frame");
    check(X2Display_SetFixedAspect(lane<2?"native":NULL),"weather comparison selects native or adaptive host viewport");g_last_drawable_width=1600;g_last_drawable_height=720;
    memcpy(ram,g_ram,0x20000);PreparePpuFrame();MmxBeginFrame(0);
    unsigned width=256+g_ppu->extraLeftRight*2,left=g_ppu->extraLeftRight;check(width==(lane<2?256u:428u),"weather decision uses the actual native/adaptive framebuffer");
    check(g_ppu->wsLayerRepeat&4,"real native overlay signature activates the existing weather margin policy");
    g_snes_ppu_dbg_layer_mask=prior_mask&((lane&1)?~4:~0);X2DrawPpuFrame();
    check(!memcmp(ram,g_ram,0x20000),"weather viewport and layer controls leave all guest RAM untouched");
    widths[lane]=width;lefts[lane]=left;pictures[lane]=malloc((size_t)width*224*4);check(pictures[lane]!=NULL,"actual native weather pixels allocate");
    for(unsigned y=0;y<224;++y)memcpy(pictures[lane]+(size_t)y*width,g_ppu->renderBuffer+(size_t)y*g_ppu->renderPitch,width*4);
    bool found=false;for(size_t i=0;i<g_ppu->extraObjectCount;++i) {const PpuExtraObject *o=&g_ppu->extraObjects[i];
      if(o->width==64 && o->height==96 && !o->oamSlot && o->order==1) {found=true;hud_x[lane]=o->x+left;if(!lane)for(unsigned y=0;y<96;++y)for(unsigned x=0;x<64;++x)hud[y*64+x]=(o->pixels[y*o->stride+x]&32768)!=0;}
    }
    check(found,"actual co-op HUD is present in the native weather comparison");
  }
  g_snes_ppu_dbg_layer_mask=prior_mask;
  unsigned center=0,native_effect=0,west=0,east=0,hud_effect=0,hud_shift=0,hud_opaque=0;
  for(unsigned y=0;y<224;++y)for(unsigned x=0;x<256;++x) {
    bool excluded=y<96 && x>=8 && x<80;
    if(!excluded)center+=pictures[0][y*widths[0]+x]!=pictures[2][y*widths[2]+x+lefts[2]];
    if(y>=96)native_effect+=pictures[0][y*widths[0]+x]!=pictures[1][y*widths[1]+x];
  }
  for(unsigned y=96;y<224;++y)for(unsigned x=0;x<lefts[2];++x) {west+=pictures[2][y*widths[2]+x]!=pictures[3][y*widths[3]+x];unsigned right=lefts[2]+256+x;east+=pictures[2][y*widths[2]+right]!=pictures[3][y*widths[3]+right];}
  for(unsigned y=0;y<96;++y)for(unsigned x=0;x<64;++x)if(hud[y*64+x]) {
    ++hud_opaque;uint32_t native=pictures[0][y*widths[0]+hud_x[0]+x],wide=pictures[2][y*widths[2]+hud_x[2]+x];
    hud_effect+=native!=pictures[1][y*widths[1]+hud_x[1]+x] || wide!=pictures[3][y*widths[3]+hud_x[3]+x];hud_shift+=native!=wide;
  }
  printf("Native weather composition decision: roster=%u owner=%u native_effect=%u west=%u east=%u center_diff=%u hud_opaque=%u hud_weather_diff=%u hud_view_diff=%u widths=%u/%u\n",coop_context.players[0].character,owner,native_effect,west,east,center,hud_opaque,hud_effect,hud_shift,widths[0],widths[2]);
  check(native_effect && west && east && hud_opaque,"actual native weather visibly contributes in the center and both adaptive margins with a real HUD");
  if(center || hud_effect || hud_shift)coop_weather_bad|=1u<<coop_context.players[0].character;
  check(RtlLoadSnapshotFromMemory(frozen,n),"weather comparison restores native simulation after presentation controls");X2Display_SetFixedAspect(NULL);
  coop_combat_replay("actual moving weather and co-op viewport retain canonical rollback");
  for(unsigned lane=0;lane<4;++lane)free(pictures[lane]);free(ram);free(frozen);
}
static void coop_weather_check(void) {
  int dw=g_last_drawable_width,dh=g_last_drawable_height;unsigned lives=g_ram[0x1fb3];
  check(X2Display_SetFixedAspect(NULL),"actual weather check uses adaptive offline view");g_last_drawable_width=1600;g_last_drawable_height=720;
  coop_weather_wait(0);check(coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,"actual weather stage naturally enrolls both characters");
  coop_weather_picture_check(0);coop_retry_owner(1);coop_weather_wait(1);coop_weather_picture_check(1);
  check(g_ram[0x1fb3]==lives,"native weather and actual world-owner transfer preserve team lives");
  coop_weather_seen|=1u<<coop_context.players[0].character;g_last_drawable_width=dw;g_last_drawable_height=dh;X2Display_SetFixedAspect(NULL);
}
