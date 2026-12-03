// Actual CaltropKelp_water : Attacker : Plant; its attack state does not use Speed.
namespace CaltropKelp1237Native41 {
bool Host(Plant*p){return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&!p->mDead&&p->mIsOnBoard;}
bool Touch(Plant*p,Zombie*z){
 float x=0,y=0;std::array<MiasmaPoint41,8>points{};uint8_t n=0;bool enabled=false,hit=false;
 if(!GetNativeSourcePlantNodePoint(p,"",x,y)||!QueryNativeSourceRawRootCollider41(z,points,n,enabled)||!enabled)return false;
 const double px=kFusionBasePixelsX,py=GetNativeFusionPixelsY(p->mBoard);
 for(unsigned i=0;i<n;++i){points[i].x=(points[i].x-x)/px;points[i].y=(points[i].y-y)/py;}
 return TryMiasmaCirclePolygon41(0,0,.5,{points.data(),n},hit)&&hit;
}
bool Target(Plant*p,Zombie*z){const auto*d=GetNativeSourceZombieData(z);if(!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mRow!=p->mRow||z->mMindControlled)return false;
 const int s=GetNativeFusionZombieStatus(z);return s!=10&&s!=12&&s!=16;}
bool Scan(Plant*p,std::vector<NativePoisonRecipient41>&out){std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!z||!Touch(p,z))continue;NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref))return false;out.push_back(ref);}return true;}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t){if(event!=FusionSourceGraph313Event::PlantAnimAttack41)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;std::vector<NativePoisonRecipient41>targets;if(!Scan(p,targets))return false;
 for(const auto&ref:targets){p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*z=ResolveNativePoisonRecipient41(ref);if(!z||!Target(p,z))continue;
  int raw=0;if(!GetNativeSourceAttackDamage41(p,raw)||!ApplyNativeSourceTypedDamage41(z,4,raw,1237,false))return false;
  // Managed virtual SetKelped follows TakeDamage even when that hit was lethal.
  if(!(p=ResolveNativeAttributePlant41(key)))return true;
  (void)SetNativeSourceKelpedAllocated41(ref,2.f,false);
  if(!(p=ResolveNativeAttributePlant41(key)))return true;
  if(SourceCaltrop41Driver(ref.kind))ApplyNativeSourcePlantDamage(p,10,0);
 }return true;
}
}
bool IsNativeSourceCaltropKelp1237_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==1237&&FusionUsesSource41Plant(1237);}
bool InitializeNativeSourceCaltropKelp1237_41(Plant*p){using namespace CaltropKelp1237Native41;
 if(!IsNativeSourceCaltropKelp1237_41(p)||!Host(p)||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);const float initial=RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::PlainPlant,initial))return false;d=GetNativePlantData(p);d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return NativePlantSourceAttack41Valid(*d);
}
bool UpdateNativeSourceCaltropKelp1237_41(Plant*p){using namespace CaltropKelp1237Native41;
 if(!IsNativeSourceCaltropKelp1237_41(p))return false;if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;const bool active=!NativePlantDisabled363(p)&&!p->mIsAsleep;
 if(!StepNativeSourceAttack41(p,.01f,1.f,active)||!(p=ResolveNativeAttributePlant41(key)))return true;auto*d=GetNativePlantData(p);
 if(active&&d->sourceAttack41.countdown<0){d->sourceAttack41.countdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f);
  std::vector<NativePoisonRecipient41>targets;if(!Scan(p,targets))return true;
  for(const auto&ref:targets)if(auto*z=ResolveNativePoisonRecipient41(ref);z&&Target(p,z))d->sourceAttack41.timeline.shootQueued=true;
 }
 if(!NativePlantDisabled363(p)){d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(key,SourceCaltropKelp1237Graph41::profile,.01f,false,Event);}return true;
}
bool GetNativeSourceCaltropKelp1237Pose41(const Plant*p,SourceAttackTimelinePose41&out){const auto*d=GetNativePlantData(p);
 if(!IsNativeSourceCaltropKelp1237_41(p)||!d->sourceAttack41.timeline.ready||!SourceCaltropKelp1237AttackValid41(d->sourceAttack41,d->batchShotCount))return false;
 const auto&t=d->sourceAttack41.timeline;const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&st=SourceCaltropKelp1237Graph41::states[SourcePlantGraph41Index(SourceCaltropKelp1237Graph41::profile,phase)];name=st.nativeTrack;time=float((double(loops)*st.duration+seconds)/(st.speedParameter?d->animationSpeed:1.f));};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
