#include "x2_coop_hud.h"
#include <string.h>
bool X2CoopHudPresent(const Ppu *p) {
  return p && p->oam[0]==0x5008 && p->oam[1]==0x3486 && !(p->highOam[0]&1);
}
static void sprite(const Ppu *p,uint16_t *out,int x,int y,unsigned tile,unsigned palette,
                    const X2ShotArt *art,const uint16_t colors[256]) {
  for(unsigned dy=0;dy<16;++dy)for(unsigned dx=0;dx<16;++dx) {
    int px=x+(int)dx,py=y+(int)dy;if(px<0 || px>=64 || py<0 || py>=96)continue;
    unsigned number=(tile+dy/8*16+dx/8)&255,color=0;
    if(art) {
      unsigned at=number*32+(dy&7)*2;
      for(unsigned plane=0;plane<4;++plane)
        color|=((art->tiles[at+(plane/2)*16+plane%2]>>(7-(dx&7)))&1)<<plane;
    } else {
      unsigned at=(PPU_objTileAdr1(p)+number*16+(dy&7))&32767;
      unsigned lo=p->vram[at],hi=p->vram[(at+8)&32767],shift=7-(dx&7);
      color=((lo>>shift)&1)|(((lo>>(shift+8))&1)<<1)|(((hi>>shift)&1)<<2)|(((hi>>(shift+8))&1)<<3);
    }
    if(color)out[py*64+px]=(uint16_t)(32768|colors[128+palette*16+color]);
  }
}
static void meter(const Ppu *p,uint16_t *out,int x,unsigned value,unsigned max,unsigned palette,const uint16_t *colors) {
  /* Same overlapping strips, partial cells and reverse OAM order as native
   * $00:D52C/$D643, and X1's qualified coop_meter_row. */
  struct {int y;unsigned tile;} strips[8];unsigned count=0;
  if(max>32)max=32;
  if(value>max)value=max;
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
  for(int i=(int)count-1;i>=0;--i)sprite(p,out,x,strips[i].y,strips[i].tile,palette,NULL,colors);
}
void X2CoopHudRender(const Ppu *p,const X2CoopContext *s,const X2ZeroAssets *zero,
                      const uint8_t *rom,size_t size,unsigned maximum,uint16_t *pixels) {
  memset(pixels,0,64*96*sizeof(*pixels));
  for(unsigned seat=0;seat<2;++seat) {
    const X2CoopPlayer *player=&s->players[seat];if(player->status==X2_COOP_ABSENT)continue;
    int x=(int)seat*32;
    unsigned hp=player->status==X2_COOP_FALLEN?0:player->body[0x27]&127;
    meter(p,pixels,x,hp,maximum,2,p->cgram);sprite(p,pixels,x,80,0x86,2,NULL,p->cgram);
    if(player->character==X2_COOP_ZERO)for(unsigned y=0;y<16;++y)for(unsigned dx=0;dx<16;++dx) {
      int color=X2ZeroAssetsHudColor(zero,dx,y);
      if(color>=0)pixels[(80+y)*64+x+dx]=(uint16_t)(32768|color);
    }
    unsigned weapon=player->body[0x33];if(!weapon || weapon>16 || (weapon&1))continue;
    uint16_t colors[256];memcpy(colors,p->cgram,sizeof(colors));
    X2ShotArt art;X2ShotArtInit(&art,p->vram);
    if(!X2NativePalette(rom,size,0x40+weapon,48,colors) || !X2ShotArtWeapon(&art,rom,size,weapon))continue;
    meter(p,pixels,x+16,player->energy[weapon-1],28,3,colors);
    sprite(p,pixels,x+16,80,0x28,3,&art,colors);
  }
}
