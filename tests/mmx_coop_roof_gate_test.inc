/* G029/G081: qualify the standing-shape gate, independently of traversal.
 * Start a real dash, bypass approach once, then let native input/physics end
 * it at an authored roof where X fits standing and imported Zero does not.
 * Never supply action, shape, grounding, ceiling or transition results. */
static unsigned coop_roof_gate_seen,coop_roof_gate_bad;
static bool coop_roof_gate_blocked(const uint8_t *b,unsigned top) {
  int x=(int)coop_word(b+5),y=(int)coop_word(b+8)-(int)top;
  for(int dx=-6;dx<=6;dx+=6) {
    int tile=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,x+dx,y);
    /* Native ceiling table08:D044 maps13 to D351 (no collision), while
     * 33..3D use D0DC and3E/3F retain that solid ceiling response. */
    if(tile>=0x33)return true;
  }
  return false;
}
static void coop_roof_gate_protect(unsigned zero,bool stock) {
  if(stock)g_ram[X2_COOP_BODY+0x28]=128;
  else for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;
  (void)zero;
}
static void coop_roof_gate_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap);
  check(source!=NULL,"native standing-gate source allocates");size_t n=RtlSaveSnapshotToMemory(source,cap);
  check(n,"actual enrolled body-room standing-gate source saves");
  unsigned zero=coop_context.players[0].character==X2_COOP_ZERO?0:1,roster=coop_context.players[0].character;
  for(unsigned lane=0;lane<2;++lane) {
    bool stock=!lane;check(RtlLoadSnapshotFromMemory(source,n),"standing-gate lanes restore the identical authored room");
    if(stock) {
      check(X2CoopContextSelect(&coop_context,g_ram,zero),"original standing control projects the same source body");
      coop_context.anchor=(uint8_t)zero;check(X2CoopRuntimeDetach(),"standing-gate reference uses the original X controller and geometry");
      g_ram[X2_COOP_BODY+0x27]=5;
    } else for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x27]=(uint8_t)(128|(seat==zero?5:9));
    unsigned settled=0,lives=g_ram[0x1fb3];const uint8_t *b=NULL;
    for(;settled<120;++settled) {
      coop_roof_gate_protect(zero,stock);coop_charged_native_frame(0,1);b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(zero);
      if(settled>=1 && (b[0x2b]&4) && !b[2])break;
    }
    check(settled<120,"native standing-gate source reaches real grounded idle with released input");
    unsigned start=coop_word(b+5),prepared=0;
    for(;prepared<24;++prepared) {
      coop_roof_gate_protect(zero,stock);coop_charged_native_frame((SNES_PAD_RIGHT|SNES_PAD_A)<<((stock?0:zero)*12),1);
      b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(zero);
      if(b[2]==0x14 && coop_word(b+0x20)==0xb045 && (b[0x2b]&4) && (int16_t)coop_word(b+0x1a)>=0x300 && coop_word(b+5)>=start+4)break;
    }
    check(prepared<24,"real native Right Dash establishes the standing-gate motion prerequisite");
    uint8_t *placed=stock?g_ram+X2_COOP_BODY:coop_hurt_body(zero);
    coop_place(placed,1384,943);memcpy(placed+0x22,placed+5,2);memcpy(placed+0x24,placed+8,2);
    if(!stock) {uint8_t *other=coop_hurt_body(zero^1);coop_place(other,1336,943);memcpy(other+0x22,other+5,2);memcpy(other+0x24,other+8,2);memset(other+0x1a,0,4);other[4]=other[7]=0;}
    printf("Native standing-gate prerequisite: stock=%u roster=%u zero=%u dash_frames=%u action=%02x/%02x box=%04x xy=%u,%u Xhead=%u Zerohead=%u dashhead=%u floor=%02x locks=%02x/%02x/%02x\n",stock,roster,zero,prepared,placed[2],placed[3],coop_word(placed+0x20),coop_word(placed+5),coop_word(placed+8),coop_roof_gate_blocked(placed,15),coop_roof_gate_blocked(placed,23),coop_roof_gate_blocked(placed,9),X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,1384,960),g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f63]);
    for(int dx=-6;dx<=6;dx+=6)printf("Native standing-gate tiles: stock=%u roster=%u x=%d Xhead=%02x Zerohead=%02x dashhead=%02x\n",stock,roster,1384+dx,
        X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,1384+dx,943-15),
        X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,1384+dx,943-23),
        X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,1384+dx,943-9));
    check(!coop_roof_gate_blocked(placed,15) && coop_roof_gate_blocked(placed,23) && !coop_roof_gate_blocked(placed,9) &&
        X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,1384,960)==0x34 && !g_ram[0x1f24] && !g_ram[0x1f2b] && !g_ram[0x1f63],
        "authored gate fits original X standing and actual dash geometry but blocks imported Zero standing");
    uint8_t energy[2][X2_COOP_ENERGY_BYTES];
    if(!stock) {X2CoopContextCapture(&coop_context,g_ram);for(unsigned seat=0;seat<2;++seat)memcpy(energy[seat],coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES);}
    unsigned valid_x=0,invalid_zero=0,replayed=0;
    for(unsigned tick=0;tick<16;++tick) {
      coop_roof_gate_protect(zero,stock);coop_charged_native_frame((SNES_PAD_RIGHT|SNES_PAD_A)<<((stock?0:zero)*12),1);
      b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(zero);bool roof=coop_roof_gate_blocked(b,23);
      bool standing=coop_word(b+0x20)==0xa153 && (b[0x2b]&4);
      valid_x+=stock && standing && !coop_roof_gate_blocked(b,15) && roof;
      invalid_zero+=!stock && standing && roof;
      printf("Native standing-gate sample: stock=%u roster=%u tick=%u xy=%u,%u action=%02x/%02x ground=%02x box=%04x Xhead=%u Zerohead=%u velocity=%04x HP=%u\n",stock,roster,tick,coop_word(b+5),coop_word(b+8),b[2],b[3],b[0x2b],coop_word(b+0x20),coop_roof_gate_blocked(b,15),roof,coop_word(b+0x1a),b[0x27]&127);
      if(!stock && standing && roof && !replayed) {coop_combat_replay("actual native Zero standing-box ceiling violation preserves canonical rollback");replayed=1;}
    }
    check(g_ram[0x1fb3]==lives && (b[0x27]&127)==5,"native standing-gate observation preserves tested health and team lives");
    if(stock) {check(valid_x,"original X positively reaches a legal standing box beneath the same native roof");check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"original standing control restores co-op attachment");}
    else {
      X2CoopContextCapture(&coop_context,g_ram);bool resources=(coop_hurt_body(zero^1)[0x27]&127)==9;
      for(unsigned seat=0;seat<2;++seat)resources=resources && !memcmp(energy[seat],coop_context.players[seat].energy,X2_COOP_ENERGY_BYTES);
      check(resources,"standing-gate counterpart and personal reserves remain intact");
      if(invalid_zero)coop_roof_gate_bad|=1u<<roster;coop_roof_gate_seen|=1u<<roster;
    }
    printf("Native standing-gate decision: stock=%u roster=%u valid_X_standing=%u invalid_Zero_standing=%u replayed=%u lives=%u/%u\n",stock,roster,valid_x,invalid_zero,replayed,g_ram[0x1fb3],lives);
  }
  check(RtlLoadSnapshotFromMemory(source,n),"native standing-gate test restores its untouched source");free(source);
}
