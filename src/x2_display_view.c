/* X1's independent-view compositor adapted to X2's actual world streams,
 * resource controllers, layout directory and completed draw submissions.
 * Rendering never selects a player or modifies guest memory. */
#include "x2_display.h"
#include "x2_coop_runtime.h"
#include "snes/ppu.h"
#include "snes/snes.h"
#include "snes/cart.h"
#include <string.h>
#include <limits.h>
extern Snes *g_snes;
extern uint8_t g_ram[0x20000];
enum { WORLD_PIECES=112, EXTRA_PIECES=256, RESOURCE_PHASES=32 };
typedef struct ResourceEvent {uint16_t x,y;uint8_t kind,phase;} ResourceEvent;
typedef struct Palette {uint16_t colors[256];uint8_t valid[256];} Palette;
typedef struct IndependentFrame {
  const uint8_t *rom;size_t size;
  uint8_t ram[0x20000];
  int x,y,dx,dy;
  unsigned stage,events,count;
  ResourceEvent event[256];
  uint8_t phase[3][8192];
  PpuExtraObject objects[EXTRA_PIECES];
  uint16_t pixels[WORLD_PIECES][256];
} IndependentFrame;
static IndependentFrame independent_frames[2];
static IndependentFrame *active_frame=&independent_frames[0];
#define frame (*active_frame)
static uint8_t split_pixels[512*224*4];
/* Derived ROM caches have finite capacity and are never simulation state. */
static unsigned cache_stage=UINT_MAX;
static const uint8_t *cache_rom;
static uint8_t chr[16][65536],chr_valid[16][2048],chr_ready[16];
static Palette palettes[RESOURCE_PHASES];
static uint8_t palette_ready[RESOURCE_PHASES];
static uint8_t lift_chr[1024],lift_chr_ready;
static unsigned word(const uint8_t *p){return p[0]|(unsigned)p[1]<<8;}
static bool rom_read(unsigned a,unsigned n,unsigned *v){
  size_t p=((a>>16)&127)*32768+(a&32767);
  if((a&65535)<32768 || p>frame.size || n>frame.size-p)return false;
  *v=0;for(unsigned i=0;i<n;++i)*v|=(unsigned)frame.rom[p+i]<<(i*8);return true;
}
static unsigned resource_list(unsigned directory,unsigned phase){
  unsigned start,end,list;
  if(!rom_read(directory+frame.stage*2,2,&start) ||
     !rom_read(directory+frame.stage*2+2,2,&end) || end<start)return 0;
  unsigned phases=(end-start)/2;
  /* The alternate $00:B1B9 entry deliberately adds five to these stages'
   * normal directory indices; the extra lists follow their normal block. */
  if(directory==0x069dd1 && (frame.stage==4 || frame.stage==6))phases+=5;
  if(phase>=phases || !rom_read(directory+start+phase*2,2,&list))return 0;
  return directory+list;
}
static void prepare_chr(unsigned phase){
  if(phase>=16 || chr_ready[phase])return;
  chr_ready[phase]=1;
  unsigned a=resource_list(0x069d6a,phase);
  for(unsigned n=0;a && n<64;++n,a+=9){
    unsigned count,dest,source;
    if(!rom_read(a,2,&count) || !count)return;
    if(!rom_read(a+2,2,&dest) || !rom_read(a+4,3,&source) ||
       (dest&15) || (count&31) || dest*2+count>65536)return;
    for(unsigned i=0;i<count;++i){unsigned b;
      if(!rom_read((source&0xff0000)|((source+i)&65535),1,&b))return;
      chr[phase][dest*2+i]=(uint8_t)b;
    }
    memset(chr_valid[phase]+dest/16,1,count/32);
  }
}
static const Palette *prepare_palette(unsigned phase){
  if(phase>=RESOURCE_PHASES)return NULL;
  if(palette_ready[phase])return &palettes[phase];
  palette_ready[phase]=1;
  Palette *p=&palettes[phase];
  /* Retail uploads are partial. Resolve retained groups from ROM rather
   * than borrowing another view's current CGRAM. */
  if(phase)*p=*prepare_palette(phase-1);
  unsigned a=resource_list(0x069dd1,phase);
  for(unsigned n=0;a && n<64;++n,a+=3){
    unsigned source,dest;
    if(!rom_read(a,2,&source) || source==65535)return p;
    if(!rom_read(a+2,1,&dest) || dest>240)return p;
    for(unsigned i=0;i<16;++i){unsigned c;
      if(!rom_read(0x050000|((source+i*2)&65535),2,&c))return p;
      p->colors[dest+i]=(uint16_t)(c&32767);p->valid[dest+i]=1;
    }
  }
  return p;
}
static void prepare_events(void){
  frame.events=0;
  bool first_phase[3]={true,true,true};
  memset(frame.phase[0],frame.ram[0x1f19],8192);
  memset(frame.phase[1],frame.ram[0x1f1a],8192);
  memset(frame.phase[2],frame.ram[0x1f18],8192);
  for(unsigned col=0;col<256;++col){
    unsigned first=word(frame.ram+0xf800+col*2),end=word(frame.ram+0xf802+col*2);
    if(first<0xfa02 || end>0xfffc || end<first || (end-first)%5)continue;
    for(unsigned flag=first;flag<end;flag+=5){
      unsigned a=word(frame.ram+flag+3),kind,id,param,y,x;
      if(a<32768 || !rom_read(0x290000|a,1,&kind) || (kind&15)!=2 ||
         !rom_read(0x290000|((a+3)&65535),1,&id) ||
         (id<0x15 || id>0x1a) ||
         !rom_read(0x290000|((a+4)&65535),1,&param) ||
         !rom_read(0x290000|((a+1)&65535),2,&y) ||
         !rom_read(0x290000|((a+5)&65535),2,&x))continue;
      x&=8191;y&=8191;
      if(id<=0x17){unsigned kind=id==0x15?2:id-0x16;
        if(first_phase[kind]){memset(frame.phase[kind],param>>4,8192);first_phase[kind]=false;}
        memset(frame.phase[kind]+x,param&15,8192-x);
      }else if(frame.events<256)
        frame.event[frame.events++]=(ResourceEvent){(uint16_t)x,(uint16_t)y,(uint8_t)id,(uint8_t)param};
    }
  }
}
static unsigned resource_phase(unsigned kind,int x,int y){
  unsigned phase=x>=0 && x<8192?frame.phase[kind][x]:frame.ram[kind==2?0x1f18:kind?0x1f1a:0x1f19];
  /* Native $01:FD1F uses high/low nibbles on the two sides of each
   * controller. Loaded records retain their authored column ordering. */
  for(unsigned i=0;i<frame.events;++i){const ResourceEvent *e=&frame.event[i];
    if(e->kind==(kind==2?0x18:0x19+kind) && x>=(int)e->x-128 && x<(int)e->x+128)
      phase=y<e->y?e->phase>>4:e->phase&15;
  }
  if(kind==1 && ((frame.stage==4 && (frame.ram[0x1fc9]&64)) ||
             (frame.stage==6 && (frame.ram[0x1fc3]&64))))phase+=5;
  return phase;
}
/* The stage-two lift's file is absent from the native OBJ cache until the
 * anchor crosses its class-$15 resource controller. A remote view must use
 * that controller's original file without uploading over the anchor's VRAM.
 * This is the bounded $34/group-$36 resource, not a replacement OBJ loader. */
static bool lift_resource(const uint8_t *b,unsigned *destination,unsigned *attributes,
                          unsigned *tile_base,const uint8_t **tiles,uint16_t colors[256]){
  if(frame.stage!=2 || b[0x16]!=0x36)return false;
  unsigned phase=resource_phase(2,(int)word(b+5),(int)word(b+8));
  unsigned a=resource_list(0x2ab2d4,phase),key=0;
  for(unsigned i=0;a && i<64;++i,a+=6){
    if(!rom_read(a,1,&key) || key==255)return false;
    if(key==0x34)break;
  }
  if(!a || key!=0x34)return false;
  unsigned target,palette,offset,layout,run;
  if(!rom_read(a+1,2,&target) || !rom_read(a+3,2,&palette) ||
     !rom_read(a+5,1,&offset) ||
     !rom_read(0x2afb02+key*2,2,&layout) ||
     !rom_read(0x2afb02+layout,2,&run))return false;
  /* $00:AE17 copies this file in one final DMA record. Preserve its actual
   * placement, palette and priority, rather than assigning new sprite art. */
  if((run&255)*16!=sizeof(lift_chr) || !(run&0x8000))return false;
  unsigned base=target>>4,attr=((target>>12)&1)|(offset>>3)|0x20;
  bool native=phase==frame.ram[0x1f18] && frame.ram[0x18234]==(base&255) &&
              frame.ram[0x18334]==attr;
  if(native && b[0x18]==(base&255) && (b[0x11]&63)==attr)return false;
  if(!native && !lift_chr_ready){
    unsigned source,length;
    if(!rom_read(0x06fa01+key*5,3,&source) ||
       !rom_read(0x06fa04+key*5,2,&length) || length!=sizeof(lift_chr))return false;
    unsigned written=0;
    /* Original $00:B25E: MSB-first literal/back-reference groups, with a
     * six-bit length and ten-bit distance into the already decoded file. */
    while(written<length){
      unsigned flags;if(!rom_read(source,1,&flags))return false;
      if((++source&65535)==0)source+=32768;
      for(unsigned mask=128;mask && written<length;mask>>=1){
        unsigned value;if(!rom_read(source,1,&value))return false;
        if((++source&65535)==0)source+=32768;
        if(flags&mask){
          unsigned lo;if(!rom_read(source,1,&lo))return false;
          if((++source&65535)==0)source+=32768;
          unsigned count=value>>2,distance=((value&3)<<8)|lo;
          if(!count || !distance || distance>written || count>length-written)return false;
          while(count--){lift_chr[written]=lift_chr[written-distance];++written;}
        }else lift_chr[written++]=(uint8_t)value;
      }
    }
    lift_chr_ready=1;
  }
  /* An actor born before the upload can retain stale constructor fields.
   * Correct those fields locally while keeping completed native animation. */
  if(!native && !X2NativePalette(frame.rom,frame.size,palette,offset,colors))return false;
  *destination=(target&255)|((((target>>8)+((run>>8)&127))&255)<<8);
  *tile_base=base&255;*attributes=attr;*tiles=native?NULL:lift_chr;
  return *destination<32768 && *destination*2+sizeof(lift_chr)<=65536;
}
static unsigned tile_pixel(const uint16_t *v,unsigned a,unsigned x,unsigned y,unsigned bpp){
  unsigned value=0;
  for(unsigned pair=0;pair<bpp/2;++pair){unsigned bits=v[(a+pair*8+y)&32767];
    value|=((bits>>(7-x))&1)<<(pair*2);value|=((bits>>(15-x))&1)<<(pair*2+1);
  }
  return value;
}
static bool stage_tile(unsigned layer,int x,int y,unsigned *tile){
  if(x<0 || y<0 || x>=8192 || y>=8192)return false;
  unsigned layout=layer?0xec00:0xe800,defs=layer?0xa600:0x2800,ptr=layer?0x9c8:0x9c5;
  unsigned sid=frame.ram[layout+(unsigned)(y>>8)*32+(unsigned)(x>>8)];
  unsigned a=(defs+sid*512+((y>>4)&15)*32+((x>>4)&15)*2)&65535;
  unsigned block=frame.ram[a]|(unsigned)frame.ram[(a+1)&65535]<<8;
  a=(word(frame.ram+ptr)+block*8+((y>>3)&1)*4+((x>>3)&1)*2)&65535;
  unsigned lo=cart_read(g_snes->cart,frame.ram[ptr+2],(uint16_t)a);
  unsigned hi=cart_read(g_snes->cart,frame.ram[ptr+2],(uint16_t)(a+1));
  *tile=lo|(hi<<8);return true;
}
static uint16_t background(const Ppu *p,unsigned layer,int x,int y,int *color){
  static const unsigned low[]={8,7,1},high[]={12,11,3};
  unsigned bpp=layer==2?2:4,size=PPU_bigTiles(p,layer)?16:8;
  if(p->mosaic&(1u<<layer)){
    int m=(p->mosaic>>4)+1;
    int mod=x%m;if(mod<0)mod+=m;x-=mod;
    y-=(y-p->mosaicStartLine)%m;
  }
  int px=(x+p->hScroll[layer])&1023,py=(y+p->vScroll[layer])&1023;
  unsigned sc=p->bgXsc[layer],tx=(unsigned)px/size,ty=(unsigned)py/size;
  unsigned a=(sc&0xfc)*256+(tx&31)+(ty&31)*32;
  if((sc&1) && (tx&32))a+=1024;
  if((sc&2) && (ty&32))a+=(sc&1)?2048:1024;
  unsigned tile=p->vram[a&32767];int asset_x=-1,asset_y=-1;
  unsigned mode=frame.ram[0x1e99];
  bool stream=layer==0 || (layer==1 && (mode==2 || mode==4 || mode==14 || mode==16));
  if(layer<2 && size==8 && stream){
    int wx,wy;
    if(!layer){
      wx=X2Display_ExpandStageScroll((uint16_t)word(frame.ram+0x1e5d),p->hScroll[0])+frame.dx+x;
      wy=X2Display_ExpandStageScroll((uint16_t)word(frame.ram+0x1e60),p->vScroll[0])+frame.dy+y;
    }else{
      int sx=word(frame.ram+0x1e9d),sy=word(frame.ram+0x1ea0);
      wx=sx+(((p->hScroll[1]-sx+256)&511)-256)+x;
      wy=sy+(((p->vScroll[1]-sy+128)&255)-128)+y;
      int nx=word(frame.ram+0x1e5d),ny=word(frame.ram+0x1e60);
      wx+=(mode==2 || mode==14)?((nx+frame.dx)>>1)-(nx>>1):frame.dx;
      wy+=(mode==2 || mode==16)?((ny+frame.dy)>>1)-(ny>>1):frame.dy;
    }
    /* Match the local compositor using this layer's own source. A slower
     * parallax stream can still cross its finite origin after the foreground
     * has left the edge. Native columns and nonnegative sources stay exact. */
    if(x<0 && wx<0)wx=((wx%32)+32)%32;
    if(!stage_tile(layer,wx,wy,&tile))return 0;
    px=wx;py=wy;
    asset_x=layer && (mode==2 || mode==14)?wx*2-128:wx;
    asset_y=layer && (mode==2 || mode==16)?wy*2-112:wy;
  }else if(layer==2 && (x<0 || x>=256) &&
           !(p->screenEnabled[1]==4 && !(p->screenEnabled[0]&4)))return 0;
  int cx=px&(size-1),cy=py&(size-1);
  if(tile&0x4000)cx=(int)size-1-cx;
  if(tile&0x8000)cy=(int)size-1-cy;
  unsigned number=((tile&1023)+(unsigned)cx/8+(unsigned)cy/8*16)&1023;
  a=(PPU_bgTileAdr(p,layer)+number*bpp*4)&32767;
  unsigned pixel;const uint8_t *bits=NULL;
  if(asset_x>=0 && asset_x<8192 && asset_y>=0 && asset_y<8192){
    unsigned phase=resource_phase(0,asset_x,asset_y);prepare_chr(phase);
    /* A completed native upload supplies animated/live tiles for its own
     * phase. A pending upload must resolve from the destination's source. */
    if(phase<16 && chr_valid[phase][a/16] &&
       (phase!=frame.ram[0x1f19] || frame.ram[0x50]))bits=chr[phase]+a*2;
  }
  if(bits){bits+=(cy&7)*2;unsigned shift=7-(cx&7);
    pixel=((bits[0]>>shift)&1)|(((bits[1]>>shift)&1)<<1)|
          (((bits[16]>>shift)&1)<<2)|(((bits[17]>>shift)&1)<<3);
  }else pixel=tile_pixel(p->vram,a,(unsigned)cx&7,(unsigned)cy&7,bpp);
  if(!pixel)return 0;
  unsigned index=(((tile>>10)&7)<<bpp)|pixel;
  if(asset_x>=0 && asset_x<8192 && asset_y>=0 && asset_y<8192){
    unsigned phase=resource_phase(1,asset_x,asset_y);
    unsigned current=frame.ram[0x1f1a];
    if((frame.stage==4 && (frame.ram[0x1fc9]&64)) ||
       (frame.stage==6 && (frame.ram[0x1fc3]&64)))current+=5;
    const Palette *pal=prepare_palette(phase);
    /* The upload queue also contains ordinary palette animations. Its count
     * does not invalidate this phase's completed native CGRAM colors. */
    if(pal && pal->valid[index] && phase!=current)*color=pal->colors[index];
  }
  unsigned priority=tile&0x2000?(layer==2 && (p->bgmode&8)?15:high[layer]):low[layer];
  return (uint16_t)((priority<<12)|(layer<<8)|index);
}
static void world_objects(const Ppu *p){
  const X2CoopWorldDrawList *world=X2CoopRuntimeVisibleWorld();
  const X2CoopContext *context=X2CoopRuntimeVisibleContext();
  if(!world || !context)return;
  unsigned used=0;
  for(unsigned i=0;i<world->count && used<WORLD_PIECES;++i){
    const X2CoopWorldDraw *draw=&world->actors[i];const uint8_t *b=draw->body;
    if(X2CoopRuntimePrivateDraw(draw))continue; /* Already uses its creator's private plane. */
    unsigned address=word(draw->address);
    if((address!=X2_COOP_BODY && !b[0]) || !b[0xe])continue;
    unsigned table,a,n,owner=draw->owner?draw->owner-1:2;
    if(address==X2_COOP_BODY && owner<2 && context->players[owner].character==X2_COOP_ZERO)continue;
    if(!rom_read(0x0d8000+b[0x16]*3,3,&table) ||
       !rom_read(table+(b[0x17]&127)*3,3,&a) || !rom_read(a,1,&n) || n>64)continue;
    bool effect=address>=0x1818 && address<0x1d18;
    bool zero_orb=effect && b[10]==14 && b[2]==0x5a && b[0x16]==0x1d;
    /* Dash/death effects retain their real native effect uploads. Weapon
     * children share their creator's private weapon destination. */
    const X2ShotArt *art=effect && b[10]!=11 && b[10]!=14 && owner<2?X2CoopRuntimeVisibleShotArt(owner):NULL;
    uint16_t colors[256];memcpy(colors,p->cgram,sizeof(colors));
    if(art)X2NativePalette(frame.rom,frame.size,0x40+context->players[owner].body[0x33],48,colors);
    if(zero_orb)X2NativePalette(frame.rom,frame.size,0x100,0,colors);
    unsigned lift_destination=0,body_attributes=b[0x11],body_tile=b[0x18],lift_attributes;
    const uint8_t *lift_tiles=NULL;
    bool lift=lift_resource(b,&lift_destination,&lift_attributes,&body_tile,&lift_tiles,colors);
    if(lift)body_attributes=(body_attributes&0xc0)|lift_attributes;
    for(unsigned piece=0;piece<n && used<WORLD_PIECES && frame.count<EXTRA_PIECES;++piece){
      unsigned packed;if(!rom_read(a+1+piece*4,4,&packed))break;
      unsigned flags=packed&255,side=flags&32?16:8,attributes=(flags&0xdf)|(body_attributes&63);
      int x=(int8_t)(packed>>8),y=(int8_t)(packed>>16);
      if(b[0x11]&64){x=-x-(int)side;attributes^=64;}
      if(b[0x11]&128){y=-y-(int)side;attributes^=128;}
      x+=(int)word(b+5)-frame.x;y+=(int)word(b+8)-frame.y;
      if(x+(int)side<=-(int)p->extraLeftCur || x>=256+p->extraRightCur || y+(int)side<=0 || y>=224)continue;
      unsigned tile=((packed>>24)+body_tile)&255;
      unsigned base=((attributes&1)?PPU_objTileAdr2(p):PPU_objTileAdr1(p))+tile*16;
      uint16_t *pixels=frame.pixels[used];memset(pixels,0,256*sizeof(*pixels));
      for(unsigned dy=0;dy<side;++dy)for(unsigned dx=0;dx<side;++dx){
        unsigned tx=attributes&64?side-1-dx:dx,ty=attributes&128?side-1-dy:dy;
        unsigned adr=(base+(ty/8)*256+(tx/8)*16)&32767,pixel=0;
        if(lift_tiles && adr>=lift_destination && adr<lift_destination+sizeof(lift_chr)/2){
          unsigned at=(adr-lift_destination)*2+(ty&7)*2;
          for(unsigned plane=0;plane<4;++plane)pixel|=((lift_tiles[at+(plane/2)*16+plane%2]>>(7-(tx&7)))&1)<<plane;
        }else if(art && adr>=0x6000 && adr<0x7000){
          unsigned at=(adr-0x6000)*2+(ty&7)*2;
          for(unsigned plane=0;plane<4;++plane)pixel|=((art->tiles[at+(plane/2)*16+plane%2]>>(7-(tx&7)))&1)<<plane;
        }else pixel=tile_pixel(p->vram,adr,tx&7,ty&7,4);
        if(pixel){unsigned color=colors[128+((attributes>>1)&7)*16+pixel]&32767;
          if(zero_orb){unsigned r=color&31,g=(color>>5)&31,b=(color>>10)&31;
            if(b>r && b>g)color=b|((r<g?r:g)<<5)|(r<<10);}
          pixels[dy*16+dx]=(uint16_t)(0x8000|color);
        }
      }
      frame.objects[frame.count++]=(PpuExtraObject){.x=x,.y=y,.width=(uint16_t)side,.height=(uint16_t)side,.stride=16,
        .priority=(attributes>>4)&3,.math=((attributes>>1)&7)>=4,.oamSlot=(uint8_t)(16+used),.order=1,.pixels=pixels};
      ++used;
    }
  }
}
static bool begin_independent_frame(Ppu *p,int seat,int extra_dx,int extra_dy){
  int x,y;
  if(!p || !p->renderBuffer || seat<0 || !X2CoopRuntimePresentationView((unsigned)seat,&x,&y) ||
     !g_snes || !g_snes->cart || (p->bgmode&7)!=1)return false;
  active_frame=&independent_frames[seat];
  frame.rom=g_snes->cart->rom;frame.size=g_snes->cart->romImageSize;
  memcpy(frame.ram,g_ram,sizeof(frame.ram));frame.x=x;frame.y=y;
  frame.dx=x-(int)word(frame.ram+0x1e5d);frame.dy=y-(int)word(frame.ram+0x1e60);
  frame.stage=frame.ram[0x1fad];frame.count=0;
  if(frame.stage>12)return false;
  if(cache_stage!=frame.stage || cache_rom!=frame.rom){
    cache_stage=frame.stage;cache_rom=frame.rom;
    memset(chr_ready,0,sizeof(chr_ready));memset(chr_valid,0,sizeof(chr_valid));
    memset(palette_ready,0,sizeof(palette_ready));memset(palettes,0,sizeof(palettes));
    lift_chr_ready=0;
  }
  prepare_events();
  for(size_t i=0;i<p->extraObjectCount && frame.count<EXTRA_PIECES;++i){
    const PpuExtraObject *o=&p->extraObjects[i];
    if(o->order==UINT32_MAX && o->width<=16 && o->height<=16)continue;
    bool hud=X2CoopRuntimeHasHud() && i+1==p->extraObjectCount;
    if(hud && X2Display_LocalSplit())continue;
    PpuExtraObject object=*o;
    /* Runtime prepares private planes once for seat0. Their pixels and
     * lifetimes are shared; only their view-relative positions differ.
     * The final native HUD plane stays anchored in each local field. */
    if(!hud) {
      object.x+=extra_dx;object.y+=extra_dy;
    }
    frame.objects[frame.count++]=object;
  }
  if(X2Display_LocalSplit() && X2CoopRuntimeHasHud() && frame.count<EXTRA_PIECES) {
    const PpuExtraObject *hud=X2CoopRuntimeLocalHud((unsigned)seat);
    if(hud)frame.objects[frame.count++]=*hud;
  }
  world_objects(p);return true;
}
bool X2Display_BeginIndependentFrame(Ppu *p){
  return begin_independent_frame(p,X2Display_PresentationSeat(),0,0);
}
bool X2Display_BeginLocalSplitFrame(Ppu *p){
  int x[2],y[2];
  if(!X2Display_LocalSplit() || !p || p->extraLeftRight ||
      !X2CoopRuntimePresentationView(0,&x[0],&y[0]) ||
      !X2CoopRuntimePresentationView(1,&x[1],&y[1]))return false;
  return begin_independent_frame(p,0,0,0) &&
      begin_independent_frame(p,1,x[0]-x[1],y[0]-y[1]);
}
static bool window(const Ppu *p,unsigned layer,int x,int extra){
  unsigned flags=(p->windowsel>>(layer*4))&15;
  int l1=p->window1left==0?-extra:p->window1left,r1=p->window1right==255?255+extra:p->window1right;
  int l2=p->window2left==0?-extra:p->window2left,r2=p->window2right==255?255+extra:p->window2right;
  bool a=(x>=l1 && x<=r1)!=((flags&1)!=0),b=(x>=l2 && x<=r2)!=((flags&4)!=0);
  if(!(flags&2))return (flags&8) && b;
  if(!(flags&8))return a;
  switch((p->wbgobjlog>>(layer*2))&3){case 0:return a||b;case 1:return a&&b;case 2:return a!=b;default:return a==b;}
}
static bool condition(unsigned mode,bool inside){return mode==3 || (mode==1 && !inside) || (mode==2 && inside);}
static unsigned resolve_color(const Ppu *p,uint16_t pixel,int object,const int backgrounds[3]){
  unsigned layer=(pixel>>8)&15;
  if((layer==4 || layer==6) && object>=0)return (unsigned)object&32767;
  return layer<3 && backgrounds[layer]>=0?(unsigned)backgrounds[layer]:p->cgram[pixel&255];
}
static uint32_t color(const Ppu *p,uint16_t main,uint16_t sub,bool inside,int object,const int backgrounds[3]){
  unsigned rgb=resolve_color(p,main,object,backgrounds),layer=(main>>8)&15;
  bool clipped=condition(p->cgwsel>>6,inside);
  bool math=!condition((p->cgwsel>>4)&3,inside) && ((p->cgadsub&63)&(1u<<layer));
  unsigned other=p->fixedColor;bool half=math && (p->cgadsub&64) && !clipped;
  if(math && (p->cgwsel&2)){if(sub&255)other=resolve_color(p,sub,object,backgrounds);else half=false;}
  uint32_t result=0;
  for(unsigned component=0;component<3;++component){
    int c=clipped?0:(rgb>>(component*5))&31;
    if(math){int second=(other>>(component*5))&31;c+=p->cgadsub&128?-second:second;
      if(c<0)c=0;if(half)c/=2;if(c>31)c=31;}
    result|=(uint32_t)p->brightnessMult[c]<<(16-component*8);
  }
  return result;
}
void X2Display_DrawIndependentLine(Ppu *p,int line){
  if(line<1 || line>224)return;
  unsigned width=256+p->extraLeftCur+p->extraRightCur;
  if(width>kPpuBufWidth)return;
  uint32_t *out=(uint32_t*)(p->renderBuffer+(size_t)(line-1)*p->renderPitch);
  unsigned budget=256+p->extraLeftRight*2;
  if(budget*4>p->renderPitch || p->extraLeftCur>p->extraLeftRight || p->extraRightCur>p->extraLeftRight)return;
  memset(out,0,budget*sizeof(*out));
  if(p->inidisp&128)return;
  out+=p->extraLeftRight-p->extraLeftCur;
  uint16_t objects[kPpuBufWidth],colors[kPpuBufWidth];uint64_t order[kPpuBufWidth];
  for(unsigned i=0;i<width;++i){objects[i]=0x500;colors[i]=0;order[i]=UINT64_MAX;}
  PpuComposeExtraObjects(frame.objects,frame.count,line-1,-(int)p->extraLeftCur,width,
      PPU_objPriority(p)?(p->oamaddl&254)>>1:0,objects,colors,order);
  for(unsigned i=0;i<width;++i){
    int x=(int)i-p->extraLeftCur,bg_colors[3]={-1,-1,-1};uint16_t layers[4];
    for(unsigned layer=0;layer<3;++layer)layers[layer]=background(p,layer,x,line,&bg_colors[layer]);
    layers[3]=objects[i];
    uint16_t screen[2]={0x500,0x500};
    for(unsigned s=0;s<2;++s)for(unsigned layer=0;layer<4;++layer){
      unsigned bit=layer==3?16:1u<<layer,wl=layer==3?4:layer;
      if((p->screenEnabled[s]&bit) && (!(p->screenWindowed[s]&bit) ||
          !window(p,wl,x,p->extraLeftCur)) && layers[layer]>screen[s])screen[s]=layers[layer];
    }
    out[i]=color(p,screen[0],screen[1],window(p,5,x,p->extraLeftCur),colors[i]?colors[i]:-1,bg_colors);
  }
}
void X2Display_DrawLocalSplitLine(Ppu *p,int line){
  if(line<1 || line>224)return;
  uint8_t *native=p->renderBuffer;unsigned pitch=p->renderPitch;
  p->renderPitch=512*4;
  for(unsigned seat=0;seat<2;++seat){
    active_frame=&independent_frames[seat];p->renderBuffer=split_pixels+seat*256*4;
    X2Display_DrawIndependentLine(p,line);
  }
  p->renderBuffer=native;p->renderPitch=pitch;
  /* Keep the host's primary native field coherent for states and rewind. */
  memcpy(native+(size_t)(line-1)*pitch,split_pixels+(size_t)(line-1)*512*4,256*4);
}
void X2Display_CaptureLocalSplitNative(const Ppu *p){
  if(!X2Display_LocalSplit() || !p || !p->renderBuffer)return;
  /* Menus, arrivals and shared scripts retain their real native scanout. */
  for(unsigned y=0;y<224;++y)for(unsigned seat=0;seat<2;++seat)
    memcpy(split_pixels+((size_t)y*512+seat*256)*4,p->renderBuffer+(size_t)y*p->renderPitch,256*4);
}
int X2Display_DrawLocalSplit(uint8_t *dst,size_t pitch,const uint8_t *field,
                            int width,int height,double alpha){
  (void)field;(void)alpha;
  if(!X2Display_LocalSplit() || !dst || width!=512 || height!=224 || pitch<512*4)return 0;
  for(unsigned y=0;y<224;++y)memcpy(dst+(size_t)y*pitch,split_pixels+(size_t)y*512*4,512*4);
  return 1;
}
