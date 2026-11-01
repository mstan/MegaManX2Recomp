/* Execute X2's original $00:E52E mapper with the existing interpreter core.
 * Only WRAM and verified LoROM reads are needed by this bounded routine.
 * This qualifies action conversion, not the full controller or gameplay. */
#include "x2_coop_context.h"
#include "interp816.h"
#include "sha256.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if(!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x);exit(1); } } while(0)
static uint8_t ram[0x20000],rom[0x180000];
static unsigned rom_size;
static int offset(uint32_t a) {
  unsigned bank=a>>16,word=a&65535;
  if(bank==0x7e || bank==0x7f) return (int)(a-0x7e0000);
  if(word<0x2000 && (bank&0x7f)<0x40) return (int)word;
  return -1;
}
static uint8_t read_bus(void *unused,uint32_t a) {
  (void)unused;
  int off=offset(a);
  if(off>=0) return ram[off];
  CHECK((a&65535)>=0x8000);
  unsigned pos=((a>>16)&127)*32768+(a&32767);
  CHECK(pos<rom_size);return rom[pos];
}
static void write_bus(void *unused,uint32_t a,uint8_t v) {
  (void)unused;
  int off=offset(a);CHECK(off>=0);ram[off]=v;
}
static unsigned word(const uint8_t *p) {return p[0]|(unsigned)p[1]<<8;}
int main(int argc,char **argv) {
  CHECK(argc==2);
  FILE *f=fopen(argv[1],"rb");CHECK(f);
  CHECK(!fseek(f,0,SEEK_END));long length=ftell(f);CHECK(length>0);rewind(f);
  if(length%32768==512) {CHECK(!fseek(f,512,SEEK_SET));length-=512;}
  CHECK(length<=(long)sizeof(rom));rom_size=(unsigned)length;
  CHECK(fread(rom,1,rom_size,f)==rom_size);fclose(f);
  uint8_t digest[32];sha256_compute(rom,rom_size,digest);
  const uint8_t expected[32]={0xf3,0x24,0x67,0x55,0xf6,0x08,0xa1,0xe1,
    0xdc,0x9c,0x84,0x8b,0x61,0xda,0x3b,0x82,0x4c,0x78,0x53,0xb2,0x9b,0x3b,0xe4,0x0d,
    0xf6,0xfc,0x7f,0x27,0x93,0xa8,0x87,0xed};
  CHECK(!memcmp(digest,expected,sizeof(digest)));
  Interp816 *cpu=interp816_init(NULL,read_bus,write_bus);CHECK(cpu);
  const uint8_t configurations[][6]={{0x40,0x80,0x20,8,4,0x10},{0xc0,0x30,0xa0,0,3,0xff},{0}};
  unsigned cases=0;
  for(unsigned config=0;config<3;++config) for(unsigned pad=0;pad<4096;++pad) {
    memset(ram,0,sizeof(ram));memcpy(ram+0xffc0,configurations[config],6);
    unsigned native=0;
    for(unsigned bit=0;bit<12;++bit) if(pad&(1u<<bit)) native|=0x8000u>>bit;
    ram[0xa8]=(uint8_t)native;ram[0xa9]=(uint8_t)(native>>8);
    ram[0xa0e]=0x5a;ram[0xa0f]=0xa5;
    cpu->e=false;interp816_setFlags(cpu,0x30);cpu->pc=0xe52e;
    cpu->k=cpu->db=0;cpu->dp=0;cpu->sp=0x1fd;
    ram[0x1fe]=0xff;ram[0x1ff]=0x7f;
    unsigned steps=0;
    while(cpu->pc!=0x8000 && steps++<256) interp816_runOpcode(cpu);
    CHECK(cpu->pc==0x8000 && cpu->sp==0x1ff);
    unsigned actions=X2CoopActions((uint16_t)pad,configurations[config]);
    CHECK(word(ram+0xa0e)==actions);
    CHECK(word(ram+0xa10)==0xa55a);
    CHECK(word(ram+0xa12)==(actions&~0xa55a));
    ++cases;
  }
  interp816_free(cpu);
  printf("X2 native input mapper: %u original-ROM cases match co-op actions and press edges\n",cases);
  return 0;
}
