namespace {
bool Lobber8Leaf41Kind(uint16_t kind)
{return kind==120||kind==186||kind==196||kind==197||kind==200||kind==203||kind==242||kind==260;}
bool Lobber8LeafReady41(LobberOps41&n)
{
 if(!n.Playing()||!NativeSourceDamage41WorldSupported(n.board)||!EnsureWideLobberEffects41(n.board,n.kind))return false;
 n.ready=true;return true;
}
bool Lobber8SquashGather41(const LobberOps41&n,std::vector<Ref41>&all)
{
 all.clear();const auto*c=GetNativeContext(n.board);if(!c||!c->zombieVisuals)return false;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(n.board,order))return false;
 for(uint32_t uid:order){auto*z=n.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||!d||z->mDead||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool enabled=false;
  if(!c->zombieVisuals->MiasmaRootCollider41(z,points,count,enabled,true))return false;if(!enabled)continue;
  for(uint8_t i=0;i<count;++i){points[i].x=(points[i].x-n.x)/kFusionBasePixelsX;points[i].y=(points[i].y-n.y)/GetNativeFusionPixelsY(n.board);}
  bool touches=false;if(!TryMiasmaCirclePolygon41(0,0,1,{points.data(),count},touches))return false;
  if(touches)all.push_back({uid,z->mNetId}); // Actual OverlapCircleAll has no50-element NonAlloc limit.
 }return true;
}
bool Lobber8Squash41(LobberOps41&n)
{
 if(!Lobber8LeafReady41(n))return true;std::vector<Ref41> all;
 if(!Lobber8SquashGather41(n,all))return true;
 for(const auto&ref:all)if(auto*z=n.Z(ref);z&&z->mRow==n.row&&!z->mMindControlled&&FusionSource41ThrowerStatusAllowed(GetNativeFusionZombieStatus(z)))
  if(!CanApplyNativeSourceProjectileDamage41(n.P(),z,11,n.base,n.report,false))return true;
 // Actual PE D5B8/D5B4/D1DC: x<-5.6 ->0, else min(int((x+5.6)/1.35),last).
 const float sourceX=float((n.x-n.board->GetCellCenterX(0,0))/kFusionBasePixelsX)-4.8f;
 const int col=sourceX< -5.6f?0:(std::min)(int((sourceX+5.6f)/1.35f),n.board->GetColumnCount()-1);
 const bool water=n.board->IsPoolSquare(col,n.row);
 if(n.kind==186&&!water&&!CanSourceSquashResidue41(n))return true;
 GetNativeProjectileData(n.P())->hitLatched=true;
 if(n.kind==186&&!water&&!CreateSourceSquashResidue41(n)){if(n.P())GetNativeProjectileData(n.P())->hitLatched=false;return true;}
 for(const auto&ref:all){if(!n.Same()||!n.P())return true;auto*z=n.Z(ref);
  if(z&&z->mRow==n.row&&!z->mMindControlled&&FusionSource41ThrowerStatusAllowed(GetNativeFusionZombieStatus(z)))
   (void)ApplyNativeSourceTypedDamage41(z,11,n.base,n.report,false);
 }
 if(n.Same())LawnNet::NetPlaySourceSound284(n.app,water?75:74,water?.5f:.2f,1.f);
 // WaterSplat and flattened exact own-sprite clone are explicit visual tails.
 // Corn196/197 only destroy their clone after1s; neither spawns melon59.
 n.Retire();return true;
}
bool Lobber8Ice200_41(LobberOps41&n)
{
 if(!Lobber8LeafReady41(n))return true;
 if(!n.hasTarget){n.Effect(24);n.Sound(0,3);n.Retire();return true;}
 auto*z=n.Z();const auto*source=GetNativeSourceZombieData(z);auto*p=n.P();auto*d=GetNativeProjectileData(p);
 if(!z||!source||!d||d->sourcePierceMaxHits41<2||
  FusionZombieControlPolicy41(source->kind,FusionControlOperation41::SetCold)==FusionControlVirtual41::Held||
  FusionZombieControlPolicy41(source->kind,FusionControlOperation41::SetFreeze)==FusionControlVirtual41::Held||
  !CanApplyNativeSourceProjectileDamage41(p,z,5,n.base,n.report,false)||!CanApplyNativeSourceProjectileDamage41(p,z,5,0,n.report,false))return true;
 auto*c=GetNativeContext(n.board);const auto prior=FusionProjectileHitCount(c->rollingHits,n.uid);
 if(int64_t(prior)>=d->sourcePierceMaxHits41){p->Die();return true;}
 if(!RememberFusionRollingHit(c->rollingHits,n.uid,n.target.uid))return true;
 d->hitLatched=true;n.MaterialSound();if(!n.P()||!(z=n.Z()))return true;
 (void)AddNativeColdLevel(z,10,0);if(!n.P()||!(z=n.Z(true)))return true;
 const bool frozen=z->mIceTrapCounter>0;d=GetNativeProjectileData(n.P());
 if(frozen){d->sourcePierceMaxHits41=GeneratedLobber41Signed(uint32_t(d->sourcePierceMaxHits41)+1U);
  const uint16_t parentId=d->sourceParentId41;const uint32_t token=d->sourceParentToken41;
  Plant*owner=nullptr;while(n.board->mPlants.IterateNext(owner)){const auto*pd=GetNativePlantData(owner);
   if(owner->mNetId==parentId&&pd&&pd->instanceToken==token&&pd->kind==1375&&!owner->mDead){FastShootNativeSourceIceCabbage1375_41(owner);break;}}
 }
 if(n.P()&&n.Z(true))(void)ApplyNativeSourceTypedDamage41(n.Z(true),5,frozen?0:n.base,n.report,false);
 if(auto*live=n.P()){
  if(live->mVelZ>0){if(prior>=2)live->mVelZ*=-1;else{live->mVelX*=.4f;live->mVelZ*= -.5f;}}
  n.Effect(24);auto*now=GetNativeProjectileData(live);now->hitLatched=false;
  if(int64_t(prior)+1>=now->sourcePierceMaxHits41)live->Die();
 }return true;
}
Zombie* Lobber8ThreeNext41(const LobberOps41&n)
{
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(n.board,order))return nullptr;
 Zombie*nearest=nullptr;float best=(std::numeric_limits<float>::max)();const double py=GetNativeFusionPixelsY(n.board);
 for(uint32_t uid:order){auto*z=n.board->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead||z->mMindControlled||
   std::abs(z->mRow-n.row)!=1||!GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z)))continue;
  float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))continue;
  const float dx=float((x-n.x)/kFusionBasePixelsX),dy=float((y-n.y)/py),distance=std::sqrt(dx*dx+dy*dy);
  if(distance<best){best=distance;nearest=z;}}
 return nearest;
}
bool Lobber8Three242_41(LobberOps41&n)
{
 if(!Lobber8LeafReady41(n))return true;
 if(!n.hasTarget){n.Effect(0);n.Sound(0,3);n.Retire();return true;}
 auto*z=n.Z();if(!z||!CanApplyNativeSourceProjectileDamage41(n.P(),z,4,n.base,n.report,false)||
  !CanEmitNativeSourceLobberCopy41(n.board,52,n.report,n.base)||!CanEmitNativeSourceLobberCopy41(n.board,242,n.report,n.base))return true;
 const auto status=GetNativeProjectileData(n.P())->sourceBulletStatus41;GetNativeProjectileData(n.P())->hitLatched=true;
 (void)ApplyNativeSourceTypedDamage41(z,4,n.base,n.report,false);
 if(!n.P())return true;n.MaterialSound();
 if(auto*next=Lobber8ThreeNext41(n)){FusionLobberLaunch launch;
  if(MakeNativeSourceLobberThrowTo41(n.board,n.x,n.y,next,.75f,launch)){
   const float baseline=n.P()->mPosY+20+float(n.board->GridToPixelY(0,next->mRow)-n.board->GridToPixelY(0,n.row));
   (void)EmitNativeSourceLobberCopy41(n.board,next->mRow,baseline,launch,status==9?242:52,n.base,n.report);
  }}
 n.Effect(0);n.Retire();return true;
}
bool Lobber8Portal260_41(LobberOps41&n)
{
 if(!Lobber8LeafReady41(n))return true;
 if(!n.hasTarget){n.Effect(97);n.Sound(0,3);n.Retire();return true;}
 auto*p=n.P();auto*z=n.Z();auto*d=GetNativeProjectileData(p);
 if(!z||!d||d->sourcePierceMaxHits41<1||d->sourcePierceMaxHits41>3||!CanSetNativeSourcePortaled41(z,1.5f)||
  !CanApplyNativeSourceProjectileDamage41(p,z,4,n.base,n.report,false))return true;
 auto*c=GetNativeContext(n.board);const auto prior=FusionProjectileHitCount(c->rollingHits,n.uid);
 if(int64_t(prior)>=d->sourcePierceMaxHits41){p->Die();return true;}
 if(!RememberFusionRollingHit(c->rollingHits,n.uid,n.target.uid))return true;
 d->hitLatched=true;
 if(NativeSourcePortaled41(z)&&d->sourcePierceMaxHits41<3&&p->mVelZ>0){
  if(d->sourcePierceMaxHits41<2){p->mVelX*=.5f;p->mVelZ*= -.5f;}else p->mVelZ*= -1;
  ++d->sourcePierceMaxHits41;}
 (void)SetNativeSourcePortaled41(z,1.5f);if(!n.P()||!(z=n.Z(true)))return true;
 (void)ApplyNativeSourceTypedDamage41(z,4,n.base,n.report,false);n.Effect(97);n.MaterialSound();
 if(auto*live=n.P()){auto*now=GetNativeProjectileData(live);now->hitLatched=false;if(int64_t(prior)+1>=now->sourcePierceMaxHits41)live->Die();}return true;
}
bool Lobber8SquashCabbage203_41(LobberOps41&n)
{
 if(!Lobber8LeafReady41(n))return true;
 if(n.hasTarget){auto*p=n.P();auto*c=GetNativeContext(n.board);
  if(!RememberFusionRollingHit(c->rollingHits,n.uid,n.target.uid))return true;
  // Actual203 decrements hitCount before BulletHelper increments it: total0.
  if(p->mVelZ>=0)p->mVelX*=.5f;return true;}
 const bool water=n.board->IsPoolSquare(LittleCabbageColumn41(n.board,n.x),n.row);
 if(!water&&!CanSourceLittleCabbage41(n))return true;
 GetNativeProjectileData(n.P())->hitLatched=true;
 if(!water&&!CreateSourceLittleCabbage41(n)){if(n.P())GetNativeProjectileData(n.P())->hitLatched=false;return true;}
 if(water&&n.Same())LawnNet::NetPlaySourceSound284(n.app,75,.5f,1.f);
 n.Retire();return true;
}
bool Lobber8Leaf41Impact(Projectile*p,Zombie*z)
{
 if(!p||p->mDead||p->mNetGhost||!p->mApp||p->mApp->NetIsClient()||!IsNativeGeneratedLobber41(p)||GetNativeProjectileData(p)->hitLatched)return true;
 LobberOps41 n(p,z);
 struct Rearm {const LobberOps41&n;~Rearm(){if(auto*p=n.P())if(auto*d=GetNativeProjectileData(p))d->hitLatched=false;}} rearm{n};
 if(n.kind==120)return PortalCorn120Impact41(n);
 if(n.kind==200)return Lobber8Ice200_41(n);if(n.kind==242)return Lobber8Three242_41(n);
 if(n.kind==260)return Lobber8Portal260_41(n);if(n.kind==203)return Lobber8SquashCabbage203_41(n);return Lobber8Squash41(n);
}
bool Lobber8Leaf41Contact(Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);GeneratedKernel41Rect rect{};
 if(!TryGeneratedLobber41Rect(d->kind,p->mPosX+20,p->mPosY+p->mPosZ+20,kFusionLobberPixelsX,GetNativeFusionPixelsY(p->mBoard),rect))return true;
 LobberOps41 owner(p,nullptr);std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return true;
 const auto*c=GetNativeContext(p->mBoard);
 for(uint32_t uid:order){auto*live=owner.P();if(!live)return true;auto*z=owner.board->mZombies.DataArrayTryToGet(uid);const auto*s=GetNativeSourceZombieData(z);
  if(!z||!s||z->mDead||s->collisionLayer41!=MiasmaSourceLayer41::Zombie||!GeneratedKernel41Target(s->kind,GetNativeFusionZombieStatus(z),z->mRow-live->mRow,z->mMindControlled,GetNativeFusionZombieHealth(z)>0))continue;
  const auto old=c->rollingHits.find(owner.uid);if(old!=c->rollingHits.end()&&old->second.count(uid))continue;
  std::array<MiasmaPoint41,8> polygon{};uint8_t count=0;bool enabled=false;
  if(!c->zombieVisuals||!c->zombieVisuals->MiasmaRootCollider41(z,polygon,count,enabled,true)||!enabled||!GeneratedKernel41Touches(rect,std::span<const MiasmaPoint41>(polygon.data(),count)))continue;
  (void)Lobber8Leaf41Impact(live,z);
 }
 if(auto*live=owner.P();live&&FusionSource41LobberGroundHit(live->mPosZ,live->mVelZ,GetNativeFusionPixelsY(owner.board)))
  (void)Lobber8Leaf41Impact(live,nullptr);
 return true;
}
}
