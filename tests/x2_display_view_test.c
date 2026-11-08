/* Bounded source/presentation component test. Native gameplay and resource
 * transition qualification remain the executable acceptance gates. */
#include "../src/x2_display_view.c"
#include <stdio.h>
#include <stdlib.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"FAIL %d: %s\n",__LINE__,#x);exit(1);}}while(0)
uint8_t g_ram[0x20000];
unsigned char g_snesrecomp_last_hdmaen;
int snes_frame_counter;
static Snes machine;Snes *g_snes=&machine;
static Cart cart;
static X2CoopContext context;
static X2CoopWorldDrawList world;
static int seat;
static bool private_submission;
int X2Display_PresentationSeat(void){return seat;}
int X2Display_ExpandStageScroll(uint16_t camera,uint16_t scroll){int v=(camera&~255)|(scroll&255);if(v-camera>128)v-=256;else if(v-camera< -128)v+=256;return v;}
bool X2CoopRuntimePresentationView(unsigned s,int *x,int *y){*x=(int)s*256;*y=0;return true;}
const X2CoopContext *X2CoopRuntimeVisibleContext(void){return &context;}
const X2CoopWorldDrawList *X2CoopRuntimeVisibleWorld(void){return &world;}
bool X2CoopRuntimePrivateDraw(const X2CoopWorldDraw *d){(void)d;return private_submission;}
const X2ShotArt *X2CoopRuntimeVisibleShotArt(unsigned s){(void)s;return NULL;}
uint8_t cart_read(Cart *c,uint8_t bank,uint16_t adr){size_t p=(bank&127)*32768+(adr&32767);return p<c->romImageSize?c->rom[p]:0;}
static uint8_t *at(unsigned a){return cart.rom+((a>>16)&127)*32768+(a&32767);}
static void put(unsigned a,unsigned value,unsigned bytes){for(unsigned i=0;i<bytes;++i)at(a)[i]=(uint8_t)(value>>(i*8));}
static void ramword(unsigned a,unsigned v){g_ram[a]=(uint8_t)v;g_ram[a+1]=(uint8_t)(v>>8);}
int main(void){
  /* Native private submission order precedes creator identity, even when
   * the caller enumerates P1 first. Exercise both directions in the actual
   * compositor; these are presentation components, not native contact data. */
  const uint16_t red=0x801f,blue=0xfc00;
  PpuExtraObject planes[2]={
    {.width=1,.height=1,.stride=1,.priority=2,.oamSlot=108,.order=4,.pixels=&red},
    {.width=1,.height=1,.stride=1,.priority=2,.oamSlot=108,.order=3,.pixels=&blue}};
  uint16_t depth[1]={0},color[1]={0};uint64_t order[1]={UINT64_MAX};
  CHECK(PpuComposeExtraObjects(planes,2,0,0,1,0,depth,color,order) && color[0]==blue);
  planes[0].order=2;planes[1].order=5;order[0]=UINT64_MAX;
  CHECK(PpuComposeExtraObjects(planes,2,0,0,1,0,depth,color,order) && color[0]==red);
  static Ppu p;static uint32_t pixels[224][256];static uint8_t guest[0x20000];static uint16_t vram[0x8000],cgram[256],oam[256];
  cart.rom=calloc(1,0x200000);CHECK(cart.rom);cart.romImageSize=0x200000;machine.cart=&cart;
  p.bgmode=1;p.bgXsc[0]=0x50;p.screenEnabled[0]=1;p.inidisp=15;
  p.renderBuffer=(uint8_t*)pixels;p.renderPitch=sizeof(pixels[0]);
  for(unsigned i=0;i<32;++i)p.brightnessMult[i]=(uint8_t)((i<<3)|(i>>2));
  ramword(0x9c5,0x8000);g_ram[0x9c7]=0x28;
  g_ram[0xe801]=1;for(unsigned i=0;i<256;++i)ramword(0x2a00+i*2,1);
  for(unsigned i=0;i<4;++i){put(0x288000+i*2,0,2);put(0x288008+i*2,1,2);}
  for(unsigned y=0;y<8;++y){p.vram[y]=255;p.vram[16+y]=0xff00;}
  p.cgram[1]=31;p.cgram[2]=31<<5;
  memcpy(guest,g_ram,sizeof(guest));memcpy(vram,p.vram,sizeof(vram));memcpy(cgram,p.cgram,sizeof(cgram));memcpy(oam,p.oam,sizeof(oam));
  seat=0;CHECK(X2Display_BeginIndependentFrame(&p));X2Display_DrawIndependentLine(&p,1);CHECK(pixels[0][32]==0xff0000);
  seat=1;CHECK(X2Display_BeginIndependentFrame(&p));X2Display_DrawIndependentLine(&p,1);CHECK(pixels[0][32]==0x00ff00);
  CHECK(!memcmp(guest,g_ram,sizeof(guest)) && !memcmp(vram,p.vram,sizeof(vram)) && !memcmp(cgram,p.cgram,sizeof(cgram)) && !memcmp(oam,p.oam,sizeof(oam)));
  /* Two authored palette spans coexist in one raster line. Selecting the
   * second view does not upload its palette into the guest. */
  seat=0;ramword(0xf800,0xfa02);ramword(0xf802,0xfa07);ramword(0xfa05,0xa000);
  put(0x29a000,2,1);put(0x29a003,0x17,1);put(0x29a004,1,1);put(0x29a005,128,2);
  put(0x069dd1,0x1a,2);put(0x069dd3,0x1e,2);put(0x069deb,0x40,2);put(0x069ded,0x46,2);
  put(0x069e11,0xa000,2);put(0x069e13,0,1);put(0x069e14,65535,2);
  put(0x069e17,0xa020,2);put(0x069e19,0,1);put(0x069e1a,65535,2);
  put(0x05a002,31,2);put(0x05a022,31<<10,2);
  /* Change the fake ROM identity to invalidate derived phase caches. */
  cache_stage=UINT_MAX;
  CHECK(X2Display_BeginIndependentFrame(&p));X2Display_DrawIndependentLine(&p,1);
  CHECK(pixels[0][127]==0xff0000 && pixels[0][128]==0x0000ff);CHECK(p.cgram[1]==31);
  /* A submitted large object's full Y remains offscreen even though its
   * wrapped native OAM Y would be 32. Hidden submissions stay hidden. */
  memset(g_ram+0xf800,0,512);world.count=1;X2CoopWorldDraw *d=&world.actors[0];
  d->address[0]=0x18;d->address[1]=0x0d;d->body[0]=d->body[0xe]=1;d->body[5]=32;d->body[8]=32;d->body[9]=1;
  put(0x0d8000,0x0d9000,3);put(0x0d9000,0x0da000,3);put(0x0da000,1,1);put(0x0da001,0x30,1);
  p.obsel=3;p.screenEnabled[0]=16;p.cgram[129]=31;for(unsigned y=0;y<8;++y)p.vram[0x6000+y]=255;
  CHECK(X2Display_BeginIndependentFrame(&p));X2Display_DrawIndependentLine(&p,33);CHECK(pixels[32][32]==0);
  d->body[9]=0;d->body[0xe]=0;CHECK(X2Display_BeginIndependentFrame(&p));X2Display_DrawIndependentLine(&p,33);CHECK(pixels[32][32]==0);
  d->body[0xe]=1;CHECK(X2Display_BeginIndependentFrame(&p));X2Display_DrawIndependentLine(&p,33);CHECK(pixels[32][32]==0xff0000);
  private_submission=true;CHECK(X2Display_BeginIndependentFrame(&p));X2Display_DrawIndependentLine(&p,33);CHECK(pixels[32][32]==0);
  free(cart.rom);puts("X2 independent source/composition component checks passed");return 0;
}
