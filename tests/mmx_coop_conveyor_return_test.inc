/* OBJ-012: one authored37/38 floor, native motion, actual Select return.
 * 08:D557/D565 ->D573 adds signed0.5px to the supported body once. */
static unsigned coop_conveyor_x,coop_conveyor_y,coop_conveyor_type;
static unsigned coop_conveyor_x24(const uint8_t *b) {return b[4]|(unsigned)b[5]<<8|(unsigned)b[6]<<16;}
static void coop_conveyor_protect(bool stock) {
  for(unsigned p=0;p<(stock?1u:2u);++p)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(p))[0x28]=128;
}
static bool coop_conveyor_site(void) {
  /* The already loaded stage1 map is authoritative. Stop at the first clear
   * representative span; do not inventory routes or create terrain. */
  for(int y=256;y<2048;y+=16)for(int x=96;x<5280;x+=16) {
    int type=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,x,y);
    if(type!=0x37 && type!=0x38)continue;
    bool clear=true;
    for(int dx=-80;dx<=80;dx+=16) {
      if(X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,x+dx,y)!=type)clear=false;
      for(int dy=1;dy<=48;dy+=8)if(X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,x+dx,y-dy)!=0)clear=false;
    }
    if(clear){coop_conveyor_x=(unsigned)x;coop_conveyor_y=(unsigned)y;coop_conveyor_type=(unsigned)type;return true;}
  }
  return false;
}
static void coop_conveyor_hold(unsigned input) {
  /* Hold only the survivor's source position while preparing the long beam.
   * The absent/returning body, native support and lifecycle stay untouched. */
  for(unsigned seat=0;seat<2;++seat)if(coop_context.players[seat].status==X2_COOP_ALIVE && !coop_context.players[seat].transport.phase) {
    uint8_t *b=coop_hurt_body(seat);coop_place(b,coop_conveyor_x,coop_conveyor_y-16);b[0x28]=128;
  }
  frame(input);
}
static void coop_conveyor_motion(bool stock,unsigned updates,const char *label) {
  int expected=coop_conveyor_type==0x38?128:-128;
  unsigned start[2]={0};for(unsigned p=0;p<(stock?1u:2u);++p)start[p]=coop_conveyor_x24(stock?g_ram+X2_COOP_BODY:coop_hurt_body(p));
  for(unsigned tick=0;tick<updates;++tick) {
    coop_conveyor_protect(stock);coop_charged_native_frame(0,1);
    for(unsigned p=0;p<(stock?1u:2u);++p) {
      const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(p);
      int delta=(int)coop_conveyor_x24(b)-(int)start[p];
      if(delta!=expected*(int)(tick+1) || !(b[0x2b]&4)) {
        printf("Native conveyor motion mismatch: stock=%u label=%s seat=%u tick=%u delta=%d expected=%d ground=%02x action=%02x/%02x xy=%u,%u\n",stock,label,p,tick,delta,expected*(int)(tick+1),b[0x2b],b[2],b[3],coop_word(b+5),coop_word(b+8));
        check(false,"authored conveyor advances each actually supported body by its original signed half-pixel once");
      }
    }
  }
  printf("Native conveyor motion: roster=%u stock=%u phase=%s type=%02x updates=%u delta=%d bodies=%u\n",coop_context.players[0].character,stock,label,coop_conveyor_type,updates,expected*(int)updates,stock?1:2);
}
static void coop_conveyor_return_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap),*ready=malloc(cap);
  check(source && ready,"native conveyor checkpoints allocate");size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"native conveyor source saves");
  check(coop_conveyor_site(),"original loaded stage1 has a clear authored37/38 conveyor span");
  unsigned x=coop_conveyor_x,y=coop_conveyor_y,cx=x-128,cy=y-176;
  printf("Native conveyor source: roster=%u stage=%u xy=%u,%u type=%02x camera=%u,%u\n",coop_context.players[0].character,g_ram[0x1fad],x,y,coop_conveyor_type,cx,cy);
  /* Bypass traversal only. Actual map/type, support, force, join and return
   * results are never supplied. Keep one bounded original viewport. */
  coop_place(g_ram+0x1e58,cx,cy);
  const unsigned at[]={0x1e7a,0x1e7c,0x1e66,0x1e68,0x1e6a,0x1e6c};
  const unsigned value[]={cx,cy,cx,cx,cy,cy};
  for(unsigned i=0;i<6;++i){g_ram[at[i]]=(uint8_t)value[i];g_ram[at[i]+1]=(uint8_t)(value[i]>>8);}
  for(unsigned p=0;p<2;++p) {
    uint8_t *b=coop_hurt_body(p);coop_place(b,x,y-32);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x28]=128;
  }
  check(interp_bridge_add_pre_opcode_hook(0x00ce73,coop_item_update_observe),"conveyor reuses native world observation");
  for(unsigned tick=0;tick<24;++tick){coop_conveyor_protect(false);coop_charged_native_frame(0,1);}
  for(unsigned p=0;p<2;++p)check(coop_context.players[p].status==X2_COOP_ALIVE && (coop_hurt_body(p)[0x2b]&4),"both bodies acquire real native conveyor support");
  size_t rn=RtlSaveSnapshotToMemory(ready,cap);check(rn,"genuinely supported conveyor source saves");
  unsigned xs=coop_context.players[0].character==X2_COOP_X?0:1;
  check(X2CoopContextSelect(&coop_context,g_ram,xs),"original conveyor control projects X");coop_context.anchor=(uint8_t)xs;
  check(X2CoopRuntimeDetach(),"conveyor reference executes original single-player code");X2CoopControllerSetRoutingEnabled(true);
  coop_conveyor_motion(true,20,"original");
  check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets) && RtlLoadSnapshotFromMemory(ready,rn),"conveyor comparison restores both original co-op bodies");
  coop_conveyor_motion(false,20,"both");coop_combat_replay("native conveyor motion and both body futures retain rollback");
  for(unsigned seat=0;seat<2;++seat) {
    check(RtlLoadSnapshotFromMemory(ready,rn),"conveyor return restores both actually supported bodies");
    unsigned lives=g_ram[0x1fb3],held=0;uint8_t energy[2][X2_COOP_ENERGY_BYTES];
    for(unsigned p=0;p<2;++p){unsigned owner=coop_context.current;check(X2CoopContextSelect(&coop_context,g_ram,p),"conveyor return captures personal reserve");X2CoopContextCapture(&coop_context,g_ram);memcpy(energy[p],coop_context.players[p].energy,X2_COOP_ENERGY_BYTES);check(X2CoopContextSelect(&coop_context,g_ram,owner),"conveyor reserve capture restores owner");}
    for(;held<180 && coop_context.players[seat].status==X2_COOP_ALIVE;++held)coop_conveyor_hold(SNES_PAD_SELECT<<(seat*12));
    check(held<180 && coop_context.players[seat].status==X2_COOP_ABSENT,"actual held Select withdraws the requested conveyor rider");
    for(unsigned tick=0;tick<160 && coop_context.players[seat].transport.phase;++tick)coop_conveyor_hold(0);
    check(!coop_context.players[seat].transport.phase,"native departure beam finishes over the authored conveyor");
    coop_conveyor_hold(0);coop_conveyor_hold(SNES_PAD_SELECT<<(seat*12));
    printf("Native conveyor return admission: roster=%u seat=%u held=%u status=%u phase=%u owner=%u\n",coop_context.players[0].character,seat,held,coop_context.players[seat].status,coop_context.players[seat].transport.phase,coop_context.anchor);
    check(coop_context.players[seat].status==X2_COOP_ALIVE && coop_context.players[seat].transport.phase==4,"real Select requests a safe arrival onto the original conveyor");
    coop_combat_replay("actual conveyor arrival beam retains rollback");
    unsigned beam=0;for(;beam<180 && coop_context.players[seat].transport.phase;++beam)coop_conveyor_hold(0);
    check(beam<180 && coop_context.players[seat].status==X2_COOP_ALIVE && coop_hurt_body(seat)[0xe] && g_ram[0x1fb3]==lives,"actual conveyor return restores a visible living body without a life charge");
    for(unsigned p=0;p<2;++p) {
      const uint8_t *b=coop_hurt_body(p);unsigned fx=coop_word(b+5),fy=coop_word(b+8)+16;
      printf("Native conveyor return support: roster=%u returned=%u seat=%u beam=%u xy=%u,%u ground=%02x type=%02x\n",coop_context.players[0].character,seat,p,beam,fx,fy-16,b[0x2b],X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,fx,fy));
      check((b[0x2b]&4) && X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,fx,fy)==(int)coop_conveyor_type,"returned and surviving bodies actually stand on original conveyor tiles");
      check(!memcmp(energy[p],coop_context.players[p].energy,X2_COOP_ENERGY_BYTES),"conveyor return preserves both personal reserves");
    }
    coop_conveyor_motion(false,16,"returned");coop_combat_replay("returned conveyor riders and native motion retain rollback");
  }
  check(RtlLoadSnapshotFromMemory(source,n),"conveyor qualification restores the original source stage");free(source);free(ready);
}
