/* WPN-002: compare each real charged buster against the same owner's solo
 * input, including every sampled native pose/upload and private picture. */
typedef struct CoopChargedSample {
  uint64_t picture,state;
  unsigned opaque,live;
} CoopChargedSample;
static unsigned coop_charged_pair_bad;
static CoopChargedSample coop_charged_sample(unsigned seat) {
  CoopChargedSample s={0};s.picture=shot_picture(seat,&s.opaque);
  s.state=UINT64_C(1469598103934665603);
  /* Native lifecycle, geometry, pose, tile and consumed directory. Exclude
   * unused bytes and unrelated scratch rather than treating them as art. */
  static const unsigned fields[]={0,1,2,3,5,6,8,9,10,0x10,0x11,0x16,0x17,0x18,0x1a,0x1b,0x1c,0x1d,0x20,0x21,0x31,0x32};
  for(unsigned slot=0;slot<9;++slot) {
    const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_SHOTS+slot*64:coop_context.players[seat].shots+slot*64;
    s.state=(s.state^b[0])*UINT64_C(1099511628211);if(!b[0])continue;++s.live;
    for(unsigned j=0;j<sizeof(fields)/sizeof(fields[0]);++j)s.state=(s.state^b[fields[j]])*UINT64_C(1099511628211);
  }
  return s;
}
static void coop_charged_pair_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap),*ready=malloc(cap);
  check(saved && ready,"charged-pair comparison allocates");size_t n=RtlSaveSnapshotToMemory(saved,cap);
  check(n,"charged-pair comparison saves the actual safe scene");
  static const unsigned holds[]={22,82,142,201,201};
  unsigned zero=coop_context.players[0].character==X2_COOP_ZERO?0:1;
  bool followup=getenv("MMX2_CHARGED_PAIR_FOLLOWUP")!=NULL;unsigned samples=followup?240:96;
  for(unsigned facing=0;facing<2;++facing)for(unsigned tier=0;tier<5;++tier) {
    if(followup && tier!=4)continue;
    check(RtlLoadSnapshotFromMemory(saved,n),"charged-pair tier restores the identical native scene");
    g_ram[0x1fd0]=(uint8_t)((g_ram[0x1fd0]&~2u)|(tier==4?2:0));
    for(unsigned seat=0;seat<2;++seat) {
      uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      check(!b[0x33],"charged-pair prerequisite uses native busters");
      b[0x69]=(uint8_t)((b[0x69]&191)|(facing?64:0));b[0x28]=128;
    }
    size_t rn=RtlSaveSnapshotToMemory(ready,cap);check(rn,"charged-pair facing and armor prerequisites save");
    CoopChargedSample expected[2][240];unsigned classes[2]={0},poses[2][128]={{0}};
    unsigned visible[2]={0},pending[2]={0},retired[2]={0},mismatches[2]={0};
    for(unsigned lane=0;lane<3;++lane) {
      check(RtlLoadSnapshotFromMemory(ready,rn),"charged-pair lane restores the same pre-input state");
      unsigned mask=lane==2?3:1u<<lane,input=0;
      for(unsigned seat=0;seat<2;++seat)if(mask&(1u<<seat))input|=SNES_PAD_Y<<(seat*12);
      for(unsigned tick=0;tick<holds[tier];++tick)frame(input);
      if(tier>=3 && (mask&(1u<<zero)))check(coop_context.players[zero].zero_combat.charge==201,
          "real held input reaches original Zero's full native charge");
      for(unsigned tick=0;tick<samples;++tick) {
        unsigned fire=tick==29 && tier>=3 && (mask&(1u<<zero))?SNES_PAD_Y<<(zero*12):0;
        if(followup && tick==29 && (mask&(1u<<(zero^1))))fire|=SNES_PAD_Y<<((zero^1)*12);
        frame(fire);
        for(unsigned seat=0;seat<2;++seat)if(mask&(1u<<seat)) {
          CoopChargedSample sample=coop_charged_sample(seat);
          if(lane<2)expected[seat][tick]=sample;
          else {
            const CoopChargedSample *e=&expected[seat][tick];
            unsigned different=sample.picture!=e->picture || sample.state!=e->state || sample.opaque!=e->opaque || sample.live!=e->live;
            if(different && !mismatches[seat])printf("Native charged-pair first mismatch: roster=%u facing=%u tier=%u seat=%u tick=%u live=%u/%u opaque=%u/%u picture=%016llx/%016llx state=%016llx/%016llx\n",
                coop_context.players[0].character,facing,tier,seat,tick,sample.live,e->live,sample.opaque,e->opaque,(unsigned long long)sample.picture,(unsigned long long)e->picture,(unsigned long long)sample.state,(unsigned long long)e->state);
            mismatches[seat]+=different;visible[seat]+=sample.opaque!=0;retired[seat]+=tick>samples-36 && !sample.live;
            for(unsigned slot=0;slot<9;++slot) {
              const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_SHOTS+slot*64:coop_context.players[seat].shots+slot*64;
              if(!b[0])continue;if(b[10]<32)classes[seat]|=1u<<b[10];
              poses[seat][b[0x17]&127]=1;pending[seat]+=(b[0x17]&128)!=0;
            }
          }
        }
        if(lane==2 && (tick==1 || tick==10 || tick==40))coop_combat_replay("simultaneous charged native busters and private art survive rollback");
      }
    }
    for(unsigned seat=0;seat<2;++seat) {
      unsigned count=0;for(unsigned p=0;p<128;++p)count+=poses[seat][p];
      printf("Native charged-pair decision: roster=%u facing=%u tier=%u hold=%u arms=%u seat=%u character=%u classes=%08x poses=%u pending=%u visible=%u retired=%u mismatches=%u\n",
          coop_context.players[0].character,facing,tier,holds[tier],tier==4,seat,coop_context.players[seat].character,classes[seat],count,pending[seat],visible[seat],retired[seat],mismatches[seat]);
      check(classes[seat] && count && visible[seat] && retired[seat],"charged-pair comparison witnesses real native emission, visible poses and retirement");
      if(mismatches[seat])coop_charged_pair_bad|=1u<<(coop_context.players[0].character*2+seat);
    }
  }
  check(RtlLoadSnapshotFromMemory(saved,n),"charged-pair comparison restores the untouched source");free(saved);free(ready);
}
