namespace {
bool SourcePortalPeaPlant41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1208&&FusionUsesSource41Plant(1208);}
bool PortalPeaPlant41Bindings(Plant*p)
{
 float x=0,y=0;return Live(p)&&NativeSourceDamage41WorldSupported(p->mBoard)&&
  NativeSourcePlantShootEvent5Bindings41(p->mBoard)&&GetNativeSourcePlantNodePoint(p,"Shoot",x,y)&&
  EnsureNativeProjectileVisuals(p->mBoard,114)&&LawnNet::NetSourceSound284Ready(p->mApp,3)&&LawnNet::NetSourceSound284Ready(p->mApp,4);
}
bool InitializePortalPeaPlant41(Plant*p)
{
 if(!PortalPeaPlant41Bindings(p))return false;
 auto*d=GetNativePlantData(p);d->animationSpeed=RandRangeFloat(.9f,1.1f);
 const float initial=RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;
 d=GetNativePlantData(p);auto&s=d->sourcePortalPea41;s={};s.ready=true;s.countdown=initial;TryInitializeSourceShooterParent41(s.parent);
 d->idleSeconds=0;d->shootSeconds=-1;d->batchMode=d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;
 p->mShootingCounter=p->mLaunchCounter=p->mDoSpecialCountdown=0;p->mState=STATE_READY;return true;
}
void PortalPeaPlant41Shoot(Plant*p,Projectile** returned=nullptr)
{
 if(returned)*returned=nullptr;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!PortalPeaPlant41Bindings(p))return;
 auto parent=GetNativePlantData(p)->sourcePortalPea41.parent;SourceShooterParent41Plan plan;
 if(!TrySourceShooterParent41(parent,false,false,false,true,plan))return;
 GetNativePlantData(p)->sourcePortalPea41.parent=parent;
 if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return;
 p=ResolveNativeAttributePlant41(key);float x=0,y=0;int raw=0;
 if(!p||!GetNativeSourcePlantNodePoint(p,"Shoot",x,y)||!GetNativeSourceAttackDamage41(p,raw))return;
 if(!CanCreateNativeSourcePortalPea114(key.board,p->mRow,raw,0,false,1208))return;
 auto*bullet=CreateNativeSourcePortalPea114(key.board,p->mRow,x,y,raw,0,false,1208,p);if(returned)*returned=bullet;
 if(ResolveNativeAttributePlant41(key))LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);
}
bool UpdatePortalPeaPlant41(Plant*p)
{
 if(!SourcePortalPeaPlant41(p))return false;
 if(!Live(p)||!GetNativePlantData(p)->sourcePortalPea41.ready)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 auto*d=GetNativePlantData(p);const bool active=!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;
 if(!(p->mBoard->mMainCounter&1)){
  bool direct=false;if(!TryBeginSourceShooterFixed41(d->sourcePortalPea41.parent,.02f,active,direct))return true;
  if(direct){PortalPeaPlant41Shoot(p);p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);}
  if(!TryFinishSourceShooterFixed41(d->sourcePortalPea41.parent,.02f,active))return true;
 }
 d=GetNativePlantData(p);auto&s=d->sourcePortalPea41;d->idleSeconds+=.01f;
 if(active){s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
  if(s.countdown<0){s.countdown=RandRangeFloat(.95f,1.05f);
   if(ShooterGroup41HasTarget(p)||NativeGoldMagnet269CanTrigger(p))s.queued=true;}}
 float remaining=.01f;
 while(remaining>0){
  p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);auto&now=d->sourcePortalPea41;
  if(now.queued&&now.fadeRemaining==0){now.outgoingShooting=now.shooting;now.outgoingSeconds=now.seconds;now.shooting=true;now.seconds=0;now.fadeRemaining=.25f;now.queued=false;}
  const float take=now.fadeRemaining>0?(std::min)(remaining,now.fadeRemaining):remaining,rate=2.f*d->animationSpeed;
  const float old=now.seconds,oldOutgoing=now.outgoingSeconds;
  if(now.shooting)now.seconds=(std::min)(1.f,now.seconds+take*rate);
  if(now.outgoingShooting)now.outgoingSeconds=(std::min)(1.f,now.outgoingSeconds+take*rate);
  const bool outgoing=now.outgoingShooting&&oldOutgoing<.6666667f&&now.outgoingSeconds>=.6666667f;
  const bool incoming=now.shooting&&old<.6666667f&&now.seconds>=.6666667f;
  now.fadeRemaining=(std::max)(0.f,now.fadeRemaining-take);
  if(now.fadeRemaining==0){now.outgoingShooting=false;now.outgoingSeconds=0;}
  remaining-=take;
  if(outgoing)PortalPeaPlant41Shoot(p);
  p=ResolveNativeAttributePlant41(key);if(!p)return true;
  if(incoming)PortalPeaPlant41Shoot(p);
 }
 return true;
}
}
