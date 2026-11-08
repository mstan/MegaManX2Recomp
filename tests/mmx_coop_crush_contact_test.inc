/* DMG-011: class39 clears its native no-crush bit before CC7F; class2C
 * deliberately does not crush. Original construction + one contact placement
 * bypass authored approach only, never the native floor/contact/fatal result. */
static unsigned coop_crush_seen,coop_crush_bad,coop_crush_slot,coop_crush_other_slot;
static unsigned coop_crush_under[2],coop_crush_fatal[2],coop_crush_side[2],coop_crush_pinch[2],coop_crush_y[2];
static void coop_crush_observe(CpuState *cpu,uint32_t pc) {
  if(!coop_crush_slot || (cpu->D!=coop_crush_slot && (!coop_crush_other_slot || cpu->D!=coop_crush_other_slot)))return;
  unsigned seat=X2CoopRuntimeAttached()?coop_context.current:0;
  if((pc&65535)==0xccfe)++coop_crush_under[seat];
  else if((pc&65535)==0xccd7) {
    ++coop_crush_side[seat];
    if(((g_ram[X2_COOP_BODY+0x2b]|g_ram[X2_COOP_BODY+0x2c]|cpu->A)&3)==3) {
      ++coop_crush_pinch[seat];coop_crush_y[seat]=coop_word(g_ram+X2_COOP_BODY+8);
    }
  }
  else {
    check((g_ram[X2_COOP_BODY+0x2b]&4) && !(g_ram[cpu->D+0x2c]&128),"actual native crush has real grounded victim and a crush-enabled actor");
    ++coop_crush_fatal[seat];coop_crush_y[seat]=coop_word(g_ram+X2_COOP_BODY+8);
  }
}
static void coop_crush_contact_check(void) {
  bool pinch=getenv("MMX2_CRUSH_PINCH_PROBE")!=NULL;
  check(interp_bridge_add_pre_opcode_hook(0x08ccfe,coop_crush_observe) && interp_bridge_add_pre_opcode_hook(0x08cd0b,coop_crush_observe),"crush observes two boundaries inside the already routed native solid helper");
  if(pinch)check(interp_bridge_add_pre_opcode_hook(0x08ccd7,coop_crush_observe),"lateral pinch observes actual native side flags at the existing routed helper");
  const size_t cap=2u*1024u*1024u;uint8_t *source=malloc(cap),*ready=malloc(cap);
  check(source && ready,"native crush source allocates");size_t sn=RtlSaveSnapshotToMemory(source,cap);check(sn,"native crush saves actual living ground");
  unsigned formed=0;
  for(;formed<128;++formed) {
    for(unsigned p=0;p<2;++p)coop_hurt_body(p)[0x28]=128;
    int gap=(int)coop_word(coop_hurt_body(0)+5)-(int)coop_word(coop_hurt_body(1)+5);
    if(gap>=64 && (coop_hurt_body(0)[0x2b]&4) && (coop_hurt_body(1)[0x2b]&4))break;
    coop_charged_native_frame(SNES_PAD_LEFT<<12,8);
  }
  check(formed<128,"real native Left prepares separated grounded crush/control positions");
  for(unsigned tick=0;tick<8;++tick) {for(unsigned p=0;p<2;++p)coop_hurt_body(p)[0x28]=128;coop_charged_native_frame(0,8);}
  unsigned home_x[2],home_y[2];
  for(unsigned p=0;p<2;++p) {home_x[p]=coop_word(coop_hurt_body(p)+5);home_y[p]=coop_word(coop_hurt_body(p)+8);}
  printf("Native crush formation: roster=%u input_updates=%u bodies=%u,%u/%u,%u ground=%02x/%02x\n",coop_context.players[0].character,formed,home_x[0],home_y[0],home_x[1],home_y[1],coop_hurt_body(0)[0x2b],coop_hurt_body(1)[0x2b]);
  check(home_x[0]>=home_x[1]+64 && home_y[0]==home_y[1],"actual native formation has separated ground at the same real floor height");
  unsigned floor_y=home_y[0];size_t n=RtlSaveSnapshotToMemory(ready,cap);check(n,"actual reached grounded formation saves for all native contact lanes");
  for(unsigned seat=0;seat<2;++seat) {
    unsigned native_y[2]={0},native_actor_y[2]={0},native_side_gap[2]={0};
    for(unsigned lane=0;lane<3;++lane)for(unsigned contact=0;contact<2;++contact) {
      check(RtlLoadSnapshotFromMemory(ready,n),"crush lane restores actual native ground and original live roster");
      bool stock=lane<2;uint8_t body[X2_COOP_BODY_BYTES];memcpy(body,coop_hurt_body(seat),sizeof(body));X2ZeroGeometry shape={0};
      if(stock) {
        check(X2CoopRuntimeDetach(),"crush reference runs original native player and solid code");
        check(X2ZeroGeometryInit(&shape,g_snes->cart->rom,g_snes->cart->romImageSize) && X2ZeroGeometrySelect(&shape,lane==1),"crush reference selects original X or independently imported Zero geometry");
        memcpy(g_ram+X2_COOP_BODY,body,sizeof(body));X2CoopControllerSetRoutingEnabled(true);
      }
      unsigned lives=g_ram[0x1fb3],players=stock?1:2;
      for(unsigned p=0;p<players;++p) {
        uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(p);coop_place(b,home_x[seat^1],floor_y);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);b[4]=b[7]=0;b[0x27]=(uint8_t)(128|(stock || p==seat?5:9));b[0x28]=128;
      }
      for(unsigned warm=0;warm<8;++warm)coop_charged_native_frame(0,8);
      uint8_t *v=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);
      check((v[0x2b]&4) && coop_word(v+8)==floor_y && (v[0x27]&127)==5,"original terrain genuinely grounds the injured crush victim before contact preparation");
      unsigned d=0;for(unsigned slot=0xd18;slot<0x10d8;slot+=64)if(!g_ram[slot]) {d=slot;break;}
      check(d,"native crush has a free ordinary large-actor slot");
      memset(g_ram+d,0,64);g_ram[d]=1;g_ram[d+10]=0x39;
      unsigned twin=0;
      if(pinch) {
        for(unsigned slot=0xd18;slot<0x10d8;slot+=64)if(slot!=d && !g_ram[slot]) {twin=slot;break;}
        check(twin,"actual lateral pinch has two distinct original solid slots");
        memset(g_ram+twin,0,64);g_ram[twin]=1;g_ram[twin+10]=0x39;
      }
      coop_charged_native_frame(0,8);
      check(g_ram[d] && g_ram[d+1]==2 && coop_word(g_ram+d+0x20)==0xd164,"original class39 constructor supplies the live native crush-enabled solid and its original rectangle");
      if(pinch)check(g_ram[twin] && g_ram[twin+1]==2 && coop_word(g_ram+twin+0x20)==0xd164,"second original constructor supplies its independent native solid");
      if(pinch) {
        /* C8EC activates the authored route only after the original player-X
         * threshold. Move the whole formation and camera for that prerequisite;
         * native CA2A supplies the active phase. No phase/contact flag is set. */
        unsigned activation=coop_word(g_snes->cart->rom+0x30000+0x516e)+16;
        unsigned camera_x=coop_word(g_ram+0x1e5d),camera_y=coop_word(g_ram+0x1e60);
        coop_place(g_ram+0x1e58,activation-112,camera_y);memcpy(g_ram+0x1e7a,g_ram+0x1e5d,2);memcpy(g_ram+0x1e7c,g_ram+0x1e60,2);
        for(unsigned p=0;p<players;++p) {uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(p);coop_place(b,activation+p*32,floor_y);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);}
        for(unsigned i=0;i<2;++i) {unsigned slot=i?twin:d;coop_place(g_ram+slot,activation+64,floor_y-128);memcpy(g_ram+slot+0x22,g_ram+slot+5,2);memcpy(g_ram+slot+0x24,g_ram+slot+8,2);}
        unsigned activated=0;
        for(;activated<8 && (!g_ram[d+2] || !g_ram[twin+2]);++activated) {
          for(unsigned p=0;p<players;++p)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(p))[0x28]=128;
          coop_charged_native_frame(0,8);
        }
        check(activated<8 && g_ram[d] && g_ram[twin] && g_ram[d+2] && g_ram[twin+2],"both original blocks reach their actual native active phase before lateral-pinch evaluation");
        coop_place(g_ram+0x1e58,camera_x,camera_y);memcpy(g_ram+0x1e7a,g_ram+0x1e5d,2);memcpy(g_ram+0x1e7c,g_ram+0x1e60,2);
        for(unsigned p=0;p<players;++p) {uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(p);coop_place(b,home_x[seat^1],floor_y);memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);}
        for(unsigned i=0;i<2;++i) {unsigned slot=i?twin:d;coop_place(g_ram+slot,home_x[seat],floor_y-128);memcpy(g_ram+slot+0x22,g_ram+slot+5,2);memcpy(g_ram+slot+0x24,g_ram+slot+8,2);}
        for(unsigned settle=0;settle<8;++settle) {
          for(unsigned p=0;p<players;++p)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(p))[0x28]=128;
          coop_charged_native_frame(0,8);
        }
        for(unsigned p=0;p<players;++p) {const uint8_t *b=stock?g_ram+X2_COOP_BODY:coop_hurt_body(p);check((b[0x2b]&4) && coop_word(b+8)==floor_y && (b[0x27]&127)==(stock || p==seat?5:9),"returned pinch formation genuinely regains native ground without injury or a supplied support flag");}
        check(g_ram[d] && g_ram[twin] && g_ram[d+2] && g_ram[twin+2] && !g_ram[0x1f24] && !g_ram[0x1f2b] && !g_ram[0x1f63],"active pinch source retains both native blocks and ordinary unlocked gameplay");
        printf("Native pinch activation: stock=%u roster=%u seat=%u lane=%u contact=%u updates=%u modes=%u/%u returned_y=%u\n",stock,coop_context.players[0].character,seat,lane,contact,activated,g_ram[d+2],g_ram[twin+2],floor_y);
      }
      /* Translate only the constructed actor and an already grounded body.
       * Never clear class2C's suppression bit or supply a crush/result flag. */
      v=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);coop_place(v,home_x[contact?seat:seat^1],floor_y);memcpy(v+0x22,v+5,2);memcpy(v+0x24,v+8,2);
      /* NativeCCAC..CCB2 chooses a vertical response only for overlap<8.
       * Use a two-pixel original head overlap, independently saved for each
       * native character shape; co-op never calibrates against its own result. */
      if(stock) {
        unsigned box=coop_word(v+0x20);check(box>=0x8000,"native crush preparation has an original player rectangle");
        const uint8_t *pb=g_snes->cart->rom+0x30000+(box&32767),*ab=g_snes->cart->rom+0x30000+0x5164;
        int head=(int)floor_y+(v[0x11]&128?-(int8_t)pb[1]:(int8_t)pb[1])-pb[3];
        native_actor_y[lane]=(unsigned)(head-(int8_t)ab[1]-ab[3]+2);
        native_side_gap[lane]=ab[2]+pb[2]-10;
      }
      unsigned reference=stock?lane:coop_context.players[seat].character==X2_COOP_ZERO?1:0;
      unsigned actor_y=pinch?floor_y:native_actor_y[reference],gap=pinch?native_side_gap[reference]:0;
      check(actor_y,"native crush has an independently established original approach height");
      if(pinch)check(gap && home_x[seat]>gap,"native lateral pinch placement stays within ordinary world coordinates");
      coop_place(g_ram+d,home_x[seat]-gap,actor_y);memcpy(g_ram+d+0x22,g_ram+d+5,2);memcpy(g_ram+d+0x24,g_ram+d+8,2);g_ram[d+4]=g_ram[d+7]=0;
      if(pinch) {coop_place(g_ram+twin,home_x[seat]+gap,actor_y);memcpy(g_ram+twin+0x22,g_ram+twin+5,2);memcpy(g_ram+twin+0x24,g_ram+twin+8,2);g_ram[twin+4]=g_ram[twin+7]=0;}
      printf("Native crush preparation: stock=%u roster=%u seat=%u lane=%u contact=%u xy=%u,%u ground=%02x/%02x clear=%u head=%02x/%02x foot=%02x actor=%u,%u box=%04x\n",stock,coop_context.players[0].character,seat,lane,contact,coop_word(v+5),coop_word(v+8),v[0x2b],v[0x2c],coop_spike_clear(coop_word(v+5),floor_y),X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,coop_word(v+5),floor_y-26),X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,coop_word(v+5),floor_y-18),X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,coop_word(v+5),floor_y+17),coop_word(g_ram+d+5),coop_word(g_ram+d+8),coop_word(g_ram+d+0x20));
      check((v[0x2b]&4) && coop_spike_clear(coop_word(v+5),floor_y),"crush approach uses an actual grounded body with clear full standing geometry");
      int tile=X2CoopTerrainClass(g_ram,g_snes->cart->rom,g_snes->cart->romImageSize,coop_word(v+5),floor_y+17);
      check(tile==0x13 || (tile>=0x34 && tile<=0x3d),"native crush floor is a real non-hazard static support");
      uint8_t reserves[2][X2_COOP_ENERGY_BYTES];
      if(!stock) {X2CoopContextCapture(&coop_context,g_ram);for(unsigned p=0;p<2;++p)memcpy(reserves[p],coop_context.players[p].energy,X2_COOP_ENERGY_BYTES);}
      memset(coop_crush_under,0,sizeof(coop_crush_under));memset(coop_crush_fatal,0,sizeof(coop_crush_fatal));memset(coop_crush_side,0,sizeof(coop_crush_side));memset(coop_crush_pinch,0,sizeof(coop_crush_pinch));memset(coop_crush_y,0,sizeof(coop_crush_y));coop_crush_slot=d;coop_crush_other_slot=twin;
      unsigned tick=0;
      for(;tick<8;++tick) {
        for(unsigned p=0;p<players;++p)(stock?g_ram+X2_COOP_BODY:coop_hurt_body(p))[0x28]=128;
        coop_charged_native_frame(0,8);v=stock?g_ram+X2_COOP_BODY:coop_hurt_body(seat);if((v[0x27]&127)<5)break;
      }
      coop_crush_slot=coop_crush_other_slot=0;unsigned index=stock?0:seat,damage=5-(v[0x27]&127);
      printf("Native crush contact: pinch_mode=%u roster=%u seat=%u lane=%u contact=%u slot=%04x twin=%04x tick=%u actor=%u,%u flags=%02x body=%u,%u ground=%02x/%02x under=%u fatal=%u side=%u pinch=%u fatal_y=%u damage=%u status=%u/%u lives=%u/%u\n",pinch,coop_context.players[0].character,seat,lane,contact,d,twin,tick,coop_word(g_ram+d+5),coop_word(g_ram+d+8),g_ram[d+0x2c],coop_word(v+5),coop_word(v+8),v[0x2b],v[0x2c],coop_crush_under[index],coop_crush_fatal[index],coop_crush_side[index],coop_crush_pinch[index],coop_crush_y[index],damage,coop_context.players[seat].status,coop_context.players[seat^1].status,g_ram[0x1fb3],lives);
      unsigned actual=pinch?coop_crush_pinch[index]:coop_crush_fatal[index];
      if(stock) {
        check(contact?(damage==5 && actual && (pinch?!coop_crush_fatal[0]:coop_crush_under[0])):(!damage && !actual),"original crush has a genuine native fatal contact and separated control");
        if(contact)native_y[lane]=coop_crush_y[0];
        check(X2ZeroGeometrySelect(&shape,false) && X2CoopRuntimeAttach(&coop_context,coop_zero_assets),"crush reference restores ordinary co-op attachment");
      } else {
        X2CoopContextCapture(&coop_context,g_ram);unsigned bit=1u<<(coop_context.players[0].character*2+seat),ref=coop_context.players[seat].character==X2_COOP_ZERO?1:0;
        bool match=g_ram[0x1fb3]==lives && (coop_hurt_body(seat^1)[0x27]&127)==9 && coop_context.players[seat^1].status==X2_COOP_ALIVE;
        for(unsigned p=0;p<2;++p)match=match && !memcmp(reserves[p],coop_context.players[p].energy,X2_COOP_ENERGY_BYTES);
        match=match && (contact?(damage==5 && actual && coop_crush_y[seat]==native_y[ref] && coop_context.players[seat].status==X2_COOP_FALLEN):(!damage && !actual && coop_context.players[seat].status==X2_COOP_ALIVE));
        if(!match)coop_crush_bad|=bit;if(contact)coop_crush_seen|=bit;
        coop_combat_replay("actual native crush/contact control retains victim isolation and canonical rollback");
      }
    }
  }
  check(RtlLoadSnapshotFromMemory(source,sn),"crush comparison restores its original native scene");free(source);free(ready);
}
