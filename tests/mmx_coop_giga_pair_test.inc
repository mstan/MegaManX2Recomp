/* WPN-032: paired original/co-op casts from one post-selection snapshot.
 * Compare native world updates rather than counting repeated display frames. */
static unsigned coop_giga_pair_failures;
static unsigned coop_giga_rom(unsigned address,unsigned bytes) {
  size_t p=((address>>16)&127)*32768+(address&32767),size=g_snes->cart->romImageSize;
  if(!((address&65535)>=32768 && p<=size && bytes<=size-p))
    check(false,"native Giga arrangement lies in the actual ROM");
  unsigned value=0;for(unsigned i=0;i<bytes;++i)value|=(unsigned)g_snes->cart->rom[p+i]<<(i*8);
  return value;
}
static unsigned coop_giga_radial_oam(const uint8_t *aux,unsigned *pieces) {
  unsigned quadrants=0;*pieces=0;
  /* 08:A1C7 allocates four class0/subtype0..3 auxiliaries. Their actual
   * 01:832A handler uses group83; match its ROM pieces in native OAM, not
   * the unrelated class0F timer or the caster's ordinary body arrangement. */
  for(unsigned a=0;a<X2_COOP_AUX_BYTES;a+=32) {
    const uint8_t *s=aux+a;
    if(!s[0] || s[10] || s[11]>=4 || s[0x16]!=0x83)continue;
    unsigned table=coop_giga_rom(0xd8000+s[0x16]*3,3);
    unsigned arrangement=coop_giga_rom(table+(s[0x17]&127)*3,3),n=coop_giga_rom(arrangement,1),matched=0;
    check(n<=64,"native Giga radial piece count is bounded");
    for(unsigned o=0;o<128;++o) {
      unsigned xy=g_ppu->oam[o*2],tile=g_ppu->oam[o*2+1]&255,attr=g_ppu->oam[o*2+1]>>8;
      if((xy>>8)==224)continue;
      for(unsigned i=0;i<n;++i) {
        unsigned piece=coop_giga_rom(arrangement+1+i*4,4),flags=piece&255;
        unsigned attributes=((flags&0xdf)|(s[0x11]&63))^(s[0x11]&0xc0);
        unsigned large=(g_ppu->highOam[o/4]>>(o%4*2+1))&1;
        if(tile==(((piece>>24)+s[0x18])&255) && attr==attributes && large==!!(flags&32)) {++matched;break;}
      }
    }
    if(matched)quadrants|=1u<<s[11];*pieces+=matched;
  }
  return quadrants;
}
static bool coop_giga_radial_active,coop_giga_radial_stock;
static unsigned coop_giga_radial_world,coop_giga_radial_commands;
static void coop_giga_radial_observe(CpuState *cpu,uint32_t pc) {
  if(!coop_giga_radial_active || coop_giga_radial_commands++>=8)return;
  const uint8_t *b=coop_giga_radial_stock?g_ram+X2_COOP_BODY:coop_hurt_body(1);
  const uint8_t *shots=coop_giga_radial_stock || coop_context.current==1?
      g_ram+X2_COOP_SHOTS:coop_context.players[1].shots;
  printf("Native Giga radial command: stock=%u world=%u pc=%06x command=%04x X=%04x Y=%04x D=%04x current=%u anchor=%u action=%02x/%02x pending=%02x sprite=%02x/%02x tile=%02x table=%04x\n",
      coop_giga_radial_stock,coop_giga_radial_world,(unsigned)pc,cpu->A,cpu->X,cpu->Y,cpu->D,
      coop_context.current,coop_context.anchor,b[2],b[3],b[0x87],b[0x16],b[0x17],b[0x18],coop_word(b+0x31));
  /* Native08:A1B6 allocates class0F; 01:9CB7 toggles its special .30
   * descriptor without calling the ordinary D859 sprite-queue helper. */
  for(unsigned i=0;i<9;++i) {
    const uint8_t *s=shots+i*64;if(!s[0] || s[10]!=15)continue;
    printf("Native Giga radial actor: stock=%u world=%u slot=%u live=%02x mode=%02x special=%02x timer=%u xy=%u,%u visible=%02x sprite=%02x/%02x tile=%02x table=%04x\n",
        coop_giga_radial_stock,coop_giga_radial_world,i,s[0],s[1],s[0x30],s[0x37],coop_word(s+5),coop_word(s+8),s[0xe],s[0x16],s[0x17],s[0x18],coop_word(s+0x31));
  }
}
static void coop_giga_pair_check(const void *ready,size_t n,unsigned target) {
  const size_t cap=2u*1024u*1024u;uint8_t *paired=malloc(cap),*effect=malloc(cap);
  check(paired && effect,"paired Giga checkpoint allocates");
  check(interp_bridge_add_pre_opcode_hook(0x00ce73,coop_item_update_observe),"paired Giga observes existing world boundary");
  const char *prefix=getenv("MMX2_COOP_SCREENSHOT");check(prefix!=NULL,"paired Giga has an evidence prefix");
  bool radial=getenv("MMX2_GIGA_RADIAL_TRACE") && coop_context.players[0].character==X2_COOP_ZERO;
  if(radial)check(interp_bridge_add_pre_opcode_hook(0x7e2680,coop_giga_radial_observe),"existing native Giga Cx4 command observer registers");
  bool all_equal=true;
  for(unsigned seat=0;seat<2;++seat) {
    check(RtlLoadSnapshotFromMemory(ready,n),"paired Giga restores the original live source");
    g_ram[0x1fd0]=(uint8_t)((g_ram[0x1fd0]&~5)|4);
    unsigned owner=coop_context.current,x=coop_word(g_ram+X2_COOP_BODY+5),y=coop_word(g_ram+X2_COOP_BODY+8);
    for(unsigned p=0;p<2;++p) {
      check(X2CoopContextSelect(&coop_context,g_ram,p),"paired Giga projects reserve prerequisite");
      g_ram[0x1fca]=0;g_ram[0x1fcb]=0xdc;g_ram[X2_COOP_BODY+0x28]=128;
      coop_place(g_ram+X2_COOP_BODY,x,y);memcpy(g_ram+X2_COOP_BODY+0x22,g_ram+X2_COOP_BODY+5,2);memcpy(g_ram+X2_COOP_BODY+0x24,g_ram+X2_COOP_BODY+8,2);
      X2CoopContextCapture(&coop_context,g_ram);
    }
    check(X2CoopContextSelect(&coop_context,g_ram,owner),"paired Giga restores owner before actual selection");
    unsigned cycles=0;
    for(;cycles<64;++cycles) {
      frame(SNES_PAD_R<<(seat*12));frame(0);
      const uint8_t *b=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      if(b[0x33]==18)break;
    }
    check(cycles<64,"paired Giga selects with native shoulder input");
    for(unsigned i=0;i<8;++i)frame(0);
    size_t pn=RtlSaveSnapshotToMemory(paired,cap);check(pn,"paired Giga saves its common post-selection pre-Fire world");
    bool effect_equal=true;uint8_t reference[360][10]={{0}};unsigned reference_count=0,reference_hp=0,reference_retired=0;
    uint8_t commands[2][256];unsigned command_count[2]={0};bool sound_delivery=true;
    for(unsigned lane=0;lane<2;++lane) {
      bool stock=!lane;
      if(!X2CoopRuntimeAttached())check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"paired Giga restores attachment");
      check(RtlLoadSnapshotFromMemory(paired,pn),"paired Giga restores exactly the same pre-Fire snapshot");
      if(stock) {
        check(X2CoopContextSelect(&coop_context,g_ram,seat),"original Giga control projects its actual caster");
        coop_context.anchor=(uint8_t)seat;
        check(X2CoopRuntimeDetach(),"paired Giga control detaches co-op");X2CoopControllerSetRoutingEnabled(true);
      }
      char path[1024];snprintf(path,sizeof(path),"%s-r%u-p%u-stock%u.csv",prefix,coop_context.players[0].character,seat,stock);
      FILE *f=fopen(path,"w");check(f!=NULL,"paired native Giga trace opens");
      fputs("world,hardware,action,phase,radius,intensity,pending,effects,freeze,global4e,hp,retired\n",f);
      /* The same neutral source distinguishes ordinary two-body landing
       * requests from sounds attributable to the cast, without guessed callers. */
      size_t cn=RtlSaveSnapshotToMemory(effect,cap);check(cn,"paired Giga saves the projected original or cooperative control");
      uint64_t neutral_start=0;audio_trace_copy_port_events(0,0,NULL,NULL,&neutral_start);
      for(unsigned i=0;i<4;++i)frame(0);
      AudioTracePortEvent *neutral=malloc(AUDIO_TRACE_PORT_RING*sizeof(*neutral));check(neutral!=NULL,"paired Giga neutral sound control allocates");uint64_t neutral_oldest,neutral_total;
      unsigned neutral_copied=audio_trace_copy_port_events(neutral_start,AUDIO_TRACE_PORT_RING,neutral,&neutral_oldest,&neutral_total),neutral09=0,neutral_effect=0;
      check(neutral_oldest<=neutral_start && neutral_total-neutral_start==neutral_copied,"paired Giga neutral control retains every sound event");
      for(unsigned i=0;i<neutral_copied;++i)if(neutral[i].port==0 && neutral[i].type==AUDIO_TRACE_EV_CPU_PORT_WRITE) {neutral09+=neutral[i].val==9;neutral_effect+=neutral[i].val==86 || neutral[i].val==87;}
      free(neutral);
      printf("Paired Giga neutral audio: roster=%u caster=%u stock=%u command09=%u effect_commands=%u body_action=%u\n",coop_context.players[0].character,seat,stock,neutral09,neutral_effect,g_ram[X2_COOP_BODY+2]);
      check(neutral09==(stock?1u:2u) && !neutral_effect && g_ram[X2_COOP_BODY+2]!=0x58,"same native source produces its ordinary09 sounds without a Giga cast");
      check(RtlLoadSnapshotFromMemory(effect,cn),"paired Giga returns from its neutral control to the identical projected pre-Fire source");
      uint64_t port_start=0;audio_trace_copy_port_events(0,0,NULL,NULL,&port_start);
      AudioTraceStats audio_start;audio_trace_get_stats(&audio_start);
      unsigned prior=coop_item_probe_slot;coop_item_probe_slot=~0u;
      unsigned world=coop_world_updates,hardware=0,count=0,active=0,last=~0u,kind=g_ram[target+10];bool replayed=false;size_t effect_n=0;unsigned burst=0,radial_frames=0;
      for(;count<360;++count) {
        coop_giga_radial_world=count;coop_giga_radial_commands=0;coop_giga_radial_stock=stock;
        coop_giga_radial_active=radial && seat==1 && (count==37 || count==39 || count==41);
        unsigned ticks=0;
        do {frame(count?0:SNES_PAD_Y<<((stock?0:seat)*12));++ticks;++hardware;}while(coop_world_updates==world && ticks<16);
        coop_giga_radial_active=false;
        check(coop_world_updates==world+1,"paired Giga samples one native world update");world=coop_world_updates;
        const uint8_t *b=stock || seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
        unsigned retired=!g_ram[target] || g_ram[target+10]!=kind,hp=retired?0:g_ram[target+0x27]&127;
        uint8_t sample[10]={b[2],b[3],b[0x4e],b[0x8b],(uint8_t)(b[0x87]&32),g_ram[0x1f4f],g_ram[0x1f2b],g_ram[0x1f4e],(uint8_t)hp,(uint8_t)retired};
        fprintf(f,"%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u\n",count,hardware,sample[0],sample[1],sample[2],sample[3],sample[4],sample[5],sample[6],sample[7],sample[8],sample[9]);
        if(stock)memcpy(reference[count],sample,sizeof(sample));
        else if(count>=reference_count || memcmp(reference[count],sample,sizeof(sample)))effect_equal=false;
        unsigned state=b[2]|(unsigned)b[3]<<8;
        if(state!=last) {
          snprintf(path,sizeof(path),"%s-r%u-p%u-stock%u-s%04x.ppm",prefix,coop_context.players[0].character,seat,stock,state);coop_vehicle_picture(path);last=state;
        }
        if(state==0x0458 && burst<6) {
          snprintf(path,sizeof(path),"%s-r%u-p%u-stock%u-burst%u.ppm",prefix,coop_context.players[0].character,seat,stock,burst);coop_vehicle_picture(path);
          if(!(burst&1)) {
            const uint8_t *aux=stock || seat==coop_context.current?g_ram+X2_COOP_AUX:coop_context.players[seat].auxiliaries;
            unsigned pieces=0,quadrants=coop_giga_radial_oam(aux,&pieces);
            printf("Native Giga radial OAM: roster=%u seat=%u stock=%u burst=%u world=%u quadrants=%x pieces=%u\n",coop_context.players[0].character,seat,stock,burst,count,quadrants,pieces);
            check(quadrants==15,"all four actual native Giga radial auxiliaries reach OAM on each alternating burst frame");++radial_frames;
          }
          printf("Paired Giga burst frame: roster=%u seat=%u stock=%u burst=%u world=%u group=%02x pose=%02x image=%02x visible=%02x xy=%u,%u\n",coop_context.players[0].character,seat,stock,burst,count,b[0x40],b[0x41],b[0x42],b[0xe],coop_word(b+5),coop_word(b+8));++burst;
          if(radial && seat==1 && (count==37 || count==39 || count==41)) {
            snprintf(path,sizeof(path),"%s-r1-p1-stock%u-radial%u.oam",prefix,stock,count);
            FILE *o=fopen(path,"wb");check(o!=NULL,"existing Giga burst retains actual guest OAM");
            check(fwrite(g_ppu->oam,1,sizeof(g_ppu->oam),o)==sizeof(g_ppu->oam) &&
                fwrite(g_ppu->highOam,1,sizeof(g_ppu->highOam),o)==sizeof(g_ppu->highOam),"native Giga radial OAM writes completely");
            check(!fclose(o),"native Giga radial OAM closes");
          }
        }
        if(!stock && !replayed && b[2]==0x58 && b[3]==4) {
          effect_n=RtlSaveSnapshotToMemory(effect,cap);check(effect_n,"paired Giga retains an actual active-effect checkpoint");replayed=true;
        }
        bool finished=active && b[2]!=0x58;active+=b[2]==0x58;
        if(finished) {
          ++count;
          if(stock){reference_count=count;reference_hp=hp;reference_retired=retired;}
          else {if(count!=reference_count)effect_equal=false;check(hp==reference_hp && retired==reference_retired,"paired Giga retains original target outcome");}
          break;
        }
      }
      coop_item_probe_slot=prior;fclose(f);
      check(radial_frames==3,"paired Giga checks the three existing native radial burst frames");
      check(active && count<360 && !g_ram[0x1f2b] && !g_ram[0x1f4f],"paired Giga returns from the native effect");
      AudioTraceStats end;audio_trace_get_stats(&end);uint64_t start=0,samples=0;
      snprintf(path,sizeof(path),"%s-r%u-p%u-stock%u.wav",prefix,coop_context.players[0].character,seat,stock);
      check(!audio_trace_dump_wav(path,(int64_t)audio_start.produced,end.produced-audio_start.produced,&start,&samples),"paired Giga captures actual PCM");
      AudioTracePortEvent *events=malloc(AUDIO_TRACE_PORT_RING*sizeof(*events));check(events!=NULL,"paired Giga retains sound commands");uint64_t oldest,total;
      unsigned copied=audio_trace_copy_port_events(port_start,AUDIO_TRACE_PORT_RING,events,&oldest,&total);
      check(oldest<=port_start && total-port_start==copied,"paired Giga retains complete sound delivery");
      snprintf(path,sizeof(path),"%s-r%u-p%u-stock%u-ports.csv",prefix,coop_context.players[0].character,seat,stock);f=fopen(path,"w");check(f!=NULL,"paired Giga command trace opens");fputs("sample,frame,type,port,value\n",f);
      unsigned delivered[3][256]={{0}};
      for(unsigned i=0;i<copied;++i) {
        fprintf(f,"%llu,%u,%u,%u,%u\n",(unsigned long long)(events[i].sample_idx-start),events[i].frame,events[i].type,events[i].port,events[i].val);
        if(events[i].port==0) {
          unsigned type=events[i].type,value=events[i].val;
          if(value && (type==AUDIO_TRACE_EV_CPU_PORT_WRITE || type==AUDIO_TRACE_EV_CPU_PORT_APPLY || type==AUDIO_TRACE_EV_SPC_PORT_READ))++delivered[type==AUDIO_TRACE_EV_CPU_PORT_WRITE?0:type==AUDIO_TRACE_EV_CPU_PORT_APPLY?1:2][value];
          if(type==AUDIO_TRACE_EV_CPU_PORT_WRITE && value!=9) {unsigned at=command_count[lane]++;check(at<256,"paired Giga command count bounded");commands[lane][at]=(uint8_t)value;}
        }
      }
      fclose(f);free(events);
      for(unsigned value=1;value<256;++value)if(delivered[0][value]!=delivered[1][value] || delivered[0][value]!=delivered[2][value])sound_delivery=false;
      bool landing09=delivered[0][9]==neutral09;
      sound_delivery&=landing09 && delivered[0][86]==1 && delivered[0][87]==1;
      printf("Paired Giga sound attribution: roster=%u caster=%u stock=%u neutral09=%u delivered09=%u effect56=%u effect57=%u delivery_equal=%u\n",coop_context.players[0].character,seat,stock,neutral09,delivered[0][9],delivered[0][86],delivered[0][87],sound_delivery);
      printf("Paired native Giga: roster=%u seat=%u character=%u stock=%u world=%u hardware=%u active=%u samples=%llu commands=%u replay=%u\n",coop_context.players[0].character,seat,coop_context.players[seat].character,stock,count,hardware,active,(unsigned long long)samples,command_count[lane],replayed);
      if(!stock) {check(replayed,"paired Giga reached its active-effect checkpoint");check(RtlLoadSnapshotFromMemory(effect,effect_n),"paired Giga restores actual active effect after finishing audio capture");coop_combat_replay("paired Giga active effect survives actual rollback");}
    }
    bool audio_equal=command_count[0]==command_count[1] && !memcmp(commands[0],commands[1],command_count[0]);
    printf("Paired native Giga comparison: roster=%u seat=%u native_updates=%u commands_equal=%u effect_equal=%u\n",coop_context.players[0].character,seat,reference_count,audio_equal,effect_equal);
    all_equal&=audio_equal && sound_delivery && effect_equal;
  }
  if(!X2CoopRuntimeAttached())check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"paired Giga restores source attachment");
  check(RtlLoadSnapshotFromMemory(ready,n),"paired Giga restores its source encounter");free(paired);free(effect);
  if(!all_equal)coop_giga_pair_failures|=1u<<coop_context.players[0].character;
  if(coop_context.players[0].character==X2_COOP_ZERO)check(!coop_giga_pair_failures,"paired Giga effect cadence and attributed sound delivery match original native execution in both rosters");
}
