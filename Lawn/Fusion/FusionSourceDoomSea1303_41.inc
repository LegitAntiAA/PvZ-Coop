// Actual Plant-only DoomSeaShroom; Eat is reached by Mouse.TryEatSeashroom.
namespace {
bool DoomSea1303Land41(int s)
{if(s<0||s>48)return false;if(s>=3&&s<=13)return s==4||s==5||s==6||s==8||s==11;if(s>=16&&s<=24)return s==17||s==18||s==19||s==22;return s!=44;}
bool DoomSea1303Shoot41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;float x=0,y=0,rootX=0,rootY=0;
 if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y)||!GetNativeSourcePlantNodePoint(p,"",rootX,rootY))return false;
 Zombie*chosen=nullptr;float closest=(std::numeric_limits<float>::max)();std::vector<uint32_t> order;
 if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 // CheckZombie52A310 has no HP/beforeDying/collider-enabled predicate.
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);float zx=0,zy=0;
  if(!z||z->mDead||!d||z->mMindControlled||z->mRow!=p->mRow||!DoomSea1303Land41(GetNativeFusionZombieStatus(z))||!GetNativeSourceZombie269NodePoint(z,"",zx,zy)||zx<=rootX)continue;
  const float dx=(zx-rootX)/float(kFusionBasePixelsX),dy=(zy-rootY)/float(GetNativeFusionPixelsY(key.board)),distance=dx*dx+dy*dy;
  if(distance<closest){closest=distance;chosen=z;}
 }
 float tx=rootX+8.f*float(kFusionBasePixelsX),ty=rootY,vx=0,vy=0;int row=p->mRow;
 if(chosen){if(!QueryNativeSourceZombieColliderPosition41(chosen,tx,ty)||!QueryNativeSourceZombieKinematics41(chosen,vx,vy))return false;row=chosen->mRow;}
 FusionLobberLaunch launch;if(!TryMakeFusionLobberVelocityLaunch({x,y},{tx,ty},{vx,vy},1.5,nullptr,launch,GetNativeFusionPixelsY(key.board)))return false;
 int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;
 auto*q=EmitNativeSourceDoomThrow152_41(key.board,row,launch,raw,-1,p);if(!q)return false;
 if(key.app->mBoard==key.board&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial)LawnNet::NetPlaySourceSound284(key.app,uint16_t(3+Sexy::Rand(2)),.5f,1.f);return true;
}
bool DoomSea1303Event41(Plant*p,FusionSourceGraph313Event e,int32_t)
{return e==FusionSourceGraph313Event::PlantAnimShoot41&&DoomSea1303Shoot41(p);}
bool DoomSea1303Initialize41(Plant*p)
{
 (void)RandRangeFloat(.9f,1.1f);auto*d=GetNativePlantData(p);if(!EnsureNativeProjectileVisuals(p->mBoard,152))return false;
 for(uint16_t sound:{uint16_t(3),uint16_t(4),uint16_t(70)})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return false;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 d->sourceAttribute41={};d->sourceAttributeCount41=0;d->sourceFurnace41={};d->idleSeconds=0;d->shootSeconds=-1;
 d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=d->batchShotCount=d->productionTicks=d->pendingProductionTicks=0;
 auto&t=d->sourceAttack41.timeline;t={};t.ready=true;t.phase=SourceAttackPhase41::ShooterEmpty;
 p->mState=STATE_READY;p->mStateCountdown=p->mDoSpecialCountdown=p->mLaunchCounter=p->mShootingCounter=0;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool DoomSea1303Update41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished)(void)AdvanceNativeSourcePlantGraph41(key,SourceDoomSea1303Graph41::profile,.01f,false,DoomSea1303Event41);return true;
}
}
bool FeedNativeSourceDoomSea1303_41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!p||!d||d->kind!=1303||!FusionUsesSource41Plant(1303)||p->mDead||p->mNetGhost||!p->mIsOnBoard||p->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(p->mBoard)||!d->sourceAttack41.timeline.ready)return false;
 GetNativePlantData(p)->sourceAttack41.timeline.shootQueued=true;return true; // Real queued eat trigger survives a busy state.
}
bool GetNativeSourceDoomSea1303Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1303||!FusionUsesSource41Plant(1303)||!d->sourceAttack41.timeline.ready||!SourceDoomSea1303AttackValid41(d->sourceAttack41,d->batchShotCount))return false;
 const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceDoomSea1303Graph41::profile;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&clock){const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];state=clip.nativeTrack;clock=float(double(loops)*clip.duration+seconds);};out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
