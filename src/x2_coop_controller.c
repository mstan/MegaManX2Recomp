#include "x2_coop_controller.h"
#include <string.h>
static bool routing_enabled;
bool X2CoopControllerRoutingEnabled(void) { return routing_enabled; }
void X2CoopControllerSetRoutingEnabled(bool enabled) { routing_enabled=enabled; }

X2CoopRegisters X2CoopRegistersCapture(CpuState *c) {
  cpu_mirrors_to_p(c);
  X2CoopRegisters r={c->A,c->X,c->Y,c->S,c->D,c->DB,c->P};
  return r;
}
void X2CoopRegistersRestore(CpuState *c,const X2CoopRegisters *r) {
  c->A=r->a;c->X=r->x;c->Y=r->y;c->D=r->d;c->DB=r->db;
  c->P=r->p;cpu_p_to_mirrors(c);
}
int X2CoopControllerBoundary(X2CoopController *p,X2CoopContext *s,
                             CpuState *c,uint8_t ram[0x20000],uint32_t pc,unsigned partner_mode) {
  pc&=0x7fffff;
  if (pc!=0x089430 && pc!=0x0894c3) return 0;
  if (!p || !c || !ram || !X2CoopContextValid(s)) return -1;
  unsigned primary=s->anchor,secondary=primary^1;
  bool paused=(partner_mode&X2_COOP_PRIMARY_PAUSED)!=0;
  if(partner_mode>6)return -1;
  partner_mode&=3;
  if (c->emulation || (c->PB&0x7f)!=8 || c->D!=X2_COOP_BODY || p->pass>3 || partner_mode>2) return -1;
  if (pc==0x089430) {
    if (p->pass>=2) return s->current==secondary ? 0 : -1;
    if (p->pass || s->current!=primary || (s->players[primary].status!=X2_COOP_ALIVE &&
        !(partner_mode==X2_COOP_PARTNER_DEATH && s->players[primary].status==X2_COOP_FALLEN))) return -1;
    p->entry=X2CoopRegistersCapture(c);p->pass=1;
    X2CoopPlayer *player=&s->players[primary];
    if(player->status==X2_COOP_FALLEN)return 0;
    if(paused)return ((unsigned)c->PB<<16)|0x94c3;
    if(ram[0x1f63]) {
      /* The original capsule/weapon demonstration owns all three native
       * action words. Preserve its edges and resume personal history at
       * its actual last held value; local pads cannot rewrite the movie. */
      player->previous_actions=(uint16_t)(ram[X2_COOP_BODY+0x36]|(unsigned)ram[X2_COOP_BODY+0x37]<<8);
    } else {
      uint16_t actions=X2CoopActions(player->input,ram+0xffc0);
      X2CoopApplyActions(ram+X2_COOP_BODY,actions,player->previous_actions);
      player->previous_actions=actions;
    }
    return 0;
  }
  if (!p->pass || c->S!=p->entry.s) return -1;
  if (p->pass==1) {
    if (s->current!=primary) return -1;
    bool death=partner_mode==X2_COOP_PARTNER_DEATH;
    if (!partner_mode || (!death && ram[0x1f63]) ||
        s->players[secondary].status!=(death?X2_COOP_FALLEN:X2_COOP_ALIVE)) {
      X2CoopContextCapture(s,ram);p->pass=0;return 0;
    }
    p->result=X2CoopRegistersCapture(c);p->fire_command=ram[0x1f1e];
    if (!(death?X2CoopContextSelectFallen(s,ram,secondary):X2CoopContextSelect(s,ram,secondary))) return -1;
    /* $00:CE7E..CE90 prepares last position and the fire command before the
     * native controller. The second seat needs its own preparation. */
    if (!ram[0x1f2b]) {
      memcpy(ram+X2_COOP_BODY+0x22,ram+X2_COOP_BODY+5,2);
      memcpy(ram+X2_COOP_BODY+0x24,ram+X2_COOP_BODY+8,2);
    }
    ram[0x1f1e]=0;
    uint8_t *body=ram+X2_COOP_BODY;
    X2CoopPlayer *player=&s->players[secondary];
    if(!death) {
      uint16_t actions=X2CoopActions(player->input,ram+0xffc0);
      X2CoopApplyActions(body,actions,player->previous_actions);player->previous_actions=actions;
    }
    X2CoopRegistersRestore(c,&p->entry);p->pass=(uint8_t)(death?3:2);
    /* Keep the caller's slow/FastROM bank: changing $88 to $08 would alter
     * bus timing for the second pass even though both map to the same ROM. */
    return ((unsigned)c->PB<<16)|0x9430;
  }
  if (s->current!=secondary) return -1;
  ram[X2_COOP_BODY+0x2c]=0; /* Native $00:CEA8 is also seat-owned. */
  if (!(s->players[primary].status==X2_COOP_FALLEN?
      X2CoopContextSelectFallen(s,ram,primary):X2CoopContextSelect(s,ram,primary))) return -1;
  ram[0x1f1e]=p->fire_command;
  X2CoopRegistersRestore(c,&p->result);p->pass=0;
  return 0;
}
