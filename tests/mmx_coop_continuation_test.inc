/* NAT-013 / NET-009: reuse the E77 serialized-pass decoder on the actual
 * heavier Burner workload, without supplying a continuation or guest clock. */
static unsigned coop_continuation_observed[2][7],coop_continuation_distinct[2];
static uint32_t coop_continuation_keys[2][96];
static void coop_continuation_sample(uint8_t *state,size_t rs,unsigned tick,unsigned lane) {
  if(!state)return;
  unsigned roster=coop_context.players[0].character;
  check(X2CoopRuntimeStateSave(state,rs)==rs && state[4]==23,"actual current native continuation fields serialize");
  const uint8_t *p=state+8+X2CoopContextSize();
  unsigned flags[7]={p[24],0,0,0,0,0,0},pc[7]={0x9430,0xc31d,0,0,0,0,0};p+=26;
  for(unsigned kind=1;kind<6;++kind,p+=27){flags[kind]=p[26];if(kind>1)pc[kind]=coop_word(p+24);}
  p+=12;flags[6]=p[31]?p[26]+1:0;pc[6]=coop_word(p+24);
  for(unsigned kind=0;kind<7;++kind)if(flags[kind]) {
    uint32_t key=(kind<<24)|(flags[kind]<<16)|pc[kind];unsigned found=0;
    ++coop_continuation_observed[roster][kind];
    for(unsigned i=0;i<coop_continuation_distinct[roster];++i)found|=coop_continuation_keys[roster][i]==key;
    if(found)continue;
    unsigned index=coop_continuation_distinct[roster]++;
    check(index<96,"actual continuation identities stay bounded");coop_continuation_keys[roster][index]=key;
    printf("Native Burner continuation capture: roster=%u tick=%u lane=%u kind=%u pass=%u pc=%04x current=%u anchor=%u liveCPU=%02x:%04x S=%04x\n",roster,tick,lane,kind,flags[kind],pc[kind],coop_context.current,coop_context.anchor,g_cpu.PB,(unsigned)interp_bridge_lle_resume_pc()&65535,g_cpu.S);
    check(X2CoopRuntimeStateValid(state,rs),"actual interrupted native state passes current-build validation");
    const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap),*expected=malloc(cap),*actual=malloc(cap);
    check(saved && expected && actual,"actual continuation replay buffers allocate");
    size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n,"actual interrupted native snapshot captures");
    unsigned observed=coop_world_updates;
    for(unsigned i=0;i<8;++i)frame(0);size_t en=RtlNetplaySnapshotToMemory(expected,cap);
    check(RtlLoadSnapshotFromMemory(saved,n),"actual interrupted current-build snapshot restores");
    for(unsigned i=0;i<8;++i)frame(0);size_t an=RtlNetplaySnapshotToMemory(actual,cap);
    same(expected,RtlNetplaySnapshotHashedBytes(en),actual,RtlNetplaySnapshotHashedBytes(an),"actual interrupted native continuation retains its exact future after save/load");
    check(RtlLoadSnapshotFromMemory(saved,n),"actual continuation comparison restores its interrupted source");
    coop_combat_replay("actual interrupted native continuation retains rollback replay");
    coop_world_updates=observed;free(saved);free(expected);free(actual);
  }
}

/* A requested native opcode boundary, not a sampled frame-clock accident.
 * No snapshot is taken on the callback's C stack. */
static unsigned coop_suspend_target,coop_suspend_pass,coop_suspend_seen[2],coop_suspend_armed;
static unsigned coop_suspend_hits,coop_suspend_rejected;
static uint8_t *coop_suspend_state;static size_t coop_suspend_size;
static const uint32_t coop_suspend_pcs[]={0x089430,0x08d752,0x00d42a,0x08cc7f,0x08cc7f,0x0593b5,0x08c31d,0x00d107,0x00d0a0,0x08cc7f,0x08cd2e,0x018f77};
static unsigned coop_suspend_flag(unsigned target,const uint8_t *state) {
  const uint8_t *p=state+8+X2CoopContextSize();
  if(target>=9) {
    p=state+X2CoopRuntimeStateSize()-112;
    return coop_word(p+24)==(coop_suspend_pcs[target]&65535)?p[26]:0;
  }
  if(!target)return p[24];
  if(target==5) {
    p+=26+4*27;return coop_word(p+24)==0x93b5?p[26]:0;
  }
  if(target==6)return p[26+26];
  if(target==7 || target==8) {
    p+=26+27;return coop_word(p+24)==(coop_suspend_pcs[target]&65535)?p[26]:0;
  }
  if(target<4)return p[26+(target+1)*27+26];
  p+=26+5*27+12;return p[31]?p[26]:0;
}
static void coop_suspend_observe(CpuState *cpu,uint32_t pc) {
  (void)cpu;
  if(!coop_suspend_armed || (pc&0x7fffff)!=coop_suspend_pcs[coop_suspend_target])return;
  if(X2CoopRuntimeStateSave(coop_suspend_state,coop_suspend_size)!=coop_suspend_size)return;
  unsigned pass=coop_suspend_flag(coop_suspend_target,coop_suspend_state);
  if(!pass || (coop_suspend_pass && pass!=coop_suspend_pass))return;
  ++coop_suspend_hits;
  if(X2NativeRequestSuspend())coop_suspend_armed=0;else ++coop_suspend_rejected;
}
static uint64_t coop_suspend_picture(void) {
  uint64_t hash=UINT64_C(14695981039346656037);unsigned width=256+2*g_ppu->extraLeftRight;
  for(unsigned y=0;y<224;++y)for(unsigned x=0;x<width*4;++x) {
    hash^=g_ppu->renderBuffer[y*g_ppu->renderPitch+x];hash*=UINT64_C(1099511628211);
  }
  return hash;
}
static void coop_suspend_pcm(const char *path,uint64_t start) {
  AudioTraceStats end;audio_trace_get_stats(&end);uint64_t actual,count;
  check(end.produced>=start && !audio_trace_dump_wav(path,(int64_t)start,end.produced>start?end.produced-start:1,&actual,&count) &&
      actual==start && count==end.produced-start,"finite native frame retains its complete actual muted PCM");
}
static bool coop_suspend_pcm_same(const char *golden,const char *prefix,const char *suffix) {
  FILE *a=fopen(golden,"rb");if(!a)return false;bool equal=!fseek(a,44,SEEK_SET);uint8_t x[4096],y[4096];
  const char *parts[]={prefix,suffix};
  for(unsigned part=0;part<2 && equal;++part) {
    FILE *b=fopen(parts[part],"rb");if(!b) {equal=false;break;}equal=!fseek(b,44,SEEK_SET);
    while(equal) {size_t count=fread(y,1,sizeof(y),b);equal=fread(x,1,count,a)==count && !memcmp(x,y,count);if(count<sizeof(y))break;}
    equal=equal && !ferror(b);fclose(b);
  }
  equal=equal && fgetc(a)==EOF && !ferror(a);fclose(a);return equal;
}
static void coop_native_suspend_source_check(unsigned prepared_source) {
  bool prepared_slab=prepared_source==1,prepared_burner=prepared_source==2,prepared_crystal=prepared_source>=3;
  X2CoopContext caller_resources=coop_context;unsigned caller_lives=g_ram[0x1fb3];
  if(prepared_source==4)X2CoopContextCapture(&caller_resources,g_ram);
  uint8_t expected_pools[2][X2_COOP_SHOT_BYTES];
  const size_t cap=2u*1024u*1024u;
  uint8_t *source=malloc(cap),*ready=malloc(cap),*start=malloc(cap),*pending=malloc(cap),*expected=malloc(cap),*actual=malloc(cap);
  coop_suspend_size=X2CoopRuntimeStateSize();coop_suspend_state=malloc(coop_suspend_size);
  check(source && ready && start && pending && expected && actual && coop_suspend_state,"finite native continuation buffers allocate");
  size_t sn=RtlRollbackSaveToMemory(source,cap);check(sn,"finite native continuation preserves its original source");
  size_t rn;
  if(prepared_source) {
    /* The existing class51 gate already reached this constructor, downward
     * phase and real contact placement, after detached original positives.
     * Burner alternatively supplies its E103 real held-Fire source with live
     * private auxiliary/shot pools. Neither is replaced by another fixture. */
    rn=RtlRollbackSaveToMemory(ready,cap);check(rn,"finite prepared source saves its actual native actors");
  } else {
  /* Reuse E02/E87's real stage1 enemy approach; do not supply a contact.
   * Existing qualified class39/item12 constructors provide the two distinct
   * support descriptors. Their actual native results remain unsupplied. */
  coop_enemy=0;
  for(unsigned tick=0;tick<300 && !coop_enemy;++tick) {
    for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;
    frame(SNES_PAD_RIGHT|(SNES_PAD_RIGHT<<12));
  }
  check(coop_enemy && g_ram[coop_enemy],"finite native contact reuses the actual authored first damaging enemy");
  unsigned solid=0,item_slot=0;
  for(unsigned d=0xd18;d<0x10d8;d+=64)if(!g_ram[d]) {solid=d;break;}
  for(unsigned d=0x1518;d<0x1818;d+=48)if(!g_ram[d]) {item_slot=d;break;}
  check(solid && item_slot,"finite support source has two free native descriptors");
  memset(g_ram+solid,0,64);g_ram[solid]=1;g_ram[solid+10]=0x39;
  coop_place(g_ram+solid,coop_word(g_ram+X2_COOP_BODY+5)+32,coop_word(g_ram+X2_COOP_BODY+8)-128);
  memset(g_ram+item_slot,0,48);g_ram[item_slot]=1;g_ram[item_slot+10]=0x12;coop_place(g_ram+item_slot,160,892);
  frame(0);
  check(coop_word(g_ram+solid+0x20)==0xd164 && coop_word(g_ram+item_slot+0x20)==0xe6ba,
      "actual native constructors supply the qualified solid and small-platform rectangles");
  rn=RtlRollbackSaveToMemory(ready,cap);check(rn,"finite native source saves after real initialization");
  }
  for(unsigned target=prepared_source==4?11:prepared_crystal?9:prepared_burner?6:prepared_slab?5:0;
      target<(prepared_source==4?12u:prepared_crystal?11u:prepared_burner?9u:prepared_slab?6u:5u);++target) {
    check(interp_bridge_add_pre_opcode_hook(coop_suspend_pcs[target],coop_suspend_observe),"finite native observer follows the existing ownership callback");
    for(unsigned pass=target>=8?2:1;pass<=(target==2?1u:2u);++pass) {
      check(RtlRollbackLoadFromMemory(ready,rn),"finite native case restores the same actual initialized source");
      coop_suspend_target=target;coop_suspend_pass=target==2?0:pass;coop_suspend_armed=1;
      coop_suspend_hits=coop_suspend_rejected=0;
      size_t bn=0;unsigned attempts=0,frame_before=0,input=(prepared_burner?SNES_PAD_Y|(SNES_PAD_Y<<12):prepared_slab?0:SNES_PAD_Y|(SNES_PAD_RIGHT<<12))|(1u<<30);
      if(prepared_crystal)input=(prepared_source==4?SNES_PAD_UP<<(coop_crystal_finite_owner*12):0)|(1u<<30);
      AudioTraceStats audio;uint64_t prefix_start=0;
      for(;attempts<8 && !X2NativeFramePending(NULL);++attempts) {
        bn=RtlRollbackSaveToMemory(start,cap);check(bn,"uninterrupted comparison saves the actual next-frame source");
        audio_trace_get_stats(&audio);prefix_start=audio.produced;
        frame_before=snes_frame_counter;RtlRunFrame(input);
        if(!X2NativeFramePending(NULL))CaptureSimulationFrame(1);
      }
      printf("Finite native prerequisite: roster=%u target=%u requested_pass=%u bound_hits=%u rejected=%u pending=%u attempts=%u\n",
          coop_context.players[0].character,target,pass,coop_suspend_hits,coop_suspend_rejected,X2NativeFramePending(NULL),attempts);fflush(stdout);
      check(X2NativeFramePending(NULL) && !coop_suspend_armed && snes_frame_counter==frame_before && X2NativeSnapshotAllowed(),
          "actual requested native boundary returns fully unwound without publishing or counting an unfinished frame");
      check((interp_bridge_lle_resume_pc()&0x7fffff)!=coop_suspend_pcs[target],
          "native execution advances beyond the entry opcode before suspension so the ownership hook cannot execute twice");
      size_t bound_n=X2CoopRuntimeStateSave(coop_suspend_state,coop_suspend_size);
      bool bound_valid=bound_n==coop_suspend_size && X2CoopRuntimeStateValid(coop_suspend_state,bound_n);
      unsigned bound_flag=bound_n==coop_suspend_size?coop_suspend_flag(target,coop_suspend_state):0;
      if(!bound_valid || !bound_flag) {
        const uint8_t *p=coop_suspend_state+8+X2CoopContextSize();
        printf("Finite native bound validation: roster=%u target=%u pass=%u size=%zu/%zu flag=%u valid=%u current=%u anchor=%u controller=%u terrain=%u objects=%u contact=%u draw=%u solid=%u CPU=%02x:%04x S=%04x\n",
            coop_context.players[0].character,target,pass,bound_n,coop_suspend_size,bound_flag,bound_valid,coop_context.current,coop_context.anchor,
            p[24],p[26+26],p[26+27+26],p[26+54+26],p[26+81+26],p[26+108+26],g_cpu.PB,(unsigned)interp_bridge_lle_resume_pc()&65535,g_cpu.S);fflush(stdout);
        const char *failure_prefix=getenv("MMX2_NATIVE_SUSPEND_PREFIX");
        if(failure_prefix) {
          char failure_path[1024];snprintf(failure_path,sizeof(failure_path),"%s.r%u-t%u-p%u-invalid-bound.state",failure_prefix,coop_context.players[0].character,target,pass);
          size_t failure_n=RtlSaveSnapshotToMemory(actual,cap);FILE *failure=fopen(failure_path,"wb");
          check(failure && failure_n && fwrite(actual,1,failure_n,failure)==failure_n,"actual rejected bound state retains its exact native evidence");fclose(failure);
        }
      }
      check(bound_valid && bound_flag,
          "returned suspension retains an actual valid bound controller/contact/draw/solid/item pass");
      printf("Finite native capture: roster=%u target=%u requested_pass=%u observed_pass=%u pc=%06x CPU=%02x:%04x S=%04x frame=%u attempts=%u\n",
          coop_context.players[0].character,target,pass,coop_suspend_flag(target,coop_suspend_state),coop_suspend_pcs[target],g_cpu.PB,
          (unsigned)interp_bridge_lle_resume_pc()&65535,g_cpu.S,frame_before,attempts);
      if(prepared_crystal) {
        const uint8_t *borrow=coop_suspend_state+coop_suspend_size-112;X2CoopContext logical;
        unsigned owner=borrow[27],offset=coop_word(borrow+8)-X2_COOP_SHOTS;
        check(X2CoopContextLoad(&logical,coop_suspend_state+8,X2CoopContextSize()) && offset<X2_COOP_SHOT_BYTES &&
            borrow[28] && !memcmp(logical.players[owner^1].shots+offset,borrow+28,64) &&
            memcmp(logical.players[owner].shots+offset,borrow+28,64) && g_ram[X2_COOP_SHOTS+offset+10]==7,
            "actual midborrow state keeps the genuine occupied counterpart slot separate from the live creator actor");
        if(prepared_source==4) {
          const uint8_t *creator=logical.players[owner].body,*rider=logical.players[owner^1].body;
          check(owner==coop_crystal_finite_owner && logical.players[owner].character==X2_COOP_X &&
              logical.players[owner].status==X2_COOP_ALIVE && logical.players[owner^1].status==X2_COOP_ALIVE &&
              creator[1]==2 && coop_crystal_refuses(creator) && rider[1]==2 && !coop_crystal_refuses(rider) &&
              (creator[0x27]&127) && (rider[0x27]&127) && logical.players[owner].shots[offset+1]==8,
              "actual caller8F77/pass2 borrows the eligible living teammate only after its genuine X creator's native ladder refusal");
        }
      }
      size_t pn=RtlRollbackSaveToMemory(pending,cap);check(pn,"returned pending hardware frame saves its native cursor and timing");
      const char *prefix=getenv("MMX2_NATIVE_SUSPEND_PREFIX");check(prefix!=NULL,"finite native evidence reuses the existing QA directory");
      char golden[1024],partial[1024],sliced[1024];
      snprintf(golden,sizeof(golden),"%s.r%u-t%u-p%u-original.wav",prefix,coop_context.players[0].character,target,pass);
      snprintf(partial,sizeof(partial),"%s.r%u-t%u-p%u-prefix.wav",prefix,coop_context.players[0].character,target,pass);
      snprintf(sliced,sizeof(sliced),"%s.r%u-t%u-p%u-sliced.wav",prefix,coop_context.players[0].character,target,pass);
      coop_suspend_pcm(partial,prefix_start);
      /* Malformed pending deadlines must reject before any live write. */
      size_t gn=RtlSaveSnapshotToMemory(actual,cap),guest=RtlSnapshotGuestSize(NULL);
      check(gn>guest+88,"pending title state carries the explicit current-build frame chunk");
      actual[guest+64]^=1;
      check(!RtlLoadSnapshotFromMemory(actual,gn) && X2NativeFramePending(NULL),"invalid pending hardware deadline rejects before state mutation");
      actual[guest+64]^=1;size_t unchanged=RtlSaveSnapshotToMemory(expected,cap);
      same(actual,gn,expected,unchanged,"rejected pending-frame state preserves the complete live machine");
      uint64_t supplemental;memcpy(&supplemental,actual+guest+80,sizeof(supplemental));
      memset(actual+guest+80,255,sizeof(supplemental));
      check(!RtlLoadSnapshotFromMemory(actual,gn) && X2NativeFramePending(NULL),"supplemental elapsed exceeding logical work rejects before state mutation");
      memcpy(actual+guest+80,&supplemental,sizeof(supplemental));unchanged=RtlSaveSnapshotToMemory(expected,cap);
      same(actual,gn,expected,unchanged,"rejected supplemental clock preserves the complete live machine");
      actual[guest+80]^=1;
      check(!RtlLoadSnapshotFromMemory(actual,gn) && X2NativeFramePending(NULL),"mismatched title and execution clocks reject before state mutation");
      actual[guest+80]^=1;unchanged=RtlSaveSnapshotToMemory(expected,cap);
      same(actual,gn,expected,unchanged,"rejected execution-clock mismatch preserves the complete live machine");
      actual[guest+92]^=1;
      check(!RtlLoadSnapshotFromMemory(actual,gn) && X2NativeFramePending(NULL),"invalid pending native execution record rejects before state mutation");
      actual[guest+92]^=1;unchanged=RtlSaveSnapshotToMemory(expected,cap);
      same(actual,gn,expected,unchanged,"rejected native execution record preserves the complete live machine");
      check(RtlRollbackLoadFromMemory(start,bn),"uninterrupted native baseline restores its exact frame source");
      audio_trace_get_stats(&audio);uint64_t audio_start=audio.produced;
      frame(input&0xffffff);for(unsigned tick=0;tick<8;++tick)frame(!prepared_crystal && tick<4?SNES_PAD_Y:0);
      if(prepared_source==4)coop_crystal_private_check(&caller_resources,caller_lives);
      size_t en=RtlNetplaySnapshotToMemory(expected,cap);uint64_t picture=coop_suspend_picture();
      coop_suspend_pcm(golden,audio_start);
      if(prepared_crystal){X2CoopContext logical=coop_context;X2CoopContextCapture(&logical,g_ram);for(unsigned seat=0;seat<2;++seat)memcpy(expected_pools[seat],logical.players[seat].shots,X2_COOP_SHOT_BYTES);}
      for(unsigned replay=0;replay<2;++replay) {
        check(RtlRollbackLoadFromMemory(pending,pn),"finite native rollback restores its actual pending hardware frame");
        if(replay) {
          gn=RtlSaveSnapshotToMemory(actual,cap);check(gn && RtlLoadSnapshotFromMemory(actual,gn),"pending native frame also restores through the ordinary current-build save path");
        }
        audio_trace_get_stats(&audio);audio_start=audio.produced;
        /* Incoming inputs cannot replace the saved inputs halfway through
         * this hardware frame. The next complete frame accepts its new pad. */
        RtlRunFrame(SNES_PAD_SELECT|(SNES_PAD_START<<12));
        check(!X2NativeFramePending(NULL) && snes_frame_counter==frame_before+1,"resumed slice completes the same frame exactly once");
        CaptureSimulationFrame(1);for(unsigned tick=0;tick<8;++tick)frame(!prepared_crystal && tick<4?SNES_PAD_Y:0);
        if(prepared_source==4)coop_crystal_private_check(&caller_resources,caller_lives);
        size_t an=RtlNetplaySnapshotToMemory(actual,cap);
        size_t eh=RtlNetplaySnapshotHashedBytes(en),ah=RtlNetplaySnapshotHashedBytes(an),difference=0;
        while(difference<eh && difference<ah && expected[difference]==actual[difference])++difference;
        if(difference<eh || difference<ah) {
          size_t wram=0;RtlSnapshotGuestLayout(NULL,&wram);
          printf("Finite native mismatch: byte=%zu WRAM_base=%zu WRAM_offset=%lld expected=%02x actual=%02x replay=%u rawpads=%03x/%03x livepads=%03x/%03x\n",
              difference,wram,difference>=wram && difference<wram+0x20000?(long long)(difference-wram):-1,
              difference<eh?expected[difference]:0,difference<ah?actual[difference]:0,replay,
              RtlGetPadState(0),RtlGetPadState(1),g_snes->input1_currentState,g_snes->input2_currentState);fflush(stdout);
          char path[1024];snprintf(path,sizeof(path),"%s.r%u-t%u-p%u-expected.state",prefix,coop_context.players[0].character,target,pass);
          FILE *evidence=fopen(path,"wb");check(evidence && fwrite(expected,1,en,evidence)==en,"mismatched original native state retains exact existing-prefix evidence");fclose(evidence);
          snprintf(path,sizeof(path),"%s.r%u-t%u-p%u-actual.state",prefix,coop_context.players[0].character,target,pass);
          evidence=fopen(path,"wb");check(evidence && fwrite(actual,1,an,evidence)==an,"mismatched sliced native state retains exact existing-prefix evidence");fclose(evidence);
        }
        same(expected,RtlNetplaySnapshotHashedBytes(en),actual,RtlNetplaySnapshotHashedBytes(an),"sliced native frame retains its complete uninterrupted canonical future");
        check(coop_suspend_picture()==picture,"sliced native frame retains the actual uninterrupted composed picture");
        if(prepared_crystal){X2CoopContext logical=coop_context;X2CoopContextCapture(&logical,g_ram);for(unsigned seat=0;seat<2;++seat)check(!memcmp(expected_pools[seat],logical.players[seat].shots,X2_COOP_SHOT_BYTES),"the actual finite borrowed-support future preserves every byte in both native owner pools");}
        coop_suspend_pcm(sliced,audio_start);
        check(coop_suspend_pcm_same(golden,partial,sliced),"actual prefix plus resumed native PCM exactly matches the uninterrupted hardware frame and future");
      }
      coop_suspend_seen[coop_context.players[0].character]|=1u<<(target*2+pass-1);
    }
  }
  check(RtlRollbackLoadFromMemory(source,sn),"finite native continuation restores untouched source gameplay");
  free(source);free(ready);free(start);free(pending);free(expected);free(actual);free(coop_suspend_state);coop_suspend_state=NULL;
}
static void coop_native_suspend_check(void) {coop_native_suspend_source_check(false);}
