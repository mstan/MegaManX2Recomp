/* CAM013/016, NET022/030: a bounded real-native independent-view gate.
 * Existing stage1 enrollment supplies the source. Only the camera policy,
 * presentation seat and matched damage protection are prerequisites. Native
 * inputs create movement, cameras, allocation, resource phases and pixels.
 * This does not cover later rooms, diagonal admission or encounter pans. */
enum { COOP_VIEW_SAMPLES=6,COOP_VIEW_STEP=64 };
typedef struct CoopNativeViewPicture {int x,y;unsigned chr,palette;uint32_t pixels[256*224];} CoopNativeViewPicture;
static CoopNativeViewPicture coop_view_original[COOP_VIEW_SAMPLES];
static unsigned coop_view_native_seen,coop_view_native_bad;
static void coop_view_native_step(unsigned input,bool stock) {
  if(stock){g_ram[X2_COOP_BODY+0x28]=128;frame(input);return;}
  for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;
  unsigned prior=coop_item_probe_slot,world=coop_world_updates,hardware=0;coop_item_probe_slot=~0u;
  do{frame(input);++hardware;}while(coop_world_updates==world && hardware<16);
  coop_item_probe_slot=prior;
  check(coop_world_updates==world+1,"independent gate advances one actual native world update");
}
static unsigned coop_view_native_input(unsigned tick) {
  return SNES_PAD_RIGHT|((tick%48)<16?SNES_PAD_B:0)|((tick%24)<2?SNES_PAD_Y:0);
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
static void coop_view_native_replay(unsigned caster,unsigned tick) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap),*expected=malloc(cap),*actual=malloc(cap);
  check(source && expected && actual,"independent native replay buffers allocate");
  size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"separated native views save their actual history");
  uint8_t history[X2_COOP_VIEW_STATE_BYTES];X2CoopViewsSave(history);
  uint64_t pictures[2]={0},en=0;
  for(unsigned branch=0;branch<2;++branch) {
    check(RtlLoadSnapshotFromMemory(source,n),"separated native view history restores");
    if(branch)X2CoopViewsConfigure(true);
    uint8_t restored[X2_COOP_VIEW_STATE_BYTES];X2CoopViewsSave(restored);
    check(!memcmp(history,restored,sizeof(history)),"enabling a restored view preserves actual native pan/bounds/visit history");
    for(unsigned step=0;step<24;++step) {
      X2Display_SetPresentationSeat(branch?(int)(step&1):(int)caster);
      coop_view_native_step(coop_view_native_input(tick+step)<<(caster*12),false);
      if(branch)for(unsigned draw=0;draw<2;++draw){X2Display_SetPresentationSeat((int)draw);X2DrawPpuFrame();}
    }
    if(!branch){en=RtlNetplaySnapshotToMemory(expected,cap);check(en,"native independent expected future saves");}
    else{size_t an=RtlNetplaySnapshotToMemory(actual,cap);check(an,"native independent redrawn future saves");
      same(expected,RtlNetplaySnapshotHashedBytes(en),actual,RtlNetplaySnapshotHashedBytes(an),"displayed peer and redraw count preserve the actual native rollback future");}
    for(unsigned seat=0;seat<2;++seat){X2Display_SetPresentationSeat((int)seat);X2DrawPpuFrame();uint64_t hash=coop_render_picture_hash();
      if(!branch)pictures[seat]=hash;else check(pictures[seat]==hash,"restored independent views reproduce both actual native pictures");}
  }
  check(RtlLoadSnapshotFromMemory(source,n),"native view replay returns to its separated source");free(source);free(expected);free(actual);
}
static void coop_independent_native_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap),*before=malloc(cap),*after=malloc(cap);
  check(source && before && after,"native independent gate buffers allocate");
  size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"native independent gate retains its untouched stage1 source");
  unsigned x=coop_context.players[0].character==X2_COOP_X?0:1,other=x^1,origin=coop_word(coop_hurt_body(x)+5),reference_move=0,reference_pan=0;
  int prior_renderer=snesrecomp_desktop_new_renderer();snesrecomp_desktop_set_new_renderer(1);
  check(X2Display_SetFixedAspect("native"),"native independent gate fixes the agreed geometry");
  check(X2CoopContextSelect(&coop_context,g_ram,x),"independent positive projects native X");coop_context.anchor=(uint8_t)x;
  check(X2CoopRuntimeDetach(),"independent positive executes original single-player code");X2CoopViewsConfigure(false);X2Display_SetPresentationSeat(-1);
  coop_view_native_step(0,true);
  for(unsigned tick=0;tick<=(COOP_VIEW_SAMPLES-1)*COOP_VIEW_STEP;++tick) {
    if(!(tick%COOP_VIEW_STEP))coop_view_native_picture(&coop_view_original[tick/COOP_VIEW_STEP],-1);
    if(tick<(COOP_VIEW_SAMPLES-1)*COOP_VIEW_STEP)coop_view_native_step(coop_view_native_input(tick),true);
  }
  reference_move=coop_word(g_ram+X2_COOP_BODY+5)-origin;
  reference_pan=(unsigned)(coop_view_original[COOP_VIEW_SAMPLES-1].x-coop_view_original[0].x);
  printf("Native independent original prerequisite: roster=%u Xseat=%u move=%u pan=%u source=%d,%d..%d,%d phases=%u/%u..%u/%u\n",coop_context.players[0].character,x,reference_move,reference_pan,coop_view_original[0].x,coop_view_original[0].y,coop_view_original[5].x,coop_view_original[5].y,coop_view_original[0].chr,coop_view_original[0].palette,coop_view_original[5].chr,coop_view_original[5].palette);
  check(reference_move>=192 && reference_pan>=64 && reference_pan<4096,"genuine original inputs traverse native terrain and move its camera before candidate decisions");
  check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"independent original positive restores co-op attachment");
  check(RtlLoadSnapshotFromMemory(source,n),"independent candidate restores exactly the original input source");
  X2CoopViewsConfigure(true);X2Display_SetPresentationSeat((int)x);coop_view_native_step(0,false);
  unsigned stationary=coop_word(coop_hurt_body(other)+5),split=0,compared=0,differences=0,opaque=0,phases=0;
  for(unsigned tick=0;tick<=(COOP_VIEW_SAMPLES-1)*COOP_VIEW_STEP;++tick) {
    check(coop_context.players[x].status==X2_COOP_ALIVE && coop_context.players[other].status==X2_COOP_ALIVE,"real independent route retains both actual players");
    int vx[2],vy[2];for(unsigned seat=0;seat<2;++seat)check(X2CoopRuntimePresentationView(seat,&vx[seat],&vy[seat]),"both native independent seats have actual view histories");
    unsigned distance=(unsigned)abs(vx[0]-vx[1]);if(distance>split)split=distance;
    if(!(tick%COOP_VIEW_STEP)) {
      CoopNativeViewPicture candidate;const CoopNativeViewPicture *reference=&coop_view_original[tick/COOP_VIEW_STEP];
      size_t bn=RtlNetplaySnapshotToMemory(before,cap);check(bn,"native display-seat source snapshots");
      coop_view_native_picture(&candidate,(int)x);X2Display_SetPresentationSeat((int)other);X2DrawPpuFrame();X2Display_SetPresentationSeat((int)x);
      size_t an=RtlNetplaySnapshotToMemory(after,cap);check(an,"native display-seat result snapshots");
      same(before,RtlNetplaySnapshotHashedBytes(bn),after,RtlNetplaySnapshotHashedBytes(an),"rendering either actual seat never writes native simulation state");
      unsigned sample=0,bad=0,visible=0;
      for(int row=48;row<192;++row)for(int col=32;col<224;++col) {
        int rx=candidate.x+col-reference->x,ry=candidate.y+row-reference->y;
        if(rx<32 || rx>=224 || ry<48 || ry>=192)continue;
        uint32_t a=candidate.pixels[row*256+col]&0xffffff,b=reference->pixels[ry*256+rx]&0xffffff;
        ++sample;bad+=a!=b;visible+=b!=0;
      }
      phases|=1u<<(reference->chr&15);phases|=1u<<(16+(reference->palette&15));compared+=sample;differences+=bad;opaque+=visible;
      printf("Native independent source sample: roster=%u Xseat=%u tick=%u source=%d,%d/%d,%d camera=%d,%d/%d,%d split=%u phases=%u/%u native_live=%u/%u compared=%u nonblack=%u different=%u\n",coop_context.players[0].character,x,tick,reference->x,reference->y,candidate.x,candidate.y,vx[0],vy[0],vx[1],vy[1],split,reference->chr,reference->palette,candidate.chr,candidate.palette,sample,visible,bad);
      if(tick && sample<4096)coop_view_native_bad|=1u<<(coop_context.players[0].character*3);
      if(bad)coop_view_native_bad|=2u<<(coop_context.players[0].character*3);
      if(tick==COOP_VIEW_STEP*3)coop_view_native_replay(x,tick);
    }
    if(tick<(COOP_VIEW_SAMPLES-1)*COOP_VIEW_STEP)coop_view_native_step(coop_view_native_input(tick)<<(x*12),false);
  }
  unsigned drift=(unsigned)abs((int)coop_word(coop_hurt_body(other)+5)-(int)stationary);
  printf("Native independent view decision: roster=%u Xseat=%u split=%u stationary_drift=%u compared=%u nonblack=%u different=%u phase_mask=%08x failures=%x\n",coop_context.players[0].character,x,split,drift,compared,opaque,differences,phases,coop_view_native_bad);
  if(split<64 || drift>8 || compared<4096*COOP_VIEW_SAMPLES || opaque<4096)coop_view_native_bad|=4u<<(coop_context.players[0].character*3);
  coop_view_native_seen|=1u<<coop_context.players[0].character;
  X2Display_SetPresentationSeat(-1);X2CoopViewsConfigure(false);snesrecomp_desktop_set_new_renderer(prior_renderer);
  check(X2Display_SetFixedAspect(NULL),"independent gate restores adaptive default presentation");
  check(RtlLoadSnapshotFromMemory(source,n),"independent gate restores its untouched native source");PreparePpuFrame();free(source);free(before);free(after);
}
