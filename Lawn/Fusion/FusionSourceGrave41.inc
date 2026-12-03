// Both source239 and361 use the actual Gravebuster class. The coroutine is
// independent of Animator speed and resolves its current cell every iteration.
namespace {
bool Grave41Alive(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&SourceGrave41Kind(d->kind)&&FusionUsesSource41Plant(d->kind)&&!p->mDead&&!(d->crushFlags366&2);}
bool Grave41Finish(Plant*p)
{
 bool handled=false;if(!FinishNativeSourceHammer19Gravebuster41(p,handled))return false;if(handled)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 auto*grave=p->mBoard->GetGraveStoneAt(p->mPlantCol,p->mRow);
 if(!grave){float x=0,y=0;if(!CanCreateNativeDroppedCard269(key.board,key.kind,0)||!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
  if(!CreateNativeDroppedCard269(key.board,key.kind,0,x,y-float(GetNativeFusionPixelsY(key.board))))return false;
 }else{grave->GridItemDie();AddNativeSourceStarMissionCount41(key.board,14);} // Actual Busting.TryAddCount14 follows real GridItem.Die.
 World world(key.board);if(world.Same())p->Die(8);return true;
}
bool Grave41BustStep(Plant*p)
{
 auto*d=GetNativePlantData(p);if(d->shootSeconds<0)return true;
 if(d->shootSeconds>=4.5f)return Grave41Finish(p);
 d->shootSeconds+=.01f;
 d->sourceGraveOffsetY41+=.01f*.15f; // Actual Transform.position -= Vector3.up*dt*.15.
 // Source moves the gravestone's mask to Shadow-(0,.8) during each yield.
 // Its pure SpriteMask presentation has no native GridItem gameplay field.
 return true;
}
bool Grave41Event(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 if(event!=FusionSourceGraph313Event::PlantAnimBustUp41)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 GetNativePlantData(p)->shootSeconds=0;
 if(!Grave41BustStep(p))return false;
 if((p=ResolveNativeAttributePlant41(key)))LawnNet::NetPlaySourceSound284(key.app,132,.5f,1.f);
 // Source child"GraveSplat" GameObject.SetActive(true) remains in the own model.
 return true;
}
bool Grave41Initialize(Plant*p)
{
 auto*d=GetNativePlantData(p);d->sourceAttribute41={};d->sourceAttributeCount41=0;d->sourceFurnace41={};d->sourceGraveOffsetY41=0;
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->sourceAttack41.timeline.shootQueued=true; // Actual Start.SetTrigger("bust").
 d->batchMode=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=0;d->damageStage=0;
 d->productionTicks=d->pendingProductionTicks=0;d->shootSeconds=-1;d->idleSeconds=0;
 p->mState=STATE_READY;p->mStateCountdown=p->mDoSpecialCountdown=0;p->mLaunchCounter=p->mShootingCounter=0;
 p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool Grave41Update(Plant*p)
{
 if(!Grave41Alive(p))return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(!Grave41BustStep(p))return true;
 if(!(p=ResolveNativeAttributePlant41(key))||!Grave41Alive(p)||NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;
 (void)AdvanceNativeSourcePlantGraph41(key,SourceGraveGraph41::profile,.01f,false,Grave41Event);return true;
}
}
void ResetNativeSourceGraveRoot41(Plant*p)
{auto*d=GetNativePlantData(p);if(d&&SourceGrave41Kind(d->kind)&&FusionUsesSource41Plant(d->kind))d->sourceGraveOffsetY41=0;}
void NativeSourceGraveRemoving41(Plant*p,int reason)
{
 auto*d=GetNativePlantData(p);if(!d||!SourceGrave41Kind(d->kind)||!FusionUsesSource41Plant(d->kind)||p->mNetGhost||p->mApp->NetIsClient())return;
 if(reason==9||reason==10||reason==13||reason==255)return;
 d->shootSeconds=-1; // Actual StopCoroutine(bust); current mask localY=3.6 is cosmetic.
}
bool GetNativeSourceGravePose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 const auto*d=GetNativePlantData(p);if(!d||!SourceGrave41Kind(d->kind)||!FusionUsesSource41Plant(d->kind))return false;
 const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceGraveGraph41::profile;
 if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,false))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){
  const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=clip.nativeTrack;
  const float rate=FusionSourceGraph313Rate(clip,clip.speedParameter?d->animationSpeed:1.f);
  time=rate>0?float((double(loops)*clip.duration+seconds)/rate):0;
 };
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);
 if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}
 return true;
}
