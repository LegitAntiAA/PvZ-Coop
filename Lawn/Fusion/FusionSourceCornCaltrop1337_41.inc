// Actual CornCaltrop:Plant. Trigger handlers own the slow and HashSet; no Caltrop attack alias.
namespace CornCaltrop1337Native41 {
bool Host(Plant*p){return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&!p->mDead&&p->mIsOnBoard&&NativeSourceDamage41WorldSupported(p->mBoard);}
bool Eligible(Plant*p,Zombie*z){return z&&z->mRow==p->mRow&&!z->mMindControlled&&SourceBamboo41LandStatus(GetNativeFusionZombieStatus(z));}
bool Same(const NativePoisonRecipient41&a,const NativePoisonRecipient41&b){return a.localUID==b.localUID&&a.instanceToken==b.instanceToken&&a.netId==b.netId&&a.kind==b.kind&&a.epoch==b.epoch&&a.lifetimeSerial==b.lifetimeSerial;}
bool Touch(const std::vector<FusionAnimationBoxCollider303>&boxes,Zombie*z,bool&hit){
 std::array<MiasmaPoint41,8>shape{};uint8_t n=0;bool enabled=false;hit=false;if(!QueryNativeSourceRawRootCollider41(z,shape,n,enabled))return false;if(!enabled)return true;
 for(const auto&box:boxes){std::array<MiasmaPoint41,4>corners;for(unsigned i=0;i<4;++i)corners[i]={box.corners[i][0],box.corners[i][1]};if(SourceMine41PolygonsTouch(corners,{shape.data(),n})){hit=true;break;}}return true;
}
NativeCornCaltrop1337Contacts41* State(const NativePlant41Key&key){
 if(!key.app||key.app->mBoard!=key.board||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial)return nullptr;auto*c=GetNativeContext(key.board);if(!c||c->epoch!=key.epoch||c->adventureTeardown)return nullptr;
 auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(p);if(!p||p->mDead||!d||d->kind!=1337||d->instanceToken!=key.instanceToken)return nullptr;
 auto it=c->sourceCornCaltrop1337_41.find(key.fullUid);if(it==c->sourceCornCaltrop1337_41.end()||it->second.token!=key.instanceToken||it->second.epoch!=key.epoch||it->second.lifetime!=key.lifetimeSerial)return nullptr;return &it->second;
}
bool Contacts(Plant*p,const NativePlant41Key&key){
 auto*state=State(key);if(!state)return false;const auto previous=state->members;std::vector<NativePoisonRecipient41>physical;
 std::vector<FusionAnimationBoxCollider303>boxes;if(NativeSourcePlantColliderEnabled(p)&&!GetNativeSourcePlantRootBoxes41(p,boxes))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead||!GetNativeSourceZombieData(z))continue;bool hit=false;if(!Touch(boxes,z,hit))return false;if(!hit)continue;
  NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref))return false;physical.push_back(ref);}
 // Physical exits and invalid Stay remove only an existing HashSet member.
 for(const auto&ref:previous){auto*z=ResolveNativePoisonRecipient41(ref);const bool contact=std::any_of(physical.begin(),physical.end(),[&](const auto&q){return Same(q,ref);});
  if(z&&contact&&Eligible(p,z))continue;if(z)if(auto*d=GetNativeSourceZombieData(z);d&&d->sourceButterSpeed41!=0)(void)SetNativeSourceButterSpeed41(z,1.f);
  if(!(state=State(key)))return true;std::erase_if(state->members,[&](const auto&q){return Same(q,ref);});}
 // Enter and valid Stay both add once and write .5, except a real active butter0.
 for(const auto&ref:physical){auto*z=ResolveNativePoisonRecipient41(ref);if(!z||!Eligible(p,z))continue;
  if(!(state=State(key)))return true;if(std::none_of(state->members.begin(),state->members.end(),[&](const auto&q){return Same(q,ref);}))state->members.push_back(ref);
  if(auto*d=GetNativeSourceZombieData(z);d&&d->sourceButterSpeed41!=0)(void)SetNativeSourceButterSpeed41(z,.5f);}
 return true;
}
bool Attribute(const NativePlant41Key&key){
 auto*state=State(key);if(!state)return true;const auto members=state->members;
 const auto world=[&](){const auto*c=key.app->mBoard==key.board&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial?GetNativeContext(key.board):nullptr;return c&&c->epoch==key.epoch&&!c->adventureTeardown;};
 for(const auto&ref:members){if(!world())return true;if(!ResolveNativePoisonRecipient41(ref))continue;(void)ApplyNativeSourceButterAllocated41(ref,100,true);}
 // This synchronous source method is not destroy-cancelled midway through its HashSet enumeration.
 if(world())if(auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid)){auto*d=GetNativePlantData(p);if(d&&d->kind==1337&&d->instanceToken==key.instanceToken){SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,3.f,next))return false;d->sourceAttribute41=next;}}return true;
}
}
bool IsNativeSourceCornCaltrop1337_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==1337&&FusionUsesSource41Plant(1337);}
bool InitializeNativeSourceCornCaltrop1337_41(Plant*p){
 using namespace CornCaltrop1337Native41;if(!IsNativeSourceCornCaltrop1337_41(p)||!Host(p))return false;auto*d=GetNativePlantData(p);if(d->sourceAttribute41.ready)return true;
 d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f); // Interval0 consumes neither countdown nor producer RNG.
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0.f))return false;d=GetNativePlantData(p);SourceAttributeClock41 initial;initial.ready=true;SourceAttributeClock41 next;
 if(!TryAssignSourceAttributeCountdown41(initial,3.f,next))return false;d->sourceAttribute41=next;d->sourceAttributeCount41=0;d->idleSeconds=0;d->shootSeconds=-1;
 d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->waterTargetId=d->waterTargetToken=0;
 p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;GetNativeContext(key.board)->sourceCornCaltrop1337_41[key.fullUid]={key.instanceToken,key.epoch,key.lifetimeSerial,{}};
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceCornCaltrop1337_41(Plant*p){
 using namespace CornCaltrop1337Native41;if(!IsNativeSourceCornCaltrop1337_41(p))return false;if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(!(p->mBoard->mMainCounter&1))if(!Contacts(p,key))return true;
 if(!(p=ResolveNativeAttributePlant41(key)))return true;
 if(!NativePlantDisabled363(p)&&!p->mIsAsleep){(void)AdvanceNativeAttributeClock41(p,.01f,Attribute);if((p=ResolveNativeAttributePlant41(key)))GetNativePlantData(p)->idleSeconds+=.01f;}return true;
}
void RemoveNativeSourceCornCaltrop1337_41(Plant*p){if(!IsNativeSourceCornCaltrop1337_41(p)||!p->mApp||p->mApp->NetIsClient()||p->mApp->mBoard!=p->mBoard)return;auto*c=GetNativeContext(p->mBoard);if(c)c->sourceCornCaltrop1337_41.erase(p->mBoard->mPlants.DataArrayGetID(p));} // No invented OnDestroy speed reset.
