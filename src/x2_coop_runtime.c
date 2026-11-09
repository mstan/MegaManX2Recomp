#include "x2_coop_runtime.h"
#include "x2_zero_geometry.h"
#include "x2_zero_audio.h"
#include "snes/apu.h"
#include "x2_coop_terrain.h"
#include "x2_coop_shot_art.h"
#include "x2_coop_hud.h"
#include "x2_coop_view.h"
#include "x2_display.h"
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
typedef struct NativePass {X2CoopRegisters entry,result;uint16_t pc;uint8_t pass;} NativePass;
static NativePass terrain,objects,contact,draw,solid;
/* Frozen Crystal supports live in an owned pool. A borrowed body must keep
 * its own occupant while the creator's actor remains at native D. */
typedef struct OwnedPlatform {NativePass contact;uint8_t owner,displaced[64],riders[2][9];} OwnedPlatform;
static OwnedPlatform owned_platform;
/* A native captor runs once with its construction-time victim projected.
 * Anchor is borrowed only until the original actor update returns. */
typedef struct CaptorPass {uint16_t slot,s;uint8_t active,anchor;} CaptorPass;
static CaptorPass captor;
typedef struct ViewSpawn {uint8_t active,count,cursor,columns[64];} ViewSpawn;
typedef struct ViewActor {uint16_t slot,s;uint8_t active,anchor;} ViewActor;
static ViewSpawn view_spawn;
static ViewActor view_actor;
static uint16_t visible_views[2][2],draw_camera[2];
static X2CoopWorldDrawList world_queued,world_completed,world_visible;
static uint8_t effect_owner[40];
static struct {NativePass contact;uint16_t slot,s;uint8_t active,owner[16];} item;
typedef struct Lifecycle {uint8_t enrolled[2],hold[2],armed[2],wipe,suspended,stage,menu_owner,menu_anchor,scene,deaths,wipe_lives,death_flags[7];} Lifecycle;
/* Retry enrollment is automatic like a new player, but already owns private
 * charge amounts. A voluntary return instead retains its injured body. */
enum { ENROLL_NEW, ENROLL_DONE, ENROLL_RETRY };
enum { LARGE_ACTORS=15, OWNED_PLATFORM_BYTES=27+1+64+18, CORE_ITEM_OFFSET=181,
       WORLD_DRAW_BYTES=1+128*35,
       VIEW_EXTRA_BYTES=X2_COOP_VIEW_STATE_BYTES+67+6+8+40+WORLD_DRAW_BYTES*3,
       CORE_STATE_BYTES=CORE_ITEM_OFFSET+48+LARGE_ACTORS+9+6+VIEW_EXTRA_BYTES };
static uint8_t riders[LARGE_ACTORS];
static Lifecycle life;
static X2ZeroAnimationMap animations;
static X2ZeroGeometry geometry;
static uint16_t zero_pixels[128*128];
static PpuExtraObject zero_object;
static uint16_t transport_pixels[X2_SHOT_CANVAS*X2_SHOT_CANVAS];
static PpuExtraObject transport_object;
/* Native shots within one player's pool share DMA destinations. Index zero
 * is that seat's atlas, including inherited bytes written by sibling shots.
 * The remaining entries retain the existing current-build state capacity. */
static X2ShotArt shot_art[2][9];
static X2ShotArt visible_art[2][9];
static uint8_t cached_weapon[2];
static X2CoopContext visible;
static uint16_t visible_camera[2];
enum { DEATH_ORBS=40 };
static uint8_t queued_orbs[DEATH_ORBS][32],completed_orbs[DEATH_ORBS][32],visible_orbs[DEATH_ORBS][32];
static uint16_t queued_orb_camera[2],completed_orb_camera[2],visible_orb_camera[2];
static uint16_t orb_pixels[DEATH_ORBS][16*16];
/* The native late draw list is bounded at128 descriptors. Auxiliary weapon
 * parts occupy their own actual submissions, independently of nine shots. */
static uint16_t shot_pixels[128][256*256];
static PpuExtraObject frame_objects[131+DEATH_ORBS];
static uint16_t hud_pixels[X2_COOP_HUD_COMPACT_WIDTH*X2_COOP_HUD_COMPACT_HEIGHT];
static uint16_t local_hud_pixels[2][32*96];
static PpuExtraObject local_hud[2];
static bool has_hud,compact_hud;
static int hidden_pilot=-1;
static bool shot_address(unsigned d) {return d>=X2_COOP_SHOTS && d<X2_COOP_SHOTS+X2_COOP_SHOT_BYTES && !((d-X2_COOP_SHOTS)%64);}
static bool auxiliary_address(unsigned d) {return d>=X2_COOP_AUX && d<X2_COOP_AUX+X2_COOP_AUX_BYTES && !((d-X2_COOP_AUX)%32);}
static bool effect_address(unsigned d) {return d>=0x1818 && d<0x1d18 && !((d-0x1818)%32);}
static bool private_dash(unsigned d,const uint8_t *body) {
  return effect_address(d) && body[10]==0x0b && body[13]==0xd5 &&
      body[12]>=1 && body[12]<=2 && body[0x16]==0x60;
}
static bool weapon_auxiliary(unsigned d,const uint8_t *body) {
  if(d<0xb48 || d>=0xcc8 || (d-0xb48)%32)return false;
  /* Native auxiliary dispatch F9EA:02->01844B (Slicer41),03->01849D (Chain47),05->018539
   * (Buster54 history),07->018589 (Wheel46). Other auxiliary resources,
   * including armor, charge particles and debris, retain native VRAM. */
  return (body[10]==2 && body[0x16]==0x41) || (body[10]==3 && body[0x16]==0x47) ||
      (body[10]==5 && body[0x16]==0x54) || (body[10]==7 && body[0x16]==0x46);
}
bool X2CoopRuntimePrivateDraw(const X2CoopWorldDraw *draw) {
  unsigned d=draw->address[0]|(unsigned)draw->address[1]<<8;
  return draw->owner && (shot_address(d) || weapon_auxiliary(d,draw->body) || private_dash(d,draw->body));
}
int X2CoopRuntimePrivateObjectOwner(const PpuExtraObject *object) {
  if(!object || object->oamSlot!=108 || object->order<2 || object->order>257)return -1;
  return (int)(object->order&1);
}
static void death_orb_queue(CpuState *cpu,uint32_t pc) {
  if(!context)return;
  if((pc&0x7fffff)==0x7e2073) {
    /* NMI can intentionally skip the entire native OAM upload on a lag
     * frame. Advance display metadata only at its actual DMA, not every
     * host NMI. Otherwise new bodies tint the previous displayed list.
     * Original08:8000 is copied to7E:2000 at boot: DMA08:8073 runs2073. */
    memcpy(visible_orbs,completed_orbs,sizeof(visible_orbs));
    memcpy(visible_orb_camera,completed_orb_camera,sizeof(visible_orb_camera));return;
  }
  if((pc&65535)==0xd2aa) {
    /* The Cx4 command has returned. A partially assembled next list must
     * never replace the metadata for its last completed native OAM. */
    memcpy(completed_orbs,queued_orbs,sizeof(completed_orbs));
    memcpy(completed_orb_camera,queued_orb_camera,sizeof(completed_orb_camera));return;
  }
  if((pc&65535)==0xd291) {
    memset(queued_orbs,0,sizeof(queued_orbs));
    /* Original D268..D271 freezes this list's camera before enqueue. */
    queued_orb_camera[0]=cpu_read16(cpu,cpu->DB,0x6621);
    queued_orb_camera[1]=cpu_read16(cpu,cpu->DB,0x6623);return;
  }
  /* D42A copies the body into the native Cx4 sprite list. Body physics can
   * advance again before the next NMI uploads that list. Capture here, at
   * exactly the same handoff, rather than sampling a newer WRAM position. */
  unsigned x=cpu->X;
  if(x>=0x1818 && x<0x1d18 && !((x-0x1818)%32) && g_ram[x] && g_ram[x+10]==14)
    memcpy(queued_orbs[(x-0x1818)/32],g_ram+x,32);
}
static unsigned word(const uint8_t *p) {return p[0]|(unsigned)p[1]<<8;}
static bool running(void) {return context && !life.wipe && !life.suspended;}
#ifdef SNESRECOMP_SUPPLEMENTAL_TIMING
static bool supplemental_replay(const CpuState *cpu) {
  (void)cpu;if(!context)return false;
  /* These flags describe real additional native passes. A borrowed AI,
   * item owner or draw seat remains the world's sole original work. F712
   * likewise updates one owner-bound effect once, even when its pass is2. */
  bool owned=objects.pass==2 && (objects.pc==0xcf80 || objects.pc==0xd0a0 ||
      objects.pc==0xd0c2 || objects.pc==0xd107 || objects.pc==0xd124);
  /* Owned-platform pass3 carries only the other rider in place of the sole
   * original carry. Only pass2 repeats work; the outer pool policy stays. */
  return controller.pass>=2 || terrain.pass==2 || owned || contact.pass==2 ||
      solid.pass==2 || owned_platform.contact.pass==2 || (item.active && item.contact.pass==2);
}
#endif
/* Stage-clear action1A still draws its native body after gameplay ends.
 * Keep that single actor's original Zero presentation through its actual
 * beam poses; its controller, timing and native result flow remain suspended. */
static bool zero_stage_departure(void) {
  return context && life.suspended && !life.wipe && g_ram[0xd1]==4 && g_ram[0xd2]==8 &&
      context->current==context->anchor && context->players[context->current].character==X2_COOP_ZERO &&
      context->players[context->current].status==X2_COOP_ALIVE &&
      g_ram[X2_COOP_BODY+1]==2 && g_ram[X2_COOP_BODY+2]==0x1a;
}
static bool zero_death_owner(void) {
  return context && life.wipe && g_ram[0xd1]==4 && g_ram[0xd2]==6 &&
      context->current==context->anchor && context->players[context->current].character==X2_COOP_ZERO &&
      context->players[context->current].status==X2_COOP_FALLEN &&
      g_ram[X2_COOP_BODY+1]==2 && g_ram[X2_COOP_BODY+2]==0x0c;
}
static bool zero_intro_arrival(void) {
  return context && life.suspended && !life.wipe && g_ram[0x1fad]==0 &&
      g_ram[0xd1]==4 && g_ram[0xd2]==4 && context->current==context->anchor &&
      context->players[context->current].character==X2_COOP_ZERO &&
      context->players[context->current].status==X2_COOP_ALIVE &&
      g_ram[X2_COOP_BODY+1]==2 &&
      (g_ram[X2_COOP_BODY+2]==0x5a || !g_ram[X2_COOP_BODY+2]);
}
static bool native_pilot_pose(const uint8_t *body) {
  /* X2 sequences7C/7D start at the second/final records of bike graph7B:
   * [8,00,68], [8,00,6A], [8,80,69]. Their native poses therefore use this
   * same original-Zero helmet presenter, including either direct tail entry.
   * X3 has no vehicle graph to alias; keep the native cadence and bike art. */
  return body[0x16]==0x6a || body[0x16]==0x6b ||
      (!body[0x16] && (body[0x17]&127)>=0x68 && (body[0x17]&127)<=0x6c);
}
/* Native refill/upgrade locks freeze ordinary secondary physics and owned
 * actors too. Fallen presentations use their separate controller mode. */
static bool partner_enabled(void) {return !life.scene && !g_ram[0x1f2b] && context->players[context->anchor^1].status==X2_COOP_ALIVE;}
static bool select_player(unsigned seat);
static void place_player(unsigned seat,unsigned x,unsigned y);
static unsigned transport_pose(const X2CoopTransport *t) {
  if(t->phase==2 || t->phase==4)return 0x3c;
  if(t->phase==1)return t->tick<5?0x3e + t->tick:0x3d;
  if(t->phase==5)return t->tick<2?0x3d:0x44-t->tick;
  return 255;
}
static void transport_body(uint8_t *b,const X2CoopPlayer *p) {
  memcpy(b,p->body,X2_COOP_BODY_BYTES);b[0x10]=255;b[0x16]=(g_ram[0x1fd0]&1)?0x18:0;b[0x17]=(uint8_t)transport_pose(&p->transport);b[0x18]=0;
  b[0x11]=(uint8_t)(0x22|(p->body[0x11]&64));b[0x31]=9;b[0x32]=0x96;
}
static bool transport_render(const X2ShotArt *art,const uint8_t *b,
    const uint16_t colors[256],X2ShotImage *image) {
  const uint8_t *rom=g_snes->cart->rom;size_t size=g_snes->cart->romImageSize;
  if(!X2ShotArtRender(art,rom,size,b,colors,transport_pixels,image))return false;
  /* 08:C335 initializes earned armor before original arrival. Class0 at
   * 01:82FA copies its body's pose/attributes to groups5D..5F. Their beam
   * arrangements use the same native9609 upload as the main body. Draw
   * backwards over the body in D3F9's actual B08/B28/AE8/body priority order.
   * All these parts share the body's palette/priority; retain one plane and
   * the existing serialized transport atlas, with no native update replay. */
  static const uint8_t back_to_front[]={0,2,1};
  for(unsigned i=0;i<3;++i) {
    unsigned part=back_to_front[i];if(!(g_ram[0x1fd0]&(2u<<part)))continue;
    uint8_t armor[32];memcpy(armor,b,sizeof(armor));armor[0x16]=(uint8_t)(0x5d+part);
    X2ShotImage piece;
    if(!X2ShotArtRender(art,rom,size,armor,colors,shot_pixels[0],&piece))return false;
    for(unsigned p=0;p<X2_SHOT_CANVAS*X2_SHOT_CANVAS;++p)
      if(shot_pixels[0][p]&32768)transport_pixels[p]=shot_pixels[0][p];
    if(piece.width && piece.height) {
      int left=image->x<piece.x?image->x:piece.x,top=image->y<piece.y?image->y:piece.y;
      int right=image->x+(int)image->width,bottom=image->y+(int)image->height;
      if(right<piece.x+(int)piece.width)right=piece.x+(int)piece.width;
      if(bottom<piece.y+(int)piece.height)bottom=piece.y+(int)piece.height;
      image->x=left;image->y=top;image->width=(unsigned)(right-left);image->height=(unsigned)(bottom-top);
    }
  }
  return true;
}
static void transport_art(unsigned seat,bool initialize) {
  X2CoopPlayer *p=&context->players[seat];
  if(p->character!=X2_COOP_X || transport_pose(&p->transport)==255)return;
  /* A transported actor has no shots. Reuse its already serialized first
   * private CHR cache for original X body uploads, leaving shared VRAM alone. */
  if(initialize)X2ShotArtInit(&shot_art[seat][0],g_ppu->vram);
  uint8_t b[X2_COOP_BODY_BYTES];transport_body(b,p);
  if(!X2ShotArtUpload(&shot_art[seat][0],g_snes->cart->rom,g_snes->cart->romImageSize,g_ram,b))abort();
}
static void transport_sound(unsigned command) {
  /* Original $00:8549 SPC ring; X2 departure/arrival commands11/10. */
  unsigned i=g_ram[0x9d3]&30;g_ram[0x9a2+i]=(uint8_t)command;g_ram[0x9a3+i]=0;g_ram[0x9d3]=(uint8_t)((i+2)&30);
}
static bool transport_tick(unsigned seat) {
  X2CoopPlayer *p=&context->players[seat];X2CoopTransport *t=&p->transport;
  switch(t->phase) {
    case 1:if(++t->tick==7) {t->phase=2;t->tick=0;transport_sound(0x11);}break;
    case 2: {
      int fixed=(int)t->y*256+t->fraction-0x0aa6;
      t->y=(int16_t)((fixed-255)/256);t->fraction=(uint8_t)(fixed-(int)t->y*256);
      if((int)word(p->body+8)-(int)word(g_ram+0x1e60)+t->y < -40) {
        memset(t,0,sizeof(*t));t->phase=3;p->body[0xe]=0;
      }
      break;
    }
    case 4:t->y+=8;if(t->y>=0) {t->y=0;t->phase=5;t->tick=0;}break;
    case 5:if(++t->tick==7) {memset(t,0,sizeof(*t));return true;}break;
    default:break;
  }
  transport_art(seat,false);return false;
}
static bool begin_door_scene(void) {
  if((life.scene && !(life.scene&16)) || context->players[context->anchor^1].status!=X2_COOP_ALIVE)return false;
  unsigned owner=context->anchor,other=owner^1;
  if(!select_player(other))abort();
  X2CoopPlayer *p=&context->players[other];
  if(p->character==X2_COOP_ZERO)X2ZeroCombatCancel(&p->zero_combat,g_ram);
  memset(g_ram+X2_COOP_AUX,0,X2_COOP_AUX_BYTES);
  memset(g_ram+X2_COOP_SHOTS,0,X2_COOP_SHOT_BYTES);
  g_ram[X2_COOP_BODY+0xe]=1;p->shot_command=p->weapon_lock=p->projectile_mask=0;
  g_ram[0x1f64]=0;
  X2CoopTransport *t=&p->transport;bool initialize=!t->phase;
  /* A native door/story can preempt voluntary arrival. Reverse the same
   * column/morph without popping a partly formed body into another pose. */
  if(t->phase==4) {t->phase=2;t->tick=t->fraction=0;}
  else if(t->phase==5) {t->phase=1;t->tick=(uint8_t)(6-t->tick);}
  else {memset(t,0,sizeof(*t));t->phase=1;}
  transport_art(other,initialize);
  if(!select_player(owner))abort();
  life.scene=(uint8_t)(owner+1);
  return true;
}
static bool stage_player_ready(void) {
  /* Stage0's action5A owns the original scripted arrival and camera. It is
   * not controllable gameplay: midpoint/tether and partner projection can
   * prevent its camera-relative transition from ever completing. */
  return g_ram[0xd0]==2 && g_ram[0xd1]==4 && g_ram[0xd2]==4 && g_ram[X2_COOP_BODY+1]==2 &&
      !(g_ram[0x1fad]==0 && g_ram[X2_COOP_BODY+2]==0x5a);
}
bool X2CoopRuntimeActive(void) {return running();}
bool X2CoopRuntimeAttached(void) {return context!=NULL;}
unsigned X2CoopRuntimeMenuOwner(void) {return context?life.menu_owner:0;}
static bool select_player(unsigned seat) {
  return X2CoopContextSelect(context,g_ram,seat) &&
      X2ZeroGeometrySelect(&geometry,context->players[seat].character==X2_COOP_ZERO);
}
static bool capture_actor(unsigned d) {
  return d>=0xd18 && d<0x10d8 && !((d-0xd18)%64) && g_ram[d] && g_ram[d+10]==0x34;
}
static void capture_boundary(CpuState *cpu,uint32_t pc) {
  if(!running())return;
  unsigned at=pc&0x7fffff,d=cpu->D;
  if(at==0x00daff) {
    /* The native large-actor allocator has selected an actually free slot.
     * No new occupant may inherit the previous class34 victim binding. */
    unsigned child=cpu->X;
    if(child>=0xd18 && child<0x10d8 && !((child-0xd18)%64))g_ram[child+0x3f]=0;
    return;
  }
  if(at==0x04aba8 || at==0x04b70b) {
    /* Actual parent initialization or native release/cancellation. In the
     * latter case the borrowed projection lasts until the outer return. */
    if(capture_actor(d) && !g_ram[d+11])g_ram[d+0x3f]=0;
    return;
  }
  if(at==0x04b31d) {
    /* $04:B317's original allocator succeeded; X is the actual child slot.
     * .3F is unused throughout the native class34 handlers. Ownership is
     * snapshot/rollback-owned WRAM and is never inferred from proximity
     * after the native child has selected its victim. */
    if(capture_actor(d) && cpu->X>=0xd18 && cpu->X<0x10d8 && !((cpu->X-0xd18)%64)) {
      g_ram[d+0x3f]=g_ram[cpu->X+0x3f]=(uint8_t)(context->current+1);
    }
    return;
  }
  bool ending=at==0x00d1d0 || at==0x00d1f4;
  if(ending) {
    if(d>=0xd18 && d<0x10d8 && !((d-0xd18)%64) && g_ram[d+10]==0x34 &&
        (!g_ram[d] || g_ram[d+1]>=4)) {
      if(g_ram[d+11]==2) {
        unsigned parent=word(g_ram+d+12),owner=g_ram[d+0x3f];
        /* B284 publishes success as parent bit80 before retiring this child.
         * B00C/B5F4 acquire the pin on the following parent update. Failure
         * retires the same child without that event; it releases the binding. */
        if(capture_actor(parent) && !g_ram[parent+11] && owner>=1 && owner<=2 &&
            g_ram[parent+0x3f]==owner && !(g_ram[parent+0x36]&0x81))g_ram[parent+0x3f]=0;
      }
      g_ram[d+0x3f]=0;
    }
    if(!captor.active)return;
    if(d!=captor.slot || cpu->S!=captor.s || controller.pass || terrain.pass || objects.pass ||
        contact.pass || draw.pass || solid.pass || item.active || context->current!=context->anchor)abort();
    unsigned restore=captor.anchor;
    memset(&captor,0,sizeof(captor));
    if(!select_player(restore))abort();
    context->anchor=(uint8_t)restore;
    return;
  }
  if(at!=0x00d1cd && at!=0x00d1f1)return;
  if(!capture_actor(d) || life.scene || life.menu_owner)return;
  if(captor.active || controller.pass || terrain.pass || objects.pass || contact.pass ||
      draw.pass || solid.pass || item.active || context->current!=context->anchor)abort();
  unsigned owner=g_ram[d+0x3f];
  if(owner<1 || owner>2)return;
  unsigned seat=owner-1;
  if(context->players[seat].status!=X2_COOP_ALIVE || seat==context->current)return;
  captor=(CaptorPass){.slot=(uint16_t)d,.s=cpu->S,.active=1,.anchor=context->anchor};
  if(!select_player(seat))abort();
  context->anchor=(uint8_t)seat;
}
static void putword(uint8_t *p,unsigned value) {p[0]=(uint8_t)value;p[1]=(uint8_t)(value>>8);}
static bool view_ready(void) {
  return running() && X2CoopViewsIndependent() && !life.scene && !life.menu_owner &&
      g_ram[0xd1]==4 && g_ram[0xd2]==4;
}
static bool view_record_wanted(unsigned flag) {
  if(flag<0xfa00 || flag>0xfffb)return false;
  unsigned record=word(g_ram+flag+3);if(record<32768)return false;
  size_t offset=0x148000+(record&32767);if(offset+7>g_snes->cart->romImageSize)return false;
  const uint8_t *r=g_snes->cart->rom+offset;
  unsigned kind=r[0]&15;if(kind>3)return false;
  bool scripted=kind!=3 || r[3]>=0x21 || X2CoopViewsBossClass(r[3]) || g_ram[0x1fad]==12;
  /* Scripted admission DC86..DC9D/DCF2..DCF4 includes the whole right
   * frontier column before this record's exact X enters view. Express its
   * inclusive columns through Contains' half-open interval. Retrying actors
   * retain their qualified activation/culling rectangle: admitting them
   * before that rectangle can retire them while their visit is still held. */
  unsigned x=word(r+5)&8191;
  return X2CoopViewsContains(g_ram,context,scripted?x&~31u:x,word(r+1)&8191,
      scripted?31:64,scripted?257:320,scripted?32:64,scripted?256:288,
      scripted?0:X2Display_SimulationMargin(),false);
}
static void view_spawn_begin(void) {
  memset(&view_spawn,0,sizeof(view_spawn));
  for(unsigned col=0;col<256;++col) {
    unsigned first=word(g_ram+0xf800+col*2),end=word(g_ram+0xf802+col*2);
    if(first<0xfa02 || end>0xfffc || end<first || (end-first)%5)continue;
    bool candidate=false;
    for(unsigned flag=first;flag<end;flag+=5) {
      bool wanted=view_record_wanted(flag);
      if(!wanted)X2CoopViewsMark(flag,false);
      else if(g_ram[flag])X2CoopViewsMark(flag,true);
      else if(!X2CoopViewsSeen(flag))candidate=true;
    }
    if(candidate) {
      if(view_spawn.count>=sizeof(view_spawn.columns))abort();
      view_spawn.columns[view_spawn.count++]=(uint8_t)col;
    }
  }
  view_spawn.active=view_spawn.count!=0;
}
static void view_world_boundary(CpuState *cpu,uint32_t pc) {
  unsigned at=pc&0x7fffff;
  if(at==0x00cf4e) {
    if(context && X2CoopViewsIndependent()) {
      X2CoopContextCapture(context,g_ram);
      X2CoopViewsEndFrame(g_ram,context,life.scene || !running(),life.menu_owner!=0);
    }
    return;
  }
  if(!view_ready())return;
  if(at==0x00dc59) {
    X2CoopContextCapture(context,g_ram);view_spawn_begin();
    if(!view_spawn.active) {interp_bridge_pre_opcode_redirect((pc&0xff0000)|0xdce5);return;}
    putword(g_ram,view_spawn.columns[0]*32);putword(g_ram+2,0);putword(g_ram+4,0x1fff);
    putword(g_ram+6,view_spawn.count);
    /* Reuse the retail DCD6 JSR/DCD9 loop and its original prologue/exit.
     * Guest clocks/stack and interrupted allocator execution remain native. */
    interp_bridge_pre_opcode_redirect((pc&0xff0000)|0xdcd6);return;
  }
  if(at==0x00dcd9 && view_spawn.active) {
    if(++view_spawn.cursor<view_spawn.count)
      putword(g_ram,view_spawn.columns[view_spawn.cursor]*32-32);
    return;
  }
  if(at==0x00dce5) {memset(&view_spawn,0,sizeof(view_spawn));return;}
  if(at==0x00dd34) {
    unsigned flag=word(g_ram+0x14);
    if(!view_record_wanted(flag) || X2CoopViewsSeen(flag))
      interp_bridge_pre_opcode_redirect((pc&0xff0000)|0xdd98);
    return;
  }
  if(at==0x00dd95) {
    unsigned flag=word(g_ram+0x14);
    if(flag>=0xfa00 && flag<=0xfffb && g_ram[flag])X2CoopViewsMark(flag,true);
    return;
  }
  if(at!=0x00d813 && at!=0x00d834 && at!=0x00d859)return;
  unsigned d=cpu->D;if(d>0x1fe0)return;
  int left=at==0x00d813?64:at==0x00d834?96:32;
  int right=at==0x00d813?320:at==0x00d834?352:288;
  int top=at==0x00d813?64:at==0x00d834?80:16;
  int bottom=at==0x00d813?288:at==0x00d834?304:240;
  int x=word(g_ram+d+5),y=word(g_ram+d+8),margin=X2Display_SimulationMargin();
  bool inside;X2CoopView selected=X2CoopViewsForPlayer(g_ram,context,context->anchor,false);
  unsigned effect_seat=effect_address(d)?effect_owner[(d-0x1818)/32]:0;
  if(!effect_seat && effect_address(d) && g_ram[d+10]==0x0b && g_ram[d+13]==0xd5 && g_ram[d+12]>=1 && g_ram[d+12]<=2)
    effect_seat=g_ram[d+12];
  if(shot_address(d) || auxiliary_address(d) || effect_seat) {
    unsigned owner=effect_seat?effect_seat-1:context->current;
    selected=X2CoopViewsForPlayer(g_ram,context,owner,false);
    int dx=(int16_t)(x-selected.x),dy=(int16_t)(y-selected.y);
    inside=dx>=-left-margin && dx<right+margin && dy>=-top && dy<bottom;
  } else {
    inside=X2CoopViewsContains(g_ram,context,x,y,left,right,top,bottom,margin,false);
    if(inside)for(unsigned seat=0;seat<2;++seat) {
      if(context->players[seat].status!=X2_COOP_ALIVE || context->players[seat].transport.phase)continue;
      X2CoopView v=X2CoopViewsForPlayer(g_ram,context,seat,false);
      int dx=(int16_t)(x-v.x),dy=(int16_t)(y-v.y);
      if(dx>=-left-margin && dx<right+margin && dy>=-top && dy<bottom){selected=v;break;}
    }
  }
  unsigned value=(uint16_t)(x-selected.x+left+margin),limit=(unsigned)(left+right+2*margin);
  if(value<limit){value=(uint16_t)(y-selected.y+top);limit=(unsigned)(top+bottom);}
  cpu->_flag_C=!inside;cpu->_flag_Z=value==limit;cpu->_flag_N=((value-limit)&32768)!=0;
  cpu->A=(uint16_t)value;cpu_mirrors_to_p(cpu);
  unsigned next=at==0x00d813?0xd831:inside?0xd87e:at==0x00d834?0xd854:0xd879;
  interp_bridge_pre_opcode_redirect((pc&0xff0000)|next);
}
static void view_actor_boundary(CpuState *cpu,uint32_t pc) {
  if(!context)return;
  unsigned at=pc&65535,d=cpu->D;
  bool ending=at==0xd1d0 || at==0xd1f4 || at==0xd169 || at==0xd191;
  if(ending) {
    if(!view_actor.active)return;
    if(view_actor.slot!=d || view_actor.s!=cpu->S)abort();
    unsigned restore=life.scene?context->anchor:view_actor.anchor;memset(&view_actor,0,sizeof(view_actor));
    if(!select_player(restore))abort();context->anchor=(uint8_t)restore;return;
  }
  if(!view_ready() || g_ram[0x1f24] || g_ram[0x1f63] || view_actor.active ||
      controller.pass || terrain.pass || objects.pass || contact.pass || draw.pass || solid.pass || item.active ||
      d<0xd18 || d>=0x1518 || (d>=X2_COOP_SHOTS && d<0x1318) || !g_ram[d])return;
  if(g_ram[d+10]==0x4d || g_ram[d+10]==0x68 ||
      (g_ram[d+10]==0x34 && g_ram[d+0x3f]>=1 && g_ram[d+0x3f]<=2))return;
  X2CoopContextCapture(context,g_ram);
  unsigned seat=X2CoopViewsNearest(g_ram,context,word(g_ram+d+5),word(g_ram+d+8));
  if(seat==context->anchor)return;
  view_actor=(ViewActor){.slot=(uint16_t)d,.s=cpu->S,.active=1,.anchor=context->anchor};
  if(!select_player(seat))abort();context->anchor=(uint8_t)seat;
}
static void view_scene_boundary(CpuState *cpu,uint32_t pc) {
  if(!running() || !X2CoopViewsIndependent() || life.menu_owner)return;
  unsigned d=cpu->D,at=pc&65535;
  if(d<0xd18 || d>=0x10d8 || (d-0xd18)%64 || !g_ram[d] || g_ram[d+11] ||
      (g_ram[d+10]!=0x12 && g_ram[d+10]!=0x29))return;
  /* These original world actors own a camera/standing script: class12
   * starts it at01:C3D5, class29 at07:D93D. DD02 is their actual release;
   * a nearest-seat AI projection cannot restore another player in between. */
  if(at==0xdd02) {
    if(life.scene && !(life.scene&(16|32|64)))life.scene|=128;
    return;
  }
  if(life.scene || context->players[context->current^1].status!=X2_COOP_ALIVE)return;
  if(controller.pass || terrain.pass || objects.pass || contact.pass || draw.pass ||
      solid.pass || item.active || captor.active)abort();
  unsigned owner=context->current,prior=view_actor.active?view_actor.anchor:context->anchor;
  unsigned targets[4];static const unsigned addresses[]={0x1e6e,0x1e70,0x1e78,0x1e7e};
  for(unsigned i=0;i<4;++i)targets[i]=word(g_ram+addresses[i]);
  context->anchor=(uint8_t)prior;
  X2CoopViewsAdoptPlayer(g_ram,context,owner,false);
  /* Class12 has already authored its new encounter targets at C3B7..C3CC.
   * Class29 has no such write: retain the entrant's own region limits so
   * the camera cannot pan back toward the distant former anchor. */
  if(g_ram[d+10]==0x12)for(unsigned i=0;i<4;++i)putword(g_ram+addresses[i],targets[i]);
  context->anchor=(uint8_t)owner;
  begin_door_scene();
}
static void view_beetle_boundary(CpuState *cpu,uint32_t pc) {
  unsigned d=cpu->D;
  if(!view_ready() || d<0xd18 || d>=0x10d8 || (d-0xd18)%64 ||
      !g_ram[d] || g_ram[d+10]!=0x22 || g_ram[d+11])return;
  if((pc&65535)==0xd181) {
    /* Native wall-cling admission starts the beetle32 pixels above its
     * target's camera. Its borrowed body must use that same target's view. */
    X2CoopView v=X2CoopViewsForPlayer(g_ram,context,context->current,false);
    cpu->A=(uint16_t)v.y;cpu->_flag_Z=cpu->A==0;cpu->_flag_N=(cpu->A&32768)!=0;
    cpu_mirrors_to_p(cpu);interp_bridge_pre_opcode_redirect((pc&0xff0000)|0xd184);
  } else {
    /* D695 has a private camera cull instead of the common D813 helper.
     * Its sole caller consumes carry at D1C6. Retain the exact native
     * rectangle and later authored spawn-range check, admitting either view. */
    cpu->_flag_C=!X2CoopViewsContains(g_ram,context,word(g_ram+d+5),word(g_ram+d+8),
        64,320,512,768,X2Display_SimulationMargin(),false);
    cpu_mirrors_to_p(cpu);
  }
}
static void view_lift_boundary(CpuState *cpu,uint32_t pc) {
  (void)pc;unsigned d=cpu->D;
  if(!view_ready() || d<0xd18 || d>=0x10d8 || (d-0xd18)%64 ||
      !g_ram[d] || g_ram[d+10]!=0x2c)return;
  /* Class2C's DEA0 is a private camera cull before DC95..DCA6 can reach
   * support or the common draw/cull helper. Its caller consumes only carry.
   * Keep the original rectangle, retaining a lift visible to either player. */
  cpu->_flag_C=!X2CoopViewsContains(g_ram,context,word(g_ram+d+5),word(g_ram+d+8),
      64,320,256,480,X2Display_SimulationMargin(),false);
  cpu_mirrors_to_p(cpu);
}
static void view_capture_boundary(CpuState *cpu,uint32_t pc) {
  if(!context)return;
  unsigned at=pc&0x7fffff;
  if(at==0x00daff) {
    if(!X2CoopViewsIndependent())return;
    if(!effect_address(cpu->X))return;
    unsigned owner=0;
    if(cpu->D==X2_COOP_BODY || shot_address(cpu->D) || auxiliary_address(cpu->D))owner=context->current+1;
    else if(effect_address(cpu->D))owner=effect_owner[(cpu->D-0x1818)/32];
    effect_owner[(cpu->X-0x1818)/32]=(uint8_t)owner;return;
  }
  if(at==0x00d291){memset(&world_queued,0,sizeof(world_queued));return;}
  if(at==0x00d2aa){world_completed=world_queued;return;}
  if(at==0x7e2073){world_visible=world_completed;return;}
  if(!X2CoopViewsIndependent())return;
  if(at!=0x00d42a || world_queued.count>=128)return;
  unsigned d=(cpu->D+cpu->X)&65535;
  /* Native D49C admits the player by +0E; its byte0 is normally zero.
   * Other actor pools retain their separate allocation/liveness byte. */
  if(d>0x1fe0 || (d!=X2_COOP_BODY && !g_ram[d]) || !g_ram[d+0xe] || shot_address(d) || weapon_auxiliary(d,g_ram+d) || private_dash(d,g_ram+d))return;
  if(auxiliary_address(d) && (context->players[context->current].status!=X2_COOP_ALIVE ||
      context->players[context->current].transport.phase))return;
  X2CoopWorldDraw *entry=&world_queued.actors[world_queued.count++];
  putword(entry->address,d);memcpy(entry->body,g_ram+d,32);entry->owner=0;
  if(d==X2_COOP_BODY || auxiliary_address(d))entry->owner=(uint8_t)(context->current+1);
  else if(effect_address(d))entry->owner=effect_owner[(d-0x1818)/32];
}
static bool vehicle_pilot(unsigned seat) {
  if(!context || !g_ram[0xcc8] || g_ram[0xcd2]>1 || !(g_ram[0xcd8]&64) ||
      context->players[seat].status!=X2_COOP_ALIVE)return false;
  const uint8_t *b=seat==context->current?g_ram+X2_COOP_BODY:context->players[seat].body;
  /* Both original vehicle initializers end in mounted action2C and occupied
   * bit40. The earlier AC lock is only the native boarding transition. */
  return b[2]==0x2c;
}
static bool capsule_actor(unsigned d) {
  return d>=0xd18 && d<0x10d8 && !((d-0xd18)%64) && g_ram[d] && g_ram[d+10]==0x4d;
}
static int capsule_x(void) {
  unsigned x=context->players[0].character==X2_COOP_X?0:1;
  const uint8_t *body=x==context->current?g_ram+X2_COOP_BODY:context->players[x].body;
  return context->players[x].status==X2_COOP_ALIVE && !context->players[x].transport.phase && (body[0x27]&127)?(int)x:-1;
}
static void capsule_boundary(CpuState *cpu,uint32_t pc) {
  if(!running() || !capsule_actor(cpu->D))return;
  unsigned at=pc&65535;
  if(at==0x9679) {
    /* Original FF command has reached its real recorded-input terminator.
     * The native STZ still clears1F63/1F45 and releases control itself. */
    if(life.scene&32)life.scene|=128;
    return;
  }
  if(at==0x930b) {
    int x=capsule_x();
    if(x<0) {interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0x938d);return;}
    if(controller.pass || terrain.pass || objects.pass || contact.pass || draw.pass || solid.pass || item.active)abort();
    contact.entry=X2CoopRegistersCapture(cpu);contact.result=contact.entry;contact.pc=0x930b;contact.pass=3;
    if(!select_player((unsigned)x))abort();return;
  }
  if(contact.pass==3 && contact.pc==0x930b && contact.entry.s==cpu->S && contact.entry.d==cpu->D) {
    /* Initial eligibility includes Shoryuken's native X HP test. Borrow X
     * only for this original initializer, including its already-owned exit. */
    if(!select_player(context->anchor))abort();contact.pass=0;contact.pc=0;
  }
}
static void reset_shot_art(unsigned seat,unsigned weapon) {
  if(weapon>16 || (weapon&1))weapon=0;
  X2ShotArtInit(&shot_art[seat][0],g_ppu->vram);
  if(!X2ShotArtWeapon(&shot_art[seat][0],g_snes->cart->rom,g_snes->cart->romImageSize,weapon))abort();
  for(unsigned i=1;i<9;++i)shot_art[seat][i]=shot_art[seat][0];
  cached_weapon[seat]=(uint8_t)weapon;
}
static void weapon_latch(CpuState *cpu,uint32_t pc) {
  if(!running())return;
  unsigned at=pc&0x7fffff;X2CoopPlayer *p=&context->players[context->current];
  if(at==0x08bee8) {
    /* Keep the original global scene/capture gate. Only weapon counters are
     * personal; a different seat's projectile cannot lock this controller. */
    unsigned value=(cpu->A&255)|p->weapon_lock;
    cpu_write_a_m(cpu,(uint16_t)value);cpu->_flag_Z=value==0;cpu->_flag_N=(value&128)!=0;
    cpu_mirrors_to_p(cpu);return;
  }
  if(at==0x00a1b8) {p->weapon_lock=0;return;}
  if(!shot_address(cpu->D))return;
  if(!cpu->m_flag)abort(); /* All six verified native counter sites are M=1. */
  bool add=at==0x018e38 || at==0x019d09 || at==0x02ac29;
  p->weapon_lock=(uint8_t)(p->weapon_lock+(add?1:-1));
  cpu->_flag_Z=p->weapon_lock==0;cpu->_flag_N=(p->weapon_lock&128)!=0;cpu_mirrors_to_p(cpu);
  interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|((pc+3)&65535));
}
static bool shared_screen(void) {
  if(X2CoopViewsIndependent())return false;
  if(!running() || life.scene || life.menu_owner || g_ram[0xd1]!=4 || g_ram[0xd2]!=4 || g_ram[0x1f24] || g_ram[0x1f2b])return false;
  for(unsigned seat=0;seat<2;++seat) {
    const X2CoopPlayer *p=&context->players[seat];
    const uint8_t *b=seat==context->current?g_ram+X2_COOP_BODY:p->body;
    bool pilot=vehicle_pilot(seat);
    if(p->status!=X2_COOP_ALIVE || !(b[0x27]&127) || b[1]!=2 || b[2]==12 ||
        ((b[0x6e] || b[0xa3] || b[2]==0x2c) && !pilot))return false;
  }
  return true;
}
static void vertical_catchup(void) {
  if(!shared_screen())return;
  unsigned low=0,owner=context->anchor;
  int bottom=(int)word(g_ram+0x1e60)+256;
  for(unsigned seat=0;seat<2;++seat) {
    /* A mounted actor's native chassis owns its falls and destruction.
     * Catch-up can rescue the on-foot companion, never lift a vehicle out
     * of a real fall or leave its occupied chassis attached to another seat. */
    if(vehicle_pilot(seat))continue;
    const uint8_t *b=context->players[seat].body;
    if((int)word(b+8)<bottom)continue;
    /* Query the original terrain with this body's own native support
     * witness, including the existing live height-map floor. No shared
     * actor, floor AI or timer is run again. */
    if(!select_player(seat))abort();
    if(X2CoopHasFloorBelow(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,
        word(g_ram+X2_COOP_BODY+5),word(g_ram+X2_COOP_BODY+8)))low|=1u<<seat;
  }
  if(context->current!=owner && !select_player(owner))abort();
  if(low!=1 && low!=2)return;
  unsigned other=low==1?1:0;
  if((int)word(context->players[other].body+8)>=bottom)return;
  /* X1 hands the world to the higher actor before parking the low one.
   * Reuse the serialized living-partner transport and its normal clearance
   * checks. Its visible beam presentation remains a separate contract. */
  if(!select_player(other))abort();context->anchor=(uint8_t)other;
  if(begin_door_scene())life.scene|=128;
}
static void constrain_player(void) {
  if(view_ready()) {
    int limits[4];X2CoopViewsPlayerLimits(g_ram,context,context->current,limits);
    uint8_t *body=g_ram+X2_COOP_BODY;int x=(int16_t)word(body+5),low=limits[0]+8,high=limits[1]+248;
    int bounded=x<low?low:x>high?high:x;
    if(high>=low && bounded!=x) {putword(body+5,(unsigned)bounded);body[4]=0;putword(body+0x1a,0);}
    return;
  }
  if(!shared_screen())return;
  uint8_t *b=g_ram+X2_COOP_BODY;
  int x=(int16_t)word(b+5),left=(int)word(g_ram+0x1e66)+8,right=(int)word(g_ram+0x1e68)+248;
  if(right<left)return;
  int limited=x<left?left:x>right?right:x;
  int other=(int)word(context->players[context->current^1].body+5);
  if(limited<other-224)limited=other-224;
  if(limited>other+224)limited=other+224;
  if(limited!=x) {
    if(vehicle_pilot(context->current)) {
      /* Native vehicles ran before this controller. Preserve the original
       * rider/chassis offset when applying the same couch tether to both. */
      putword(g_ram+0xccd,(unsigned)((int)word(g_ram+0xccd)+limited-x));
      g_ram[0xccc]=0;putword(g_ram+0xce2,0);
    }
    putword(b+5,(unsigned)limited);b[4]=0;putword(b+0x1a,0);
  }
}
static void camera_target(CpuState *cpu,uint32_t pc) {
  if(!shared_screen() || cpu->D!=0x1e58)return;
  unsigned axis=(pc&65535)==0xdec0 || (pc&65535)==0xdecb?8:5;
  int a=(int)word(g_ram+X2_COOP_BODY+axis),b=(int)word(context->players[context->anchor^1].body+axis);
  unsigned value=(unsigned)(a+(b-a)/2)&65535;
  /* Final Zero's record is streamed before its actor can test the native
   * $29:BA71 entrant threshold. A midpoint can leave that record beyond the
   * original camera+$100 frontier even after P2 reaches $0E40. Follow the
   * actual entrant here until the original allocation/entry callback takes
   * ownership. Keep the normal camera speed, limits and record timing; no
   * actor or script result is supplied. Anchor wins simultaneous crossings.
   * BA79..BA88 installs camera Y limits0110 only after admission; those
   * resulting limits cannot gate record streaming on the earlier approach. */
  if(g_ram[0x1fad]==5 && g_ram[0x1fae]==4) {
    const uint8_t *owner=g_ram+X2_COOP_BODY;
    const uint8_t *other=context->players[context->anchor^1].body;
    if(word(owner+8)<0x200 && word(other+8)<0x200) {
      if(word(owner+5)>=0xe40)value=word(owner+axis);
      else if(word(other+5)>=0xe40)value=word(other+axis);
    }
  }
  cpu->A=(uint16_t)value;cpu->_flag_Z=value==0;cpu->_flag_N=(value&32768)!=0;cpu_mirrors_to_p(cpu);
}
static void story_zero_boundary(CpuState *cpu,uint32_t pc) {
  unsigned d=cpu->D;
  if(!running() || life.menu_owner || g_ram[0x1fad]!=5 || g_ram[0x1fae]!=4 ||
      d<0xd18 || d>=0x10d8 || (d-0xd18)%64 || !g_ram[d] ||
      g_ram[d+10]!=0x68 || g_ram[d+11] || g_ram[d+1] || g_ram[d+2])return;
  if((pc&65535)==0xba71) {
    /* Original $29:BA71 tests player X >= $0E40. Project the living entrant
     * before that read, then let the native comparison and arena script run
     * once under that seat's ownership. Do not bypass the party tether. */
    if(life.scene || context->current!=context->anchor || controller.pass ||
        terrain.pass || objects.pass || contact.pass || solid.pass || item.active)return;
    unsigned other=context->anchor^1;
    if(word(g_ram+X2_COOP_BODY+5)<0xe40 &&
        context->players[other].status==X2_COOP_ALIVE &&
        word(context->players[other].body+5)>=0xe40) {
      X2CoopViewsAdoptPlayer(g_ram,context,other,life.scene!=0);
      if(!select_player(other))abort();
      context->anchor=(uint8_t)other;
    }
  } else if(!life.scene || (life.scene&16)) {
    /* The original comparison succeeded at $29:BA79. Keep the living partner
     * parked through Zero's own camera/dialogue sequence, which does not use
     * item07's ordinary door-release instruction. Bit6 is serialized. */
    if(begin_door_scene())life.scene|=64;
  }
}
static void menu_boundary(CpuState *cpu,uint32_t pc) {
  if(!running() || life.scene)return;
  unsigned at=pc&65535;
  if(at==0xe55f) {
    if(!life.menu_owner)return;
    X2CoopPlayer *p=&context->players[life.menu_owner-1];
    unsigned actions=X2CoopActions(RtlGetPadState(life.menu_owner-1),g_ram+0xffc0);
    X2CoopApplyActions(g_ram+X2_COOP_BODY,(uint16_t)actions,p->previous_actions);
    cpu->A=p->previous_actions;p->previous_actions=(uint16_t)actions;
    cpu->_flag_N=(cpu->A&32768)!=0;cpu->_flag_Z=cpu->A==0;cpu_mirrors_to_p(cpu);return;
  }
  if(at==0x9f3e) {
    if(life.menu_owner || controller.pass || terrain.pass || objects.pass || contact.pass || draw.pass || solid.pass)return;
    for(unsigned i=0;i<2;++i) {
      unsigned seat=context->anchor^i;X2CoopPlayer *p=&context->players[seat];
      const uint8_t *b=seat==context->current?g_ram+X2_COOP_BODY:p->body;
      unsigned actions=X2CoopActions(RtlGetPadState((int)seat),g_ram+0xffc0);
      if(p->status!=X2_COOP_ALIVE || !(b[0x27]&127) || !(actions&4096) ||
          !((word(b+0x3a)|~p->previous_actions)&4096))continue;
      life.menu_anchor=context->anchor;life.menu_owner=(uint8_t)(seat+1);
      if(!select_player(seat))abort();
      context->anchor=(uint8_t)seat;
      if(p->character==X2_COOP_ZERO)X2ZeroCombatCancel(&p->zero_combat,g_ram);
      g_ram[X2_COOP_BODY+0x3b]|=16;return;
    }
    g_ram[X2_COOP_BODY+0x3b]&=239;return;
  }
  if(life.menu_owner) {
    unsigned anchor=life.menu_anchor;
    if(context->players[anchor].status==X2_COOP_ALIVE) {
      if(!select_player(anchor))abort();
      context->anchor=(uint8_t)anchor;
    }
    life.menu_owner=life.menu_anchor=0;
  }
}
static bool pickup_slot(unsigned d) {return d>=0x1518 && d<0x1818 && !((d-0x1518)%48);}
static bool pickup_kind(unsigned d) {
  unsigned kind=g_ram[d+10];return kind==1 || kind==2 || kind==4 || kind==5 || kind==0x0b;
}
static bool small_platform_boundary(CpuState *cpu,uint32_t pc) {
  unsigned d=cpu->D,kind=g_ram[d+10],at=pc&65535;
  if(kind!=0x12 && kind!=0x17)return false;
  NativePass *p=&item.contact;unsigned slot=(d-0x1518)/48;
  /* Non-collecting items reuse their otherwise unused collector byte for
   * a tagged rider mask. The native descriptor resets it at each update;
   * pickup owners remain the original untagged values0/1/2. */
  if(at==0xcce7) {
    if(p->pass && p->pc==0xcc7f)item.owner[slot]|=(uint8_t)(1u<<context->current);
    return true;
  }
  if(at==0xcc7f || at==0xcd2e) {
    if(p->pass) {
      if(p->pc!=at || p->entry.d!=d || p->entry.s!=cpu->S)abort();
      return true;
    }
    if(context->current!=context->anchor)abort();
    if(at==0xcd2e) {
      unsigned mask=item.owner[slot]&3;
      for(unsigned seat=0;seat<2;++seat)if(context->players[seat].status!=X2_COOP_ALIVE ||
          (life.scene && seat!=context->anchor))mask&=~(1u<<seat);
      if(!mask) {interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0xcd4c);return true;}
      p->entry=X2CoopRegistersCapture(cpu);p->pc=0xcd2e;p->pass=1;
      if(!(mask&(1u<<context->anchor))) {
        if(!select_player(context->anchor^1))abort();p->pass=3;
      }
    } else {
      item.owner[slot]=128;p->entry=X2CoopRegistersCapture(cpu);p->pc=0xcc7f;p->pass=1;
    }
    return true;
  }
  if(!p->pass || p->entry.d!=d || p->entry.s!=cpu->S ||
      (p->pc==0xcc7f?at!=0xcc9f && at!=0xcd2d:at!=0xcd4c))return false;
  if(p->pass==1 && partner_enabled() &&
      (p->pc==0xcc7f || (item.owner[slot]&(1u<<(context->anchor^1))))) {
    p->result=X2CoopRegistersCapture(cpu);
    if(!select_player(context->anchor^1))abort();
    X2CoopRegistersRestore(cpu,&p->entry);p->pass=2;
    interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|p->pc);return true;
  }
  unsigned pass=p->pass;
  if(!select_player(context->anchor))abort();
  if(pass==2)X2CoopRegistersRestore(cpu,&p->result);
  p->pass=0;p->pc=0;return true;
}
static void pickup_boundary(CpuState *cpu,uint32_t pc) {
  if(!running() || life.menu_owner)return;
  unsigned at=pc&65535,d=cpu->D;
  if(at==0xcfad || at==0xcfd1) {
    if(!pickup_slot(d))abort();
    if(item.active || context->current!=context->anchor)abort();
    unsigned slot=(d-0x1518)/48;
    if(!g_ram[d] || !g_ram[d+1] || !pickup_kind(d) || item.owner[slot]>2)item.owner[slot]=0;
    item.active=1;item.slot=(uint16_t)d;item.s=cpu->S;
    if(item.owner[slot]) {
      unsigned owner=item.owner[slot]-1;
      if(context->players[owner].status==X2_COOP_ALIVE) {if(!select_player(owner))abort();}
      else {
        /* A cancelled collector cannot donate a pending refill to the world
         * actor. Finish the native refill cleanup without another HP write. */
        if((g_ram[d+10]==1 || g_ram[d+10]==2) && g_ram[d+2]==6)g_ram[d+3]=4;
        item.owner[slot]=0;
      }
    }
    return;
  }
  if(at==0xcfb0 || at==0xcfd4) {
    if(!item.active)return;
    if(item.contact.pass || item.slot!=d || item.s!=cpu->S)abort();
    if(!select_player(context->anchor))abort();
    item.active=0;return;
  }
  if(!item.active || d!=item.slot)return;
  NativePass *p=&item.contact;unsigned slot=(d-0x1518)/48;
  if(!pickup_kind(d)) {
    if(small_platform_boundary(cpu,pc))return;
    /* Item07's original door tests one body at DFC8..DFED, then owns the
     * successful body for its walk/camera script. Retry only that read-only
     * entry test. The shared door animation and script still execute once. */
    if(g_ram[d+10]==7) {
      if(at==0xe176 && life.scene) {life.scene|=128;return;}
      if(at==0xdfc8) {
        if(p->pass) {
          if(p->pc!=at || p->pass!=2 || cpu->S!=p->entry.s)abort();
        } else if(partner_enabled() || ((life.scene&16) && context->players[context->anchor^1].status==X2_COOP_ALIVE)) {
          p->entry=X2CoopRegistersCapture(cpu);p->pc=(uint16_t)at;p->pass=1;
        }
        return;
      }
      if(p->pass && p->pc==0xdfc8 && cpu->S==p->entry.s) {
        if(at==0xdfee) {
          X2CoopViewsAdoptPlayer(g_ram,context,context->current,life.scene!=0);
          context->anchor=context->current;p->pass=0;p->pc=0;begin_door_scene();return;
        }
        if(at==0xdfed) {
          if(p->pass==1) {
            if(!partner_enabled()) {p->pass=0;p->pc=0;return;}
            p->result=X2CoopRegistersCapture(cpu);
            if(!select_player(context->anchor^1))abort();
            X2CoopRegistersRestore(cpu,&p->entry);p->pass=2;
            interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0xdfc8);return;
          }
          if(!select_player(context->anchor))abort();
          X2CoopRegistersRestore(cpu,&p->result);p->pass=0;p->pc=0;return;
        }
      }
    }
    /* The shared item pool also contains original solid world objects.
     * Resolve their native body collision for each living seat, while the
     * object update and motion still run only once. No collector is chosen. */
    if(at==0xd822) {
      if(p->pass) {
        if(p->pc!=at || p->pass!=2 || cpu->S!=p->entry.s)abort();
      } else if(partner_enabled()) {
        p->entry=X2CoopRegistersCapture(cpu);p->pc=(uint16_t)at;p->pass=1;
      }
      return;
    }
    if(!p->pass || p->pc!=0xd822 || cpu->S!=p->entry.s || (at!=0xd838 && at!=0xd8e9))return;
    if(p->pass==1) {
      p->result=X2CoopRegistersCapture(cpu);
      if(!select_player(context->anchor^1))abort();
      X2CoopRegistersRestore(cpu,&p->entry);p->pass=2;
      interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0xd822);return;
    }
    if(!select_player(context->anchor))abort();
    X2CoopRegistersRestore(cpu,&p->result);p->pass=0;p->pc=0;return;
  }
  if(at==0xd865) {
    if(p->pass || cpu->X!=X2_COOP_BODY || item.owner[slot] ||
        !partner_enabled())return;
    p->entry=X2CoopRegistersCapture(cpu);p->pass=1;return;
  }
  if(!p->pass || cpu->S!=p->entry.s || cpu->X!=X2_COOP_BODY)return;
  if(cpu->_flag_C) {item.owner[slot]=(uint8_t)(context->current+1);p->pass=0;return;}
  if(p->pass==1) {
    p->result=X2CoopRegistersCapture(cpu);
    if(!select_player(context->anchor^1))abort();
    X2CoopRegistersRestore(cpu,&p->entry);p->pass=2;
    interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0xd865);return;
  }
  if(!select_player(context->anchor))abort();
  X2CoopRegistersRestore(cpu,&p->result);p->pass=0;
}
static void cancel_capsule(void) {
  bool camera=false,held=false,mapping=false;
  for(unsigned d=0xd18;d<0x10d8;d+=64)if(capsule_actor(d) && g_ram[d+1]==2) {
    camera|=g_ram[d+2]>=4;
    if(g_ram[d+2]==8 && g_ram[d+3]<16) {
      held=true;mapping|=g_ram[d+3]==14;
    }
  }
  /* Native29:9445 saves these before adopting the capsule's camera bounds;
   * Light's ordinary exit29:B50D restores them. A dead owner cannot finish
   * that dialogue. Restore its actual backup, without advancing the script. */
  if(camera) {
    static const unsigned targets[]={0x1e6e,0x1e70,0x1e78,0x1e7e};
    for(unsigned i=0;i<4;++i)putword(g_ram+targets[i],word(g_ram+0x1f000+i*2));
  }
  /* Only phase8/14 has replaced the real action mapping (29:9645). Earlier
   * demo phases have no backup yet; phase16 already ran native29:9679. */
  if(mapping)memcpy(g_ram+0xffc0,g_ram+0x1f008,6);
  if(held) {
    g_ram[0x1f63]=g_ram[0x1f45]=0;
    if(g_ram[0x1f4f])--g_ram[0x1f4f];
  }
  /* Retire the actual capsule, its armor effect and Light through their
   * native mode4 exits (29:96CD,01:CDEC,29:B56D). In particular, a pending
   * armor animation must never reach01:CDDC and award after its owner died. */
  for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] &&
      (g_ram[d+10]==0x4d || g_ram[d+10]==0x4e || g_ram[d+10]==0x5c))g_ram[d+1]=4;
}
static void settle_deaths(void) {
  if(!running() || g_ram[0xd1]!=4 || g_ram[0xd2]!=4 || g_ram[0x1f36])return;
  X2CoopContextCapture(context,g_ram);
  unsigned dead=0,alive=0;
  for(unsigned seat=0;seat<2;++seat)if(context->players[seat].status==X2_COOP_ALIVE) {
    if(context->players[seat].body[0x27]&127)alive|=1u<<seat;else dead|=1u<<seat;
  }
  if(!dead)return;
  for(unsigned seat=0;seat<2;++seat)if(dead&(1u<<seat)) {
    context->players[seat].status=X2_COOP_FALLEN;
    memset(&context->players[seat].transport,0,sizeof(context->players[seat].transport));
  }
  if(alive) {
    unsigned survivor=alive&(1u<<context->anchor)?context->anchor:context->anchor^1;
    unsigned x=word(g_ram+X2_COOP_BODY+5),y=word(g_ram+X2_COOP_BODY+8);
    if(!select_player(survivor))abort();
    context->anchor=(uint8_t)survivor;
    if(life.scene && (life.scene&3)-1!=survivor) {
      /* A capsule fatality retains the healthy partner's parked body. The
       * script owner's last position can itself be the native fatal pit. */
      if(life.scene&32)cancel_capsule();
      else if(!(life.scene&16)) {
        putword(g_ram+X2_COOP_BODY+5,x);putword(g_ram+X2_COOP_BODY+8,y);
        putword(g_ram+X2_COOP_BODY+0x22,x);putword(g_ram+X2_COOP_BODY+0x24,y);
      }
      g_ram[X2_COOP_BODY+0xe]=1;life.scene=0;
      memset(&context->players[survivor].transport,0,sizeof(context->players[survivor].transport));
      reset_shot_art(survivor,g_ram[X2_COOP_BODY+0x33]);
    }
    if(life.scene && context->players[survivor^1].status!=X2_COOP_ALIVE)life.scene=0;
  } else {
    /* One original zero-HP body continues through retail death/retry. Its
     * original team-life decrement runs once; no second death script runs. */
    if(!life.wipe)life.wipe_lives=g_ram[0x1fb3];
    life.wipe=1;life.scene=0;
    for(unsigned seat=0;seat<2;++seat)memset(&context->players[seat].transport,0,sizeof(context->players[seat].transport));
    if(!X2ZeroGeometrySelect(&geometry,false))abort();
  }
  for(unsigned seat=0;seat<2;++seat)if(dead&(1u<<seat)) {
    X2CoopPlayer *p=&context->players[seat];p->body[0xe]=0;
    if(alive || seat!=context->current) {
      /* Retain the original per-body death timer even when its teammate
       * continues, or dies before this presentation has finished. */
      life.deaths|=(uint8_t)(1u<<seat);p->body[2]=0x0c;p->body[3]=0;p->body[0xe]=1;
    }
    memset(&p->zero_combat,0,sizeof(p->zero_combat));
    memset(p->auxiliaries,0,sizeof(p->auxiliaries));memset(p->shots,0,sizeof(p->shots));
    p->shot_command=p->weapon_lock=p->projectile_mask=0;life.hold[seat]=life.armed[seat]=0;
    if(seat==context->current)g_ram[0x1f64]=0;
  }
}
/* The extra corpse keeps native timers, bursts and CHR. Its A6FF palette
 * ramp would whiten the shared0300..04FF while a teammate still plays.
 * Skip only that call, after native DEC4F/reset3 and before DEC8B; no body
 * timing or orb work is replaced. Extra controller passes already use the
 * supplemental budget, so the sole world owner's hardware time is retained.
 * Only that owner's full-team death may fade the world and finish retry. */
static void death_boundary(CpuState *cpu,uint32_t pc) {
  if(context && controller.pass==3 && cpu->D==X2_COOP_BODY &&
      context->current!=context->anchor && (life.deaths&(1u<<context->current)))
    interp_bridge_pre_opcode_redirect((pc&0xff0000)|((pc&65535)==0xa6ff?0xa702:0xa725));
}
static void death_orb_spawn(CpuState *cpu,uint32_t pc) {
  (void)pc;unsigned d=cpu->X;
  if(!context || cpu->D!=X2_COOP_BODY || d<0x1818 || d>=0x1d18 || (d-0x1818)%32 ||
      !g_ram[d] || g_ram[d+10]!=14)return;
  /* Native01:EC61 never uses secondary state02. Original00:DB5C clears
   * it on retirement. Tag at the actual player's allocation, as X1 does. */
  g_ram[d+2]=context->players[context->current].character==X2_COOP_ZERO?0x5a:0;
}
/* The camera's native pit hit ($00:E0EA..E0FA) is outside the paired
 * controller/terrain passes. Its source predicate is signed y >= Ymax+256.
 * Run only that existing damage tail for an eligible private body, then
 * settle it before the native main health gate can stop the whole party. */
static void pit_boundary(CpuState *cpu,uint32_t pc) {
  unsigned at=pc&65535;
  if(at==0xe0fb) {
    if(contact.pass<4 || contact.pc!=0x990e)return;
    if(cpu->S!=contact.entry.s)abort();
    X2CoopRegisters entry=contact.entry;contact.pass=0;contact.pc=0;
    X2CoopRegistersRestore(cpu,&entry);settle_deaths();
    if(!life.wipe && context->current!=context->anchor && !select_player(context->anchor))abort();
    /* Native HUD already ran before this extra body's hit. Clear its dirty
     * HP flag, as the original HUD does, so a true wipe enters retail retry. */
    if(life.wipe)g_ram[X2_COOP_BODY+0x27]&=127;
    interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0x990e);return;
  }
  if(!running() || life.menu_owner)return;
  if(controller.pass || terrain.pass || objects.pass || contact.pass || draw.pass || solid.pass || item.active ||
      context->current!=context->anchor)abort();
  /* Native camera damage runs after the paired controllers/terrain. Settle
   * its actual HP result even while a scene owns input, before990E can start
   * a whole-party retry despite a healthy parked counterpart. */
  settle_deaths();if(!running())return;
  if(life.scene || g_ram[0x1f2b] || g_ram[0x1f36] || g_ram[0x1f63])return;
  X2CoopContextCapture(context,g_ram);
  for(unsigned seat=0;seat<2;++seat) {
    const X2CoopPlayer *p=&context->players[seat];
    int limits[4];X2CoopViewsPlayerLimits(g_ram,context,seat,limits);
    if(p->status!=X2_COOP_ALIVE || !(p->body[0x27]&127) ||
        (int16_t)(word(p->body+8)-(unsigned)limits[3]-256)<0)continue;
    contact.entry=X2CoopRegistersCapture(cpu);contact.result=contact.entry;
    contact.pc=0x990e;contact.pass=(uint8_t)(seat==context->anchor?4:5);
    if(!select_player(seat))abort();
    /* The original camera tail is M0/X1 and uses only absolute player
     * fields until E0FB. Its native JSL remains balanced under this caller. */
    cpu->P=(uint8_t)((cpu->P&~0x20)|0x10);cpu_p_to_mirrors(cpu);
    interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0xe0ea);return;
  }
}
static int solid_slot(unsigned d) {
  return d>=0xd18 && d<0x10d8 && !((d-0xd18)%64)?(int)((d-0xd18)/64):-1;
}
static void lateral_crush_boundary(CpuState *cpu,uint32_t pc) {
  if(!running() || life.menu_owner || solid_slot(cpu->D)<0)return;
  unsigned at=pc&65535;
  bool slab=((pc>>16)&127)==5;
  unsigned entry=slab?0x93b5:0xc8c3,exit=slab?0x93ca:0xc8d8;
  if(slab && g_ram[cpu->D+10]!=0x51)return;
  if(at==entry) {
    /* Class39 and class51 use the same21-byte absolute-player pinch test.
     * Repeat only that native predicate/hit. Stop before class51's RTS or
     * class39's world-tail JML, so either original caller returns once. */
    if(solid.pass) {
      if(solid.pc!=at || solid.pass!=2 || solid.entry.d!=cpu->D || solid.entry.s!=cpu->S)abort();
    } else {
      if(context->current!=context->anchor || controller.pass || terrain.pass ||
          objects.pass || contact.pass || draw.pass || item.active)abort();
      solid.entry=X2CoopRegistersCapture(cpu);solid.pc=(uint16_t)at;solid.pass=1;
    }
    return;
  }
  if(!solid.pass || solid.pc!=entry)return;
  if(at!=exit || solid.entry.d!=cpu->D || solid.entry.s!=cpu->S)abort();
  if(solid.pass==1 && partner_enabled()) {
    solid.result=X2CoopRegistersCapture(cpu);
    if(!select_player(context->anchor^1))abort();
    X2CoopRegistersRestore(cpu,&solid.entry);solid.pass=2;
    interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|entry);return;
  }
  unsigned pass=solid.pass;
  if(!select_player(context->anchor))abort();
  if(pass==2)X2CoopRegistersRestore(cpu,&solid.result);
  solid.pass=0;solid.pc=0;settle_deaths();
}
static bool owned_platform_actor(const uint8_t *b) {
  unsigned parent=word(b+0x38);
  /* 01:8F77 is called by the actual falling, bouncing and settled phases.
   * The last settled update can select phase0A before its final support call. */
  return b[0] && b[10]==7 && b[1]==8 && b[2]>=4 && b[2]<=10 && !(b[2]&1) &&
      word(b+0x20)==0xb69c && solid_slot(parent)>=0;
}
static bool owned_platform_refuses(const uint8_t *b) {
  return b[2]==0x24 || b[2]==0x26 || b[2]==0x28 || b[2]==0x2a;
}
static bool owned_platform_rider(unsigned seat) {
  const uint8_t *b=seat==context->current?g_ram+X2_COOP_BODY:context->players[seat].body;
  /* Preserve the caller's 01:8F7B..8F8C refusal for the other body too. */
  return context->players[seat].status==X2_COOP_ALIVE && (b[0x27]&127) && !owned_platform_refuses(b);
}
static void owned_platform_other(unsigned d) {
  uint8_t actor[64];memcpy(actor,g_ram+d,64);
  if(!select_player(owned_platform.owner^1))abort();
  memcpy(owned_platform.displaced,g_ram+d,64);memcpy(g_ram+d,actor,64);
}
static void owned_platform_owner(unsigned d) {
  uint8_t actor[64];memcpy(actor,g_ram+d,64);
  /* Restore the displaced occupant before select_player captures that pool. */
  memcpy(g_ram+d,owned_platform.displaced,64);
  if(!select_player(owned_platform.owner))abort();
  memcpy(g_ram+d,actor,64);memset(owned_platform.displaced,0,64);
}
static void owned_platform_caller(CpuState *cpu,uint32_t pc) {
  if(!running() || life.menu_owner || !shot_address(cpu->D))return;
  NativePass *p=&owned_platform.contact;unsigned d=cpu->D,at=pc&65535;
  if(at==0x8f77) {
    if(p->pass) {
      if(p->pc!=at || p->pass!=2 || p->entry.d!=d || p->entry.s!=cpu->S)abort();
      return;
    }
    if(!owned_platform_actor(g_ram+d) || !objects.pass ||
        (objects.pc!=0xd0a0 && objects.pc!=0xd0c2) || controller.pass || terrain.pass ||
        contact.pass || draw.pass || solid.pass || item.active || life.scene || g_ram[0x1f2b])return;
    unsigned owner=objects.pass==1?context->anchor:context->anchor^1;
    if(context->current!=owner)abort();
    if(!owned_platform_refuses(g_ram+X2_COOP_BODY) || !owned_platform_rider(owner^1))return;
    /* Let the original caller produce its own refusal result first. Then
     * run only this support wrapper for the independently eligible body. */
    owned_platform.owner=(uint8_t)owner;owned_platform.riders[owner][(d-X2_COOP_SHOTS)/64]=128;
    p->entry=X2CoopRegistersCapture(cpu);p->pc=0x8f77;p->pass=1;return;
  }
  if(!p->pass || p->pc!=0x8f77)return;
  if(at!=0x8f9f || p->entry.d!=d || p->entry.s!=cpu->S)abort();
  if(p->pass==1) {
    p->result=X2CoopRegistersCapture(cpu);owned_platform_other(d);
    X2CoopRegistersRestore(cpu,&p->entry);p->pass=2;
    interp_bridge_pre_opcode_redirect(0x018f77);return;
  }
  owned_platform_owner(d);X2CoopRegistersRestore(cpu,&p->result);
  memset(p,0,sizeof(*p));owned_platform.owner=0;
}
static bool owned_platform_boundary(CpuState *cpu,unsigned at) {
  unsigned d=cpu->D;if(!shot_address(d))return false;
  NativePass *p=&owned_platform.contact;
  if(!p->pass && !owned_platform_actor(g_ram+d))return false;
  unsigned slot=(d-X2_COOP_SHOTS)/64;
  if(p->pass && p->pc==0x8f77) {
    /* The caller borrow already projects its sole eligible counterpart. */
    if(p->pass!=2 || p->entry.d!=d)abort();
    if(at==0xcce7)owned_platform.riders[owned_platform.owner][slot]|=(uint8_t)(1u<<context->current);
    return true;
  }
  if(at==0xcce7) {
    if(p->pass && p->pc==0xcc7f && p->entry.d==d)
      owned_platform.riders[owned_platform.owner][slot]|=(uint8_t)(1u<<context->current);
    return true;
  }
  if(at==0xcc7f || at==0xcd2e) {
    if(p->pass) {
      if(p->pc!=at || p->entry.d!=d || p->entry.s!=cpu->S)abort();
      return true;
    }
    /* Only the original owned-shot loop may lend its actor. Neither its AI,
     * terrain/motion, parent update nor its private sibling slots repeat. */
    if(!objects.pass || (objects.pc!=0xd0a0 && objects.pc!=0xd0c2) || controller.pass ||
        terrain.pass || contact.pass || draw.pass || solid.pass || item.active)return false;
    unsigned owner=objects.pass==1?context->anchor:context->anchor^1;
    if(context->current!=owner)abort();
    owned_platform.owner=(uint8_t)owner;
    uint8_t *riders=&owned_platform.riders[owner][slot];
    if(at==0xcd2e) {
      if(!(*riders&128)) {owned_platform.owner=0;return false;}
      unsigned mask=*riders&3;
      for(unsigned seat=0;seat<2;++seat)if(!owned_platform_rider(seat) ||
          (seat!=owner && (life.scene || g_ram[0x1f2b])))mask&=~(1u<<seat);
      if(!mask) {owned_platform.owner=0;interp_bridge_pre_opcode_redirect(0x08cd4c);return true;}
      p->entry=X2CoopRegistersCapture(cpu);p->pc=0xcd2e;p->pass=1;
      if(!(mask&(1u<<owner))) {owned_platform_other(d);p->pass=3;}
    } else {
      *riders=128;p->entry=X2CoopRegistersCapture(cpu);p->pc=0xcc7f;p->pass=1;
    }
    return true;
  }
  if(!p->pass || p->entry.d!=d || p->entry.s!=cpu->S ||
      (p->pc==0xcc7f?at!=0xcc9f && at!=0xcd2d:at!=0xcd4c))return true;
  unsigned owner=owned_platform.owner;
  bool other=!life.scene && !g_ram[0x1f2b] && owned_platform_rider(owner^1);
  bool repeat=p->pc==0xcc7f || (owned_platform.riders[owner][slot]&(1u<<(owner^1)));
  if(p->pass==1 && other && repeat) {
    p->result=X2CoopRegistersCapture(cpu);owned_platform_other(d);
    X2CoopRegistersRestore(cpu,&p->entry);p->pass=2;
    interp_bridge_pre_opcode_redirect(0x080000|p->pc);return true;
  }
  unsigned pass=p->pass;
  if(pass>=2)owned_platform_owner(d);
  if(pass==2)X2CoopRegistersRestore(cpu,&p->result);
  memset(p,0,sizeof(*p));owned_platform.owner=0;return true;
}
static void solid_boundary(CpuState *cpu,uint32_t pc) {
  if(!running() || life.menu_owner)return;
  unsigned at=pc&65535,d=cpu->D;
  if(owned_platform_boundary(cpu,at))return;
  int slot=solid_slot(d);if(slot<0)return;
  if(at==0xcce7) {
    /* This original TSB is reached only for a top contact. A shared actor's
     * cumulative $2C flag cannot identify which seat is actually riding. */
    if(solid.pass && solid.pc==0xcc7f && solid.entry.d==d)
      riders[slot]|=(uint8_t)(1u<<context->current);
    return;
  }
  if(at==0xcc7f || at==0xcd2e) {
    if(solid.pass) {
      if(solid.pc!=at || solid.entry.d!=d || solid.entry.s!=cpu->S)abort();
      return;
    }
    if(context->current!=context->anchor || controller.pass || terrain.pass || objects.pass || contact.pass || draw.pass || item.active)return;
    if(at==0xcd2e && !(riders[slot]&128))return; /* Unclassified script: retail anchor ownership. */
    if(at==0xcd2e) {
      unsigned mask=riders[slot]&3;
      for(unsigned seat=0;seat<2;++seat)if(context->players[seat].status!=X2_COOP_ALIVE || (life.scene && seat!=context->anchor))mask&=~(1u<<seat);
      if(!mask) {interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0xcd4c);return;}
      solid.entry=X2CoopRegistersCapture(cpu);solid.pc=0xcd2e;solid.pass=1;
      if(!(mask&(1u<<context->anchor))) {
        if(!select_player(context->anchor^1))abort();
        solid.pass=3;
      }
    } else {
      solid.entry=X2CoopRegistersCapture(cpu);solid.pc=0xcc7f;solid.pass=1;riders[slot]=128;
    }
    return;
  }
  if(!solid.pass || cpu->S!=solid.entry.s || d!=solid.entry.d ||
      (solid.pc==0xcc7f?at!=0xcc9f && at!=0xcd2d:at!=0xcd4c))return;
  bool other=partner_enabled();
  bool repeat=solid.pc==0xcc7f || (riders[slot]&(1u<<(context->anchor^1)));
  if(solid.pass==1 && other && repeat) {
    solid.result=X2CoopRegistersCapture(cpu);
    if(!select_player(context->anchor^1))abort();
    X2CoopRegistersRestore(cpu,&solid.entry);solid.pass=2;
    interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|solid.pc);return;
  }
  unsigned pass=solid.pass;
  if(!select_player(context->anchor))abort();
  if(pass==2)X2CoopRegistersRestore(cpu,&solid.result);
  solid.pass=0;settle_deaths();
}
static void height_floor(CpuState *cpu,uint32_t pc) {
  if(!running())return;
  unsigned at=pc&65535;
  if(at==0x87af) {
    if(solid.pass) {
      if(solid.pc!=at || solid.pass!=2 || solid.entry.d!=cpu->D || solid.entry.s!=cpu->S)abort();
      return;
    }
    if(solid_slot(cpu->D)<0 || g_ram[cpu->D+10]!=0x45)return;
    if(context->current!=context->anchor || controller.pass || terrain.pass || objects.pass || contact.pass || draw.pass || item.active)abort();
    solid.entry=X2CoopRegistersCapture(cpu);solid.pc=0x87af;solid.pass=1;return;
  }
  if(!solid.pass || solid.pc!=0x87af || solid.entry.d!=cpu->D || solid.entry.s!=cpu->S)return;
  /* Original class45 updates the shared Cx4 height map once. Its87AF helper
   * only reads that map and applies native player Y/support; repeat that
   * helper for the living counterpart, never the floor actor's controller. */
  if(solid.pass==1 && partner_enabled()) {
    solid.result=X2CoopRegistersCapture(cpu);
    if(!select_player(context->anchor^1))abort();
    X2CoopRegistersRestore(cpu,&solid.entry);solid.pass=2;
    interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0x87af);return;
  }
  if(solid.pass==2) {
    if(!select_player(context->anchor))abort();
    X2CoopRegistersRestore(cpu,&solid.result);
  }
  X2CoopContextCapture(context,g_ram);solid.pass=0;solid.pc=0;
}
static void gravity_region(CpuState *cpu,uint32_t pc) {
  if(!running())return;
  unsigned at=pc&65535;
  if(at==0xd298) {
    if(solid.pass) {
      if(solid.pc!=at || solid.pass!=2 || solid.entry.d!=cpu->D || solid.entry.s!=cpu->S)abort();
      return;
    }
    if(!effect_address(cpu->D) || !g_ram[cpu->D] || g_ram[cpu->D+10]!=0x1b)return;
    if(context->current!=context->anchor || controller.pass || terrain.pass || objects.pass ||
        contact.pass || draw.pass || item.active)abort();
    solid.entry=X2CoopRegistersCapture(cpu);solid.pc=0xd298;solid.pass=1;return;
  }
  if(!solid.pass || solid.pc!=0xd298 || solid.entry.d!=cpu->D || solid.entry.s!=cpu->S)return;
  /* The actual type1B controller selects gravity and advances its timer
   * once. Native29:D298 only reads that value and the subtype's X bounds,
   * then writes absolute player acceleration09F6. Repeat that exact helper
   * for the living partner, including its native out-of-region fallback. */
  if(solid.pass==1 && partner_enabled()) {
    solid.result=X2CoopRegistersCapture(cpu);
    if(!select_player(context->anchor^1))abort();
    X2CoopRegistersRestore(cpu,&solid.entry);solid.pass=2;
    interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0xd298);return;
  }
  if(solid.pass==2) {
    if(!select_player(context->anchor))abort();
    X2CoopRegistersRestore(cpu,&solid.result);
  }
  X2CoopContextCapture(context,g_ram);solid.pass=0;solid.pc=0;
}
static void vehicle_board(CpuState *cpu,uint32_t pc) {
  if(!running() || life.menu_owner || life.scene || cpu->D!=0xcc8)return;
  unsigned at=pc&65535;
  bool chaser=((pc>>16)&127)==2;
  unsigned entry=chaser?0xa108:0x8156,success=chaser?0xa12b:0x8174,end=chaser?0xa13e:0x818e;
  if(at==(chaser?0xa000:0x8000)) {
    if(vehicle_pilot(context->anchor)) {
      X2CoopPlayer *p=&context->players[context->anchor];p->input=RtlGetPadState(context->anchor);
      /* The vehicle runs before the player controller, after native NMI
       * mapped P1. Supply the pilot's held/new edges now; the controller
       * later consumes the same previous_actions exactly once. */
      uint16_t actions=X2CoopActions(p->input,g_ram+0xffc0);
      X2CoopApplyActions(g_ram+X2_COOP_BODY,actions,p->previous_actions);
    }
    return;
  }
  if(at==entry) {
    if(solid.pass) {
      if(solid.pc!=at || solid.pass!=2 || solid.entry.d!=cpu->D || solid.entry.s!=cpu->S)abort();
    } else if(partner_enabled()) {
      if(context->current!=context->anchor || controller.pass || terrain.pass ||
          objects.pass || contact.pass || draw.pass || item.active)abort();
      solid.entry=X2CoopRegistersCapture(cpu);solid.pc=(uint16_t)at;solid.pass=1;
    }
    return;
  }
  if(!solid.pass || solid.pc!=entry || solid.entry.s!=cpu->S)return;
  if(at==success) {
    /* The original overlap, HP and control-lock tests selected this seat.
     * Only its body may receive the following native boarding writes. */
    context->anchor=context->current;solid.pass=0;solid.pc=0;return;
  }
  if(at!=end)return;
  if(solid.pass==1) {
    solid.result=X2CoopRegistersCapture(cpu);
    if(!select_player(context->anchor^1))abort();
    X2CoopRegistersRestore(cpu,&solid.entry);solid.pass=2;
    interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|entry);return;
  }
  if(!select_player(context->anchor))abort();
  X2CoopRegistersRestore(cpu,&solid.result);solid.pass=0;solid.pc=0;
}
static void start_enrolled_zero(X2CoopPlayer *p) {
  unsigned sequence=p->body[2]==0x22?(p->body[3]>=4?0x70:0x6f):0x49;
  if(!X2ZeroAnimationStart(&animations,assets,sequence,&p->zero_animation))abort();
  if(p->body[2]==0x22) {
    /* Enrollment can occur partway through the real beam. These original
     * graphs have matching pose keys except70's terminal X3 idle sentinel. */
    unsigned pose=p->body[0x17]&127;
    if(sequence==0x70 && pose==0x3e && (p->body[0xf]&128))pose=0;
    for(unsigned i=0;i<8 && p->zero_animation.pose!=pose;++i) {
      p->zero_animation.timer=1;
      if(!X2ZeroAnimationAdvance(assets,&p->zero_animation))abort();
    }
    if(p->body[0x13])p->zero_animation.timer=p->body[0x13];
  }
}
static void restart_roster(void) {
  unsigned role=context->players[0].character;
  bool retry=life.wipe && life.stage==g_ram[0x1fad] && g_ram[0x1fb3]+1==life.wipe_lives;
  uint8_t energy[2][X2_COOP_ENERGY_BYTES],partner_enrolled=life.enrolled[1];
  if(retry)for(unsigned seat=0;seat<2;++seat)memcpy(energy[seat],context->players[seat].energy,sizeof(energy[seat]));
  if(!X2CoopContextInit(context,g_ram,role))abort();
  memset(&life,0,sizeof(life));life.enrolled[0]=1;life.stage=g_ram[0x1fad];
  memset(&item,0,sizeof(item));
  if(retry) {
    /* X2 keeps charges on death. Native WRAM belonged to the last world
     * owner; it must not become both players' inventory at checkpoint reset. */
    memcpy(context->players[0].energy,energy[0],sizeof(energy[0]));
    for(unsigned i=0;i<X2_COOP_ENERGY_BYTES;++i)
      g_ram[X2_COOP_ENERGY+i]=(uint8_t)(energy[0][i]|((i&1)?g_ram[X2_COOP_ENERGY+i]&192:0));
    if(partner_enrolled) {
      memcpy(context->players[1].energy,energy[1],sizeof(energy[1]));
      life.enrolled[1]=ENROLL_RETRY;
    }
  }
  if(role==X2_COOP_ZERO) {
    g_ram[X2_COOP_BODY+0x16]=0;memset(g_ram+X2_COOP_AUX,0,96);
    X2CoopContextCapture(context,g_ram);
    start_enrolled_zero(&context->players[0]);
  }
  if(!select_player(0))abort();
  for(unsigned seat=0;seat<2;++seat)reset_shot_art(seat,context->players[seat].body[0x33]);
}
static void place_player(unsigned seat,unsigned x,unsigned y) {
  X2CoopContextCapture(context,g_ram);
  X2CoopPlayer *p=&context->players[seat];
  const X2CoopPlayer *source=&context->players[context->anchor];
  unsigned hp=life.enrolled[seat]==ENROLL_DONE?p->body[0x27]&127:g_ram[0x1fd1];
  unsigned weapon=life.enrolled[seat]==ENROLL_DONE?p->body[0x33]:0;
  unsigned priority=source->body[0xa2],flags=source->body[0x69];
  if(!life.enrolled[seat])memcpy(p->energy,source->energy,sizeof(p->energy));
  memcpy(p->body,source->body,sizeof(p->body));
  /* Clear only the copied velocity. Native acceleration1E/1F remains the
   * source body's initialized physics until the original environment and
   * action handlers adjust it for this player's actual position. */
  memset(p->body+0x28,0,sizeof(p->body)-0x28);memset(p->body+0x1a,0,4);
  memset(p->auxiliaries,0,sizeof(p->auxiliaries));memset(p->shots,0,sizeof(p->shots));
  p->body[1]=2;p->body[2]=p->body[3]=p->body[4]=p->body[7]=0;
  p->body[0xe]=1;p->body[0xf]=0;p->body[0x10]=255;p->body[0x17]=0x80;
  p->body[0x16]=p->character==X2_COOP_X && (g_ram[0x1fd0]&1)?0x18:0;
  putword(p->body+0x20,0xa153);putword(p->body+5,x);putword(p->body+8,y);
  putword(p->body+0x22,x);putword(p->body+0x24,y);
  p->body[0x27]=(uint8_t)(hp|128);p->body[0x2b]=4;p->body[0x2f]=8;
  /* Constants from X2's original $08:94C8..95CA initializer. */
  putword(p->body+0x31,0x9609);putword(p->body+0x5f,0xfa80);
  p->body[0x33]=(uint8_t)weapon;p->body[0x66]=255;p->body[0x67]=3;
  p->body[0x69]=(uint8_t)flags;p->body[0x6f]=0x49;p->body[0x78]=4;
  p->body[0xa2]=(uint8_t)priority;p->body[0xa4]=255;
  if(p->character==X2_COOP_X)for(unsigned part=0;part<3;++part)if(g_ram[0x1fd0]&(2u<<part)) {
    uint8_t *o=p->auxiliaries+part*32;o[0]=1;o[11]=(uint8_t)part;o[16]=0x5d;
  }
  memset(&p->zero_animation,0,sizeof(p->zero_animation));
  memset(&p->zero_combat,0,sizeof(p->zero_combat));
  memset(&p->transport,0,sizeof(p->transport));
  if(source->body[2]==0x22) {
    /* Safe-floor admission may precede the primary's native beam landing.
     * Keep that actual action/phase, fall velocity and animation cursor;
     * an idle replacement exposes a standing partner before arrival ends.
     * Each original A5DC controller then lands at its own validated column. */
    memcpy(p->body,source->body,sizeof(p->body));
    putword(p->body+5,x);putword(p->body+0x22,x);
    p->body[0x27]=(uint8_t)(hp|128);p->body[0x33]=(uint8_t)weapon;
    p->body[0x16]=p->character==X2_COOP_X && (g_ram[0x1fd0]&1)?0x18:0;
  }
  if(p->character==X2_COOP_ZERO)start_enrolled_zero(p);
  p->previous_actions=0;p->shot_command=p->weapon_lock=p->projectile_mask=0;p->status=X2_COOP_ALIVE;
  reset_shot_art(seat,weapon);
  life.enrolled[seat]=1;life.hold[seat]=life.armed[seat]=0;
}
static void lifecycle(CpuState *cpu,uint32_t pc) {
  (void)cpu;(void)pc;
  if(!context)return;
  X2CoopViewsUpdate(g_ram,context,life.scene || !running(),life.menu_owner!=0);
  if(controller.pass || terrain.pass || objects.pass || contact.pass || draw.pass || solid.pass || item.active || captor.active || view_spawn.active || view_actor.active || context->current!=context->anchor)abort();
  if(life.menu_owner)return;
  memset(riders,0,sizeof(riders));
  bool native_stage=stage_player_ready();
  if(!native_stage || g_ram[0x1fad]!=life.stage) {
    life.suspended=1;life.hold[0]=life.hold[1]=0;
    if(!X2ZeroGeometrySelect(&geometry,false))abort();
    if(!native_stage)return;
  }
  if(life.wipe || life.suspended) {
    if(!(g_ram[X2_COOP_BODY+0x27]&127))return;
    restart_roster();
  }
  settle_deaths();if(!running())return;
  /* The shared vehicle consumes canonical player input/position. Preserve its
   * actual pilot across partner returns and current-build loads. */
  for(unsigned seat=0;seat<2;++seat)if(vehicle_pilot(seat) && seat!=context->anchor) {
    if(!select_player(seat))abort();context->anchor=(uint8_t)seat;break;
  }
  for(unsigned seat=0;seat<2;++seat)context->players[seat].input=RtlGetPadState((int)seat);
  X2CoopContextCapture(context,g_ram);
  bool existing_scene=life.scene!=0;vertical_catchup();
  if(life.scene) {
    unsigned owner=(life.scene&3)-1,other=owner^1;
    X2CoopTransport *t=&context->players[other].transport;
    if(life.scene&16) {
      bool leaving=context->players[other].status==X2_COOP_ABSENT;
      bool finished=existing_scene && transport_tick(other);
      if(leaving && t->phase==3) {memset(t,0,sizeof(*t));finished=true;}
      life.hold[0]=life.hold[1]=0;
      /* Release during departure arms a later request, but a held request
       * cannot cancel/restart a beam or turn a join into a withdrawal. */
      for(unsigned seat=0;seat<2;++seat)if(!(context->players[seat].input&4))life.armed[seat]=1;
      if(!finished)return;
      life.scene=0;
      if(!leaving) {
        reset_shot_art(other,context->players[other].body[0x33]);
        if(!other && !vehicle_pilot(owner)) {if(!select_player(0))abort();context->anchor=0;}
        life.armed[other]=0;
      }
      return;
    }
    if(existing_scene && (t->phase==1 || t->phase==2))transport_tick(other);
    if((life.scene&32) && !(life.scene&128)) {
      bool capsule=false;
      for(unsigned d=0xd18;d<0x10d8;d+=64)if(capsule_actor(d))capsule=true;
      if(!capsule)life.scene|=128; /* Native cull/cancel, without a grant. */
    }
    if((life.scene&64) && !(life.scene&128) && !g_ram[0x40] &&
        !g_ram[0x1f4f] && g_ram[X2_COOP_BODY+2]<0x1c) {
      bool intro=false;
      for(unsigned d=0xd18;d<0x10d8;d+=64)
        if(g_ram[d] && g_ram[d+10]==0x68 && !g_ram[d+1])intro=true;
      if(!intro)life.scene|=128;
    }
    if(t->phase==3 && (life.scene&128) && !g_ram[0x1f63] && !g_ram[0x1f24] && !g_ram[0x1f2b] &&
        !g_ram[X2_COOP_BODY+0x6e] && !g_ram[X2_COOP_BODY+0xa3]) {
      uint16_t x,y;
      if(X2CoopFindSceneReturn(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,
                          context->players[other].character,&x,&y)) {
        place_player(other,x,y);t=&context->players[other].transport;
        t->phase=4;t->y=(int16_t)((int)word(g_ram+0x1e60)-(int)y-40);
        transport_art(other,true);transport_sound(0x10);
      }
    } else if(existing_scene && (t->phase==4 || t->phase==5) && transport_tick(other)) {
      reset_shot_art(other,context->players[other].body[0x33]);life.scene=0;
    }
    if(life.scene) {life.hold[0]=life.hold[1]=0;return;}
  }
  /* Voluntary roster changes are gameplay decisions. A script/vehicle/menu
   * cannot lose its actor halfway through its native continuation. */
  bool gameplay=g_ram[0xd1]==4 && g_ram[0xd2]==4 && !g_ram[0x1f63] && g_ram[X2_COOP_BODY+1]==2 &&
      (g_ram[X2_COOP_BODY+0x27]&127) && !g_ram[0x1f24] && !g_ram[0x1f2b] &&
      !g_ram[X2_COOP_BODY+0x6e] && (!g_ram[X2_COOP_BODY+0xa3] || vehicle_pilot(context->anchor)) &&
      g_ram[X2_COOP_BODY+2]!=0x0c && (g_ram[X2_COOP_BODY+2]!=0x2c || vehicle_pilot(context->anchor));
  if(!gameplay) {life.hold[0]=life.hold[1]=0;return;}
  for(unsigned seat=0;seat<2;++seat) {
    X2CoopPlayer *p=&context->players[seat];unsigned other=seat^1;
    bool select=(p->input&4)!=0;
    if(!select) {life.armed[seat]=1;life.hold[seat]=0;}
    if(p->status==X2_COOP_FALLEN) {life.hold[seat]=0;continue;}
    if(p->status==X2_COOP_ALIVE) {
      if(vehicle_pilot(seat)) {life.hold[seat]=0;continue;}
      if(context->players[other].status!=X2_COOP_ALIVE || !(p->body[0x27]&127)) {life.hold[seat]=0;continue;}
      if(select && life.armed[seat] && ++life.hold[seat]>=90) {
        if(!select_player(other))abort();
        context->anchor=(uint8_t)other;
        if(!begin_door_scene())abort();
        p=&context->players[seat];p->status=X2_COOP_ABSENT;life.scene|=16;
        life.hold[seat]=life.armed[seat]=0;
        return;
      }
      continue;
    }
    if((life.enrolled[seat]!=ENROLL_DONE || (select && life.armed[seat])) &&
        context->players[other].status==X2_COOP_ALIVE) {
      uint16_t x,y;
      /* Rabbit's raised pilot needs the lower search origin. Native Chaser
       * kind1 already rides at the floor; +32 starts below that floor. Keep
       * the same terrain, actor and viewport clearance for both vehicles. */
      bool found=vehicle_pilot(other)?X2CoopFindLandingNear(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,
          p->character,word(g_ram+0xccd),word(g_ram+0xcd0)+(g_ram[0xcd2]==0?32:0),&x,&y):
          X2CoopFindLanding(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,p->character,&x,&y);
      if(found) {
        bool returning=life.enrolled[seat]==ENROLL_DONE;
        place_player(seat,x,y);
        if(returning) {
          X2CoopTransport *t=&context->players[seat].transport;
          t->phase=4;t->y=(int16_t)((int)word(g_ram+0x1e60)-(int)y-40);
          transport_art(seat,true);transport_sound(0x10);life.scene=(uint8_t)(17+context->anchor);
          life.armed[seat]=life.hold[seat]=0;return;
        }
        if(!seat && !vehicle_pilot(other)) {if(!select_player(0))abort();context->anchor=0;}
      }
    }
  }
}

const X2CoopController *X2CoopRuntimeController(void) {return &controller;}
static bool native_lock_controller(const uint8_t *body) {
  /* Refill collectors and Giga's action58 own their native hold/effect
   * controllers while1F2B freezes the rest of the world. Parking that
   * controller prevents it from ever clearing the lock. */
  return body[0x6e] || body[2]==0x58;
}
static bool partner_charge_request(unsigned *command,unsigned *pan) {
  const X2CoopPlayer *p=&context->players[context->current^1];
  unsigned actions=X2CoopActions(p->input,g_ram+0xffc0);
  bool imported=p->character==X2_COOP_ZERO && !p->body[0x33];
  /* Original BC26..BC58 emits02 at clock14 and enters phase04, then
   * phases06/08/0A. It does not set87:40; that flag belongs to the imported
   * Zero charge presenter. Special weapons retain the original X2 charge. */
  unsigned phase=p->body[0x58];
  bool charging=imported?p->zero_combat.charge>=21 && (p->body[0x87]&64):
      p->body[0x57]>=20 && phase>=4 && phase<=10 && !(phase&1);
  if(p->status!=X2_COOP_ALIVE || p->transport.phase || !(p->body[0x27]&127) ||
      !charging || !(actions&0x4000) || (actions&~p->previous_actions&0x30))return false;
  *command=imported?X2_ZERO_AUDIO_CHARGE:2;
  int dx=(int)word(p->body+5)-((int)word(g_ram+0x1e5d)+128);
  int position=dx>=0?dx/2:-((-dx+1)/2);if(position>127)position=127;if(position< -127)position=-127;
  *pan=(uint8_t)position;return true;
}
static void transfer_partner_charge(unsigned begin) {
  unsigned command,pan;if(!partner_charge_request(&command,&pan))return;
  unsigned end=g_ram[0x9d3]&30;
  for(unsigned read=begin;read!=end;read=(read+2)&30) {
    if(g_ram[0x9a2+read]!=3)continue;
    g_ram[0x9a2+read]=(uint8_t)command;g_ram[0x9a3+read]=(uint8_t)pan;
  }
}
static void zero_sound_position(CpuState *cpu,uint32_t pc) {
  (void)pc;
  if(!context || !controller.pass || cpu->D!=X2_COOP_BODY)return;
  unsigned command,partner_pan;
  if((cpu->A&255)==3 && partner_charge_request(&command,&partner_pan)) {
    /*02/03 and imported7D share the original charge voice. Transfer this
     * body's stop to the still-held partner's exact cue and source pan;
     * the original SPC driver retains its own voice priority. Current
     * mapped input excludes simultaneous release/weapon-cycle requests. */
    cpu->A=(cpu->A&0xff00)|command;cpu->Y=(uint8_t)partner_pan;return;
  }
  if(context->players[context->current].character!=X2_COOP_ZERO)return;
  /* Native movement/death requests use8549's centered entry. Keep their
   * original command and phase, but locate the actual projected Zero using
   * the same signed half-distance as the native851E positioned entry. */
  int dx=(int)word(g_ram+X2_COOP_BODY+5)-((int)word(g_ram+0x1e5d)+128);
  int pan=dx>=0?dx/2:-((-dx+1)/2);if(pan>127)pan=127;if(pan< -127)pan=-127;
  cpu->Y=(uint8_t)pan;
}
static void zero_slide_boundary(CpuState *cpu,uint32_t pc) {
  if(!running() || life.scene || cpu->D!=X2_COOP_BODY ||
      context->players[context->current].character!=X2_COOP_ZERO ||
      context->players[context->current].status!=X2_COOP_ALIVE ||
      context->players[context->current].transport.phase)return;
  unsigned next=X2ZeroGeometrySlideHold(&geometry,g_ram,pc);
  if(next)interp_bridge_pre_opcode_redirect((pc&0xff0000)|next);
}
static void boundary(CpuState *cpu,uint32_t pc) {
  if(!context)return;
  unsigned other=context->anchor^1,at=pc&65535;
  bool corpse=(life.deaths&(1u<<other)) && context->players[other].status==X2_COOP_FALLEN;
  if(!running() && !(life.wipe && (corpse || controller.pass)))return;
  bool frozen=g_ram[0x1f2b]!=0;
  bool paused=frozen && context->current==context->anchor &&
      context->players[context->current].status==X2_COOP_ALIVE && !native_lock_controller(g_ram+X2_COOP_BODY);
  /* The collector/caster retains its native hold/effect controller. An
   * ordinary world owner must pause too when the other seat collects. */
  bool held_partner=frozen && !native_lock_controller(context->players[other].body);
  unsigned mode=corpse?X2_COOP_PARTNER_DEATH:life.scene || held_partner?X2_COOP_PARTNER_PARKED:X2_COOP_PARTNER_LIVE;
  if(paused)mode|=X2_COOP_PRIMARY_PAUSED;
  if(at==0x9430 && !controller.pass) {
    context->players[0].input=RtlGetPadState(0);context->players[1].input=RtlGetPadState(1);
  }
  bool live=context->players[context->current].status==X2_COOP_ALIVE;
  if(at==0x94c3 && controller.pass && !paused && live && context->players[context->current].character==X2_COOP_ZERO)
    X2ZeroCombatEnd(&context->players[context->current].zero_combat,g_ram);
  if(at==0x94c3 && controller.pass && live)constrain_player();
  if(at==0x94c3 && controller.pass==1 && corpse)memcpy(life.death_flags,g_ram+0x1f25,7);
  if(at==0x94c3 && controller.pass==3) {
    memcpy(g_ram+0x1f25,life.death_flags,7);
    if(g_ram[X2_COOP_BODY+2]==0x0c && g_ram[X2_COOP_BODY+3]==6)
      life.deaths&=(uint8_t)~(1u<<context->current);
  }
  int route=X2CoopControllerBoundary(&controller,context,cpu,g_ram,pc,mode);
  if(route<0) {
    fprintf(stderr,"[x2-coop] inconsistent native controller frame at $%06X\n",(unsigned)pc);abort();
  }
  const X2CoopPlayer *teammate=&context->players[context->current^1];
  bool giga_pending=teammate->status==X2_COOP_ALIVE && (teammate->body[0x87]&0x20);
  /* Native29:9503 reserves1F4F for the capsule itself. Its recorded body
   * demonstration legitimately casts Giga inside that reservation. The
   * native movie owns X's action words and parks the other controller;
   * this is not a competing player's cast. Keep ordinary exclusivity. */
  bool capsule_movie=live && (life.scene&32) && g_ram[0x1f63] && context->current==context->anchor &&
      context->players[context->current].character==X2_COOP_X;
  if(at==0x9430 && !capsule_movie && (g_ram[0x1f4f] || giga_pending) && g_ram[X2_COOP_BODY+0x33]==18 &&
      g_ram[X2_COOP_BODY+2]!=0x58) {
    /* Giga owns one original full-screen effect and its shared scratch.
     * B837 spends charge before B915 queues87:20, one update before C520
     * starts the effect. Reserve that pending request too. Controller order
     * settles simultaneous requests without another owner field. Preserve
     * the waiting seat's charge and require a fresh Fire after release. */
    g_ram[X2_COOP_BODY+0x87]&=(uint8_t)~0x20;
    g_ram[X2_COOP_BODY+0x37]&=(uint8_t)~0x40;
    g_ram[X2_COOP_BODY+0x3b]&=(uint8_t)~0x40;
  }
  if(!X2ZeroGeometrySelect(&geometry,context->players[context->current].character==X2_COOP_ZERO))abort();
  if(at==0x9430) {
    unsigned weapon=g_ram[X2_COOP_BODY+0x33];if(weapon>16 || (weapon&1))weapon=0;
    if(cached_weapon[context->current]!=weapon)reset_shot_art(context->current,weapon);
  }
  if(at==0x9430 && !paused && context->players[context->current].status==X2_COOP_ALIVE &&
      context->players[context->current].character==X2_COOP_ZERO) {
    X2CoopPlayer *p=&context->players[context->current];
    RtlApuLock();bool sound_ready=X2ZeroAudioInstall(g_snes->apu,X2ZeroAssetsSoundData(assets));RtlApuUnlock();
    if(!sound_ready) {fprintf(stderr,"[x2-coop] original Zero SFX cannot bind to the native driver\n");abort();}
    /* Shoryuken's native rise/fall handlers hold single X poses and never
     * call C673. Advance only Zero's original multi-record jump graphs once
     * per actual personal controller update, retaining native X2 physics,
     * phase changes and all events. Existing serialized animation owns time. */
    if(g_ram[X2_COOP_BODY+2]==0x42 && g_ram[X2_COOP_BODY+3]>=4 && g_ram[X2_COOP_BODY+3]<=8)
      X2ZeroAnimationAdvance(assets,&p->zero_animation);
    unsigned sound_begin=g_ram[0x9d3]&30;
    if(!life.scene)X2ZeroGeometrySlideTick(&geometry,g_ram);
    X2ZeroCombatBegin(&p->zero_combat,assets,g_ram);
    /* Zero's original combat queues directly into the same native ring. */
    transfer_partner_charge(sound_begin);
  }
  if(route)interp_bridge_pre_opcode_redirect((uint32_t)route);
  else if(!controller.pass)settle_deaths();
}
static void animation(CpuState *cpu,uint32_t pc) {
  if((!running() && !zero_intro_arrival()) || cpu->D!=X2_COOP_BODY)return;
  X2CoopPlayer *p=&context->players[context->current];
  if(p->character!=X2_COOP_ZERO)return;
  if(g_ram[X2_COOP_BODY+0x16]==0x18)g_ram[X2_COOP_BODY+0x16]=0;
  if(g_ram[X2_COOP_BODY+0x16]!=0)return;
  if((pc&65535)==0xc690)X2ZeroAnimationStart(&animations,assets,cpu->A&255,&p->zero_animation);
  else X2ZeroAnimationAdvance(assets,&p->zero_animation);
}
static void chr(CpuState *cpu,uint32_t pc) {
  (void)pc;
  if(running() && cpu->D==X2_COOP_BODY && (g_ram[X2_COOP_BODY+0x17]&128)) {
    /* Native class0B/group60 inherits the actual dash body's low CHR tiles.
     * Keep its real startup/steady partial DMA in the existing creator atlas,
     * before Zero's body upload is diverted or the other body replaces VRAM.
     * The imported X3 body remains in its original separate presenter. */
    if(!X2ShotArtUpload(&shot_art[context->current][0],g_snes->cart->rom,
        g_snes->cart->romImageSize,g_ram,g_ram+X2_COOP_BODY))abort();
  }
  if(running() && shot_address(cpu->D) && !X2ZeroCombatOwns(g_ram,cpu->D)) {
    uint8_t *b=g_ram+cpu->D;
    if((b[0x17]&128) && !X2ShotArtUpload(&shot_art[context->current][0],
        g_snes->cart->rom,g_snes->cart->romImageSize,g_ram,b)) {
      fprintf(stderr,"[x2-coop] unresolved native shot upload d=%04x group=%02x pose=%02x table=%04x\n",
          cpu->D,b[0x16],b[0x17],word(b+0x31));abort();
    }
    /* The recorded capsule demonstration owns X and parks the partner, so
     * its original upload/DMA queue has no competing seat. Retain that real
     * native work and timing as well as the private presentation cache. */
    if((life.scene&32) && context->current==context->anchor &&
        context->players[context->current].character==X2_COOP_X)return;
    /* Both seats own private destinations. The other player's native weapon
     * bulk load must never change the anchor's already-active projectile. */
    b[0x17]&=127;interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0xc9b6);
    return;
  }
  if(!context || cpu->D!=X2_COOP_BODY || context->players[context->current].character!=X2_COOP_ZERO ||
      (!running() && !zero_intro_arrival() && !(life.wipe && g_ram[0xd1]==4 && g_ram[0xd2]==6)))return;
  /* The scripted bike and rider share native CHR. Keep its original upload
   * while adding Zero's original helmet; the subsequent jump uses Zero's
   * full imported body and must not upload/draw a substitute X. */
  if(zero_intro_arrival() && native_pilot_pose(g_ram+X2_COOP_BODY))return;
  /* PHP already ran. Return through the real PLP/RTL, keeping X's CHR
   * allocations while the private original X3 plane draws Zero. */
  g_ram[X2_COOP_BODY+0x17]&=127;
  interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0xc9b6);
}
static void shot_queue(CpuState *cpu,uint32_t pc) {
  /* Native shots retain actual successful pointer-queue admission and order.
   * Imported saber geometry has its separate Zero presenter. */
  if(running() && shot_address(cpu->D) && X2ZeroCombatOwns(g_ram,cpu->D))
    interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0xd8af);
}
static void auxiliary_queue_owner(CpuState *cpu,uint32_t pc) {
  if(!running() || (!auxiliary_address(cpu->D) && !shot_address(cpu->D)) || !context->current)return;
  /* Each retail queue has32 two-byte pointers. Actor addresses use only
   * low WRAM; retain P2 in their unused high bit after the original STA.
   * This changes no native return register or flag, and WRAM snapshots
   * already retain the binding until D42A consumes that exact request. */
  static const unsigned tails[]={0xd8aa,0xd8bf,0xd8d4,0xd8e9,0xd8fe,0xd913};
  for(unsigned i=0;i<6;++i)if((pc&65535)==tails[i]) {
    if(cpu->X>=64 || (cpu->X&1))abort();
    g_ram[0x701+i*64+cpu->X]|=128;return;
  }
}
static void dash_effect_owner(CpuState *cpu,uint32_t pc) {
  if(!running())return;
  unsigned at=pc&0x7fffff,d=cpu->D;
  if(at==0x08c243) {
    /* Original C240 has just assigned class0B. Its unused parent bytes
     * retain the creator in ordinary WRAM, as in X1's actual dash repair. */
    unsigned effect=cpu->X;
    if(d==X2_COOP_BODY && effect_address(effect) && g_ram[effect] && g_ram[effect+10]==0x0b) {
      g_ram[effect+12]=(uint8_t)(context->current+1);g_ram[effect+13]=0xd5;
    }
    return;
  }
  if(at==0x00f712) {
    if(!effect_address(d) || g_ram[d+10]!=0x0b || g_ram[d+13]!=0xd5 ||
        !g_ram[d+12] || g_ram[d+12]>2)return;
    if(controller.pass || terrain.pass || objects.pass || contact.pass || draw.pass || solid.pass || item.active || context->current!=context->anchor)abort();
    unsigned owner=g_ram[d+12]-1;
    if(context->players[owner].status!=X2_COOP_ALIVE || context->players[owner].transport.phase ||
        (life.scene && owner!=context->anchor)) {
      memset(g_ram+d,0,4);g_ram[d+14]=g_ram[d+15]=0;
      /* F712 is the outer JSR trampoline: return through its native RTS,
       * never through the inner updater's RTL with the wrong guest stack. */
      interp_bridge_pre_opcode_redirect((pc&0xff0000)|0xf716);return;
    }
    objects.entry=X2CoopRegistersCapture(cpu);objects.pc=0xf712;
    objects.pass=(uint8_t)(owner==context->anchor?1:2);
    if(!select_player(owner))abort();return;
  }
  if(at==0x00f716 && objects.pass && objects.pc==0xf712) {
    if(cpu->S!=objects.entry.s || cpu->D!=objects.entry.d)abort();
    if(!select_player(context->anchor))abort();objects.pass=0;
  }
}
static void terrain_boundary(CpuState *cpu,uint32_t pc) {
  if(!running())return;
  if((pc&65535)==0xc31d) {
    if(!terrain.pass) {terrain.entry=X2CoopRegistersCapture(cpu);terrain.pass=1;}
    if(g_ram[0x1f2b] && !g_ram[X2_COOP_BODY+0x6e])
      interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0xc325);
    return;
  }
  if(!terrain.pass || cpu->S!=terrain.entry.s || cpu->D!=X2_COOP_BODY) {
    fprintf(stderr,"[x2-coop] inconsistent native terrain frame\n");abort();
  }
  if(terrain.pass==1 && partner_enabled()) {
    terrain.result=X2CoopRegistersCapture(cpu);
    if(!select_player(context->anchor^1))abort();
    X2CoopRegistersRestore(cpu,&terrain.entry);terrain.pass=2;
    interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0xc31d);
    return;
  }
  if(terrain.pass==2) {
    if(!select_player(context->anchor))abort();
    X2CoopRegistersRestore(cpu,&terrain.result);
  }
  X2CoopContextCapture(context,g_ram);terrain.pass=0;settle_deaths();
}
static void object_boundary(CpuState *cpu,uint32_t pc) {
  if(!running())return;
  unsigned at=pc&65535;
  bool entry=at==0xcf80 || at==0xd0a0 || at==0xd0c2 || at==0xd107 || at==0xd124;
  if(entry) {
    if(!objects.pass) {
      objects.entry=X2CoopRegistersCapture(cpu);objects.pc=(uint16_t)at;objects.pass=1;
    } else if(objects.pass!=2 || at!=objects.pc)abort();
    return;
  }
  /* These are the original RTS boundaries of the owned charge/shot/effect
   * loops. The world's enemies, item pool and scheduler are never replayed. */
  if(!objects.pass || cpu->S!=objects.entry.s)abort();
  /* Retail chooses the frozen D0C2/D124 loops from the shared lock flags.
   * Their native live-bit filters still advance the effect that owns the
   * freeze. Run that same selected loop for both private pools: parking the
   * partner's entire pass strands a P2 Crystal effect with no expiry tick. */
  if(objects.pass==1 && !life.scene && context->players[context->anchor^1].status==X2_COOP_ALIVE) {
    objects.result=X2CoopRegistersCapture(cpu);
    if(!select_player(context->anchor^1))abort();
    X2CoopRegistersRestore(cpu,&objects.entry);objects.pass=2;
    interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|objects.pc);return;
  }
  if(objects.pass==2) {
    if(!select_player(context->anchor))abort();
    X2CoopRegistersRestore(cpu,&objects.result);
  }
  X2CoopContextCapture(context,g_ram);objects.pass=0;
}
static void contact_boundary(CpuState *cpu,uint32_t pc) {
  if(!running() || contact.pass>=4)return;
  unsigned at=pc&65535,d=cpu->D;
  if(at==0xd752 && capsule_actor(d)) {
    int x=capsule_x();
    if(x<0) {interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0xd795);return;}
    if(controller.pass || terrain.pass || objects.pass || contact.pass || draw.pass || solid.pass || item.active)abort();
    /* One native contact against eligible X, never a generic retry on Zero. */
    contact.entry=X2CoopRegistersCapture(cpu);contact.result=contact.entry;contact.pc=0xd752;contact.pass=3;
    if(!select_player((unsigned)x))abort();return;
  }
  if(at==0xd752 || at==0xd79a) {
    /* Ordinary enemies and hostile shots. Scripted riders, pickups and other
     * world-object pools need their own ownership rules before enrollment. */
    bool enemy=(d>=0xd18 && d<0x10d8 && !((d-0xd18)%64)) ||
               (d>=0x1318 && d<0x1518 && !((d-0x1318)%64));
    if(!enemy || !g_ram[d] || !partner_enabled())return;
    if(!contact.pass) {
      if(context->current!=context->anchor || controller.pass || terrain.pass || objects.pass || solid.pass)return;
      contact.entry=X2CoopRegistersCapture(cpu);contact.pc=(uint16_t)at;contact.pass=1;
    } else if(contact.pass!=2 || contact.pc!=at || contact.entry.d!=d)abort();
    return;
  }
  /* Shared native RTLs also serve helpers. Only the original balanced guest
   * frame may finish this pass; nested overlap tests must return normally. */
  if(!contact.pass || cpu->S!=contact.entry.s || cpu->D!=contact.entry.d)return;
  if(contact.pass==3 && contact.pc==0xd752) {
    bool entered=(cpu->A&255)!=0;contact.pass=0;contact.pc=0;
    if(entered) {
      X2CoopViewsAdoptPlayer(g_ram,context,context->current,life.scene!=0);
      context->anchor=context->current;if(begin_door_scene())life.scene|=32;
    } else if(!select_player(context->anchor))abort();
    return;
  }
  if(contact.pass==1) {
    /* Retail ends a projectile scan on its first hit (including reflection
     * and immunity). Scan the partner's projectiles only after a real miss. */
    if(contact.pc==0xd79a && at!=0xd7d4) {contact.pass=0;return;}
    contact.result=X2CoopRegistersCapture(cpu);
    if(!select_player(context->anchor^1))abort();
    X2CoopRegistersRestore(cpu,&contact.entry);contact.pass=2;
    interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|contact.pc);return;
  }
  /* A native projectile deflection is a consumed A=0/V=1 hit. Only D7D4
   * means that scan missed; preserve every other terminal's full result. */
  bool first_hit=(contact.result.a&255)!=0;
  bool second_missed=contact.pc==0xd79a?at==0xd7d4:!(cpu->A&255);
  if(!select_player(context->anchor))abort();
  if(first_hit || second_missed)X2CoopRegistersRestore(cpu,&contact.result);
  contact.pass=0;settle_deaths();
}
static bool x_body_drawable(unsigned x) {
  const X2CoopPlayer *p=&context->players[x];
  const uint8_t *b=x==context->current?g_ram+X2_COOP_BODY:p->body;
  return p->status==X2_COOP_ALIVE ||
      (p->status==X2_COOP_FALLEN && b[2]==0x0c && b[0xe]);
}
static void draw_boundary(CpuState *cpu,uint32_t pc) {
  if(!context)return;
  unsigned at=pc&65535;
  unsigned x=context->players[0].character==X2_COOP_X?0:1;
  if(at==0xd42a && !running() && !draw.pass) {
    unsigned pointer=(cpu->D+cpu->X)&65535;
    if(auxiliary_address(pointer&32767) || shot_address(pointer&32767)) {
      cpu->X&=32767;
      if(shot_address(pointer&32767) || (pointer>>15)!=context->anchor)
        interp_bridge_pre_opcode_redirect((pc&0xff0000)|0xd49b);
      return;
    }
  }
  bool death=life.wipe && g_ram[0xd1]==4 && g_ram[0xd2]==6 && x_body_drawable(x);
  if(!running() && !draw.pass && !death) {
    if((zero_stage_departure() || zero_death_owner() ||
        (zero_intro_arrival() && !native_pilot_pose(g_ram+X2_COOP_BODY))) && (pc&65535)==0xd49c)
      interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0xd4a6);
    return;
  }
  if(at==0xd42a) {
    unsigned pointer=(cpu->D+cpu->X)&65535,actor=pointer&32767;
    bool dash=private_dash(actor,g_ram+actor);
    if((!auxiliary_address(actor) && !shot_address(actor) && !dash) || (draw.pass && draw.pc==0xd3f9))return;
    unsigned owner=dash?g_ram[actor+12]-1:pointer>>15;
    cpu->X&=32767;
    if(draw.pass || context->current!=context->anchor || controller.pass || terrain.pass || objects.pass || contact.pass || solid.pass)abort();
    if(context->players[owner].status!=X2_COOP_ALIVE || context->players[owner].transport.phase ||
        (life.scene && owner!=context->anchor)) {
      interp_bridge_pre_opcode_redirect((pc&0xff0000)|0xd49b);return;
    }
    /* Native D42A is the actual late descriptor submission. In particular,
     * auxiliary05 reads Buster's real history at018539 and queues additional
     * pieces; one final shot-body image cannot represent those primitives.
     * Borrow its real owner, retain this exact descriptor in the existing
     * canonical queued/completed/DMA-visible list, then suppress stale guest
     * weapon CHR. No actor, history, culling or source update is replayed. */
    if(!select_player(owner))abort();
    if(shot_address(actor) || weapon_auxiliary(actor,g_ram+actor) || dash) {
      if(world_queued.count<128) {
        X2CoopWorldDraw *entry=&world_queued.actors[world_queued.count++];
        putword(entry->address,actor);memcpy(entry->body,g_ram+actor,32);entry->owner=(uint8_t)(owner+1);
      }
      if(!select_player(context->anchor))abort();
      interp_bridge_pre_opcode_redirect((pc&0xff0000)|0xd49b);return;
    }
    draw.entry=X2CoopRegistersCapture(cpu);draw.pc=0xd42a;draw.pass=(uint8_t)(owner+1);
    return;
  }
  if(at==0xd3f9) {
    /* The three armor objects are drawn directly, before the native body.
     * Their RAM must belong to X even when Zero owns the world update. */
    if(draw.pass || context->current!=context->anchor || controller.pass || terrain.pass || objects.pass || contact.pass || solid.pass)abort();
    draw.entry=X2CoopRegistersCapture(cpu);draw.pc=0xd3f9;draw.pass=(uint8_t)(x+1);
    if(context->players[x].status!=X2_COOP_ALIVE || context->players[x].transport.phase ||
        (life.scene && x!=context->anchor)) {
      draw.pass=0;interp_bridge_pre_opcode_redirect((pc&0xff0000)|0xd429);return;
    }
    if(!select_player(x))abort();return;
  }
  if(at==0xd49c) {
    if(draw.pass || context->current!=context->anchor || controller.pass || terrain.pass || objects.pass || contact.pass || solid.pass)abort();
    draw.entry=X2CoopRegistersCapture(cpu);draw.pc=0xd49c;
    if(!x_body_drawable(x) || (life.scene && x!=context->anchor)) {
      draw.pc=0xd4a6;draw.pass=(uint8_t)(context->anchor+1);
      interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0xd4a6);return;
    }
    if(!(context->players[x].status==X2_COOP_FALLEN?
        X2CoopContextSelectFallen(context,g_ram,x) && X2ZeroGeometrySelect(&geometry,false):select_player(x)))abort();
    draw.pass=(uint8_t)(x+1);
    /* D42A immediately copies this body's coordinates, pose descriptor and
     * attributes into Cx4 RAM. Later OAM conversion no longer reads the body. */
    return;
  }
  if(at==0xd49b && (!draw.pass || draw.pc!=0xd42a))return;
  if(at==0xd429 && (!draw.pass || draw.pc!=0xd3f9))return;
  if(!draw.pass || cpu->S!=draw.entry.s || cpu->D!=draw.entry.d)abort();
  if(!(context->players[context->anchor].status==X2_COOP_FALLEN?
      X2CoopContextSelectFallen(context,g_ram,context->anchor) && X2ZeroGeometrySelect(&geometry,false):select_player(context->anchor)))abort();
  draw.pass=0;
}
static void zero_projectile(CpuState *cpu,uint32_t pc) {
  if(!running() || context->players[context->current].character!=X2_COOP_ZERO)return;
  X2ZeroCombat *z=&context->players[context->current].zero_combat;
  unsigned at=pc&65535;
  if((pc>>16&127)==0) {
    if(X2ZeroCombatOwns(g_ram,cpu->D))interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0xd0af);
  } else if(at==0xd7b1) {
    if(X2ZeroCombatAlreadyHit(z,g_ram,cpu->D,cpu->X))
      interp_bridge_pre_opcode_redirect(((uint32_t)cpu->PB<<16)|0xd7c4);
  } else {
    unsigned value=X2ZeroCombatDamage(z,g_ram,cpu->D,cpu->X,cpu->A&255);
    cpu_write_a_m(cpu,(uint16_t)value);cpu->_flag_Z=value==0;cpu->_flag_N=(value&128)!=0;cpu_mirrors_to_p(cpu);
  }
}
unsigned X2CoopRuntimeMuzzleOffset(unsigned object,unsigned native_index,unsigned axis,unsigned original) {
  if(!running() || context->players[context->current].character!=X2_COOP_ZERO ||
      !shot_address(object) || axis>1)return original;
  const X2CoopPlayer *p=&context->players[context->current];
  unsigned pose=X2ZeroCombatPose(&p->zero_combat,assets,p->zero_animation.pose);
  const uint8_t *muzzle=X2ZeroAssetsMuzzle(assets);
  unsigned off=pose<117?muzzle[pose]:0;
  if(!off) {
    /* The native load's index is authoritative. Initial shots use $3C;
     * Chain's return/latch/link helpers instead use the retained $1F44. */
    unsigned seq=native_index/2;
    unsigned anim=seq<256?animations.offsets[seq]:0;
    if(!anim)return original;
    pose=X2ZeroAssetsAnimation(assets)[anim+2];off=muzzle[pose];
  }
  if(!off)return original;
  /* Reuse X1's original X3 muzzle conversion: signed Y is relative to
   * Zero's body anchor, and X3 stores LEFT-facing X. X2's B5F6/B5F7
   * consumers expect positive X and signed Y, then perform their original
   * mirroring, sign extension and body addition. Replace only those table
   * bytes, retaining later native spreads, flight, latch and pull geometry.
   * Body-centered Crystal/Bubble/Burner/Silk charged effects do not read
   * this table and must retain their native centers. */
  return axis?(uint8_t)((int8_t)muzzle[120+off]-8):(uint8_t)(-(int8_t)muzzle[121+off]);
}
static void zero_muzzle(CpuState *cpu,uint32_t pc) {
  unsigned at=pc&65535;
  unsigned axis=at!=0x88f2 && at!=0x8930 && at!=0x8c0c && at!=0x9b2f && at!=0x9c07;
  unsigned original=cpu->A&255,value=X2CoopRuntimeMuzzleOffset(cpu->D,cpu->X,axis,original);
  if(value==original)return;
  cpu_write_a_m(cpu,(uint16_t)value);cpu->_flag_Z=value==0;cpu->_flag_N=(value&128)!=0;cpu_mirrors_to_p(cpu);
}
bool X2CoopRuntimeAttach(X2CoopContext *s,const X2ZeroAssets *a) {
#ifdef SNESRECOMP_SUPPLEMENTAL_TIMING
  cpu_set_supplemental_policy(supplemental_replay);
#endif
  if(context || !X2CoopContextValid(s) || !a || s->current!=s->anchor ||
      s->players[s->anchor].status!=X2_COOP_ALIVE ||
      !g_snes || !g_snes->cart || !g_ppu)return false;
  if(!X2ZeroAudioHostLayoutValid(g_snes->cart->rom,g_snes->cart->romImageSize))return false;
  X2ZeroAnimationMap map;
  if(!X2ZeroAnimationMapBuild(&map,g_snes->cart->rom,g_snes->cart->romImageSize,a))return false;
  if(!X2ZeroGeometryInit(&geometry,g_snes->cart->rom,g_snes->cart->romImageSize))return false;
  X2CoopViewsSetRom(g_snes->cart->rom,g_snes->cart->romImageSize);X2CoopViewsReset();
  const unsigned view_hooks[]={0x00cf4e,0x00dc59,0x00dcd9,0x00dce5,0x00dd34,0x00dd95,0x00d813,0x00d834,0x00d859};
  for(unsigned i=0;i<sizeof(view_hooks)/sizeof(view_hooks[0]);++i)
    if(!interp_bridge_add_pre_opcode_hook(view_hooks[i],view_world_boundary))return false;
  const unsigned actor_hooks[]={0x00d1cd,0x00d1d0,0x00d1f1,0x00d1f4,0x00d166,0x00d169,0x00d18e,0x00d191};
  for(unsigned i=0;i<sizeof(actor_hooks)/sizeof(actor_hooks[0]);++i)
    if(!interp_bridge_add_pre_opcode_hook(actor_hooks[i],view_actor_boundary))return false;
  if(!interp_bridge_add_pre_opcode_hook(0x08dcdd,view_scene_boundary) ||
     !interp_bridge_add_pre_opcode_hook(0x08dd02,view_scene_boundary))return false;
  if(!interp_bridge_add_pre_opcode_hook(0x07d181,view_beetle_boundary) ||
     !interp_bridge_add_pre_opcode_hook(0x07d6b3,view_beetle_boundary))return false;
  if(!interp_bridge_add_pre_opcode_hook(0x07debe,view_lift_boundary))return false;
  if(!interp_bridge_add_pre_opcode_hook(0x089430,boundary) ||
     !interp_bridge_add_pre_opcode_hook(0x0894c3,boundary) ||
     !interp_bridge_add_pre_opcode_hook(0x08c690,animation) ||
     !interp_bridge_add_pre_opcode_hook(0x08c673,animation) ||
     !interp_bridge_add_pre_opcode_hook(0x08c9b9,chr) ||
     !interp_bridge_add_pre_opcode_hook(0x08c31d,terrain_boundary) ||
     !interp_bridge_add_pre_opcode_hook(0x08c325,terrain_boundary))return false;
  const unsigned slide_hooks[]={0x089cc3,0x089cec,0x089cef,0x089cf2};
  for(unsigned i=0;i<sizeof(slide_hooks)/sizeof(slide_hooks[0]);++i)
    if(!interp_bridge_add_pre_opcode_hook(slide_hooks[i],zero_slide_boundary))return false;
  if(!interp_bridge_add_pre_opcode_hook(0x008550,zero_sound_position))return false;
  if(!interp_bridge_add_pre_opcode_hook(0xce73,lifecycle) ||
      !interp_bridge_add_pre_opcode_hook(0x00990e,pit_boundary) ||
      !interp_bridge_add_pre_opcode_hook(0x00e0fb,pit_boundary))return false;
  if(!interp_bridge_add_pre_opcode_hook(0x08a6ff,death_boundary) ||
      !interp_bridge_add_pre_opcode_hook(0x08a71c,death_boundary))return false;
  if(!interp_bridge_add_pre_opcode_hook(0x08a6e3,death_orb_spawn))return false;
  if(!interp_bridge_add_pre_opcode_hook(0x00d42a,death_orb_queue))return false;
  if(!interp_bridge_add_pre_opcode_hook(0x00d2aa,death_orb_queue))return false;
  if(!interp_bridge_add_pre_opcode_hook(0x00d291,death_orb_queue) ||
     !interp_bridge_add_pre_opcode_hook(0x7e2073,death_orb_queue))return false;
  const unsigned solids[]={0xcc7f,0xcce7,0xcc9f,0xcd2d,0xcd2e,0xcd4c};
  for(unsigned i=0;i<6;++i)if(!interp_bridge_add_pre_opcode_hook(0x080000|solids[i],solid_boundary) ||
      !interp_bridge_add_pre_opcode_hook(0x080000|solids[i],pickup_boundary))return false;
  if(!interp_bridge_add_pre_opcode_hook(0x2ac8c3,lateral_crush_boundary) ||
      !interp_bridge_add_pre_opcode_hook(0x2ac8d8,lateral_crush_boundary))return false;
  if(!interp_bridge_add_pre_opcode_hook(0x0593b5,lateral_crush_boundary) ||
      !interp_bridge_add_pre_opcode_hook(0x0593ca,lateral_crush_boundary))return false;
  if(!interp_bridge_add_pre_opcode_hook(0x0587af,height_floor) ||
      !interp_bridge_add_pre_opcode_hook(0x0587cb,height_floor))return false;
  if(!interp_bridge_add_pre_opcode_hook(0x29d298,gravity_region) ||
      !interp_bridge_add_pre_opcode_hook(0x29d2c8,gravity_region))return false;
  const uint32_t vehicle_hooks[]={0x038000,0x038156,0x038174,0x03818e,0x02a000,0x02a108,0x02a12b,0x02a13e};
  for(unsigned i=0;i<8;++i)if(!interp_bridge_add_pre_opcode_hook(vehicle_hooks[i],vehicle_board))return false;
  if(!interp_bridge_add_pre_opcode_hook(0x018f77,owned_platform_caller) ||
      !interp_bridge_add_pre_opcode_hook(0x018f9f,owned_platform_caller))return false;
  const unsigned weapon_latches[]={0x018e38,0x018e00,0x019d09,0x019ef3,0x02ac29,0x02ad36,0x08bee8,0x00a1b8};
  for(unsigned i=0;i<8;++i)if(!interp_bridge_add_pre_opcode_hook(weapon_latches[i],weapon_latch))return false;
  const unsigned pickups[]={0xcfad,0xcfd1,0xcfb0,0xcfd4,0x08d865,0x08d86c,0x08d874,0x08d95d};
  for(unsigned i=0;i<8;++i)if(!interp_bridge_add_pre_opcode_hook(pickups[i],pickup_boundary))return false;
  const unsigned item_solids[]={0x01d822,0x01d838,0x01d8e9};
  for(unsigned i=0;i<3;++i)if(!interp_bridge_add_pre_opcode_hook(item_solids[i],pickup_boundary))return false;
  const unsigned doors[]={0x01dfc8,0x01dfed,0x01dfee,0x01e176};
  for(unsigned i=0;i<4;++i)if(!interp_bridge_add_pre_opcode_hook(doors[i],pickup_boundary))return false;
  if(!interp_bridge_add_pre_opcode_hook(0x29ba71,story_zero_boundary) ||
     !interp_bridge_add_pre_opcode_hook(0x29ba79,story_zero_boundary))return false;
  const unsigned captures[]={0x00d1cd,0x00d1d0,0x00d1f1,0x00d1f4,0x00daff,0x04aba8,0x04b31d,0x04b70b};
  for(unsigned i=0;i<sizeof(captures)/sizeof(captures[0]);++i)
    if(!interp_bridge_add_pre_opcode_hook(captures[i],capture_boundary))return false;
  const unsigned capsules[]={0x930b,0x9338,0x938d,0x9679};
  for(unsigned i=0;i<4;++i)if(!interp_bridge_add_pre_opcode_hook(0x290000|capsules[i],capsule_boundary))return false;
  const unsigned menus[]={0x9f3e,0x9f9c,0xc3bf,0xe55f};
  for(unsigned i=0;i<4;++i)if(!interp_bridge_add_pre_opcode_hook(menus[i],menu_boundary))return false;
  const unsigned cameras[]={0xdea1,0xdeac,0xdec0,0xdecb};
  for(unsigned i=0;i<4;++i)if(!interp_bridge_add_pre_opcode_hook(cameras[i],camera_target))return false;
  const unsigned object_hooks[]={0xcf80,0xcfa0,0xd0a0,0xd0c1,0xd0c2,0xd0ef,
                                0xd107,0xd123,0xd124,0xd14c};
  for(unsigned i=0;i<sizeof(object_hooks)/sizeof(object_hooks[0]);++i)
    if(!interp_bridge_add_pre_opcode_hook(object_hooks[i],object_boundary))return false;
  const unsigned contact_hooks[]={0xd752,0xd79a,0xd799,0xd7d4,0xd962,0xda14,
                                 0xda6e,0xda71,0xda97,0xda9a,0xdb78};
  for(unsigned i=0;i<sizeof(contact_hooks)/sizeof(contact_hooks[0]);++i)
    if(!interp_bridge_add_pre_opcode_hook(0x080000|contact_hooks[i],contact_boundary))return false;
  if(!interp_bridge_add_pre_opcode_hook(0xd49c,draw_boundary) ||
     !interp_bridge_add_pre_opcode_hook(0xd4a6,draw_boundary) ||
     !interp_bridge_add_pre_opcode_hook(0xd3f9,draw_boundary) ||
     !interp_bridge_add_pre_opcode_hook(0xd429,draw_boundary))return false;
  if(!interp_bridge_add_pre_opcode_hook(0xd88c,shot_queue))return false;
  const unsigned auxiliary_tails[]={0xd8aa,0xd8bf,0xd8d4,0xd8e9,0xd8fe,0xd913};
  for(unsigned i=0;i<6;++i)if(!interp_bridge_add_pre_opcode_hook(auxiliary_tails[i],auxiliary_queue_owner))return false;
  if(!interp_bridge_add_pre_opcode_hook(0xd42a,draw_boundary) ||
      !interp_bridge_add_pre_opcode_hook(0xd49b,draw_boundary))return false;
  const unsigned world_capture_hooks[]={0x00d42a,0x00d291,0x00d2aa,0x7e2073,0x00daff};
  for(unsigned i=0;i<sizeof(world_capture_hooks)/sizeof(world_capture_hooks[0]);++i)
    if(!interp_bridge_add_pre_opcode_hook(world_capture_hooks[i],view_capture_boundary))return false;
  if(!interp_bridge_add_pre_opcode_hook(0x08c243,dash_effect_owner) ||
      !interp_bridge_add_pre_opcode_hook(0xf712,dash_effect_owner) ||
      !interp_bridge_add_pre_opcode_hook(0xf716,dash_effect_owner))return false;
  if(!interp_bridge_add_pre_opcode_hook(0xd0a8,zero_projectile) ||
     !interp_bridge_add_pre_opcode_hook(0x08d7b1,zero_projectile) ||
     !interp_bridge_add_pre_opcode_hook(0x08dad7,zero_projectile))return false;
  /* Immediately after the actual eight-bit B5F6/B5F7 loads. Compiled
   * consumers use the same adapter in apply_coop_hooks.py. This includes
   * the shared892B launch helper and Chain's later owner-bound updates. */
  const unsigned muzzle_hooks[]={0x0188f2,0x0188fe,0x018930,0x01893c,0x018c0c,0x018c18,
                                0x0199c5,0x019a87,0x019b2f,0x019c07,0x019c13,0x01a832};
  for(unsigned i=0;i<sizeof(muzzle_hooks)/sizeof(muzzle_hooks[0]);++i)
    if(!interp_bridge_add_pre_opcode_hook(muzzle_hooks[i],zero_muzzle))return false;
  if(!X2ZeroCombatInstallBounds(g_snes->cart->rom,g_snes->cart->romImageSize,a))return false;
  memset(&controller,0,sizeof(controller));memset(&terrain,0,sizeof(terrain));
  memset(&objects,0,sizeof(objects));
  memset(&contact,0,sizeof(contact));
  memset(&draw,0,sizeof(draw));
  memset(&solid,0,sizeof(solid));memset(riders,0,sizeof(riders));memset(&owned_platform,0,sizeof(owned_platform));
  memset(&item,0,sizeof(item));
  memset(&captor,0,sizeof(captor));
  memset(&life,0,sizeof(life));
  memset(&view_spawn,0,sizeof(view_spawn));memset(&view_actor,0,sizeof(view_actor));memset(visible_views,0,sizeof(visible_views));
  memset(&world_queued,0,sizeof(world_queued));memset(&world_completed,0,sizeof(world_completed));memset(&world_visible,0,sizeof(world_visible));memset(effect_owner,0,sizeof(effect_owner));
  for(unsigned seat=0;seat<2;++seat)life.enrolled[seat]=s->players[seat].status!=X2_COOP_ABSENT;
  life.stage=g_ram[0x1fad];
  life.suspended=!(stage_player_ready() && (g_ram[X2_COOP_BODY+0x27]&127));
  memset(queued_orbs,0,sizeof(queued_orbs));memset(visible_orbs,0,sizeof(visible_orbs));
  memset(completed_orbs,0,sizeof(completed_orbs));memset(completed_orb_camera,0,sizeof(completed_orb_camera));
  memset(queued_orb_camera,0,sizeof(queued_orb_camera));memset(visible_orb_camera,0,sizeof(visible_orb_camera));
  animations=map;context=s;assets=a;
  for(unsigned seat=0;seat<2;++seat)reset_shot_art(seat,context->players[seat].body[0x33]);
  if(!select_player(s->anchor))abort();
  if(life.suspended && !X2ZeroGeometrySelect(&geometry,false))abort();
  if(!life.suspended && context->players[context->current].character==X2_COOP_ZERO &&
      !context->players[context->current].zero_animation.valid) {
    g_ram[X2_COOP_BODY+0x16]=0;memset(g_ram+X2_COOP_AUX,0,96);
    if(!X2ZeroAnimationStart(&animations,assets,g_ram[X2_COOP_BODY+0x6f],&context->players[context->current].zero_animation))
      X2ZeroAnimationStart(&animations,assets,0x49,&context->players[context->current].zero_animation);
    X2CoopContextCapture(context,g_ram);
  }
  X2CoopControllerSetRoutingEnabled(true);
  X2CoopRuntimeLatchFrame();
  return true;
}
void X2CoopRuntimeMachineReset(void) {
  X2CoopControllerSetRoutingEnabled(false);context=NULL;assets=NULL;has_hud=false;
  memset(&geometry,0,sizeof(geometry));memset(&controller,0,sizeof(controller));
  memset(&terrain,0,sizeof(terrain));memset(&objects,0,sizeof(objects));
  memset(&contact,0,sizeof(contact));memset(&draw,0,sizeof(draw));memset(&solid,0,sizeof(solid));memset(&item,0,sizeof(item));
  memset(riders,0,sizeof(riders));memset(&owned_platform,0,sizeof(owned_platform));
  memset(&life,0,sizeof(life));
  memset(&captor,0,sizeof(captor));
  X2CoopViewsReset();memset(&view_spawn,0,sizeof(view_spawn));memset(&view_actor,0,sizeof(view_actor));
  memset(&world_queued,0,sizeof(world_queued));memset(&world_completed,0,sizeof(world_completed));memset(&world_visible,0,sizeof(world_visible));memset(effect_owner,0,sizeof(effect_owner));
}
void X2CoopRuntimeHardwareReset(void) {
  if(context) {
    if(!X2ZeroGeometrySelect(&geometry,false))abort();
    X2ZeroCombatRemoveBounds(g_snes->cart->rom);
  }
  X2CoopRuntimeMachineReset();
}
bool X2CoopRuntimeDetach(void) {
  if(controller.pass || terrain.pass || objects.pass || contact.pass || draw.pass || solid.pass || item.active || captor.active || view_spawn.active || view_actor.active ||
      (context && context->current!=context->anchor))return false;
  X2CoopControllerSetRoutingEnabled(false);
  if(context && !X2ZeroGeometrySelect(&geometry,false))return false;
  if(context)X2ZeroCombatRemoveBounds(g_snes->cart->rom);
  if(context && g_ppu)PpuSetExtraObjects(g_ppu,NULL,0);
  context=NULL;assets=NULL;memset(&controller,0,sizeof(controller));
  return true;
}
static const uint8_t *sprite_rom(unsigned address,size_t bytes) {
  size_t offset=((address>>16)&127)*32768+(address&32767);
  if((address&65535)<32768 || offset>g_snes->cart->romImageSize ||
      bytes>g_snes->cart->romImageSize-offset)return NULL;
  return g_snes->cart->rom+offset;
}
static bool prepare_zero_pilot(const uint8_t *body) {
  /* Original X3 Zero has no authored vehicle pilot frames. Use its original
   * idle helmet/shoulders as X1 does. Select the highest head piece: a punch
   * can list an arm first, and Chaser poses can list the torso first. */
  unsigned group=body[0x16];bool chaser=group==0 && native_pilot_pose(body);
  if(group!=0x6a && group!=0x6b && !chaser)return false;
  const uint8_t *p=sprite_rom(0x0d8000+group*3,3);if(!p)return false;
  p=sprite_rom(word(p)|((unsigned)p[2]<<16),((body[0x17]&127)+1)*3);if(!p)return false;
  p+=(body[0x17]&127)*3;
  unsigned arrangement=word(p)|((unsigned)p[2]<<16);
  p=sprite_rom(arrangement,1);if(!p || !p[0] || p[0]>64)return false;
  unsigned count=p[0];p=sprite_rom(arrangement+1,count*4);if(!p)return false;
  const uint8_t *head=NULL;
  for(unsigned i=0;i<count;++i)if((p[i*4]&32) && (!head || (int8_t)p[i*4+2]<(int8_t)head[2]))head=p+i*4;
  /* Unarmored punch pose0A splits its head into adjacent 8px tiles0/1.
   * Treat that original pair as one head box, including mirrored placement. */
  if(!head && group==0x6a && (body[0x17]&127)==10) {
    const uint8_t *other=NULL;
    for(unsigned i=0;i<count;++i) {
      const uint8_t *q=p+i*4;
      if(!q[0] && !q[3])head=q;
      if(!q[0] && q[3]==1)other=q;
    }
    if(!head || !other || (int8_t)other[1]!=(int8_t)head[1]+8 || other[2]!=head[2])return false;
  }
  if(head) {
    p=head;
    bool flip=((body[0x11]^p[0])&64)!=0;
    int dx=(int8_t)p[1],dy=(int8_t)p[2];
    if(body[0x11]&64)dx=-dx-16;
    if(body[0x11]&128)dy=-dy-16;
    int x=(int)word(body+5)-(int)draw_camera[0]+dx;
    int y=(int)word(body+8)-(int)draw_camera[1]+dy;unsigned slot=127;
    if(zero_intro_arrival() && chaser) {
      /* This scripted owner still emits the native bike plus X's head.
       * Replace that head only during scanout, using the existing title
       * save/restore pattern for HUD OAM. Keep every other bike piece. */
      unsigned matches=0;
      for(unsigned o=0;o<128;++o) {
        unsigned xy=g_ppu->oam[o*2],a=g_ppu->oam[o*2+1],hi=g_ppu->highOam[o/4]>>(o%4*2);
        int ox=(int)((xy&255)|((hi&1)<<8));if(ox>=256+g_ppu->extraRightCur)ox-=512;
        int oy=(int)(xy>>8);
        if(!(hi&2) || (a&255)!=((p[3]+body[0x18])&255) ||
            ((a>>8)&63)!=(body[0x11]&63) || ((a>>14)&1)!=(unsigned)flip || abs(ox-x)>2 || abs(oy-y)>2)continue;
        slot=o;++matches;
      }
      if(matches!=1 || slot<16)return false;
      hidden_pilot=(int)slot;
      unsigned xy=g_ppu->oam[slot*2],hi=g_ppu->highOam[slot/4]>>(slot%4*2);
      x=(int)((xy&255)|((hi&1)<<8));if(x>=256+g_ppu->extraRightCur)x-=512;y=(int)(xy>>8);
    }
    if(!X2ZeroAssetsRenderPose(assets,0,flip,zero_pixels,128))return false;
    zero_object=(PpuExtraObject){
      .x=x+(flip?11:5)-64,.y=y,
      .width=128,.height=chaser?32:20,.stride=128,
      .priority=(body[0x11]>>4)&3,.oamSlot=(uint8_t)slot,.order=1,.pixels=zero_pixels+44*128};
    return true;
  }
  return false;
}
static bool prepare_zero_departure(void) {
  unsigned zero=visible.players[0].character==X2_COOP_ZERO?0:1;
  const X2CoopPlayer *p=&visible.players[zero];const uint8_t *body=p->body;
  unsigned pose=body[0x17]&127;
  /* X2's direct beam poses3E..42,3D,3C match original X3 Zero's
   * formation/flight keys (also used by X1's original swap rendering). */
  if(p->status!=X2_COOP_ALIVE || !body[0xe] || body[0x16] ||
      (pose && (pose<0x3c || pose>0x42)) ||
      !X2ZeroAssetsRenderPose(assets,pose,(body[0x11]&64)!=0,zero_pixels,128))return false;
  zero_object=(PpuExtraObject){
    .x=(int)word(body+5)-(int)draw_camera[0]-64,
    .y=(int)word(body+8)-(int)draw_camera[1]-72,
    .width=128,.height=128,.stride=128,.priority=(body[0x11]>>4)&3,
    .oamSlot=127,.order=1,.pixels=zero_pixels};
  return true;
}
static bool prepare_zero(void) {
  unsigned zero=visible.players[0].character==X2_COOP_ZERO?0:1;
  const X2CoopPlayer *p=&visible.players[zero];
  const uint8_t *body=p->body;
  if(p->transport.phase) {
    unsigned pose=transport_pose(&p->transport);
    if(pose==255 || !body[0xe] || !X2ZeroAssetsRenderPose(assets,pose,(body[0x11]&64)!=0,zero_pixels,128))return false;
    zero_object=(PpuExtraObject){.x=(int)word(body+5)-(int)draw_camera[0]-64,
      .y=(int)word(body+8)-(int)draw_camera[1]+p->transport.y-72,
      .width=128,.height=128,.stride=128,.priority=2,.oamSlot=127,.order=1,.pixels=zero_pixels};return true;
  }
  if(p->status==X2_COOP_ALIVE && (body[2]==0x2c || body[2]==0x5a) && body[0x0e] &&
      native_pilot_pose(body))return prepare_zero_pilot(body);
  bool dying=p->status==X2_COOP_FALLEN && body[2]==0x0c && body[3]<=2;
  /* Retail still advances its verified original6C pose keys after live
   * co-op animations suspend for a team wipe. */
  unsigned pose=dying && body[0x6f]==0x6c?(body[0x17]&127):
      X2ZeroCombatPose(&p->zero_combat,assets,p->zero_animation.pose);
  if((p->status!=X2_COOP_ALIVE && !dying) || !p->zero_animation.valid || !body[0x0e] ||
      !X2ZeroAssetsRenderPose(assets,pose,
                             (body[0x11]&64)!=0,zero_pixels,128)) {
    return false;
  }
  int blade=X2ZeroCombatBlade(&p->zero_combat),charge=X2ZeroCombatChargePose(&p->zero_combat);
  int flash=X2ZeroCombatFlash(&p->zero_combat);
  const uint8_t *source=X2ZeroAssetsPose(assets,pose);
  const uint8_t *saber=blade<0?NULL:X2ZeroAssetsPose(assets,(unsigned)blade);
  const uint8_t *particle=charge<0?NULL:X2ZeroAssetsChargePose(assets,(unsigned)charge);
  for(unsigned y=0;y<128;++y)for(unsigned x=0;x<128;++x) {
    unsigned at=y*128+((body[0x11]&64)?127-x:x),color=saber && saber[at]?saber[at]:source[at];
    if(color)zero_pixels[y*128+x]=(uint16_t)(0x8000|(flash>=0 && color>=16 && color<32?
        X2ZeroAssetsChargeColor(assets,(unsigned)flash,color-16):X2ZeroAssetsColor(assets,color)));
    if(particle && particle[at]) {
      unsigned palette=p->zero_combat.charge>=81 && p->zero_combat.charge<201?32:0;
      zero_pixels[y*128+x]=(uint16_t)(0x8000|X2ZeroAssetsColor(assets,palette+particle[at]));
    }
  }
  zero_object=(PpuExtraObject){
    .x=(int)word(body+5)-(int)draw_camera[0]-64,
    .y=(int)word(body+8)-(int)draw_camera[1]-72,
    .width=128,.height=128,.stride=128,
    .priority=(body[0x11]>>4)&3,.oamSlot=127,.order=1,.pixels=zero_pixels};
  return true;
}
void X2CoopRuntimeLatchFrame(void) {
  if(!context)return;
  visible=*context;X2CoopContextCapture(&visible,g_ram);
  /* A hardware boundary may interrupt the sole borrowed carry. Latch each
   * seat's own pool, as StateSave does, rather than the temporarily lent slot. */
  if(owned_platform.contact.pass>=2) {
    unsigned offset=owned_platform.contact.entry.d-X2_COOP_SHOTS;
    memcpy(visible.players[visible.current].shots+offset,owned_platform.displaced,64);
  }
  memcpy(visible_art,shot_art,sizeof(shot_art));
  visible_camera[0]=(uint16_t)word(g_ram+0x1e5d);visible_camera[1]=(uint16_t)word(g_ram+0x1e60);
  for(unsigned seat=0;seat<2;++seat) {
    X2CoopView v=X2CoopViewsForPlayer(g_ram,&visible,seat,life.scene || !running() || life.menu_owner);
    visible_views[seat][0]=(uint16_t)v.x;visible_views[seat][1]=(uint16_t)v.y;
  }
}
const X2CoopContext *X2CoopRuntimeVisibleContext(void){return context?&visible:NULL;}
const X2CoopWorldDrawList *X2CoopRuntimeVisibleWorld(void){return &world_visible;}
const X2ShotArt *X2CoopRuntimeVisibleShotArt(unsigned seat){return seat<2?&visible_art[seat][0]:NULL;}
bool X2CoopRuntimePresentationView(unsigned seat,int *x,int *y){
  if(!context || !running() || !X2CoopViewsIndependent() || life.scene || life.menu_owner || seat>1)return false;
  if(!X2CoopViewsState()->valid)return false;
  *x=visible_views[seat][0];*y=visible_views[seat][1];return true;
}
static size_t prepare_death_orbs(size_t count) {
  bool used[128]={0};uint16_t colors[256];memcpy(colors,g_ppu->cgram,sizeof(colors));
  /* A living X's selected weapon cannot recolor Zero's death. Start from
   * the original native buster ramp, retaining its neutral highlights. */
  if(running() && !X2NativePalette(g_snes->cart->rom,g_snes->cart->romImageSize,0x100,0,colors))abort();
  /* Full-team death owns native CGRAM fades, including its white flash.
   * Tint that live ramp; a fixed buster palette would outlive the flash. */
  for(unsigned i=0;i<DEATH_ORBS;++i) {
    const uint8_t *b=visible_orbs[i];
    if(!b[0] || b[10]!=14 || !(b[0xe]&128) || b[0x16]!=0x1d)continue;
    const uint8_t *p=sprite_rom(0x0d8000+b[0x16]*3,3);if(!p)continue;
    p=sprite_rom(word(p)|((unsigned)p[2]<<16),((b[0x17]&127)+1)*3);if(!p)continue;
    p+=(b[0x17]&127)*3;p=sprite_rom(word(p)|((unsigned)p[2]<<16),5);
    if(!p || p[0]!=1)continue; /* Original death circles are single pieces. */
    unsigned flags=p[1],side=flags&32?16:8,attributes=(flags&0xdf)|(b[0x11]&63);
    int dx=(int8_t)p[2],dy=(int8_t)p[3];unsigned tile=(p[4]+b[0x18])&255;
    if(b[0x11]&64) {dx=-dx-(int)side;attributes^=64;}
    if(b[0x11]&128) {dy=-dy-(int)side;attributes^=128;}
    int x=(int)word(b+5)-(int)visible_orb_camera[0]+dx,y=(int)word(b+8)-(int)visible_orb_camera[1]+dy;
    unsigned attr=tile|(attributes<<8),slot=128;
    /* The native effect loop visits1818..1D18 in allocation order. Reserve
     * X's slots too, retaining native ties when two circles overlap. */
    for(unsigned o=0;o<128;++o)if(!used[o] && g_ppu->oam[o*2+1]==attr) {
      unsigned xy=g_ppu->oam[o*2],hi=g_ppu->highOam[o/4]>>(o%4*2);
      if(((xy&255)|((hi&1)<<8))==((unsigned)x&511) && (xy>>8)==((unsigned)y&255) &&
          ((hi&2)!=0)==((flags&32)!=0)) {slot=o;used[o]=true;break;}
    }
    unsigned first=PPU_objPriority(g_ppu)?(g_ppu->oamaddl&0xfe)>>1:0;
    if(slot==128 || slot==first || b[2]!=0x5a)continue;
    uint16_t *pixels=orb_pixels[i];memset(pixels,0,sizeof(orb_pixels[i]));
    for(unsigned row=0;row<side;++row)for(unsigned col=0;col<side;++col) {
      unsigned tx=attributes&64?side-1-col:col,ty=attributes&128?side-1-row:row;
      unsigned base=attributes&1?PPU_objTileAdr2(g_ppu):PPU_objTileAdr1(g_ppu);
      unsigned at=(base+((tile+ty/8*16+tx/8)&255)*16+(ty&7))&32767;
      unsigned lo=g_ppu->vram[at],hi=g_ppu->vram[(at+8)&32767],shift=7-(tx&7);
      unsigned index=((lo>>shift)&1)|(((lo>>(shift+8))&1)<<1)|(((hi>>shift)&1)<<2)|(((hi>>(shift+8))&1)<<3);
      if(!index)continue;
      unsigned color=colors[144+index],red=color&31,green=(color>>5)&31,blue=(color>>10)&31;
      if(blue>red && blue>green)color=blue|((red<green?red:green)<<5)|(red<<10);
      pixels[row*16+col]=(uint16_t)(32768|color);
    }
    /* Insert immediately before its native entry, after every member of
     * the preceding slot. Keep native OAM and its sprite/sliver budget. X2
     * reserves the first16 entries for HUD, ahead of these native effects. */
    frame_objects[count++]=(PpuExtraObject){.x=x,.y=y,.width=(uint16_t)side,.height=(uint16_t)side,.stride=16,
        .priority=(attributes>>4)&3,.oamSlot=(uint8_t)((slot+127)&127),.order=UINT32_MAX,.pixels=pixels};
  }
  return count;
}
static size_t prepare_hud(size_t count) {
  if(X2CoopHudPresent(g_ppu)) {
    const uint8_t *rom=g_snes->cart->rom;size_t size=g_snes->cart->romImageSize;
    X2CoopHudRenderLayout(g_ppu,&visible,assets,rom,size,g_ram[0x1fd1],-1,compact_hud,hud_pixels);
    unsigned width=compact_hud?32:64,height=compact_hud?196:96;
    frame_objects[count++]=(PpuExtraObject){.x=8-g_ppu->extraLeftCur,.y=0,.width=(uint16_t)width,.height=(uint16_t)height,.stride=(uint16_t)width,
        .priority=3,.oamSlot=0,.order=1,.pixels=hud_pixels};has_hud=true;
    for(unsigned seat=0;seat<2;++seat) {
      X2CoopHudRenderLayout(g_ppu,&visible,assets,rom,size,g_ram[0x1fd1],(int)seat,false,local_hud_pixels[seat]);
      local_hud[seat]=(PpuExtraObject){.x=8-g_ppu->extraLeftCur,.y=0,.width=32,.height=96,.stride=32,
          .priority=3,.oamSlot=0,.order=1,.pixels=local_hud_pixels[seat]};
    }
  }
  return count;
}
void X2CoopRuntimePrepareFrame(void) {
  hidden_pilot=-1;
  if(!context || !g_ppu)return;
  draw_camera[0]=visible_camera[0];draw_camera[1]=visible_camera[1];
  int seat=X2Display_PresentationSeat(),vx,vy;bool independent_camera=false;
  if(seat>=0 && seat<2 && X2CoopRuntimePresentationView((unsigned)seat,&vx,&vy)) {
    draw_camera[0]=(uint16_t)vx;draw_camera[1]=(uint16_t)vy;independent_camera=true;
  }
  has_hud=false;
  if(!running() || life.menu_owner) {
    bool departure=!life.menu_owner && zero_stage_departure() && prepare_zero_departure();
    bool death=!life.menu_owner && life.wipe && g_ram[0xd1]==4 && g_ram[0xd2]==6 && prepare_zero();
    bool intro=!life.menu_owner && zero_intro_arrival() && prepare_zero();
    size_t count=0;if(departure || death || intro)frame_objects[count++]=zero_object;
    if(!life.menu_owner)count=prepare_death_orbs(count);
    /* The introduction suspends local control while the configured party
     * remains active. Retain its four columns and character badges. */
    if(!life.menu_owner && life.suspended && !life.wipe && g_ram[0x1fad]==0 &&
        g_ram[0xd1]==4 && g_ram[0xd2]==4)count=prepare_hud(count);
    PpuSetExtraObjects(g_ppu,frame_objects,count);return;
  }
  size_t count=0;
  if(prepare_zero())frame_objects[count++]=zero_object;
  unsigned x=visible.players[0].character==X2_COOP_X?0:1;
  const X2CoopPlayer *xp=&visible.players[x];
  if(xp->transport.phase && transport_pose(&xp->transport)!=255 && xp->body[0xe]) {
    uint8_t b[X2_COOP_BODY_BYTES];transport_body(b,xp);
    uint16_t colors[256]={0};X2ShotImage image;
    if(!X2NativePalette(g_snes->cart->rom,g_snes->cart->romImageSize,0x100,0,colors) ||
        !transport_render(&visible_art[x][0],b,colors,&image))abort();
    transport_object=(PpuExtraObject){.x=(int)word(b+5)-(int)draw_camera[0]+image.x,
      .y=(int)word(b+8)-(int)draw_camera[1]+xp->transport.y+image.y,
      .width=(uint16_t)image.width,.height=(uint16_t)image.height,.stride=256,
      .priority=2,.oamSlot=126,.order=1,.pixels=transport_pixels+(image.y+128)*256+image.x+128};
    frame_objects[count++]=transport_object;
  }
  count=prepare_death_orbs(count);
  unsigned private_count=0;
  for(unsigned seat=0;seat<2;++seat)if(visible.players[seat].status==X2_COOP_ALIVE) {
    uint16_t colors[256];memcpy(colors,g_ppu->cgram,sizeof(colors));
    unsigned weapon=visible.players[seat].body[0x33];if(weapon>16 || (weapon&1))weapon=0;
    if(!X2NativePalette(g_snes->cart->rom,g_snes->cart->romImageSize,0x40+weapon,48,colors))abort();
    for(unsigned i=0;i<world_visible.count;++i) {
      const X2CoopWorldDraw *entry=&world_visible.actors[i];const uint8_t *b=entry->body;
      /* Admission already happened in the real native pointer queue. D42A
       * itself does not re-test live/visibility, even on a retirement frame. */
      if(entry->owner!=seat+1 || !X2CoopRuntimePrivateDraw(entry))continue;
      X2ShotImage image;
      if(!X2ShotArtRender(&visible_art[seat][0],g_snes->cart->rom,g_snes->cart->romImageSize,b,
          colors,shot_pixels[private_count],&image) || !image.width || !image.height)continue;
      const uint16_t *camera=independent_camera?draw_camera:visible_orb_camera;
      frame_objects[count++]=(PpuExtraObject){
        .x=(int)word(b+5)-(int)camera[0]+image.x,
        .y=(int)word(b+8)-(int)camera[1]+image.y,
        .width=(uint16_t)image.width,.height=(uint16_t)image.height,.stride=256,
        /* All creators share one compositor slot: native submission index
         * remains ahead of the creator bit when the PPU compares order. */
        .priority=(b[0x11]>>4)&3,.oamSlot=108,.order=((i+1)<<1)|seat,
        .pixels=shot_pixels[private_count]+(image.y+128)*256+image.x+128};
      ++private_count;
    }
  }
  count=prepare_hud(count);
  PpuSetExtraObjects(g_ppu,frame_objects,count);
}
bool X2CoopRuntimeHasHud(void) {return context && has_hud;}
void X2CoopRuntimeSetCompactHud(bool compact) {compact_hud=compact;}
const PpuExtraObject *X2CoopRuntimeLocalHud(unsigned seat) {
  return context && has_hud && seat<2 && visible.players[seat].status!=X2_COOP_ABSENT?&local_hud[seat]:NULL;
}
int X2CoopRuntimeHiddenPilot(void) {return context?hidden_pilot:-1;}
bool X2CoopRuntimeRenderPalette(uint16_t colors[256]) {
  if(!running() || life.menu_owner)return false;
  unsigned x=visible.players[0].character==X2_COOP_X?0:1;
  unsigned weapon=visible.players[x].body[0x33];if(weapon>16 || (weapon&1))weapon=0;
  if(!X2NativePalette(g_snes->cart->rom,g_snes->cart->romImageSize,0x100+weapon,0,colors))abort();
  const uint8_t *b=visible.players[x].body;
  if(b[0x5b] && b[0x82]<32) {
    unsigned index=word(g_snes->cart->rom+0x32f88+(b[0x82]^2));
    if(index && !X2NativePalette(g_snes->cart->rom,g_snes->cart->romImageSize,index,16,colors))abort();
  }
  return true;
}
/* Canonical current-build state: no pointers, padding, ROM paths, rendered
 * pixels or inferred native call frames. Every suspended pass is explicit. */
size_t X2CoopRuntimeStateSize(void) {return X2CoopContextSize()*2+CORE_STATE_BYTES+sizeof(shot_art)*2+sizeof(queued_orbs)+sizeof(completed_orbs)+sizeof(visible_orbs)+18+OWNED_PLATFORM_BYTES;}
static void put16(uint8_t **out,unsigned v) {uint8_t *p=*out;p[0]=(uint8_t)v;p[1]=(uint8_t)(v>>8);*out+=2;}
static unsigned get16(const uint8_t **in) {unsigned v=word(*in);*in+=2;return v;}
static void putregs(uint8_t **p,const X2CoopRegisters *r) {
  put16(p,r->a);put16(p,r->x);put16(p,r->y);put16(p,r->s);put16(p,r->d);
  *(*p)++=r->db;*(*p)++=r->p;
}
static X2CoopRegisters getregs(const uint8_t **p) {
  X2CoopRegisters r;
  r.a=(uint16_t)get16(p);r.x=(uint16_t)get16(p);r.y=(uint16_t)get16(p);
  r.s=(uint16_t)get16(p);r.d=(uint16_t)get16(p);r.db=*(*p)++;r.p=*(*p)++;return r;
}
size_t X2CoopRuntimeStateSave(void *data,size_t capacity) {
  size_t size=X2CoopRuntimeStateSize();if(!data || capacity<size)return 0;
  uint8_t *p=data;memset(p,0,size);memcpy(p,"X2RS",4);p[4]=23;p[5]=context!=NULL;p+=8;
  if(!context)return size;
  X2CoopContext copy=*context;X2CoopContextCapture(&copy,g_ram);
  if(owned_platform.contact.pass>=2) {
    unsigned offset=owned_platform.contact.entry.d-X2_COOP_SHOTS;
    memcpy(copy.players[copy.current].shots+offset,owned_platform.displaced,64);
  }
  if(!X2CoopContextSave(&copy,p,X2CoopContextSize()))return 0;
  p+=X2CoopContextSize();
  putregs(&p,&controller.entry);putregs(&p,&controller.result);
  *p++=controller.pass;*p++=controller.fire_command;
  const NativePass *passes[]={&terrain,&objects,&contact,&draw,&solid};
  for(unsigned i=0;i<5;++i) {
    putregs(&p,&passes[i]->entry);putregs(&p,&passes[i]->result);
    put16(&p,passes[i]->pc);*p++=passes[i]->pass;
  }
  for(unsigned i=0;i<2;++i) {*p++=life.enrolled[i];*p++=life.hold[i];*p++=life.armed[i];}
  *p++=life.wipe;*p++=life.suspended;*p++=life.stage;
  *p++=life.menu_owner;*p++=life.menu_anchor;
  *p++=life.scene;
  putregs(&p,&item.contact.entry);putregs(&p,&item.contact.result);put16(&p,item.contact.pc);*p++=item.contact.pass;
  put16(&p,item.slot);put16(&p,item.s);*p++=item.active;memcpy(p,item.owner,16);p+=16;
  memcpy(p,riders,sizeof(riders));p+=sizeof(riders);
  *p++=life.deaths;*p++=life.wipe_lives;memcpy(p,life.death_flags,7);p+=7;
  put16(&p,captor.slot);put16(&p,captor.s);*p++=captor.active;*p++=captor.anchor;
  X2CoopViewsSave(p);p+=X2_COOP_VIEW_STATE_BYTES;
  *p++=view_spawn.active;*p++=view_spawn.count;*p++=view_spawn.cursor;memcpy(p,view_spawn.columns,64);p+=64;
  put16(&p,view_actor.slot);put16(&p,view_actor.s);*p++=view_actor.active;*p++=view_actor.anchor;
  for(unsigned seat=0;seat<2;++seat)for(unsigned axis=0;axis<2;++axis)put16(&p,visible_views[seat][axis]);
  memcpy(p,effect_owner,40);p+=40;
  const X2CoopWorldDrawList *worlds[]={&world_queued,&world_completed,&world_visible};
  for(unsigned i=0;i<3;++i){*p++=worlds[i]->count;memcpy(p,worlds[i]->actors,128*35);p+=128*35;}
  memcpy(p,shot_art,sizeof(shot_art));p+=sizeof(shot_art);
  memcpy(p,completed_orbs,sizeof(completed_orbs));p+=sizeof(completed_orbs);
  put16(&p,completed_orb_camera[0]);put16(&p,completed_orb_camera[1]);
  memcpy(p,queued_orbs,sizeof(queued_orbs));p+=sizeof(queued_orbs);
  put16(&p,queued_orb_camera[0]);put16(&p,queued_orb_camera[1]);
  put16(&p,visible_orb_camera[0]);put16(&p,visible_orb_camera[1]);
  memcpy(p,visible_orbs,sizeof(visible_orbs));p+=sizeof(visible_orbs);
  if(!X2CoopContextSave(&visible,p,X2CoopContextSize()))return 0;
  p+=X2CoopContextSize();memcpy(p,visible_art,sizeof(visible_art));p+=sizeof(visible_art);
  put16(&p,visible_camera[0]);put16(&p,visible_camera[1]);
  putregs(&p,&owned_platform.contact.entry);putregs(&p,&owned_platform.contact.result);
  put16(&p,owned_platform.contact.pc);*p++=owned_platform.contact.pass;*p++=owned_platform.owner;
  memcpy(p,owned_platform.displaced,64);p+=64;memcpy(p,owned_platform.riders,18);p+=18;
  *p++=cached_weapon[0];*p++=cached_weapon[1];
  return size;
}
static bool decode(const void *data,size_t size,X2CoopContext *s,
                   X2CoopController *c,NativePass *t,NativePass *o,NativePass *hit,NativePass *sprite,NativePass *platform,Lifecycle *l,uint8_t ride[LARGE_ACTORS],OwnedPlatform *owned) {
  if(!data || size!=X2CoopRuntimeStateSize())return false;
  const uint8_t *p=data;
  if(memcmp(p,"X2RS",4) || p[4]!=23 || p[5]>1 || p[6] || p[7] ||
      (p[5]!=0)!=(context!=NULL))return false;
  if(!p[5]) {
    for(size_t i=8;i<size;++i)if(p[i])return false;
    return true;
  }
  const uint8_t *q=(const uint8_t*)data+size-2-OWNED_PLATFORM_BYTES;
  owned->contact.entry=getregs(&q);owned->contact.result=getregs(&q);
  owned->contact.pc=(uint16_t)get16(&q);owned->contact.pass=*q++;owned->owner=*q++;
  memcpy(owned->displaced,q,64);q+=64;memcpy(owned->riders,q,18);
  const uint8_t *weapons=(const uint8_t*)data+size-2;
  if(weapons[0]>16 || weapons[1]>16 || ((weapons[0]|weapons[1])&1))return false;
  p+=8;if(!assets || !X2CoopContextLoad(s,p,X2CoopContextSize()) ||
      s->players[0].character!=context->players[0].character)return false;
  p+=X2CoopContextSize();c->entry=getregs(&p);c->result=getregs(&p);
  c->pass=*p++;c->fire_command=*p++;
  NativePass *passes[]={t,o,hit,sprite,platform};
  for(unsigned i=0;i<5;++i) {
    passes[i]->entry=getregs(&p);passes[i]->result=getregs(&p);
    passes[i]->pc=(uint16_t)get16(&p);passes[i]->pass=*p++;
  }
  for(unsigned i=0;i<2;++i) {
    l->enrolled[i]=*p++;l->hold[i]=*p++;l->armed[i]=*p++;
    if(l->enrolled[i]>ENROLL_RETRY || l->hold[i]>90 || l->armed[i]>1 ||
        (l->enrolled[i]==ENROLL_RETRY && (!i || s->players[i].status!=X2_COOP_ABSENT)))return false;
  }
  l->wipe=*p++;l->suspended=*p++;l->stage=*p++;
  l->menu_owner=*p++;l->menu_anchor=*p++;
  l->scene=*p++;
  if(l->scene && l->scene!=1 && l->scene!=2 && l->scene!=65 && l->scene!=66 &&
      l->scene!=129 && l->scene!=130 && l->scene!=193 && l->scene!=194 &&
      l->scene!=33 && l->scene!=34 && l->scene!=161 && l->scene!=162 &&
      l->scene!=17 && l->scene!=18 && l->scene!=145 && l->scene!=146)return false;
  if((l->scene&64) && l->stage!=5)return false;
  if((l->scene&32) && ((l->stage!=1 && l->stage!=6 && l->stage!=7 && l->stage!=8 && l->stage!=11) ||
      s->players[s->anchor].character!=X2_COOP_X))return false;
  if(l->scene && (l->menu_owner || l->wipe || l->suspended ||
      s->anchor!=(l->scene&3)-1 || s->players[s->anchor].status!=X2_COOP_ALIVE ||
      (!(l->scene&16) && s->players[s->anchor^1].status!=X2_COOP_ALIVE)))return false;
  if(l->scene&16) {
    const X2CoopPlayer *p=&s->players[s->anchor^1];
    if(!((p->status==X2_COOP_ABSENT && (p->transport.phase==1 || p->transport.phase==2)) ||
         (p->status==X2_COOP_ALIVE && (p->transport.phase==4 || p->transport.phase==5))))return false;
  }
  for(unsigned seat=0;seat<2;++seat)
    if((s->players[seat].transport.phase!=0)!=(l->scene!=0 && seat!=s->anchor))return false;
  if(l->menu_owner>2 || l->menu_anchor>1 || (!l->menu_owner && l->menu_anchor) ||
      (l->menu_owner && (s->anchor!=l->menu_owner-1 || l->wipe || l->suspended)))return false;
  NativePass pickup;pickup.entry=getregs(&p);pickup.result=getregs(&p);pickup.pc=(uint16_t)get16(&p);pickup.pass=*p++;
  unsigned slot=get16(&p),item_s=get16(&p),active=*p++;(void)item_s;
  const uint8_t *owners=p;p+=16;
  bool small_platform=pickup.pc==0xcc7f || pickup.pc==0xcd2e;
  if(active>1 || pickup.pass>(small_platform?3:2) ||
      (pickup.pc && pickup.pc!=0xd822 && pickup.pc!=0xdfc8 && !small_platform) ||
      (!pickup.pass && pickup.pc) || (pickup.pass && !active) || (active && !pickup_slot(slot)))return false;
  if(pickup.pass && (pickup.entry.d!=slot || (!pickup.pc && pickup.entry.x!=X2_COOP_BODY)))return false;
  for(unsigned i=0;i<16;++i)if(owners[i]>2 && (owners[i]<128 || owners[i]>131))return false;
  if(small_platform && (!(owners[(slot-0x1518)/48]&128) ||
      (pickup.pc==0xcc7f && pickup.pass==3)))return false;
  if(small_platform && pickup.pc==0xcd2e) {
    unsigned mask=owners[(slot-0x1518)/48]&3;
    unsigned rider=pickup.pass>=2?s->anchor^1:s->anchor;
    if(!(mask&(1u<<rider)) || (pickup.pass==2 && !(mask&(1u<<s->anchor))) ||
        (pickup.pass==3 && (mask&(1u<<s->anchor))))return false;
  }
  if(active && (owners[(slot-0x1518)/48]&128) && pickup.pass && !small_platform)return false;
  memcpy(ride,p,LARGE_ACTORS);p+=LARGE_ACTORS;
  l->deaths=*p++;l->wipe_lives=*p++;memcpy(l->death_flags,p,7);p+=7;
  CaptorPass borrowed;
  borrowed.slot=(uint16_t)get16(&p);borrowed.s=(uint16_t)get16(&p);
  borrowed.active=*p++;borrowed.anchor=*p++;
  if(borrowed.active>1 || borrowed.anchor>1)return false;
  if(borrowed.active) {
    if(borrowed.slot<0xd18 || borrowed.slot>=0x10d8 || (borrowed.slot-0xd18)%64 ||
        borrowed.anchor==s->anchor || l->scene || l->menu_owner || l->wipe || l->suspended ||
        s->players[borrowed.anchor].status!=X2_COOP_ALIVE)return false;
  } else if(borrowed.slot || borrowed.s || borrowed.anchor)return false;
  if(!X2CoopViewsLoad(p,X2_COOP_VIEW_STATE_BYTES,false))return false;p+=X2_COOP_VIEW_STATE_BYTES;
  unsigned spawn_active=*p++,spawn_count=*p++,spawn_cursor=*p++;
  if(spawn_active>1 || spawn_count>64 || spawn_cursor>spawn_count || (spawn_active && !spawn_count))return false;
  for(unsigned i=1;i<spawn_count;++i)if(p[i]<=p[i-1])return false;p+=64;
  unsigned actor_slot=get16(&p),actor_s=get16(&p),actor_active=*p++,actor_anchor=*p++;(void)actor_s;
  if(actor_active>1 || actor_anchor>1 || (actor_active && (spawn_active || actor_slot<0xd18 || actor_slot>=0x1518 || (actor_slot>=0x10d8 && actor_slot<0x1318) || ((actor_slot-0xd18)%64) || actor_anchor==s->anchor)))return false;
  for(unsigned i=0;i<4;++i)if(get16(&p)>8192)return false;
  for(unsigned i=0;i<40;++i)if(p[i]>2)return false;p+=40;
  for(unsigned i=0;i<3;++i){unsigned count=*p++;if(count>128)return false;for(unsigned j=0;j<count;++j)if(word(p+j*35)>0x1fe0 || p[j*35+34]>2)return false;p+=128*35;}
  if(l->deaths>3 || (!l->wipe && l->wipe_lives) || (l->deaths&(1u<<s->anchor)))return false;
  for(unsigned seat=0;seat<2;++seat)if((l->deaths&(1u<<seat)) && s->players[seat].status!=X2_COOP_FALLEN)return false;
  for(unsigned i=0;i<LARGE_ACTORS;++i)if(ride[i] && (ride[i]&252)!=128)return false;
  X2CoopContext picture;
  if(!X2CoopContextLoad(&picture,p+sizeof(shot_art)+sizeof(completed_orbs)+4+sizeof(queued_orbs)+8+sizeof(visible_orbs),X2CoopContextSize()))return false;
  if(picture.players[0].character!=s->players[0].character)return false;
  if(l->wipe>1 || l->suspended>1 || l->stage>12)return false;
  if(c->pass>3 || t->pass>2 || o->pass>2 || hit->pass>5 || sprite->pass>2 || platform->pass>3 || t->pc ||
      (c->pass!=0)+(t->pass!=0)+(o->pass!=0)+(hit->pass!=0)+(sprite->pass!=0)+(platform->pass!=0)+active>1)return false;
  NativePass *owned_pass=&owned->contact;
  if(owned_pass->pass>3 || owned->owner>1 ||
      (owned_pass->pass && (!o->pass || (o->pc!=0xd0a0 && o->pc!=0xd0c2) ||
       (owned_pass->pc!=0xcc7f && owned_pass->pc!=0xcd2e && owned_pass->pc!=0x8f77) || !shot_address(owned_pass->entry.d) ||
       (owned_pass->pc!=0xcd2e && owned_pass->pass==3) ||
       owned->owner!=(o->pass==1?s->anchor:s->anchor^1))))return false;
  for(unsigned seat=0;seat<2;++seat)for(unsigned i=0;i<9;++i)
    if(owned->riders[seat][i] && (owned->riders[seat][i]&252)!=128)return false;
  if(owned_pass->pass) {
    unsigned index=(owned_pass->entry.d-X2_COOP_SHOTS)/64;
    unsigned mask=owned->riders[owned->owner][index];
    const uint8_t *actor=s->players[owned->owner].shots+index*64;
    if(!(mask&128) || !owned_platform_actor(actor) || s->players[owned->owner].status!=X2_COOP_ALIVE)return false;
    unsigned rider=owned_pass->pass>=2?owned->owner^1:owned->owner;
    if(owned_pass->pc==0x8f77 && (!owned_platform_refuses(s->players[owned->owner].body) ||
        (mask&(1u<<owned->owner)) || l->scene))return false;
    if(owned_pass->pc==0xcd2e && (!(mask&(1u<<rider)) ||
        (owned_pass->pass==2 && !(mask&(1u<<owned->owner))) ||
        (owned_pass->pass==3 && (mask&(1u<<owned->owner)))))return false;
    if(owned_pass->pass>=2 && memcmp(owned->displaced,s->players[rider].shots+index*64,64))return false;
  } else if(owned_pass->pc || owned->owner)return false;
  if(owned_pass->pass<2)for(unsigned i=0;i<64;++i)if(owned->displaced[i])return false;
  unsigned pass=c->pass?c->pass:t->pass?t->pass:o->pass?o->pass:hit->pass?hit->pass:sprite->pass?sprite->pass:platform->pass;
  unsigned current=sprite->pass?sprite->pass-1:(pass==2 || c->pass==3?s->anchor^1:s->anchor);
  if(platform->pass)current=platform->pass>=2?s->anchor^1:s->anchor;
  if(owned_pass->pass)current=owned->owner^(owned_pass->pass>=2);
  if(hit->pass>=4)current=(hit->pass&1)?s->anchor^1:s->anchor;
  if(hit->pass==3)current=s->players[0].character==X2_COOP_X?0:1;
  if(active) {
    unsigned owner=owners[(slot-0x1518)/48];
    if(owner&128)current=pickup.pass>=2?s->anchor^1:s->anchor;
    else current=owner?owner-1:pickup.pass==2?s->anchor^1:s->anchor;
  }
  bool corpse_control=c->pass==3 && (l->deaths&(1u<<current)) && s->players[current].status==X2_COOP_FALLEN;
  bool wipe_control=l->wipe && c->pass && s->players[current].status==X2_COOP_FALLEN && (l->deaths&(1u<<(s->anchor^1)));
  bool corpse_draw=sprite->pass && sprite->pc==0xd49c && s->players[current].character==X2_COOP_X &&
      s->players[current].status==X2_COOP_FALLEN && s->players[current].body[2]==0x0c && s->players[current].body[0xe];
  if(c->pass==3 && !corpse_control)return false;
  if(s->current!=current || (!l->wipe && !l->suspended && s->players[current].status!=X2_COOP_ALIVE && !corpse_control && !corpse_draw))return false;
  if((l->menu_owner || ((l->wipe || l->suspended) && !wipe_control && !corpse_draw)) && (pass || active))return false;
  if(l->wipe && (s->players[0].status==X2_COOP_ALIVE || s->players[1].status==X2_COOP_ALIVE))return false;
  if(c->pass && c->entry.d!=X2_COOP_BODY)return false;
  if(t->pass && t->entry.d!=X2_COOP_BODY)return false;
  if(o->pass && o->pc!=0xcf80 && o->pc!=0xd0a0 && o->pc!=0xd0c2 &&
      o->pc!=0xd107 && o->pc!=0xd124 && o->pc!=0xf712)return false;
  if(o->pass && o->pc==0xf712 && !effect_address(o->entry.d))return false;
  if(hit->pass && hit->pc!=0xd752 && hit->pc!=0xd79a && !(hit->pass==3 && hit->pc==0x930b) &&
      !(hit->pass>=4 && hit->pc==0x990e))return false;
  if(hit->pass>=4 && (hit->entry.d || hit->pc!=0x990e))return false;
  if(hit->pass==3 && (hit->pc==0xd79a || hit->entry.d<0xd18 || hit->entry.d>=0x10d8 ||
      (hit->entry.d-0xd18)%64 || s->players[current].character!=X2_COOP_X))return false;
  if(sprite->pass && !(((sprite->pc==0xd49c || sprite->pc==0xd3f9) && s->players[current].character==X2_COOP_X) ||
      (sprite->pc==0xd42a && auxiliary_address((sprite->entry.d+sprite->entry.x)&65535)) ||
      (sprite->pc==0xd4a6 && current==s->anchor && (l->scene || s->players[current^1].status!=X2_COOP_ALIVE))))return false;
  if(platform->pass) {
    if(platform->pc==0xc8c3 || platform->pc==0x93b5) {
      if(solid_slot(platform->entry.d)<0 || platform->pass>2 ||
          (platform->entry.p&0x30)!=0x30)return false;
    } else if(platform->pc==0x8156 || platform->pc==0xa108) {
      if(platform->entry.d!=0xcc8 || platform->pass>2)return false;
    } else if(platform->pc==0x87af) {
      if(solid_slot(platform->entry.d)<0 || platform->pass>2 || (platform->entry.p&0x30)!=0x30)return false;
    } else if(platform->pc==0xd298) {
      if(!effect_address(platform->entry.d) || platform->pass>2)return false;
    } else {
      int index=solid_slot(platform->entry.d);
      if(index<0 || !(ride[index]&128) || (platform->pc!=0xcc7f && platform->pc!=0xcd2e) ||
          (platform->pc==0xcc7f && platform->pass==3))return false;
      if(platform->pc==0xcd2e && (!(ride[index]&(1u<<current)) ||
          (platform->pass==2 && !(ride[index]&(1u<<s->anchor))) ||
          (platform->pass==3 && (ride[index]&(1u<<s->anchor)))))return false;
    }
  }
  return true;
}
bool X2CoopRuntimeStateValid(const void *data,size_t size) {
  X2CoopContext s;X2CoopController c;NativePass t,o,h,d,p;Lifecycle l;uint8_t ride[LARGE_ACTORS];OwnedPlatform owned;
  return decode(data,size,&s,&c,&t,&o,&h,&d,&p,&l,ride,&owned);
}
bool X2CoopRuntimeStateLoad(const void *data,size_t size) {
  X2CoopContext s;X2CoopController c;NativePass t,o,h,d,pf;Lifecycle l;uint8_t ride[LARGE_ACTORS];OwnedPlatform owned;
  if(!decode(data,size,&s,&c,&t,&o,&h,&d,&pf,&l,ride,&owned))return false;
  if(context) {*context=s;controller=c;terrain=t;objects=o;contact=h;draw=d;solid=pf;life=l;owned_platform=owned;memcpy(riders,ride,sizeof(riders));}
  if(context) {
    const uint8_t *borrow=(const uint8_t*)data+X2CoopContextSize()+CORE_STATE_BYTES-VIEW_EXTRA_BYTES-6;
    captor.slot=(uint16_t)get16(&borrow);captor.s=(uint16_t)get16(&borrow);
    captor.active=*borrow++;captor.anchor=*borrow++;
    const uint8_t *i=(const uint8_t*)data+X2CoopContextSize()+CORE_ITEM_OFFSET;
    item.contact.entry=getregs(&i);item.contact.result=getregs(&i);item.contact.pc=(uint16_t)get16(&i);item.contact.pass=*i++;
    item.slot=(uint16_t)get16(&i);item.s=(uint16_t)get16(&i);item.active=*i++;memcpy(item.owner,i,16);
    const uint8_t *v=(const uint8_t*)data+X2CoopContextSize()+CORE_STATE_BYTES-VIEW_EXTRA_BYTES;
    if(!X2CoopViewsLoad(v,X2_COOP_VIEW_STATE_BYTES,true))abort();v+=X2_COOP_VIEW_STATE_BYTES;
    view_spawn.active=*v++;view_spawn.count=*v++;view_spawn.cursor=*v++;memcpy(view_spawn.columns,v,64);v+=64;
    view_actor.slot=(uint16_t)get16(&v);view_actor.s=(uint16_t)get16(&v);view_actor.active=*v++;view_actor.anchor=*v++;
    for(unsigned seat=0;seat<2;++seat)for(unsigned axis=0;axis<2;++axis)visible_views[seat][axis]=(uint16_t)get16(&v);
    memcpy(effect_owner,v,40);v+=40;
    X2CoopWorldDrawList *worlds[]={&world_queued,&world_completed,&world_visible};
    for(unsigned i=0;i<3;++i){worlds[i]->count=*v++;memcpy(worlds[i]->actors,v,128*35);v+=128*35;}
    const uint8_t *p=(const uint8_t*)data+X2CoopContextSize()+CORE_STATE_BYTES;
    memcpy(shot_art,p,sizeof(shot_art));p+=sizeof(shot_art);
    memcpy(completed_orbs,p,sizeof(completed_orbs));p+=sizeof(completed_orbs);
    completed_orb_camera[0]=(uint16_t)get16(&p);completed_orb_camera[1]=(uint16_t)get16(&p);
    memcpy(queued_orbs,p,sizeof(queued_orbs));p+=sizeof(queued_orbs);
    queued_orb_camera[0]=(uint16_t)get16(&p);queued_orb_camera[1]=(uint16_t)get16(&p);
    visible_orb_camera[0]=(uint16_t)get16(&p);visible_orb_camera[1]=(uint16_t)get16(&p);
    memcpy(visible_orbs,p,sizeof(visible_orbs));p+=sizeof(visible_orbs);
    if(!X2CoopContextLoad(&visible,p,X2CoopContextSize()))abort();
    p+=X2CoopContextSize();
    memcpy(visible_art,p,sizeof(visible_art));p+=sizeof(visible_art);
    visible_camera[0]=(uint16_t)get16(&p);visible_camera[1]=(uint16_t)get16(&p);
    p+=OWNED_PLATFORM_BYTES;cached_weapon[0]=*p++;cached_weapon[1]=*p++;
  }
  return true;
}
void X2CoopRuntimeStateLoaded(void) {
  if(context && !X2ZeroGeometrySelect(&geometry,
       (running() || controller.pass) && context->players[context->current].character==X2_COOP_ZERO))abort();
  if(g_ppu)PpuSetExtraObjects(g_ppu,NULL,0);
}
