/* VIS-017/G070: actual supported raster settings and extra presentation calls. */
static uint64_t coop_render_picture_hash(void) {
  unsigned width=256+g_ppu->extraLeftRight*2;uint64_t hash=UINT64_C(1469598103934665603);
  for(unsigned y=0;y<224;++y)for(unsigned x=0;x<width;++x){uint32_t pixel;memcpy(&pixel,g_ppu->renderBuffer+(size_t)y*g_ppu->renderPitch+x*4,4);hash=(hash^(pixel&0xffffff))*UINT64_C(1099511628211);}
  return hash;
}
static void coop_render_cpu_sample(uint64_t out[16]) {
  uint64_t v[]={g_cpu.A,g_cpu.X,g_cpu.Y,g_cpu.S,g_cpu.D,g_cpu.DB,g_cpu.PB,g_cpu.P,g_cpu._flag_N,g_cpu._flag_Z,g_cpu._flag_C,g_cpu._flag_I,g_cpu._flag_V,g_cpu._flag_D,g_cpu.master_cycles,interp_bridge_lle_resume_pc()};memcpy(out,v,sizeof(v));
}
static void coop_render_replay_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap),*start=malloc(cap),*expected=malloc(cap),*actual=malloc(cap);
  check(source && start && expected && actual,"renderer future buffers allocate");size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"renderer future source saves");
  /* Guard the exact netplay boundary: presentation-only PPU history is
   * excluded even inside a title's execution chunk, guest OAM port state is
   * retained, and the full local residue still restores the same picture. */
  PpuRollbackResidue original={0},changed,restored={0};ppu_rb_residue_get(g_ppu,&original);changed=original;
  size_t pn=RtlNetplaySnapshotToMemory(expected,cap);check(pn,"renderer canonical boundary source saves");
  changed.wsOamMotionLastLine=123;changed.wsOamMotionX[20]^=17;changed.wsOamMotionSig[20]^=0x12345678;
  changed.wsOamMotionSeen[2]^=16;changed.wsOamMotionGrace[20]^=3;ppu_rb_residue_set(g_ppu,&changed);
  size_t qn=RtlNetplaySnapshotToMemory(actual,cap);check(qn,"renderer presentation-only variation saves");
  same(expected,RtlNetplaySnapshotHashedBytes(pn),actual,RtlNetplaySnapshotHashedBytes(qn),"presentation-only history never changes the canonical guest checksum prefix");
  check(RtlRollbackLoadFromMemory(actual,qn),"complete netplay snapshot restores its actual local presentation residue");
  ppu_rb_residue_get(g_ppu,&restored);
  check(!memcmp(&restored,&changed,sizeof(changed)),"canonicalization preserves exact local PPU history and OAM port restoration");
  changed.oamBuffer^=1;ppu_rb_residue_set(g_ppu,&changed);
  qn=RtlNetplaySnapshotToMemory(actual,cap);
  check(qn && RtlNetplaySnapshotHashedBytes(pn)==RtlNetplaySnapshotHashedBytes(qn) &&
      memcmp(expected,actual,RtlNetplaySnapshotHashedBytes(pn)),"guest-visible OAM write-port changes remain in the canonical checksum");
  check(RtlLoadSnapshotFromMemory(source,n),"renderer boundary check restores its untouched native source");
  int prior=snesrecomp_desktop_new_renderer();
  static const char *aspects[]={"native","native","16:9"};static const unsigned renderer[]={0,1,1},width[]={256,256,342};
  for(unsigned item=0;item<4;++item) {
    bool stock=!item;unsigned mode=stock?0:item-1;if(stock && coop_context.players[0].character!=X2_COOP_X)continue;
    check(RtlLoadSnapshotFromMemory(source,n),"renderer profile restores the actual native source");
    if(stock){check(X2CoopContextSelect(&coop_context,g_ram,0),"renderer original control selects native X");coop_context.anchor=0;check(X2CoopRuntimeDetach(),"renderer original control uses actual single-player code");}
    snesrecomp_desktop_set_new_renderer(renderer[mode]);check(X2Display_SetFixedAspect(aspects[mode]),"renderer profile uses a supported actual view");
    for(unsigned settle=0;settle<4;++settle)frame(0);
    check(((g_ppu->renderFlags&kPpuRenderFlags_NewRenderer)!=0)==renderer[mode] && 256+g_ppu->extraLeftRight*2==width[mode],"actual native scanout selects the required renderer and width");
    size_t sn=RtlSaveSnapshotToMemory(start,cap);check(sn,"actual renderer profile start saves");size_t en=0;uint64_t pixels=0,cpu_expected[16];uint8_t ram_expected[0x20000];
    for(unsigned branch=0;branch<2;++branch) {
      check(RtlLoadSnapshotFromMemory(start,sn),"redraw-count branch restores the same actual native start");
      for(unsigned tick=0;tick<16;++tick) {
        unsigned pad=SNES_PAD_Y|(tick<8?SNES_PAD_RIGHT:0);frame(pad|(pad<<12));
        if(branch)for(unsigned draw=0;draw<=tick%3;++draw)X2DrawPpuFrame();
      }
      check(stock?(g_ram[X2_COOP_BODY+0x27]&127):(coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE),"renderer replay retains its living actors");
      uint64_t picture=coop_render_picture_hash();
      if(!branch){en=RtlNetplaySnapshotToMemory(expected,cap);check(en,"baseline native renderer future saves");pixels=picture;memcpy(ram_expected,g_ram,sizeof(ram_expected));coop_render_cpu_sample(cpu_expected);}
      else {
        size_t an=RtlNetplaySnapshotToMemory(actual,cap);check(an,"extra-redraw native future saves");
        size_t eb=RtlNetplaySnapshotHashedBytes(en),ab=RtlNetplaySnapshotHashedBytes(an),first=0;
        while(first<eb && first<ab && expected[first]==actual[first])++first;
        bool canonical=eb==ab && first==eb;uint64_t cpu_actual[16];coop_render_cpu_sample(cpu_actual);
        printf("Native renderer future decision: stock=%u roster=%u renderer=%u width=%u steps=16 extra=1..3 canonical=%u first_diff=%zu bytes=%zu/%zu RAM=%u CPU_sample=%u pixels=%016llx/%016llx\n",stock,coop_context.players[0].character,renderer[mode],width[mode],canonical,first,eb,ab,!memcmp(ram_expected,g_ram,sizeof(ram_expected)),!memcmp(cpu_expected,cpu_actual,sizeof(cpu_expected)),(unsigned long long)pixels,(unsigned long long)picture);
        const char *prefix=getenv("MMX2_RENDER_DIFF");
        if(prefix && !canonical)for(unsigned side=0;side<2;++side){char path[1024];check(snprintf(path,sizeof(path),"%s.s%u-r%u-m%u.%s.sav",prefix,stock,coop_context.players[0].character,mode,side?"extra":"base")<(int)sizeof(path),"renderer diagnostic path fits");FILE *f=fopen(path,"wb");size_t bytes=side?an:en;check(f && fwrite(side?actual:expected,1,bytes,f)==bytes && fclose(f)==0,"renderer diagnostic retains the actual differing native state");}
        same(expected,eb,actual,ab,"extra redraws preserve the actual native canonical future");check(picture==pixels,"extra redraws preserve the actual final gameplay pixels");
      }
    }
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"renderer original control restores its co-op attachment");
  }
  snesrecomp_desktop_set_new_renderer(prior);check(X2Display_SetFixedAspect(NULL),"renderer future restores adaptive view");
  check(RtlLoadSnapshotFromMemory(source,n),"renderer future restores its untouched native source");PreparePpuFrame();free(source);free(start);free(expected);free(actual);
}
