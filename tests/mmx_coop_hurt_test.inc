/* DMG-005: compare actual native hurt with the same detached stock body. */
typedef struct CoopHurtSample {
  uint8_t body[0x110];
} CoopHurtSample;
static uint8_t *coop_hurt_body(unsigned seat) {
  return seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
}
static void coop_hurt_check(const void *ready,size_t n,unsigned enemy) {
  const size_t cap=2u*1024u*1024u;uint8_t *prepared=malloc(cap);
  check(prepared!=NULL,"native hurt comparison snapshot allocates");
  /* Start with opposite contact sides, both seats, and actual teammate death.
   * No hurt action, immunity, knockback or visibility result is supplied. */
  for(unsigned victim=0;victim<2;++victim)for(unsigned fallen=0;fallen<2;++fallen)for(unsigned side=0;side<2;++side) {
    check(RtlLoadSnapshotFromMemory(ready,n),"native hurt case restores its loaded damaging enemy");
    unsigned other=victim^1,lives=g_ram[0x1fb3];
    for(unsigned tick=0;tick<32;++tick) {
      for(unsigned seat=0;seat<2;++seat) {
        uint8_t *b=coop_hurt_body(seat);coop_place(b,coop_word(g_ram+enemy+5)-80-seat*16,coop_word(g_ram+enemy+8));b[0x28]=128;
      }
      frame(0);
    }
    if(fallen) {
      coop_hurt_body(other)[0x27]=129;coop_hurt_body(other)[0x28]=0;
      unsigned tick=0;
      for(;tick<120 && coop_context.players[other].status==X2_COOP_ALIVE;++tick) {
        uint8_t *b=coop_hurt_body(other);coop_place(b,coop_word(g_ram+enemy+5),coop_word(g_ram+enemy+8));
        memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);frame(0);
      }
      check(tick<120 && coop_context.players[other].status==X2_COOP_FALLEN &&
          coop_context.players[victim].status==X2_COOP_ALIVE && g_ram[0x1fb3]==lives,
          "actual hostile contact supplies the teammate death before survivor hurt");
    }
    uint8_t *b=coop_hurt_body(victim);b[0x27]=(uint8_t)(128|g_ram[0x1fd1]);b[0x28]=0;
    coop_place(b,coop_word(g_ram+enemy+5)+(side?8:-8),coop_word(g_ram+enemy+8));
    memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
    X2CoopContextCapture(&coop_context,g_ram);
    uint8_t original_body[0x110];memcpy(original_body,b,sizeof(original_body));
    size_t size=RtlSaveSnapshotToMemory(prepared,cap);check(size!=0,"actual hurt prerequisite saves before contact");
    CoopHurtSample stock[144];unsigned start_hp=original_body[0x27]&127,hurt_at[2]={0},visible[2]={0},hidden[2]={0},motion[2]={0},hits[2]={0};
    uint8_t native_energy[18];
    unsigned initial_energy[2][18];for(unsigned seat=0;seat<2;++seat)for(unsigned i=0;i<18;++i)initial_energy[seat][i]=coop_context.players[seat].energy[i];
    for(unsigned lane=0;lane<2;++lane) {
      check(RtlLoadSnapshotFromMemory(prepared,size),"hurt lane restores the same pre-contact world");
      if(!lane) {
        check(X2CoopRuntimeDetach(),"hurt reference uses the original single-player controller");
        memcpy(g_ram+X2_COOP_BODY,original_body,sizeof(original_body));X2CoopControllerSetRoutingEnabled(true);
      }
      unsigned previous_hp=start_hp;
      for(unsigned tick=0;tick<144;++tick) {
        b=lane?coop_hurt_body(victim):g_ram+X2_COOP_BODY;
        if(tick>=100) {
          coop_place(b,coop_word(g_ram+enemy+5)+(side?8:-8),coop_word(g_ram+enemy+8));
          memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
        }
        frame(0);b=lane?coop_hurt_body(victim):g_ram+X2_COOP_BODY;
        if(!lane)memcpy(stock[tick].body,b,sizeof(stock[tick].body));
        else {
          static const unsigned fields[]={2,3,0x0e,0x27,0x28,0x30,0x6b,0x88,0x8a};
          for(unsigned i=0;i<sizeof(fields)/sizeof(*fields);++i)if(b[fields[i]]!=stock[tick].body[fields[i]]) {
            printf("native hurt mismatch: roster=%u victim=%u fallen=%u side=%u tick=%u field=%02x coop=%02x stock=%02x\n",
                coop_context.players[0].character,victim,fallen,side,tick,fields[i],b[fields[i]],stock[tick].body[fields[i]]);
            check(false,"co-op hurt actions, HP, immunity and flicker match native stock");
          }
          if(tick<12 && memcmp(b+0x1a,stock[tick].body+0x1a,4))check(false,"initial co-op hurt knockback velocity matches native stock");
        }
        if((b[0x27]&127)<previous_hp) {++hits[lane];if(!hurt_at[lane])hurt_at[lane]=tick+1;}
        previous_hp=b[0x27]&127;
        if(hurt_at[lane] && (b[0x28] || b[0x30] || b[0x6b])) {
          visible[lane]+=b[0xe]!=0;hidden[lane]+=b[0xe]==0;motion[lane]+=coop_word(b+0x1a)!=0;
        }
        if(lane && tick==8)coop_combat_replay("actual hurt immunity and knockback survive rollback");
      }
      if(!lane) {
        memcpy(native_energy,g_ram+X2_COOP_ENERGY,sizeof(native_energy));
        check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"hurt reference restores co-op attachment");
      }
    }
    printf("native hurt comparison: roster=%u victim=%u fallen=%u side=%u hit=%u/%u visible=%u/%u hidden=%u/%u motion=%u/%u hits=%u/%u lives=%u/%u\n",
        coop_context.players[0].character,victim,fallen,side,hurt_at[0],hurt_at[1],visible[0],visible[1],hidden[0],hidden[1],motion[0],motion[1],hits[0],hits[1],g_ram[0x1fb3],lives);
    check(hurt_at[0] && hurt_at[0]==hurt_at[1] && visible[0] && hidden[0] && motion[0] &&
        visible[0]==visible[1] && hidden[0]==hidden[1] && motion[0]==motion[1] && hits[0]>=2 && hits[0]==hits[1] && g_ram[0x1fb3]==lives,
        "either native hurt direction retains immunity, visible flicker, knockback and team lives after teammate death");
    for(unsigned seat=0;seat<2;++seat)for(unsigned i=0;i<18;++i)
      if(coop_context.players[seat].energy[i]!=(seat==victim?native_energy[i]:initial_energy[seat][i]))
        check(false,"native hurt retains the original recipient's energy response and preserves the other inventory");
  }
  check(RtlLoadSnapshotFromMemory(ready,n),"hurt comparison restores the untouched source world");free(prepared);
}
