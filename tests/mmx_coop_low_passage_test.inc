/* ZER-011: native dash, one entrance teleport into the qualified low roof,
 * then original physics only for the tested body. No action/shape is supplied. */
static unsigned coop_low_passage_bad,coop_low_passage_seen;
static void coop_low_passage_guard(unsigned zero,bool stock,bool follow) {
  for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+0x26] && !(g_ram[d+0x26]&128))coop_place(g_ram+d,6000,coop_word(g_ram+d+8));
  for(unsigned d=0x1318;d<0x1518;d+=64)if(g_ram[d])coop_place(g_ram+d,6000,coop_word(g_ram+d+8));
  if(stock)g_ram[X2_COOP_BODY+0x28]=128;
  else {
    for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;
    if(follow) {const uint8_t *b=coop_hurt_body(zero);uint8_t *other=coop_hurt_body(zero^1);coop_place(other,coop_word(b+5)-48,943);memcpy(other+0x22,other+5,2);memcpy(other+0x24,other+8,2);memset(other+0x1a,0,4);other[4]=other[7]=0;}
  }
}
static bool coop_low_passage_standing_blocked(const uint8_t *b) {
  /* Imported Zero's actual standing first rectangle: centerY=-5, halfH18,
   * halfW6. Read the real roof at its upper edge, without changing geometry. */
  int y=(int)coop_word(b+8)-23,x=(int)coop_word(b+5);
  for(int dx=-6;dx<=6;dx+=6) {
    int tile=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,x+dx,y);
    if(tile==0x13 || tile>=0x33)return true;
  }
  return false;
}
static void coop_low_passage_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap);check(source!=NULL,"actual low passage source allocates");
  size_t n=RtlSaveSnapshotToMemory(source,cap);check(n,"native body-room low passage saves");
  check(interp_bridge_add_pre_opcode_hook(0x00ce73,coop_item_update_observe),"low passage reuses the actual native world boundary");
  unsigned zero=coop_context.players[0].character==X2_COOP_ZERO?0:1,roster=coop_context.players[0].character;
  for(unsigned lane=0;lane<2;++lane) {
    bool stock=!lane;check(RtlLoadSnapshotFromMemory(source,n),"low passage lanes restore the identical authored room");
    if(stock) {check(X2CoopContextSelect(&coop_context,g_ram,zero),"original dash projects the tested body's actual source");coop_context.anchor=(uint8_t)zero;check(X2CoopRuntimeDetach(),"low passage reference uses original X's native controller");}
    unsigned lives=g_ram[0x1fb3];
    if(stock)g_ram[X2_COOP_BODY+0x27]=5;
    else for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x27]=(uint8_t)(128|(seat==zero?5:9));
    uint8_t energy[2][X2_COOP_ENERGY_BYTES];
    if(!stock) {X2CoopContextCapture(&coop_context,g_ram);for(unsigned seat=0;seat<2;++seat)memcpy(energy[seat],coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES);}
    const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(zero);unsigned settled=0;
    for(;settled<120;++settled) {
      coop_low_passage_guard(zero,stock,false);coop_charged_native_frame(0,1);
      b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(zero);if(settled>=1 && (b[0x2b]&4) && !b[2])break;
    }
    printf("Native passage grounded prerequisite: stock=%u roster=%u frames=%u xy=%u,%u action=%02x/%02x ground=%02x forced=%02x locks=%02x/%02x/%02x\n",stock,roster,settled,coop_word(b+5),coop_word(b+8),b[2],b[3],b[0x2b],b[0xa3],g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f63]);
    check(settled<120,"original neutral physics supplies actual grounded idle and released input before Dash");
    unsigned start=coop_word(b+5),prepared=0;
    for(;prepared<24;++prepared) {
      coop_low_passage_guard(zero,stock,false);coop_charged_native_frame((SNES_PAD_RIGHT|SNES_PAD_A)<<((stock?0:zero)*12),1);
      b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(zero);
      if((b[0x2b]&4) && (int16_t)coop_word(b+0x1a)>=0x300 && (int)coop_word(b+5)-(int)start>=4)break;
    }
    printf("Native passage dash preparation: stock=%u roster=%u zero=%u frames=%u xy=%u,%u action=%02x/%02x ground=%02x velocity=%04x box=%04x held=%02x edge=%02x\n",stock,roster,zero,prepared,coop_word(b+5),coop_word(b+8),b[2],b[3],b[0x2b],coop_word(b+0x1a),coop_word(b+0x20),b[0x37],b[0x3b]);
    check(prepared<24,"real original controls establish a moving grounded dash before the entrance bypass");
    uint8_t *placed=stock?g_ram+X2_COOP_BODY:coop_hurt_body(zero);coop_place(placed,1384,943);memcpy(placed+0x22,placed+5,2);memcpy(placed+0x24,placed+8,2);
    check(coop_low_passage_standing_blocked(placed) && X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,1384,960)==0x34,"entrance bypass places the real dash under the actual obstructed standing roof");
    unsigned inside=0,invalid=0,exited=0,replayed=0,furthest=1384;
    for(unsigned tick=0;tick<80;++tick) {
      coop_low_passage_guard(zero,stock,true);
      unsigned pad=SNES_PAD_RIGHT|(tick<6 || tick>=18?SNES_PAD_A:0);
      coop_charged_native_frame(pad<<((stock?0:zero)*12),1);
      b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(zero);unsigned x=coop_word(b+5),y=coop_word(b+8);
      if(x>furthest)furthest=x;
      bool roof=coop_low_passage_standing_blocked(b);
      if(roof) {++inside;invalid+=coop_word(b+0x20)==0xa153;}
      if(tick<6 || (roof && coop_word(b+0x20)==0xa153))printf("Native low passage sample: stock=%u roster=%u tick=%u xy=%u,%u roof=%u ground=%02x action=%02x/%02x velocity=%04x box=%04x\n",stock,roster,tick,x,y,roof,b[0x2b],b[2],b[3],coop_word(b+0x1a),coop_word(b+0x20));
      if(!stock && roof && !replayed) {coop_combat_replay("actual Zero dash under the native low roof retains canonical rollback");replayed=1;}
      if(inside && !roof && x>1384+16 && y==943) {exited=tick+1;break;}
    }
    printf("Native low passage decision: stock=%u roster=%u zero=%u inside=%u obstructed_standing=%u exit=%u rightmost=%u HP=%u lives=%u/%u\n",stock,roster,zero,inside,invalid,exited,furthest,b[0x27]&127,g_ram[0x1fb3],lives);
    if(stock) {
      check(inside && exited && furthest>1384+16,"original dash naturally traverses the actual roof and emerges without further position assistance");
      check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original passage control restores co-op attachment");
    } else {
      X2CoopContextCapture(&coop_context,g_ram);bool resources=true;for(unsigned seat=0;seat<2;++seat)resources=resources && !memcmp(energy[seat],coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES);
      if(!inside || !exited || invalid || !resources || (b[0x27]&127)!=5 || (coop_hurt_body(zero^1)[0x27]&127)!=9 || g_ram[0x1fb3]!=lives)coop_low_passage_bad|=1u<<roster;
      coop_low_passage_seen|=1u<<roster;coop_combat_replay("actual low-roof exit or blocked dash outcome retains canonical rollback");
    }
  }
  check(RtlLoadSnapshotFromMemory(source,n),"low passage restores the untouched native room");free(source);
}
