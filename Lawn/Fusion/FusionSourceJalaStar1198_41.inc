// Source JalaStar. AttributeEvent512CD0 tail-dispatches virtual Die(0).
namespace {
bool JalaStar1198Initialize41(Plant*p)
{
 auto*d=GetNativePlantData(p);(void)RandRangeFloat(.9f,1.1f); // Factory348 draw after Awake372; interval0 has no countdown draw.
 for(uint16_t sound:{uint16_t(39),uint16_t(59),uint16_t(60)})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return false;
 if(!EnsureNativeProjectileVisuals(p->mBoard,146))return false;
 std::array<float,6> transform;for(const char*path:{"Shoot1","Shoot2","Shoot3","Shoot4","Shoot5"})if(!GetNativeSourcePlantNodeTransform(p,path,transform))return false;
 d->sourceAttribute41={true,1.f,-1.f,0.f,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};
 d->idleSeconds=0;d->shootSeconds=-1;d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=d->batchShotCount=0;d->productionTicks=d->pendingProductionTicks=0;
 auto&t=d->sourceAttack41.timeline;t={};t.ready=true;t.phase=SourceAttackPhase41::ShooterEmpty;t.shootQueued=true; // Start607F20 SetTrigger(shake).
 p->mState=STATE_NOTREADY;p->mStateCountdown=p->mDoSpecialCountdown=p->mLaunchCounter=p->mShootingCounter=0;p->SetSleeping(false);p->mWakeUpCounter=0;
 LawnNet::NetPlaySourceSound284(p->mApp,39,.5f,1.f);return true;
}
bool JalaStar1198Update41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,[](const NativePlant41Key& eventKey){auto* live=ResolveNativeAttributePlant41(eventKey);if(!live)return false;live->Die(0);return true;});
 if((p=ResolveNativeAttributePlant41(key))&&!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished)
  (void)AdvanceNativeSourcePlantGraph41(key,SourceJalaStar1198Graph41::profile,.01f,false,[](Plant*,FusionSourceGraph313Event,int32_t){return false;});
 return true;
}
void JalaStar1198Death41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;
 const auto current=[&]()->Plant*{const auto*c=key.app&&key.app->mBoard==key.board?GetNativeContext(key.board):nullptr;
  if(!c||c->adventureTeardown||c->epoch!=key.epoch||c->lifetimeSerial!=key.lifetimeSerial)return nullptr;
  auto*q=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(q);
  return q&&d&&d->kind==1198&&d->instanceToken==key.instanceToken&&NativePlantSourceAttack41Valid(*d)?q:nullptr;};
 const int row=p->mRow,raw=GetNativePlantData(p)->sourceAttack41.damage;
 std::array<std::array<float,6>,5> poses;const char*paths[]={"Shoot1","Shoot2","Shoot3","Shoot4","Shoot5"};
 for(size_t i=0;i<poses.size();++i)if(!GetNativeSourcePlantNodeTransform(p,paths[i],poses[i]))return;
 if(!CanApplyNativeSourceJala41(key.board,row,raw,1198,nullptr,true)||!EnsureNativeProjectileVisuals(key.board,146))return;
 // All animation transforms are captured before FireLine callbacks can retire
 // the owner/world. Each subsequent damage read binds that same allocation.
 (void)ApplyNativeSourceJala41(key.board,row,raw,1198,nullptr,true);
 for(const auto&pose:poses)for(int offset=-20;offset<=20;offset+=10){
  if(!(p=current()))return;const auto*d=GetNativePlantData(p);const int damage=d->sourceAttack41.damage/18;
  const float angle=std::atan2(-pose[1],pose[0])+float(offset)*.017453292f;
  if(!EmitNativeSourceJalaStar146_41(key,damage,pose[4],pose[5],angle,row))return;
 }
}
}
bool GetNativeSourceJalaStar1198Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1198||!FusionUsesSource41Plant(1198)||!SourceJalaStar1198AttackValid41(d->sourceAttack41,d->batchShotCount)||!d->sourceAttack41.timeline.ready)return false;
 const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceJalaStar1198Graph41::profile;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&clock){const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];state=clip.nativeTrack;clock=float((double(loops)*clip.duration+seconds)/d->animationSpeed);};out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
