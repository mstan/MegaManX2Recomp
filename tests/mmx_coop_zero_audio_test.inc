/* ZER-012: actual attack input, guest sound queue and existing APU trace. */
typedef struct CoopZeroAudioTrace {
  unsigned commands[256],frames;
  uint64_t ports,samples;
} CoopZeroAudioTrace;
static unsigned coop_zero_audio_missing;
static void coop_zero_audio_begin(CoopZeroAudioTrace *t) {
  memset(t,0,sizeof(*t));AudioTraceStats s;audio_trace_get_stats(&s);t->samples=s.produced;
  audio_trace_copy_port_events(0,0,NULL,NULL,&t->ports);
}
static void coop_zero_audio_frame(CoopZeroAudioTrace *t,unsigned input,unsigned zero) {
  for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;
  unsigned before=g_ram[0x9d3]&30;frame(input);unsigned after=g_ram[0x9d3]&30;
  for(unsigned i=before;i!=after;i=(i+2)&30) {
    unsigned command=g_ram[0x9a2+i],argument=g_ram[0x9a3+i];++t->commands[command];
    printf("Zero native sound request: roster=%u owner=%u frame=%u command=%02x argument=%02x slash=%u\n",coop_context.players[0].character,zero,t->frames,command,argument,coop_context.players[zero].zero_combat.slash);
  }
  ++t->frames;
}
static unsigned coop_zero_audio_finish(CoopZeroAudioTrace *t,unsigned zero,const char *label,bool capture) {
  AudioTraceStats end;audio_trace_get_stats(&end);uint64_t oldest,total;
  AudioTracePortEvent *events=malloc(AUDIO_TRACE_PORT_RING*sizeof(*events));
  check(events!=NULL,"actual Zero audio event buffer allocates");
  unsigned count=audio_trace_copy_port_events(t->ports,AUDIO_TRACE_PORT_RING,events,&oldest,&total);
  check(oldest<=t->ports && total-t->ports==count,"actual Zero audio trace retains every native port event");
  unsigned writes=0,applies=0,reads=0,commands=0;
  for(unsigned i=0;i<256;++i)commands+=t->commands[i];
  const char *prefix=getenv("MMX2_ZERO_AUDIO_PREFIX");check(prefix!=NULL,"actual Zero audio uses the existing evidence directory");
  char path[1024];snprintf(path,sizeof(path),"%s.roster%u-%s-ports.csv",prefix,coop_context.players[0].character,label);
  FILE *f=fopen(path,"w");check(f!=NULL,"actual Zero native audio history opens");fputs("sample,frame,type,port,value\n",f);
  for(unsigned i=0;i<count;++i) {
    AudioTracePortEvent *e=&events[i];fprintf(f,"%llu,%u,%u,%u,%u\n",(unsigned long long)(e->sample_idx-t->samples),e->frame,e->type,e->port,e->val);
    writes+=e->type==AUDIO_TRACE_EV_CPU_PORT_WRITE;applies+=e->type==AUDIO_TRACE_EV_CPU_PORT_APPLY;reads+=e->type==AUDIO_TRACE_EV_SPC_PORT_READ;
  }
  fclose(f);free(events);
  if(capture) {
    uint64_t start,samples;snprintf(path,sizeof(path),"%s.roster%u-%s.wav",prefix,coop_context.players[0].character,label);
    check(!audio_trace_dump_wav(path,(int64_t)t->samples,end.produced-t->samples,&start,&samples) && start==t->samples && samples==end.produced-start,"actual Zero audio interval retains its full native PCM");
  }
  printf("Zero native audio decision: roster=%u owner=%u phase=%s frames=%u commands=%u beam5=%u charge7D=%u stop3=%u saber7E=%u native_samples=%llu CPU_requests=%u applies=%u SPC_reads=%u\n",coop_context.players[0].character,zero,label,t->frames,commands,t->commands[5],t->commands[0x7d],t->commands[3],t->commands[0x7e],(unsigned long long)(end.produced-t->samples),writes,applies,reads);
  check(end.produced>t->samples,"actual native SPC/DSP emulation advances while output is muted");
  return commands;
}
static void coop_zero_audio_check(unsigned zero) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap),*ready=malloc(cap);
  check(source && ready,"actual Zero audio source buffers allocate");size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"actual Zero audio source saves");
  unsigned fire=SNES_PAD_Y<<(zero*12);CoopZeroAudioTrace t;X2ZeroCombat *z=&coop_context.players[zero].zero_combat;
  coop_zero_audio_begin(&t);for(unsigned tick=0;tick<201;++tick)coop_zero_audio_frame(&t,fire,zero);
  coop_zero_audio_finish(&t,zero,"charge",false);check(z->charge==201 && t.commands[0x7d]==1,"real Zero charging produces exactly one original imported X3 sound request");
  coop_zero_audio_begin(&t);unsigned emitted=0;
  for(unsigned tick=1;tick<=18;++tick){coop_zero_audio_frame(&t,0,zero);if(!emitted && z->fired)emitted=tick;}
  coop_zero_audio_finish(&t,zero,"beam1",false);check(emitted==8 && z->combo==1 && z->ready && t.commands[5]==1,"actual first Zero beam positively exercises original X3 native sound delivery at its original phase");
  coop_zero_audio_begin(&t);emitted=0;
  for(unsigned tick=1;tick<=29;++tick){coop_zero_audio_frame(&t,tick==1?fire:0,zero);if(!emitted && z->fired)emitted=tick;}
  coop_zero_audio_finish(&t,zero,"beam2",false);check(emitted==10 && z->combo==2 && z->ready && t.commands[5]==1,"actual second Zero beam positively exercises original X3 native sound delivery at its original phase");
  for(unsigned tick=0;tick<180 && (z->shot_mask || coop_hurt_body(zero)[0x7d]);++tick) {
    for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;frame(0);
  }
  check(!z->shot_mask && !coop_hurt_body(zero)[0x7d] && z->combo==2 && z->ready,"actual audio comparison reaches original saber readiness with retired beams");
  /* Reuse the qualified friendly-saber isolation: move actual harmful actors
   * away; do not supply a slash, damage, sound command or audio sample. */
  for(unsigned d=0xd18;d<0x1518;d+=64)if(g_ram[d] && g_ram[d+0x26])coop_place(g_ram+d,coop_word(g_ram+0x1e5d)+1024,coop_word(g_ram+d+8));
  for(unsigned tick=0;tick<4;++tick)frame(0);
  size_t rn=RtlSaveSnapshotToMemory(ready,cap);check(rn && z->combo==2 && z->ready,"actual idle/saber lanes save the identical native source");
  unsigned commands[2]={0};
  for(unsigned lane=0;lane<2;++lane) {
    check(RtlLoadSnapshotFromMemory(ready,rn),"idle/saber audio lane restores its original source");coop_zero_audio_begin(&t);
    unsigned active=0,tagged=0,geometry=0;
    for(unsigned tick=0;tick<56;++tick) {
      coop_zero_audio_frame(&t,lane && !tick?fire:0,zero);active+=z->slash!=0;
      if(z->projectile>=X2_COOP_SHOTS && z->projectile<X2_COOP_SHOTS+X2_COOP_SHOT_BYTES) {
        const uint8_t *p=coop_hurt_owned_shot(zero,z->projectile);
        tagged+=p[0] && coop_word(p+0x3e)==0x5a53;geometry+=p[0] && coop_word(p+0x20)!=0;
      }
    }
    commands[lane]=coop_zero_audio_finish(&t,zero,lane?"saber":"idle",true);
    check(t.commands[0x7e]==lane,"actual saber emits exactly one imported original X3 sound and idle emits none");
    printf("Zero actual saber audio geometry: roster=%u owner=%u lane=%u active=%u tagged=%u offensive=%u final_slash=%u commands=%u\n",coop_context.players[0].character,zero,lane,active,tagged,geometry,z->slash,commands[lane]);
    check(lane?(active && tagged && geometry && !z->slash):!active,"actual saber audio comparison witnesses real attack geometry and natural retirement");
  }
  if(!commands[0] && !commands[1])coop_zero_audio_missing|=1u<<coop_context.players[0].character;
  check(RtlLoadSnapshotFromMemory(source,n),"actual Zero audio check restores its untouched source");free(source);free(ready);
}
