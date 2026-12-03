namespace BigSpike1487Native41 {
bool Host(Plant*p){return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&!p->mDead&&p->mIsOnBoard&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
FusionWorld269Reference Ref(Zombie*z){const auto*d=GetNativeSourceZombieData(z);return d?FusionWorld269Reference{z->mNetId,d->instanceToken}:FusionWorld269Reference{};}
Zombie* Resolve(Board*b,FusionWorld269Reference ref){if(!ref.id)return nullptr;Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&z->mNetId==ref.id&&Ref(z).token==ref.token)return z;return nullptr;}
bool CanSpike(Plant*p,Zombie*z){
 const auto*d=GetNativeSourceZombieData(z);if(!z||!d||z->mDead||z->mBoard!=p->mBoard||d->beforeDying||GetNativeFusionZombieStatus(z)==1||GetNativeFusionZombieHealth(z)<=0||
  !SourceCaltrop41Target(GetNativeFusionZombieStatus(z),z->mMindControlled))return false;
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return false;
 const float vision=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX);
 return x<vision;
}
Zombie* Find(Plant*p){
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return nullptr;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;
 const auto&spikes=GetNativePlantData(p)->sourceBigSpikes1487_41;Zombie*result=nullptr;float closest=(std::numeric_limits<float>::max)();
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!CanSpike(p,z))continue;const auto ref=Ref(z);
  if(std::any_of(spikes.begin(),spikes.end(),[&](const auto&s){return s.attacking&&s.target.id==ref.id&&s.target.token==ref.token;}))continue;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"",zx,zy))continue;const float dx=(zx-x)/float(kFusionBasePixelsX),dy=(zy-y)/float(GetNativeFusionPixelsY(p->mBoard));const float distance=dx*dx+dy*dy;
  if(distance<closest){closest=distance;result=z;}
 }return result;
}
void Stop(SourceBigSpike1487State41&s){s.attacking=false;s.target={};}
bool SetPosition(Plant*p,SourceBigSpike1487State41&s,float x,float y){float px=0,py=0;if(!GetNativeSourcePlantNodePoint(p,"",px,py))return false;s.x=x;s.y=y;s.localX=x-px;s.localY=y-py;return true;}
bool Start(Plant*p,unsigned slot,Zombie*z){
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return false;auto&s=GetNativePlantData(p)->sourceBigSpikes1487_41[slot];
 s.created=true;s.target=Ref(z);s.elapsed=0;s.attacking=true;s.hit=false;s.row=uint8_t(z->mRow);return SetPosition(p,s,x,y);
}
bool KillCar(Plant*p,Zombie*z){const auto*d=GetNativeSourceZombieData(z);if(!d||!SourceCaltrop41Driver(d->kind))return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 if(d->kind==18)HandleNativeSpecialZombie269DriverCaltrop(z);else NativeZombie313Caltrop(z);if(SourceCaltropCurrent41(key))LawnNet::NetPlaySourceSound284(key.app,77,.5f,1.f);return true;
}
bool UpdateSpikes(Plant*p,const NativePlant41Key&key){
 for(unsigned i=0;i<3;++i){p=ResolveNativeAttributePlant41(key);if(!p)return true;auto&s=GetNativePlantData(p)->sourceBigSpikes1487_41[i];
  s.recover=(std::max)(0.f,s.recover-.01f);if(!s.attacking||NativePlantDisabled363(p)||p->mIsAsleep)continue;s.elapsed+=.01f;
  if(!s.hit){auto*z=Resolve(key.board,s.target);if(!CanSpike(p,z)){Stop(s);continue;}
   float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return false;s.x=x;s.y=y;s.row=uint8_t(z->mRow);
   if(s.elapsed>=.08f){s.hit=true;const bool car=KillCar(p,z);p=ResolveNativeAttributePlant41(key);if(!p)return true;
    if(car)GetNativePlantData(p)->sourceBigSpikes1487_41[i].recover=30;
    else {int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;const auto ref=GetNativePlantData(p)->sourceBigSpikes1487_41[i].target;
     if((z=Resolve(key.board,ref)))(void)ApplyNativeSourceTypedDamage41(z,4,raw,1487,false);
     p=ResolveNativeAttributePlant41(key);if(!p)return true;LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(0,2)),.5f,1.f);
    }
   }
  }
  p=ResolveNativeAttributePlant41(key);if(!p)return true;auto&current=GetNativePlantData(p)->sourceBigSpikes1487_41[i];
  if(!SetPosition(p,current,current.x,current.y))return false;if(current.elapsed>=.4f)Stop(current);
 }return true;
}
bool Ready(Plant*p){if(SourceCaltropReady41(p))return true;
 for(const auto&s:GetNativePlantData(p)->sourceBigSpikes1487_41)if(s.recover<=0&&!s.attacking&&Find(p))return true;return false;
}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t){
 if(event!=FusionSourceGraph313Event::PlantAnimAttack41)return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!SourceCaltropStrike41(p))return false;
 p=ResolveNativeAttributePlant41(key);if(!p)return true;
 for(unsigned i=0;i<3;++i){p=ResolveNativeAttributePlant41(key);if(!p)return true;const auto&s=GetNativePlantData(p)->sourceBigSpikes1487_41[i];
  if(s.recover>0||s.attacking)continue;auto*z=Find(p);if(!z)return true;if(!Start(p,i,z))return false;
 }return true;
}
}
bool IsNativeSourceBigSpike1487_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==1487&&FusionUsesSource41Plant(1487);}
bool InitializeNativeSourceBigSpike1487_41(Plant*p){using namespace BigSpike1487Native41;
 if(!IsNativeSourceBigSpike1487_41(p)||!Host(p)||!EnsureNativeSourceBigSpike1487Visual41(p->mBoard))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 const float speed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::PlainPlant,RandRangeFloat(.2f,.8f)))return false;d=GetNativePlantData(p);d->animationSpeed=speed;d->sourceBigSpikes1487_41={};
 d->sourceAttribute41={};d->sourceAttributeCount41=0;d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceBigSpike1487_41(Plant*p){using namespace BigSpike1487Native41;
 if(!IsNativeSourceBigSpike1487_41(p))return false;if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!UpdateSpikes(p,key))return true;p=ResolveNativeAttributePlant41(key);if(!p)return true;
 const bool active=!NativePlantDisabled363(p)&&!p->mIsAsleep;const bool clock=GetNativePlantData(p)->sourceAttack41.countdown>0;
 if(!StepNativeSourceAttack41(p,.01f,1.f,active&&clock))return true;p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);
 if(active&&clock&&d->sourceAttack41.countdown<=0){if(Ready(p))d->sourceAttack41.timeline.shootQueued=true;d->sourceAttack41.countdown=d->sourceAttack41.interval+RandRangeFloat(-.1f,.1f);}
 if(active){d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(key,SourceBigSpike1487Graph41::profile,.01f,false,Event);}return true;
}
bool GetNativeSourceBigSpike1487Pose41(const Plant*p,SourceAttackTimelinePose41&out){
 const auto*d=GetNativePlantData(p);if(!IsNativeSourceBigSpike1487_41(p)||!d->sourceAttack41.timeline.ready||!SourceBigSpike1487AttackValid41(d->sourceAttack41,d->batchShotCount))return false;
 const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceBigSpike1487Graph41::profile;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&clock){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;clock=float((double(loops)*s.duration+seconds)/d->animationSpeed);};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
bool GetNativeSourceBigSpike1487RenderRow41(const Plant*p,unsigned slot,int&row){
 if(!IsNativeSourceBigSpike1487_41(p)||slot>=3||p->mDead||!p->mIsOnBoard)return false;const auto&s=GetNativePlantData(p)->sourceBigSpikes1487_41[slot];if(!s.created||!s.attacking)return false;row=s.row;return true;
}
