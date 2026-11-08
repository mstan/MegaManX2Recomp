/* VIS-009: reuse the genuinely earned native capsule armor. */
static unsigned coop_armor_visual_active,coop_armor_visual_calls[3],coop_armor_visual_missing;
static unsigned coop_armor_pixels_seen;
static void coop_armor_arrival_direction_state(unsigned x,unsigned direction,const char *phase) {
  if(!getenv("MMX2_ARMOR_FULL_PROFILE"))return;
  unsigned seat=x^1;const uint8_t *b=coop_hurt_body(seat);
  printf("Native full armor survivor direction: roster=%u X=%u survivor=%u direction=%u phase=%s current=%u anchor=%u mode=%02x/%02x/%02x attr=%02x facing=%02x counter=%02x command=%02x actions=%04x/%04x/%04x previous=%04x control=%02x/%02x/%02x/%02x/%02x locks=%02x/%02x\n",
      coop_context.players[0].character,x,seat,direction,phase,coop_context.current,coop_context.anchor,b[1],b[2],b[3],b[0x11],b[0x69],b[0x35],b[0x67],
      coop_word(b+0x36),coop_word(b+0x38),coop_word(b+0x3a),coop_context.players[seat].previous_actions,
      g_ram[0x1f18],g_ram[0x1f1e],g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f63],b[0x6e],b[0xa3]);
}
static void coop_armor_native_arrival(unsigned x) {
  enum {SIDE=128,PIXELS=SIDE*SIDE};static uint16_t original[5][PIXELS];
  uint16_t grid[COOP_NATIVE_SHOT_PIXELS];const size_t cap=2u*1024u*1024u;
  uint8_t *saved=malloc(cap);check(saved!=NULL,"earned armor arrival allocates its existing snapshot source");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n,"earned armor arrival saves the actual acquired grant");
  const char *aspect=X2Display_GetFixedAspect();int extra=g_ws_extra;bool active=g_ws_active;
  int width=X2Display_ComputeFrameWidth(g_last_drawable_width,g_last_drawable_height,g_config.widescreen);
  unsigned earned=g_ram[0x1fd0],native_mask=0,native_face=~0u;
  check(earned && getenv("MMX2_ARMOR_NATIVE_PIXELS"),"arrival qualification retains the genuine grant and strict returned/fade pixel gate");
  check(X2Display_SetFixedAspect("native") && X2CoopContextSelect(&coop_context,g_ram,x),"original armor arrival selects the native view and actual X owner");coop_context.anchor=(uint8_t)x;
  check(X2CoopRuntimeDetach(),"earned armor arrival uses the original single-player stage loader");X2CoopControllerSetRoutingEnabled(true);
  /* Reuse the supported stage1 loader after acquisition. This relocates the
   * reference to authored terrain; 1FD0 is untouched. Native94CA/C335 creates
   * armor and action22/graph70 supplies every tested formation pose. */
  memset(g_ram+0x1f00,0,0x50);g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;g_ram[0x1fad]=1;g_ram[0x1fae]=0;
  g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
  unsigned elapsed=0;
  for(;elapsed<3000 && native_mask!=31;++elapsed) {
    uint8_t body[X2_COOP_BODY_BYTES];memcpy(body,g_ram+X2_COOP_BODY,sizeof(body));
    unsigned pose=body[0x17]&127;
    bool formed=g_ram[0xd1]==4 && g_ram[0xd2]==4 && body[1]==2 && body[2]==0x22 && body[3]==4 && pose>=0x3e && pose<=0x42;
    int bx=(int)coop_word(body+5)-(int)coop_word(g_ram+0x1e5d),by=(int)coop_word(body+8)-(int)coop_word(g_ram+0x1e60);
    if(formed) {
      check(body[0x16]==((earned&1)?0x18:0),"actual native arrival initializes its earned head sprite group");
      for(unsigned part=0;part<3;++part)if(earned&(2u<<part)) {
        const uint8_t *a=g_ram+X2_COOP_AUX+part*32;
        check(a[0] && a[0x0e] && a[0x16]==0x5d+part && (a[0x17]&127)==pose,"actual native arrival initializes and poses each genuinely earned auxiliary armor part");
      }
    }
    frame(0);
    if(formed && !(native_mask&(1u<<(pose-0x3e)))) {
      coop_charged_grid(grid,bx,by,-1,1u<<((body[0x11]>>1)&7));unsigned opaque=0;
      for(unsigned y=0;y<SIDE;++y)for(unsigned xx=0;xx<SIDE;++xx) {
        uint16_t pixel=grid[y*256+xx];original[pose-0x3e][y*SIDE+xx]=pixel;opaque+=(pixel&32768)!=0;
      }
      check(opaque,"original native earned arrival formation has actual Cx4/OAM/VRAM pixels");
      if(native_face==~0u)native_face=body[0x11]&64;
      check(native_face==(body[0x11]&64),"original arrival retains its authored facing throughout formation");native_mask|=1u<<(pose-0x3e);
    }
  }
  printf("Native earned armor arrival prerequisite: roster=%u X=%u earned=%02x elapsed=%u poses=%02x facing=%u stage=%u body=%02x/%02x/%02x cursor=%04x\n",coop_context.players[0].character,x,earned,elapsed,native_mask,native_face,g_ram[0x1fad],g_ram[X2_COOP_BODY+1],g_ram[X2_COOP_BODY+2],g_ram[X2_COOP_BODY+3],coop_word(g_ram+X2_COOP_BODY+0x14));
  check(native_mask==31 && g_ram[0x1fd0]==earned,"actual stage-loader arrival supplies all five original earned formation poses without changing the grant");
  check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original arrival restores the co-op attachment");
  unsigned facings=0,source_facings=0;
  for(unsigned direction=0;direction<2;++direction) {
    check(RtlLoadSnapshotFromMemory(saved,n) && X2Display_SetFixedAspect("native"),"co-op armor arrival restores its actual acquired native source");
    /* place_player copies its surviving anchor's native body/flags, including
     * facing. Turn that actual source with input; the withdrawing X's prior
     * facing is deliberately replaced by the safe return initialization. */
    coop_armor_arrival_direction_state(x,direction,"before-direction");
    coop_charged_native_frame((direction?SNES_PAD_RIGHT:SNES_PAD_LEFT)<<((x^1)*12),8);
    coop_armor_arrival_direction_state(x,direction,"after-direction");
    for(unsigned i=0;i<8;++i)coop_charged_native_frame(0,8);
    coop_armor_arrival_direction_state(x,direction,"after-neutral");
    uint8_t hp[2],energy[2][X2_COOP_ENERGY_BYTES],lives=g_ram[0x1fb3];
    for(unsigned seat=0;seat<2;++seat) {hp[seat]=coop_hurt_body(seat)[0x27]&127;memcpy(energy[seat],seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy,sizeof(energy[seat]));}
    frame(0);unsigned held=0;for(;held<240 && coop_context.players[x].status==X2_COOP_ALIVE;++held)frame(SNES_PAD_SELECT<<(x*12));
    check(coop_context.players[x].status==X2_COOP_ABSENT,"actual Select withdrawal prepares the earned armor arrival");
    unsigned wait=0;for(;wait<180 && coop_context.players[x].transport.phase;++wait)frame(0);
    check(wait<180,"actual earned armor departure finishes before rejoin");
    check(coop_context.anchor==(x^1),"earned armor return uses its actual surviving anchor");
    unsigned source_face=coop_hurt_body(x^1)[0x11]&64;source_facings|=1u<<(source_face>>6);
    frame(0);frame(SNES_PAD_SELECT<<(x*12));frame(0);
    check(coop_context.players[x].status==X2_COOP_ALIVE && coop_context.players[x].transport.phase==4,"actual safe Select starts the earned armor arrival");
    check((coop_hurt_body(x)[0x11]&64)==source_face,"actual safe return inherits its survivor's native facing");
    unsigned mask=0,changed=0,replayed=0,samples=0;
    for(wait=0;wait<180 && coop_context.players[x].transport.phase;++wait) {
      frame(0);const X2CoopPlayer *p=&X2CoopRuntimeVisibleContext()->players[x];
      if(p->transport.phase!=5 || p->transport.tick<2)continue;
      unsigned pose=0x44-p->transport.tick;if(pose<0x3e || pose>0x42)continue;
      check((p->body[0x11]&64)==source_face,"earned armor formation retains the actual return source facing");
      size_t bytes=X2CoopRuntimeStateSize();uint8_t *state=malloc(bytes);
      check(state && X2CoopRuntimeStateSave(state,bytes)==bytes,"formation reads the existing NMI-latched camera state");
      int bx=(int)coop_word(p->body+5)-(int)coop_word(state+bytes-6),by=(int)coop_word(p->body+8)-(int)coop_word(state+bytes-4);free(state);
      const PpuExtraObject *plane=NULL;for(size_t i=0;i<g_ppu->extraObjectCount;++i)if(g_ppu->extraObjects[i].oamSlot==126) {check(!plane,"transported native X retains its single original-priority plane");plane=&g_ppu->extraObjects[i];}
      check(plane && plane->priority==2,"earned armor formation submits its native priority2 plane");
      uint16_t actual[PIXELS]={0};unsigned opaque=0,different=0;int left=plane->x-bx+64,top=plane->y-by+64;
      for(unsigned yy=0;yy<plane->height;++yy)for(unsigned xx=0;xx<plane->width;++xx) {
        int gx=left+(int)xx,gy=top+(int)yy;uint16_t pixel=plane->pixels[yy*plane->stride+xx];
        if(gx>=0 && gx<SIDE && gy>=0 && gy<SIDE)actual[gy*SIDE+gx]=pixel;
      }
      bool flip=(p->body[0x11]&64)!=native_face;
      /* Native D42A reflects an object's X coordinate and tile pixels about
       * its body origin. Reflect the actual original OAM reference, rather
       * than fabricating an opposite-facing native arrival result. */
      for(unsigned yy=0;yy<SIDE;++yy)for(unsigned xx=0;xx<SIDE;++xx) {
        unsigned at=yy*SIDE+xx;opaque+=(actual[at]&32768)!=0;
        different+=actual[at]!=original[pose-0x3e][yy*SIDE+(flip?SIDE-1-xx:xx)];
      }
      printf("Native earned armor formation pixels: roster=%u X=%u earned=%02x direction=%u facing=%u pose=%02x opaque=%u different=%u\n",coop_context.players[0].character,x,earned,direction,p->body[0x11]&64,pose,opaque,different);
      check(opaque && !different,"actual earned co-op formation matches original native arrival OAM/VRAM/palette pixels and order");
      mask|=1u<<(pose-0x3e);changed+=different!=0;++samples;facings|=1u<<((p->body[0x11]>>6)&1);
      if(!replayed) {
        size_t count=g_ppu->renderPitch*224u;uint8_t *picture=malloc(count);check(picture!=NULL,"earned formation composed replay allocates");memcpy(picture,g_ppu->renderBuffer,count);
        coop_combat_replay("actual earned armor formation preserves canonical rollback");CaptureSimulationFrame(1);
        check(!memcmp(picture,g_ppu->renderBuffer,count),"earned armor formation preserves its full composed picture after rollback");free(picture);replayed=1;
      }
    }
    printf("Native earned armor formation decision: roster=%u X=%u direction=%u poses=%02x samples=%u changed=%u rollback=%u\n",coop_context.players[0].character,x,direction,mask,samples,changed,replayed);
    check(wait<180 && mask==31 && !changed && replayed,"actual earned arrival supplies all five native formation poses and completed rollback");
    check(g_ram[0x1fd0]==earned && g_ram[0x1fb3]==lives,"earned armor arrival preserves the actual grant and shared lives");
    for(unsigned seat=0;seat<2;++seat) {
      const uint8_t *body=coop_hurt_body(seat),*meters=seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
      printf("Native earned armor arrival resources: roster=%u X=%u direction=%u seat=%u HP=%u/%u energy_equal=%u status=%u action=%02x/%02x xy=%u,%u\n",
          coop_context.players[0].character,x,direction,seat,hp[seat],body[0x27],!memcmp(meters,energy[seat],sizeof(energy[seat])),
          coop_context.players[seat].status,body[2],body[3],coop_word(body+5),coop_word(body+8));
      check((body[0x27]&127)==hp[seat] && !memcmp(meters,energy[seat],sizeof(energy[seat])),"earned arrival preserves both private HP and energy reserves");
    }
  }
  check(source_facings==3 && facings==3,"actual opposing survivor inputs qualify both earned-armor arrival facings");
  check(RtlLoadSnapshotFromMemory(saved,n) && X2Display_SetFixedAspect(aspect) && g_ws_extra==extra && g_ws_active==active && X2Display_ComputeFrameWidth(g_last_drawable_width,g_last_drawable_height,g_config.widescreen)==width,"earned armor arrival restores the original acquired source and presentation");free(saved);
}
/* Head bit01 selects main-body group18 at08:C339. The other three bits
 * initialize the same class0 auxiliary controller (01:82FA) and direct
 * D3F9/D42A draw loop. Earned head and legs select these two mechanisms;
 * neither the grant nor an armor descriptor is supplied here. */
static void coop_armor_native_pixels(unsigned x,unsigned phase) {
  enum {SIDE=64,PIXELS=SIDE*SIDE,FRAMES=12};
  static uint16_t original[FRAMES][PIXELS];
  uint16_t grid[COOP_NATIVE_SHOT_PIXELS],palette[FRAMES][16];
  uint8_t original_face[FRAMES],original_display[FRAMES],original_group[FRAMES];
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"earned armor pixel comparison allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n,"earned armor pixels save the actual lifecycle source");
  const char *aspect=X2Display_GetFixedAspect();int extra=g_ws_extra;bool active=g_ws_active;
  int width=X2Display_ComputeFrameWidth(g_last_drawable_width,g_last_drawable_height,g_config.widescreen);
  unsigned mechanism=(g_ram[0x1fd0]&8)?8:1;
  check((g_ram[0x1fd0]&mechanism)!=0,"native pixel reference uses an actually earned head or leg grant");
  uint8_t hp[2],energy[2][X2_COOP_ENERGY_BYTES],lives=g_ram[0x1fb3];
  for(unsigned seat=0;seat<2;++seat) {
    hp[seat]=coop_hurt_body(seat)[0x27]&127;
    memcpy(energy[seat],seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy,sizeof(energy[seat]));
  }
  unsigned faces[2]={~0u,~0u},branches=phase<3?2:1;
  for(unsigned direction=0;direction<branches;++direction) {
    unsigned changed=0,opaque[2]={0,0},first=~0u,fade=0;
    for(unsigned stock=1;;--stock) {
      check(RtlLoadSnapshotFromMemory(saved,n),"armor pixel lanes restore the identical actual source");
      check(X2Display_SetFixedAspect("native"),"armor pixels use the existing native256 OAM oracle");
      if(stock) {
        check(X2CoopContextSelect(&coop_context,g_ram,x),"armor original control projects its earned X owner");coop_context.anchor=(uint8_t)x;
        check(X2CoopRuntimeDetach(),"armor original pixel control runs the native renderer");X2CoopControllerSetRoutingEnabled(true);
      }
      if(phase<3) {
        unsigned input=direction?SNES_PAD_RIGHT:SNES_PAD_LEFT;
        coop_charged_native_frame(input<<((stock?0:x)*12),8);
        for(unsigned tick=0;tick<8;++tick)coop_charged_native_frame(0,8);
      }
      for(unsigned tick=0;tick<FRAMES;++tick) {
        const uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(x);
        int bx=(int)coop_word(body+5)-(int)coop_word(g_ram+0x1e5d),by=(int)coop_word(body+8)-(int)coop_word(g_ram+0x1e60);
        if(phase<3)coop_charged_native_frame(0,8);else frame(0);
        body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(x);
        unsigned p=(body[0x11]>>1)&7,different=0;
        coop_charged_grid(grid,bx,by,-1,1u<<p);
        for(unsigned y=0;y<SIDE;++y)for(unsigned xx=0;xx<SIDE;++xx) {
          uint16_t pixel=grid[(y+16)*256+xx+32];unsigned at=y*SIDE+xx;
          opaque[stock]+=(pixel&32768)!=0;
          if(stock)original[tick][at]=pixel;else different+=original[tick][at]!=pixel;
        }
        if(stock) {
          original_face[tick]=body[0x11]&64;original_group[tick]=body[0x16];original_display[tick]=g_ppu->inidisp;
          memcpy(palette[tick],g_ppu->cgram+128+p*16,sizeof(palette[tick]));
          if(tick && (original_display[tick]!=original_display[0] || memcmp(palette[tick],palette[0],sizeof(palette[0]))))fade=1;
          if(!tick && phase<3)faces[direction]=body[0x11]&64;
          if(mechanism==1)check(body[0x16]==0x18,"genuinely earned head armor reaches its native body sprite group18");
        } else {
          different+=original_face[tick]!=(body[0x11]&64) || original_group[tick]!=body[0x16] || original_display[tick]!=g_ppu->inidisp;
          different+=memcmp(palette[tick],g_ppu->cgram+128+p*16,sizeof(palette[tick]))!=0;
          if(different && first==~0u)first=tick;changed+=different!=0;
        }
      }
      check(g_ram[0x1fb3]==lives,"native armor facing/pixel inputs preserve shared lives");
      if(stock)check((g_ram[X2_COOP_BODY+0x27]&127)==hp[x] && !memcmp(g_ram+X2_COOP_ENERGY,energy[x],sizeof(energy[x])),"original armor inputs preserve actual X HP and reserves");
      else for(unsigned seat=0;seat<2;++seat)check((coop_hurt_body(seat)[0x27]&127)==hp[seat] &&
          !memcmp(seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy,energy[seat],sizeof(energy[seat])),"co-op armor inputs preserve either owner's private HP and reserves");
      if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"native armor reference restores the co-op attachment");
      else break;
    }
    printf("Native earned armor pixels: roster=%u X=%u mechanism=%u phase=%u direction=%u frames=%u opaque=%u/%u changed=%u first=%u native_fade=%u\n",coop_context.players[0].character,x,mechanism,phase,direction,FRAMES,opaque[1],opaque[0],changed,first,fade);
    check(opaque[1] && opaque[0],"actual native original and co-op earned armor comparisons contain body/armor pixels");
    check(!changed,"earned native body and armor pixels, facing, palette and brightness match the original renderer");
    if(phase>=3)check(fade,"actual original menu-return window changes the armor palette or display brightness");
  }
  if(phase<3)check(faces[0]!=faces[1],"real opposing native inputs supply distinct original armor facings");
  coop_armor_pixels_seen|=1u<<(coop_context.players[0].character*4+phase-1);
  check(RtlLoadSnapshotFromMemory(saved,n),"earned armor pixel comparison restores its actual lifecycle source");
  check(X2Display_SetFixedAspect(aspect) && g_ws_extra==extra && g_ws_active==active &&
      X2Display_ComputeFrameWidth(g_last_drawable_width,g_last_drawable_height,g_config.widescreen)==width,
      "armor pixel comparison restores the actual caller aspect and width");free(saved);
}
static void coop_armor_visual_draw(CpuState *cpu,uint32_t pc) {
  (void)pc;if(!coop_armor_visual_active)return;unsigned d=(cpu->D+cpu->X)&65535;
  if(d>=X2_COOP_AUX && d<X2_COOP_AUX+96 && !((d-X2_COOP_AUX)%32))++coop_armor_visual_calls[(d-X2_COOP_AUX)/32];
}
static unsigned coop_armor_visual_sample(unsigned x,unsigned phase,bool stock) {
  if(!stock && getenv("MMX2_ARMOR_NATIVE_PIXELS"))coop_armor_native_pixels(x,phase);
  memset(coop_armor_visual_calls,0,sizeof(coop_armor_visual_calls));coop_armor_visual_active=1;
  for(unsigned i=0;i<12;++i)frame(0);coop_armor_visual_active=0;
  unsigned available=0,drawn=0;
  const uint8_t *a=stock || x==coop_context.current?g_ram+X2_COOP_AUX:coop_context.players[x].auxiliaries;
  for(unsigned i=0;i<3;++i) {if(a[i*32] && a[i*32+14])available|=1u<<i;if(coop_armor_visual_calls[i])drawn|=1u<<i;}
  const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(x);
  printf("Native earned armor visibility: roster=%u X=%u stock=%u phase=%u owner=%u upgrades=%02x available=%x drawn=%x calls=%u/%u/%u body=%u,%u action=%02x/%02x\n",coop_context.players[0].character,x,stock,phase,coop_context.anchor,g_ram[0x1fd0],available,drawn,coop_armor_visual_calls[0],coop_armor_visual_calls[1],coop_armor_visual_calls[2],coop_word(b+5),coop_word(b+8),b[2],b[3]);
  const char *prefix=getenv("MMX2_ARMOR_VISUAL_PICTURE");if(prefix) {char path[1024];snprintf(path,sizeof(path),"%s.r%u-p%u.ppm",prefix,coop_context.players[0].character,phase);coop_vehicle_picture(path);}
  if(!stock && available && (drawn&available)!=available)coop_armor_visual_missing|=1u<<(coop_context.players[0].character*4+phase-1);
  return available && (drawn&available)==available?available:0;
}
static void coop_earned_armor_visual_case(unsigned x) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);check(saved!=NULL,"earned native armor comparison allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n,"genuinely earned native armor source saves");
  check(interp_bridge_add_pre_opcode_hook(0x00d42a,coop_armor_visual_draw),"native armor draw observation registers");
  if(getenv("MMX2_ARMOR_NATIVE_PIXELS"))check(interp_bridge_add_pre_opcode_hook(0x00ce73,coop_item_update_observe),"earned armor pixels reuse the actual native-world update observer");
  check(X2CoopContextSelect(&coop_context,g_ram,x),"original armor reference projects its actual X owner");coop_context.anchor=(uint8_t)x;
  check(X2CoopRuntimeDetach(),"earned armor reference uses original single-player drawing");X2CoopControllerSetRoutingEnabled(true);
  unsigned reference=coop_armor_visual_sample(x,0,true);
  check(reference || (getenv("MMX2_ARMOR_NATIVE_PIXELS") && (g_ram[0x1fd0]&1) && g_ram[X2_COOP_BODY+0x16]==0x18),"actual original renderer draws its earned auxiliary armor or native head body group");
  if(getenv("MMX2_ARMOR_FULL_PROFILE"))check(reference==7,
      "full prior-progress original control actually draws all three native auxiliary armor parts");
  check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets) && RtlLoadSnapshotFromMemory(saved,n),"original armor reference restores the actual co-op acquisition");
  check(coop_armor_visual_sample(x,1,false)==reference,"native capsule completion retains its earned armor draw requests");
  if(getenv("MMX2_ARMOR_ARRIVAL_PROBE"))coop_armor_native_arrival(x);
  frame(0);unsigned held=0;
  for(;held<240 && coop_context.players[x].status==X2_COOP_ALIVE;++held)frame(SNES_PAD_SELECT<<(x*12));
  check(coop_context.players[x].status==X2_COOP_ABSENT && coop_context.anchor==(x^1),"real withdrawal gives the counterpart native world ownership");
  for(unsigned i=0;i<60;++i)frame(0);frame(SNES_PAD_SELECT<<(x*12));frame(0);
  unsigned arrival=0;
  for(;arrival<180 && (coop_context.players[x].status!=X2_COOP_ALIVE || coop_context.players[x].transport.phase);++arrival)frame(0);
  printf("Native earned armor return: roster=%u X=%u withdraw=%u arrival=%u status=%u owner=%u\n",coop_context.players[0].character,x,held,arrival,coop_context.players[x].status,coop_context.anchor);
  check(arrival<180 && coop_context.players[x].status==X2_COOP_ALIVE,"actual safe Select return completes before armor comparison");
  unsigned returned=coop_armor_visual_sample(x,2,false);if(returned!=reference)coop_armor_visual_missing|=1u<<(coop_context.players[0].character*4+1);
  coop_combat_replay("actual earned armor and returned world ownership survive rollback");
  for(unsigned owner=0;owner<2;++owner) {
    frame(SNES_PAD_START<<(owner*12));unsigned opened=0;
    for(;opened<180 && (g_ram[0x1ed9]!=2 || X2CoopRuntimeMenuOwner()!=owner+1);++opened)frame(0);
    check(opened<180,"either actual owner opens its original native pause menu with earned armor");
    for(unsigned i=0;i<20;++i)frame(0);frame(SNES_PAD_START<<(owner*12));
    unsigned closed=0;for(;closed<240 && X2CoopRuntimeMenuOwner();++closed)frame(0);
    check(closed<240,"native menu closes through its real fade and returns control");
    unsigned result=coop_armor_visual_sample(x,3+owner,false);if(result!=reference)coop_armor_visual_missing|=1u<<(coop_context.players[0].character*4+2+owner);
    coop_combat_replay("earned armor and native pause fade result survive rollback");
  }
  if(getenv("MMX2_ARMOR_NATIVE_PIXELS"))check((coop_armor_pixels_seen&(15u<<(coop_context.players[0].character*4)))==(15u<<(coop_context.players[0].character*4)),"genuinely earned armor pixels cover acquisition, actual return and either menu fade in this roster");
  check(RtlLoadSnapshotFromMemory(saved,n),"earned armor comparison restores its actual acquisition source");free(saved);
}
static void coop_earned_armor_visual_check(unsigned x) {
  if(!getenv("MMX2_ARMOR_FULL_PROFILE")) {coop_earned_armor_visual_case(x);return;}
  check(getenv("MMX2_ARMOR_NATIVE_PIXELS") && getenv("MMX2_ARMOR_ARRIVAL_PROBE"),
      "full prior-progress armor retains the strict original pixel, formation and lifecycle gates");
  const size_t cap=2u*1024u*1024u;uint8_t *earned=malloc(cap);
  check(earned!=NULL,"full armor rendering saves the genuinely earned capsule source");
  size_t n=RtlSaveSnapshotToMemory(earned,cap);check(n,"actual earned armor source saves before the rendering-only profile");
  unsigned grant=g_ram[0x1fd0];check(grant&15,"full armor rendering starts after a genuine native capsule award");
  /* Earlier armor is a rendering prerequisite, not an award under test.
   * Run the actual stage loader with co-op attached: native94CA/C335 supplies
   * its player and armor before stage readiness/restart_roster. The real
   * roster and P2 auxiliary constructors then initialize their own bodies.
   * Never supply auxiliary bytes, art, pose, transport or draw results. */
  g_ram[0x1fd0]|=15;
  memset(g_ram+0x1f00,0,0x50);g_ram[0x1faf]=0x40;g_ram[0x1fd2]=1;g_ram[0x1fad]=1;g_ram[0x1fae]=0;
  g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;
  unsigned elapsed=0,parts=0;
  for(;elapsed<3000;++elapsed) {
    frame(0);const uint8_t *body=coop_hurt_body(x),*survivor=coop_hurt_body(x^1);
    const uint8_t *aux=x==coop_context.current?g_ram+X2_COOP_AUX:coop_context.players[x].auxiliaries;
    parts=0;for(unsigned part=0;part<3;++part)
      if(aux[part*32] && aux[part*32+14] && aux[part*32+0x16]==0x5d+part)parts|=1u<<part;
    /* stage_player_ready permits native action22. P2 X can finish enrollment
     * before the original primary arrival releases its survivor's controller.
     * Require both real idle bodies and the ordinary gameplay input guards;
     * readiness of the rendered X alone is not directional-input readiness. */
    if(g_ram[0xd1]==4 && g_ram[0xd2]==4 && body[1]==2 && !body[2] && survivor[1]==2 && !survivor[2] &&
        !g_ram[0x1f24] && !g_ram[0x1f2b] && !g_ram[0x1f63] && !survivor[0x6e] && !survivor[0xa3] &&
        body[0x16]==0x18 && parts==7 &&
        coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE &&
        !coop_context.players[0].transport.phase && !coop_context.players[1].transport.phase)break;
  }
  printf("Native full armor rendering prerequisite: roster=%u X=%u actual_grant=%02x prior_progress=%02x elapsed=%u parts=%x body_group=%02x stage=%u\n",
      coop_context.players[0].character,x,grant,g_ram[0x1fd0],elapsed,parts,coop_hurt_body(x)[0x16],g_ram[0x1fad]);
  check(elapsed<3000 && (g_ram[0x1fd0]&15)==15 && X2CoopRuntimeActive(),
      "actual co-op stage loader supplies the full native head and all auxiliary armor before visual qualification");
  coop_armor_pixels_seen&=~(15u<<(coop_context.players[0].character*4));
  coop_earned_armor_visual_case(x);
  check(RtlLoadSnapshotFromMemory(earned,n) && g_ram[0x1fd0]==grant,
      "full rendering-only armor profile restores the genuinely earned capsule source");free(earned);
}
