#include "x2_coop_hud.h"
#include <string.h>
bool X2CoopHudPresent(const Ppu *p) {
  return p && p->oam[0]==0x5008 && p->oam[1]==0x3486 && !(p->highOam[0]&1);
}
static void sprite(const Ppu *p,uint16_t *out,unsigned width,unsigned height,int x,int y,unsigned tile,unsigned palette,
                    const X2ShotArt *art,const uint16_t colors[256],bool inverted) {
  for(unsigned dy=0;dy<16;++dy)for(unsigned dx=0;dx<16;++dx) {
    int px=x+(int)dx,py=y+(int)dy;if(px<0 || px>=(int)width || py<0 || py>=(int)height)continue;
    unsigned sy=inverted?15-dy:dy;
    unsigned number=(tile+sy/8*16+dx/8)&255,color=0;
    if(art) {
      unsigned at=number*32+(sy&7)*2;
      for(unsigned plane=0;plane<4;++plane)
        color|=((art->tiles[at+(plane/2)*16+plane%2]>>(7-(dx&7)))&1)<<plane;
    } else {
      unsigned at=(PPU_objTileAdr1(p)+number*16+(sy&7))&32767;
      unsigned lo=p->vram[at],hi=p->vram[(at+8)&32767],shift=7-(dx&7);
      color=((lo>>shift)&1)|(((lo>>(shift+8))&1)<<1)|(((hi>>shift)&1)<<2)|(((hi>>(shift+8))&1)<<3);
    }
    if(color)out[py*width+px]=(uint16_t)(32768|colors[128+palette*16+color]);
  }
}
static void meter(const Ppu *p,uint16_t *out,unsigned width,unsigned height,int x,int icon_y,
                  unsigned value,unsigned max,unsigned palette,const uint16_t *colors,bool inverted) {
  /* Same overlapping strips, partial cells and reverse OAM order as native
   * $00:D52C/$D643, and X1's qualified coop_meter_row. */
  struct {int y;unsigned tile;} strips[8];unsigned count=0;
  if(max>32)max=32;
  if(value>max)value=max;
  if(inverted)value=max-value;
  int top=64,remaining=(int)value;
  while(remaining>0) {
    remaining-=8;int y=top-(remaining<0?remaining*2:0);
    strips[count].y=y;strips[count++].tile=0x80;top=y-16;
  }
  remaining=(int)max-(int)value;
  do {
    remaining-=8;int y=top-(remaining<0?remaining*2:0);
    strips[count].y=y;strips[count++].tile=0x82;top=y-16;
  }while(remaining>=0);
  strips[count].y=top;strips[count++].tile=0x84;
  for(int i=(int)count-1;i>=0;--i) {
    unsigned tile=strips[i].tile;
    int y=strips[i].y+icon_y-80;
    if(inverted) {
      y=icon_y+80-strips[i].y;
      if(tile==0x80)tile=0x82;else if(tile==0x82)tile=0x80;
    }
    sprite(p,out,width,height,x,y,tile,palette,NULL,colors,inverted);
  }
}
static void badge(const Ppu *p,uint16_t *pixels,unsigned width,unsigned height,int x,int y,
                  unsigned palette,const X2ShotArt *art,const uint16_t *colors,
                  const X2ZeroAssets *zero,bool inverted) {
  if(!inverted) {
    sprite(p,pixels,width,height,x,y,palette==2?0x86:0x28,palette,art,colors,false);
    if(zero)for(unsigned row=0;row<16;++row)for(unsigned col=0;col<16;++col) {
      int color=X2ZeroAssetsHudColor(zero,col,row);
      if(color>=0)pixels[(y+row)*width+x+col]=(uint16_t)(32768|color);
    }
    return;
  }
  /* Keep the native inverted frame while its character/weapon symbol stays
   * upright. X1 uses the same panel inset and native partial-cell order. */
  sprite(p,pixels,width,height,x,y,0x86,palette,NULL,colors,true);
  uint16_t icon[16*16]={0};
  sprite(p,icon,16,16,0,0,palette==2?0x86:0x28,palette,art,colors,false);
  unsigned bottom=palette==3?14:13;
  for(unsigned row=3;row<=bottom;++row)for(unsigned col=2;col<14;++col) {
    if(row==bottom && (col==2 || col==13))continue;
    unsigned source=row-(palette==3);
    int color=zero?X2ZeroAssetsHudColor(zero,col,source):-1;
    pixels[(y+row)*width+x+col]=color>=0?(uint16_t)(32768|color):icon[source*16+col];
  }
}
void X2CoopHudRenderLayout(const Ppu *p,const X2CoopContext *s,const X2ZeroAssets *zero,
                      const uint8_t *rom,size_t size,unsigned maximum,
                      int only,bool compact,uint16_t *pixels) {
  bool stacked=compact && only<0;
  unsigned width=only>=0 || stacked?32:64,height=stacked?196:96;
  memset(pixels,0,width*height*sizeof(*pixels));
  for(unsigned seat=0;seat<2;++seat) {
    if(only>=0 && (unsigned)only!=seat)continue;
    const X2CoopPlayer *player=&s->players[seat];if(player->status==X2_COOP_ABSENT)continue;
    bool inverted=stacked && player->character==X2_COOP_ZERO;
    int x=only>=0 || stacked?0:(int)seat*32,icon_y=inverted?100:80;
    unsigned hp=player->status==X2_COOP_FALLEN?0:player->body[0x27]&127;
    meter(p,pixels,width,height,x,icon_y,hp,maximum,2,p->cgram,inverted);
    badge(p,pixels,width,height,x,icon_y,2,NULL,p->cgram,
        player->character==X2_COOP_ZERO?zero:NULL,inverted);
    unsigned weapon=player->body[0x33];if(!weapon || weapon>16 || (weapon&1))continue;
    uint16_t colors[256];memcpy(colors,p->cgram,sizeof(colors));
    X2ShotArt art;X2ShotArtInit(&art,p->vram);
    if(!X2NativePalette(rom,size,0x40+weapon,48,colors) || !X2ShotArtWeapon(&art,rom,size,weapon))continue;
    meter(p,pixels,width,height,x+16,icon_y,player->energy[weapon-1],28,3,colors,inverted);
    badge(p,pixels,width,height,x+16,icon_y,3,&art,colors,NULL,inverted);
  }
}
void X2CoopHudRender(const Ppu *p,const X2CoopContext *s,const X2ZeroAssets *zero,
                      const uint8_t *rom,size_t size,unsigned maximum,uint16_t *pixels) {
  X2CoopHudRenderLayout(p,s,zero,rom,size,maximum,-1,false,pixels);
}
