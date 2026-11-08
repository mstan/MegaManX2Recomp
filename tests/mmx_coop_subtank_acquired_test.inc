/* RES-009: original authored collectibles and their native allocated slots. */
typedef struct AcquiredTankReference {uint8_t upgrades,tanks[4];unsigned new_slot,visit_flag;uint8_t visit_values[3];uint16_t return_x,return_y;} AcquiredTankReference;
static unsigned coop_subtank_visit_seen;
static unsigned coop_subtank_visit_inside(bool stock) {
  unsigned inside=0;
  for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
    X2CoopView v=stock?(X2CoopView){coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60),0}:
        X2CoopViewsForPlayer(g_ram,&coop_context,seat,false);
    /* DBEF is a kind0 scripted record: retain its actual native-size
     * activation rectangle, not the hostile retry record's extra margins. */
    if(2168>=v.x && 2168<v.x+256 && 575>=v.y-32 && 575<v.y+256)inside|=1u<<seat;
  }
  return inside;
}
static unsigned coop_subtank_visit_pool(unsigned flag) {
  unsigned count=0;
  for(unsigned d=0x1518;d<0x1818;d+=48)
    count+=g_ram[d] && g_ram[d+10]==5 && g_ram[d+11]==0x40 && coop_word(g_ram+d+12)==flag;
  return count;
}
static void coop_subtank_hold_return(bool stock,const AcquiredTankReference *reference) {
  for(unsigned seat=0;seat<(stock?1u:2u);++seat)
    coop_place(stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat),reference->return_x,reference->return_y);
}
static void coop_subtank_position_return(bool stock,const AcquiredTankReference *reference) {
  check(!coop_subtank_visit_inside(stock) && reference->return_x && reference->return_y,
      "position-assisted return starts only after genuine all-view departure and a genuinely acquired original-position witness");
  for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
    int target[4],current[4];
    if(stock) {
      static const unsigned at[]={0x1e6e,0x1e70,0x1e78,0x1e7e};
      for(unsigned i=0;i<4;++i){target[i]=coop_word(g_ram+at[i]);current[i]=coop_word(g_ram+0x1e66+i*2);}
    } else {
      const X2CoopViewState *s=X2CoopViewsState();
      check((s->valid&(1u<<seat)) && (s->camera_valid&(1u<<seat)),"assisted return retains the actual living seat's authored native view history");
      X2CoopViewsPlayerLimits(g_ram,&coop_context,seat,target);
      for(unsigned i=0;i<4;++i)current[i]=s->current[seat][i];
    }
    printf("Native collected return bounds: stock=%u seat=%u current=%d/%d/%d/%d target=%d/%d/%d/%d original_acquired_position=%u,%u\n",
        stock,seat,current[0],current[1],current[2],current[3],target[0],target[1],target[2],target[3],reference->return_x,reference->return_y);
    for(unsigned mode=0;mode<2;++mode) {
      const int *v=mode?target:current;
      check(v[0]<=2168 && v[1]>=2168-255 && v[2]<=575+32 && v[3]>=575-255,
          "the unchanged authored current and target limits still permit a native DBEF reentry rectangle");
    }
    uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
    printf("Native collected position-only return: stock=%u roster=%u seat=%u body=%u,%u->%u,%u camera=%u,%u\n",
        stock,coop_context.players[0].character,seat,coop_word(body+5),coop_word(body+8),reference->return_x,reference->return_y,
        coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));
    /* Bypass the reverse climb and hover at the actual original acquired
     * position only while native scrolling approaches the record. This
     * does not qualify static floor support: a bodyY+16 empty tile was an
     * extra fixture assumption, not a collected-record acceptance clause.
     * Each write changes only actual XY; native scrolling/admission still
     * produce reentry. Camera/history/limits, velocity, action, flags, HP,
     * inventory and the real collected result are untouched. */
    coop_place(body,reference->return_x,reference->return_y);
  }
}
static void coop_subtank_collected_visits(bool stock,unsigned collector,AcquiredTankReference *reference) {
  bool position_return=getenv("MMX2_SUBTANK_POSITION_RETURN")!=NULL;
  unsigned flag=reference->visit_flag,lives=g_ram[0x1fb3],hp[2]={0};uint8_t energy[2][X2_COOP_ENERGY_BYTES]={{0}};
  check(flag>=0xfa00 && flag<=0xfffb && coop_word(g_ram+flag+3)==0xdbef && reference->new_slot<4,
      "collected visit retains the actual DBEF native record and genuinely earned tank slot");
  for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
    const uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
    hp[seat]=body[0x27]&127;
    const uint8_t *e=stock || seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
    memcpy(energy[seat],e,sizeof(energy[seat]));
  }
  unsigned one_view=0;
  for(unsigned phase=0;phase<3;++phase) {
    unsigned ticks=0;
    if(phase==0 && !stock) {
      for(;ticks<320;++ticks) {
        unsigned inside=coop_subtank_visit_inside(false);
        if(inside==(1u<<(collector^1))) {one_view=1;break;}
        coop_view_native_step(SNES_PAD_RIGHT<<(collector*12),false);
      }
    } else if(phase) {
      if(phase==2 && position_return)coop_subtank_position_return(stock,reference);
      for(;ticks<320;++ticks) {
        unsigned inside=coop_subtank_visit_inside(stock);
        if(phase==1?!inside:inside==(stock?1u:3u))break;
        if(phase==2 && position_return)coop_subtank_hold_return(stock,reference);
        unsigned pad=phase==1?SNES_PAD_RIGHT:position_return?0:SNES_PAD_LEFT;
        coop_view_native_step(stock?pad:pad|(pad<<12),stock);
      }
    }
    printf("Native collected SubTank visit: stock=%u roster=%u collector=%u phase=%u ticks=%u inside=%u stream=%04x/%02x owned=%02x tank=%02x pool=%u views=%u,%u\n",
        stock,coop_context.players[0].character,collector,phase,ticks,coop_subtank_visit_inside(stock),flag,g_ram[flag],g_ram[0x1fd0],
        g_ram[0x1fb6+reference->new_slot],coop_subtank_visit_pool(flag),coop_word(g_ram+0x1e5d),coop_word(g_ram+0x1e60));
    check(ticks<320,"native movement and scrolling reach the collected-item visit boundary before any independent flag decision");
    if(stock)reference->visit_values[phase]=g_ram[flag];
    unsigned still=0,last_x=0,last_y=0;
    for(unsigned wait=0;wait<120;++wait) {
      if(g_ram[flag]!=reference->visit_values[phase] || g_ram[0x1fd0]!=reference->upgrades ||
          memcmp(g_ram+0x1fb6,reference->tanks,4) || coop_subtank_visit_pool(flag) || g_ram[0x1fb3]!=lives)
        check(false,"collected SubTank keeps the original complete record flag, actual native80 ownership and finite pool absence");
      for(unsigned seat=0;seat<(stock?1u:2u);++seat) {
        const uint8_t *body=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
        const uint8_t *e=stock || seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
        if((body[0x27]&127)!=hp[seat] || memcmp(e,energy[seat],sizeof(energy[seat])) ||
            (!stock && coop_context.players[seat].status!=X2_COOP_ALIVE))check(false,"collected-item visits preserve each actual living body and all private weapon reserves");
      }
      if(stock && !phase && position_return) {
        unsigned x=coop_word(g_ram+X2_COOP_BODY+5),y=coop_word(g_ram+X2_COOP_BODY+8);
        still=x==last_x && y==last_y?still+1:0;last_x=x;last_y=y;
      }
      coop_view_native_step(0,stock);
    }
    if(stock && !phase && position_return) {
      uint8_t *body=g_ram+X2_COOP_BODY;
      int sample[3];static const int dy[]={0,16,17};bool safe=true;
      for(unsigned i=0;i<3;++i) {
        sample[i]=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,last_x,(int)last_y+dy[i]);
        safe&=sample[i]>=0 && sample[i]<0x3e;
      }
      printf("Native collected original acquired position: xy=%u,%u stable=%u terrain_center/foot16/foot17=%02x/%02x/%02x ground=%02x mode=%02x/%02x/%02x locks=%02x/%02x/%02x forced=%02x/%02x inside=%u stream=%04x/%02x owned=%02x tank=%02x pool=%u\n",
          last_x,last_y,still,sample[0],sample[1],sample[2],body[0x2b],body[1],body[2],body[3],g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f63],
          body[0x6e],body[0xa3],coop_subtank_visit_inside(true),flag,g_ram[flag],g_ram[0x1fd0],g_ram[0x1fb6+reference->new_slot],coop_subtank_visit_pool(flag));
      check(still>=4 && coop_word(body+5)==last_x && coop_word(body+8)==last_y && body[1]==2 && body[2]<0x1c && body[2]!=0x0c &&
          !body[0x30] && !body[0x6e] && !body[0xa3] && !g_ram[0x1f24] && !g_ram[0x1f2b] && !g_ram[0x1f63] && safe &&
          coop_subtank_visit_inside(true) && g_ram[flag]==reference->visit_values[0] && g_ram[0x1fd0]==reference->upgrades &&
          !memcmp(g_ram+0x1fb6,reference->tanks,4) && (reference->tanks[reference->new_slot]&128) && !coop_subtank_visit_pool(flag),
          "the genuinely acquired original record supplies an observed controllable nonhazard position without assuming static support");
      reference->return_x=(uint16_t)last_x;reference->return_y=(uint16_t)last_y;
    }
    if(!stock) {
      check(X2CoopViewsSeen(flag)==(phase!=1),"actual independent visit history rearms only outside both collected-item rectangles");
      coop_combat_replay("real collected-item boundary, native ownership and independent visit history survive rollback");
    }
  }
  if(!stock) {
    check(one_view,"actual collected-item departure separately exercises one occupied view before both leave");
    coop_subtank_visit_seen|=1u<<(coop_context.players[0].character*2+collector);
  }
}
static AcquiredTankReference coop_subtank_original_reference(unsigned item,unsigned x,unsigned y) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"actual SubTank reference allocates");size_t n=RtlSaveSnapshotToMemory(saved,cap);
  check(n && X2CoopRuntimeDetach(),"actual SubTank uses detached original grant reference");
  uint8_t before=g_ram[0x1fd0],before_tanks[4],flag=g_ram[item+11]&240,energy[X2_COOP_ENERGY_BYTES];
  bool visits=getenv("MMX2_SUBTANK_INDEPENDENT_PROBE")!=NULL;
  unsigned visit_flag=visits?coop_word(g_ram+item+12):0;
  memcpy(before_tanks,g_ram+0x1fb6,4);memcpy(energy,g_ram+X2_COOP_ENERGY,sizeof(energy));
  check(flag && !(flag&(flag-1)) && !(before&flag),"original authored tank starts without its own collected flag");
  unsigned lives=g_ram[0x1fb3];g_ram[X2_COOP_BODY+0x27]=(uint8_t)(128|g_ram[0x1fd1]);g_ram[X2_COOP_BODY+0x28]=128;
  coop_place(g_ram+X2_COOP_BODY,x,y);unsigned tick=0;
  for(;tick<600 && (g_ram[item] || g_ram[0x1f2b]);++tick)frame(0);
  AcquiredTankReference result={g_ram[0x1fd0],{0},4};memcpy(result.tanks,g_ram+0x1fb6,4);
  unsigned added=0;
  for(unsigned i=0;i<4;++i)if(before_tanks[i]!=result.tanks[i]) {
    check(!before_tanks[i] && result.tanks[i]==128,"original tank grant adds one genuinely new empty slot");
    result.new_slot=i;++added;
  }
  printf("original authored SubTank: ticks=%u flags=%02x->%02x tanks=%02x/%02x/%02x/%02x lives=%u/%u\n",
      tick,before,result.upgrades,result.tanks[0],result.tanks[1],result.tanks[2],result.tanks[3],g_ram[0x1fb3],lives);
  check(!g_ram[item] && !g_ram[0x1f2b] && result.upgrades==(before|flag) && added==1 && g_ram[0x1fb3]==lives,
      "original authored SubTank grants its own collected flag and one empty tank");
  check(!memcmp(energy,g_ram+X2_COOP_ENERGY,sizeof(energy)),"original SubTank grant preserves native weapon inventory");
  if(visits) {result.visit_flag=visit_flag;coop_subtank_collected_visits(true,0,&result);}
  check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets) && RtlLoadSnapshotFromMemory(saved,n),
      "original SubTank comparison restores genuinely uncollected co-op room");free(saved);return result;
}
static void coop_acquired_subtank_stage_check(const AcquiredTankReference *reference) {
  uint8_t tanks[4];memcpy(tanks,g_ram+0x1fb6,4);
  unsigned target=g_ram[0x1fad]==1?2:1;
  /* Bypass route selection only; use the original complete stage loader. */
  g_ram[0x1fad]=(uint8_t)target;g_ram[0x1fae]=0;g_ram[0x1ebf]=1;g_ram[0x1fb2]=0;coop_checkpoint=0;
  g_ram[0xd0]=2;g_ram[0xd1]=2;g_ram[0xd2]=4;g_ram[0xd3]=0;unsigned tick=0;
  for(;tick<3000;++tick) {frame(0);if(g_ram[0xd1]==4 && g_ram[0xd2]==4 && coop_checkpoint<0)break;}
  check(tick<3000,"actual acquired SubTank enters a different original stage loader");
  for(unsigned i=0;i<120;++i)frame(0);
  printf("actual SubTank stage persistence: roster=%u stage=%u flags=%02x tanks=%02x/%02x/%02x/%02x seats=%u/%u\n",
      coop_context.players[0].character,g_ram[0x1fad],g_ram[0x1fd0],g_ram[0x1fb6],g_ram[0x1fb7],g_ram[0x1fb8],g_ram[0x1fb9],
      coop_context.players[0].status,coop_context.players[1].status);
  check(g_ram[0x1fad]==target && g_ram[0x1fd0]==reference->upgrades && !memcmp(tanks,g_ram+0x1fb6,4) &&
      coop_context.players[0].status==X2_COOP_ALIVE && coop_context.players[1].status==X2_COOP_ALIVE,
      "actual shared SubTank collected flag and fill persist across native stage initialization");
  coop_combat_replay("native stage load retains actual SubTank and shared fill");
}
static void coop_acquired_subtank_menu_check(const AcquiredTankReference *reference) {
  check(g_ram[0x1fd0]==reference->upgrades && !memcmp(g_ram+0x1fb6,reference->tanks,4),
      "either co-op collector earns exactly the original shared SubTank state");
  /* The collectible can be airborne over a drop. Evaluate later filling/UI
   * on the established safe stage, after proving the real award survived. */
  coop_acquired_subtank_stage_check(reference);
  unsigned lives=g_ram[0x1fb3];
  for(unsigned seat=0;seat<2;++seat) {
    uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
    b[0x27]=(uint8_t)(128|g_ram[0x1fd1]);b[0x28]=128;
  }
  for(unsigned drop=0;drop<5;++drop) {
    unsigned d=0x1518;while(d<0x1818 && g_ram[d])d+=48;check(d<0x1818,"earned tank fill finds a free native item slot");
    memset(g_ram+d,0,48);g_ram[d]=1;g_ram[d+10]=2;g_ram[d+11]=128;
    coop_place(g_ram+d,coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8)-12);
    unsigned tick=0;for(;tick<400 && g_ram[d];++tick)frame(0);
    check(!g_ram[d] && !g_ram[0x1f2b],"real full-health drop fills the actually earned tank and retires");
  }
  unsigned slot=reference->new_slot;check(slot<4,"original reference identifies the actually earned tank slot");
  printf("actually earned SubTank filled: roster=%u flags=%02x slot=%u tank=%02x lives=%u/%u\n",
      coop_context.players[0].character,g_ram[0x1fd0],slot,g_ram[0x1fb6+slot],g_ram[0x1fb3],lives);
  unsigned filled=g_ram[0x1fb6+slot]&31;
  check(g_ram[0x1fd0]==reference->upgrades && filled>=10 && g_ram[0x1fb3]==lives,
      "native overflow fills the actual acquired tank without supplying its fill/unlock");
  coop_combat_replay("actually acquired and natively filled shared SubTank survives rollback");
  coop_menu_check(true,slot);
  uint8_t tanks[4];memcpy(tanks,g_ram+0x1fb6,4);
  check(g_ram[0x1fd0]==reference->upgrades && (tanks[slot]&128) && (tanks[slot]&31)<filled,
      "actual menu consumption retains the real SubTank unlock");
  coop_acquired_subtank_stage_check(reference);
}
