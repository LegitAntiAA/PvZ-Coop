namespace VisualPlantPairNative41 {
bool Owned(const Plant*p){const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceVisualPlantPair41Kind(d->kind);}
bool Host(Board*b){const auto*c=GetNativeContext(b);return b&&b->mApp&&b->mApp->mBoard==b&&!b->mApp->NetIsClient()&&c&&!c->adventureTeardown&&NativeSourceDamage41WorldSupported(b);}
Plant* Allocated(const NativePlant41Key&k){NativePlant41Facts f;if(!TryReadNativePlant41(k,f))return nullptr;return k.board->mPlants.DataArrayTryToGet(k.fullUid);}
bool Image(Board*b,uint16_t kind){auto*c=GetNativeContext(b);if(!c||!c->visuals)return false;std::string error;return c->visuals->EnsureSourcePlantImage41(kind,error);}
bool SameList(const std::vector<NativePlant41Key>&a,const std::vector<NativePlant41Key>&b){if(a.size()!=b.size())return false;for(size_t i=0;i<a.size();++i)if(a[i].fullUid!=b[i].fullUid||a[i].instanceToken!=b[i].instanceToken)return false;return true;}
bool Plants(Board*b,uint16_t kind,std::vector<NativePlant41Key>&out){std::vector<NativePlant41Key>all;if(!CaptureNativeSourcePlantListOrder41(b,all))return false;std::erase_if(all,[&](const auto&k){return k.kind!=kind;});out=std::move(all);return true;}
bool FinishMixed(Plant*p){NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;World world(key.board);const auto s=GetNativePlantData(p)->sourceVisualPlantPair41;const int order=p->mRenderOrder;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 p->Die(0);if(!world.Same())return true; // Managed coroutine retains its captured column/row/result after Die.
 (void)SpawnNativeNpc41Effect(key.board,11,x,y-.5f*float(GetNativeFusionPixelsY(key.board)),order,true);if(!world.Same())return true; // Genuine current4.1 Particle11; no numeric legacy alias.
 Plant*made=nullptr;const auto outcome=TryCreateNativeSourceSetPlant41(key.board,s.column,s.row,uint16_t(s.result),made,false);if(!world.Same())return true;
 if(outcome==NativeSourceExistingPlacement41Result::Unavailable)return false;
 if(!made){(void)CreateNativeDroppedCard269(key.board,uint16_t(s.result),0,x,y-.5f*float(GetNativeFusionPixelsY(key.board)));return true;}
 if(NativeDroppedCard269Puff41(uint16_t(s.result)))for(unsigned n=0;n<2;++n){made=nullptr;(void)TryCreateNativeSourceSetPlant41(key.board,s.column,s.row,uint16_t(s.result),made,false);if(!world.Same())break;}return true;
}
bool StepMixed(Plant*p){auto&s=GetNativePlantData(p)->sourceVisualPlantPair41;if(s.mixedElapsed<1){s.mixedElapsed+=.01f;return true;}return FinishMixed(p);}
bool Start(Plant*p){auto*d=GetNativePlantData(p);auto&s=d->sourceVisualPlantPair41;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;World world(key.board);
 if(d->kind==217){s.started=true;if(s.holographicType==-1){const int col=p->mPlantCol,row=p->mRow;p->Die(0);if(world.Same())(void)TryCreateNativeSourceFreeSet41(key.board,col,row,3);return true;}return true;}
 int32_t result=d->sourceAttributeCount41;std::vector<uint16_t>materials;if(!SourceMixedGetMaterials221_41(result,materials))return false;
 for(auto kind:materials)if(!Image(key.board,kind))return false;if(!world.Same())return true;p=Allocated(key);if(!p)return true;d=GetNativePlantData(p);auto v=d->sourceVisualPlantPair41;
 v.result=result;v.column=p->mPlantCol;v.row=p->mRow;if(!GetNativeSourcePlantNodePoint(p,"Shadow",v.centerX,v.centerY))return false;v.mixedElapsed=0;
 const float step=360.f/float(materials.size()),start=RandRangeFloat(0,360);constexpr float radians=.01745329238474369f;
 for(size_t i=0;i<materials.size();++i){(void)RandRangeFloat(.9f,1.1f);/* Actual instantiated material Plant.Awake372; no SetPlant factory348. */const float a=(float(i)*step+start)*radians,dx=std::cos(a),dy=std::sin(a);v.materials.push_back({materials[i],std::atan2(dy,dx),std::sqrt(dx*dx+dy*dy)});}
 v.started=true;d->sourceVisualPlantPair41=std::move(v);return StepMixed(p); // StartCoroutine runs its first MoveNext synchronously.
}
}
bool InitializeNativeSourceVisualPlantPair41(Plant*p){if(!VisualPlantPairNative41::Owned(p))return false;auto*d=GetNativePlantData(p);(void)RandRangeFloat(.9f,1.1f);d->sourceAttribute41={};d->sourceFurnace41={};d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;p->mState=STATE_READY;p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=p->mStateCountdown=0;
 // Unity Start follows post-factory property/count writes. It is not executed inside this synchronous native Awake adapter.
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceVisualPlantPair41(Plant*p){if(!VisualPlantPairNative41::Owned(p))return false;if(!VisualPlantPairNative41::Host(p->mBoard)||p->mDead||p->mNetGhost||p->mBoard->mPaused||NativeSourcePlantAnimatorStopped36341(p))return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!GetNativePlantData(p)->sourceVisualPlantPair41.started)return true;
 (void)AdvanceNativeSourcePlantGraph41(key,SourceVisualPlantPairGraph41::profile,.01f,false,[](Plant*,FusionSourceGraph313Event,int32_t){return false;});return true;
}
void StepNativeSourceVisualPlantPair41(Board*b){if(!VisualPlantPairNative41::Host(b)||b->mPaused||b->mApp->mGameScene!=SCENE_PLAYING)return;World world(b);std::vector<NativePlant41Key>all;if(!CaptureNativeSourcePlantListOrder41(b,all,false))return;
 for(const auto&key:all){if(!SourceVisualPlantPair41Kind(key.kind))continue;if(!world.Same())return;auto*p=ResolveNativeAttributePlant41(key);if(!p)continue;
  const bool okay=!GetNativePlantData(p)->sourceVisualPlantPair41.started?VisualPlantPairNative41::Start(p):key.kind==221?VisualPlantPairNative41::StepMixed(p):true;
  if(!world.Same())return;if(!okay)if((p=ResolveNativeAttributePlant41(key)))p->Die(255);
 }
}

bool SetNativeSourceHolographicType217_41(Plant*p,uint16_t kind){if(!VisualPlantPairNative41::Owned(p)||GetNativePlantData(p)->kind!=217||!VisualPlantPairNative41::Host(p->mBoard)||p->mDead||!FusionFindPlant(kind))return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 const auto&old=GetNativePlantData(p)->sourceVisualPlantPair41;if(old.holographicImages.size()>=65535||!VisualPlantPairNative41::Image(key.board,kind))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;(void)RandRangeFloat(.9f,1.1f);/* Actual image Plant.Awake372, no gameplay factory. */auto&s=GetNativePlantData(p)->sourceVisualPlantPair41;s.holographicImages.push_back(kind);s.holographicType=kind;return true;
}
bool TryNativeSourceVisualPlantDamage41(Plant*p,int raw,int type,Zombie*maker){if(!VisualPlantPairNative41::Owned(p))return false;const auto*d=GetNativePlantData(p);if(d->kind==221)return true;if(!VisualPlantPairNative41::Host(p->mBoard)||p->mDead)return true;NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return true;
 const int32_t kind=d->sourceVisualPlantPair41.holographicType;std::vector<NativePlant41Key>targets;if(kind<0||kind>65535){p->Die(0);return true;}if(!VisualPlantPairNative41::Plants(owner.board,uint16_t(kind),targets))return true;
 if(targets.empty()||owner.kind==kind){p->Die(0);return true;}World world(owner.board);const uint32_t makerUid=maker?owner.board->mZombies.DataArrayGetID(maker):0;const auto*md=maker?GetNativeSourceZombieData(maker):nullptr;const uint32_t makerToken=md?md->instanceToken:0;
 for(const auto&key:targets){if(!world.Same())return true;auto*q=ResolveNativeAttributePlant41(key);if(!q)break;Zombie*actualMaker=makerUid?owner.board->mZombies.DataArrayTryToGet(makerUid):nullptr;if(actualMaker&&makerToken){const auto*z=GetNativeSourceZombieData(actualMaker);if(!z||z->instanceToken!=makerToken)actualMaker=nullptr;}
  if(actualMaker)ApplyNativeSourcePlantDamage(q,raw/int(targets.size()),type,actualMaker);else ApplyNativeSourcePlantDamage(q,raw/int(targets.size()),type);
  if(!world.Same())return true;if((q=ResolveNativeAttributePlant41(key)))q->mEatenFlashCountdown=20;
  std::vector<NativePlant41Key>current;if(!VisualPlantPairNative41::Plants(owner.board,uint16_t(kind),current)||!VisualPlantPairNative41::SameList(targets,current))break; // Actual non-alloc GetPlants list invalidates its enumerator when membership changes.
 }return true;
}
bool NativeSourceVisualPlantCrushImmune41(const Plant*p){if(!VisualPlantPairNative41::Owned(p))return false;const auto*d=GetNativePlantData(p);return d->kind==221||!d->sourceVisualPlantPair41.holographicImages.empty();}
bool GetNativeSourceVisualPlantPairPose41(const Plant*p,SourceAttackTimelinePose41&out){if(!VisualPlantPairNative41::Owned(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;if(!SourcePlantGraph41TimelineValid(SourceVisualPlantPairGraph41::profile,t,d->batchShotCount,false))return false;out={};out.state="idle";out.seconds=d->animationSpeed>0?float((double(t.loops)*2+t.seconds)/d->animationSpeed):0;out.incomingWeight=1;return true;}
