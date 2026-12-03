// UltimateMelonCannon:MelonCannon:CobCannon. Own controller and StartShoot,
// sharing captured current-attack creation and the existing Cannon aim frontend.
namespace UltimateMelon964Native41 {
bool Host(const Plant*p){return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mDead&&p->mIsOnBoard&&!p->mNetGhost&&!p->mApp->NetIsClient()&&NativeSourceDamage41WorldSupported(p->mBoard);}
bool Charge(const NativePlant41Key&key){auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);d->batchMode=2;d->sourceAttack41.timeline.shoot2Queued=true;return true;}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t){
 if(event!=FusionSourceGraph313Event::PlantAnimShoot41)return false;
 const int sound=RandRangeInt(3,4);LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(sound),1.f,1.f);
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 NativeProjectileData source;source.kind=187;source.specialType=14;
 if(!GetNativeSourceAttackDamage41(p,source.damage)||!PrepareNativeProjectileSource41(source,964,9))return false;source.sourceBulletStatus41=1;if(!MarkNativeSourceCapturedAttack41(source,p))return false;
 return SpawnCannon(p->mBoard,p->mBoard->PixelToGridYKeepOnBoard(p->mTargetX,p->mTargetY),x,y,float(p->mTargetX),float(p->mTargetY),187,source.damage,0,0,&source)!=nullptr;
}
}
bool IsNativeSourceUltimateMelon964_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==964&&FusionUsesSource41Plant(964);}
bool InitializeNativeSourceUltimateMelon964_41(Plant*p){
 if(!IsNativeSourceUltimateMelon964_41(p)||!UltimateMelon964Native41::Host(p))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 if(!EnsureNativeProjectileVisuals(p->mBoard,187)||!EnsureNativeWorldRemainder269Assets(p->mBoard,NativeWorldRemainder269Family::SubMelon41,0))return false;
 for(uint16_t sound:{3,4,41})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return false;
 d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 SourceAttributeClock41 zero;zero.ready=true;if(!TryAssignSourceAttributeCountdown41(zero,.5f,d->sourceAttribute41))return false;
 d->sourceAttributeCount41=0;d->idleSeconds=0;d->shootSeconds=-1;d->batchMode=0;d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=0;d->productionTicks=50;d->pendingProductionTicks=0;
 p->mState=STATE_COBCANNON_ARMING;p->mStateCountdown=50;p->mShootingCounter=p->mLaunchCounter=p->mDoSpecialCountdown=0;p->mTargetX=p->mTargetY=-1;
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool NativeSourceUltimateMelon964AfterMix41(Plant*p,uint16_t old){
 // Actual Awake sets firstLoad=true. CheckMix result964 overwrites it with
 // oldkind!=915 BEFORE deferred Start; only915 therefore reloads on birth.
 if(!IsNativeSourceUltimateMelon964_41(p)||!UltimateMelon964Native41::Host(p))return false;if(old!=915)return true;
 auto*d=GetNativePlantData(p);SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,35.f,next))return false;
 d->sourceAttribute41=next;d->batchMode=0;d->sourceAttack41.timeline.shoot2Queued=false;d->productionTicks=p->mStateCountdown=3500;p->mState=STATE_COBCANNON_ARMING;return true;
}
bool CanAimNativeSourceUltimateMelon964_41(const Plant*p){const auto*d=GetNativePlantData(p);return IsNativeSourceUltimateMelon964_41(p)&&p->mIsOnBoard&&!p->mDead&&p->mPlantHealth>0&&d->batchMode==2&&CanApplyNativeFusionGameplay(p->mBoard);}
bool AimNativeSourceUltimateMelon964_41(Plant*p,int x,int y){
 if(!CanAimNativeSourceUltimateMelon964_41(p)||!UltimateMelon964Native41::Host(p)||!p->mBoard->IsValidGridCell(p->mBoard->PixelToGridX(x,y),p->mBoard->PixelToGridY(x,y)))return false;
 auto*d=GetNativePlantData(p);SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,35.f,next))return false;
 p->mTargetX=x;p->mTargetY=y;d->sourceAttack41.timeline.shootQueued=true;d->batchMode=0;d->sourceAttribute41=next;d->productionTicks=p->mStateCountdown=3500;p->mState=STATE_COBCANNON_ARMING;return true;
}
bool UpdateNativeSourceUltimateMelon964_41(Plant*p){
 if(!IsNativeSourceUltimateMelon964_41(p))return false;if(!UltimateMelon964Native41::Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,UltimateMelon964Native41::Charge);if(!(p=ResolveNativeAttributePlant41(key)))return true;
 auto*d=GetNativePlantData(p);d->productionTicks=p->mStateCountdown=d->sourceAttribute41.remaining>0?int(std::ceil(d->sourceAttribute41.remaining*100.f)):0;p->mState=d->batchMode==2?STATE_COBCANNON_READY:STATE_COBCANNON_ARMING;
 (void)AdvanceNativeSourcePlantGraph41(key,UltimateMelon964Graph41::profile,NativePlantDisabled363(p)?0.f:.01f,true,UltimateMelon964Native41::Event);if(!(p=ResolveNativeAttributePlant41(key)))return true;
 GetNativePlantData(p)->idleSeconds+=.01f;return true;
}
bool GetNativeSourceUltimateMelon964Pose41(const Plant*p,SourceAttackTimelinePose41&out){
 const auto*d=GetNativePlantData(p);if(!IsNativeSourceUltimateMelon964_41(p)||!d->sourceAttack41.timeline.ready||!SourceUltimateMelon964Attack41Valid(d->sourceAttack41,d->batchShotCount))return false;
 const auto&t=d->sourceAttack41.timeline;const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&st=UltimateMelon964Graph41::graph.states[SourcePlantGraph41Index(UltimateMelon964Graph41::profile,phase)];name=st.nativeTrack;time=float((double(loops)*st.duration+seconds)/d->animationSpeed);};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
