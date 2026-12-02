// Source1327/1350 own receiver and controller. Included after SourcePumpkin41
// in the existing Defender module; common source HP/attribute paths stay shared.
namespace {
bool InitializePumpkinAttack41(Plant*p)
{
 auto*d=GetNativePlantData(p);if(!d||!SourcePumpkinAttack41Kind(d->kind))return false;
 const auto*def=FusionFindPlant(d->kind);if(!def||!def->hasStats)return false;
 SourcePlantAttack41State next;
 const bool plain=d->kind==1350;
 if(!TryInitializeSourcePlantAttack41(plain?kSourcePlainPlant41Policy:SourcePlantAttack41Policy::DamageOnly,
    def->damage,plain?def->attackIntervalSeconds:0,plain?def->attackIntervalSeconds*RandRangeFloat(.2f,.8f):0,next))return false;
 next.timeline.ready=true;next.timeline.phase=kSourcePumpkinIdle41;
 auto candidate=*d;candidate.sourceAttack41=std::move(next);candidate.batchShotCount=0;candidate.batchMode=0;
 candidate.sourceAttributeCount41=0;candidate.sourceFurnace41={};candidate.shootSeconds=-1;candidate.idleSeconds=0;
 if(d->kind==1327){candidate.sourceAttribute41={true,1.f,-1.f,0,false,0};candidate.sourcePumpkinSupplyTimer41=40.f;}
 if(!NativePlantSourceAttack41Valid(candidate))return false;
 *d=std::move(candidate);p->mShootingCounter=p->mLaunchCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;
 p->mState=STATE_NOTREADY;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool PumpkinChomperAttribute41(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);
 if(d->sourceAttributeCount41>0){
  std::vector<NativePlant41Key> cell;if(!CaptureNativeSourcePlantGridCellOrder41(key.board,p->mPlantCol,p->mRow,cell))return false;
  for(auto other:cell)if(SourcePumpkinChomperClass41(other.kind)){
   auto*q=ResolveNativeAttributePlant41(other);const auto*recipient=GetNativePlantData(q);
   if(q&&recipient&&recipient->sourceAttribute41.remaining>.5f)d->sourceAttack41.timeline.shootQueued=true;
  }
 }
 SourceAttributeClock41 next;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,1.f,next))return false;d->sourceAttribute41=next;return true;
}
void PumpkinChompEvent41(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return;auto*d=GetNativePlantData(p);
 if(d->sourceAttributeCount41>0){
  std::vector<NativePlant41Key> cell;if(!CaptureNativeSourcePlantGridCellOrder41(key.board,p->mPlantCol,p->mRow,cell))return;
  for(auto other:cell)if(SourcePumpkinChomperClass41(other.kind)){
   auto*q=ResolveNativeAttributePlant41(other);const auto*recipient=GetNativePlantData(q);
   if(!q||!recipient||recipient->sourceAttribute41.remaining<=.5f)continue;
   auto*clock=EditNativeAttributeClock41(q);SourceAttributeClock41 next;
   if(!clock||!TryAssignSourceAttributeCountdown41(*clock,.5f,next))return;
   // Consume first available -> hidden FIFO tail; hidden head stays intact.
   --d->sourceAttributeCount41;*clock=next;break;
  }
 }
 LawnNet::NetPlaySourceSound284(key.app,49,.5f,1.f); // Actual tail also runs when nothing was consumed.
}
bool PumpkinFumeColumn41(Zombie*z,int& column)
{
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
 // Zombie.Column7152E0 -> Shadow (or own Transform if null) -> exact
 // Lawnf.GetColumnFromX8847B0. No native clamping to the board's columns.
 const float sourceX=(x-float(z->mBoard->GetCellCenterX(0,0)))/float(kFusionBasePixelsX)-4.8f;
 column=PlantDamageSourceInt32((sourceX+5.599999904632568f)/1.350000023841858f);return true;
}
bool PumpkinFumeVictim41(Plant*p,Zombie*z)
{
 const auto*source=GetNativeSourceZombieData(z);int column=0;
 return z&&!z->mDead&&source&&SourcePumpkinFumeTarget41(GetNativeFusionZombieStatus(z),z->mMindControlled)&&
  std::abs(z->mRow-p->mRow)<=3&&PumpkinFumeColumn41(z,column)&&column==p->mPlantCol;
}
bool PumpkinFumeShootable41(Plant*p)
{
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*source=GetNativeSourceZombieData(z);if(!z||!source)continue;
  if(PumpkinFumeVictim41(p,z))return true;
  // Base Shootable also invokes SearchBoss, independent of row/MC/health.
  if((source->kind==44||source->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return true;
 }
 return NativeGoldMagnet269CanTrigger(p); // Existing actual PlantStatus1 receiver.
}
void PumpkinFumeEvent41(const NativePlant41Key&key,int event)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return;
 if(event==0){
  LawnNet::NetPlaySourceSound284(key.app,58,.5f,1.f);
  // AnimPreShoot creates real PS130 twice at pumpkin_damage0/Shoot, row11,
  // then rotations from speeds(0,+1)/(0,-1). This directional pure-PS
  // resource is explicitly deferred; no native/rotational stand-in is emitted.
  return;
 }
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return;bool hit=false;
 for(auto it=order.rbegin();it!=order.rend();++it){
  p=ResolveNativeAttributePlant41(key);if(!p)return;auto*z=key.board->mZombies.DataArrayTryToGet(*it);
  if(!PumpkinFumeVictim41(p,z))continue;
  const int raw=GetNativePlantData(p)->sourceAttack41.damage;
  if(!CanApplyNativeSourceTypedDamage41(z,1,raw,1350,false))return;
  (void)ApplyNativeSourceTypedDamage41(z,1,raw,1350,false);hit=true;
 }
 if(hit&&SourcePumpkinAllocated41(key))LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
}
bool UpdatePumpkinAttack41(Plant*p)
{
 NativePlant41Key key;if(!SourcePumpkinAuthority41(p,key)||!SourcePumpkinAttack41Kind(key.kind))return true;
 if(key.board->mPaused||key.app->mGameScene!=SCENE_PLAYING)return true;
 auto*d=GetNativePlantData(p);const bool active=!NativePlantDisabled363(p)&&!p->mIsAsleep;
 if(key.kind==1350){auto next=d->sourceAttack41;if(!TryStepSourcePlantAttack41(next,.01f,1.f,active))return true;d->sourceAttack41=std::move(next);}
 if(key.kind==1327){
  // The actual Update calls Plant.Update/its attribute callback first, then
  // supplies ONE hidden object even when Active/Animator is disabled or held.
  if(active)(void)AdvanceNativeAttributeClock41(p,.01f,PumpkinChomperAttribute41);
  if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);
  if(d->sourceAttributeCount41<3){d->sourcePumpkinSupplyTimer41-=.01f;
   if(d->sourcePumpkinSupplyTimer41<=0){d->sourcePumpkinSupplyTimer41=40.f;d->batchMode=uint8_t((d->batchMode+1)%3);++d->sourceAttributeCount41;}}
 }else if(active){
  auto next=d->sourceAttack41;
  // Actual PlantShootUpdate resets .95..1.05 BEFORE Shootable; HoverGarden
  // is absent from the already admitted ordinary-world WorkSpeed1 binding.
  if(next.countdown<0){next.countdown=next.interval*RandRangeFloat(.95f,1.05f);
   if(PumpkinFumeShootable41(p))next.timeline.shootQueued=true;}
  d->sourceAttack41=std::move(next);
 }
 if(!active)return true;
 float remaining=.01f;
 while(remaining>0){
  p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
  float advanced=0;int event=-1;
  if(!TryStepSourcePumpkinTimeline41(key.kind,d->sourceAttack41.timeline,d->batchShotCount,d->animationSpeed,remaining,advanced,event))return true;
  remaining=(std::max)(0.f,remaining-advanced);
  if(event>=0){if(key.kind==1327)PumpkinChompEvent41(key);else PumpkinFumeEvent41(key,event);}
  if(advanced==0&&event<0)return true;
 }
 return true;
}
}
bool UpdateNativeSourcePumpkin41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||!FusionUsesSource41Plant(d->kind)||!SourcePumpkin41Kind(d->kind))return false;
 if(SourceHypnoPumpkin41Kind(d->kind))return UpdateNativeSourceHypnoPumpkin41(p);
 if(d->kind==1318)return UpdateSourcePeaPumpkin41(p);
 if(SourcePumpkinAttack41Kind(d->kind))return UpdatePumpkinAttack41(p);
 return UpdateNativeSource41Defender(p);
}
