#include "x2_zero_animation.h"
#include <stdlib.h>
#include <string.h>

enum { GRAPH_RECORDS=512, ZERO_SEQUENCES=136 };
typedef struct AnimationGraph {
  uint8_t records[GRAPH_RECORDS][3];
  uint16_t count, loop;
} AnimationGraph;
static unsigned word(const uint8_t *p) {return p[0]|(unsigned)p[1]<<8;}
static size_t lorom(unsigned pc) {return ((pc>>16)&127)*32768+(pc&32767);}
static bool graph(AnimationGraph *g,const uint8_t *bytes,size_t size,unsigned p,unsigned directory) {
  unsigned seen[GRAPH_RECORDS];
  g->count=0;g->loop=0;
  while(g->count<GRAPH_RECORDS) {
    for(unsigned i=0;i<g->count;++i) if(seen[i]==p) {g->loop=(uint16_t)i;return true;}
    if(p<directory || p>size || size-p<3 || !bytes[p] || bytes[p+2]>=117) return false;
    seen[g->count]=p;memcpy(g->records[g->count++],bytes+p,3);
    unsigned flags=bytes[p+1];p+=3;
    if(flags&128) {
      if(p>size || size-p<2) return false;
      int next=(int)p+(int16_t)word(bytes+p);
      if(next<0)return false;
      p=(unsigned)next;
    }
  }
  return false;
}
bool X2ZeroAnimationMapBuild(X2ZeroAnimationMap *out,const uint8_t *rom,
                              size_t size,const X2ZeroAssets *assets) {
  if(!out || !rom || !assets || size<lorom(0x2fa006)) return false;
  size_t table=lorom(0x2fa000);
  unsigned base=word(rom+table)|(unsigned)rom[table+2]<<16;
  unsigned next=word(rom+table+3)|(unsigned)rom[table+5]<<16;
  if((base>>16)!=0x2f || (next>>16)!=0x2f || base<0x2f8000 || next<=base) return false;
  size_t begin=lorom(base),length=next-base;
  if(begin>size || length>size-begin || length<2) return false;
  const uint8_t *native=rom+begin,*zero=X2ZeroAssetsAnimation(assets);
  unsigned directory=word(native);
  if(directory<2 || directory>length || directory>4096) return false;
  for(unsigned i=0;i*2<directory;++i) {
    unsigned p=word(native+i*2);
    if(p<(i+1)*2 || p>=length) return false;
    if(p<directory)directory=p;
  }
  if(directory&1 || directory/2>256) return false;
  AnimationGraph *sources=calloc(ZERO_SEQUENCES,sizeof(*sources));
  if(!sources)return false;
  bool valid[ZERO_SEQUENCES];
  for(unsigned i=0;i<ZERO_SEQUENCES;++i)
    valid[i]=graph(sources+i,zero,X2_ZERO_ANIMATION_BYTES,word(zero+i*2),272);
  X2ZeroAnimationMap result={0};result.native_sequences=(uint16_t)(directory/2);
  AnimationGraph candidate;
  for(unsigned i=0;i<result.native_sequences;++i) {
    if(!graph(&candidate,native,length,word(native+i*2),directory))continue;
    for(unsigned j=0;j<ZERO_SEQUENCES;++j) {
      if(valid[j] && candidate.count==sources[j].count && candidate.loop==sources[j].loop &&
          !memcmp(candidate.records,sources[j].records,candidate.count*3)) {
        result.offsets[i]=(uint16_t)word(zero+j*2);++result.matched;break;
      }
    }
  }
  result.exact=result.matched;
  /* X3's native X and Zero directories share sequence keys at $3F:8000.
   * These X2 graphs match X3 X byte-for-byte. Zero's corresponding graph
   * includes extra hair/follow-through frames, so it cannot match X2's X
   * graph directly. The ROM-backed check independently verifies every alias
   * against both original ROMs and the imported Zero directory. */
  static const uint8_t aliases[][2]={
    {0x01,0x01},{0x02,0x02},{0x03,0x03},{0x04,0x05},{0x05,0x06},{0x06,0x07},
    {0x13,0x16},{0x14,0x17},{0x15,0x18},{0x16,0x19},
    {0x4a,0x51},{0x4b,0x52},{0x4c,0x53},{0x4d,0x55},{0x4e,0x56},{0x4f,0x57},
    {0x5c,0x66},{0x5d,0x67},{0x5e,0x68},{0x5f,0x69}
  };
  for(unsigned i=0;i<sizeof(aliases)/sizeof(aliases[0]);++i) {
    unsigned native_id=aliases[i][0],zero_id=aliases[i][1];
    if(native_id>=result.native_sequences || result.offsets[native_id] || !valid[zero_id]) {free(sources);return false;}
    result.offsets[native_id]=(uint16_t)word(zero+zero_id*2);++result.matched;
  }
  /* X2's teleport landing70 and X3's7E have the same transition and final
   * sentinel. X2 holds its last transition pose; original X3 Zero holds
   * idle. Native $08:A624 consumes the sentinel and returns to player control.
   * Validate that sole difference before using Zero's original graph. */
  const AnimationGraph *landing=sources+0x7e;
  if(result.native_sequences<=0x70 || result.offsets[0x70] || !valid[0x7e] ||
      !graph(&candidate,native,length,word(native+0x70*2),directory) || candidate.count<2 ||
      candidate.count!=landing->count || candidate.loop!=candidate.count-1 || landing->loop!=candidate.loop) {
    free(sources);return false;
  }
  unsigned last=candidate.count-1;
  if(memcmp(candidate.records,landing->records,last*3) ||
      candidate.records[last][0]!=255 || candidate.records[last][1]!=128 || candidate.records[last][2]!=62 ||
      landing->records[last][0]!=255 || landing->records[last][1]!=128 || landing->records[last][2]!=0) {
    free(sources);return false;
  }
  result.offsets[0x70]=(uint16_t)word(zero+0x7e*2);++result.matched;
  /* Follow X1's Hadouken adapter: Zero's original forward-burst30 and
   * recovery34 present this X2-specific attack. This is an explicit visual
   * adaptation, not an exact graph alias. Shoryuken uses Zero's original
   * brace5B, rising52, falling55 and landing5A graphs. The original native
   * action42 requests these phases at $08:B455/B48D/B4C2/B4D2. Native X2
   * events/timing and the imported X3 records remain untouched. */
  static const uint8_t adaptations[][2]={
    {0x79,0x30},{0x7a,0x34},{0x81,0x5b},{0x82,0x52},{0x83,0x55},{0x84,0x5a}
  };
  for(unsigned i=0;i<sizeof(adaptations)/sizeof(adaptations[0]);++i) {
    unsigned id=adaptations[i][0],source=adaptations[i][1];
    if(id>=result.native_sequences || result.offsets[id] || !valid[source]) {free(sources);return false;}
    result.offsets[id]=(uint16_t)word(zero+source*2);++result.matched;
  }
  free(sources);*out=result;return true;
}
static bool record(const X2ZeroAssets *a,unsigned offset,X2ZeroAnimation *s) {
  const uint8_t *bytes=X2ZeroAssetsAnimation(a);
  if(!bytes || offset<272 || offset+3>X2_ZERO_ANIMATION_BYTES || !bytes[offset] || bytes[offset+2]>=117) {
    memset(s,0,sizeof(*s));return false;
  }
  s->offset=(uint16_t)offset;s->timer=bytes[offset];s->flags=bytes[offset+1];s->pose=bytes[offset+2];s->valid=1;
  return true;
}
bool X2ZeroAnimationStart(const X2ZeroAnimationMap *map,const X2ZeroAssets *a,unsigned sequence,X2ZeroAnimation *s) {
  if(!s)return false;
  if(!map || sequence>=map->native_sequences || sequence>=256 || !map->offsets[sequence]) {
    memset(s,0,sizeof(*s));return false;
  }
  return record(a,map->offsets[sequence],s);
}
bool X2ZeroAnimationAdvance(const X2ZeroAssets *a,X2ZeroAnimation *s) {
  if(!s || !X2ZeroAnimationValid(s) || !s->valid)return false;
  if(--s->timer)return true;
  const uint8_t *bytes=X2ZeroAssetsAnimation(a);
  int next=s->offset+3;
  if(!bytes) {memset(s,0,sizeof(*s));return false;}
  if(s->flags&128) {
    if(next+2>X2_ZERO_ANIMATION_BYTES) {memset(s,0,sizeof(*s));return false;}
    next+=(int16_t)word(bytes+next);
  }
  if(next<0) {memset(s,0,sizeof(*s));return false;}
  return record(a,(unsigned)next,s);
}
