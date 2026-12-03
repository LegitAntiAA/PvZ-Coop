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
bool Ultimate952Split41(LobberOps41&n)
{
 auto*p=n.P();auto*z=n.Z(true);if(!p||!z)return false;const int row=z->mRow,part=n.base/3,denominator=GetNativeProjectileData(p)->sourceMelonButterP41;
 const float random=RandRangeFloat(.9f,1.1f);
 if(part>(std::numeric_limits<int>::max)()/4)return false;
 if(!Ultimate914SpawnSplit41(n,row,162,part*2,.5f,random)||!Ultimate914SpawnSplit41(n,row,163,part*4,.4f,random))return false;
 const bool butter=denominator>0&&Sexy::Rand(denominator)==1;
 return Ultimate914SpawnSplit41(n,row,butter?161:160,butter?part*2:part,.3f,random);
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
 if(!Ultimate914ProjectileReady41(n))return true;
 if(!n.hasTarget){
  if(n.kind==160)n.Sound(98,2);
  else if(n.kind==161){n.Sound(100,1);n.Effect(57);}
  else if(n.kind==162){n.Sound(0,3);n.Effect(57);}
  else {n.Effect(57);n.Sound(0,3);}
  n.Retire();return true;
 }
 auto*z=n.Z();NativePoisonRecipient41 target;if(!z||!CaptureNativePoisonRecipient41(z,target))return true;
 const bool pierce=n.kind==162;auto*c=GetNativeContext(n.board);int prior=0;
 if(pierce){prior=int(FusionProjectileHitCount(c->rollingHits,n.uid));if(prior>=3){n.Retire();return true;}
  if(!RememberFusionRollingHit(c->rollingHits,n.uid,n.target.uid))return true;
  auto*shot=GetNativeProjectileData(n.P());if(NativeSource41ZombieIsSmall(z))shot->effectVariant=1;
  else if(shot->effectVariant)(void)ApplyNativeSource41ZombieBeSmallAllocated41(target,.7f);
  (void)AddNativePoisonLevelAllocated41(target);
 }
 z=ResolveNativePoisonRecipient41(target);if(!z||!n.P())return true;
 int raw=GeneratedLobber41PoisonDamage(n.base,GetNativePoisonLevel(z),5);
 if(n.kind==163&&NativeSource41ZombieIsSmall(z))raw=GeneratedLobber41Signed(uint32_t(raw)*2U);
 if(raw<0||!CanApplyNativeSourceProjectileDamage41(n.P(),z,4,raw,n.report,false))return true;
 if(n.kind==160)n.Sound(98,2);else if(n.kind==161){n.Sound(100,1);n.Effect(57);}
 (void)ApplyNativeSourceProjectileDamage41(n.P(),z,4,raw,n.report,false);
 if(n.kind==160||n.kind==163)(void)AddNativePoisonLevelAllocated41(target);
 if(n.kind==161){z=ResolveNativePoisonRecipient41(target);if(z){
   if(NativeSource41ZombieIsSmall(z)){(void)ApplyNativeSourceButterAllocated41(target,150,false);(void)SetNativePoisonAllocated41(target,10);}
   else (void)ApplyNativeSource41ZombieBeSmallAllocated41(target,.7f);
  }}
 if(n.kind==162||n.kind==163){n.MaterialSound();n.Effect(57);}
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
