/* NET-008: exercise the actual shared rewind filmstrip and event pump with
 * real charged co-op and native menu history. No history/selection result set. */
static unsigned coop_rewind_ui_fail;
static uint32_t coop_rewind_composed[512*448],coop_rewind_composed_expected[512*448];
static unsigned coop_rewind_presented,coop_rewind_panels;
static bool coop_rewind_pad_confirm;
static void coop_rewind_begin_draw(int width,int height,uint8 **pixels,int *pitch) {
  check(width==512 && height==448,"real frozen rewind compositor requests the complete doubled native field");
  const uint32_t *frozen=(const uint32_t *)g_frozen_frame,*panel=NULL;int pw=0,ph=0;
  bool strip=snes_rewind_overlay_image(&panel,&pw,&ph) && panel;
  if(strip)check(pw==512 && ph==176,"real modal rewind panel retains its native strip dimensions");
  unsigned changed=0;
  for(unsigned y=0;y<448;++y)for(unsigned x=0;x<512;++x) {
    uint32_t d=frozen[(y/2)*256+x/2],s=strip && y>=272?panel[(y-272)*512+x]:0,a=s>>24;
    uint32_t expected=d;
    if(a==255)expected=s;
    else if(a) {
      unsigned r=(((s>>16)&255)*a+((d>>16)&255)*(255-a))/255;
      unsigned g=(((s>>8)&255)*a+((d>>8)&255)*(255-a))/255;
      unsigned b=((s&255)*a+(d&255)*(255-a))/255;
      expected=0xff000000u|(r<<16)|(g<<8)|b;
    }
    coop_rewind_composed_expected[y*512+x]=expected;changed+=expected!=d;
  }
  if(strip){check(changed>1000,"actual rewind pixels positively cover the bottom176 rows of the frozen field");++coop_rewind_panels;}
  /* OSD is independent host chrome. Include its current actual image in the
   * reference so a still-visible toast cannot mask a compositor failure. */
  const uint32_t *osd=NULL;int w=0,h=0;
  if(snes_osd_image(&osd,&w,&h) && osd && w>0 && h>0)
    snes_ovl_blit_panel_rect((uint8_t *)coop_rewind_composed_expected,512*4,512,448,osd,w,h,4,4,w,h);
  if(snes_osd_volume_image(&osd,&w,&h) && osd && w>0 && h>0)
    snes_ovl_blit_panel_rect((uint8_t *)coop_rewind_composed_expected,512*4,512,448,osd,w,h,512-w-4,(448-h)/2,w,h);
  memset(coop_rewind_composed,0xa5,sizeof(coop_rewind_composed));
  *pixels=(uint8 *)coop_rewind_composed;*pitch=512*4;
}
static void coop_rewind_end_draw(void) {
  check(!memcmp(coop_rewind_composed,coop_rewind_composed_expected,sizeof(coop_rewind_composed)),
      "real frozen upscale and bottom-anchored strip match every pixel of the complete512x448 presentation");
  ++coop_rewind_presented;check(coop_rewind_presented<40,"real pad modal closes before the existing forty-pump self-test fallback");
  if(!coop_rewind_pad_confirm)return;
  /* Existing virtual-pad Tick supplies release/Left. After its release was
   * actually pumped, add four distinct Left edges then the east/A-confirm
   * button through SDL. No controller word or rewind selection is assigned. */
  if(coop_rewind_presented==10)g_selftest_pad_phase=0;
  if(coop_rewind_presented>=11 && coop_rewind_presented<=18)
    SelftestPadSet(SDL_CONTROLLER_BUTTON_DPAD_LEFT,(coop_rewind_presented&1)!=0);
  if(coop_rewind_presented==20)SelftestPadSet(SDL_CONTROLLER_BUTTON_B,true);
}
static void coop_rewind_note_picture(void) {
  unsigned width=256+g_ppu->extraLeftRight*2;uint32_t *packed=malloc(width*224*4);
  check(packed!=NULL,"native rewind thumbnail allocates");
  for(unsigned y=0;y<224;++y)memcpy(packed+y*width,g_ppu->renderBuffer+y*g_ppu->renderPitch,width*4);
  snes_rewind_note_framebuffer(packed,(int)width,224);snes_rewind_note_frame();free(packed);
}
static void coop_rewind_pad_check(unsigned count,unsigned zero,const void *oldest,size_t on,
    const void *old_state,size_t old_n,const void *expected,size_t en,uint8_t *latest,uint8_t *actual,size_t cap) {
  check(HostGetenv("OVERLAY_SELFTEST_PAD")!=NULL,"rewind pad qualification uses the existing virtual-device self-test option");
  const char *hint=SDL_GetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS);char *old_hint=NULL;
  if(hint){old_hint=malloc(strlen(hint)+1);check(old_hint!=NULL,"rewind pad retains the existing SDL background-input policy");strcpy(old_hint,hint);}
  check(SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"1"),"rewind pad uses the same background event policy as the real desktop host");
  check(!g_selftest_pad && snesrecomp_sdl_init(SDL_INIT_GAMECONTROLLER),"actual SDL controller event backend initializes without a visible game window");
  struct RendererFuncs renderer=g_renderer_funcs;GamepadInfo pads[kSnesHostPadSeats];memcpy(pads,g_gamepad,sizeof(pads));
  uint8_t enabled[kSnesHostPadSeats];for(unsigned i=0;i<kSnesHostPadSeats;++i){enabled[i]=g_config.enable_gamepad[i];g_gamepad[i].joystick_id=-1;}
  g_config.enable_gamepad[0]=true;
  int frozen_w=g_frozen_w,frozen_h=g_frozen_h;uint8_t *frozen=malloc(sizeof(g_frozen_frame));check(frozen!=NULL,"rewind compositor retains its caller's frozen presentation");
  memcpy(frozen,g_frozen_frame,sizeof(g_frozen_frame));
  long pad_frame=g_selftest_pad_frame;int pad_phase=g_selftest_pad_phase,pad_failed=g_selftest_pad_failed,pad_opened=g_selftest_pad_opened;
  OverlaySelftestPadAttach();check(g_selftest_pad!=NULL,"real SDL virtual rewind controller attaches");
  bool running=true;PumpOverlayEvents(&running,&RewindKeyDown);
  SDL_JoystickID id=SDL_JoystickInstanceID(g_selftest_pad);
  check(g_gamepad[0].joystick_id==id,"actual SDL device-added event assigns the virtual pad to overlay seat0");
  check(!OverlayNavInputs(),"real rewind pad starts neutral");
  /* Preserve all keyboard tests; record a second genuine history from their
   * already-qualified oldest charged/menu frame for the full pad path. */
  check(RtlLoadSnapshotFromMemory(oldest,on),"pad modal rebuild starts from the actual oldest native frame");CaptureSimulationFrame(1);
  snes_rewind_set_defaults(1,6,1);snes_rewind_configure();
  for(unsigned i=0;i<count;++i){if(i)frame(SNES_PAD_Y<<(zero*12));coop_rewind_note_picture();}
  size_t ln=RtlNetplaySnapshotToMemory(latest,cap);uint64_t clock=g_cpu.master_cycles;
  /* Real native center pixels prepare the host's normal256x224 frozen input;
   * the guest viewport, existing thumbnails and canonical state stay intact. */
  g_frozen_w=256;g_frozen_h=224;
  for(unsigned y=0;y<224;++y)memcpy(g_frozen_frame+y*256*4,g_ppu->renderBuffer+y*g_ppu->renderPitch+g_ppu->extraLeftRight*4,256*4);
  g_renderer_funcs.BeginDraw=coop_rewind_begin_draw;g_renderer_funcs.EndDraw=coop_rewind_end_draw;
  for(unsigned confirm=0;confirm<2;++confirm) {
    SelftestPadReleaseAll();PumpOverlayEvents(&running,&RewindKeyDown);
    coop_rewind_pad_confirm=confirm!=0;coop_rewind_presented=coop_rewind_panels=0;
    g_selftest_pad_phase=2;g_selftest_pad_failed=0;
    check(snes_rewind_open(),"actual pad modal opens the genuinely recorded co-op history");RunRewindLoop(&running);
    check(running && !g_selftest_pad_failed && !snes_rewind_is_open() && coop_rewind_panels>=10,
        "real modal loop presents the charged or menu scene and closes from actual SDL pad events");
    unsigned action=confirm?SNES_PAD_A:SNES_PAD_B;
    check((OverlayNavInputs()&action) && !(OverlayFilterGuestInput(OverlayNavInputs())&action),"the actual pad closing edge remains isolated from guest input");
    size_t an=RtlNetplaySnapshotToMemory(actual,cap);
    if(!confirm){same(latest,RtlNetplaySnapshotHashedBytes(ln),actual,RtlNetplaySnapshotHashedBytes(an),"actual pad cancel preserves the complete latest co-op native scene");check(clock==g_cpu.master_cycles,"full compositor and actual pad cancel never advance the guest clock");}
    else same(old_state,RtlNetplaySnapshotHashedBytes(old_n),actual,RtlNetplaySnapshotHashedBytes(an),"actual modal pad Left and confirm restore the oldest genuine charged/menu canonical state");
    printf("Co-op rewind full modal: roster=%u history=%u confirm=%u field=512x448 strip=512x176 presents=%u panels=%u\n",coop_context.players[0].character,count,confirm,coop_rewind_presented,coop_rewind_panels);
  }
  SelftestPadReleaseAll();PumpOverlayEvents(&running,&RewindKeyDown);OverlayFilterGuestInput(OverlayNavInputs());
  for(unsigned future=0;future<8;++future)frame(future<4?SNES_PAD_RIGHT<<((zero^1)*12):0);
  size_t an=RtlNetplaySnapshotToMemory(actual,cap);same(expected,RtlNetplaySnapshotHashedBytes(en),actual,RtlNetplaySnapshotHashedBytes(an),"real modal pad-confirmed co-op charge retains the exact original native future");
  check(!snes_rewind_open(),"actual modal pad commit trims the abandoned future");snes_rewind_shutdown();
  SDL_GameController *opened=SDL_GameControllerFromInstanceID(id);
#if SNESRECOMP_SDL3
  check(SDL_DetachVirtualJoystick(id),"test-owned virtual rewind device detaches");
#else
  int device=-1;for(int i=0;i<SDL_NumJoysticks();++i)if(SDL_JoystickGetDeviceInstanceID(i)==id)device=i;
  check(device>=0 && SDL_JoystickDetachVirtual(device)==0,"test-owned virtual rewind device detaches");
#endif
  PumpOverlayEvents(&running,&RewindKeyDown);if(opened)SDL_GameControllerClose(opened);SDL_JoystickClose(g_selftest_pad);g_selftest_pad=NULL;
  memcpy(g_gamepad,pads,sizeof(pads));for(unsigned i=0;i<kSnesHostPadSeats;++i)g_config.enable_gamepad[i]=enabled[i];
  g_selftest_pad_frame=pad_frame;g_selftest_pad_phase=pad_phase;g_selftest_pad_failed=pad_failed;g_selftest_pad_opened=pad_opened;
  g_renderer_funcs=renderer;memcpy(g_frozen_frame,frozen,sizeof(g_frozen_frame));g_frozen_w=frozen_w;g_frozen_h=frozen_h;free(frozen);
  SDL_QuitSubSystem(SDL_INIT_GAMECONTROLLER);
  SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,old_hint?old_hint:"0");free(old_hint);
}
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
    for(unsigned i=0;i<201;++i) {
      coop_hurt_body(0)[0x28]=coop_hurt_body(1)[0x28]=128;frame(SNES_PAD_Y<<(zero*12));
    }
    check(coop_context.players[zero].zero_combat.charge==201,"rewind history contains real original Zero full charge");
    if(variant) {
      frame((SNES_PAD_START<<(owner*12))|(SNES_PAD_Y<<(zero*12)));
      for(unsigned wait=0;wait<180 && g_ram[0x1ed9]!=2;++wait)frame(SNES_PAD_Y<<(zero*12));
      check(g_ram[0x1ed9]==2 && X2CoopRuntimeMenuOwner()==owner+1,"rewind history reaches an actual native co-op menu scene");
    }
    snes_rewind_shutdown();snes_rewind_set_defaults(1,6,1);snes_rewind_configure();
    size_t on=0,old_n=0,en=0;
    for(unsigned i=0;i<count;++i) {
      frame(SNES_PAD_Y<<(zero*12));
      if(!i) {
        on=RtlSaveSnapshotToMemory(oldest,cap);old_n=RtlNetplaySnapshotToMemory(old_state,cap);
        for(unsigned future=0;future<8;++future)frame(future<4?SNES_PAD_RIGHT<<((zero^1)*12):0);
        en=RtlNetplaySnapshotToMemory(expected,cap);
        check(RtlLoadSnapshotFromMemory(oldest,on),"rewind expected future restores its actual charged frame");CaptureSimulationFrame(1);
      }
      coop_rewind_note_picture();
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
    coop_rewind_pad_check(count,zero,oldest,on,old_state,old_n,expected,en,latest,actual,cap);
  }
  check(RtlLoadSnapshotFromMemory(source,n),"rewind check restores its untouched native source");
  free(source);free(oldest);free(old_state);free(latest);free(expected);free(actual);
}
