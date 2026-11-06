/* DMG-018: cross the original cocoon's native12HP transformation threshold
 * with a real saber hit. Preserve native damage limits and recovery; never
 * infer16 actual damage from the saber's pre-native damage request. */
static void coop_zero_scripted_hit_check(const void *ready,size_t n,unsigned boss) {
  check(RtlLoadSnapshotFromMemory(ready,n) && g_ram[boss+10]==0x3b && (g_ram[boss+0x27]&127)==32,
      "Zero scripted-hit probe starts from the original initialized32HP parent");
  unsigned zero=coop_context.players[0].character==X2_COOP_ZERO?0:1,fire=SNES_PAD_Y<<(zero*12);
  X2ZeroCombat *z=&coop_context.players[zero].zero_combat;unsigned lives=g_ram[0x1fb3];
  for(unsigned tick=0;tick<180;++tick) {
    uint8_t *b=coop_hurt_body(zero);
    if((b[0x2b]&4) && !b[2])break;
    coop_hurt_charge_prepare_frame(boss,zero,0);
  }
  check((coop_hurt_body(zero)[0x2b]&4) && !coop_hurt_body(zero)[2] && !z->combo && !z->slash,
      "scripted-hit preparation reaches native idle without supplying combat state");
  coop_hurt_charge_prepare_frame(boss,zero,SNES_PAD_LEFT<<(zero*12));
  for(unsigned tick=0;tick<300 && z->charge<201;++tick)coop_hurt_charge_prepare_frame(boss,zero,fire);
  check(z->charge==201,"actual held input reaches the original full Zero charge");
  /* A presented frame can precede the next actual controller update. */
  for(unsigned tick=0;tick<30 && !z->combo;++tick)coop_hurt_charge_prepare_frame(boss,zero,0);
  for(unsigned tick=0;tick<180 && z->burst;++tick)coop_hurt_charge_prepare_frame(boss,zero,0);
  printf("Zero first parent burst: charge=%u combo=%u ready=%u burst=%u air=%u mask=%03x lock=%u bossHP=%u action=%02x facing=%02x weapon=%u gates=%u/%u/%u cooldown=%u\n",
      z->charge,z->combo,z->ready,z->burst,z->air,z->shot_mask,coop_hurt_body(zero)[0x7d],g_ram[boss+0x27]&127,
      coop_hurt_body(zero)[2],coop_hurt_body(zero)[0x69],coop_hurt_body(zero)[0x33],g_ram[0x1f24],g_ram[0x1f2b],g_ram[0x1f45],g_ram[0x1f1e]);
  check(z->combo==1 && z->ready && !z->burst,"first actual burst completes before requesting the second");
  for(unsigned tick=0;tick<30 && z->combo!=2;++tick)coop_hurt_charge_prepare_frame(boss,zero,fire);
  for(unsigned tick=0;tick<180 && z->burst;++tick)coop_hurt_charge_prepare_frame(boss,zero,0);
  for(unsigned tick=0;tick<180 && (z->shot_mask || coop_hurt_body(zero)[0x7d]);++tick)
    coop_hurt_charge_prepare_frame(boss,zero,0);
  printf("Zero parent combo prerequisite: roster=%u charge=%u combo=%u ready=%u burst=%u air=%u mask=%03x lock=%u bossHP=%u action=%02x facing=%02x/%02x\n",
      coop_context.players[0].character,z->charge,z->combo,z->ready,z->burst,z->air,z->shot_mask,coop_hurt_body(zero)[0x7d],
      g_ram[boss+0x27]&127,coop_hurt_body(zero)[2],coop_hurt_body(zero)[0x69],coop_hurt_body(zero)[0x11]);
  check(z->combo==2 && z->ready && !z->burst && !z->shot_mask && (g_ram[boss+0x27]&127)==32,
      "both genuine preparatory beams retire away from the undamaged original parent");
  unsigned floor_y=coop_word(coop_hurt_body(zero)+8),camera_x=coop_word(g_ram+0x1e5d);
  g_ram[boss+0x27]=(uint8_t)((g_ram[boss+0x27]&128)|12);
  uint8_t *b=coop_hurt_body(zero);coop_place(b,coop_word(g_ram+boss+5)-20,coop_word(g_ram+boss+8)+18);
  frame(SNES_PAD_RIGHT<<(zero*12));
  for(unsigned tick=0;tick<30 && !z->slash;++tick)frame(fire);
  check(z->slash==1 && z->projectile>=X2_COOP_SHOTS && z->projectile<X2_COOP_SHOTS+X2_COOP_SHOT_BYTES &&
      coop_word(coop_hurt_owned_shot(zero,z->projectile)+0x3e)==0x5a53,
      "actual original combo emits its real tagged saber");
  unsigned bit=1u<<((boss-0xd18)/64),hit=0;
  for(unsigned tick=0;tick<36 && !hit;++tick) {
    b=coop_hurt_body(zero);coop_place(b,coop_word(g_ram+boss+5)-20,coop_word(g_ram+boss+8)+18);b[0x28]=128;
    frame(0);hit=(z->hits&bit)!=0;
  }
  printf("Zero real parent saber: roster=%u zero=%u hit=%u HP=12->%u mode=%u/%u/%u slash=%u stage=%u\n",
      coop_context.players[0].character,zero,hit,g_ram[boss+0x27]&127,g_ram[boss+1],g_ram[boss+2],g_ram[boss+3],z->slash,g_ram[0x1fad]);
  check(hit && (g_ram[boss+0x27]&127)<12,"native collision really applies the Zero saber across the legal parent threshold");
  for(unsigned seat=0;seat<2;++seat) {
    b=coop_hurt_body(seat);coop_place(b,camera_x+48+seat*48,floor_y);
    memcpy(b+0x22,b+5,2);memcpy(b+0x24,b+8,2);memset(b+0x1a,0,4);
  }
  unsigned child=0,restored=0,tick=0;
  for(;tick<5000 && !child;++tick) {
    restored+=g_ram[boss] && g_ram[boss+10]==0x3b && (g_ram[boss+0x27]&127)==12;
    for(unsigned d=0xd18;d<0x10d8;d+=64)if(g_ram[d] && g_ram[d+10]==0x4b && (g_ram[d+0x27]&127))child=d;
    if(child)break;
    for(unsigned seat=0;seat<2;++seat)coop_hurt_body(seat)[0x28]=128;
    frame(0);
  }
  printf("Zero native parent aftermath: roster=%u zero=%u elapsed=%u parent=%u/%u HP=%u recovery_samples=%u child=%04x childHP=%u stage=%u mode=%u/%u lives=%u/%u\n",
      coop_context.players[0].character,zero,tick,g_ram[boss],g_ram[boss+1],g_ram[boss+0x27]&127,restored,child,
      child?g_ram[child+0x27]&127:0,g_ram[0x1fad],g_ram[0xd1],g_ram[0xd2],g_ram[0x1fb3],lives);
  check(child && restored && g_ram[0x1fad]==1 && g_ram[0x1fb3]==lives,
      "a real Zero finishing hit preserves native scripted HP recovery and the required live successor");
  coop_combat_replay("Zero real parent hit and native successor ownership survive rollback");
  check(RtlLoadSnapshotFromMemory(ready,n),"scripted-hit probe restores its original actual encounter");
}
