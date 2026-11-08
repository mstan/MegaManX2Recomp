/* Bounded private import probe, linked against the unchanged native cores.
 * No game process, audio device, or owner profile is created. */
#include "x2_zero_audio.h"
#include "audio_trace.h"
#include "snes/apu.h"
#include "snes/spc.h"
#include "snes/dsp.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
uint64_t g_apu_timer0_total_ticks;
void audio_trace_on_sample(int16_t l,int16_t r,int dropped,uint32_t fill) {(void)l;(void)r;(void)dropped;(void)fill;}
void audio_trace_on_reg_write(uint8_t a,uint8_t v) {(void)a;(void)v;}
void audio_trace_on_consume(uint64_t i,uint32_t n,uint32_t a) {(void)i;(void)n;(void)a;}
void audio_trace_on_cpu_port_apply(uint8_t p,uint8_t v) {(void)p;(void)v;}
void audio_trace_on_spc_port_read(uint8_t p,uint8_t v) {(void)p;(void)v;}
void audio_trace_on_spc_port_write(uint8_t p,uint8_t v) {(void)p;(void)v;}
void audio_trace_on_shadow_div(double l,double r) {(void)l;(void)r;}
void audio_trace_on_faithful_div(double d) {(void)d;}
static int compare(const uint8_t *x2,const uint8_t *x3,size_t x3size,const uint8_t *sounds,unsigned original,unsigned imported) {
  if(!X2ZeroAudioHostLayoutValid(x2,1536u*1024u))return 1;
  Apu *a=apu_init(),*b=apu_init();if(!a || !b)return 1;
  if(!X2ZeroAudioPrepareOriginal(a,x3,x3size) || a->dsp->shadow || a->dsp->output_filter)return 1;
  /* Same genuine running driver/DSP/timer state for the matched pair. Only
   * replace its immutable global SFX bank with the original X2 bank. This
   * removes upload-duration phase differences; the independent probes still
   * exercise each ROM's actual IPL byte transfer in its original order. */
  Spc *spc=b->spc;Dsp *dsp=b->dsp;*b=*a;b->spc=spc;b->dsp=dsp;
  *spc=*a->spc;spc->apu=b;*dsp=*a->dsp;dsp->apu_ram=b->ram;
  unsigned p=9u*32768u;unsigned rel=x2[p+3]|(unsigned)x2[p+4]<<8|(unsigned)x2[p+5]<<16;
  p+=(rel>>16)*32768+(rel&32767);
  unsigned n=x2[p]|(unsigned)x2[p+1]<<8,target=x2[p+2]|(unsigned)x2[p+3]<<8;
  if(n!=7054 || target!=0x1870)return 1;
  memcpy(b->ram+target,x2+p+4,n);
  if(!X2ZeroAudioInstall(b,sounds))return 1;
  if(!X2ZeroAudioInstall(b,sounds))return 1;
  /* A normal global-bank upload clears unused pointer entries but does not
   * touch the reserved tail. Rebinding must accept its own exact payload. */
  memcpy(b->ram+target,x2+p+4,n);if(!X2ZeroAudioInstall(b,sounds))return 1;
  apu_writePortNow(a,1,0);apu_writePortNow(a,0,(uint8_t)original);
  apu_writePortNow(b,1,0);apu_writePortNow(b,0,(uint8_t)imported);
  dsp_trimSamples(a->dsp,0);dsp_trimSamples(b->dsp,0);
  unsigned different=0,active=0,first=32040*4,last=0;int16_t sa[2],sb[2];
  for(unsigned i=0;i<32040*4;++i) {
    while(a->dsp->sampleWrite==a->dsp->sampleRead)apu_runCycles(a,32);
    while(b->dsp->sampleWrite==b->dsp->sampleRead)apu_runCycles(b,32);
    if(dsp_getSamples(a->dsp,sa,1)!=1 || dsp_getSamples(b->dsp,sb,1)!=1)return 1;
    different+=memcmp(sa,sb,sizeof(sa))!=0;
    if(sa[0] || sa[1]) {++active;if(first==32040*4)first=i;last=i;}
  }
  printf("matched original X3/native X2 imported SPC: commands=%02x/%02x different=%u active=%u first=%u last=%u frames=128160\n",original,imported,different,active,first,last);
  if(original==2) {
    apu_writePortNow(a,1,0);apu_writePortNow(a,0,3);
    apu_writePortNow(b,1,0);apu_writePortNow(b,0,3);
    unsigned fade_different=0,late=0;
    for(unsigned i=0;i<8192;++i) {
      while(a->dsp->sampleWrite==a->dsp->sampleRead)apu_runCycles(a,32);
      while(b->dsp->sampleWrite==b->dsp->sampleRead)apu_runCycles(b,32);
      if(dsp_getSamples(a->dsp,sa,1)!=1 || dsp_getSamples(b->dsp,sb,1)!=1)return 1;
      fade_different+=memcmp(sa,sb,sizeof(sa))!=0;
      late+=i>=7168 && (sb[0] || sb[1]);
    }
    printf("matched original/imported charge stop03: different=%u late_active=%u frames=8192\n",fade_different,late);
    different+=fade_different+late;
  }
  apu_free(a);apu_free(b);return different || !active;
}
static int overlap(const uint8_t *rom,size_t size,const uint8_t *sounds) {
  for(unsigned order=0;order<2;++order) {
    Apu *a=apu_init();if(!a || !X2ZeroAudioPrepareOriginal(a,rom,size) || !X2ZeroAudioInstall(a,sounds))return 1;
    for(unsigned phase=0;phase<3;++phase) {
      unsigned command=phase==2?3:((phase^order)?0x7d:2);
      apu_writePortNow(a,1,0);apu_writePortNow(a,0,(uint8_t)command);dsp_trimSamples(a->dsp,0);
      unsigned late=0;int16_t sample[2];
      for(unsigned i=0;i<16020;++i) {
        while(a->dsp->sampleWrite==a->dsp->sampleRead)apu_runCycles(a,32);
        if(dsp_getSamples(a->dsp,sample,1)!=1)return 1;
        late+=i>=14996 && (sample[0] || sample[1]);
      }
      printf("native charge arbitration: order=%u phase=%u command=%02x late_active=%u voices=",order,phase,command,late);
      for(unsigned v=0;v<8;++v)printf("%u:%02x/%u/%d/p%u/v%d:%d%s",v,a->dsp->channel[v].srcn,a->dsp->channel[v].gain,a->dsp->channel[v].sampleOut,a->dsp->channel[v].pitch,a->dsp->channel[v].volumeL,a->dsp->channel[v].volumeR,v==7?"\n":",");
      if((phase<2 && !late) || (phase==2 && late))return 1;
    }
    apu_free(a);
  }
  return 0;
}
int main(int argc,char **argv) {
  if(argc!=4 && argc!=5 && argc!=6)return 2;
  FILE *f=fopen(argv[1],"rb");if(!f)return 2;
  if(fseek(f,0,SEEK_END))return 2;long size=ftell(f);rewind(f);
  if(size!=2*1024*1024 && size!=1536*1024)return 2;
  uint8_t *rom=malloc((size_t)size);if(!rom)return 2;
  if(fread(rom,1,(size_t)size,f)!=(size_t)size || fgetc(f)!=EOF)return 2;fclose(f);
  unsigned command=(unsigned)strtoul(argv[2],NULL,0),frames=32040*4;
  int16_t *pcm=malloc((size_t)frames*4);if(!pcm)return 2;
  uint8_t imported[X2_ZERO_AUDIO_BYTES];const uint8_t *sounds=NULL;
  if(argc>=5) {
    f=fopen(argv[4],"rb");if(!f)return 2;
    if(fseek(f,0x48d64,SEEK_SET) || fread(imported,1,57,f)!=57 ||
       fseek(f,0x4a0d6,SEEK_SET) || fread(imported+57,1,86,f)!=86)return 2;
    fclose(f);sounds=imported;
  }
  if(argc==6) {
    if(!strcmp(argv[5],"overlap")) {int result=overlap(rom,(size_t)size,sounds);free(pcm);free(rom);return result;}
    uint8_t *x3=malloc(2u*1024u*1024u);f=fopen(argv[4],"rb");if(!x3 || !f)return 2;
    if(fread(x3,1,2u*1024u*1024u,f)!=2u*1024u*1024u || fgetc(f)!=EOF)return 2;fclose(f);
    int result=compare(rom,x3,2u*1024u*1024u,sounds,command,(unsigned)strtoul(argv[5],NULL,0));
    free(pcm);free(rom);free(x3);return result;
  }
  int ok=X2ZeroAudioRenderImported(rom,(size_t)size,sounds,command,pcm,frames);
  if(ok) {
    unsigned active=0,first=frames,last=0;int lo=0,hi=0;
    for(unsigned i=0;i<frames;++i) {
      if(pcm[i*2] || pcm[i*2+1]) {++active;if(first==frames)first=i;last=i;}
      if(pcm[i*2]<lo)lo=pcm[i*2];if(pcm[i*2]>hi)hi=pcm[i*2];
    }
    printf("original X3 SPC command=%02x frames=%u active=%u first=%u last=%u range=%d..%d\n",command,frames,active,first,last,lo,hi);
    f=fopen(argv[3],"wb");if(!f || fwrite(pcm,4,frames,f)!=frames)ok=0;if(f)fclose(f);
  }
  free(pcm);free(rom);return ok?0:1;
}
