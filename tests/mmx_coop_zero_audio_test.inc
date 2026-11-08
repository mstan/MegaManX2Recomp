/* ZER-012: actual attack input, guest sound queue and existing APU trace. */
#include "x2_zero_audio.h"
#include "snes/apu.h"
typedef struct CoopZeroAudioTrace {
  unsigned commands[256],arguments[256],spc_commands[256],applied_commands[256],frames;
  uint64_t ports,samples,sample_end;
} CoopZeroAudioTrace;
static unsigned coop_zero_audio_missing,coop_zero_audio_overlap_seen;
static void coop_zero_audio_begin(CoopZeroAudioTrace *t) {
  memset(t,0,sizeof(*t));AudioTraceStats s;audio_trace_get_stats(&s);t->samples=s.produced;
  audio_trace_copy_port_events(0,0,NULL,NULL,&t->ports);
}
static void coop_zero_audio_frame(CoopZeroAudioTrace *t,unsigned input,unsigned zero) {
  for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;
  unsigned before=g_ram[0x9d3]&30;frame(input);unsigned after=g_ram[0x9d3]&30;
  for(unsigned i=before;i!=after;i=(i+2)&30) {
    unsigned command=g_ram[0x9a2+i],argument=g_ram[0x9a3+i];++t->commands[command];t->arguments[command]=argument;
    printf("Zero native sound request: roster=%u owner=%u frame=%u command=%02x argument=%02x slash=%u\n",coop_context.players[0].character,zero,t->frames,command,argument,coop_context.players[zero].zero_combat.slash);
  }
  ++t->frames;
}
static unsigned coop_zero_audio_finish(CoopZeroAudioTrace *t,unsigned zero,const char *label,bool capture) {
  AudioTraceStats end;audio_trace_get_stats(&end);uint64_t oldest,total;
  if(t->sample_end)end.produced=t->sample_end;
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
    if(e->type==AUDIO_TRACE_EV_SPC_PORT_READ && !e->port)++t->spc_commands[e->val];
    if(e->type==AUDIO_TRACE_EV_CPU_PORT_APPLY && !e->port)++t->applied_commands[e->val];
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
typedef struct CoopChargeVoice {unsigned source,gain,pitch;int left,right;} CoopChargeVoice;
static CoopChargeVoice coop_zero_charge_voice(void) {
  RtlApuLock();const DspChannel *v=&g_snes->apu->dsp->channel[0];
  CoopChargeVoice out={v->srcn,v->gain,v->pitch,v->volumeL,v->volumeR};RtlApuUnlock();return out;
}
typedef struct CoopChargeCompound {
  Apu *reference;
  ApuPortWrite writes[APU_PORT_QUEUE_LEN];
  uint64_t clocks[96];
  CoopChargeVoice voices[96];
  uint32_t tail,count;
} CoopChargeCompound;
static CoopChargeCompound *coop_zero_charge_compound_begin(CoopZeroAudioTrace *t) {
  CoopChargeCompound *c=calloc(1,sizeof(*c));check(c!=NULL,"native compound audio comparison allocates");
  RtlApuLock();Apu *live=g_snes->apu,*a=apu_init();
  check(a && !live->dsp->shadow && !live->dsp->output_filter && !a->dsp->shadow && !a->dsp->output_filter,
      "compound reference snapshots the actual original native SPC/DSP without output replacements");
  /* Existing private probe snapshot pattern: retain every real driver, BRR,
   * timer, envelope and queue field; only rebind the new allocation's pointers. */
  Spc *spc=a->spc;Dsp *dsp=a->dsp;*a=*live;a->spc=spc;a->dsp=dsp;
  *spc=*live->spc;spc->apu=a;*dsp=*live->dsp;dsp->apu_ram=a->ram;
  c->reference=a;c->tail=live->portQTail;audio_trace_sample_clocks(&t->samples,NULL);RtlApuUnlock();return c;
}
static void coop_zero_charge_compound_frame(CoopChargeCompound *c,CoopZeroAudioTrace *t,unsigned tick) {
  RtlApuLock();const Apu *live=g_snes->apu;
  unsigned count=live->portQTail-c->tail;
  if(tick>=96 || count>APU_PORT_QUEUE_LEN || count>APU_PORT_QUEUE_LEN-c->count)
    check(false,"native compound interval retains every actual queued port write");
  while(c->tail!=live->portQTail)c->writes[c->count++]=live->portQueue[c->tail++&(APU_PORT_QUEUE_LEN-1)];
  c->clocks[tick]=live->portClock;const DspChannel *v=&live->dsp->channel[0];
  c->voices[tick]=(CoopChargeVoice){v->srcn,v->gain,v->pitch,v->volumeL,v->volumeR};
  audio_trace_sample_clocks(&t->sample_end,NULL);RtlApuUnlock();
}
static unsigned coop_zero_charge_compound_finish(CoopChargeCompound *c,unsigned frames,unsigned roster,const char *label) {
  const char *prefix=getenv("MMX2_ZERO_AUDIO_PREFIX");char path[1024];
  snprintf(path,sizeof(path),"%s.roster%u-%s.wav",prefix,roster,label);
  FILE *f=fopen(path,"rb");check(f && !fseek(f,0,SEEK_END),"compound reference opens the retained actual native PCM");
  long bytes=ftell(f);check(bytes>=44 && !((bytes-44)&3) && !fseek(f,44,SEEK_SET),"compound PCM retains its existing native stereo WAV layout");
  size_t samples=(size_t)(bytes-44)/4;int16_t *actual=malloc(samples*4),*expected=malloc(samples*4);
  check(actual && expected && fread(actual,4,samples,f)==samples,"compound comparison retains all actual native samples");fclose(f);
  RtlApuLock();extern uint64_t g_apu_timer0_total_ticks;uint64_t ticks=g_apu_timer0_total_ticks;
  Apu *a=c->reference;
  check(c->count<=APU_PORT_QUEUE_LEN-apu_portQueueDepth(a),"compound input replay fits the existing native port queue");
  for(unsigned i=0;i<c->count;++i)a->portQueue[a->portQTail++&(APU_PORT_QUEUE_LEN-1)]=c->writes[i];
  dsp_trimSamples(a->dsp,0);size_t produced=0;unsigned voices=0,charge=0,finite=0;
  for(unsigned tick=0;tick<frames;++tick) {
    if(c->clocks[tick]<a->portClock || c->clocks[tick]-a->portClock>UINT32_MAX)
      check(false,"compound reference advances to the exact actual native APU clock");
    apu_runCycles(a,(uint32_t)(c->clocks[tick]-a->portClock));
    const DspChannel *v=&a->dsp->channel[0];const CoopChargeVoice *seen=&c->voices[tick];
    voices+=seen->source==v->srcn && seen->gain==v->gain && seen->pitch==v->pitch && seen->left==v->volumeL && seen->right==v->volumeR;
    charge+=v->gain && v->srcn==0x16;finite+=v->gain && v->srcn!=0x16;
    unsigned n=dsp_available(a->dsp);if(n>samples-produced)check(false,"original compound driver produces only the actual native sample interval");
    if(dsp_getSamples(a->dsp,expected+produced*2,n)!=n)check(false,"original compound driver retains every native output sample");produced+=n;
  }
  g_apu_timer0_total_ticks=ticks;RtlApuUnlock();
  printf("Actual native charge priority: roster=%u phase=%s writes=%u exact_voices=%u/%u charge_frames=%u finite_frames=%u exact_PCM=%u samples=%zu\n",
      roster,label,c->count,voices,frames,charge,finite,(unsigned)(produced==samples && !memcmp(actual,expected,samples*4)),samples);
  check(voices==frames && produced==samples && !memcmp(actual,expected,samples*4),
      "all actual compound voice states and complete PCM match the original driver at exact native port phases and pans");
  apu_free(a);free(actual);free(expected);free(c);return voices;
}
static void coop_zero_charge_reference(unsigned command,unsigned pan,CoopChargeVoice *out,unsigned *low,unsigned *high) {
  /* The reference owns a separate original APU. Keep its diagnostic timer
   * ticks out of the running game's global clock; all real game SPC/DSP
   * state stays untouched. Trace recording begins after this interval. */
  extern uint64_t g_apu_timer0_total_ticks;RtlApuLock();uint64_t ticks=g_apu_timer0_total_ticks;
  Apu *a=apu_init();check(a && X2ZeroAudioPrepareOriginal(a,g_snes->cart->rom,g_snes->cart->romImageSize) &&
      X2ZeroAudioInstall(a,X2ZeroAssetsSoundData(coop_zero_assets)),"overlap reference reuses original IPL/driver/BRR and exact imported cue");
  apu_writePortNow(a,1,(uint8_t)pan);apu_writePortNow(a,0,(uint8_t)command);dsp_trimSamples(a->dsp,0);
  *low=~0u;*high=0;int16_t sample[2];bool produced=true;
  for(unsigned i=0;i<64080;++i) {
    while(a->dsp->sampleWrite==a->dsp->sampleRead)apu_runCycles(a,32);
    if(dsp_getSamples(a->dsp,sample,1)!=1) {produced=false;break;}
    if(i>=16020) {unsigned pitch=a->dsp->channel[0].pitch;if(pitch<*low)*low=pitch;if(pitch>*high)*high=pitch;}
  }
  check(produced,"original charge reference produces its full actual native sample interval");
  const DspChannel *v=&a->dsp->channel[0];*out=(CoopChargeVoice){v->srcn,v->gain,v->pitch,v->volumeL,v->volumeR};
  check(out->gain && out->source==0x16,"original charge reference identifies its actual active native DSP voice");
  apu_free(a);g_apu_timer0_total_ticks=ticks;RtlApuUnlock();
}
static unsigned coop_zero_audio_pan(unsigned seat) {
  int dx=(int)coop_word(coop_hurt_body(seat)+5)-((int)coop_word(g_ram+0x1e5d)+128);
  int pan=dx>=0?dx/2:-((-dx+1)/2);if(pan>127)pan=127;if(pan< -127)pan=-127;return(uint8_t)pan;
}
static bool coop_zero_audio_charging(unsigned seat) {
  const uint8_t *b=coop_hurt_body(seat);
  if(coop_context.players[seat].character==X2_COOP_ZERO && !b[0x33])
    return coop_context.players[seat].zero_combat.charge>=21 && (b[0x87]&64);
  /* Original X's02 cue enters native58=04 at57=14. Its own clock/phase,
   * rather than Zero's imported87:40 presenter flag, identifies the hold. */
  return b[0x57]>=20 && b[0x58]>=4 && b[0x58]<=10 && !(b[0x58]&1);
}
static void coop_zero_audio_overlap(unsigned zero) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);check(saved!=NULL,"charge overlap snapshot allocates");
  /* Actual weapon-cycle cancellation needs one owned special weapon. Keep
   * this inventory prerequisite inside the disposable restored fixture. */
  g_ram[X2_COOP_ENERGY]=0;g_ram[X2_COOP_ENERGY+1]=0xdc;
  /* Native inventory high bits stay shared in WRAM; private context meters
   * contain only the six-bit amount, as ContextCapture stores it. */
  for(unsigned p=0;p<2;++p) {coop_context.players[p].energy[0]=0;coop_context.players[p].energy[1]=0x1c;}
  for(unsigned d=0xd18;d<0x1518;d+=64)if(g_ram[d] && g_ram[d+0x26])coop_place(g_ram+d,coop_word(g_ram+0x1e5d)+1024,coop_word(g_ram+d+8));
  /* Separate through real input so the native pan reference observes two
   * genuinely distinct sources before either charge begins. */
  unsigned separation_updates=0;
  for(;separation_updates<32 &&
      abs((int)coop_word(coop_hurt_body(0)+5)-(int)coop_word(coop_hurt_body(1)+5))<32;++separation_updates) {
    for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;
    frame(SNES_PAD_RIGHT<<12);
  }
  for(unsigned tick=0;tick<4;++tick) {
    for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;
    frame(0);
  }
  printf("Actual charge overlap source: roster=%u movement_updates=%u positions=%u/%u weapons=%u/%u\n",
      coop_context.players[0].character,separation_updates,coop_word(coop_hurt_body(0)+5),
      coop_word(coop_hurt_body(1)+5),coop_hurt_body(0)[0x33],coop_hurt_body(1)[0x33]);
  check(!coop_hurt_body(0)[0x33] && !coop_hurt_body(1)[0x33] &&
      abs((int)coop_word(coop_hurt_body(0)+5)-(int)coop_word(coop_hurt_body(1)+5))>=16,
      "overlap source has actual busters and distinct existing native positions");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n,"original separated charge source saves");
  for(unsigned order=0;order<2;++order)for(unsigned stop=0;stop<2;++stop)for(unsigned cancel=0;cancel<2;++cancel) {
    check(RtlLoadSnapshotFromMemory(saved,n),"overlap case restores exact native bodies and sound driver");
    unsigned remain=stop^1,both=SNES_PAD_Y|(SNES_PAD_Y<<12),held=SNES_PAD_Y<<(remain*12);
    CoopZeroAudioTrace t;coop_zero_audio_begin(&t);
    for(unsigned tick=0;tick<32;++tick)coop_zero_audio_frame(&t,SNES_PAD_Y<<(order*12),zero);
    for(unsigned tick=0;tick<32;++tick)coop_zero_audio_frame(&t,both,zero);
    char label[96];snprintf(label,sizeof(label),"overlap-order%u-stop%u-cancel%u-start",order,stop,cancel);
    coop_zero_audio_finish(&t,zero,label,false);
    printf("Actual overlap native charge ownership: roster=%u order=%u flags=%02x/%02x clocks=%u/%u phases=%u/%u Zero_charge=%u cues02=%u/7D=%u\n",
        coop_context.players[0].character,order,coop_hurt_body(0)[0x87],coop_hurt_body(1)[0x87],
        coop_hurt_body(0)[0x57],coop_hurt_body(1)[0x57],coop_hurt_body(0)[0x58],coop_hurt_body(1)[0x58],
        coop_context.players[zero].zero_combat.charge,t.commands[2],t.commands[0x7d]);
    check(t.commands[2]==1 && t.commands[0x7d]==1 &&
        coop_zero_audio_charging(0) && coop_zero_audio_charging(1),
        "both actual charging inputs emit their original cues and retain private native charge ownership");
    unsigned command=remain==zero?0x7d:2,pan=coop_zero_audio_pan(remain),release_pan=coop_zero_audio_pan(stop),low,high;CoopChargeVoice reference;
    unsigned latest=order^1;
    coop_zero_charge_reference(latest==zero?0x7d:2,coop_zero_audio_pan(latest),&reference,&low,&high);
    CoopChargeVoice initial=coop_zero_charge_voice();
    check(initial.gain && initial.source==reference.source && initial.left==reference.left && initial.right==reference.right && initial.pitch>=low && initial.pitch<=high,
        "actual pre-release charge is audible at its original cue pitch and latest owner's native source pan");
    coop_zero_audio_begin(&t);CoopChargeCompound *compound=coop_zero_charge_compound_begin(&t);
    unsigned audible=0;bool retained=true;
    for(unsigned tick=0;tick<96;++tick) {
      unsigned input=held;if(cancel && !tick)input|=(SNES_PAD_Y|SNES_PAD_R)<<(stop*12);
      coop_zero_audio_frame(&t,input,zero);
      coop_zero_charge_compound_frame(compound,&t,tick);
      if(tick==3)check(!coop_zero_audio_charging(stop) &&
          (!cancel || coop_hurt_body(stop)[0x33]),"actual release or native weapon-cycle clears only the tested charge");
      if(tick>=48) {
        CoopChargeVoice voice=coop_zero_charge_voice();audible+=voice.gain && voice.source==reference.source;
      }
      retained=retained && coop_zero_audio_charging(remain);
    }
    snprintf(label,sizeof(label),"overlap-order%u-stop%u-cancel%u-remain",order,stop,cancel);coop_zero_audio_finish(&t,zero,label,true);
    check((!t.commands[1] || t.arguments[1]==release_pan) && (!t.commands[4] || t.arguments[4]==release_pan) &&
        (!t.commands[5] || t.arguments[5]==release_pan),"actual native release shot cues retain the released player's source pan");
    unsigned correct=coop_zero_charge_compound_finish(compound,96,coop_context.players[0].character,label);
    printf("Actual charge overlap: roster=%u order=%u stopped=%u cancel=%u remain=%u cue=%02x pan=%02x requests=%u SPC_reads=%u stop3=%u native_voice=%u/%u reference=%02x/%d:%d pitch=%u..%u\n",
        coop_context.players[0].character,order,stop,cancel,remain,command,pan,t.commands[command],t.spc_commands[command],t.commands[3],audible,correct,reference.source,reference.left,reference.right,low,high);
    check(retained && t.commands[command]==1 && t.arguments[command]==pan && t.applied_commands[command] &&
        (remain!=order || t.spc_commands[command]) && !t.commands[3] && correct==96,
        "one player's stop transfers the correct original cue/source pan and preserves actual native release-sound priority with the partner still charging");
    if(!order && !stop && !cancel)coop_combat_replay("actual surviving charge and native audio ownership retain canonical rollback");
    coop_zero_audio_begin(&t);for(unsigned tick=0;tick<48;++tick)coop_zero_audio_frame(&t,0,zero);
    snprintf(label,sizeof(label),"overlap-order%u-stop%u-cancel%u-last-release",order,stop,cancel);coop_zero_audio_finish(&t,zero,label,true);
    check(t.commands[3] && !coop_zero_audio_charging(remain),"last actual release retains the original stop03 and clears native charging");
  }
  /* Both mapped Fire inputs release in one world update: no partner cue may
   * be synthesized from an earlier controller pass's stale body flag. */
  check(RtlLoadSnapshotFromMemory(saved,n),"simultaneous release restores exact native source");CoopZeroAudioTrace t;coop_zero_audio_begin(&t);
  for(unsigned tick=0;tick<40;++tick)coop_zero_audio_frame(&t,SNES_PAD_Y|(SNES_PAD_Y<<12),zero);
  coop_zero_audio_begin(&t);for(unsigned tick=0;tick<48;++tick)coop_zero_audio_frame(&t,0,zero);
  coop_zero_audio_finish(&t,zero,"overlap-simultaneous-release",true);
  check(t.commands[3] && !t.commands[2] && !t.commands[0x7d] &&
      !coop_zero_audio_charging(0) && !coop_zero_audio_charging(1),
      "simultaneous real release sends native stop without restarting either original charge cue");
  coop_zero_audio_overlap_seen|=1u<<coop_context.players[0].character;free(saved);
}
static void coop_zero_audio_check(unsigned zero) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap),*ready=malloc(cap);
  check(source && ready,"actual Zero audio source buffers allocate");size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"actual Zero audio source saves");
  if(getenv("MMX2_ZERO_AUDIO_OVERLAP")) {
    coop_zero_audio_overlap(zero);check(RtlLoadSnapshotFromMemory(source,n),"charge overlap restores its original unmodified gameplay");free(source);free(ready);return;
  }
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
