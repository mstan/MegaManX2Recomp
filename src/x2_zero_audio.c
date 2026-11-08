#include "x2_zero_audio.h"
#include "snes/apu.h"
#include "snes/spc.h"
#include "snes/dsp.h"
#include <string.h>

static unsigned word(const uint8_t *p) {return p[0]|(unsigned)p[1]<<8;}
static unsigned bigword(const uint8_t *p) {return (unsigned)p[0]<<8|p[1];}
static void putbigword(uint8_t *p,unsigned v) {p[0]=(uint8_t)(v>>8);p[1]=(uint8_t)v;}
enum { CHARGE_BYTES=57, SABER_BYTES=86, IMPORT=0x3860,
       CHARGE_POINTER=0x1872+X2_ZERO_AUDIO_CHARGE*2,
       SABER_POINTER=0x1872+X2_ZERO_AUDIO_SABER*2 };
bool X2ZeroAudioHostLayoutValid(const uint8_t *rom,size_t size) {
  const size_t root=9u*32768u;
  if(!rom || size<root+300 || word(rom+root)!=300 || rom[root+2])return false;
  for(unsigned key=0;key<100;++key) {
    const uint8_t *entry=rom+root+key*3;
    unsigned relative=word(entry)|(unsigned)entry[2]<<16;if(!relative)continue;
    size_t p=root+(relative>>16)*32768u+(relative&32767);
    unsigned block=0;
    for(;block<64;++block) {
      if(p>size || size-p<4)return false;
      unsigned n=word(rom+p),target=word(rom+p+2);p+=4;
      if(!n)break;
      if(n>size-p || target+n>65536 ||
          (target<IMPORT+X2_ZERO_AUDIO_BYTES && target+n>IMPORT))return false;
      /* Stage-specific SFX banks use70..7C. Reserve only7D/7E and verify
       * that no original stage upload owns either pointer entry. */
      if(key!=1 && target<SABER_POINTER+2 && target+n>CHARGE_POINTER)return false;
      if(key==1 && !block) {
        if(target!=0x1870 || n!=7054 ||
            bigword(rom+p+CHARGE_POINTER-target) || bigword(rom+p+SABER_POINTER-target))return false;
      }
      p+=n;
    }
    if(block==64)return false;
  }
  return true;
}
bool X2ZeroAudioInstall(Apu *apu,const uint8_t data[X2_ZERO_AUDIO_BYTES]) {
  if(!apu || !data || apu->ram[0x1870]!=0x80 || apu->ram[0x1871]!=0x70)return false;
  if(bigword(apu->ram+CHARGE_POINTER)==IMPORT &&
      bigword(apu->ram+SABER_POINTER)==IMPORT+CHARGE_BYTES)return true;
  if(bigword(apu->ram+CHARGE_POINTER) || bigword(apu->ram+SABER_POINTER))return false;
  uint8_t relocated[X2_ZERO_AUDIO_BYTES];memcpy(relocated,data,sizeof(relocated));
  const unsigned starts[]={0x19a4,0x2d16},counts[]={CHARGE_BYTES,SABER_BYTES};
  unsigned offset=0;
  for(unsigned cue=0;cue<2;++cue) {
    for(unsigned channel=0;channel<8;++channel) {
      uint8_t *p=relocated+offset+1+channel*2;unsigned old=bigword(p);
      if(old<starts[cue] || old>=starts[cue]+counts[cue])return false;
      putbigword(p,IMPORT+offset+old-starts[cue]);
    }
    offset+=counts[cue];
  }
  /* Charge's original $16 loop targets19CF. The saber's two original voice
   * streams contain no internal jump operand beyond their header pointers.
   * Never scan arbitrary adjacent note bytes for values that look like PCs. */
  if(data[53]!=0x16 || bigword(data+54)!=0x19cf || data[56]!=0x17)return false;
  putbigword(relocated+54,IMPORT+0x19cf-0x19a4);
  bool empty=true;for(unsigned i=0;i<sizeof(relocated);++i)empty=empty && !apu->ram[IMPORT+i];
  if(!empty && memcmp(apu->ram+IMPORT,relocated,sizeof(relocated)))return false;
  /* All100 original X2 upload entries were bounded: stage SFX writes extend
   * from3400 at most through3855, and BRR directory starts3900. */
  memcpy(apu->ram+IMPORT,relocated,sizeof(relocated));
  putbigword(apu->ram+CHARGE_POINTER,IMPORT);
  putbigword(apu->ram+SABER_POINTER,IMPORT+CHARGE_BYTES);return true;
}
static bool wait_port(Apu *apu,unsigned port,unsigned value) {
  for(unsigned budget=1u<<20;budget;--budget) {
    if(apu->outPorts[port]==value)return true;
    apu_cycle(apu);
  }
  return false;
}
static void ports(Apu *apu,unsigned target,unsigned continuing,unsigned token) {
  apu_writePortNow(apu,2,(uint8_t)target);
  apu_writePortNow(apu,3,(uint8_t)(target>>8));
  apu_writePortNow(apu,1,(uint8_t)continuing);
  apu_writePortNow(apu,0,(uint8_t)token);
}
static bool upload(Apu *apu,const uint8_t *rom,size_t size,unsigned key) {
  /* Original CPU $00:83D5..84BB selects a relative 24-bit directory entry
   * at $09:8000. Subsequent driver transfers request F9 on port0. */
  size_t directory=9u*32768u+key*3u;
  if(directory+3>size)return false;
  size_t relative=word(rom+directory)|(size_t)rom[directory+2]<<16;
  size_t p=9u*32768u+relative;
  if(key && !apu_waitForTransferReady(apu,0,0xf9,1u<<20))return false;
  if(!wait_port(apu,0,0xaa) || !wait_port(apu,1,0xbb))return false;
  unsigned token=0xcc;
  for(unsigned block=0;block<16;++block) {
    if(p>size || size-p<4)return false;
    unsigned n=word(rom+p),target=word(rom+p+2);p+=4;
    if(n>size-p)return false;
    ports(apu,target,n!=0,token);
    if(!wait_port(apu,0,token))return false;
    if(!n)return true;
    for(unsigned i=0;i<n;++i) {
      /* The original STA $2140 writes counter then byte without an SPC
       * clock between the CPU bus bytes. Preserve that protocol here. */
      apu_writePortNow(apu,1,rom[p+i]);
      apu_writePortNow(apu,0,(uint8_t)i);
      if(!wait_port(apu,0,i&255))return false;
    }
    p+=n;token=((n-1)+3)&255;if(!token)token=3;
  }
  return false;
}
bool X2ZeroAudioPrepareOriginal(Apu *apu,const uint8_t *rom,size_t size) {
  if(!apu || !rom || size<10u*32768u)return false;
  apu_reset(apu);bool ok=true;
  for(unsigned key=0;key<3 && ok;++key) {
    ok=upload(apu,rom,size,key);
    if(ok)apu_runCycles(apu,32768);
  }
  return ok;
}
bool X2ZeroAudioRenderImported(const uint8_t *rom,size_t size,const uint8_t *data,unsigned command,
                               int16_t *stereo,unsigned frames) {
  if(!rom || size<10u*32768u || command>=0xf0 || !stereo || !frames || frames>32040u*16u)return false;
  Apu *apu=apu_init();if(!apu)return false;
  bool ok=X2ZeroAudioPrepareOriginal(apu,rom,size);
  if(ok && data)ok=X2ZeroAudioInstall(apu,data);
  if(ok) {
    /* Native $08:8409 sends the signed spatial argument on port1, then
     * command on port0; the original driver clears its input after receipt. */
    apu_writePortNow(apu,1,0);apu_writePortNow(apu,0,(uint8_t)command);
    dsp_trimSamples(apu->dsp,0);
    for(unsigned i=0;i<frames;++i) {
      while(apu->dsp->sampleWrite==apu->dsp->sampleRead)apu_runCycles(apu,32);
      if(dsp_getSamples(apu->dsp,stereo+i*2,1)!=1) {ok=false;break;}
    }
  }
  apu_free(apu);return ok;
}
bool X2ZeroAudioRenderOriginal(const uint8_t *rom,size_t size,unsigned command,
                               int16_t *stereo,unsigned frames) {
  return X2ZeroAudioRenderImported(rom,size,NULL,command,stereo,frames);
}
