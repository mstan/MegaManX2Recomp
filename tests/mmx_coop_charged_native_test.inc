/* VIS-011: original Cx4/OAM/live-VRAM readback, without private art decoding.
 * Select an actual charge duration/facing without supplying charge results. */
#include "x2_coop_hud.h"
enum { COOP_NATIVE_SHOT_PIXELS=256*128,COOP_NATIVE_SHOT_FRAMES=96 };
static uint16_t coop_native_charged_pixels[COOP_NATIVE_SHOT_FRAMES][COOP_NATIVE_SHOT_PIXELS];
static uint8_t coop_native_charged_pose[COOP_NATIVE_SHOT_FRAMES][64];
static uint8_t coop_native_charged_all[COOP_NATIVE_SHOT_FRAMES][9][64];
/* Group54's first follow-up poses use native OBJ tiles30..37/40..47 after the
 * actual main/child tile bases. Retain only that bounded first-diff source. */
static uint8_t coop_native_followup_tiles[COOP_NATIVE_SHOT_FRAMES][16*32];
static uint16_t coop_native_followup_colors[COOP_NATIVE_SHOT_FRAMES][16];
/* The retained first group54/03 failure is tick41. Keep its actual native
 * submitted primitives, independently of current-body model equality. */
static uint16_t coop_native_followup_oam[256];
static uint8_t coop_native_followup_high[32];
static unsigned coop_native_charged_missing,coop_native_charged_x,coop_native_charged_y;
static unsigned coop_native_charged_cost;
static unsigned coop_native_charged_cancel_weapon;
static unsigned coop_native_charge_withdraw_seen;
static uint16_t coop_native_charge_held_pixels[COOP_NATIVE_SHOT_PIXELS];
static uint8_t coop_native_charge_held_aux[32];
static bool coop_charged_native_ready(const uint8_t *body,unsigned weapon) {
  /* Original08:B837..B856 rejects charged Wheel while35 or7D is nonzero.
   * Its first normal Wheel can still be in the actual retirement animation
   * at clockC8 (07:8873 decrements35). Keep holding within the existing600
   * update bound until native retirement makes the charged cast eligible. */
  if(weapon==8 && (body[0x35] || body[0x7d]))return false;
  /* Native Silk's held collector stays at8C/08, independently observed in
   * the original control and retained friendly-fire runs. C8 is not its
   * frame-boundary release prerequisite. Do not supply either clock. */
  return weapon==6?body[0x57]>=140 && body[0x58]>=8:body[0x57]>=200;
}
static unsigned coop_charged_native_weapon(void) {
  const char *v=getenv("MMX2_CHARGED_NATIVE_WEAPON");unsigned weapon=v?(unsigned)atoi(v):0;
  check(weapon<=16 && !(weapon&1),"native charged reference selects a supported original weapon");return weapon;
}
static void coop_charged_native_inventory(unsigned weapon) {
  if(!weapon)return;
  /* Unlock and reserve are prerequisites. Actual selection, held/released Fire,
   * original projectile allocation, descriptors and PPU output stay native. */
  g_ram[X2_COOP_ENERGY+weapon-2]=0;g_ram[X2_COOP_ENERGY+weapon-1]=0xdc;
  check(interp_bridge_add_pre_opcode_hook(0x00ce73,coop_item_update_observe),"charged special observes the existing native world boundary");
}
static unsigned coop_charged_native_frame(unsigned input,unsigned weapon) {
  if(!weapon){frame(input);return 1;}
  unsigned prior=coop_item_probe_slot,world=coop_world_updates,hardware=0;
  /* The earned machine can still be inside its original intro pipeline.
   * Preserve this helper's exact one-world/16-hardware-call gate; diagnose
   * a rejected original prerequisite before considering any setup change. */
  bool machine_diagnostic=getenv("MMX2_MACHINE_RIDER_PROBE")!=NULL;
  static const unsigned words[]={0x00d0,0x00d2,0x09d9,0x09da,0x09dd,0x09e0,0x09cc,
      0x1e5d,0x1e60,0x1e66,0x1e68,0x1e6e,0x1e70,0x1f18,0x1f24,0x1f26,0x1f28,0x1f2b,0x1f35,0x0040,0x1e58};
  uint16_t before[sizeof(words)/sizeof(words[0])]={0},parent_before[8]={0};
  unsigned parent=0,routing_before=0,resume_before=0,d_before=0,s_before=0;uint64_t master_before=0;
  unsigned a_before=0,x_before=0,y_before=0;uint8_t upload_before[13]={0};
  if(machine_diagnostic) {
    for(unsigned i=0;i<sizeof(words)/sizeof(words[0]);++i)before[i]=(uint16_t)coop_word(g_ram+words[i]);
    for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x61 && !g_ram[d+11]){parent=d;break;}
    if(parent) {parent_before[0]=(uint16_t)coop_word(g_ram+parent);parent_before[1]=(uint16_t)coop_word(g_ram+parent+2);
      parent_before[2]=(uint16_t)coop_word(g_ram+parent+5);parent_before[3]=(uint16_t)coop_word(g_ram+parent+8);
      parent_before[4]=(uint16_t)coop_word(g_ram+parent+0x20);parent_before[5]=(uint16_t)coop_word(g_ram+parent+0x35);parent_before[6]=g_ram[0x1f53];}
    routing_before=X2CoopControllerRoutingEnabled();resume_before=interp_bridge_lle_resume_pc();
    d_before=g_cpu.D;s_before=g_cpu.S;master_before=g_cpu.master_cycles;
    /* Native837B loads the ROM stream pointer10..12. 8405..8413 loads a
     * block byte count into X;83DF..83F9 advances Y/bank12 and decrements X.
     * 83EB/83FB wait for the actual2140 acknowledgement. PC/master cycles
     * alone cannot prove byte progress or justify extending this gate. */
    a_before=g_cpu.A;x_before=g_cpu.X;y_before=g_cpu.Y;memcpy(upload_before,g_ram+0x10,5);
    RtlApuLock();memcpy(upload_before+5,g_snes->apu->inPorts,4);memcpy(upload_before+9,g_snes->apu->outPorts,4);RtlApuUnlock();
  }
  coop_item_probe_slot=~0u;
  do {frame(input);++hardware;}while(coop_world_updates==world && hardware<16);
  coop_item_probe_slot=prior;
  if(coop_world_updates!=world+1) {
    if(machine_diagnostic) {
      /* Copy the live latches under their existing lock; never read the
       * guest bus, run SPC clocks or supply an acknowledgement to diagnose. */
      uint8_t upload_after[13];memcpy(upload_after,g_ram+0x10,5);
      RtlApuLock();memcpy(upload_after+5,g_snes->apu->inPorts,4);memcpy(upload_after+9,g_snes->apu->outPorts,4);RtlApuUnlock();
      printf("Native machine world-step rejection: delta=%u world=%u/%u hardware=%u pad=%03x slot=%04x routing=%u/%u attached=%u resume=%06x/%06x D=%04x/%04x S=%04x/%04x master=%llu/%llu\n",
          coop_world_updates-world,world,coop_world_updates,hardware,input,prior,routing_before,X2CoopControllerRoutingEnabled(),X2CoopRuntimeAttached(),
          resume_before,interp_bridge_lle_resume_pc(),d_before,g_cpu.D,s_before,g_cpu.S,(unsigned long long)master_before,(unsigned long long)g_cpu.master_cycles);
      printf("Native machine SPC byte-progress before/after: A=%04x/%04x X=%04x/%04x Y=%04x/%04x",a_before,g_cpu.A,x_before,g_cpu.X,y_before,g_cpu.Y);
      for(unsigned i=0;i<5;++i)printf(" %04x:%02x/%02x",0x10+i,upload_before[i],upload_after[i]);
      for(unsigned i=0;i<4;++i)printf(" in%u:%02x/%02x out%u:%02x/%02x",i,upload_before[5+i],upload_after[5+i],i,upload_before[9+i],upload_after[9+i]);putchar('\n');
      printf("Native machine world-step before/after words:");
      for(unsigned i=0;i<sizeof(words)/sizeof(words[0]);++i)printf(" %04x:%04x/%04x",words[i],before[i],coop_word(g_ram+words[i]));putchar('\n');
      if(parent)printf("Native machine world-step parent: slot=%04x live=%04x/%04x mode=%04x/%04x xy=%u,%u/%u,%u box=%04x/%04x timer35=%04x/%04x cannons=%u/%u\n",
          parent,parent_before[0],coop_word(g_ram+parent),parent_before[1],coop_word(g_ram+parent+2),parent_before[2],parent_before[3],
          coop_word(g_ram+parent+5),coop_word(g_ram+parent+8),parent_before[4],coop_word(g_ram+parent+0x20),parent_before[5],coop_word(g_ram+parent+0x35),parent_before[6],g_ram[0x1f53]);
      fflush(stdout);
    }
    check(false,"charged special samples one real native world update");
  }
  return hardware;
}
static void coop_charged_native_select(unsigned weapon,unsigned seat,bool stock) {
  if(!weapon)return;
  const uint8_t *body=stock || seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
  unsigned cycle=0;
  while(cycle++<10 && body[0x33]!=weapon) {
    coop_charged_native_frame(SNES_PAD_R<<((stock?0:seat)*12),weapon);
    for(unsigned tick=0;tick<3;++tick)coop_charged_native_frame(0,weapon);
  }
  printf("Native charged selection: stock=%u seat=%u requested=%u selected=%u command=%02x\n",stock,seat,weapon,body[0x33],body[0x67]);
  check(body[0x33]==weapon,"actual native shoulder input selects the charged weapon and its original palette");
}
static unsigned coop_charged_native_hold(void) {
  const char *v=getenv("MMX2_CHARGED_NATIVE_HOLD");unsigned n=v?(unsigned)atoi(v):201;
  check(n>=21 && n<=201,"native charged art selects a bounded real-input duration");return n;
}
static void coop_charged_native_armor(void) {
  if(getenv("MMX2_CHARGED_NATIVE_UNARMORED"))g_ram[0x1fd0]&=253;else g_ram[0x1fd0]|=2;
}
static unsigned coop_charged_native_face(void) {return getenv("MMX2_CHARGED_NATIVE_FACE")?64:0;}
static void coop_charged_source_sample(int seat) {
  const uint8_t *pool=seat<0 || (unsigned)seat==coop_context.current?g_ram+X2_COOP_SHOTS:coop_context.players[seat].shots;
  uint64_t hash=UINT64_C(1469598103934665603);
  for(unsigned i=0;i<X2_COOP_SHOT_BYTES;++i)hash=(hash^pool[i])*UINT64_C(1099511628211);
  printf("Native charged raw source: seat=%d pool=%016llx slot0_live=%u fraction=%02x pose=%02x shared_frame=%02x RNG=%04x\n",seat,(unsigned long long)hash,pool[0],pool[4],pool[0x17],g_ram[0x9cc],coop_word(g_ram+0x9d6));
}
static void coop_charged_followup_source(unsigned tick,unsigned seat) {
  const X2ShotArt *art=X2CoopRuntimeVisibleShotArt(seat);if(!art)return;
  unsigned different=0,colors=0;uint16_t palette[256];memcpy(palette,g_ppu->cgram,sizeof(palette));
  check(X2NativePalette(g_snes->cart->rom,g_snes->cart->romImageSize,0x40,48,palette),"follow-up provenance reads the actual private native Buster palette");
  for(unsigned i=0;i<sizeof(coop_native_followup_tiles[0]);++i){
    unsigned offset=i<8*32?0x30*32+i:0x40*32+i-8*32;
    unsigned before=coop_native_followup_tiles[tick][i],after=art->tiles[offset];
    if(before==after)continue;
    if(different<8)printf("Native charged used-tile first difference: roster=%u seat=%u tick=%u VRAM=%04x byte=%u original=%02x private=%02x\n",coop_context.players[0].character,seat,tick,0x6000+offset/2,i&1,before,after);
    ++different;
  }
  for(unsigned i=0;i<16;++i)if(coop_native_followup_colors[tick][i]!=palette[176+i]){
    if(colors<4)printf("Native charged used-palette difference: roster=%u seat=%u tick=%u entry=%u original=%04x private=%04x\n",coop_context.players[0].character,seat,tick,176+i,coop_native_followup_colors[tick][i],palette[176+i]);
    ++colors;
  }
  printf("Native charged first follow-up resource decision: roster=%u seat=%u tick=%u referenced_tile_bytes_different=%u palette_entries_different=%u\n",coop_context.players[0].character,seat,tick,different,colors);
  if(tick!=41)return;
  for(unsigned o=0;o<128;++o){
    unsigned xy=coop_native_followup_oam[o*2],ta=coop_native_followup_oam[o*2+1],tile=ta&255;
    if(((ta>>9)&7)!=3 || !((tile>=0x30 && tile<=0x37) || (tile>=0x40 && tile<=0x47)))continue;
    unsigned hi=coop_native_followup_high[o/4]>>(o%4*2),side=hi&2?16:8;
    int x=(int)((xy&255)|((hi&1)<<8)),y=xy>>8;if(x>=256)x-=512;if(y>=240)y-=256;
    if(y+(int)side<=0 || y>=224)continue;
    printf("Native follow-up submitted OAM: slot=%u xy=%d,%d side=%u tile=%02x attributes=%02x\n",o,x,y,side,tile,ta>>8);
  }
  const X2CoopContext *visible=X2CoopRuntimeVisibleContext();
  for(unsigned slot=0;slot<9;++slot){
    const uint8_t *before=coop_native_charged_all[tick][slot],*after=visible->players[seat].shots+slot*64;
    if((!before[0] || before[10]!=0x1d) && (!after[0] || after[10]!=0x1d))continue;
    printf("Native follow-up visible descriptor: slot=%u original=%u/%02x/%02x/%02x/%02x/%u,%u marker=%04x visible=%u/%02x/%02x/%02x/%02x/%u,%u marker=%04x\n",
        slot,before[0],before[14],before[0x16],before[0x17],before[0x18],coop_word(before+5),coop_word(before+8),
        coop_word(before+0x3e),after[0],after[14],after[0x16],after[0x17],after[0x18],coop_word(after+5),coop_word(after+8),coop_word(after+0x3e));
  }
  for(size_t i=0;i<g_ppu->extraObjectCount;++i){
    const PpuExtraObject *o=&g_ppu->extraObjects[i];
    if(X2CoopRuntimePrivateObjectOwner(o)!=(int)seat)continue;
    unsigned opaque=0;for(unsigned y=0;y<o->height;++y)for(unsigned x=0;x<o->width;++x)opaque+=(o->pixels[y*o->stride+x]&32768)!=0;
    printf("Native follow-up private primitive: oam=%u xy=%d,%d bounds=%u,%u priority=%u opaque=%u\n",o->oamSlot,o->x,o->y,o->width,o->height,o->priority,opaque);
  }
}
static void coop_charged_native_aux_sample(int seat) {
  const uint8_t *body=seat<0 || (unsigned)seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
  const uint8_t *aux=seat<0 || (unsigned)seat==coop_context.current?g_ram+X2_COOP_AUX:coop_context.players[seat].auxiliaries;
  printf("Native charged pre-emission body: stock=%u seat=%d charge=%u/%u/%u/%u/%u action=%u/%u effect=%02x/%02x xy=%u,%u\n",seat<0,seat,body[0x57],body[0x58],body[0x59],body[0x5a],body[0x5b],body[2],body[3],body[0x82],body[0x87],coop_word(body+5),coop_word(body+8));
  for(unsigned i=0;i<X2_COOP_AUX_BYTES;i+=32)if(aux[i])printf("Native charged owned auxiliary: stock=%u seat=%d slot=%u modes=%u/%u/%u kind=%02x/%02x visible=%02x group=%02x pose=%02x xy=%u,%u\n",seat<0,seat,i/32,aux[i+1],aux[i+2],aux[i+3],aux[i+10],aux[i+11],aux[i+14],aux[i+16],aux[i+17],coop_word(aux+i+5),coop_word(aux+i+8));
}
static unsigned coop_charged_grid_oam(uint16_t *out,int bx,int by,int seat,unsigned palettes,unsigned native_begin,unsigned native_end) {
  memset(out,0,COOP_NATIVE_SHOT_PIXELS*sizeof(*out));
  if(seat<0) {
    check(PPU_objSize(g_ppu)==0,"native charged oracle uses the original8/16 OBJ mode");
    unsigned first=PPU_objPriority(g_ppu)?(g_ppu->oamaddl&254):0;
    for(int rank=127;rank>=0;--rank) {
      unsigned o=(first+(unsigned)rank)&127;
      if(o<native_begin || o>=native_end)continue;
      unsigned xy=g_ppu->oam[o*2],ta=g_ppu->oam[o*2+1],attr=ta>>8;
      unsigned palette=(attr>>1)&7;if(!(palettes&(1u<<palette)))continue; /* Native shot/charge palettes; ordinary callers retain their body-local crop. */
      unsigned high=g_ppu->highOam[o/4]>>(o%4*2),side=high&2?16:8;
      int ox=(int)((xy&255)|((high&1)<<8)),oy=xy>>8;if(ox>=256)ox-=512;if(oy>=240)oy-=256;
      for(unsigned dy=0;dy<side;++dy)for(unsigned dx=0;dx<side;++dx) {
        int x=ox+(int)dx,y=oy+(int)dy,gx=x-bx+64,gy=y-by+64;
        if(x<0 || x>=256 || y<0 || y>=224 || gx<0 || gx>=256 || gy<0 || gy>=128)continue;
        unsigned tx=attr&64?side-1-dx:dx,ty=attr&128?side-1-dy:dy;
        unsigned tile=((ta&255)+(tx/8)+(ty/8)*16)&255;
        unsigned base=(attr&1?PPU_objTileAdr2(g_ppu):PPU_objTileAdr1(g_ppu))+tile*16+(ty&7);
        unsigned lo=g_ppu->vram[base&32767],hi=g_ppu->vram[(base+8)&32767],bit=7-(tx&7);
        unsigned c=((lo>>bit)&1)|(((lo>>(bit+8))&1)<<1)|(((hi>>bit)&1)<<2)|(((hi>>(bit+8))&1)<<3);
        if(c)out[gy*256+gx]=(uint16_t)(32768|g_ppu->cgram[128+palette*16+c]);
      }
    }
  } else {
    /* Native charge particles share the beam palette. Preserve their real
     * OAM output on both sides instead of misclassifying them as shot pixels. */
    coop_charged_grid_oam(out,bx,by,-1,palettes,native_begin,native_end);
    PpuExtraObject shots[128];size_t count=0;
    for(size_t i=0;i<g_ppu->extraObjectCount;++i) {
      const PpuExtraObject *o=&g_ppu->extraObjects[i];if(X2CoopRuntimePrivateObjectOwner(o)==(int)seat){check(count<128,"native charged private submissions stay within the finite native draw list");shots[count++]=*o;}
    }
    unsigned first=PPU_objPriority(g_ppu)?(g_ppu->oamaddl&254):0;
    for(unsigned gy=0;gy<128;++gy) {
      int y=by+(int)gy-64;uint16_t depth[256]={0};uint64_t order[256];memset(order,255,sizeof(order));
      PpuComposeExtraObjects(shots,count,y,bx-64,256,first,depth,out+gy*256,order);
      for(unsigned gx=0;gx<256;++gx){int x=bx+(int)gx-64;if(x<0 || x>=256 || y<0 || y>=224)out[gy*256+gx]=0;}
    }
  }

  unsigned opaque=0;for(unsigned i=0;i<COOP_NATIVE_SHOT_PIXELS;++i)opaque+=(out[i]&32768)!=0;return opaque;
}
static unsigned coop_charged_grid(uint16_t *out,int bx,int by,int seat,unsigned palettes) {
  return coop_charged_grid_oam(out,bx,by,seat,palettes,0,128);
}
static void coop_charged_first_pose(uint8_t out[64],int seat) {
  memset(out,0,64);
  for(unsigned slot=0;slot<9;++slot) {
    const uint8_t *b=seat<0 || (unsigned)seat==coop_context.current?g_ram+X2_COOP_SHOTS+slot*64:coop_context.players[seat].shots+slot*64;
    if(b[0]){memcpy(out,b,64);return;}
  }
}
static void coop_charged_all_poses(uint8_t out[9][64],int seat) {
  memset(out,0,9*64);
  for(unsigned slot=0;slot<9;++slot) {
    const uint8_t *p=seat<0 || (unsigned)seat==coop_context.current?g_ram+X2_COOP_SHOTS+slot*64:coop_context.players[seat].shots+slot*64;
    if(p[0])memcpy(out[slot],p,64);
  }
}
static void coop_charged_picture_pair(const uint16_t *original,const uint16_t *actual,unsigned weapon) {
  const char *prefix=getenv("MMX2_CHARGED_NATIVE_EXPORT");if(!prefix)return;
  char path[1024];check(snprintf(path,sizeof(path),"%s.w%u.r%u.ppm",prefix,weapon,coop_context.players[0].character)<sizeof(path),"native charged comparison picture path fits");
  FILE *f=fopen(path,"wb");check(f!=NULL,"native charged comparison picture opens");fprintf(f,"P6\n512 128\n255\n");
  for(unsigned y=0;y<128;++y)for(unsigned side=0;side<2;++side)for(unsigned x=0;x<256;++x) {
    unsigned p=(side?actual:original)[y*256+x];uint8_t rgb[3]={0};
    if(p&32768)for(unsigned c=0;c<3;++c)rgb[c]=(uint8_t)((((p>>(c*5))&31)*255+15)/31);
    fwrite(rgb,1,3,f);
  }
  check(!fclose(f),"native charged original/private picture pair saves");
}
static const uint8_t *coop_native_charge_aux(int seat) {
  return seat<0 || (unsigned)seat==coop_context.current?g_ram+X2_COOP_AUX+96:coop_context.players[seat].auxiliaries+96;
}
static unsigned coop_native_charge_pool(unsigned seat,bool stock) {
  unsigned live=0;for(unsigned i=0;i<9;++i) {
    const uint8_t *p=stock?g_ram+X2_COOP_SHOTS+i*64:coop_hurt_owned_shot(seat,X2_COOP_SHOTS+i*64);live+=p[0]!=0;
  }return live;
}
static unsigned coop_native_charge_view_range(int seat,unsigned first,unsigned end) {
  uint16_t pixels[COOP_NATIVE_SHOT_PIXELS];
  return coop_charged_grid_oam(pixels,64,64,seat,12,first,end)+coop_charged_grid_oam(pixels,64,192,seat,12,first,end);
}
static unsigned coop_native_charge_view_pixels(int seat) {
  /* Native gameplay reserves actual OAM IDs0..15 for the HP/weapon HUD
   * (D52C/D643). Its34/36 attributes use these same palettes2/3: slot0's
   * known5008/3486 fingerprint is X2CoopHudPresent's native HUD contract.
   * Cutscenes can reuse those IDs, so exclude them only with both the normal
   * gameplay mode and the actual native HUD fingerprint present.
   * Only lifecycle full-viewport scans omit HUD; body-local/art calls above
   * still decode every actual native OAM entry through the0..128 wrapper. */
  unsigned first=g_ram[0xd1]==4 && g_ram[0xd2]==4 && X2CoopHudPresent(g_ppu)?16:0;
  return coop_native_charge_view_range(seat,first,128);
}
static void coop_native_charge_view_contributors(void) {
  for(unsigned o=0;o<128;++o) {
    unsigned ta=g_ppu->oam[o*2+1],palette=(ta>>9)&7;if(!(12&(1u<<palette)))continue;
    unsigned pixels=coop_native_charge_view_range(-1,o,o+1);if(!pixels)continue;
    unsigned xy=g_ppu->oam[o*2],hi=g_ppu->highOam[o/4]>>(o%4*2);
    printf("Native quiet charge viewport OAM: id=%u HUD=%u xy=%u,%u tile=%02x attr=%02x pixels=%u\n",
        o,o<16,(xy&255)|((hi&1)<<8),xy>>8,ta&255,ta>>8,pixels);
  }
}
static void coop_native_charge_withdraw_check(unsigned x) {
  const uint8_t *body=coop_hurt_body(x),*aux=coop_native_charge_aux((int)x);
  uint16_t pixels[COOP_NATIVE_SHOT_PIXELS];
  unsigned opaque=coop_charged_grid(pixels,(int)coop_word(body+5)-(int)coop_word(g_ram+0x1e5d),
      (int)coop_word(body+8)-(int)coop_word(g_ram+0x1e60),(int)x,12),models=0;
  static const unsigned fields[]={0,1,2,3,5,6,8,9,10,11,14,15,0x10,0x11,0x12,0x16,0x17,0x18,0x1a,0x1b,0x1c,0x1d};
  for(unsigned i=0;i<sizeof(fields)/sizeof(fields[0]);++i)models+=aux[fields[i]]!=coop_native_charge_held_aux[fields[i]];
  printf("Native held-charge withdrawal positive: roster=%u X=%u pixels=%u model_differences=%u shots=%u\n",
      coop_context.players[0].character,x,opaque,models,coop_native_charge_pool(x,false));
  if(memcmp(pixels,coop_native_charge_held_pixels,sizeof(pixels)))coop_charged_picture_pair(coop_native_charge_held_pixels,pixels,0);
  check(opaque && !models && !memcmp(pixels,coop_native_charge_held_pixels,sizeof(pixels)) && !coop_native_charge_pool(x,false),
      "held pre-emission native auxiliary and actual pixels match the original before withdrawal");
  X2CoopContextCapture(&coop_context,g_ram);unsigned lives=g_ram[0x1fb3],hp[2];uint8_t energy[2][X2_COOP_ENERGY_BYTES];
  for(unsigned s=0;s<2;++s){hp[s]=coop_context.players[s].body[0x27]&127;memcpy(energy[s],coop_context.players[s].energy,sizeof(energy[s]));}
  coop_combat_replay("actual held pre-emission charge and auxiliary pixels survive rollback");
  unsigned held=0,emitted=0;
  for(;held<240 && coop_context.players[x].status==X2_COOP_ALIVE;++held) {
    for(unsigned s=0;s<2;++s)coop_hurt_body(s)[0x28]=128;
    frame((SNES_PAD_Y|SNES_PAD_SELECT)<<(x*12));
    emitted|=coop_native_charge_pool(x,false)!=0;
  }
  check(!emitted && coop_context.players[x].status==X2_COOP_ABSENT && coop_context.anchor==(x^1),
      "real held-Fire Select withdraws only the charged creator");
  unsigned departed=0;for(;departed<180 && coop_context.players[x].transport.phase;++departed)frame(0);
  for(unsigned tick=0;tick<12;++tick)frame(0);
  unsigned retired_pixels=coop_native_charge_view_pixels((int)x);
  check(departed<180 && !coop_native_charge_aux((int)x)[0] && !coop_native_charge_pool(x,false) && !retired_pixels,
      "completed withdrawal retires its real charge auxiliary, owned pool and visible effect across the full viewport");
  coop_combat_replay("absent charged creator has no stale auxiliary or effect future across rollback");
  frame(SNES_PAD_SELECT<<(x*12));frame(0);
  unsigned returned=0;for(;returned<180 && (coop_context.players[x].status!=X2_COOP_ALIVE || coop_context.players[x].transport.phase);++returned)frame(0);
  for(unsigned tick=0;tick<20;++tick)frame(0);
  body=coop_hurt_body(x);unsigned returned_pixels=coop_native_charge_view_pixels((int)x);
  check(returned<180 && coop_context.players[x].status==X2_COOP_ALIVE && !body[0x57] &&
      !coop_native_charge_aux((int)x)[0] && !coop_native_charge_pool(x,false) && !returned_pixels,
      "actual neutral rejoin starts with native zero charge and no resurrected auxiliary, shot or effect");
  X2CoopContextCapture(&coop_context,g_ram);
  for(unsigned s=0;s<2;++s)check((coop_context.players[s].body[0x27]&127)==hp[s] &&
      !memcmp(energy[s],coop_context.players[s].energy,sizeof(energy[s])),"charge withdrawal and return preserve each actual owner's HP and reserves");
  check(g_ram[0x1fb3]==lives && coop_context.players[x^1].status==X2_COOP_ALIVE,"charge lifecycle retains its living counterpart and team lives");
  coop_combat_replay("returned native charge lifecycle and clean presentation survive rollback");
  printf("Native held-charge withdrawal decision: roster=%u X=%u held=%u departure=%u return=%u retired_pixels=%u returned_pixels=%u\n",
      coop_context.players[0].character,x,held,departed,returned,retired_pixels,returned_pixels);
  coop_native_charge_withdraw_seen|=1u<<coop_context.players[0].character;
}
static void coop_charged_native_reference(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);check(saved && !X2CoopRuntimeAttached(),"charged art reference starts in original single-player code");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n,"charged original source saves");
  const char *source_aspect=X2Display_GetFixedAspect();
  int source_extra=g_ws_extra;bool source_active=g_ws_active;
  int source_width=X2Display_ComputeFrameWidth(g_last_drawable_width,g_last_drawable_height,g_config.widescreen);
  check(X2Display_SetFixedAspect("native"),"charged original art selects native256 view");
  unsigned weapon=coop_charged_native_weapon();uint16_t control[COOP_NATIVE_SHOT_PIXELS];
  int bx=(int)coop_word(g_ram+X2_COOP_BODY+5)-(int)coop_word(g_ram+0x1e5d),by=(int)coop_word(g_ram+X2_COOP_BODY+8)-(int)coop_word(g_ram+0x1e60);
  if(!weapon) {
  frame(SNES_PAD_Y);for(unsigned tick=0;tick<5;++tick)frame(0);
  unsigned normal=coop_charged_grid(control,bx,by,-1,4);
  printf("Native charged oracle original normal control: opaque=%u expected=36\n",normal);
  check(normal==36,"independent native OAM grid reproduces the accepted36-pixel buster control");
  check(RtlLoadSnapshotFromMemory(saved,n),"charged original restores its pre-fire source");
  }
  coop_native_charged_x=coop_word(g_ram+X2_COOP_BODY+5);coop_native_charged_y=coop_word(g_ram+X2_COOP_BODY+8);
  unsigned hold=coop_charged_native_hold();coop_charged_native_armor();
  coop_charged_native_inventory(weapon);coop_charged_native_select(weapon,0,true);
  g_ram[X2_COOP_BODY+0x69]=(uint8_t)((g_ram[X2_COOP_BODY+0x69]&191)|coop_charged_native_face());
  unsigned reserve=weapon?coop_word(g_ram+X2_COOP_ENERGY+weapon-2)&0x3fff:0;
  if(getenv("MMX2_CHARGED_NATIVE_WITHDRAW")) {
    unsigned auxiliary=coop_native_charge_aux(-1)[0],pool=coop_native_charge_pool(0,true);
    unsigned raw=coop_native_charge_view_range(-1,0,128),pixels=coop_native_charge_view_pixels(-1);
    printf("Original quiet charge conjunction: auxiliary=%u pool=%u full_viewport_pixels=%u gameplay_pixels=%u native_HUD=%u\n",auxiliary,pool,raw,pixels,X2CoopHudPresent(g_ppu));
    if(raw)coop_native_charge_view_contributors();
    check(!weapon && !auxiliary && !pool && !pixels,
        "original charge-lifecycle source has a quiet auxiliary, pool and native viewport");
  }
  coop_charged_source_sample(-1);
  unsigned charged_updates=0,charged_hardware=0;
  for(;charged_updates<(weapon?600u:hold);++charged_updates) {
    charged_hardware+=coop_charged_native_frame(SNES_PAD_Y,weapon);
    if(weapon && coop_charged_native_ready(g_ram+X2_COOP_BODY,weapon)){++charged_updates;break;}
  }
  printf("Native charged hold: stock=1 weapon=%u updates=%u hardware=%u clock=%u\n",weapon,charged_updates,charged_hardware,g_ram[X2_COOP_BODY+0x57]);
  coop_charged_native_aux_sample(-1);
  if(weapon)check(coop_charged_native_ready(g_ram+X2_COOP_BODY,weapon),"actual original held Fire reaches its native charged release state");
  if(getenv("MMX2_CHARGED_NATIVE_WITHDRAW")) {
    const uint8_t *body=g_ram+X2_COOP_BODY,*aux=coop_native_charge_aux(-1);
    unsigned opaque=coop_charged_grid(coop_native_charge_held_pixels,(int)coop_word(body+5)-(int)coop_word(g_ram+0x1e5d),
        (int)coop_word(body+8)-(int)coop_word(g_ram+0x1e60),-1,12);
    memcpy(coop_native_charge_held_aux,aux,32);
    printf("Original held-charge auxiliary positive: charge=%u/%u live=%u visible=%02x group=%02x pose=%02x pixels=%u shots=%u\n",
        body[0x57],body[0x58],aux[0],aux[14],aux[0x16],aux[0x17],opaque,coop_native_charge_pool(0,true));
    check(body[0x57]>=200 && aux[0] && aux[14] && opaque && !coop_native_charge_pool(0,true),
        "original real held Fire supplies visible pre-emission auxiliary pixels without a projectile");
    goto restore_reference;
  }
  unsigned frames=0,peak=0,pending=0,material=g_ram[0x1f1b];uint64_t classes=0;
  for(unsigned tick=0;tick<COOP_NATIVE_SHOT_FRAMES;++tick) {
    bx=(int)coop_word(g_ram+X2_COOP_BODY+5)-(int)coop_word(g_ram+0x1e5d);by=(int)coop_word(g_ram+X2_COOP_BODY+8)-(int)coop_word(g_ram+0x1e60);
    coop_charged_first_pose(coop_native_charged_pose[tick],-1);const uint8_t *p=coop_native_charged_pose[tick];
    coop_charged_all_poses(coop_native_charged_all[tick],-1);
    if(p[0]){if(p[10]<64)classes|=1ull<<p[10];pending+=(p[0x17]&128)!=0;}
    unsigned input=tick==29 && getenv("MMX2_CHARGED_NATIVE_FOLLOWUP")?SNES_PAD_Y:0;
    /* Silk's native collector requires held Fire while its pieces form;
     * then release the gathered attack. Releasing at8C cancels the pieces. */
    if(weapon==6 && tick<64)input=SNES_PAD_Y;
    if(weapon && tick==16 && getenv("MMX2_CHARGED_NATIVE_CANCEL"))input=SNES_PAD_R;
    coop_charged_native_frame(input,weapon);unsigned opaque=coop_charged_grid(coop_native_charged_pixels[tick],bx,by,-1,12);frames+=opaque!=0;if(opaque>peak)peak=opaque;
    if(!weapon && tick==41){memcpy(coop_native_followup_oam,g_ppu->oam,sizeof(coop_native_followup_oam));memcpy(coop_native_followup_high,g_ppu->highOam,sizeof(coop_native_followup_high));}
    if(!weapon){for(unsigned i=0;i<sizeof(coop_native_followup_tiles[0]);++i){unsigned offset=i<8*32?0x30*32+i:0x40*32+i-8*32;coop_native_followup_tiles[tick][i]=(uint8_t)(g_ppu->vram[0x6000+offset/2]>>((i&1)*8));}
      memcpy(coop_native_followup_colors[tick],g_ppu->cgram+176,sizeof(coop_native_followup_colors[0]));}
    if(weapon && tick==17 && getenv("MMX2_CHARGED_NATIVE_CANCEL")) {
      printf("Native charged weapon change: stock=1 from=%u to=%u\n",weapon,g_ram[X2_COOP_BODY+0x33]);
      coop_native_charged_cancel_weapon=g_ram[X2_COOP_BODY+0x33];
    }
    if(tick<16)printf("Native charged original sample: tick=%u live=%u class=%02x modes=%u/%u/%u group=%02x pose=%02x attr=%02x tile=%02x opaque=%u\n",tick,p[0],p[10],p[1],p[2],p[3],p[0x16],p[0x17],p[0x11],p[0x18],opaque);

  }
  printf("Native charged original prerequisite: weapon=%u classes=%016llx visible=%u peak=%u pending=%u material=%u\n",weapon,(unsigned long long)classes,frames,peak,pending,material);
  check((weapon?classes:classes&14) && frames>=8 && peak>(weapon?0u:36u),"actual original Fire produces visible charged native growth and flight");
  if(weapon) {
    unsigned remaining=coop_word(g_ram+X2_COOP_ENERGY+weapon-2)&0x3fff;
    coop_native_charged_cost=reserve>=remaining?reserve-remaining:0;
    printf("Native charged reserve: stock=1 weapon=%u before=%04x after=%04x cost=%04x\n",weapon,reserve,remaining,coop_native_charged_cost);
    /* Native06:B990 selects Silk's material aliases1F..22; all dispatch to
     * 01:A122. Preserve their real class instead of assuming only class12. */
    unsigned family=weapon==6 && material<5?g_snes->cart->rom[0x33990+material]:15+weapon/2;
    check(reserve>remaining && (classes&(1ull<<family)),"original charged release emits its distinct native family and spends original reserve");
  }
restore_reference:
  check(RtlLoadSnapshotFromMemory(saved,n),"charged original reference restores untouched source");
  /* The matched original is nested inside the comparison's native view.
   * Restore its actual caller override, including an already fixed native
   * view. Clearing it here selected the adaptive width during the next lane. */
  check(X2Display_SetFixedAspect(source_aspect) &&
      X2Display_ComputeFrameWidth(g_last_drawable_width,g_last_drawable_height,g_config.widescreen)==source_width &&
      g_ws_extra==source_extra && g_ws_active==source_active,
      "charged original reference releases its temporary native view and restores the source presentation width");free(saved);
}
static void coop_charged_native_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);check(saved!=NULL,"native charged comparison allocates");size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n,"native charged comparison saves actual co-op source");
  const char *source_aspect=X2Display_GetFixedAspect();
  int source_extra=g_ws_extra;bool source_active=g_ws_active;
  int source_width=X2Display_ComputeFrameWidth(g_last_drawable_width,g_last_drawable_height,g_config.widescreen);
  unsigned x=coop_context.players[0].character==X2_COOP_X?0:1;
  unsigned hold=coop_charged_native_hold(),weapon=coop_charged_native_weapon();coop_charged_native_armor();check(X2Display_SetFixedAspect("native"),"private charged art uses the same native256 view");
  if(getenv("MMX2_CHARGED_NATIVE_WITHDRAW"))check(!weapon && hold==201 && !getenv("MMX2_CHARGED_NATIVE_FOLLOWUP") && !getenv("MMX2_CHARGED_NATIVE_CANCEL"),
      "charge-withdrawal qualification selects the existing full native Buster hold without a release or follow-up");
  /* Use the already grounded world owner's location, then measure the
   * detached original from this same prepared native world/RNG state. */
  coop_native_charged_x=coop_word(g_ram+X2_COOP_BODY+5);coop_native_charged_y=coop_word(g_ram+X2_COOP_BODY+8);
  if(weapon) {
    unsigned anchor=coop_context.anchor;
    check(X2CoopContextSelect(&coop_context,g_ram,x),"charged native special prerequisite projects X's private inventory");
    coop_charged_native_inventory(weapon);
    check(X2CoopContextSelect(&coop_context,g_ram,anchor),"charged native special prerequisite restores world ownership");
    coop_charged_native_select(weapon,x,false);
  }
  uint8_t *body=x==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[x].body;
  coop_place(body,coop_native_charged_x,coop_native_charged_y);memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);memset(body+0x1a,0,4);body[4]=body[7]=0;body[0x69]=(uint8_t)((body[0x69]&191)|coop_charged_native_face());body[0x28]=128;
  /* Keep the idle counterpart clear and left of the camera midpoint. This
   * preserves the same native256 clipping window as the stock reference. */
  unsigned other=x^1;uint8_t *idle=other==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[other].body;
  coop_place(idle,coop_native_charged_x-64,coop_native_charged_y);memcpy(idle+0x22,idle+5,2);memcpy(idle+0x24,idle+8,2);memset(idle+0x1a,0,4);idle[4]=idle[7]=0;
  {
    uint8_t *matched=malloc(cap);check(matched!=NULL,"matched charged native world allocates");
    /* Native DB02 only finds an unused slot; DB67 retains fraction04 and
     * pose17. Class3's8AD7 initializer also retains them. P2's actual private
     * pool therefore needs its own same-source original control, just like
     * special weapons, rather than an earlier pre-enrollment residue. */
    size_t mn=RtlSaveSnapshotToMemory(matched,cap);check(mn,"identical prepared world and RNG save before either charged lane");
    check(X2CoopContextSelect(&coop_context,g_ram,x),"matched original charged control projects X");coop_context.anchor=(uint8_t)x;
    check(X2CoopRuntimeDetach(),"matched charged control runs the original single-player code");
    coop_charged_native_reference();
    check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"matched original charged control restores co-op attachment");
    check(RtlLoadSnapshotFromMemory(matched,mn),"co-op charged lane restores the identical original world and RNG prerequisite");free(matched);
    body=x==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[x].body;
  }
  const uint8_t *energy=x==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[x].energy;
  unsigned reserve=weapon?coop_word(energy+weapon-2)&0x3fff:0;
  coop_charged_source_sample((int)x);
  unsigned charged_updates=0,charged_hardware=0;
  for(;charged_updates<(weapon?600u:hold);++charged_updates) {
    charged_hardware+=coop_charged_native_frame(SNES_PAD_Y<<(x*12),weapon);
    if(weapon && coop_charged_native_ready(body,weapon)){++charged_updates;break;}
  }
  printf("Native charged hold: stock=0 weapon=%u roster=%u updates=%u hardware=%u clock=%u\n",weapon,coop_context.players[0].character,charged_updates,charged_hardware,body[0x57]);
  coop_charged_native_aux_sample((int)x);
  if(weapon)check(coop_charged_native_ready(body,weapon),"actual co-op held Fire reaches its native charged release state");
  if(getenv("MMX2_CHARGED_NATIVE_WITHDRAW")) {coop_native_charge_withdraw_check(x);goto restore_comparison;}
  unsigned changed=0,model=0,visible=0,compared=0,first=~0u;uint16_t actual[COOP_NATIVE_SHOT_PIXELS];
  static const unsigned fields[]={0,1,2,3,4,5,6,7,8,9,10,11,0x11,0x16,0x17,0x18,0x1a,0x1b,0x1c,0x1d,0x20,0x21,0x31,0x32};
  for(unsigned tick=0;tick<COOP_NATIVE_SHOT_FRAMES;++tick) {
    body=x==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[x].body;
    int bx=(int)coop_word(body+5)-(int)coop_word(g_ram+0x1e5d),by=(int)coop_word(body+8)-(int)coop_word(g_ram+0x1e60);
    uint8_t pose[64];coop_charged_first_pose(pose,x);unsigned different_model=0;
    uint8_t all[9][64];coop_charged_all_poses(all,x);
    for(unsigned slot=0;slot<9;++slot)for(unsigned i=0;i<sizeof(fields)/sizeof(fields[0]);++i)if(all[slot][fields[i]]!=coop_native_charged_all[tick][slot][fields[i]]) {
      ++different_model;if(!model)printf("Native charged descriptor observation: roster=%u tick=%u slot=%u field=%02x original=%02x private=%02x\n",coop_context.players[0].character,tick,slot,fields[i],coop_native_charged_all[tick][slot][fields[i]],all[slot][fields[i]]);
    }
    model+=different_model!=0;
    unsigned input=tick==29 && getenv("MMX2_CHARGED_NATIVE_FOLLOWUP")?SNES_PAD_Y<<(x*12):0;
    if(weapon==6 && tick<64)input=SNES_PAD_Y<<(x*12);
    if(weapon && tick==16 && getenv("MMX2_CHARGED_NATIVE_CANCEL"))input=SNES_PAD_R<<(x*12);
    coop_charged_native_frame(input,weapon);visible+=coop_charged_grid(actual,bx,by,(int)x,12)!=0;unsigned differences=0;
    if(weapon && tick==17 && getenv("MMX2_CHARGED_NATIVE_CANCEL")) {
      printf("Native charged weapon change: stock=0 roster=%u from=%u to=%u\n",coop_context.players[0].character,weapon,body[0x33]);
      check(body[0x33]==coop_native_charged_cancel_weapon,"actual co-op shoulder input preserves the original active-effect switch or refusal");
    }
    for(unsigned i=0;i<COOP_NATIVE_SHOT_PIXELS;++i)differences+=actual[i]!=coop_native_charged_pixels[tick][i];
    changed+=differences!=0;compared+=!different_model;
    if(differences && first==~0u){
      if(!weapon && pose[0x16]==0x54)coop_charged_followup_source(tick,x);
      coop_charged_picture_pair(coop_native_charged_pixels[tick],actual,weapon);
      unsigned native_only=0,private_only=0,color=0;
      for(unsigned i=0;i<COOP_NATIVE_SHOT_PIXELS;++i)if(actual[i]!=coop_native_charged_pixels[tick][i]){native_only+=!actual[i];private_only+=!coop_native_charged_pixels[tick][i];color+=actual[i] && coop_native_charged_pixels[tick][i];}
      printf("Native charged pixel difference: roster=%u tick=%u native_only=%u private_only=%u color=%u original_attr=%02x private_attr=%02x first_slot=%u\n",coop_context.players[0].character,tick,native_only,private_only,color,coop_native_charged_pose[tick][0x11],pose[0x11],PPU_objPriority(g_ppu)?(g_ppu->oamaddl&254):0);
      first=tick;printf("Native charged art first mismatch: roster=%u seat=%u tick=%u pixels=%u model_fields=%u original=%u/%u/%u/%02x/%02x private=%u/%u/%u/%02x/%02x\n",coop_context.players[0].character,x,tick,differences,different_model,coop_native_charged_pose[tick][0],coop_native_charged_pose[tick][1],coop_native_charged_pose[tick][2],coop_native_charged_pose[tick][0x16],coop_native_charged_pose[tick][0x17],pose[0],pose[1],pose[2],pose[0x16],pose[0x17]);}
  }
  printf("Native charged art decision: weapon=%u roster=%u seat=%u hold=%u facing=%u frames=96 equal_model=%u model_differences=%u visible=%u different_pictures=%u first=%u\n",weapon,coop_context.players[0].character,x,hold,coop_charged_native_face(),compared,model,visible,changed,first);
  check(visible>=8,"private charged comparison witnesses actual charged art");if(changed)coop_native_charged_missing|=1u<<coop_context.players[0].character;
  if(weapon) {
    unsigned remaining=coop_word(energy+weapon-2)&0x3fff;
    printf("Native charged reserve: stock=0 weapon=%u roster=%u before=%04x after=%04x cost=%04x/%04x\n",weapon,coop_context.players[0].character,reserve,remaining,reserve-remaining,coop_native_charged_cost);
    check(reserve>=remaining && reserve-remaining==coop_native_charged_cost,"actual charged special emission retains the original reserve debit");
  }
restore_comparison:
  check(RtlLoadSnapshotFromMemory(saved,n),"native charged comparison restores its original source");
  check(X2Display_SetFixedAspect(source_aspect) &&
      X2Display_ComputeFrameWidth(g_last_drawable_width,g_last_drawable_height,g_config.widescreen)==source_width &&
      g_ws_extra==source_extra && g_ws_active==source_active,
      "native charged comparison releases its temporary native view before fresh-process replay");free(saved);
}
