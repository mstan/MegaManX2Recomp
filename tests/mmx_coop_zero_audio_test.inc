/* ZER-012: actual attack input, guest sound queue and existing APU trace. */
#include "x2_zero_audio.h"
#include "snes/apu.h"
typedef struct CoopZeroAudioTrace {
  unsigned commands[256],arguments[256],spc_commands[256],applied_commands[256],frames;
  uint64_t ports,samples,sample_end;
} CoopZeroAudioTrace;
static unsigned coop_zero_audio_missing,coop_zero_audio_overlap_seen,coop_zero_audio_movement_seen;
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
typedef struct CoopChargeCompound {
  Apu *reference;
  ApuPortWrite writes[APU_PORT_QUEUE_LEN];
  uint64_t clocks[160];
  CoopChargeVoice voices[160][8];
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
  if(tick>=160 || count>APU_PORT_QUEUE_LEN || count>APU_PORT_QUEUE_LEN-c->count)
    check(false,"native compound interval retains every actual queued port write");
  while(c->tail!=live->portQTail)c->writes[c->count++]=live->portQueue[c->tail++&(APU_PORT_QUEUE_LEN-1)];
  c->clocks[tick]=live->portClock;
  for(unsigned i=0;i<8;++i) {
    const DspChannel *v=&live->dsp->channel[i];
    c->voices[tick][i]=(CoopChargeVoice){v->srcn,v->gain,v->pitch,v->volumeL,v->volumeR};
  }
  audio_trace_sample_clocks(&t->sample_end,NULL);RtlApuUnlock();
}
static unsigned coop_zero_charge_compound_finish(CoopChargeCompound *c,unsigned frames,unsigned roster,const char *start_label,const char *label) {
  const char *prefix=getenv("MMX2_ZERO_AUDIO_PREFIX");char path[1024];
  const char *parts[]={start_label,label};FILE *files[2];size_t counts[2],samples=0;
  /* Save each existing phase before SMALL history can evict it, then compare
   * their contiguous PCM against one reference starting before either cue. */
  for(unsigned i=0;i<2;++i) {
    snprintf(path,sizeof(path),"%s.roster%u-%s.wav",prefix,roster,parts[i]);
    files[i]=fopen(path,"rb");check(files[i] && !fseek(files[i],0,SEEK_END),"compound reference opens the retained actual native PCM phase");
    long bytes=ftell(files[i]);check(bytes>=44 && !((bytes-44)&3) && !fseek(files[i],44,SEEK_SET),"compound PCM retains its existing native stereo WAV layout");
    counts[i]=(size_t)(bytes-44)/4;samples+=counts[i];
  }
  int16_t *actual=malloc(samples*4),*expected=malloc(samples*4);check(actual && expected,"compound comparison retains both actual native PCM phases");
  for(unsigned i=0,offset=0;i<2;++i) {
    check(fread(actual+offset*2,4,counts[i],files[i])==counts[i],"compound comparison reads every actual native sample");
    offset+=(unsigned)counts[i];fclose(files[i]);
  }
  RtlApuLock();extern uint64_t g_apu_timer0_total_ticks;uint64_t ticks=g_apu_timer0_total_ticks;
  Apu *a=c->reference;
  check(c->count<=APU_PORT_QUEUE_LEN-apu_portQueueDepth(a),"compound input replay fits the existing native port queue");
  for(unsigned i=0;i<c->count;++i)a->portQueue[a->portQTail++&(APU_PORT_QUEUE_LEN-1)]=c->writes[i];
  dsp_trimSamples(a->dsp,0);size_t produced=0;unsigned voices=0,charge=0,finite=0,precharge=0;
  for(unsigned tick=0;tick<frames;++tick) {
    if(c->clocks[tick]<a->portClock || c->clocks[tick]-a->portClock>UINT32_MAX)
      check(false,"compound reference advances to the exact actual native APU clock");
    apu_runCycles(a,(uint32_t)(c->clocks[tick]-a->portClock));
    bool same_voices=true,charging=false,other=false;
    for(unsigned i=0;i<8;++i) {
      const DspChannel *v=&a->dsp->channel[i];const CoopChargeVoice *seen=&c->voices[tick][i];
      same_voices=same_voices && seen->source==v->srcn && seen->gain==v->gain && seen->pitch==v->pitch && seen->left==v->volumeL && seen->right==v->volumeR;
      charging=charging || (v->gain && v->srcn==0x16);other=other || (v->gain && v->srcn!=0x16);
    }
    voices+=same_voices;charge+=charging;finite+=other;precharge+=tick<64 && charging;
    unsigned n=dsp_available(a->dsp);if(n>samples-produced)check(false,"original compound driver produces only the actual native sample interval");
    if(dsp_getSamples(a->dsp,expected+produced*2,n)!=n)check(false,"original compound driver retains every native output sample");produced+=n;
  }
  g_apu_timer0_total_ticks=ticks;RtlApuUnlock();
  printf("Actual native charge priority: roster=%u phase=%s writes=%u exact_voice_frames=%u/%u precharge_frames=%u charge_frames=%u other_frames=%u exact_PCM=%u samples=%zu\n",
      roster,label,c->count,voices,frames,precharge,charge,finite,(unsigned)(produced==samples && !memcmp(actual,expected,samples*4)),samples);
  check(precharge && voices==frames && produced==samples && !memcmp(actual,expected,samples*4),
      "all actual compound voice states and complete PCM match the original driver at exact native port phases and pans");
  apu_free(a);free(actual);free(expected);free(c);return voices;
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
static struct {
  bool active,stock;
  unsigned owner,pending,pan,s,pc,positioned,requests[4],queued[4];
} coop_movement_sound;
static void coop_zero_movement_sound(CpuState *cpu,uint32_t pc) {
  if(!coop_movement_sound.active || cpu->D!=X2_COOP_BODY)return;
  unsigned at=pc&0x7fffff;
  if(at==0x008550) {
    if(!coop_movement_sound.stock && coop_context.current!=coop_movement_sound.owner)return;
    /* Movement callers can be compiled: their interior JSLs do not invoke
     * opcode observers. The already routed8549 gateway has executed real
     * PHX/PHY/PHP. Read its genuine JSL return frame, using the saved caller
     * X width, without changing either execution tier or the stack. */
    unsigned s=cpu->S;if(s+8>=0x2000)return;
    unsigned p=g_ram[s+1],offset=(p&16)?4:6;
    unsigned caller=((unsigned)g_ram[s+offset+2]<<16)|(uint16_t)(coop_word(g_ram+s+offset)-3);
    unsigned source=caller&0x7fffff,cue=source==0x08be6f?7:
        source==0x08983b || source==0x089aa3?8:
        source==0x08998f || source==0x089a37?9:
        source==0x089c81 || source==0x089d12?10:0;
    if(!cue)return;
    if(cue==7)check(g_ram[X2_COOP_BODY+0x5b]==1 && !g_ram[X2_COOP_BODY+0x8e] &&
        g_ram[X2_COOP_BODY+0x8f] && !(g_ram[0x9cc]&15),
        "original07 caller positively witnesses pending charged-shot readiness at the native world phase");
    size_t rom=((caller>>16)&127)*32768u+(caller&32767);
    const uint8_t *bytes=g_snes->cart->rom;size_t size=g_snes->cart->romImageSize;
    check(rom>=2 && rom+4<=size && bytes[rom-2]==0xa9 && bytes[rom-1]==cue &&
        bytes[rom]==0x22 && bytes[rom+1]==0x49 && bytes[rom+2]==0x85 && !bytes[rom+3] &&
        (p&32) && (cpu->A&255)==cue && !coop_movement_sound.pending,
        "actual movement caller owns the original native cue and phase");
    coop_movement_sound.pending=cue;coop_movement_sound.s=s;coop_movement_sound.pc=source;
    coop_movement_sound.pan=coop_movement_sound.stock?0:coop_zero_audio_pan(coop_movement_sound.owner);
    if(!coop_movement_sound.requests[cue-7]++)printf("Actual movement cue phase: stock=%u owner=%u caller=%06x cue=%02x action=%02x/%02x xy=%u,%u pan=%02x\n",
        coop_movement_sound.stock,coop_movement_sound.owner,source,cue,g_ram[X2_COOP_BODY+2],g_ram[X2_COOP_BODY+3],
        coop_word(g_ram+X2_COOP_BODY+5),coop_word(g_ram+X2_COOP_BODY+8),coop_movement_sound.pan);
    check((cpu->A&255)==coop_movement_sound.pending && (cpu->Y&255)==coop_movement_sound.pan &&
        (coop_movement_sound.stock || coop_context.current==coop_movement_sound.owner),
        "original movement cue reaches the native queue gateway with its actual owner and intended pan");
  } else if(at==0x00855c && coop_movement_sound.pending && cpu->S==coop_movement_sound.s) {
    unsigned i=cpu->X;
    check(i<=30 && !(i&1) && g_ram[0x9a2+i]==coop_movement_sound.pending && g_ram[0x9a3+i]==coop_movement_sound.pan,
        "actual native instructions write the movement cue and source pan into the guest sound queue");
    ++coop_movement_sound.queued[coop_movement_sound.pending-7];coop_movement_sound.positioned+=coop_movement_sound.pan!=0;coop_movement_sound.pending=0;
  }
}
static void coop_zero_audio_movement(unsigned zero) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"movement audio reuses an isolated current native source");size_t n=RtlSaveSnapshotToMemory(saved,cap);
  check(n,"movement audio source saves");
  /* Original X3 DP09D8 uses01:802B, the identical centered queue gateway:
   * 04:8470/8852=08 jump,85D5/86A0=09 ground contact,8A3A=0A dash entry.
   * X2's matching9C70 installs action14's0375 velocity/B045 dash box; its
   * 9A37 landing09 explicitly requires ground bit5E:04. Neither is a wall
   * prerequisite. AF62/BE6F's07 belongs to the charged-shot/readiness flash
   * path, qualified separately. Resource0 driver/resource2 samples and whole
   * 07/08/09/0A sequences match after eight header relocations; the existing
   * offline native-SPC compare mode qualifies their actual waveforms. */
  static const uint32_t sites[]={0x008550,0x00855c};
  for(unsigned i=0;i<sizeof(sites)/sizeof(sites[0]);++i)
    check(interp_bridge_add_pre_opcode_hook(sites[i],coop_zero_movement_sound),"movement audio reuses an actual native cue/queue boundary");
  unsigned masks[2]={0},landings[2]={0};
  for(unsigned lane=0;lane<2;++lane) {
    check(RtlLoadSnapshotFromMemory(saved,n),"movement audio restores the same real terrain and bodies");
    bool stock=lane==0;unsigned owner=stock?(zero^1):zero;
    if(stock) {
      check(X2CoopContextSelect(&coop_context,g_ram,owner),"movement audio original control selects native X");coop_context.anchor=(uint8_t)owner;
      check(X2CoopRuntimeDetach(),"movement audio original positive runs without a second player");X2CoopControllerSetRoutingEnabled(true);
    }
    memset(&coop_movement_sound,0,sizeof(coop_movement_sound));coop_movement_sound.active=true;coop_movement_sound.stock=stock;coop_movement_sound.owner=owner;
    unsigned reads[4]={0},air=0,dash=0;CoopZeroAudioTrace t;coop_zero_audio_begin(&t);
    const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(owner);bool grounded=(b[0x2b]&4)!=0;
    for(unsigned tick=0;tick<240;++tick) {
      unsigned input=coop_zero_movement_input(tick);coop_zero_audio_frame(&t,stock?input:input<<(owner*12),owner);
      b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(owner);bool now=(b[0x2b]&4)!=0;
      air+=!now;dash+=now && abs((int16_t)coop_word(b+0x1a))>=0x300;landings[lane]+=!grounded && now;grounded=now;
      if((tick+1)%80==0) {
        char label[80];snprintf(label,sizeof(label),"movement-%s-part%u",stock?"original":"Zero",tick/80);
        coop_zero_audio_finish(&t,owner,label,true);for(unsigned i=0;i<4;++i)reads[i]+=t.spc_commands[i+7];
        if(tick<239)coop_zero_audio_begin(&t);
      }
    }
    coop_movement_sound.active=false;
    for(unsigned i=0;i<4;++i)if(coop_movement_sound.requests[i]) {
      check(coop_movement_sound.queued[i]==coop_movement_sound.requests[i] && reads[i],
          "each positively exercised native movement cue is queued with its source pan and reaches the actual SPC");masks[lane]|=1u<<i;
    }
    printf("Actual native movement audio: roster=%u stock=%u mask=%x queued07/08/09/0A=%u/%u/%u/%u SPC=%u/%u/%u/%u air=%u dash=%u landings=%u positioned=%u\n",
        coop_context.players[0].character,stock,masks[lane],coop_movement_sound.queued[0],coop_movement_sound.queued[1],coop_movement_sound.queued[2],coop_movement_sound.queued[3],
        reads[0],reads[1],reads[2],reads[3],air,dash,landings[lane],coop_movement_sound.positioned);
    check(!coop_movement_sound.pending && air>=20 && dash && landings[lane] && (b[0x27]&127) &&
        g_ram[0xd1]==4 && g_ram[0xd2]==4,"actual living native movement controls positively exercise jumps, dashes and landings");
    if(!stock)check(coop_movement_sound.positioned,"actual Zero movement positively exercises a noncentered native source pan");
    if(stock) {
      check((masks[0]&14)==14,"original native movement positively produces jump, ground-contact and dash-entry audio before co-op qualification");
      check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"movement audio original control restores co-op attachment");
    }
  }
  check((masks[1]&masks[0])==masks[0],"Zero movement retains every independently positive original cue with its own native owner and pan");
  printf("Movement audio prerequisite disposition: roster=%u original=%x Zero=%x missing_movement=%x\n",coop_context.players[0].character,masks[0],masks[1],14&~masks[0]);
  check((masks[0]&14)==14 && (masks[1]&14)==14,"original and Zero controls positively reach actual jump, ground-contact and dash-entry sound phases");
  coop_zero_audio_movement_seen|=1u<<coop_context.players[0].character;
  check(RtlLoadSnapshotFromMemory(saved,n),"movement audio restores untouched native source");free(saved);
}
static void coop_zero_audio_original_ready(unsigned zero,const uint8_t *source,size_t n) {
  /* Same authored stage/body source and real Fire controls. Grant only the
   * native arm inventory prerequisite, as the existing charged-weapon gates
   * do; charge, pending shots, flash phase and sound results remain native. */
  check(RtlLoadSnapshotFromMemory(source,n),"original readiness restores the real audio source");
  unsigned x=zero^1;check(X2CoopContextSelect(&coop_context,g_ram,x),"original readiness selects native X");coop_context.anchor=(uint8_t)x;
  check(X2CoopRuntimeDetach(),"original readiness runs detached native X");X2CoopControllerSetRoutingEnabled(true);g_ram[0x1fd0]|=2;
  check(interp_bridge_add_pre_opcode_hook(0x008550,coop_zero_movement_sound) &&
      interp_bridge_add_pre_opcode_hook(0x00855c,coop_zero_movement_sound),"original readiness reuses the actual native sound-return observer");
  memset(&coop_movement_sound,0,sizeof(coop_movement_sound));coop_movement_sound.active=true;coop_movement_sound.stock=true;coop_movement_sound.owner=x;
  CoopZeroAudioTrace t;coop_zero_audio_begin(&t);
  for(unsigned tick=0;tick<201;++tick)coop_zero_audio_frame(&t,SNES_PAD_Y,x);
  check(!coop_movement_sound.requests[0],"held native charge has not issued a pending-shot readiness cue");
  coop_zero_audio_begin(&t);for(unsigned tick=0;tick<64;++tick)coop_zero_audio_frame(&t,0,x);
  coop_zero_audio_finish(&t,x,"original-ready",true);coop_movement_sound.active=false;
  check(coop_movement_sound.requests[0] && coop_movement_sound.queued[0]==coop_movement_sound.requests[0] &&
      t.commands[7]==coop_movement_sound.requests[0] && t.spc_commands[7],
      "actual original charged-shot release positively queues phase-qualified07 and delivers it to the original SPC");
  check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original readiness restores co-op attachment");
  check(RtlLoadSnapshotFromMemory(source,n),"original readiness restores untouched co-op source");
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
    CoopZeroAudioTrace t;coop_zero_audio_begin(&t);CoopChargeCompound *compound=coop_zero_charge_compound_begin(&t);
    for(unsigned tick=0;tick<64;++tick) {
      coop_zero_audio_frame(&t,tick<32?SNES_PAD_Y<<(order*12):both,zero);
      coop_zero_charge_compound_frame(compound,&t,tick);
    }
    char label[96],start_label[96];snprintf(start_label,sizeof(start_label),"overlap-order%u-stop%u-cancel%u-start",order,stop,cancel);
    uint64_t remaining_start=t.sample_end;coop_zero_audio_finish(&t,zero,start_label,true);
    printf("Actual overlap native charge ownership: roster=%u order=%u flags=%02x/%02x clocks=%u/%u phases=%u/%u Zero_charge=%u cues02=%u/7D=%u\n",
        coop_context.players[0].character,order,coop_hurt_body(0)[0x87],coop_hurt_body(1)[0x87],
        coop_hurt_body(0)[0x57],coop_hurt_body(1)[0x57],coop_hurt_body(0)[0x58],coop_hurt_body(1)[0x58],
        coop_context.players[zero].zero_combat.charge,t.commands[2],t.commands[0x7d]);
    printf("Actual overlap initial pan witness: native_X=%02x original_center=00 Zero=%02x expected_Zero=%02x SPC=%u/%u positions=%u/%u camera=%u\n",
        t.arguments[2],t.arguments[0x7d],coop_zero_audio_pan(zero),t.spc_commands[2],t.spc_commands[0x7d],
        coop_word(coop_hurt_body(0)+5),coop_word(coop_hurt_body(1)+5),coop_word(g_ram+0x1e5d));
    /* Original08:BC4E emits X's initial02 through the centered008549
     * entry. Imported Zero's cue and partner transfer use their own pans. */
    check(t.commands[2]==1 && t.commands[0x7d]==1 && t.arguments[2]==0 &&
        t.arguments[0x7d]==coop_zero_audio_pan(zero) && t.spc_commands[2] && t.spc_commands[0x7d] &&
        coop_zero_audio_charging(0) && coop_zero_audio_charging(1),
        "both actual charging inputs emit their original cues and retain private native charge ownership");
    /* X's native release cue retains its original centered008549 entry;
     * the imported Zero emitter uses its actual source position. */
    unsigned command=remain==zero?0x7d:2,pan=coop_zero_audio_pan(remain),release_pan=stop==zero?coop_zero_audio_pan(stop):0;
    coop_zero_audio_begin(&t);t.samples=remaining_start;
    unsigned audible=0,cancel_tick=96;bool retained=true;
    if(cancel) {
      const uint8_t *b=coop_hurt_body(stop);
      printf("Actual native cycle prerequisite: roster=%u order=%u stopped=%u shots=%u delay=%u script=%u flags=%02x action=%02x locks=%02x/%02x\n",
          coop_context.players[0].character,order,stop,b[0x35],b[0xab],b[0x6e],b[0x7e],b[2],g_ram[0x1f36],g_ram[0x1f45]);
    }
    for(unsigned tick=0;tick<96;++tick) {
      unsigned input=held;
      if(cancel && cancel_tick==96) {
        const uint8_t *b=coop_hurt_body(stop);
        /* Original08:BEDC refuses cycling while this player's initial shot
         * is live. Keep real Fire held until its native retirement, rather
         * than treating a rejected single R edge as charge cancellation. */
        input|=SNES_PAD_Y<<(stop*12);
        if(tick>=32)check(false,"actual initial shot retires within the bounded native cancellation prerequisite");
        if(!b[0x35]) {
          /* Remaining original08:BECC..BEF0 switch guards must be clear;
           * neither the counter nor the successful weapon is supplied. */
          check(!b[0xab] && !b[0x6e] && !(b[0x7e]&1) && !g_ram[0x1f36] && !g_ram[0x1f45] &&
              b[2]!=0x18 && b[2]!=0x42 && !b[0x33] && coop_zero_audio_charging(stop),
              "actual charging owner is eligible for one original native weapon-cycle request");
          cancel_tick=tick;input|=SNES_PAD_R<<(stop*12);
          printf("Actual native cycle request: roster=%u order=%u stopped=%u tick=%u shots=%u held=%04x\n",
              coop_context.players[0].character,order,stop,tick,b[0x35],input);
        }
      }
      coop_zero_audio_frame(&t,input,zero);
      coop_zero_charge_compound_frame(compound,&t,64+tick);
      if((!cancel && tick==3) || (cancel && tick==cancel_tick+3)) {
        printf("Actual native charge cancellation: roster=%u order=%u stopped=%u cancel=%u tick=%u weapon=%u charging=%u/%u\n",
            coop_context.players[0].character,order,stop,cancel,tick,coop_hurt_body(stop)[0x33],
            coop_zero_audio_charging(stop),coop_zero_audio_charging(remain));
        check(!coop_zero_audio_charging(stop) && (!cancel || coop_hurt_body(stop)[0x33]==2) &&
            (stop!=zero || (!coop_context.players[zero].zero_combat.charge && !(coop_hurt_body(zero)[0x87]&64))),
            "actual release or native weapon-cycle clears only the tested charge");
      }
      if(tick>=48) {
        bool active=false;for(unsigned i=0;i<8;++i)active=active || (compound->voices[64+tick][i].gain && compound->voices[64+tick][i].source==0x16);
        audible+=active;
      }
      retained=retained && coop_zero_audio_charging(remain);
    }
    check(!cancel || cancel_tick<32,"actual native cancellation positively follows the single eligible weapon-cycle request");
    snprintf(label,sizeof(label),"overlap-order%u-stop%u-cancel%u-remain",order,stop,cancel);coop_zero_audio_finish(&t,zero,label,true);
    check((!t.commands[1] || t.arguments[1]==release_pan) && (!t.commands[4] || t.arguments[4]==release_pan) &&
        (!t.commands[5] || t.arguments[5]==release_pan),"actual native release shot cues retain the released player's source pan");
    unsigned correct=coop_zero_charge_compound_finish(compound,160,coop_context.players[0].character,start_label,label);
    printf("Actual charge overlap: roster=%u order=%u stopped=%u cancel=%u remain=%u cue=%02x pan=%02x requests=%u SPC_reads=%u stop3=%u late_charge_frames=%u exact_native_frames=%u/160\n",
        coop_context.players[0].character,order,stop,cancel,remain,command,pan,t.commands[command],t.spc_commands[command],t.commands[3],audible,correct);
    check(retained && t.commands[command]==1 && t.arguments[command]==pan && t.applied_commands[command] &&
        (remain!=order || t.spc_commands[command]) && !t.commands[3] && correct==160,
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
  if(getenv("MMX2_ZERO_AUDIO_MOVEMENT")) {
    coop_zero_audio_movement(zero);check(RtlLoadSnapshotFromMemory(source,n),"movement audio restores its original gameplay");free(source);free(ready);return;
  }
  if(getenv("MMX2_ZERO_AUDIO_OVERLAP")) {
    coop_zero_audio_overlap(zero);check(RtlLoadSnapshotFromMemory(source,n),"charge overlap restores its original unmodified gameplay");free(source);free(ready);return;
  }
  coop_zero_audio_original_ready(zero,source,n);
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
      unsigned before=g_ram[0x9cc],cue=t.commands[7];
      coop_zero_audio_frame(&t,lane && !tick?fire:0,zero);active+=z->slash!=0;
      unsigned elapsed=(uint8_t)(g_ram[0x9cc]-before);
      check(elapsed<=1,"readiness interval retains each actual native world update");
      check(t.commands[7]-cue==(!lane && elapsed && !(g_ram[0x9cc]&15)),
          "pending saber readiness emits07 only at the original native world phase and actual saber use consumes it");
      if(t.commands[7]!=cue)check(t.arguments[7]==coop_zero_audio_pan(zero),"actual ready07 retains Zero's source owner and spatial pan");
      if(z->projectile>=X2_COOP_SHOTS && z->projectile<X2_COOP_SHOTS+X2_COOP_SHOT_BYTES) {
        const uint8_t *p=coop_hurt_owned_shot(zero,z->projectile);
        tagged+=p[0] && coop_word(p+0x3e)==0x5a53;geometry+=p[0] && coop_word(p+0x20)!=0;
      }
    }
    commands[lane]=coop_zero_audio_finish(&t,zero,lane?"saber":"idle",true);
    check(t.commands[0x7e]==lane,"actual saber emits exactly one imported original X3 sound and idle emits none");
    check(lane?!t.commands[7]:(t.commands[7] && t.spc_commands[7]),"actual ready07 reaches the original SPC and stops with actual saber consumption");
    printf("Zero actual saber audio geometry: roster=%u owner=%u lane=%u active=%u tagged=%u offensive=%u final_slash=%u commands=%u\n",coop_context.players[0].character,zero,lane,active,tagged,geometry,z->slash,commands[lane]);
    check(lane?(active && tagged && geometry && !z->slash):!active,"actual saber audio comparison witnesses real attack geometry and natural retirement");
  }
  if(!commands[0] && !commands[1])coop_zero_audio_missing|=1u<<coop_context.players[0].character;
  check(RtlLoadSnapshotFromMemory(source,n),"actual Zero audio check restores its untouched source");free(source);free(ready);
}
