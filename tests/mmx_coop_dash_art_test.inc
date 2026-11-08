/* VIS-010: actual dash/OAM/VRAM/CGRAM; no effect or result is supplied. */
enum {COOP_DASH_FRAMES=80,COOP_DASH_PIXELS=128*64};
typedef struct CoopDashDraw {uint8_t body[32],valid;uint16_t camera[2];} CoopDashDraw;
static CoopDashDraw coop_dash_queued,coop_dash_completed,coop_dash_displayed;
static uint16_t coop_dash_original[COOP_DASH_FRAMES][COOP_DASH_PIXELS];
static CoopDashDraw coop_dash_original_draw[COOP_DASH_FRAMES];
static unsigned coop_dash_missing,coop_dash_drawing,coop_dash_flame_draws,coop_dash_uploads,coop_dash_other;
static void coop_dash_draw_observe(CpuState *cpu,uint32_t pc) {
  if(!coop_dash_drawing)return;unsigned at=pc&0x7fffff;
  if(at==0x08c9b8) {
    if(X2CoopRuntimeActive() && cpu->D==X2_COOP_BODY && coop_context.current==coop_dash_other &&
        (g_ram[cpu->D+0x17]&128) && coop_dash_displayed.valid)++coop_dash_uploads;
    return;
  }
  if(at==0x00d291) {
    memset(&coop_dash_queued,0,sizeof(coop_dash_queued));
    coop_dash_queued.camera[0]=cpu_read16(cpu,cpu->DB,0x6621);
    coop_dash_queued.camera[1]=cpu_read16(cpu,cpu->DB,0x6623);return;
  }
  if(at==0x00d2aa){coop_dash_completed=coop_dash_queued;return;}
  if(at==0x7e2073) {
    coop_dash_displayed=coop_dash_completed;
    if(X2CoopRuntimeActive()) {
      /* Production's D42A redirect ends the hook chain after retaining its
       * real private descriptor. Observe the actual completed list only
       * when native OAM DMA presents it, using this same D291/D2AA camera.
       * An empty list stays invalid and still fails the pixel/model gate. */
      coop_dash_displayed.valid=0;
      const X2CoopWorldDrawList *list=X2CoopRuntimeVisibleWorld();
      check(list && list->count<=128,"co-op dash reads the actual finite DMA-visible native list");
      for(unsigned i=0;i<list->count;++i) {
        const X2CoopWorldDraw *entry=&list->actors[i];unsigned d=coop_word(entry->address);
        if(d<0x1818 || d>=0x1d18 || (d-0x1818)%32 || entry->body[10]!=0x0b)continue;
        check(!coop_dash_displayed.valid && entry->owner==(coop_dash_other^1)+1 &&
            X2CoopRuntimePrivateDraw(entry),"actual flame admission retains its unique creator and private native resources");
        memcpy(coop_dash_displayed.body,entry->body,32);coop_dash_displayed.valid=1;++coop_dash_flame_draws;
      }
    }
    return;
  }
  if(X2CoopRuntimeActive())return;
  unsigned d=(cpu->D+cpu->X)&65535;
  if(d>=0x1818 && d<0x1d18 && !((d-0x1818)%32) && g_ram[d+10]==0x0b) {
    check(!coop_dash_queued.valid,"bounded dash source submits one actual flame per list");
    memcpy(coop_dash_queued.body,g_ram+d,32);coop_dash_queued.valid=1;++coop_dash_flame_draws;
  }
}
static unsigned coop_dash_rom(unsigned a,unsigned n) {
  size_t p=((a>>16)&127)*32768+(a&32767);unsigned out=0;
  if((a&65535)<32768 || p+n>g_snes->cart->romImageSize)check(false,"native flame layout is inside the actual source ROM");
  for(unsigned i=0;i<n;++i)out|=(unsigned)g_snes->cart->rom[p+i]<<(i*8);return out;
}
static unsigned coop_dash_pixels(uint16_t *pixels,unsigned sx,unsigned sy) {
  memset(pixels,0,COOP_DASH_PIXELS*sizeof(*pixels));if(!coop_dash_displayed.valid)return 0;
  if(X2CoopRuntimeActive()) {
    /* The original lane below reads real OAM/VRAM/CGRAM. Co-op binds that
     * same actual flame submission to its creator's private native CHR;
     * exercise the real PPU compositor instead of expecting stale guest OAM. */
    const X2CoopWorldDrawList *list=X2CoopRuntimeVisibleWorld();
    PpuExtraObject flames[128];size_t count=0;unsigned creator=coop_dash_other^1;
    for(size_t i=0;i<g_ppu->extraObjectCount;++i) {
      const PpuExtraObject *o=&g_ppu->extraObjects[i];
      if(X2CoopRuntimePrivateObjectOwner(o)!=(int)creator)continue;
      unsigned submission=(o->order>>1)-1;
      check(list && submission<list->count,"private flame retains its actual native submission identity");
      const X2CoopWorldDraw *entry=&list->actors[submission];unsigned d=coop_word(entry->address);
      if(d<0x1818 || d>=0x1d18 || (d-0x1818)%32 || entry->body[10]!=0x0b)continue;
      check(count<128,"actual flame submissions retain the finite native draw bound");flames[count++]=*o;
    }
    unsigned first=PPU_objPriority(g_ppu)?(g_ppu->oamaddl&254)>>1:0,opaque=0;
    int left=(int)sx-coop_dash_displayed.camera[0]-64,top=(int)sy-coop_dash_displayed.camera[1]-32;
    for(unsigned gy=0;gy<64;++gy) {
      uint16_t depth[128]={0};uint64_t order[128];memset(order,255,sizeof(order));
      PpuComposeExtraObjects(flames,count,top+(int)gy,left,128,first,depth,pixels+gy*128,order);
      for(unsigned gx=0;gx<128;++gx) {
        int x=left+(int)gx,y=top+(int)gy;
        if(x<0 || x>=256 || y<0 || y>=224)pixels[gy*128+gx]=0;
        opaque+=(pixels[gy*128+gx]&32768)!=0;
      }
    }
    return opaque;
  }
  const uint8_t *b=coop_dash_displayed.body;bool used[128]={0};
  unsigned t=coop_dash_rom(0x0d8000+b[0x16]*3,3),a=coop_dash_rom(t+(b[0x17]&127)*3,3),n=coop_dash_rom(a,1);
  if(b[0x16]!=0x60 || n>64 || PPU_objSize(g_ppu)!=0)check(false,"actual flame uses its original group60 and8/16 OBJ layout");
  for(int i=(int)n-1;i>=0;--i) {
    unsigned piece=coop_dash_rom(a+1+(unsigned)i*4,4),f=piece&255,side=f&32?16:8;
    unsigned attr=(f&0xdf)|(b[0x11]&63),tile=((piece>>24)+b[0x18])&255;
    int x=(int8_t)(piece>>8),y=(int8_t)(piece>>16);
    if(b[0x11]&64){x=-x-(int)side;attr^=64;}if(b[0x11]&128){y=-y-(int)side;attr^=128;}
    x+=(int)coop_word(b+5)-coop_dash_displayed.camera[0];y+=(int)coop_word(b+8)-coop_dash_displayed.camera[1];
    unsigned slot=128;
    for(unsigned o=0;o<128;++o)if(!used[o]) {
      unsigned xy=g_ppu->oam[o*2],hi=g_ppu->highOam[o/4]>>(o%4*2);
      if(g_ppu->oam[o*2+1]==(tile|(attr<<8)) && ((xy&255)|((hi&1)<<8))==((unsigned)x&511) &&
          (xy>>8)==((unsigned)y&255) && ((hi&2)!=0)==(side==16)){slot=o;break;}
    }
    if(slot==128)check(false,"actual flame submission has its exact native OAM primitive");used[slot]=true;
  }
  /* Decode the matched actual entries in the PPU's real OAM order. ROM
   * geometry identifies membership; it does not supply texture or pixels. */
  unsigned first=PPU_objPriority(g_ppu)?(g_ppu->oamaddl&254)>>1:0;
  for(int rank=127;rank>=0;--rank) {
    unsigned o=(first+(unsigned)rank)&127;if(!used[o])continue;
    unsigned xy=g_ppu->oam[o*2],ta=g_ppu->oam[o*2+1],attr=ta>>8,tile=ta&255;
    unsigned hi_oam=g_ppu->highOam[o/4]>>(o%4*2),side=hi_oam&2?16:8;
    int x=(int)((xy&255)|((hi_oam&1)<<8)),y=xy>>8;if(x>=256)x-=512;if(y>=240)y-=256;
    for(unsigned dy=0;dy<side;++dy)for(unsigned dx=0;dx<side;++dx) {
      unsigned tx=attr&64?side-1-dx:dx,ty=attr&128?side-1-dy:dy;
      unsigned name=(((tile>>4)+(ty>>3))<<4)|(((tile&15)+(tx>>3))&15);
      unsigned base=((attr&1?PPU_objTileAdr2(g_ppu):PPU_objTileAdr1(g_ppu))+name*16+(ty&7))&32767;
      unsigned lo=g_ppu->vram[base],hi=g_ppu->vram[(base+8)&32767],bit=7-(tx&7);
      unsigned c=((lo>>bit)&1)|(((lo>>(bit+8))&1)<<1)|(((hi>>bit)&1)<<2)|(((hi>>(bit+8))&1)<<3);
      int gx=x+(int)dx+coop_dash_displayed.camera[0]-(int)sx+64,gy=y+(int)dy+coop_dash_displayed.camera[1]-(int)sy+32;
      if(c && x+(int)dx>=0 && x+(int)dx<256 && y+(int)dy>=0 && y+(int)dy<224) {
        if(gx<0 || gx>=128 || gy<0 || gy>=64)check(false,"entire visible native flame fits its bounded comparison picture");
        pixels[gy*128+gx]=(uint16_t)(32768|g_ppu->cgram[128+((attr>>1)&7)*16+c]);
      }
    }
  }
  unsigned opaque=0;for(unsigned i=0;i<COOP_DASH_PIXELS;++i)opaque+=(pixels[i]&32768)!=0;return opaque;
}
static void coop_dash_art_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap),*ready=malloc(cap);
  check(saved && ready,"native dash source allocates");size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n,"native dash source saves");
  const unsigned hooks[]={0x00d42a,0x00d291,0x00d2aa,0x7e2073,0x08c9b8};
  for(unsigned i=0;i<sizeof(hooks)/sizeof(hooks[0]);++i)check(interp_bridge_add_pre_opcode_hook(hooks[i],coop_dash_draw_observe),"existing flame submission/upload boundary registers");
  for(unsigned caster=0;caster<2;++caster)for(unsigned facing=0;facing<2;++facing) {
    check(RtlLoadSnapshotFromMemory(saved,n),"native dash case restores original ground");unsigned direction=facing?SNES_PAD_LEFT:SNES_PAD_RIGHT;
    check(!coop_hurt_body(0)[0x33] && !coop_hurt_body(1)[0x33],"counterpart upload source has actual native busters without reserve cost");
    /* Existing attack-isolation approach: position only actual harmful
     * actors clear so counterpart Fire cannot replace this art decision
     * with an incidental native hurt/drop/refill outcome. */
    for(unsigned d=0xd18;d<0x1518;d+=64)if(g_ram[d] && g_ram[d+0x26])coop_place(g_ram+d,coop_word(g_ram+0x1e5d)+1024,coop_word(g_ram+d+8));
    for(unsigned tick=0;tick<6;++tick){for(unsigned s=0;s<2;++s)coop_hurt_body(s)[0x28]=128;frame(tick<4?direction<<(caster*12):0);}
    /* Native horizontal flip is set when facing right, as in the original
     * Wheel column approach; the case index names direction, not the bit. */
    check(((coop_hurt_body(caster)[0x69]&64)!=0)==(direction==SNES_PAD_RIGHT),"real direction input establishes native dash facing");
    size_t rn=RtlSaveSnapshotToMemory(ready,cap);check(rn,"actual grounded facing source saves");
    for(unsigned lane=0;lane<3;++lane) {
      bool stock=!lane,stress=lane==2;check(RtlLoadSnapshotFromMemory(ready,rn),"flame lane restores identical actual source");X2ZeroGeometry shape={0};
      if(stock) {
        check(X2CoopContextSelect(&coop_context,g_ram,caster),"dash control projects its actual creator");coop_context.anchor=(uint8_t)caster;
        check(X2CoopRuntimeDetach() && X2ZeroGeometryInit(&shape,g_snes->cart->rom,g_snes->cart->romImageSize) &&
            X2ZeroGeometrySelect(&shape,coop_context.players[caster].character==X2_COOP_ZERO),"dash control uses original controller and matching X/imported Zero geometry");
        X2CoopControllerSetRoutingEnabled(true);
      }
      const uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
      unsigned sx=coop_word(body+5),sy=coop_word(body+8),lives=g_ram[0x1fb3],dashes=0,flames=0,visible=0,last=0,creator_samples=0,pictures=0,changed=0,models=0,owners=0;
      unsigned initial_hp=body[0x27]&127,hp[2];uint8_t energy[2][X2_COOP_ENERGY_BYTES];
      for(unsigned s=0;s<2;++s){hp[s]=coop_context.players[s].body[0x27]&127;memcpy(energy[s],coop_context.players[s].energy,sizeof(energy[s]));}
      memset(&coop_dash_queued,0,sizeof(coop_dash_queued));memset(&coop_dash_completed,0,sizeof(coop_dash_completed));memset(&coop_dash_displayed,0,sizeof(coop_dash_displayed));
      coop_dash_drawing=1;coop_dash_flame_draws=coop_dash_uploads=0;coop_dash_other=caster^1;
      for(unsigned tick=0;tick<COOP_DASH_FRAMES;++tick) {
        if(stock)g_ram[X2_COOP_BODY+0x28]=128;else for(unsigned s=0;s<2;++s)coop_hurt_body(s)[0x28]=128;
        unsigned input=tick<12?(SNES_PAD_A|direction)<<(stock?0:caster*12):0;
        if(stress && tick<12)input|=(SNES_PAD_RIGHT|SNES_PAD_Y)<<((caster^1)*12);
        frame(input);body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);dashes+=(body[0x2b]&4) && abs((int16_t)coop_word(body+0x1a))>=0x300;last=0;
        for(unsigned d=0x1818;d<0x1d18;d+=32)if(g_ram[d] && g_ram[d+10]==0x0b) {
          ++flames;++last;visible+=g_ram[d+14]!=0;
          creator_samples+=abs((int)coop_word(g_ram+d+5)-(int)coop_word(body+5))<=32 && abs((int)coop_word(g_ram+d+8)-(int)coop_word(body+8))<=24;
          if(!stock)owners+=g_ram[d+12]!=caster+1 || g_ram[d+13]!=0xd5;
        }
        uint16_t actual[COOP_DASH_PIXELS];pictures+=coop_dash_pixels(actual,sx,sy)!=0;
        if(stock){memcpy(coop_dash_original[tick],actual,sizeof(actual));coop_dash_original_draw[tick]=coop_dash_displayed;}
        else {
          bool pixels=memcmp(coop_dash_original[tick],actual,sizeof(actual))!=0;
          if(pixels && !changed){unsigned missing=0,extra=0,color=0;for(unsigned i=0;i<COOP_DASH_PIXELS;++i)if(coop_dash_original[tick][i]!=actual[i]){missing+=!actual[i];extra+=!coop_dash_original[tick][i];color+=actual[i] && coop_dash_original[tick][i];}
            printf("Native dash first pixel difference: roster=%u caster=%u facing=%u lane=%u tick=%u native_only=%u coop_only=%u color=%u\n",coop_context.players[0].character,caster,facing,lane,tick,missing,extra,color);}
          changed+=pixels;const CoopDashDraw *prior=&coop_dash_original_draw[tick];bool different=prior->valid!=coop_dash_displayed.valid;
          const unsigned fields[]={0,1,2,3,10,11,14,15,0x11,0x12,0x16,0x17,0x18};
          if(prior->valid && coop_dash_displayed.valid) {
            for(unsigned f=0;f<sizeof(fields)/sizeof(fields[0]);++f)different|=prior->body[fields[f]]!=coop_dash_displayed.body[fields[f]];
            different|=coop_word(prior->body+5)!=coop_word(coop_dash_displayed.body+5) || coop_word(prior->body+8)!=coop_word(coop_dash_displayed.body+8);
          }
          models+=different;
        }
        if(tick==9) {
          const char *prefix=getenv("MMX2_DASH_ART_PICTURE");if(prefix){char path[1024];snprintf(path,sizeof(path),"%s.r%u-c%u-f%u-l%u.ppm",prefix,coop_context.players[0].character,caster,facing,lane);coop_vehicle_picture(path);}
          if(!stock){coop_dash_drawing=0;coop_combat_replay("actual active flame pixels and creator survive rollback");coop_dash_drawing=1;}
        }
      }
      coop_dash_drawing=0;
      printf("Native dash pixel decision: roster=%u caster=%u facing=%u lane=%u dash=%u flames=%u visible=%u near=%u draws=%u pictures=%u picture_differences=%u model_differences=%u foreign_owner=%u other_uploads=%u retained=%u\n",
          coop_context.players[0].character,caster,facing,lane,dashes,flames,visible,creator_samples,coop_dash_flame_draws,pictures,changed,models,owners,coop_dash_uploads,last);
      check(dashes,"real native controls perform a grounded dash");
      if(stock) {
        check(flames && visible && creator_samples && coop_dash_flame_draws && pictures>=4 && !last && !coop_dash_displayed.valid &&
            g_ram[0x1fb3]==lives && (body[0x27]&127)==initial_hp,"original dash supplies positive source pixels and naturally retires");
        check(X2ZeroGeometrySelect(&shape,false) && X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"dash control restores co-op geometry and attachment");
      } else {
        X2CoopContextCapture(&coop_context,g_ram);bool resources=g_ram[0x1fb3]==lives;
        for(unsigned s=0;s<2;++s)resources&=(coop_context.players[s].body[0x27]&127)==hp[s] && !memcmp(energy[s],coop_context.players[s].energy,sizeof(energy[s]));
        if(!flames || !visible || !creator_samples || !coop_dash_flame_draws || pictures<4 || changed || models || owners || last || coop_dash_displayed.valid || !resources || (stress && !coop_dash_uploads))coop_dash_missing|=1u<<(coop_context.players[0].character*2+caster);
        coop_combat_replay("native dash pixels and natural retirement retain source resources and rollback");
      }
    }
  }
  check(RtlLoadSnapshotFromMemory(saved,n),"native dash returns to its untouched source");free(saved);free(ready);
}
