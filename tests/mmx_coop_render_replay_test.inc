/* VIS-017/G070: actual supported raster settings and extra presentation calls. */
static uint64_t coop_render_picture_hash(void) {
  unsigned width=256+g_ppu->extraLeftRight*2;uint64_t hash=UINT64_C(1469598103934665603);
  for(unsigned y=0;y<224;++y)for(unsigned x=0;x<width;++x){uint32_t pixel;memcpy(&pixel,g_ppu->renderBuffer+(size_t)y*g_ppu->renderPitch+x*4,4);hash=(hash^(pixel&0xffffff))*UINT64_C(1099511628211);}
  return hash;
}
static void coop_render_replay_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap),*start=malloc(cap),*expected=malloc(cap),*actual=malloc(cap);
  check(source && start && expected && actual,"renderer future buffers allocate");size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"renderer future source saves");
  int prior=snesrecomp_desktop_new_renderer();
  static const char *aspects[]={"native","native","16:9"};static const unsigned renderer[]={0,1,1},width[]={256,256,342};
  for(unsigned mode=0;mode<3;++mode) {
    check(RtlLoadSnapshotFromMemory(source,n),"renderer profile restores the actual native source");
    snesrecomp_desktop_set_new_renderer(renderer[mode]);check(X2Display_SetFixedAspect(aspects[mode]),"renderer profile uses a supported actual view");
    for(unsigned settle=0;settle<4;++settle)frame(0);
    check(((g_ppu->renderFlags&kPpuRenderFlags_NewRenderer)!=0)==renderer[mode] && 256+g_ppu->extraLeftRight*2==width[mode],"actual native scanout selects the required renderer and width");
    size_t sn=RtlSaveSnapshotToMemory(start,cap);check(sn,"actual renderer profile start saves");size_t en=0;uint64_t pixels=0;
    for(unsigned branch=0;branch<2;++branch) {
      check(RtlLoadSnapshotFromMemory(start,sn),"redraw-count branch restores the same actual native start");
      for(unsigned tick=0;tick<16;++tick) {
        unsigned pad=SNES_PAD_Y|(tick<8?SNES_PAD_RIGHT:0);frame(pad|(pad<<12));
        if(branch)for(unsigned draw=0;draw<=tick%3;++draw)CaptureSimulationFrame(1);
      }
      check(coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,"renderer replay retains both living actors");
      uint64_t picture=coop_render_picture_hash();
      if(!branch){en=RtlNetplaySnapshotToMemory(expected,cap);check(en,"baseline native renderer future saves");pixels=picture;}
      else {
        size_t an=RtlNetplaySnapshotToMemory(actual,cap);check(an,"extra-redraw native future saves");
        same(expected,RtlNetplaySnapshotHashedBytes(en),actual,RtlNetplaySnapshotHashedBytes(an),"extra redraws preserve the actual native canonical future");
        check(picture==pixels,"extra redraws preserve the actual final gameplay pixels");
        printf("Native renderer future decision: roster=%u renderer=%u width=%u steps=16 extra=1..3 canonical_bytes=%zu pixels=%016llx/%016llx\n",coop_context.players[0].character,renderer[mode],width[mode],RtlNetplaySnapshotHashedBytes(en),(unsigned long long)pixels,(unsigned long long)picture);
      }
    }
  }
  snesrecomp_desktop_set_new_renderer(prior);check(X2Display_SetFixedAspect(NULL),"renderer future restores adaptive view");
  check(RtlLoadSnapshotFromMemory(source,n),"renderer future restores its untouched native source");PreparePpuFrame();free(source);free(start);free(expected);free(actual);
}
