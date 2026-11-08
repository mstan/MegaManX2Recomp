/* WPN-016: actual class64/sub1E breakable column at1384/1400.
 * Use the genuine upper landing; bottom-block height is not a Fire prerequisite.
 * Native02:D218 uses projectile contact, then08:CBE5/00:B69A on destruction.
 * No projectile, collision tile, destruction flag or retirement is supplied. */
enum { COOP_WHEEL_CELLS=8*16 };
static unsigned coop_wheel_hold_y,coop_wheel_hold_x;
static unsigned coop_wheel_cell(unsigned x,unsigned y) {
  unsigned screen=g_ram[0xe800+(y>>8)*32+(x>>8)];
  return 0x2800+((screen*512+((y&240)<<1)+((x&240)>>3))&65535);
}
static void coop_wheel_map(uint8_t out[COOP_WHEEL_CELLS]) {
  for(unsigned y=0;y<16;++y)for(unsigned x=0;x<8;++x)
    out[y*8+x]=(uint8_t)X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,1328+x*16,880+y*16);
}
static void coop_wheel_float(unsigned caster,bool stock) {
  for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
    uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
    coop_place(b,seat==(stock?0:caster)?coop_wheel_hold_x:(coop_wheel_hold_x<1350?1384:1320),coop_wheel_hold_y);
    memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x28]=128;
  }
}
#include "mmx_coop_floor_drop_test.inc"
static void coop_wheel_terrain_check(void) {
  const size_t cap=2u*944u*944u;uint8_t *source=malloc(cap);
  check(source!=NULL,"Wheel terrain source allocates");size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"actual native body-room terrain saves");
  unsigned caster=coop_context.players[0].character==X2_COOP_X?0:1;
  uint8_t initial[COOP_WHEEL_CELLS],native_final[COOP_WHEEL_CELLS];unsigned native_cost=0;
  for(unsigned lane=0;lane<4;++lane) {
    if(getenv("MMX2_WHEEL_DROP_PROBE") && lane!=1 && lane!=2)continue;
    bool stock=lane<2;check(RtlLoadSnapshotFromMemory(source,n),"Wheel terrain lanes restore unmodified native content");
    unsigned anchor=coop_context.anchor;
    check(X2CoopContextSelect(&coop_context,g_ram,caster),"Wheel setup projects X's own native inventory");
    coop_charged_native_inventory(8);
    if(stock) {coop_context.anchor=(uint8_t)caster;check(X2CoopRuntimeDetach(),"Wheel terrain control runs detached original X");}
    else {check(X2CoopContextSelect(&coop_context,g_ram,anchor),"Wheel setup restores actual world ownership");X2CoopRuntimeStateLoaded();}
    coop_charged_native_select(8,caster,stock);
    if(lane==3) {
      check(X2CoopContextSelect(&coop_context,g_ram,caster^1),"second real Wheel caster projects its own inventory");coop_charged_native_inventory(8);
      check(X2CoopContextSelect(&coop_context,g_ram,anchor),"dual Wheel setup restores native world ownership");X2CoopRuntimeStateLoaded();
      coop_charged_native_select(8,caster^1,false);
    }
    coop_wheel_hold_x=1384;coop_wheel_hold_y=900;
    coop_wheel_float(caster,stock);coop_charged_native_frame(SNES_PAD_RIGHT<<((stock?0:caster)*12),8);
    coop_wheel_float(caster,stock);coop_charged_native_frame(0,8);
    unsigned settled=0;const uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
    for(;settled<120 && !(body[0x2b]&4);++settled) {
      for(unsigned seat=0;seat<(stock?1u:2u);++seat)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
      coop_charged_native_frame(0,8);body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);
    }
    /* Let original camera/record streaming catch up at the actual upper
     * landing. No landing height, actor, tile or event result is assigned. */
    for(unsigned warm=0;warm<60;++warm) {
      for(unsigned seat=0;seat<(stock?1u:2u);++seat)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
      coop_charged_native_frame(0,8);
    }
    unsigned walked=0;
    for(;walked<120;++walked) {
      body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);if(coop_word(body+5)<=1320)break;
      for(unsigned seat=0;seat<(stock?1u:2u);++seat)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
      coop_charged_native_frame(SNES_PAD_LEFT<<((stock?0:caster)*12),8);
    }
    check(walked<120,"original native walking backs away from the breakable column on the existing floor");
    for(unsigned tick=0;tick<12;++tick) {
      for(unsigned seat=0;seat<(stock?1u:2u);++seat)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat))[0x28]=128;
      coop_charged_native_frame((tick<4?SNES_PAD_RIGHT:0)<<((stock?0:caster)*12),8);
    }
    body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(caster);coop_wheel_hold_y=coop_word(body+8);
    coop_wheel_hold_x=coop_word(body+5);
    check(body[0x69]&64,"actual native turnaround faces the column before Fire");
    printf("Native Wheel firing approach: stock=%u roster=%u lane=%u walked=%u xy=%u,%u facing=%02x\n",stock,coop_context.players[0].character,lane,walked,coop_wheel_hold_x,coop_wheel_hold_y,body[0x69]);
    bool clear=true;
    for(int dy=-18;dy<=16;++dy)for(int dx=-6;dx<=6;dx+=6) {
      int tile=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,(int)coop_word(body+5)+dx,(int)coop_word(body+8)+dy);
      if(tile<0 || tile>=0x33)clear=false;
    }
    printf("Native Wheel legal standing: stock=%u roster=%u lane=%u clear=%u camera=%u,%u\n",stock,coop_context.players[0].character,lane,clear,coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));
    printf("Native Wheel ground prerequisite: stock=%u roster=%u lane=%u settled=%u action=%02x/%02x ground=%02x xy=%u,%u foot_class=%02x\n",stock,coop_context.players[0].character,lane,settled,body[2],body[3],body[0x2b],coop_word(body+5),coop_wheel_hold_y,X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,coop_word(body+5),coop_wheel_hold_y+17));
    check(settled<120 && (body[0x2b]&4) && clear && !g_ram[0x1f24] && !g_ram[0x1f2b] && !g_ram[0x1f63],"original physics supplies legal clear standing before real Wheel input");
    unsigned blocks[16]={0},block_cells[16],block_words[16],block_map[16],block_count=0;
    for(unsigned d=0xd18;d<0x1518;d+=64)if(g_ram[d] && g_ram[d+10]==0x64 && g_ram[d+11]==0x1e && coop_word(g_ram+d+8)>=888 && coop_word(g_ram+d+8)<=1000 &&
        (coop_word(g_ram+d+5)==1384 || coop_word(g_ram+d+5)==1400)) {check(block_count<16,"native block targets remain bounded");blocks[block_count++]=d;}
    check(block_count>0,"actual native record streaming supplies intact breakable column actors before Fire");
    for(unsigned i=0;i<block_count;++i) {
      unsigned d=blocks[i];check((g_ram[d+0x27]&127)==2,"each actual native block starts with original2HP");
      unsigned bx=coop_word(g_ram+d+5),by=coop_word(g_ram+d+8);
      block_cells[i]=coop_wheel_cell(bx,by);block_words[i]=coop_word(g_ram+block_cells[i]);
      block_map[i]=(((by&~15u)-880)/16)*8+((bx&~15u)-1328)/16;
      check(block_map[i]<COOP_WHEEL_CELLS,"actual block cell lies inside the measured native column");
      for(unsigned prior=0;prior<i;++prior)check(block_cells[i]!=block_cells[prior],"native breakable records identify distinct world cells");
      printf("Native Wheel actual block: stock=%u roster=%u lane=%u slot=%04x xy=%u,%u HP=%u box=%04x\n",stock,coop_context.players[0].character,lane,d,coop_word(g_ram+d+5),coop_word(g_ram+d+8),g_ram[d+0x27]&127,coop_word(g_ram+d+0x20));
    }
    if(getenv("MMX2_WHEEL_DROP_PROBE")) {
      coop_floor_drop_check(caster,stock);
      if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"native original floor-drop control restores co-op attachment");
      continue;
    }
    uint8_t start[COOP_WHEEL_CELLS],after[COOP_WHEEL_CELLS];coop_wheel_map(start);
    if(!lane) {
      memcpy(initial,start,sizeof(initial));
      for(unsigned d=0xd18;d<0x1518;d+=64)if(g_ram[d] && abs((int)coop_word(g_ram+d+5)-1600)<256 && coop_word(g_ram+d+8)>=800 && coop_word(g_ram+d+8)<1250)
        printf("Native Wheel area actor: slot=%04x class=%02x subtype=%02x modes=%u/%u xy=%u,%u HP=%u\n",d,g_ram[d+10],g_ram[d+11],g_ram[d+1],g_ram[d+2],coop_word(g_ram+d+5),coop_word(g_ram+d+8),g_ram[d+0x27]&127);
      for(unsigned y=0;y<16;++y) {printf("Native Wheel source row: y=%u",880+y*16);for(unsigned x=0;x<8;++x)printf(" %02x",start[y*8+x]);puts("");}
    } else check(!memcmp(initial,start,sizeof(initial)),"Wheel firing starts from the identical original collision cells");
    const uint8_t *energy=stock || caster==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[caster].energy;
    unsigned before=coop_word(energy+6)&0x3fff,lives=g_ram[0x1fb3],active=0,retired=0,first=0,opened=0,changed=0;
    unsigned other_active=0,other_retired=0,destroyed=0,first_destroy=0,wheel_low=8192,wheel_high=0,wheel_left=8192,wheel_right=0,landed=0,clear_replayed=0;
    const uint8_t *other_energy=(caster^1)==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[caster^1].energy;
    unsigned other_before=stock?0:coop_word(other_energy+6)&0x3fff;
    uint64_t classes=0;
    for(unsigned tick=0;tick<512;++tick) {
      coop_wheel_float(caster,stock);unsigned input=lane && !tick?SNES_PAD_Y<<((stock?0:caster)*12):0;
      if(lane==3 && !tick)input|=SNES_PAD_Y<<((caster^1)*12);
      coop_charged_native_frame(input,8);
      unsigned live=0;
      for(unsigned slot=0;slot<9;++slot) {
        const uint8_t *p=stock?g_ram+X2_COOP_SHOTS+slot*64:coop_hurt_owned_shot(caster,X2_COOP_SHOTS+slot*64);
        if(p[0]) {++live;if(p[10]<64)classes|=1ull<<p[10];if(p[10]==10 && coop_word(p+0x20)){unsigned y=coop_word(p+8),x=coop_word(p+5);if(y<wheel_low)wheel_low=y;if(y>wheel_high)wheel_high=y;if(x<wheel_left)wheel_left=x;if(x>wheel_right)wheel_right=x;if(!landed && (p[0x2b]&4)){landed=tick+1;printf("Native Wheel first landing: stock=%u roster=%u lane=%u tick=%u xy=%u,%u box=%04x\n",stock,coop_context.players[0].character,lane,tick+1,x,y,coop_word(p+0x20));}}}
      }
      active+=live!=0;retired+=tick>=448 && !live;
      if(lane==3) {
        unsigned other_live=0;for(unsigned slot=0;slot<9;++slot) {const uint8_t *p=coop_hurt_owned_shot(caster^1,X2_COOP_SHOTS+slot*64);other_live+=p[0] && p[10]==10;}
        other_active+=other_live!=0;other_retired+=tick>=448 && !other_live;
      }
      unsigned dead=0;for(unsigned b=0;b<block_count;++b)dead+=!g_ram[blocks[b]] || g_ram[blocks[b]+10]!=0x64 || !(g_ram[blocks[b]+0x27]&127);
      if(dead && !first_destroy)first_destroy=tick+1;if(dead>destroyed)destroyed=dead;
      coop_wheel_map(after);unsigned differences=0,air=0;
      for(unsigned i=0;i<COOP_WHEEL_CELLS;++i) {differences+=after[i]!=start[i];air+=start[i] && start[i]!=255 && !after[i];}
      if(differences && !first) {first=tick+1;for(unsigned i=0;i<COOP_WHEEL_CELLS;++i)if(after[i]!=start[i])printf("Native Wheel first terrain change: stock=%u roster=%u lane=%u tick=%u xy=%u,%u class=%02x/%02x\n",stock,coop_context.players[0].character,lane,tick+1,1328+(i%8)*16,880+(i/8)*16,start[i],after[i]);}
      if(air>opened)opened=air;if(differences>changed)changed=differences;
      if(!stock && first && !clear_replayed) {unsigned world=coop_world_updates;coop_combat_replay("actual first native Wheel block clear and active owned child retain canonical rollback");coop_world_updates=world;clear_replayed=1;}
      if(!stock && (tick==32 || tick==256)) {unsigned world=coop_world_updates;coop_combat_replay("actual Wheel terrain interaction and owned projectile retain canonical rollback");coop_world_updates=world;}
    }
    energy=stock || caster==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[caster].energy;
    unsigned remaining=coop_word(energy+6)&0x3fff;
    printf("Native Wheel terrain decision: stock=%u roster=%u caster=%u lane=%u active=%u classes=%016llx first=%u changed=%u opened=%u retired=%u reserve=%04x/%04x lives=%u/%u locks=%02x/%02x\n",stock,coop_context.players[0].character,caster,lane,active,(unsigned long long)classes,first,changed,opened,retired,before,remaining,g_ram[0x1fb3],lives,g_ram[0x1f24],g_ram[0x1f63]);
    printf("Native Wheel projectile span: stock=%u roster=%u lane=%u center_x=%u..%u center_y=%u..%u initial_hurt_half_height=9\n",stock,coop_context.players[0].character,lane,wheel_left,wheel_right,wheel_low,wheel_high);
    printf("Native Wheel block decision: roster=%u lane=%u blocks=%u/%u first_destroy=%u HP=%u/%u active=%u/%u other_active=%u other_retired=%u\n",coop_context.players[0].character,lane,block_count,destroyed,first_destroy,g_ram[blocks[0]+0x27]&127,g_ram[blocks[1]+0x27]&127,g_ram[blocks[0]],g_ram[blocks[1]],other_active,other_retired);
    /* Original02:D218 fatal path calls08:CBE5: CC3C selects this cell and
     * CBF4..CBF9 increments its descriptor exactly once. Disappearance alone
     * is not destruction, and two Wheels may change each other's routes. */
    bool response=true;unsigned consumed=0;
    for(unsigned i=0;i<block_count;++i) {
      unsigned d=blocks[i],dead=!g_ram[d] || g_ram[d+10]!=0x64 || !(g_ram[d+0x27]&127);
      unsigned word=coop_word(g_ram+block_cells[i]);consumed+=dead;
      response=response && word==(uint16_t)(block_words[i]+dead) && after[block_map[i]]==(dead?0:start[block_map[i]]);
      if(dead || word!=block_words[i])printf("Native Wheel block response: stock=%u roster=%u lane=%u slot=%04x dead=%u cell=%04x descriptor=%04x/%04x collision=%02x/%02x\n",stock,coop_context.players[0].character,lane,d,dead,block_cells[i],block_words[i],word,start[block_map[i]],after[block_map[i]]);
    }
    for(unsigned cell=0;cell<COOP_WHEEL_CELLS;++cell)if(after[cell]!=start[cell]) {
      bool named=false;for(unsigned i=0;i<block_count;++i)if(block_map[i]==cell)named=true;
      response=response && named && start[cell]!=0 && after[cell]==0;
    }
    printf("Native Wheel source-response decision: stock=%u roster=%u lane=%u consumed=%u opened=%u matched=%u\n",stock,coop_context.players[0].character,lane,consumed,opened,response);
    check(response && consumed==opened,"each actual native block removal clears exactly its own cell with one original descriptor increment");
    if(!lane)check(!changed && !active && !destroyed,"neutral original control leaves the actual breakable actors and terrain intact");
    else {
      check(active && (classes&(1ull<<10)),"actual native Fire emits the ordinary Spin Wheel without a supplied shot");
      check(destroyed && first_destroy && opened && first && retired && before>remaining,"original Wheel genuinely opens the terrain and retires with real reserve debit");
      if(stock) {memcpy(native_final,after,sizeof(native_final));native_cost=before-remaining;}
      else {
        bool terrain=true;if(lane==2)for(unsigned i=0;i<COOP_WHEEL_CELLS;++i)terrain=terrain && after[i]==native_final[i];
        check(terrain && clear_replayed && before-remaining==native_cost && g_ram[0x1fb3]==lives,"co-op Wheel retains native destruction, active-clear rollback, retirement, reserve and team lives");
        if(lane==3) {
          other_energy=(caster^1)==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[caster^1].energy;
          check(other_active && other_retired && other_before-(coop_word(other_energy+6)&0x3fff)==native_cost,"both genuine simultaneous Wheels retain their own allocation, reserve and natural retirement");
        }
      }
    }
    if(stock)check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"Wheel original reference restores co-op attachment");
  }
  check(RtlLoadSnapshotFromMemory(source,n),"Wheel terrain comparison restores the untouched original room");free(source);
}
