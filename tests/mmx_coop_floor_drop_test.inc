/* OBJ-004/G020: actual native tile removal, then unrestricted player physics.
 * A single formation placement precedes the result; no ground/action/drop,
 * velocity, collision, landing or input-eligibility result is supplied. */
enum { COOP_DROP_STEPS=256,COOP_DROP_FORM=60 };
typedef struct CoopDropSample {uint16_t y,vy,acceleration,waterline;uint8_t ground,frac,action,physics,effect;} CoopDropSample;
typedef struct CoopDropEvents {unsigned mutation,loss,down,land,jump;} CoopDropEvents;
static CoopDropSample coop_drop_reference[3][COOP_DROP_STEPS];
static CoopDropEvents coop_drop_events[3];
static unsigned coop_drop_reference_roster,coop_drop_seen,coop_drop_bad;
static bool coop_drop_capture,coop_drop_stock;
static unsigned coop_drop_world_base;
static uint16_t coop_drop_gravity[COOP_DROP_STEPS][2],coop_drop_gravity_reference[3][COOP_DROP_STEPS];
static uint8_t coop_drop_gravity_seen[COOP_DROP_STEPS],coop_drop_gravity_reference_seen[3][COOP_DROP_STEPS];
static void coop_floor_drop_controller(CpuState *cpu,uint32_t pc) {
  if(!coop_drop_capture || (pc&65535)!=0x9430 || cpu->D!=X2_COOP_BODY)return;
  unsigned world=coop_world_updates-coop_drop_world_base;
  if(!world || world>COOP_DROP_STEPS)return;
  unsigned seat=coop_drop_stock?0:coop_context.current;
  coop_drop_gravity[world-1][seat]=(uint16_t)coop_word(g_ram+X2_COOP_BODY+0x1e);
  coop_drop_gravity_seen[world-1]|=(uint8_t)(1u<<seat);
}
static uint8_t *coop_drop_body(unsigned seat,bool stock) {return stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);}
static void coop_floor_drop_check(unsigned caster,bool stock) {
  bool prior_routing=X2CoopControllerRoutingEnabled();
  const size_t cap=2u*1024u*1024u;uint8_t *ready=malloc(cap);
  check(ready!=NULL,"native floor-drop source allocates");
  size_t n=RtlSaveSnapshotToMemory(ready,cap);check(n,"native floor-drop prepared source saves");
  unsigned roster=coop_context.players[0].character;
  if(stock)coop_drop_reference_roster=roster;
  else check(coop_drop_reference_roster==roster && coop_drop_events[0].land,"co-op drop reuses its actual original landing reference");
  for(unsigned mode=0;mode<3;++mode) {
    check(RtlLoadSnapshotFromMemory(ready,n),"native floor-drop trial restores identical intact terrain");
    /* The detached original otherwise uses its compiled controller, which
     * cannot publish the opcode-entry comparison used by this check. */
    if(stock)X2CoopControllerSetRoutingEnabled(true);
    unsigned seats=stock?1:2,lives=g_ram[0x1fb3],cell=coop_wheel_cell(1384,920),word=coop_word(g_ram+cell);
    unsigned jump_at=mode?coop_drop_events[0].land+(mode==2):0,formed=0,supported=0,replay_clear=0,replay_land=0;
    unsigned mismatches[2]={0},raw_gravity_diff[2]={0},last_y[2],air[2]={0};CoopDropEvents event[2]={{0}};
    uint16_t reserve[2][9];
    if(!stock)X2CoopContextCapture(&coop_context,g_ram);
    for(unsigned seat=0;seat<seats;++seat) {
      uint8_t *b=coop_drop_body(seat,stock);b[0x27]=(uint8_t)(128|(stock || seat==caster?5:9));b[0x28]=128;last_y[seat]=coop_word(b+8);
      const uint8_t *e=stock?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
      for(unsigned w=0;w<9;++w)reserve[seat][w]=coop_word(e+w*2)&0x3fff;
    }
    check(X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,1384,912)==0x34,"drop source has the actual intact native floor");
    memset(coop_drop_gravity_seen,0,sizeof(coop_drop_gravity_seen));
    coop_drop_world_base=coop_world_updates;coop_drop_stock=stock;coop_drop_capture=true;
    for(unsigned tick=0;tick<COOP_DROP_STEPS;++tick) {
      if(tick==COOP_DROP_FORM) {
        check(coop_word(g_ram+cell)==word,"one formation placement precedes actual native floor removal");
        for(unsigned seat=0;seat<seats;++seat) {
          uint8_t *b=coop_drop_body(seat,stock);
          check((b[0x2b]|b[0x2c])&4,"formation begins from genuinely grounded native bodies");
          coop_place(b,1384,895);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);b[4]=b[7]=0;
          unsigned top=!stock && coop_context.players[seat].character==X2_COOP_ZERO?26:18;
          for(int dy=-(int)top;dy<=16;++dy)for(int dx=-6;dx<=6;dx+=6) {
            int tile=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,1384+dx,895+dy);
            check(tile>=0 && tile<0x33,"actual formation has clear native standing geometry above the breakable floor");
          }
          last_y[seat]=895;
        }
        formed=1;
      }
      unsigned input=!tick?SNES_PAD_Y<<((stock?0:caster)*12):0;
      if(jump_at && tick+1==jump_at)for(unsigned seat=0;seat<seats;++seat)input|=SNES_PAD_B<<(seat*12);
      for(unsigned seat=0;seat<seats;++seat)coop_drop_body(seat,stock)[0x28]=128;
      coop_charged_native_frame(input,8);
      unsigned changed=coop_word(g_ram+cell)!=word;
      if(changed)check(coop_word(g_ram+cell)==(uint16_t)(word+1) && !X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,1384,912),"real floor removal has exactly the original descriptor increment and clear");
      bool both_supported=formed && !changed;
      for(unsigned seat=0;seat<seats;++seat) {
        const uint8_t *b=coop_drop_body(seat,stock);unsigned y=coop_word(b+8),ground=(b[0x2b]|b[0x2c])&4;
        CoopDropSample sample={(uint16_t)y,(uint16_t)coop_word(b+0x1c),(uint16_t)coop_word(b+0x1e),
            (uint16_t)coop_word(g_ram+0x1f40),(uint8_t)ground,b[7],b[2],b[0x68],b[0x87]};
        if(changed && !event[seat].mutation)event[seat].mutation=tick+1;
        if(changed && !ground) {air[seat]=1;if(!event[seat].loss)event[seat].loss=tick+1;}
        if(changed && y>895 && y>last_y[seat] && !event[seat].down)event[seat].down=tick+1;
        if(event[seat].down && air[seat] && ground && y>895 && !event[seat].land)event[seat].land=tick+1;
        if(jump_at && tick+1>=jump_at && (int16_t)sample.vy>0 && !ground && !event[seat].jump)event[seat].jump=tick+1;
        both_supported=both_supported && ground && y==895;
        if(stock)coop_drop_reference[mode][tick]=sample;
        else if(tick>=COOP_DROP_FORM+2) {
          const CoopDropSample *ref=&coop_drop_reference[mode][tick];
          if(sample.acceleration!=ref->acceleration && !raw_gravity_diff[seat]++)
            printf("Native floor-drop suspension gravity: roster=%u mode=%u seat=%u tick=%u acceleration=%04x/%04x; compare actual controller-entry samples separately\n",roster,mode,seat,tick+1,sample.acceleration,ref->acceleration);
          if(sample.y!=ref->y || sample.ground!=ref->ground || sample.frac!=ref->frac || sample.vy!=ref->vy) {
            if(!mismatches[seat])printf("Native floor-drop first difference: roster=%u mode=%u seat=%u tick=%u y=%u/%u ground=%u/%u vy=%04x/%04x frac=%u/%u action=%02x/%02x flags=%02x/%02x acceleration=%04x/%04x waterline=%04x/%04x physics=%02x/%02x effect=%02x/%02x\n",roster,mode,seat,tick+1,sample.y,ref->y,sample.ground,ref->ground,sample.vy,ref->vy,sample.frac,ref->frac,sample.action,ref->action,b[0x2b],b[0x2c],sample.acceleration,ref->acceleration,sample.waterline,ref->waterline,sample.physics,ref->physics,sample.effect,ref->effect);
            ++mismatches[seat];
          }
        }
        if((changed && tick<event[seat].mutation+3) || (event[seat].land && tick<event[seat].land+2) || (jump_at && tick+1>=jump_at && tick+1<=jump_at+2))
          printf("Native floor-drop boundary: stock=%u roster=%u mode=%u seat=%u tick=%u xy=%u,%u action=%02x/%02x ground=%02x/%02x vy=%04x frac=%u tile=%04x/%04x jump_at=%u\n",stock,roster,mode,seat,tick+1,coop_word(b+5),y,b[2],b[3],b[0x2b],b[0x2c],sample.vy,sample.frac,word,coop_word(g_ram+cell),jump_at);
        last_y[seat]=y;
      }
      supported+=both_supported;
      if(!stock && changed && !replay_clear) {unsigned world=coop_world_updates;coop_drop_capture=false;coop_combat_replay("actual floor removal with naturally moving players retains canonical rollback");coop_drop_capture=true;coop_world_updates=world;replay_clear=1;}
      if(!stock && event[caster].land && !replay_land) {unsigned world=coop_world_updates;coop_drop_capture=false;coop_combat_replay("actual post-collapse native landing retains canonical rollback");coop_drop_capture=true;coop_world_updates=world;replay_land=1;}
    }
    coop_drop_capture=false;
    /* The hardware deadline may stop before/after a native1E reset or its
     * later regional rewrite. Compare the field at the same controller
     * entry/world update instead. The final begun world may be incomplete;
     * every earlier update must have supplied both actual controller entries. */
    unsigned gravity_mismatch[2]={0};bool gravity_complete=true;
    for(unsigned tick=COOP_DROP_FORM+2;tick+1<COOP_DROP_STEPS;++tick) {
      if(coop_drop_gravity_seen[tick]!=(stock?1:3)) {gravity_complete=false;continue;}
      if(stock) {
        coop_drop_gravity_reference[mode][tick]=coop_drop_gravity[tick][0];
        coop_drop_gravity_reference_seen[mode][tick]=1;
      } else {
        if(!coop_drop_gravity_reference_seen[mode][tick]) {gravity_complete=false;continue;}
        for(unsigned seat=0;seat<2;++seat)if(coop_drop_gravity[tick][seat]!=coop_drop_gravity_reference[mode][tick]) {
          if(!gravity_mismatch[seat])printf("Native floor-drop controller gravity difference: roster=%u mode=%u seat=%u world=%u phase=089430 acceleration=%04x/%04x\n",roster,mode,seat,tick+1,coop_drop_gravity[tick][seat],coop_drop_gravity_reference[mode][tick]);
          ++gravity_mismatch[seat];
        }
      }
    }
    check(gravity_complete,"each completed floor-drop world has actual controller-entry gravity and its original comparison");
    check(formed && supported>=8,"native bodies genuinely stand together before the one-frame floor transition");
    if(!stock)X2CoopContextCapture(&coop_context,g_ram);
    bool resources=g_ram[0x1fb3]==lives;
    for(unsigned seat=0;seat<seats;++seat) {
      const uint8_t *b=coop_drop_body(seat,stock),*e=stock?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
      resources=resources && (b[0x27]&127)==(stock || seat==caster?5:9);
      for(unsigned w=0;w<9;++w)resources=resources && (coop_word(e+w*2)&0x3fff)==reserve[seat][w]-((stock || seat==caster) && w==3?0x100u:0u);
      printf("Native floor-drop decision: stock=%u roster=%u mode=%u seat=%u mutation=%u loss=%u down=%u land=%u jump_at=%u jump=%u mismatches=%u gravity_mismatches=%u raw_gravity_differences=%u supported=%u final=%u,%u lives=%u/%u resources=%u\n",stock,roster,mode,seat,event[seat].mutation,event[seat].loss,event[seat].down,event[seat].land,jump_at,event[seat].jump,mismatches[seat],gravity_mismatch[seat],raw_gravity_diff[seat],supported,coop_word(b+5),coop_word(b+8),g_ram[0x1fb3],lives,resources);
    }
    check(resources,"real floor-drop trials preserve injured HP, other reserves and team lives with one native Wheel debit");
    if(stock) {
      check(event[0].mutation && event[0].loss && event[0].down && (mode || event[0].land),"original native floor removal positively supplies real drop and landing");
      if(mode==2)check(event[0].jump,"original post-landing Jump is a positive native eligibility control");
      coop_drop_events[mode]=event[0];
    } else {
      bool match=replay_clear && (!coop_drop_events[mode].land || replay_land);
      for(unsigned seat=0;seat<2;++seat)match=match && !mismatches[seat] && !gravity_mismatch[seat] && event[seat].mutation==coop_drop_events[mode].mutation && event[seat].loss==coop_drop_events[mode].loss && event[seat].down==coop_drop_events[mode].down && event[seat].land==coop_drop_events[mode].land && event[seat].jump==coop_drop_events[mode].jump;
      if(!match)coop_drop_bad|=1u<<(roster*3+mode);coop_drop_seen|=1u<<(roster*3+mode);
    }
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"native floor-drop trials restore their prepared scene");
  if(stock)X2CoopControllerSetRoutingEnabled(prior_routing);
  free(ready);
}
