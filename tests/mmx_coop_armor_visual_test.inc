/* VIS-009: reuse the genuinely earned native capsule armor. */
static unsigned coop_armor_visual_active,coop_armor_visual_calls[3],coop_armor_visual_missing;
static unsigned coop_armor_pixels_seen;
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
    hp[seat]=coop_hurt_body(seat)[0x27];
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
      if(stock)check(g_ram[X2_COOP_BODY+0x27]==hp[x] && !memcmp(g_ram+X2_COOP_ENERGY,energy[x],sizeof(energy[x])),"original armor inputs preserve actual X HP and reserves");
      else for(unsigned seat=0;seat<2;++seat)check(coop_hurt_body(seat)[0x27]==hp[seat] &&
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
static void coop_earned_armor_visual_check(unsigned x) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);check(saved!=NULL,"earned native armor comparison allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n,"genuinely earned native armor source saves");
  check(interp_bridge_add_pre_opcode_hook(0x00d42a,coop_armor_visual_draw),"native armor draw observation registers");
  if(getenv("MMX2_ARMOR_NATIVE_PIXELS"))check(interp_bridge_add_pre_opcode_hook(0x00ce73,coop_item_update_observe),"earned armor pixels reuse the actual native-world update observer");
  check(X2CoopContextSelect(&coop_context,g_ram,x),"original armor reference projects its actual X owner");coop_context.anchor=(uint8_t)x;
  check(X2CoopRuntimeDetach(),"earned armor reference uses original single-player drawing");X2CoopControllerSetRoutingEnabled(true);
  unsigned reference=coop_armor_visual_sample(x,0,true);
  check(reference || (getenv("MMX2_ARMOR_NATIVE_PIXELS") && (g_ram[0x1fd0]&1) && g_ram[X2_COOP_BODY+0x16]==0x18),"actual original renderer draws its earned auxiliary armor or native head body group");
  check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets) && RtlLoadSnapshotFromMemory(saved,n),"original armor reference restores the actual co-op acquisition");
  check(coop_armor_visual_sample(x,1,false)==reference,"native capsule completion retains its earned armor draw requests");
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
