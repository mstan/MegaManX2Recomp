/* VIS-018: real native edge positions / completed Select departure. Reuse
 * the accepted native scanout and display-only body-removal controls. */
static unsigned coop_clip_seen,coop_clip_bad;
static void coop_clip_picture(unsigned side,unsigned facing,bool absent) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap),*ram=malloc(0x20000);
  check(saved && ram,"native clipping comparison allocates");size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n,"actual native clipping frame saves");
  uint32_t *pic[6];PpuExtraObject planes[6];unsigned widths[6],lefts[6],found[6];uint16_t expected[128*128];
  unsigned zero=coop_context.players[0].character==X2_COOP_ZERO?0:1;
  if(!absent) {
    check(X2ZeroAssetsRenderPose(coop_zero_assets,coop_context.players[zero].zero_animation.pose,facing!=0,expected,128),"clipping has an independent original X3 body source");
    for(unsigned i=0;i<128*128;++i)check(!(expected[i]&32768) || (expected[i]&32767)!=0x7c1f,"display-control backdrop differs from every actual Zero pixel");
  }
  for(unsigned lane=0;lane<6;++lane) {
    check(RtlLoadSnapshotFromMemory(saved,n),"clipping controls restore the identical native frame");
    bool wide=lane==1 || lane>=4;check(X2Display_SetFixedAspect(wide?"21:9":"native"),"clipping uses supported native and wide views");
    memcpy(ram,g_ram,0x20000);PreparePpuFrame();MmxBeginFrame(0);planes[lane]=(PpuExtraObject){0};
    PpuClearOverlayBindings(g_ppu);PpuClearOverlayCaptures(g_ppu);
    uint16_t oam[256],backdrop=g_ppu->cgram[0];memcpy(oam,g_ppu->oam,sizeof(oam));
    if(lane>=2) {
      check(PPU_objSize(g_ppu)==0,"native8/16-pixel objects have a fully hidden224..239 band");
      for(unsigned i=0;i<128;++i)g_ppu->oam[i*2]=(g_ppu->oam[i*2]&255)|0xe000;
      g_ppu->cgram[0]=0x7c1f;
    }
    found[lane]=coop_overlap_visual_draw(lane<2?0:lane&1?5:4,&planes[lane]);
    memcpy(g_ppu->oam,oam,sizeof(oam));g_ppu->cgram[0]=backdrop;
    check(!memcmp(ram,g_ram,0x20000),"native clipping presentation controls preserve all guest RAM");
    widths[lane]=256+2*g_ppu->extraLeftRight;lefts[lane]=g_ppu->extraLeftRight;
    check(widths[lane]==(wide?448u:256u),"clipping uses the actual native or21:9 framebuffer");
    check(found[lane]==!absent,"native visibility and completed withdrawal determine actual Zero plane presence");
    if(!absent)for(unsigned y=0;y<128;++y)check(!memcmp(planes[lane].pixels+y*planes[lane].stride,expected+y*128,128*sizeof(uint16_t)),"actual clipped plane retains independently imported X3 pixels/facing");
    pic[lane]=malloc((size_t)widths[lane]*224*4);check(pic[lane]!=NULL,"native clipping pixels allocate");
    for(unsigned y=0;y<224;++y)memcpy(pic[lane]+(size_t)y*widths[lane],g_ppu->renderBuffer+(size_t)y*g_ppu->renderPitch,widths[lane]*4);
  }
  unsigned center=0,changed[2]={0},outside[2]={0},gutter=0,cut=0;
  /* Both approved HUD anchors move outward: personal bars at8..79 and
   * the original boss bar at232..247. Their world pixels are separate. */
  for(unsigned y=0;y<224;++y)for(unsigned x=0;x<256;++x)if(!(y<96 && ((x>=8 && x<80) || (x>=232 && x<248))))center+=pic[0][y*256+x]!=pic[1][y*448+x+lefts[1]];
  for(unsigned view=0;view<2;++view) {
    unsigned a=2+view*2,b=a+1,w=widths[a],left=lefts[a];const PpuExtraObject *z=&planes[a];
    for(unsigned y=0;y<224;++y)for(unsigned x=0;x<w;++x)if(pic[a][y*w+x]!=pic[b][y*w+x]) {
      ++changed[view];int sx=(int)x-(int)left-z->x,sy=(int)y-z->y;
      bool opaque=found[a] && sx>=0 && sx<128 && sy>=0 && sy<128 && (z->pixels[sy*z->stride+sx]&32768);
      outside[view]+=!opaque;if(view && (x<left || x>=left+256))++gutter;
    }
  }
  if(!absent)for(unsigned y=0;y<128;++y)for(unsigned x=0;x<128;++x)if(expected[y*128+x]&32768) {
    int px=planes[0].x+(int)x,py=planes[0].y+(int)y;
    cut+=py>=0 && py<224 && (side?px>=256:px<0);
  }
  printf("Native clipping decision: roster=%u side=%u facing=%u absent=%u plane=%d,%d native_cut=%u changed=%u/%u gutters=%u outside=%u/%u center_diff=%u\n",coop_context.players[0].character,side,facing,absent,planes[0].x,planes[0].y,cut,changed[0],changed[1],gutter,outside[0],outside[1],center);
  const char *prefix=getenv("MMX2_CLIP_VISUAL_PICTURE");
  if(prefix && !absent && !side)for(unsigned lane=0;lane<2;++lane) {
    char path[1024];check(snprintf(path,sizeof(path),"%s.r%u-f%u-%s.ppm",prefix,coop_context.players[0].character,facing,lane?"wide":"native")<(int)sizeof(path),"clipping picture path fits");
    FILE *f=fopen(path,"wb");check(f!=NULL,"actual native clipping picture opens");fprintf(f,"P6\n%u 224\n255\n",widths[lane]);
    for(unsigned y=0;y<224;++y)for(unsigned x=0;x<widths[lane];++x) {uint32_t c=pic[lane][y*widths[lane]+x];uint8_t rgb[3]={c>>16,c>>8,c};fwrite(rgb,1,3,f);}fclose(f);
  }
  if(!absent)check(cut && changed[0] && changed[1] && gutter,"actual native edge clips opaque Zero pixels that remain visible in the wide gutter");
  if(center || outside[0] || outside[1] || (absent && (changed[0] || changed[1])))coop_clip_bad|=1u<<coop_context.players[0].character;
  PpuClearOverlayBindings(g_ppu);PpuClearOverlayCaptures(g_ppu);
  check(RtlLoadSnapshotFromMemory(saved,n),"clipping comparison restores actual simulation after display controls");X2Display_SetFixedAspect(NULL);
  coop_combat_replay("actual clipped or absent body retains canonical rollback");
  for(unsigned lane=0;lane<6;++lane)free(pic[lane]);free(ram);free(saved);
}
static void coop_clip_visual_check(const void *ready,size_t n) {
  unsigned zero=coop_context.players[0].character==X2_COOP_ZERO?0:1;
  for(unsigned facing=0;facing<2;++facing)for(unsigned side=0;side<2;++side) {
    check(RtlLoadSnapshotFromMemory(ready,n),"native clipping restores the qualified fixed boss room");
    unsigned cx=coop_word(g_ram+0x1e5d),cy=coop_word(g_ram+0x1e60);
    check(coop_word(g_ram+0x1e66)==cx && coop_word(g_ram+0x1e68)==cx,"clipping uses actual fixed native camera bounds");
    for(unsigned tick=0;tick<4;++tick) {for(unsigned p=0;p<2;++p)coop_hurt_body(p)[0x28]=128;frame((facing?SNES_PAD_LEFT:SNES_PAD_RIGHT)|((facing?SNES_PAD_LEFT:SNES_PAD_RIGHT)<<12));}
    for(unsigned tick=0;tick<3;++tick) {
      for(unsigned p=0;p<2;++p) {
        uint8_t *b=coop_hurt_body(p);unsigned x=cx+(p==zero?(side?248:8):(side?24:232));
        coop_place(b,x,cy+175);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x28]=128;
      }
      frame(0);
    }
    const uint8_t *b=coop_hurt_body(zero);
    printf("Native clipping prerequisite: roster=%u side=%u facing=%u body=%u,%u camera=%u,%u action=%02x/%02x visible=%02x pose=%u\n",coop_context.players[0].character,side,facing,coop_word(b+5),coop_word(b+8),coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),b[2],b[3],b[14],coop_context.players[zero].zero_animation.pose);
    unsigned flip=(b[0x11]>>6)&1;
    check(coop_context.players[zero].status==X2_COOP_ALIVE && b[14] && !coop_context.players[zero].transport.phase && flip==(facing==0),"actual native edge update retains visible original Zero with the requested facing");
    coop_clip_picture(side,flip,false);
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"hidden-body check restores the same living native room");
  unsigned held=0;for(;held<180 && coop_context.players[zero].status==X2_COOP_ALIVE;++held) {for(unsigned p=0;p<2;++p)coop_hurt_body(p)[0x28]=128;frame(SNES_PAD_SELECT<<(zero*12));}
  unsigned beam=0;for(;beam<180 && coop_context.players[zero].transport.phase;++beam) {coop_hurt_body(zero^1)[0x28]=128;frame(0);}
  frame(0);check(held<180 && beam<180 && coop_context.players[zero].status==X2_COOP_ABSENT && coop_context.players[zero^1].status==X2_COOP_ALIVE,"actual Select withdrawal and completed native beam supply the hidden body");
  coop_clip_picture(0,0,true);coop_clip_seen|=1u<<coop_context.players[0].character;
  check(RtlLoadSnapshotFromMemory(ready,n),"clipping and hidden-body check restores original native room");
}
