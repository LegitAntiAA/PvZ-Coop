// ObsidianJalapeno: actual Plant-only clock, RealTakeDamage, and DieEvent.
// SetTrigger("explode") has no corresponding parameter/edge in its own
// controller, so it does not invent an explosion-animation state transition.
namespace {
bool ObsidianJala1173Attribute41(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;
 auto*d=GetNativePlantData(p);SourceAttributeClock41 next;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,1.f,next))return false;
 d->sourceAttribute41=next;
 return ApplyNativeSourcePlantRealDamage41(p,p->mPlantMaxHealth/5);
}
bool InitializeObsidianJala1173_41(Plant*p)
{
 (void)RandRangeFloat(.9f,1.1f); // Separate factory current348 draw after Awake's origin372 draw.
 auto*d=GetNativePlantData(p);d->sourceAttribute41={true,1.f,-1.f,0.f,false,0};
 d->sourceAttributeCount41=0;d->sourceFurnace41={};d->idleSeconds=0;d->shootSeconds=-1;
 d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=0;d->batchShotCount=0;
 d->productionTicks=d->pendingProductionTicks=0;
 p->mState=STATE_NOTREADY;p->mStateCountdown=p->mDoSpecialCountdown=0;
 p->mLaunchCounter=p->mShootingCounter=0;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool UpdateObsidianJala1173_41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,ObsidianJala1173Attribute41);
 if((p=ResolveNativeAttributePlant41(key))&&!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished)
  GetNativePlantData(p)->idleSeconds+=.01f*GetNativePlantData(p)->animationSpeed;
 return true;
}
void ObsidianJala1173Death41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;
 const int row=p->mRow,raw=GetNativePlantData(p)->sourceAttack41.damage;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||
  !CanApplyNativeSourceJala41(key.board,row,raw,1173,nullptr,true)||
  !CanApplyNativeSourceGlobalFreeze41(key.board,x,y,400))return;
 World world(key.board);
 (void)ApplyNativeSourceJala41(key.board,row,raw,1173,nullptr,true);
 if(world.Same())(void)ApplyNativeSourceGlobalFreeze41(key.board,x,y,400);
}
}
