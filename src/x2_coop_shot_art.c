#include "x2_coop_shot_art.h"
#include <string.h>
static unsigned word(const uint8_t *p) {return p[0]|(unsigned)p[1]<<8;}
static bool read_rom(const uint8_t *r,size_t size,unsigned a,unsigned *v,unsigned n) {
  size_t p=((a>>16)&127)*32768+(a&32767);
  if((a&65535)<32768 || p>size || n>size-p)return false;
  *v=0;for(unsigned i=0;i<n;++i)*v|=(unsigned)r[p+i]<<(i*8);return true;
}
void X2ShotArtInit(X2ShotArt *art,const uint16_t vram[0x8000]) {
  for(unsigned i=0;i<X2_SHOT_TILE_BYTES;i+=2) {
    unsigned v=vram[0x6000+i/2];art->tiles[i]=(uint8_t)v;art->tiles[i+1]=(uint8_t)(v>>8);
  }
}
bool X2ShotArtWeapon(X2ShotArt *art,const uint8_t *rom,size_t size,unsigned weapon) {
  if(!art || !rom || weapon>16 || (weapon&1))return false;
  unsigned a;
  if(!read_rom(rom,size,0x69664+0x3e + weapon,&a,2))return false;
  a|=0x60000;
  for(unsigned i=0;i<64;++i,a+=7) {
    unsigned count,target,source;
    if(!read_rom(rom,size,a,&count,2))return false;
    if(count&1)return true;
    if(!count || !read_rom(rom,size,a+2,&target,2) || !read_rom(rom,size,a+4,&source,3))return false;
    size_t from=((source>>16)&127)*32768+(source&32767);
    if((source&65535)<32768 || from>size || count>size-from || target<0x6000 || target*2+count>0xe000)return false;
    memcpy(art->tiles+(target-0x6000)*2,rom+from,count);
  }
  return false;
}
bool X2NativePalette(const uint8_t *rom,size_t size,unsigned key,unsigned offset,uint16_t colors[256]) {
  if(!rom || !colors || key>512 || offset>255)return false;
  unsigned a;
  if(!read_rom(rom,size,0x6817a+key,&a,2))return false;
  a|=0x60000;
  for(unsigned i=0;i<32;++i,a+=4) {
    unsigned count,source,dest;
    if(!read_rom(rom,size,a,&count,1))return false;
    if(!count)return true;
    if(!read_rom(rom,size,a+1,&source,2) || !read_rom(rom,size,a+3,&dest,1) || dest+offset+count>256)return false;
    for(unsigned j=0;j<count;++j) {
      unsigned color;if(!read_rom(rom,size,0x50000|(source+j*2),&color,2))return false;
      colors[dest+offset+j]=(uint16_t)(color&32767);
    }
  }
  return false;
}
bool X2ShotArtUpload(X2ShotArt *art,const uint8_t *rom,size_t size,
                     const uint8_t *ram,const uint8_t *b) {
  if(!art || !rom || !ram || !b)return false;
  /* Original $08:C9B8: source cache is a 16-bit addition, destination is
   * $18 * 16 VRAM words. Six-byte records end at a zero count or bit 15. */
  unsigned table=word(b+0x31),off;
  if(!read_rom(rom,size,0x50000|((table+(b[0x17]&127)*2)&65535),&off,2))return false;
  unsigned a=(table+off)&65535,base=word(ram+0x18000+b[0x10]*2);
  for(unsigned record=0;record<64;++record,a=(a+6)&65535) {
    unsigned count,source,target;
    if(!read_rom(rom,size,0x50000|a,&count,1))return false;
    if(!count)return true;
    if(!read_rom(rom,size,0x50000|((a+1)&65535),&source,3) ||
       !read_rom(rom,size,0x50000|((a+4)&65535),&target,2))return false;
    unsigned dest=((target&32767)+b[0x18]*16)&32767,length=count*16;
    if(dest<0x6000 || dest*2+length>0xe000)return false;
    source=(source&0xff0000)|((source+base)&65535);
    for(unsigned i=0;i<length;++i) {
      unsigned address=(source&0xff0000)|((source+i)&65535),value;
      if((address>>16)==0x7e || (address>>16)==0x7f)value=ram[address&0x1ffff];
      else if(!read_rom(rom,size,address,&value,1))return false;
      art->tiles[(dest-0x6000)*2+i]=(uint8_t)value;
    }
    if(target&32768)return true;
  }
  return false;
}
bool X2ShotArtRender(const X2ShotArt *art,const uint8_t *rom,size_t size,
                     const uint8_t *b,const uint16_t *colors,uint16_t *pixels,X2ShotImage *image) {
  if(!art || !rom || !b || !colors || !pixels || !image)return false;
  unsigned table,a,n;
  if(!read_rom(rom,size,0xd8000+b[0x16]*3,&table,3) ||
     !read_rom(rom,size,table+(b[0x17]&127)*3,&a,3) ||
     !read_rom(rom,size,a,&n,1) || n>64)return false;
  memset(pixels,0,X2_SHOT_CANVAS*X2_SHOT_CANVAS*sizeof(*pixels));
  int left=128,top=128,right=-128,bottom=-128;
  for(int i=(int)n-1;i>=0;--i) {
    unsigned piece;if(!read_rom(rom,size,a+1+(unsigned)i*4,&piece,4))return false;
    unsigned flags=piece&255,tile=(piece>>24)+b[0x18],side=flags&32?16:8;
    int x=(int8_t)(piece>>8),y=(int8_t)(piece>>16);
    unsigned attributes=(flags&0xdf)|(b[0x11]&63);
    if(b[0x11]&64) {x=-x-(int)side;attributes^=64;}
    if(b[0x11]&128) {y=-y-(int)side;attributes^=128;}
    if(x<-128 || y<-128 || x+(int)side>128 || y+(int)side>128)return false;
    if(x<left)left=x;
    if(y<top)top=y;
    if(x+(int)side>right)right=x+(int)side;
    if(y+(int)side>bottom)bottom=y+(int)side;
    unsigned base=((attributes&1)*256+(tile&255))*32;
    for(unsigned dy=0;dy<side;++dy)for(unsigned dx=0;dx<side;++dx) {
      unsigned tx=attributes&64?side-1-dx:dx,ty=attributes&128?side-1-dy:dy;
      unsigned at=(base+(ty/8)*512+(tx/8)*32+(ty&7)*2)&8191,color=0;
      for(unsigned plane=0;plane<4;++plane)
        color|=((art->tiles[at+(plane/2)*16+plane%2]>>(7-(tx&7)))&1)<<plane;
      if(color)pixels[(y+(int)dy+128)*256+x+(int)dx+128]=
          (uint16_t)(0x8000|(colors[128+((attributes>>1)&7)*16+color]&32767));
    }
  }
  image->x=left;image->y=top;image->width=n?(unsigned)(right-left):0;image->height=n?(unsigned)(bottom-top):0;
  return true;
}
