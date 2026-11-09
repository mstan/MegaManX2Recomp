/* Extend the existing real-hostile fixture; do not synthesize death flags. */
static struct {uint8_t before[512];unsigned armed,seat,survivor,private_checks,team_changes;} death_palette;
static void death_palette_observe(CpuState *cpu,uint32_t pc) {
  if(cpu->D!=X2_COOP_BODY)return;
  if((pc&65535)==0xa6fd) {
    memcpy(death_palette.before,g_ram+0x300,512);death_palette.armed=1;death_palette.seat=coop_context.current;
    death_palette.survivor=coop_context.players[coop_context.current^1].status==X2_COOP_ALIVE;
  } else if(death_palette.armed) {
    check(death_palette.seat==coop_context.current,"native death palette check remains on its actual private body");
    bool changed=memcmp(death_palette.before,g_ram+0x300,512)!=0;death_palette.armed=0;
    if(death_palette.survivor) {
      ++death_palette.private_checks;check(!changed,"an extra corpse cannot whiten the living survivor's shared world palette");
    } else death_palette.team_changes+=changed;
  }
}
/* Observe the original $00:DA97 first-free allocation without changing it. */
static unsigned death_bursts[2],death_pool_failures[2],death_skipped[2],death_free_slot;
static void death_overlap_allocator(CpuState *cpu,uint32_t pc) {
  if(!pit_observing || cpu->D!=X2_COOP_BODY)return;
  unsigned seat=X2CoopRuntimeAttached()?coop_context.current:0;
  if((pc&65535)==0xa6cd) {
    if(cpu->Y==7)++death_bursts[seat];
    death_free_slot=0;
    for(unsigned d=0x1818;d<0x1d18;d+=32)if(!g_ram[d] && !g_ram[d+1]) {death_free_slot=d;break;}
  } else {
    if((cpu->_flag_Z!=0)!=(death_free_slot!=0))check(false,"native death allocator fails exactly when its shared forty-slot pool is full");
    if(death_free_slot) {if(cpu->X!=death_free_slot)check(false,"native death uses the original first available shared effect slot");}
    else {++death_pool_failures[seat];death_skipped[seat]+=cpu->Y+1;}
  }
}
typedef struct DeathOverlapArt {
  unsigned bodies[2],composed[2],combined,rollback,poses[2];
  uint8_t seen[2][128];
} DeathOverlapArt;
static unsigned death_overlap_art(DeathOverlapArt *stats) {
  CaptureSimulationFrame(1);
  size_t size=X2CoopRuntimeStateSize(),cc=X2CoopContextSize(),bytes=g_ppu->renderPitch*224u;
  /* X2RS23 appends the110-byte owned-platform continuation after the visible
   * camera. Keep this current-build observer on the presentation context. */
  const size_t tail=6u+27u+1u+64u+18u;
  uint8_t *state=malloc(size),*picture=malloc(bytes);X2CoopContext shown;
  if(!state || !picture || X2CoopRuntimeStateSave(state,size)!=size ||
      !X2CoopContextLoad(&shown,state+size-tail-18*sizeof(X2ShotArt)-cc,cc))check(false,"overlapping death presentation decodes");
  memcpy(picture,g_ppu->renderBuffer,bytes);
  unsigned visible=0,dead=0;
  for(unsigned seat=0;seat<2;++seat) {
    const X2CoopPlayer *p=&shown.players[seat];const uint8_t *b=p->body;
    if(p->status!=X2_COOP_FALLEN)continue;dead|=1u<<seat;
    int bx=(int)coop_word(b+5)-(int)coop_word(state+size-tail),by=(int)coop_word(b+8)-(int)coop_word(state+size-tail+2);
    if(b[2]!=0x0c || b[3]>2 || !b[0xe] || bx<24 || bx>232 || by<32 || by>216)continue;
    ++stats->bodies[seat];unsigned pose=b[0x17]&127;
    if(!stats->seen[seat][pose]) {stats->seen[seat][pose]=1;++stats->poses[seat];}
    if(p->character==X2_COOP_ZERO) {
      const PpuExtraObject *plane=NULL;uint16_t expected[128*128];
      for(size_t i=0;i<g_ppu->extraObjectCount;++i)if(g_ppu->extraObjects[i].oamSlot==127)plane=g_ppu->extraObjects+i;
      if(b[0x6f]!=0x6c)pose=p->zero_animation.pose;
      bool exact=plane && plane->width==128 && plane->height==128 && plane->x==bx-64 && plane->y==by-72 &&
          X2ZeroAssetsRenderPose(coop_zero_assets,pose,(b[0x11]&64)!=0,expected,128);
      for(unsigned y=0;exact && y<128;++y)exact=!memcmp(plane->pixels+y*plane->stride,expected+y*128,128*sizeof(uint16_t));
      if(!exact)check(false,"overlapping Zero death retains exact original X3 pixels and placement");
      uint8_t original_visibility=b[0xe];shown.players[seat].body[0xe]=0;
      if(X2CoopContextSave(&shown,state+size-tail-18*sizeof(X2ShotArt)-cc,cc)!=cc || !X2CoopRuntimeStateLoad(state,size))
        check(false,"Zero death reference hides only its saved presentation");
      CaptureSimulationFrame(1);unsigned changed=0,bad=0;
      for(unsigned y=0;y<224;++y)for(unsigned x=0;x<256+g_ppu->extraLeftRight*2;++x)if(memcmp(picture+y*g_ppu->renderPitch+x*4,g_ppu->renderBuffer+y*g_ppu->renderPitch+x*4,3)) {
        int px=(int)x-g_ppu->extraLeftCur-(bx-64),py=(int)y-(by-72);++changed;
        if(px<0 || px>=128 || py<0 || py>=128 || !(expected[py*128+px]&32768))++bad;
      }
      if(bad)check(false,"visible Zero death changes only original opaque body pixels");
      shown.players[seat].body[0xe]=original_visibility;
      if(X2CoopContextSave(&shown,state+size-tail-18*sizeof(X2ShotArt)-cc,cc)!=cc || !X2CoopRuntimeStateLoad(state,size))check(false,"Zero body visibility restores");
      CaptureSimulationFrame(1);
      if(memcmp(picture,g_ppu->renderBuffer,bytes))check(false,"death body reference preserves the actual composed frame");
      if(changed) {++stats->composed[seat];visible|=1u<<seat;}
    } else {
      if(b[0xa4]!=(b[0x17]&127))check(false,"overlapping native X retains the original pose upload");
      X2ShotArt art;X2ShotImage image;uint16_t *canvas=malloc(256*256*sizeof(uint16_t));
      if(!canvas)check(false,"native death sprite reference allocates");X2ShotArtInit(&art,g_ppu->vram);
      bool rendered=X2ShotArtRender(&art,g_snes->cart->rom,g_snes->cart->romImageSize,b,g_ppu->cgram,canvas,&image);
      uint16_t saved_oam[128];unsigned pieces=0;
      for(unsigned slot=0;rendered && slot<128;++slot) {
        unsigned xy=g_ppu->oam[slot*2],a=g_ppu->oam[slot*2+1],flags=a>>8,hi=g_ppu->highOam[slot/4]>>((slot&3)*2),side=hi&2?16:8;
        saved_oam[slot]=(uint16_t)xy;int sx=(int)((xy&255)|((hi&1)<<8)),sy=(int)(xy>>8);if(sx>=256)sx-=512;
        if(sx<bx+image.x || sx+(int)side>bx+image.x+(int)image.width || sy<by+image.y || sy+(int)side>by+image.y+(int)image.height)continue;
        bool match=true;unsigned opaque=0;
        for(unsigned y=0;match && y<side;++y)for(unsigned x=0;x<side;++x) {
          unsigned tx=flags&64?side-1-x:x,ty=flags&128?side-1-y:y;
          unsigned tile=((a&255)+(ty/8)*16+tx/8)&255,base=(flags&1?PPU_objTileAdr2(g_ppu):PPU_objTileAdr1(g_ppu))+tile*16+(ty&7);
          unsigned lo=g_ppu->vram[base&32767],up=g_ppu->vram[(base+8)&32767],bit=7-(tx&7);
          unsigned c=((lo>>bit)&1)|(((lo>>(bit+8))&1)<<1)|(((up>>bit)&1)<<2)|(((up>>(bit+8))&1)<<3);
          if(!c)continue;++opaque;unsigned expected=canvas[(sy+(int)y-by+128)*256+sx+(int)x-bx+128];
          if(expected!=(0x8000|g_ppu->cgram[128+((flags>>1)&7)*16+c])) {match=false;break;}
        }
        if(match && opaque) {++pieces;g_ppu->oam[slot*2]=(uint16_t)((xy&255)|0xe000);}
      }
      if(pieces) {
        X2DrawPpuFrame();unsigned changed=0;
        for(unsigned y=0;y<224;++y)for(unsigned x=0;x<256+g_ppu->extraLeftRight*2;++x)
          changed+=memcmp(picture+y*g_ppu->renderPitch+x*4,g_ppu->renderBuffer+y*g_ppu->renderPitch+x*4,3)!=0;
        for(unsigned slot=0;slot<128;++slot)g_ppu->oam[slot*2]=saved_oam[slot];X2DrawPpuFrame();
        if(changed) {++stats->composed[seat];visible|=1u<<seat;}
      }
      free(canvas);
    }
  }
  if(dead==3 && visible==3)++stats->combined;
  if(dead==3 && visible && !stats->rollback) {
    coop_combat_replay("overlapping visible native death bodies survive actual rollback");CaptureSimulationFrame(1);
    if(memcmp(picture,g_ppu->renderBuffer,bytes))check(false,"overlapping death whole composed frame survives rollback");++stats->rollback;
  }
  free(state);free(picture);return visible;
}
static void coop_death_overlap_check(const void *ready,size_t n,unsigned enemy) {
  check(interp_bridge_add_pre_opcode_hook(0x08a6fd,death_palette_observe) &&
      interp_bridge_add_pre_opcode_hook(0x08a702,death_palette_observe),"existing death phases observe only the native shared-palette call interval");
  check(interp_bridge_add_pre_opcode_hook(0x08a691,coop_pit_effects) &&
      interp_bridge_add_pre_opcode_hook(0x08a6e3,coop_pit_effects),"existing native death sound/orb observer registers for contact fatalities");
  check(interp_bridge_add_pre_opcode_hook(0x08a6cd,death_overlap_allocator) &&
      interp_bridge_add_pre_opcode_hook(0x08a6d1,death_overlap_allocator),"original shared death allocator observation registers");
  pit_observing=false;
  const char *lock=getenv("MMX2_DEATH_OVERLAP_LOCK");
  bool charge=lock && !strcmp(lock,"charge"),giga=lock && !strcmp(lock,"giga");
  for(unsigned first=0;first<2;++first)for(unsigned timing=0;timing<(giga?1u:3u);++timing) {
    check(RtlLoadSnapshotFromMemory(ready,n),"sequential visible death restores the native hostile");
    unsigned other=first^1,lives=g_ram[0x1fb3],delay=timing==2?100:timing?10:0;
    for(unsigned tick=0;tick<(charge?112u:32u);++tick) {
      for(unsigned seat=0;seat<2;++seat) {
        uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
        coop_place(b,coop_word(g_ram+enemy+5)-80-seat*16,coop_word(g_ram+enemy+8));b[0x28]=128;
      }
      unsigned pad=charge?(tick?SNES_PAD_Y:SNES_PAD_LEFT):0;frame(pad|(pad<<12));
    }
    if(charge)check(coop_context.players[coop_context.players[0].character==X2_COOP_ZERO?0:1].zero_combat.charge>=81,
        "actual held Fire prepares original Zero's pending charge before fatal contact");
    if(giga) {
      g_ram[0x1fd0]|=4;unsigned original=coop_context.current;
      check(X2CoopContextSelect(&coop_context,g_ram,other),"Giga death-lock prerequisite projects its living caster");
      g_ram[0x1fca]=0;g_ram[0x1fcb]=0xdc;X2CoopContextCapture(&coop_context,g_ram);
      check(X2CoopContextSelect(&coop_context,g_ram,original),"Giga death-lock preparation restores native ownership");
    }
    for(unsigned seat=0;seat<2;++seat) {
      uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;b[0x27]=(uint8_t)(giga?129:130);b[0x28]=0;
    }
    unsigned anchor_x=coop_word(g_ram+enemy+5),anchor_y=coop_word(g_ram+enemy+8),projectile=0;
    DeathOverlapArt stats={0};unsigned fatal[2]={0},elapsed=0,freeze_visible=0,freeze_at=0,body_last=0;bool returned=false,giga_seen=false,giga_done=false,freeze_replay=false;
    memset(pit_sounds,0,sizeof(pit_sounds));memset(pit_orbs,0,sizeof(pit_orbs));memset(&death_palette,0,sizeof(death_palette));
    memset(death_bursts,0,sizeof(death_bursts));memset(death_pool_failures,0,sizeof(death_pool_failures));
    memset(death_skipped,0,sizeof(death_skipped));pit_observing=true;
    for(;elapsed<1816;++elapsed) {
      unsigned pad=0;
      if(giga && fatal[first]) {
        const uint8_t *b=other==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[other].body;
        if(b[2]==0x58)giga_seen=true;
        if(giga_seen && b[2]!=0x58 && !g_ram[0x1f2b])giga_done=true;
        unsigned step=elapsed+1-fatal[first];if(!giga_seen)pad=(step==1?SNES_PAD_R:step==3?SNES_PAD_Y:0)<<(other*12);
      }
      if(giga_done && !projectile) {
        projectile=0x1318;while(projectile<0x1518 && g_ram[projectile])projectile+=64;
        check(projectile<0x1518,"Giga return leaves an unused native hostile slot");
        memset(g_ram+projectile,0,64);g_ram[projectile]=1;coop_place(g_ram+projectile,anchor_x+8,anchor_y);
      }
      for(unsigned seat=0;seat<2;++seat)if(coop_context.players[seat].status==X2_COOP_ALIVE && !fatal[seat]) {
        bool touch=seat==first || (giga?giga_done:!delay || (fatal[first] && elapsed+1>=fatal[first]+delay));
        uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
        if(giga && seat==other && b[2]==0x58)continue;
        unsigned ex=giga?anchor_x:coop_word(g_ram+enemy+5),ey=giga?anchor_y:coop_word(g_ram+enemy+8);
        coop_place(b,ex+(touch?(seat==first?-8:8):-96),ey);
        memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);b[0x28]=touch?0:128;
      }
      if(charge)for(unsigned seat=0;seat<2;++seat)if(coop_context.players[seat].status==X2_COOP_ALIVE)pad|=SNES_PAD_Y<<(seat*12);
      frame(pad);
      for(unsigned seat=0;seat<2;++seat)if(!fatal[seat] && coop_context.players[seat].status==X2_COOP_FALLEN)fatal[seat]=elapsed+1;
      pit_observing=false;
      if((coop_context.players[first].status==X2_COOP_FALLEN && coop_context.players[other].status==X2_COOP_ALIVE) && g_ram[0x1fb3]!=lives)
        check(false,"the living second actor prevents a premature retry life charge");
      unsigned visible=0;if(elapsed<(giga?(fatal[other]?fatal[other]+256:512):delay+320))visible=death_overlap_art(&stats);
      if(visible&(1u<<first))body_last=elapsed+1;
      coop_death_orb_oam_pieces=0;
      if(elapsed<256)coop_death_orb_observe(coop_context.players[0].character==X2_COOP_ZERO?0:1,true,elapsed);
      if(giga && g_ram[0x1f2b] && fatal[first]) {
        if(!freeze_at)freeze_at=elapsed+1;
        freeze_visible+=((visible&(1u<<first))!=0) || coop_death_orb_oam_pieces!=0;
        if(!freeze_replay) {coop_combat_replay("native Giga hold and the teammate's visible death survive rollback");freeze_replay=true;}
      }
      pit_observing=true;
      if(fatal[first] && fatal[other] && g_ram[0x1fb3]+1==lives && g_ram[0xd1]==4 && g_ram[0xd2]==4 &&
          coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE) {returned=true;break;}
    }
    pit_observing=false;
    printf("native death palette scope: roster=%u first=%u delay=%u survivor_checks=%u full_team_changes=%u\n",coop_context.players[0].character,first,delay,death_palette.private_checks,death_palette.team_changes);
    check(death_palette.team_changes,"the sole native full-team death still performs its real shared palette fade");
    if(delay==100 && !giga)check(death_palette.private_checks,"the delayed second fatality actually observes the first corpse's palette guard with a living survivor");
    printf("native contact death effects: roster=%u first=%u sounds=%u/%u orbs=%u/%u\n",coop_context.players[0].character,first,pit_sounds[0],pit_sounds[1],pit_orbs[0],pit_orbs[1]);
    printf("native death shared pool: bursts=%u/%u full=%u/%u skipped=%u/%u attempted=%u/%u\n",
        death_bursts[0],death_bursts[1],death_pool_failures[0],death_pool_failures[1],death_skipped[0],death_skipped[1],
        pit_orbs[0]+death_skipped[0],pit_orbs[1]+death_skipped[1]);
    /* $08:A6D1 stops the current burst when original $00:DA97 finds no
     * free shared effect slot. Frozen X1 also retains that shared pool;
     * its death policy does not create private or unlimited orb storage.
     * The visible overlap fills X2's pool (47/35 allocations, 1/13 omitted
     * by native allocation failure). Require all six original burst calls
     * and account for all 48 candidates, rather than imposing the pit's
     * offscreen 48-success prerequisite on an on-screen finite pool. */
    check(pit_sounds[0]==1 && pit_sounds[1]==1 && death_bursts[0]==6 && death_bursts[1]==6 &&
        pit_orbs[0]>=8 && pit_orbs[1]>=8 && pit_orbs[0]+death_skipped[0]==48 && pit_orbs[1]+death_skipped[1]==48,
        "both actual contact deaths retain their sound, six native bursts and exactly attributed shared-pool limits");
    printf("native rendered death overlap: roster=%u first=%u delay=%u fatal=%u/%u bodies=%u/%u composed=%u/%u simultaneous=%u poses=%u/%u rollback=%u retry=%u frames=%u lives=%u/%u\n",
        coop_context.players[0].character,first,delay,fatal[0],fatal[1],stats.bodies[0],stats.bodies[1],stats.composed[0],stats.composed[1],
        stats.combined,stats.poses[0],stats.poses[1],stats.rollback,returned,elapsed,g_ram[0x1fb3],lives);
    printf("native death lock: mode=%s roster=%u first=%u Giga=%u/%u freeze_effects=%u freeze_rollback=%u body_last=%u hold_start=%u\n",
        giga?"giga":charge?"charge":"plain",coop_context.players[0].character,first,giga_seen,giga_done,freeze_visible,freeze_replay,body_last,freeze_at);
    check(fatal[0] && fatal[1] && returned && g_ram[0x1fb3]+1==lives,"actual sequential/overlapping contact deaths complete one native retry");
    if(giga)check(giga_seen && giga_done && freeze_visible && freeze_replay,"native Giga actually locks/releases while preserving its teammate's original death effects");
    check(stats.composed[0] && stats.composed[1] && (giga || delay==100 || stats.combined) && stats.rollback,
        "both native death bodies actually contribute to the composed sequential/overlapping presentation");
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"visible overlapping death returns to its original source");
}
