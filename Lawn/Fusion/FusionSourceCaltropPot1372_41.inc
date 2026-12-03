// Actual CaltropPot : Pot. KillCar precedes the independently captured attack query.
namespace CaltropPot1372Native41 {
bool Host(Plant*p){return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&!p->mDead&&p->mIsOnBoard;}
Plant* Allocated(const NativePlant41Key&key){
 if(!key.app||key.app->mBoard!=key.board||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial)return nullptr;
 const auto*c=GetNativeContext(key.board);if(!c||c->epoch!=key.epoch||c->adventureTeardown)return nullptr;
 auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(p);return p&&d&&d->kind==1372&&d->instanceToken==key.instanceToken?p:nullptr;
}
bool Target(Plant*p,Zombie*z){const auto*d=GetNativeSourceZombieData(z);if(!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mRow!=p->mRow||z->mMindControlled)return false;
 switch(GetNativeFusionZombieStatus(z)){case 1:case 3:case 7:case 9:case 10:case 12:case 16:case 20:case 21:case 22:case 23:case 24:case 44:return false;default:return true;}}
bool ScanAt(Plant*p,float x,float y,std::vector<NativePoisonRecipient41>&out){
 const double px=kFusionBasePixelsX,py=GetNativeFusionPixelsY(p->mBoard);
 const std::array<MiasmaPoint41,4>box={{{x-px*.5,y-py*.5},{x+px*.5,y-py*.5},{x+px*.5,y+py*.5},{x-px*.5,y+py*.5}}};
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>shape{};uint8_t n=0;bool enabled=false;if(!QueryNativeSourceRawRootCollider41(z,shape,n,enabled))return false;
  if(!enabled||!SourceMine41PolygonsTouch(box,{shape.data(),n}))continue;NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref))return false;out.push_back(ref);}
 return true;
}
bool Scan(Plant*p,std::vector<NativePoisonRecipient41>&out){float x=0,y=0;return GetNativeSourcePlantNodePoint(p,"",x,y)&&ScanAt(p,x,y,out);}
bool HasNut(Plant*p){std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(p->mBoard,p->mPlantCol,p->mRow,cell))return false;
 for(const auto&key:cell)if(key.kind==1048&&ResolveNativeAttributePlant41(key))return true;return false;}
bool Pumpkin(Plant*p){std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(p->mBoard,p->mPlantCol,p->mRow,cell))return false;
 for(const auto&key:cell)if(key.kind==1464)if(auto*q=ResolveNativeAttributePlant41(key);q&&q->mPlantHealth>0){(void)NativeSourcePumpkinCrashed41(q);return true;}return false;}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t){if(event!=FusionSourceGraph313Event::PlantAnimAttack41)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;float rootX=0,rootY=0;if(!GetNativeSourcePlantNodePoint(p,"",rootX,rootY))return false;const bool nut=HasNut(p);std::vector<NativePoisonRecipient41>cars;if(!Scan(p,cars))return false;
 for(const auto&ref:cars){p=Allocated(key);auto*z=ResolveNativePoisonRecipient41(ref);if(!p)return true;if(!z||z->mRow!=p->mRow||GetNativeFusionZombieStatus(z)==1||!SourceCaltrop41Driver(ref.kind))continue;
  if(ref.kind==18)HandleNativeSpecialZombie269DriverCaltrop(z);else NativeZombie313Caltrop(z);
  if(!(p=Allocated(key)))return true;LawnNet::NetPlaySourceSound284(p->mApp,77,.5f,1.f);
  if(!nut&&!Pumpkin(p))if((p=Allocated(key)))p->Die(0);
 }
 p=Allocated(key);if(!p)return true;
 // Pot.Must removes cell lift from other plants; it never moves this root.
 // Its managed transform survives synchronous Die until the frame is released.
 if(!p->mDead&&!GetNativeSourcePlantNodePoint(p,"",rootX,rootY))return false;
 std::vector<NativePoisonRecipient41>targets;if(!ScanAt(p,rootX,rootY,targets))return false;bool hit=false;
 for(const auto&ref:targets){p=Allocated(key);if(!p)return true;auto*z=ResolveNativePoisonRecipient41(ref);if(!z||!Target(p,z))continue;
  const int raw=GetNativePlantData(p)->sourceAttack41.damage;hit=true;(void)ApplyNativeSourceTypedDamage41(z,4,raw,1372,false);
 }
 if(hit&&(p=Allocated(key)))LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(0,2)),.5f,1.f);return true;
}
bool Contacts(Plant*p,const NativePlant41Key&key){auto*c=GetNativeContext(p->mBoard);auto&state=c->sourceCaltropPot1372_41[key.fullUid];
 if(state.token!=key.instanceToken||state.epoch!=key.epoch||state.lifetime!=key.lifetimeSerial)state={key.instanceToken,key.epoch,key.lifetimeSerial,{}};
 const auto previous=state.members;std::vector<NativePoisonRecipient41>next;std::vector<FusionAnimationBoxCollider303>boxes;
 if(NativeSourcePlantColliderEnabled(p)&&!GetNativeSourcePlantRootBoxes41(p,boxes))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  bool touch=false;if(!CornCaltrop1337Native41::Touch(boxes,z,touch))return false;if(!touch)continue;NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref))return false;next.push_back(ref);
  if(std::none_of(previous.begin(),previous.end(),[&](const auto&q){return CornCaltrop1337Native41::Same(q,ref);})&&z->mRow==p->mRow&&!z->mMindControlled&&GetNativeFusionZombieStatus(z)!=1&&SourceCaltrop41Driver(d->kind))GetNativePlantData(p)->sourceAttack41.timeline.shootQueued=true;
 }
 state.members=std::move(next);return true;
}
bool Attribute(const NativePlant41Key&){return true;} // Inherited Plant.AttributeEvent has no ordinary side effect.
}
bool IsNativeSourceCaltropPot1372_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==1372&&FusionUsesSource41Plant(1372);}
bool InitializeNativeSourceCaltropPot1372_41(Plant*p){using namespace CaltropPot1372Native41;
 if(!IsNativeSourceCaltropPot1372_41(p)||!Host(p)||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::PlainPlant,RandRangeFloat(.2f,.8f)))return false;d=GetNativePlantData(p);d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->sourceAttribute41={true,.5f,-1.f,0.f,false,0};d->sourceAttributeCount41=0;d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceCaltropPot1372_41(Plant*p){using namespace CaltropPot1372Native41;
 if(!IsNativeSourceCaltropPot1372_41(p))return false;if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(!(p->mBoard->mMainCounter&1)&&!Contacts(p,key))return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,Attribute);if(!(p=ResolveNativeAttributePlant41(key)))return true;auto*d=GetNativePlantData(p);
 const bool active=!NativePlantDisabled363(p)&&!p->mIsAsleep;const bool countdown=d->sourceAttack41.countdown>0;
 if(!StepNativeSourceAttack41(p,.01f,1.f,active&&countdown)||!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);
 if(active&&countdown&&d->sourceAttack41.countdown<=0){std::vector<NativePoisonRecipient41>targets;if(!Scan(p,targets))return true;
  for(const auto&ref:targets)if(auto*z=ResolveNativePoisonRecipient41(ref);z&&Target(p,z))d->sourceAttack41.timeline.shootQueued=true;
  d->sourceAttack41.countdown=d->sourceAttack41.interval+RandRangeFloat(-.1f,.1f);
 }
 if(!NativePlantDisabled363(p)){d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(key,SourceCaltropPot1372Graph41::profile,.01f,false,Event);}return true;
}
bool NativeSourceCaltropPot1372BlocksCrush41(Plant*p){using namespace CaltropPot1372Native41;
 if(!IsNativeSourceCaltropPot1372_41(p))return false;if(Pumpkin(p))return true;return HasNut(p)||GetNativePlantData(p)->sourceAttribute41.remaining>0;
}
bool GetNativeSourceCaltropPot1372Pose41(const Plant*p,SourceAttackTimelinePose41&out){const auto*d=GetNativePlantData(p);
 if(!IsNativeSourceCaltropPot1372_41(p)||!d->sourceAttack41.timeline.ready||!SourceCaltropPot1372AttackValid41(d->sourceAttack41,d->batchShotCount))return false;
 const auto&t=d->sourceAttack41.timeline;const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&st=SourceCaltropPot1372Graph41::states[SourcePlantGraph41Index(SourceCaltropPot1372Graph41::profile,phase)];name=st.nativeTrack;time=float((double(loops)*st.duration+seconds)/(st.speedParameter?d->animationSpeed:1.f));};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}

void RemoveNativeSourceCaltropPot1372_41(Plant*p){if(!IsNativeSourceCaltropPot1372_41(p)||!p->mApp||p->mApp->NetIsClient()||p->mApp->mBoard!=p->mBoard)return;if(auto*c=GetNativeContext(p->mBoard))c->sourceCaltropPot1372_41.erase(p->mBoard->mPlants.DataArrayGetID(p));}
