// Genuine PeaPumpkin own methods and independent additive Animator layer.
namespace {
bool InitializeSourcePeaPumpkin41(Plant*p)
{
 auto*d=GetNativePlantData(p);if(!d||d->kind!=1318)return false;
 SourcePlantAttack41State next;
 if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::DamageOnly,0,0,0,next))return false;
 next.timeline.ready=true;next.timeline.phase=kSourcePeaPumpkinEmpty41;
 auto candidate=*d;candidate.sourceAttack41=std::move(next);candidate.sourceAttribute41={true,1.f,-1.f,0,false,0};
 candidate.sourceAttributeCount41=0;candidate.batchShotCount=0;candidate.batchMode=0;candidate.shootSeconds=-1;candidate.idleSeconds=0;
 if(!NativePlantSourceAttack41Valid(candidate))return false;*d=std::move(candidate);
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_NOTREADY;
 p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool PeaPumpkinShootable41(Plant*p)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 // Board.InitBoundary -> Mouse.GetBoxXFromColumn(last)+2.35 -> copied by
 // Plant.Awake to vision. Planted Shadow is exactly GetPlantPosition X.
 const float vision=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow))+2.349999904632568f*float(kFusionBasePixelsX);
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){
  auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||!d)continue;
  float zx=0,zy=0;
  if(z->mRow==p->mRow&&SourcePumpkinFumeTarget41(GetNativeFusionZombieStatus(z),z->mMindControlled)&&
     GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy)&&zx>x&&zx<vision)return true;
 }
 // Plant.Shootable next calls virtual SearchBoss, independent of MC/row/HP,
 // then SearchGoldMagnet's real PlantStatus1 receiver.
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(z&&d&&(d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return true;}
 return NativeGoldMagnet269CanTrigger(p);
}
bool PeaPumpkinAttribute41(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;
 auto*d=GetNativePlantData(p);
 if(PeaPumpkinShootable41(p)){
  std::vector<NativePlant41Key> cell;if(!CaptureNativeSourcePlantGridCellOrder41(key.board,p->mPlantCol,p->mRow,cell))return false;
  for(const auto&other:cell){
   // Actual Dictionary.TryGetValue writes its out0 even when it misses.
   d->sourceAttributeCount41=SourcePeaPumpkinCount41(other.kind);
   if(!d->sourceAttributeCount41)continue;
   auto*q=ResolveNativeAttributePlant41(other);float interval=0;
   if(!q||!QueryNativeSourceShooterInterval41(q,interval))return false;
   d->sourceAttack41.timeline.shootQueued=true;
   SourceAttributeClock41 next;
   // +154 is this RECIPIENT's actual current interval, not Speed and not
   // PeaPumpkin's own0 interval. The setter below retains its shared semantics.
   if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,interval+interval,next))return false;
   d->sourceAttribute41=next;break;
  }
 }
 if(d->sourceAttribute41.remaining<3.f){SourceAttributeClock41 next;
  if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,3.f,next))return false;d->sourceAttribute41=next;}
 return true;
}
bool PeaPumpkinShot41(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;
 std::vector<NativePlant41Key> cell;if(!CaptureNativeSourcePlantGridCellOrder41(key.board,p->mPlantCol,p->mRow,cell))return false;
 for(const auto&other:cell)if(SourcePeaPumpkinCount41(other.kind)){
  auto*q=ResolveNativeAttributePlant41(other);if(!q)continue;
  // Every admitted whitelist member is an actual Shooter. The registry
  // refuses unsupported/legacy objects instead of manufacturing a receiver.
  Projectile* bullet=nullptr;if(!InvokeNativeSourceShooterAnimShoot41(q,bullet))return false;
  if(bullet&&!bullet->mDead){
   p=SourcePumpkinAllocated41(key);if(!p)return true;float x=0,y=0;
   if(!GetNativeSourcePlantNodePoint(p,"pumpkin_back/PeaShooter_Lips/Shoot",x,y))return false;
   // Transform.position only changes the genuine returned object. Other
   // split/volley emissions, row, damage, target, velocity and clocks persist.
   const float nextY=y-20.f-bullet->mPosZ,dy=nextY-bullet->mPosY;
   bullet->mPosX=x-20.f;bullet->mPosY=nextY;bullet->mShadowY+=dy;
   bullet->mX=int(bullet->mPosX);bullet->mY=int(bullet->mPosY+bullet->mPosZ);
  }
  break; // Actual first dictionary member that is a Shooter, including a real null return.
 }
 p=SourcePumpkinAllocated41(key);if(!p)return true;auto*d=GetNativePlantData(p);
 if(d->sourceAttributeCount41>0){--d->sourceAttributeCount41;
  if(d->sourceAttributeCount41>0)d->sourceAttack41.timeline.shootQueued=true;}
 return true;
}
bool UpdateSourcePeaPumpkin41(Plant*p)
{
 NativePlant41Key key;if(!SourcePumpkinAuthority41(p,key)||key.kind!=1318||key.board->mPaused||key.app->mGameScene!=SCENE_PLAYING)return true;
 if(NativePlantDisabled363(p)||p->mIsAsleep)return true;
 // Base DamageOnly modifiers already spent this native delta once in
 // NativeAbilities before this own Plant.Update/Animator receiver.
 (void)AdvanceNativeAttributeClock41(p,.01f,PeaPumpkinAttribute41);
 p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);d->idleSeconds+=.01f;
 bool priorTrigger=d->sourceAttack41.timeline.shootQueued;float remaining=.01f;
 while(remaining>0){
  p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
  float used=0;bool event=false;
  if(!TryStepSourcePeaPumpkinTimeline41(d->sourceAttack41.timeline,d->batchShotCount,d->animationSpeed,remaining,priorTrigger,used,event))return true;
  remaining=(std::max)(0.f,remaining-used);
  if(event&&!PeaPumpkinShot41(key))return true;
  if(used==0&&!event)return true;
 }
 return true;
}
}
