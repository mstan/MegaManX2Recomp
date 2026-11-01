#include "x2_coop_runtime.h"
#include "x2_zero_geometry.h"
#include "snes/interp_bridge.h"
#include "snes/snes.h"
#include "snes/cart.h"
#include "snes/ppu.h"
#include "common_rtl.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern uint8_t g_ram[0x20000];
extern Snes *g_snes;
extern Ppu *g_ppu;
static X2CoopContext *context;
static const X2ZeroAssets *assets;
static X2CoopController controller;
static struct { X2CoopRegisters entry, result; uint8_t pass; } terrain;
static X2ZeroAnimationMap animations;
static X2ZeroGeometry geometry;
static uint16_t zero_pixels[128*128];
static PpuExtraObject zero_object;
static unsigned word(const uint8_t *p) {return p[0]|(unsigned)p[1]<<8;}

const X2CoopController *X2CoopRuntimeController(void) {return &controller;}
static void boundary(CpuState *cpu,uint32_t pc) {
  if(!context)return;
  if((pc&65535)==0x9430 && !controller.pass)context->players[1].input=RtlGetPadState(1);
  int route=X2CoopControllerBoundary(&controller,context,cpu,g_ram,pc);
  if(route<0) {
    fprintf(stderr,"[x2-coop] inconsistent native controller frame at $%06X\n",(unsigned)pc);
    abort(); /* Cannot continue an unbalanced guest frame. Never repair S. */
  }
  if(!X2ZeroGeometrySelect(&geometry,context->players[context->current].character==X2_COOP_ZERO))abort();
  if(route)interp_bridge_pre_opcode_redirect((uint32_t)route);
}
static void animation(CpuState *cpu,uint32_t pc) {
  if(!context || cpu->D!=X2_COOP_BODY)return;
  X2CoopPlayer *p=&context->players[context->current];
  if(p->character!=X2_COOP_ZERO || g_ram[X2_COOP_BODY+0x16]!=0)return;
  if((pc&65535)==0xc690)X2ZeroAnimationStart(&animations,assets,cpu->A&255,&p->zero_animation);
  else X2ZeroAnimationAdvance(assets,&p->zero_animation);
}
static void chr(CpuState *cpu,uint32_t pc) {
  (void)pc;
  if(!context || cpu->D!=X2_COOP_BODY || context->players[context->current].character!=X2_COOP_ZERO)return;
  /* PHP already ran. Return through the real PLP/RTL, keeping X's CHR
   * allocations while the private original X3 plane draws Zero. */
  g_ram[X2_COOP_BODY+0x17]&=127;
  interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0xc9b6);
}
static void terrain_boundary(CpuState *cpu,uint32_t pc) {
  if(!context)return;
  if((pc&65535)==0xc31d) {
    if(!terrain.pass) {terrain.entry=X2CoopRegistersCapture(cpu);terrain.pass=1;}
    return;
  }
  if(!terrain.pass || cpu->S!=terrain.entry.s || cpu->D!=X2_COOP_BODY) {
    fprintf(stderr,"[x2-coop] inconsistent native terrain frame\n");abort();
  }
  if(terrain.pass==1 && context->players[1].status==X2_COOP_ALIVE) {
    terrain.result=X2CoopRegistersCapture(cpu);
    if(!X2CoopContextSelect(context,g_ram,1))abort();
    if(!X2ZeroGeometrySelect(&geometry,true))abort();
    X2CoopRegistersRestore(cpu,&terrain.entry);terrain.pass=2;
    interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0xc31d);
    return;
  }
  if(terrain.pass==2) {
    if(!X2CoopContextSelect(context,g_ram,0))abort();
    if(!X2ZeroGeometrySelect(&geometry,false))abort();
    X2CoopRegistersRestore(cpu,&terrain.result);
  }
  X2CoopContextCapture(context,g_ram);terrain.pass=0;
}
bool X2CoopRuntimeAttach(X2CoopContext *s,const X2ZeroAssets *a) {
  if(context || !X2CoopContextValid(s) || !a || s->current ||
      s->players[0].character!=X2_COOP_X || s->players[1].character!=X2_COOP_ZERO ||
      s->players[0].status!=X2_COOP_ALIVE || s->players[1].status!=X2_COOP_ALIVE ||
      !g_snes || !g_snes->cart)return false;
  X2ZeroAnimationMap map;
  if(!X2ZeroAnimationMapBuild(&map,g_snes->cart->rom,g_snes->cart->romImageSize,a))return false;
  if(!X2ZeroGeometryInit(&geometry,g_snes->cart->rom,g_snes->cart->romImageSize))return false;
  if(!interp_bridge_add_pre_opcode_hook(0x089430,boundary) ||
     !interp_bridge_add_pre_opcode_hook(0x0894c3,boundary) ||
     !interp_bridge_add_pre_opcode_hook(0x08c690,animation) ||
     !interp_bridge_add_pre_opcode_hook(0x08c673,animation) ||
     !interp_bridge_add_pre_opcode_hook(0x08c9b9,chr) ||
     !interp_bridge_add_pre_opcode_hook(0x08c31d,terrain_boundary) ||
     !interp_bridge_add_pre_opcode_hook(0x08c325,terrain_boundary))return false;
  memset(&controller,0,sizeof(controller));memset(&terrain,0,sizeof(terrain));
  animations=map;context=s;assets=a;
  X2CoopControllerSetRoutingEnabled(true);
  return true;
}
bool X2CoopRuntimeDetach(void) {
  if(controller.pass || terrain.pass || (context && context->current))return false;
  X2CoopControllerSetRoutingEnabled(false);
  if(context && !X2ZeroGeometrySelect(&geometry,false))return false;
  if(context && g_ppu)PpuSetExtraObjects(g_ppu,NULL,0);
  context=NULL;assets=NULL;memset(&controller,0,sizeof(controller));
  return true;
}
void X2CoopRuntimePrepareFrame(void) {
  if(!context || !g_ppu)return;
  const X2CoopPlayer *p=&context->players[1];
  const uint8_t *body=context->current==1?g_ram+X2_COOP_BODY:p->body;
  if(p->status!=X2_COOP_ALIVE || !p->zero_animation.valid || !body[0x0e] ||
      !X2ZeroAssetsRenderPose(assets,p->zero_animation.pose,(body[0x11]&64)!=0,zero_pixels,128)) {
    PpuSetExtraObjects(g_ppu,NULL,0);return;
  }
  zero_object=(PpuExtraObject){
    .x=(int)word(body+5)-(int)word(g_ram+0x1e5d)-64,
    .y=(int)word(body+8)-(int)word(g_ram+0x1e60)-72,
    .width=128,.height=128,.stride=128,
    .priority=(body[0x11]>>4)&3,.oamSlot=127,.order=1,.pixels=zero_pixels};
  PpuSetExtraObjects(g_ppu,&zero_object,1);
}
