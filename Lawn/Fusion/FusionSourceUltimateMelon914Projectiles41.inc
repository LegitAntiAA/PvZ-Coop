namespace {
bool Ultimate914ProjectileReady41(LobberOps41&n)
{
 if(!n.Playing()||!NativeSourceDamage41WorldSupported(n.board)||!EnsureWideLobberEffects41(n.board,n.kind))return false;
 n.ready=true;return true;
}
bool Ultimate914SpawnSplit41(LobberOps41&n,int row,uint16_t kind,int raw,float factor,float random)
{
 auto*p=n.P();if(!p)return false;
 FusionLobberLaunch launch{};launch.spawn={n.x,n.y-.3*GetNativeFusionPixelsY(n.board)};
 launch.velocityX=p->mVelX*factor*random;launch.velocityY=-std::abs(p->mVelZ)*factor*random;launch.accelerationY=p->mAccZ;
 return EmitNativeSourceUltimateMelon914Projectile41(n.board,row,NativeSourceLobberShadowY41(n.board,n.x,row),launch,
  kind,raw,n.report,GetNativeProjectileData(p)->melonEnhanced)!=nullptr;
}
bool Ultimate914Children41(LobberOps41&n)
{
 auto*p=n.P();auto*z=n.Z(true);if(!p||!z)return false;const int row=z->mRow,denominator=GetNativeProjectileData(p)->sourceMelonButterP41;
 if(!Ultimate914SpawnSplit41(n,row,63,40,.5f,1)||!Ultimate914SpawnSplit41(n,row,64,80,.4f,1))return false;
 const bool butter=!denominator||Sexy::Rand(denominator)==0;
 return Ultimate914SpawnSplit41(n,row,butter?62:61,butter?40:20,.3f,1);
}
bool Ultimate952Split41(LobberOps41&n,bool cold=false)
{
 auto*p=n.P();auto*z=n.Z(true);if(!p||!z)return false;const int row=z->mRow,part=n.base/3,denominator=GetNativeProjectileData(p)->sourceMelonButterP41;
 const float random=RandRangeFloat(.9f,1.1f);
 if(part>(std::numeric_limits<int>::max)()/4)return false;
 if(!Ultimate914SpawnSplit41(n,row,cold?212:162,part*2,.5f,random)||!Ultimate914SpawnSplit41(n,row,cold?213:163,part*4,.4f,random))return false;
 const bool butter=denominator>0&&Sexy::Rand(denominator)==1;
 return Ultimate914SpawnSplit41(n,row,cold?(butter?214:215):(butter?161:160),butter?part*2:part,.3f,random);
}
bool Ultimate914StarGather41(LobberOps41&n,std::vector<NativePoisonRecipient41>&all)
{
 all.clear();std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(n.board,order))return false;
 for(uint32_t uid:order){auto*z=n.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>poly{};uint8_t count=0;bool enabled=false;
  if(!QueryNativeSourceRawRootCollider41(z,poly,count,enabled))return false;if(!enabled)continue;
  const float py=float(GetNativeFusionPixelsY(n.board));for(uint8_t i=0;i<count;++i)poly[i]={(poly[i].x-n.x)/float(kFusionBasePixelsX),(poly[i].y-n.y+.7f*py)/py};
  bool hit=false;NativePoisonRecipient41 ref;if(!TryMiasmaCirclePolygon41(0,0,2,{poly.data(),count},hit))return false;
  if(hit&&CaptureNativePoisonRecipient41(z,ref))all.push_back(ref);
 }return true;
}
bool Ultimate914StarLand41(LobberOps41&n)
{
 std::vector<NativePoisonRecipient41>all;if(!Ultimate914StarGather41(n,all))return true;
 n.Sound(40,1);int butter=3;
 for(const auto&ref:all){if(!n.Same()||!n.P())return true;auto*z=ResolveNativePoisonRecipient41(ref);
  if(!z||std::abs(z->mRow-n.row)>=2||!GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z)))continue;
  (void)ApplyNativeColdFreezeAllocated41(ref,1000);
  for(unsigned i=0;i<5;++i){if(!n.Same())return true;(void)AddNativePoisonLevelAllocated41(ref);}
  z=ResolveNativePoisonRecipient41(ref);if(!z)continue;
  const int raw=GeneratedLobber41Signed((uint32_t((std::max)(GetNativePoisonLevel(z),1))+2U)*uint32_t(n.base));
  if(raw>=0)(void)ApplyNativeSourceProjectileDamage41(n.P(),z,1,raw,n.report,false);
  if(butter-- >0)(void)ApplyNativeSourceButterAllocated41(ref,400,false);
 }
 n.Retire();return true; // Actual PS171 at root+(0,.7) is the explicit cosmetic tail.
}
bool Ultimate914Primary41(LobberOps41&n)
{
 if(!Ultimate914ProjectileReady41(n))return true;const auto*d=GetNativeProjectileData(n.P());
 if(n.kind==216){
  n.Effect(24);if(n.hasTarget){auto*z=n.Z();NativePoisonRecipient41 target;
   if(!z||!CaptureNativePoisonRecipient41(z,target)||!CanApplyNativeSourceProjectileDamage41(n.P(),z,5,n.base,n.report,false))return true;
   n.Damage(5,n.base);(void)AddNativeColdLevelAllocated41(target,5,0,true);n.MaterialSound();
   if(n.P())(void)Ultimate952Split41(n,true);if(n.P())(void)Ultimate952Split41(n,true);
  }else n.Sound(0,3);
  n.Retire();return true;
 }
 if((n.kind==72||n.kind==252)&&d->sourceBulletStatus41==9){if(!n.hasTarget)return Ultimate914StarLand41(n);return true;} // hitCount-- cancels BulletHelper's increment.
 if(!n.hasTarget){n.Effect(n.kind==159?57:58);if(n.kind!=159)n.Splash(2);n.Sound(n.kind==159?0:104,n.kind==159?3:2);n.Retire();return true;}
 auto*z=n.Z();if(!z||!CanApplyNativeSourceProjectileDamage41(n.P(),z,4,n.base,n.report,false))return true;
 n.Effect(n.kind==159?57:58);n.Damage(4,n.base);
 if(!n.P())return true;
 if(n.kind==159){n.MaterialSound();if(n.P())(void)Ultimate952Split41(n);}
 else {n.Splash(2);n.Sound(104,2);if(n.P())(void)Ultimate914Children41(n);}
 n.Retire();return true;
}
bool Ultimate952ChildImpact41(LobberOps41&n)
{
 if(!Ultimate914ProjectileReady41(n))return true;const uint16_t behavior=SourceUltimatePuffChildBase41(n.kind);const bool cold=SourceUltimatePuffCold41(n.kind);const int damageType=cold?5:4;
 if(!n.hasTarget){
  if(behavior==160)n.Sound(98,2);
  else if(behavior==161){n.Sound(100,1);n.Effect(cold?24:57);}
  else if(behavior==162){n.Sound(0,3);n.Effect(cold?24:57);}
  else {n.Effect(cold?24:57);n.Sound(0,3);}
  n.Retire();return true;
 }
 auto*z=n.Z();NativePoisonRecipient41 target;if(!z||!CaptureNativePoisonRecipient41(z,target))return true;
 const bool pierce=behavior==162;auto*c=GetNativeContext(n.board);int prior=0;
 if(pierce){prior=int(FusionProjectileHitCount(c->rollingHits,n.uid));if(prior>=3){n.Retire();return true;}
  if(!RememberFusionRollingHit(c->rollingHits,n.uid,n.target.uid))return true;
  auto*shot=GetNativeProjectileData(n.P());if(NativeSource41ZombieIsSmall(z))shot->effectVariant=1;
  else if(shot->effectVariant)(void)ApplyNativeSource41ZombieBeSmallAllocated41(target,.7f);
  (void)AddNativePoisonLevelAllocated41(target);
 }
 z=ResolveNativePoisonRecipient41(target);if(!z||!n.P())return true;
 int raw=GeneratedLobber41PoisonDamage(n.base,GetNativePoisonLevel(z),5);
 if(behavior==163&&NativeSource41ZombieIsSmall(z))raw=GeneratedLobber41Signed(uint32_t(raw)*2U);
 // AddPoison/BeSmall can retire this same allocation before virtual TakeDamage.
 // Keep the remaining source callbacks; the live damage API retains its gate.
 if(raw<0||(!z->mDead&&!CanApplyNativeSourceProjectileDamage41(n.P(),z,damageType,raw,n.report,false)))return true;
 if(behavior==160)n.Sound(98,2);else if(behavior==161){n.Sound(100,1);n.Effect(cold?24:57);}
 (void)ApplyNativeSourceProjectileDamage41(n.P(),z,damageType,raw,n.report,false);
 if(cold&&behavior!=161)(void)AddNativeColdLevelAllocated41(target,5,0,true);
 if(behavior==160||behavior==163)(void)AddNativePoisonLevelAllocated41(target);
 if(behavior==161){z=ResolveNativePoisonRecipient41(target);if(z){
   if(NativeSource41ZombieIsSmall(z)){(void)ApplyNativeSourceButterAllocated41(target,150,false);(void)SetNativePoisonAllocated41(target,10);}
   else (void)ApplyNativeSource41ZombieBeSmallAllocated41(target,.7f);
  }}
 if(cold&&behavior==161){z=ResolveNativePoisonRecipient41(target);if(z&&n.P()){
  const bool frozen=z->mIceTrapCounter>0,chilled=z->mChilledCounter>0;
  if(frozen){(void)UnfreezeNativeSourceAllocated41(target);const int extra=GeneratedLobber41Signed(uint32_t(n.base)*4U);
   if(extra>=0&&(z=ResolveNativePoisonRecipient41(target)))(void)ApplyNativeSourceProjectileDamage41(n.P(),z,5,extra,n.report,false);}
  else if(chilled){(void)ApplyNativeColdFreezeAllocated41(target,400);if((z=ResolveNativePoisonRecipient41(target)))
   (void)ApplyNativeSourceProjectileDamage41(n.P(),z,5,n.base,n.report,false);}
 }}
 if(behavior==162||behavior==163){n.MaterialSound();n.Effect(cold?24:57);}
 if(pierce){if(auto*p=n.P()){TryGeneratedLobber41NativeBounce(prior,p->mVelX,p->mVelZ);if(prior+1>=3)p->Die();}}
 else n.Retire();return true;
}
bool Ultimate914Impact41(Projectile*p,Zombie*z)
{
 const auto*d=GetNativeProjectileData(p);if(!d||!SourceUltimateMelon914Payload41(d->kind))return false;
 if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 LobberOps41 n(p,z);return SourceUltimatePuff952Child41(d->kind)?Ultimate952ChildImpact41(n):Ultimate914Primary41(n);
}
}
