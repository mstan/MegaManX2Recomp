/* DMG-011: one actual native spike cell, original X/Zero geometry controls.
 * Positions, injured HP and initial velocity prepare contact only. */
static unsigned coop_spike_seen,coop_spike_bad;
static bool coop_spike_clear(unsigned x,unsigned y) {
  for(int dy=-26;dy<=16;++dy)for(int dx=-6;dx<=6;dx+=6) {
    int type=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,(int)x+dx,(int)y+dy);
    if(type<0 || type>=0x33)return false;
  }
  return true;
}
static void coop_spike_contact_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *ready=malloc(cap);
  check(ready!=NULL,"native spike comparison source allocates");
  size_t n=RtlSaveSnapshotToMemory(ready,cap);check(n,"native loaded spike scene saves");
  unsigned wanted=0x3f,sx=0,sy=0,best=~0u,origin_x=coop_word(g_ram+X2_COOP_BODY+5),origin_y=coop_word(g_ram+X2_COOP_BODY+8);
  unsigned left=coop_word(g_ram+0x1e66),right=coop_word(g_ram+0x1e68)+256;
  unsigned top=coop_word(g_ram+0x1e6a),bottom=coop_word(g_ram+0x1e6c)+224,cells=0;
  if(right>8192)right=8192;if(bottom>8192)bottom=8192;
  /* One bounded loaded-stage search, never a whole-game content inventory. */
  for(unsigned y=(top+63)&~15u;y+16<bottom;y+=16)for(unsigned x=(left+31)&~15u;x+48<right;x+=16) {
    unsigned px=x+8;
    if(X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,px,y)!=(int)wanted)continue;
    ++cells;
    if(!coop_spike_clear(px,y-29) || !coop_spike_clear(px+32,y-48))continue;
    unsigned distance=(unsigned)(abs((int)px-(int)origin_x)+abs((int)y-(int)origin_y));
    if(distance<best) {best=distance;sx=px;sy=y;}
  }
  printf("Native spike prerequisite: roster=%u class=%02x xy=%u,%u loaded_bounds=%u..%u/%u..%u cells=%u distance=%u\n",coop_context.players[0].character,wanted,sx,sy,left,right,top,bottom,cells,best);
  check(sx && sy,"existing loaded native scene contains one actual spike cell with clear body approaches");
  for(unsigned seat=0;seat<2;++seat) {
    unsigned damage[3][2]={{0}},fatal[3][2]={{0}},ys[3][2]={{0}};
    for(unsigned lane=0;lane<3;++lane)for(unsigned contact=0;contact<2;++contact) {
      check(RtlLoadSnapshotFromMemory(ready,n),"spike lane restores identical authored terrain and living roster");
      bool stock=lane<2;uint8_t source_body[X2_COOP_BODY_BYTES];memcpy(source_body,coop_hurt_body(seat),sizeof(source_body));
      X2ZeroGeometry shape={0};
      if(stock) {
        check(X2CoopRuntimeDetach(),"spike control uses original native player execution");
        check(X2ZeroGeometryInit(&shape,g_snes->cart->rom,g_snes->cart->romImageSize) && X2ZeroGeometrySelect(&shape,lane==1),"spike control selects native X or independently imported Zero geometry");
        memcpy(g_ram+X2_COOP_BODY,source_body,sizeof(source_body));X2CoopControllerSetRoutingEnabled(true);
      }
      unsigned lives=g_ram[0x1fb3];uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      coop_place(b,sx,sy-(contact?16:29));memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x27]=133;b[0x28]=0;
      uint8_t reserve[2][X2_COOP_ENERGY_BYTES];
      if(!stock) {
        uint8_t *peer=coop_hurt_body(seat^1);coop_place(peer,sx+32,sy-48);memcpy(peer+0x22,peer+5,2);memcpy(peer+0x24,peer+8,2);memset(peer+0x1a,0,4);peer[4]=peer[7]=0;peer[0x27]=137;peer[0x28]=128;
        X2CoopContextCapture(&coop_context,g_ram);for(unsigned p=0;p<2;++p)memcpy(reserve[p],coop_context.players[p].energy,X2_COOP_ENERGY_BYTES);
      }
      memset(coop_spike_fatal_samples,0,sizeof(coop_spike_fatal_samples));coop_spike_observing=true;
      unsigned tick=0;
      for(;tick<(contact?32u:1u);++tick) {
        coop_charged_native_frame(0,8);b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
        if((b[0x27]&127)<5)break;
      }
      coop_spike_observing=false;damage[lane][contact]=5-(b[0x27]&127);fatal[lane][contact]=coop_spike_fatal_samples[stock?0:seat];ys[lane][contact]=coop_word(b+8);
      printf("Native spike contact: roster=%u seat=%u lane=%u contact=%u tick=%u xy=%u,%u native_fatal_damage=%u damage=%u action=%02x/%02x status=%u/%u lives=%u/%u camera=%u,%u locks=%02x/%02x\n",coop_context.players[0].character,seat,lane,contact,tick,coop_word(b+5),coop_word(b+8),fatal[lane][contact],damage[lane][contact],b[2],b[3],coop_context.players[seat].status,coop_context.players[seat^1].status,g_ram[0x1fb3],lives,coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),g_ram[0x1f24],g_ram[0x1f2b]);
      if(stock) {
        check(contact?(fatal[lane][contact] && damage[lane][contact]):!damage[lane][contact],"original spike response has actual native damage and a clear negative contact control");
        check(X2ZeroGeometrySelect(&shape,false) && X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"spike reference restores ordinary co-op attachment");
      } else {
        X2CoopContextCapture(&coop_context,g_ram);bool resources=g_ram[0x1fb3]==lives && (coop_hurt_body(seat^1)[0x27]&127)==9 && coop_context.players[seat^1].status==X2_COOP_ALIVE;
        for(unsigned p=0;p<2;++p)resources=resources && !memcmp(reserve[p],coop_context.players[p].energy,X2_COOP_ENERGY_BYTES);
        unsigned ref=coop_context.players[seat].character==X2_COOP_ZERO?1:0,bit=1u<<(coop_context.players[0].character*2+seat);
        bool match=resources && damage[lane][contact]==damage[ref][contact] && (contact?fatal[lane][contact]>0:!fatal[lane][contact]) && ys[lane][contact]==ys[ref][contact];
        if(contact && damage[ref][contact]==5)match=match && coop_context.players[seat].status==X2_COOP_FALLEN;
        if(!match)coop_spike_bad|=bit;if(contact)coop_spike_seen|=bit;
        coop_combat_replay("actual spike contact/control retains each victim and canonical rollback");
      }
    }
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"spike comparison restores original authored scene");free(ready);
}
