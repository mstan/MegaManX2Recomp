/* VIS-015: native frame plus independent OBJ-removal controls. */
extern void X2DrawPpuFrame(void);
#include "common_rtl.h"
#include "snes/dma.h"
static unsigned overlap_priority_input_active,overlap_priority_input;
static void coop_overlap_priority_input(CpuState *cpu,uint32_t pc) {
  (void)pc;if(!overlap_priority_input_active || ((cpu->D+cpu->X)&65535)!=X2_COOP_BODY)return;
  /* A display input at the real native draw boundary, after animation has
   * set its attributes. No pixel, visibility or success result is supplied. */
  for(unsigned seat=0;seat<2;++seat) {uint8_t *body=coop_hurt_body(seat);body[0x11]=(uint8_t)((body[0x11]&~0x30u)|overlap_priority_input);}
}

/* Same native palette/HDMA/scanout as X2DrawPpuFrame, with only the
 * comparison's Zero plane removed through the existing extra-object API. */
static bool coop_overlap_visual_draw(unsigned kind,PpuExtraObject *zero) {
  X2CoopRuntimePrepareFrame();const PpuExtraObject *objects=g_ppu->extraObjects;size_t count=g_ppu->extraObjectCount;
  PpuExtraObject filtered[64];size_t kept=0;bool found=false;check(count<=64,"native overlap object list stays bounded");
  for(size_t i=0;i<count;++i) {
    bool body=objects[i].oamSlot==127 && objects[i].width==128 && objects[i].height==128;
    if(body){*zero=objects[i];found=true;}if(!body || (kind!=1 && kind!=3 && kind!=5))filtered[kept++]=objects[i];
  }
  PpuSetExtraObjects(g_ppu,filtered,kept);
  uint16_t original_colors[256],draw_colors[256],original_hud[16];
  memcpy(original_colors,g_ppu->cgram,sizeof(original_colors));memcpy(draw_colors,original_colors,sizeof(draw_colors));
  bool palette=X2CoopRuntimeRenderPalette(draw_colors),hud=X2CoopRuntimeHasHud();int pilot=X2CoopRuntimeHiddenPilot();uint16_t original_pilot=0;
  if(palette)memcpy(g_ppu->cgram+144,draw_colors+144,16*sizeof(uint16_t));
  if(hud)for(unsigned i=0;i<16;++i){original_hud[i]=g_ppu->oam[i*2];g_ppu->oam[i*2]=(g_ppu->oam[i*2]&255)|0xe000;}
  if(pilot>=0){original_pilot=g_ppu->oam[pilot*2];g_ppu->oam[pilot*2]=(original_pilot&255)|0xe000;}
  SimpleHdma hdma_chans[8];dma_startDma(g_dma,g_snesrecomp_last_hdmaen,true);
  for(int ch=0;ch<8;++ch)SimpleHdma_Init(&hdma_chans[ch],&g_dma->channel[ch]);
  for(int line=0;line<=224;++line){ppu_runLine(g_ppu,line);for(int ch=0;ch<8;++ch)SimpleHdma_DoLine(&hdma_chans[ch]);}
  if(palette)memcpy(g_ppu->cgram+144,original_colors+144,16*sizeof(uint16_t));
  if(hud)for(unsigned i=0;i<16;++i)g_ppu->oam[i*2]=original_hud[i];if(pilot>=0)g_ppu->oam[pilot*2]=original_pilot;
  PpuSetExtraObjects(g_ppu,objects,count);
  return found;
}

/* The reference raster removes native OBJ for the controls but does not
 * export their RGBA capture. Read original 4bpp opacity from real OAM/VRAM;
 * take colors from a native OBJ-only scanout with imported Zero removed. */
static void coop_overlap_native_source(uint32_t *raw,unsigned width,unsigned left) {
  check(PPU_objSize(g_ppu)==0,"original overlap scene uses native8/16-pixel OBJ pieces");memset(raw,0,(size_t)width*224*4);
  for(unsigned slot=0;slot<127;++slot) {
    unsigned xy=g_ppu->oam[slot*2],at=g_ppu->oam[slot*2+1],hi=g_ppu->highOam[slot/4]>>(slot%4*2),attr=at>>8,side=(hi&2)?16:8;
    int ox=(int)((xy&255)|((hi&1)<<8)),oy=(int)(xy>>8);if(ox>=256)ox-=512;if(oy>=240)oy-=256;
    for(unsigned y=0;y<side;++y)for(unsigned x=0;x<side;++x) {
      int sx=ox+(int)x+(int)left,sy=oy+(int)y;if(sx<0 || sx>=(int)width || sy<0 || sy>=224)continue;
      unsigned tx=(attr&64)?side-1-x:x,ty=(attr&128)?side-1-y:y,tile=((at&255)+ty/8*16+tx/8)&255;
      unsigned base=(attr&1?PPU_objTileAdr2(g_ppu):PPU_objTileAdr1(g_ppu))+tile*16+(ty&7),shift=7-(tx&7);
      unsigned lo=g_ppu->vram[base&32767],hi_bits=g_ppu->vram[(base+8)&32767];
      unsigned color=((lo>>shift)&1)|(((lo>>(shift+8))&1)<<1)|(((hi_bits>>shift)&1)<<2)|(((hi_bits>>(shift+8))&1)<<3);
      if(color){uint32_t pixel;memcpy(&pixel,g_ppu->renderBuffer+(size_t)sy*g_ppu->renderPitch+sx*4,4);raw[(size_t)sy*width+sx]=pixel|0xff000000u;}
    }
  }
}
static void coop_overlap_visual_check(void) {
  bool reference=getenv("MMX2_OVERLAP_REFERENCE")!=NULL;int prior=snesrecomp_desktop_new_renderer();
  if(reference){snesrecomp_desktop_set_new_renderer(0);check(X2Display_SetFixedAspect("native"),"reference overlap selects the supported native view");}
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap),*frozen=malloc(cap);
  check(source && frozen,"native overlap visual sources allocate");size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"native overlap source saves");
  check(interp_bridge_add_pre_opcode_hook(0x00d42a,coop_overlap_priority_input),"native display-priority input registers after animation");
  unsigned character_x=coop_context.players[0].character==X2_COOP_X?0:1;
  unsigned origin_x=coop_word(coop_hurt_body(character_x)+5),origin_y=coop_word(coop_hurt_body(character_x)+8);
  for(unsigned facing=0;facing<2;++facing)for(unsigned obscured=0;obscured<2;++obscured) {
    check(RtlLoadSnapshotFromMemory(source,n),"native overlap lane restores its clear source");
    for(unsigned tick=0;tick<4;++tick)frame((facing?SNES_PAD_LEFT:SNES_PAD_RIGHT)|((facing?SNES_PAD_LEFT:SNES_PAD_RIGHT)<<12));
    for(unsigned seat=0;seat<2;++seat) {
      uint8_t *body=coop_hurt_body(seat);coop_place(body,origin_x,origin_y);memcpy(body+0x22,body+5,2);memcpy(body+0x24,body+8,2);memset(body+0x1a,0,4);body[4]=body[7]=0;body[0x28]=128;
      /* Controlled native OBJ priority is an input to composition. This
       * does not qualify authored priority propagation (VIS-016). */

    }
    frame(0);
    for(unsigned tick=0;tick<8;++tick)frame(0);
    overlap_priority_input=obscured?0:0x20;overlap_priority_input_active=1;
    frame(0);frame(0);overlap_priority_input_active=0;

    check(!reference || (!(g_ppu->renderFlags&kPpuRenderFlags_NewRenderer) && !g_ppu->extraLeftRight),"actual overlap uses the selected reference raster");
    const uint8_t *body=coop_hurt_body(character_x);int cx=(int)coop_word(body+5)-(int)coop_word(g_ram+0x1e5d),cy=(int)coop_word(body+8)-(int)coop_word(g_ram+0x1e60);
    int x0=cx-48,y0=cy-56,w=96,h=80;unsigned width=256+g_ppu->extraLeftRight*2,left=g_ppu->extraLeftRight;
    check(x0>=0 && x0+w<256 && y0>=0 && y0+h<224,"actual overlapping players fit the original native comparison region");
    size_t bytes=(size_t)width*224*4;uint32_t *pictures[4],*raw[2],*capture=calloc(1,bytes),*original=malloc(bytes);
    check(capture && original,"native overlap comparison pixels allocate");for(unsigned row=0;row<224;++row)memcpy(original+(size_t)row*width,g_ppu->renderBuffer+(size_t)row*g_ppu->renderPitch,width*4);
    for(unsigned i=0;i<4;++i) {pictures[i]=malloc(bytes);check(pictures[i]!=NULL,"native overlap control allocates");}
    for(unsigned i=0;i<2;++i) {raw[i]=malloc(bytes);check(raw[i]!=NULL,"native source OBJ pixels allocate");}
    size_t fn=RtlSaveSnapshotToMemory(frozen,cap);check(fn,"actual overlapped frame saves before presentation controls");
    unsigned rendered_zero_priority=255;
    for(unsigned kind=0;kind<(reference?6u:5u);++kind) {
      check(RtlLoadSnapshotFromMemory(frozen,fn),"native overlap renders one identical frozen frame");PpuClearOverlayBindings(g_ppu);PpuClearOverlayCaptures(g_ppu);memset(capture,0,bytes);
      if(kind>=2 && kind<=4) {
        check(PpuBindOverlaySurface(g_ppu,kPpuOverlaySource_Obj,(uint8_t*)capture,width*4) &&
            PpuSetOverlayCapture(g_ppu,kPpuOverlaySource_Obj,x0,y0,w,h,kPpuOverlayFlag_RemoveFromGame) &&
            PpuSetOverlayOamRange(g_ppu,0,kind==2?127:128),"existing OBJ capture removes native X from the comparison");
      }
      if(kind>=4){ppu_write(g_ppu,0x2c,0x10);ppu_write(g_ppu,0x2d,0);}
      PpuExtraObject zero_plane={0};check(coop_overlap_visual_draw(kind,&zero_plane),"actual imported Zero plane is available to the comparison");if(!kind)rendered_zero_priority=zero_plane.priority;
      if(kind<4)for(unsigned row=0;row<224;++row)memcpy(pictures[kind]+(size_t)row*width,g_ppu->renderBuffer+(size_t)row*g_ppu->renderPitch,width*4);
      if(kind==2)memcpy(raw[1],capture,bytes);
      if(kind==4) {
        memset(raw[0],0,bytes);
        for(unsigned row=0;row<zero_plane.height;++row)for(unsigned col=0;col<zero_plane.width;++col)if(zero_plane.pixels[row*zero_plane.stride+col]&32768) {
          int sx=zero_plane.x+(int)col+(int)left,sy=zero_plane.y+(int)row;if(sx<0 || sx>=(int)width || sy<0 || sy>=224)continue;
          uint32_t color;memcpy(&color,g_ppu->renderBuffer+(size_t)sy*g_ppu->renderPitch+sx*4,4);raw[0][(size_t)sy*width+sx]=color|0xff000000u;
        }
      }
      if(kind==5)coop_overlap_native_source(raw[1],width,left);
      const char *prefix=getenv("MMX2_OVERLAP_VISUAL_PICTURE");if(prefix && !kind) {char path[1024];snprintf(path,sizeof(path),"%s.r%u-f%u-o%u.ppm",prefix,coop_context.players[0].character,facing,obscured);coop_vehicle_picture(path);}
    }
    PpuClearOverlayBindings(g_ppu);PpuClearOverlayCaptures(g_ppu);
    unsigned different=0,mutual=0,x_only=0,zero_only=0,world=0,occluded[2]={0},source_pixels[2]={0},changed=0;
    for(int y=y0;y<y0+h;++y)for(int x=x0;x<x0+w;++x) {
      size_t at=(size_t)y*width+x+left;uint32_t actual=pictures[0][at]&0xffffff,xcolor=pictures[1][at]&0xffffff,zcolor=pictures[2][at]&0xffffff,bg=pictures[3][at]&0xffffff;
      bool xp=xcolor!=bg,zp=zcolor!=bg;uint32_t expected=xp?xcolor:zp?zcolor:bg;
      different+=actual!=expected;changed+=actual!=(original[at]&0xffffff);
      if(xp && zp && xcolor!=zcolor)++mutual;else if(xp && !zp)++x_only;else if(!xp && zp)++zero_only;else if(!xp && !zp)++world;
      for(unsigned i=0;i<2;++i)if(raw[i][at]>>24) {++source_pixels[i];uint32_t color=raw[i][at]&0xffffff;occluded[i]+=color!=bg && (i?xcolor:zcolor)==bg;}
    }
    printf("Native overlap visual decision: roster=%u facing=%u obscured=%u different=%u original_diff=%u mutual=%u X_edges=%u Zero_edges=%u world=%u sources=%u/%u occluded=%u/%u priorities=%u/%u rendered_Zero_priority=%u\n",coop_context.players[0].character,facing,obscured,different,changed,mutual,x_only,zero_only,world,source_pixels[0],source_pixels[1],occluded[0],occluded[1],(coop_hurt_body(0)[0x11]>>4)&3,(coop_hurt_body(1)[0x11]>>4)&3,rendered_zero_priority);
    check(!changed,"frozen overlap redraw matches the actual native gameplay pixels");
    check(source_pixels[0] && source_pixels[1],"independent controls capture both actual source character sprites");
    check(!different,"native X stays in front only at opaque overlap while transparent edges and actual world remain intact");
    if(!obscured)check(mutual>10 && x_only>10 && zero_only>10 && world>10,"real native pixels exercise overlap, both transparent outlines and world background");
    else check(occluded[0] && occluded[1],"actual native background occludes both low-priority character sprites");
    check(RtlLoadSnapshotFromMemory(frozen,fn),"overlap comparison restores the actual native frame");coop_combat_replay("actual overlap, transparency and world occlusion survive rollback");
    for(unsigned i=0;i<4;++i)free(pictures[i]);for(unsigned i=0;i<2;++i)free(raw[i]);free(capture);free(original);
  }
  check(RtlLoadSnapshotFromMemory(source,n),"native overlap visual check restores original gameplay");free(source);free(frozen);
  if(reference){snesrecomp_desktop_set_new_renderer(prior);check(X2Display_SetFixedAspect(NULL),"reference overlap restores adaptive rendering");PreparePpuFrame();}
}
