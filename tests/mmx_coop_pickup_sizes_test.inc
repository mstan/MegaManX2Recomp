/* RES-007: compare actual original item updates, not a replacement grant.
 * Only the ordinary uninitialized drop, positions and initial inventory are
 * prerequisites. Contact/refill/overflow/retirement results stay native. */
static void coop_pickup_sizes_check(void) {
  const size_t cap=2u*1024u*1024u;uint8_t *saved=malloc(cap);
  check(saved!=NULL,"remaining pickup-size fixture allocates");
  size_t n=RtlSaveSnapshotToMemory(saved,cap);check(n,"pickup-size source saves");
  struct PickupResult {unsigned hp,lives;uint16_t energy[X2_COOP_ENERGY_BYTES/2];uint8_t tanks[4];};
  for(unsigned kind=1;kind<=2;++kind)for(unsigned large=0;large<2;++large)
  for(unsigned scenario=0;scenario<5;++scenario)for(unsigned seat=0;seat<2;++seat) {
    if(getenv("MMX2_PICKUP_FULL_TANK_PROBE") && (kind!=2 || scenario<3))continue;
    struct PickupResult reference={0};
    for(unsigned stock=1;stock!=~0u;--stock) {
      if(!X2CoopRuntimeAttached())check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"pickup comparison restores its roster");
      check(RtlLoadSnapshotFromMemory(saved,n),"each pickup lane restores the same native world");
      if(stock)check(X2CoopRuntimeDetach(),"pickup amounts use original detached-game reference");
      else {
        /* The focused host's movement prerequisite leaves bodies7px apart.
         * Separate the noncollector on verified native ground; otherwise
         * P1 legitimately wins the overlapping contact in a P2 test. */
        const uint8_t *c=seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
        unsigned cx=coop_word(c+5),cy=coop_word(c+8);uint16_t x,y;
        check(X2CoopContextSelect(&coop_context,g_ram,seat^1),"noncollector placement projects its actual geometry");
        check(X2CoopFindLandingNear(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,
            coop_context.players[seat^1].character,(int)cx,(int)cy,&x,&y) && abs((int)x-(int)cx)>=32,
            "only the intended collector overlaps the drop on actual safe terrain");
        uint8_t *b=g_ram+X2_COOP_BODY;coop_place(b,x,y);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);
        b[4]=b[7]=0;memset(b+0x1a,0,4);
        check(X2CoopContextSelect(&coop_context,g_ram,0),"separated pickup returns original world ownership");
      }
      unsigned maximum=g_ram[0x1fd1];check(maximum>=16,"pickup-size initial maximum is native and sufficient");
      for(unsigned player=0;player<(stock?1u:2u);++player) {
        if(!stock)check(X2CoopContextSelect(&coop_context,g_ram,player),"pickup prerequisites project their own body/inventory");
        bool collector=stock || player==seat;
        unsigned hp=!collector?4:kind==1 || !scenario?8:scenario==1?maximum-1:maximum;
        g_ram[X2_COOP_BODY+0x27]=(uint8_t)(128|hp);g_ram[X2_COOP_BODY+0x28]=128;
        g_ram[X2_COOP_BODY+0x33]=(uint8_t)(kind==1 && scenario==1?0:2);
        for(unsigned w=0;w<X2_COOP_ENERGY_BYTES/2;++w) {
          unsigned value=!collector?10*256+64:28*256;
          if(collector && kind==1) {
            if(!w && scenario<=1)value=4*256;
            if(!w && scenario==2)value=27*256+128;
            if(w==1 && scenario==3)value=4*256;
          }
          g_ram[X2_COOP_ENERGY+w*2]=(uint8_t)value;
          g_ram[X2_COOP_ENERGY+w*2+1]=(uint8_t)(192|(value>>8));
        }
      }
      if(!stock)check(X2CoopContextSelect(&coop_context,g_ram,0),"pickup setup returns original world owner");
      memset(g_ram+0x1fb6,128,4);
      /* Original00:C5DA compacts charge with native full value0E. */
      if(kind==2 && scenario>=3)g_ram[0x1fb6]=142;
      if(kind==2 && scenario==4)memset(g_ram+0x1fb6,142,4);
      uint8_t *collector=stock || seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      const uint8_t *other=seat==coop_context.current?coop_context.players[seat^1].body:g_ram+X2_COOP_BODY;
      unsigned other_hp=stock?0:other[0x27]&127;
      uint16_t other_energy[X2_COOP_ENERGY_BYTES/2];
      for(unsigned w=0;w<X2_COOP_ENERGY_BYTES/2;++w) {
        const uint8_t *e=(seat^1)==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat^1].energy;
        other_energy[w]=(uint16_t)(coop_word(e+w*2)&0x3fff);
      }
      unsigned lives=g_ram[0x1fb3],d=0x1518;
      while(d<0x1818 && g_ram[d])d+=48;
      check(d<0x1818,"remaining-size drop uses a free original item slot");
      printf("pickup-size contact prerequisite: stock=%u seat=%u current=%u collector=%u,%u other=%u,%u\n",
          stock,seat,coop_context.current,coop_word(collector+5),coop_word(collector+8),coop_word(other+5),coop_word(other+8));
      /* Original01:D2B9..D2C2 chooses8 for subtype&7F==0 and2 otherwise.
       * Bit7 controls the drop's persistence, not its size. */
      memset(g_ram+d,0,48);g_ram[d]=1;g_ram[d+10]=(uint8_t)kind;g_ram[d+11]=(uint8_t)(large?128:129);
      coop_place(g_ram+d,coop_word(collector+5),coop_word(collector+8)-12);
      unsigned frames=0,locked=0;
      for(;frames<400 && g_ram[d];++frames) {frame(0);locked+=g_ram[0x1f2b]!=0;}
      check(!g_ram[d] && !g_ram[0x1f2b],"original sized drop retires and releases its refill lock");
      struct PickupResult result={0};
      collector=stock || seat==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat].body;
      const uint8_t *energy=stock || seat==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat].energy;
      result.hp=collector[0x27]&127;result.lives=g_ram[0x1fb3];
      for(unsigned w=0;w<X2_COOP_ENERGY_BYTES/2;++w)result.energy[w]=(uint16_t)(coop_word(energy+w*2)&0x3fff);
      memcpy(result.tanks,g_ram+0x1fb6,4);
      const uint8_t *observed_other=(seat^1)==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat^1].energy;
      printf("pickup-size other inventory: stock=%u current=%u first=%04x->%04x\n",stock,coop_context.current,other_energy[0],coop_word(observed_other)&0x3fff);
      printf("native pickup size: roster=%u seat=%u kind=%u large=%u scenario=%u stock=%u updates=%u lock=%u HP=%u energy=%04x/%04x tanks=%02x/%02x/%02x/%02x lives=%u/%u\n",
          coop_context.players[0].character,seat,kind,large,scenario,stock,frames,locked,result.hp,result.energy[0],result.energy[1],
          result.tanks[0],result.tanks[1],result.tanks[2],result.tanks[3],result.lives,lives);
      check(result.lives==lives,"sized health/weapon drops cannot award/spend a life");
      if(!scenario)check(kind==1?result.energy[0]==(large?12u:6u)*256:result.hp==8+(large?8u:2u),
          "original small/large pickup applies its actual native amount");
      if(stock)reference=result;
      else {
        check(result.hp==reference.hp && result.lives==reference.lives &&
            !memcmp(result.energy,reference.energy,sizeof(result.energy)) && !memcmp(result.tanks,reference.tanks,4),
            "co-op sized pickup amount, cap, automatic target and overflow match original game");
        other=(seat^1)==coop_context.current?g_ram+X2_COOP_BODY:coop_context.players[seat^1].body;
        check((other[0x27]&127)==other_hp,"sized pickup never heals its noncollector");
        const uint8_t *e=(seat^1)==coop_context.current?g_ram+X2_COOP_ENERGY:coop_context.players[seat^1].energy;
        for(unsigned w=0;w<X2_COOP_ENERGY_BYTES/2;++w)check((coop_word(e+w*2)&0x3fff)==other_energy[w],"sized refill preserves every other-seat meter and fraction");
        if(!large && !scenario)coop_combat_replay("small native pickup completed amount and private inventory survive actual rollback");
      }
    }
  }
  if(!X2CoopRuntimeAttached())check(X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"pickup comparison restores original attachment");
  check(RtlLoadSnapshotFromMemory(saved,n),"pickup-size qualification restores source scene/inventory");free(saved);
}
