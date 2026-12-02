// Source ThreeSpike owns two independent countdowns and one three-state graph.
namespace {
bool ThreeSpikeSearch41(Plant*p)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 const double vision=p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d)continue;
  if((d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return true;
  float zx=0,zy=0;if(std::abs(z->mRow-p->mRow)<=1&&z->GetShadowCenter(zx,zy)&&zx>x&&zx<vision&&
   FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,false))return true;
 }return false;
}
bool ThreeSpikeShoot41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;float x=0,y=0;
 if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y)||!EnsureNativeProjectileVisuals(key.board,12))return false;
 const int row=p->mRow,last=GetNativeFusionRowCount(key.board)-1;x+=.1f*float(kFusionBasePixelsX);
 if(!CreateNativeSourceThreeSpikeShot41(p,x,y,row,0))return false;
 if(!SourceCaltropCurrent41(key))return true;LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 const auto side=[&](int targetRow){
  auto*q=ResolveNativeAttributePlant41(key);if(!q)return;
  if(!key.board->IsPoolSquare(q->mPlantCol,targetRow))(void)CreateNativeSourceThreeSpikeShot41(q,x,y,targetRow,2);
 };
 if(row<last)side(row+1);
 if(row>0)side(row-1);
 if((p=ResolveNativeAttributePlant41(key))&&(row==0||row==last))GetNativePlantData(p)->sourceThreeSpikeExtraTimer41=.2f;
 return true;
}
bool ThreeSpikeEvent41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 if(event==FusionSourceGraph313Event::PlantAnimAttack41)return SourceCaltropStrike41(p);
 if(event==FusionSourceGraph313Event::PlantAnimShoot41)return ThreeSpikeShoot41(p);
 return false;
}
}
bool IsNativeSourceThreeSpike41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1064&&FusionUsesSource41Plant(1064);}
void InitializeNativeSourceThreeSpike41(Plant*p)
{
 if(!IsNativeSourceThreeSpike41(p)||!Host(p)||p->mDead)return;
 InitializeNativeBatchAction(p);if(p->mDead)return;auto*d=GetNativePlantData(p);
 d->sourceThreeSpikeShootTimer41=0;d->sourceThreeSpikeExtraTimer41=-1;
 d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->batchShotCount=0;
}
bool UpdateNativeSourceThreeSpike41(Plant*p)
{
 if(!IsNativeSourceThreeSpike41(p))return false;if(!Host(p)||p->mDead||!p->mIsOnBoard||p->mBoard->mPaused||
  p->mApp->mGameScene!=SCENE_PLAYING||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);
 // MonoBehaviour.Invoke is separate from the Animator, including disable holds.
 if(d->sourceThreeSpikeExtraTimer41>=0){d->sourceThreeSpikeExtraTimer41-=.01f;
  if(d->sourceThreeSpikeExtraTimer41<=0){d->sourceThreeSpikeExtraTimer41=-1;float x=0,y=0;
   if(GetNativeSourcePlantNodePoint(p,"Shoot",x,y))(void)CreateNativeSourceThreeSpikeShot41(p,x,y,p->mRow,0);
   if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);
  }
 }
 // Derived PlantShootUpdate runs after Caltrop.Update in the original Update.
 if(AdvanceNativeSourceAttackCounter41(p)<=0){TryGetFusionCaltropCycleTicks(1064,RandRangeFloat(-.1f,.1f),p->mLaunchCounter);
  if(SourceCaltropReady41(p))d->sourceAttack41.timeline.shoot2Queued=true;
 }
 d->sourceThreeSpikeShootTimer41-=.01f;
 if(d->sourceThreeSpikeShootTimer41<0){d->sourceThreeSpikeShootTimer41=1.5f+RandRangeFloat(-.1f,.1f);
  if(ThreeSpikeSearch41(p))d->sourceAttack41.timeline.shootQueued=true;
 }
 if(!NativePlantDisabled363(p))(void)AdvanceNativeSourcePlantGraph41(key,SourceThreeSpikeGraph41(),.01f,true,ThreeSpikeEvent41);
 return true;
}
bool GetNativeSourceThreeSpikePose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!IsNativeSourceThreeSpike41(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;
 const auto&profile=SourceThreeSpikeGraph41();if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,true))return false;
 const auto state=SourcePlantGraph41Index(profile,t.phase);const auto&node=profile.graph->states[state];
 out={};out.state=node.nativeTrack;out.seconds=t.seconds/(node.speedParameter?d->animationSpeed:1.f);
 if(t.blending){const auto&old=profile.graph->states[SourcePlantGraph41Index(profile,t.outgoing)];out.outgoing=old.nativeTrack;
  out.outgoingSeconds=t.outgoingSeconds/(old.speedParameter?d->animationSpeed:1.f);out.incomingWeight=t.fadeElapsed/t.fadeDuration;
 }return true;
}
