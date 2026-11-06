/* NET-008: exercise the actual shared rewind filmstrip and event pump with
 * real charged co-op and native menu history. No history/selection result set. */
static unsigned coop_rewind_ui_fail;
static void coop_rewind_key(int key) {
  SDL_Event event;memset(&event,0,sizeof(event));event.type=SDL_KEYDOWN;
  SNESRECOMP_SDL_EVENT_KEY(event)=key;
  check(SDL_PushEvent(&event)==1,"rewind native keyboard event queues");
}
static void coop_rewind_ui_check(void) {
  const size_t cap=2u*1024u*1024u;
  uint8_t *source=malloc(cap),*oldest=malloc(cap),*old_state=malloc(cap),*latest=malloc(cap),*expected=malloc(cap),*actual=malloc(cap);
  unsigned zero=coop_context.players[0].character==X2_COOP_ZERO?0:1,owner=zero^1;
  check(source && oldest && old_state && latest && expected && actual,"co-op rewind comparison allocates");
  size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"co-op rewind source saves");
  for(unsigned variant=0;variant<2;++variant) {
    unsigned count=variant?6:2;check(RtlLoadSnapshotFromMemory(source,n),"rewind history restores its genuine co-op source");
    snes_rewind_shutdown();snes_rewind_set_defaults(1,6,1);snes_rewind_configure();
    for(unsigned i=0;i<201;++i) {
      coop_hurt_body(0)[0x28]=coop_hurt_body(1)[0x28]=128;frame(SNES_PAD_Y<<(zero*12));
    }
    check(coop_context.players[zero].zero_combat.charge==201,"rewind history contains real original Zero full charge");
    size_t on=0,old_n=0,en=0;
    for(unsigned i=0;i<count;++i) {
      if(i==count-1) {
        frame((SNES_PAD_START<<(owner*12))|(SNES_PAD_Y<<(zero*12)));
        for(unsigned wait=0;wait<180 && g_ram[0x1ed9]!=2;++wait)frame(SNES_PAD_Y<<(zero*12));
        check(g_ram[0x1ed9]==2 && X2CoopRuntimeMenuOwner()==owner+1,"rewind history reaches an actual native co-op menu scene");
      } else frame(SNES_PAD_Y<<(zero*12));
      if(!i) {
        on=RtlSaveSnapshotToMemory(oldest,cap);old_n=RtlNetplaySnapshotToMemory(old_state,cap);
        for(unsigned future=0;future<8;++future)frame(future<4?SNES_PAD_RIGHT<<((zero^1)*12):0);
        en=RtlNetplaySnapshotToMemory(expected,cap);
        check(RtlLoadSnapshotFromMemory(oldest,on),"rewind expected future restores its actual charged frame");CaptureSimulationFrame(1);
      }
      unsigned width=256+g_ppu->extraLeftRight*2,height=224;uint32_t *packed=malloc(width*height*4);
      check(packed!=NULL,"native rewind thumbnail allocates");
      for(unsigned y=0;y<height;++y)memcpy(packed+y*width,g_ppu->renderBuffer+y*g_ppu->renderPitch,width*4);
      snes_rewind_note_framebuffer(packed,(int)width,(int)height);snes_rewind_note_frame();free(packed);
    }
    size_t ln=RtlNetplaySnapshotToMemory(latest,cap);uint64_t clock=g_cpu.master_cycles;bool running=true;
    check(snes_rewind_open(),"actual co-op rewind filmstrip opens");
    g_overlay_modal=true;
    for(unsigned i=0;i<count+3;++i)coop_rewind_key(SDLK_LEFT);
    coop_rewind_key(SDLK_F1);coop_rewind_key(SDLK_RIGHT);coop_rewind_key(SDLK_LEFT);
    PumpOverlayEvents(&running,&RewindKeyDown);
    check(snes_rewind_is_open() && snes_rewind_selected_seconds()>0,"actual rewind events select older co-op history");
    const uint32_t *panel=NULL;int width=0,height=0;
    check(snes_rewind_overlay_image(&panel,&width,&height) && panel && width==512 && height==176,
        "real rewind renderer returns its filmstrip pixels");
    unsigned thumbs=0;for(unsigned cell=0;cell<6;++cell) {
      unsigned opaque=0;for(unsigned y=44;y<103;++y)for(unsigned x=14+cell*78;x<82+cell*78;++x)
        opaque+=(panel[y*512+x]>>24)==255;
      thumbs+=opaque>1000;
    }
    printf("Co-op rewind UI: roster=%u history=%u actual_thumbnails=%u oldest_seconds=%.6f native_menu=%u\n",
        coop_context.players[0].character,count,thumbs,snes_rewind_selected_seconds(),X2CoopRuntimeMenuOwner());
    if(thumbs!=count)coop_rewind_ui_fail|=1u<<(coop_context.players[0].character*2+variant);
    const char *prefix=getenv("MMX2_COOP_SCREENSHOT");if(prefix) {
      char path[1024];snprintf(path,sizeof(path),"%s.r%u-n%u.ppm",prefix,coop_context.players[0].character,count);
      FILE *f=fopen(path,"wb");check(f!=NULL,"actual rewind filmstrip capture opens");fprintf(f,"P6\n512 176\n255\n");
      for(unsigned i=0;i<512u*176;++i) {uint8_t rgb[3]={(uint8_t)(panel[i]>>16),(uint8_t)(panel[i]>>8),(uint8_t)panel[i]};fwrite(rgb,1,3,f);}fclose(f);
    }
    coop_rewind_key(SDLK_ESCAPE);PumpOverlayEvents(&running,&RewindKeyDown);g_overlay_modal=false;
    size_t an=RtlNetplaySnapshotToMemory(actual,cap);
    same(latest,RtlNetplaySnapshotHashedBytes(ln),actual,RtlNetplaySnapshotHashedBytes(an),"rewind cancel and modal hotkeys preserve the native co-op scene");
    check(clock==g_cpu.master_cycles && !snes_rewind_is_open(),"modal rewind selection/cancel does not advance the guest");
    check(snes_rewind_open(),"cancel retains the real rewind history");g_overlay_modal=true;
    for(unsigned i=0;i<count+3;++i)coop_rewind_key(SDLK_LEFT);coop_rewind_key(SDLK_RETURN);
    PumpOverlayEvents(&running,&RewindKeyDown);g_overlay_modal=false;
    an=RtlNetplaySnapshotToMemory(actual,cap);
    same(old_state,RtlNetplaySnapshotHashedBytes(old_n),actual,RtlNetplaySnapshotHashedBytes(an),"actual rewind confirm restores both owners at the oldest charged frame");
    for(unsigned future=0;future<8;++future)frame(future<4?SNES_PAD_RIGHT<<((zero^1)*12):0);
    an=RtlNetplaySnapshotToMemory(actual,cap);
    same(expected,RtlNetplaySnapshotHashedBytes(en),actual,RtlNetplaySnapshotHashedBytes(an),"rewound co-op charge retains its exact native future");
    check(!snes_rewind_open(),"committing oldest history discards the abandoned newer scene");snes_rewind_shutdown();
  }
  check(RtlLoadSnapshotFromMemory(source,n),"rewind check restores its untouched native source");
  free(source);free(oldest);free(old_state);free(latest);free(expected);free(actual);
}
