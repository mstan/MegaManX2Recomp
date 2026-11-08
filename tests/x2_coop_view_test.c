#include "x2_coop_view.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"FAIL %d: %s\n",__LINE__,#x);exit(1);}}while(0)
static void put(uint8_t *p,unsigned v){p[0]=(uint8_t)v;p[1]=(uint8_t)(v>>8);}
int main(void){
  static uint8_t ram[0x20000],saved[X2_COOP_VIEW_STATE_BYTES],again[X2_COOP_VIEW_STATE_BYTES];
  X2CoopContext players={0};players.initialized=1;players.anchor=players.current=0;
  ram[0xd1]=ram[0xd2]=4;ram[X2_COOP_BODY+0x27]=16;ram[X2_COOP_BODY+0xe]=1;
  put(ram+X2_COOP_BODY+5,228);put(ram+X2_COOP_BODY+8,260);
  for(unsigned i=0;i<2;++i){players.players[i].status=X2_COOP_ALIVE;players.players[i].body[0x27]=16;players.players[i].body[0xe]=1;}
  put(players.players[1].body+5,2128);put(players.players[1].body+8,2160);
  X2CoopViewState state={0};state.initialized=1;state.valid=state.camera_valid=3;
  for(unsigned seat=0;seat<2;++seat){state.limits[seat][1]=state.current[seat][1]=4096;state.limits[seat][3]=state.current[seat][3]=4096;}
  state.camera[0][0]=state.camera[0][1]=100;state.camera[1][0]=state.camera[1][1]=2000;
  X2CoopViewsConfigure(true);X2CoopViewsSetState(&state);
  CHECK(X2CoopViewsContains(ram,&players,110,110,0,256,0,224,0,false));
  CHECK(X2CoopViewsContains(ram,&players,2100,2100,0,256,0,224,0,false));
  CHECK(!X2CoopViewsContains(ram,&players,110,2100,0,256,0,224,0,false));
  CHECK(!X2CoopViewsContains(ram,&players,1100,1100,0,256,0,224,0,false));
  CHECK(X2CoopViewsNearest(ram,&players,2100,2100)==1);
  players.players[1].body[0x30]=1;CHECK(X2CoopViewsNearest(ram,&players,2100,2100)==0);players.players[1].body[0x30]=0;
  X2CoopViewsMark(0xfa02,true);X2CoopViewsSave(saved);CHECK(X2CoopViewsSeen(0xfa02));
  X2CoopViewsMark(0xfa02,false);CHECK(X2CoopViewsLoad(saved,sizeof(saved),true));
  X2CoopViewsConfigure(true);CHECK(X2CoopViewsSeen(0xfa02));
  CHECK(X2CoopViewsForPlayer(ram,&players,1,false).x==2000);
  X2CoopViewsSave(again);CHECK(!memcmp(saved,again,sizeof(saved)));
  saved[0]=4;CHECK(!X2CoopViewsLoad(saved,sizeof(saved),true));
  X2CoopViewsSave(saved);CHECK(!memcmp(saved,again,sizeof(saved)));
  X2CoopViewsAdoptPlayer(ram,&players,1,false);
  CHECK((ram[0x1e5d]|ram[0x1e5e]<<8)==2000 && (ram[0x1e7a]|ram[0x1e7b]<<8)==2000);
  CHECK((ram[0x1e60]|ram[0x1e61]<<8)==2000 && (ram[0x1e7c]|ram[0x1e7d]<<8)==2000);
  CHECK(players.anchor==0 && players.current==0);
  /* A stationary body retains the incremental native room pan, including
   * a mid-pan save/load and re-enabling presentation. */
  state=*X2CoopViewsState();state.current[1][0]=2000;state.limits[1][0]=2100;
  put(ram+0x1e84,128);put(ram+0x1e86,128);put(ram+0x1e80,160);put(ram+0x1e82,160);put(ram+0x1e62,2);put(ram+0x1e64,16);
  put(players.players[1].body+0x22,2128);put(players.players[1].body+0x24,2160);
  X2CoopViewsSetState(&state);X2CoopViewsEndFrame(ram,&players,false,false);
  CHECK(X2CoopViewsState()->current[1][0]==2002);
  X2CoopViewsSave(saved);X2CoopViewsEndFrame(ram,&players,false,false);
  CHECK(X2CoopViewsState()->camera[1][0]==2002);
  CHECK(X2CoopViewsLoad(saved,sizeof(saved),true));X2CoopViewsConfigure(true);X2CoopViewsEndFrame(ram,&players,false,false);
  CHECK(X2CoopViewsState()->camera[1][0]==2002);
  X2CoopViewsConfigure(false);CHECK(!X2CoopViewsIndependent());
  puts("X2 independent view component checks passed");return 0;
}
