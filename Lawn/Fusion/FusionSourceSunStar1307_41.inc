namespace SunStar1307Native41 {
bool World(Plant*p){return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&!p->mDead&&p->mIsOnBoard&&NativeSourceStar41WorldSupported(p->mBoard);}
bool StarPumpkin(Plant*p){std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(p->mBoard,p->mPlantCol,p->mRow,cell))return false;
 for(const auto&key:cell)if(auto*q=ResolveNativeAttributePlant41(key)){uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(q,tags))return false;if(tags&Source41Generated::Tag41_pumpkinPlant)return key.kind==1089;}return false;
}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t){auto*d=GetNativePlantData(p);if(!d)return false;
 if(event==FusionSourceGraph313Event::PlantDefaultStatus41){d->batchMode=0;return true;}
 if(event!=FusionSourceGraph313Event::PlantAnimShoot41)return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 for(size_t i=0;i<5;++i){p=ResolveNativeAttributePlant41(key);if(!p)return true;if(!SourceStarEmit41(p,i))return false;}
 p=ResolveNativeAttributePlant41(key);if(p)LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(3,4)),.5f,1.f);return true;
}
}
bool IsNativeSourceSunStar1307_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==1307&&FusionUsesSource41Plant(1307);}
bool InitializeNativeSourceSunStar1307_41(Plant*p){using namespace SunStar1307Native41;
 if(!IsNativeSourceSunStar1307_41(p)||!World(p)||!EnsureNativeProjectileVisuals(p->mBoard,39))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 const float speed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0.f))return false;d=GetNativePlantData(p);d->animationSpeed=speed;
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return NativePlantSourceAttack41Valid(*d);
}
bool ActivateNativeSourceSunStar1307_41(Plant*p){
 if(!IsNativeSourceSunStar1307_41(p)||!SunStar1307Native41::World(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return false;auto*d=GetNativePlantData(p);
 // Source Shoot623D70 is strictly greater than25, not >=25 and not collected-in-flight sun.
 if(d->batchMode||p->mBoard->mSunMoney<=25||!d->sourceAttack41.timeline.ready||!p->mBoard->TakeSunMoney(25))return false;
 d->batchMode=25;d->sourceAttack41.timeline.shootQueued=true;return true;
}
bool UpdateNativeSourceSunStar1307_41(Plant*p){using namespace SunStar1307Native41;
 if(!IsNativeSourceSunStar1307_41(p))return false;if(!World(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 if(NativePlantDisabled363(p)||p->mIsAsleep)return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(StarPumpkin(p))(void)ActivateNativeSourceSunStar1307_41(p);p=ResolveNativeAttributePlant41(key);if(!p)return true;
 auto*d=GetNativePlantData(p);d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(key,SourceSunStar1307Graph41::profile,.01f,false,Event);return true;
}
bool GetNativeSourceSunStar1307Pose41(const Plant*p,SourceAttackTimelinePose41&out){const auto*d=GetNativePlantData(p);
 if(!IsNativeSourceSunStar1307_41(p)||!d->sourceAttack41.timeline.ready||!SourceSunStar1307AttackValid41(d->sourceAttack41,d->batchShotCount))return false;
 const auto&t=d->sourceAttack41.timeline;FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,SourceSunStar1307Graph41::profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&st=SourceSunStar1307Graph41::states[SourcePlantGraph41Index(SourceSunStar1307Graph41::profile,phase)];name=st.nativeTrack;const float rate=FusionSourceGraph313Rate(st,FusionSourceGraph313Multiplier(st,input));time=rate>0?float((double(loops)*st.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
