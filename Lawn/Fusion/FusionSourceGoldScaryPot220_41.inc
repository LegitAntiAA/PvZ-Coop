namespace GoldScaryPot220Native41 {
struct World {LawnApp*app;Board*b;uint64_t serial;uint32_t epoch;explicit World(Board*p):app(p?p->mApp:nullptr),b(p),serial(GetNativeContextLifetimeSerial41(p)),epoch(GetNativeContext(p)?GetNativeContext(p)->epoch:0){}bool Same()const{if(!app||app->mBoard!=b||!serial||GetNativeContextLifetimeSerial41(b)!=serial)return false;const auto*c=GetNativeContext(b);return c&&c->epoch==epoch&&!c->adventureTeardown;}};
struct ItemKey {World world;uint32_t uid;uint16_t net;explicit ItemKey(GridItem*g):world(g->mBoard),uid(g->mBoard->mGridItems.DataArrayGetID(g)),net(g->mNetId){}GridItem*Get()const{if(!world.Same())return nullptr;auto*g=world.b->mGridItems.DataArrayTryToGet(uid);return g&&!g->mDead&&g->mNetId==net&&g->mGridItemType==GRIDITEM_SCARY_POT&&g->mFusionScaryGold22041.ready?g:nullptr;}};
bool Host(Board*b){return b&&b->mApp&&b->mApp->mBoard==b&&!b->mApp->NetIsClient()&&GetNativeContext(b)&&!GetNativeContext(b)->adventureTeardown&&NativeSourcePlantDamage41WorldSupported(b);}
bool Excluded(uint16_t kind){for(const auto&t:Source41Generated::plantTags41)if(t.kind==kind)return t.categoryMask&(Source41Generated::Tag41_waterPlant|Source41Generated::Tag41_flyingPlant|Source41Generated::Tag41_potPlant);return true;}
bool Pool(const Plant*p,std::vector<uint16_t>&out){
 const auto*d=GetNativePlantData(p);if(!d||!CaptureNativeSourceAllPlantTypes41(p->mBoard,out))return false;
 std::erase_if(out,[](auto k){return Excluded(k);});
 if(d->sourceGoldScaryPot22041.ulti){
  // Ordinary BoardTag.isSuperRandom=false: the source REPLACES the pool with
  // TravelDictionary.PlantInfo keys and present nullable subtypes, including
  // their real order/multiplicity. This does not enable Travel gameplay.
  out.clear();for(const auto&entry:sourceTravelPlantInfo41){out.push_back(entry.kind);if(entry.subType>=0)out.push_back(uint16_t(entry.subType));}
 }else if(d->sourceAttributeCount41==1)std::erase_if(out,[](auto k){return !SourcePresentBasic41(k);});
 else if(d->sourceAttributeCount41==2)std::erase_if(out,[](auto k){return SourcePresentBasic41(k)||SourcePresentSuper41(k)||SourceIsUltiPlant41(k);});
 else std::erase_if(out,[](auto k){return !SourcePresentSuper41(k);});
 // GoldScaryPot.<Hit>b__4_2: type masks above, then LimTravel(false).
 // The accepted native source co-op access profile has enableAllTravelPlant
 // true, so LimTravel is false without enabling Travel boards/modifiers.
 std::erase_if(out,[](auto k){return Excluded(k);});if(out.empty())out.push_back(256);return true;
}
bool Room(Board*b){return Host(b)&&b->mGridItems.mBlock&&b->mGridItems.mSize<b->mGridItems.mMaxSize&&EnsureNativeSourceScaryPotGoldGrid220_41(b)&&LawnNet::NetSourceSound284Ready(b->mApp,93)&&LawnNet::NetSourceSound284Ready(b->mApp,126);}
GridItem* Create(Board*b,int col,int row,int32_t kind){
 if(!Room(b)||!b->IsValidGridCell(col,row))return nullptr;auto*g=b->mGridItems.DataArrayAlloc();if(!g)return nullptr;
 g->mApp=b->mApp;g->mBoard=b;g->mGridItemType=GRIDITEM_SCARY_POT;g->mGridItemState=GRIDITEM_STATE_SCARY_POT_QUESTION;g->mGridX=col;g->mGridY=row;
 // GridItem.SetGridItem467E30: common LandY+.3, then the actual ScaryPot
 // cases4/5/6/9/10/11/12 add+.4 (Grave7's later-.2 does not apply).
 g->mPosX=float(b->GetCellCenterX(col,row));g->mPosY=float(b->GridToPixelY(col,row)+50)-(.3f+.4f)*float(GetNativeFusionPixelsY(b));g->mGridItemCounter=0;
 g->mRenderOrder=Board::MakeRenderOrder(RENDER_LAYER_GRAVE_STONE,row,3);g->mNetId=b->NetAllocId();g->mNetGhost=false;g->mFusionScaryGold22041={true,kind,0,false,false};
 if(!g->mNetId){b->mGridItems.DataArrayFree(g);return nullptr;}
 return g;
}
bool NoEvent(Plant*,FusionSourceGraph313Event,int32_t){return false;}
}
bool IsNativeSourceGoldScaryPot220_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==220&&FusionUsesSource41Plant(220);}
bool CanFeedNativeSourceGoldScaryPot220_41(const Plant*p,uint16_t donor){const auto*d=GetNativePlantData(p);return IsNativeSourceGoldScaryPot220_41(p)&&p&&!p->mDead&&p->mIsOnBoard&&d&&d->sourceAttributeCount41>=0&&d->sourceAttributeCount41<3&&FusionFindPlant(donor);}
bool FeedNativeSourceGoldScaryPot220_41(Plant*p,uint16_t donor){
 if(!CanFeedNativeSourceGoldScaryPot220_41(p,donor)||!GoldScaryPot220Native41::Host(p->mBoard)||p->mNetGhost)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto*d=GetNativePlantData(p);d->sourceGoldScaryPot22041.storedPlants.push_back(donor);
 if(SourceIsUltiPlant41(donor))d->sourceGoldScaryPot22041.ulti=true;
 else d->sourceAttributeCount41+=SourcePresentBasic41(donor)?1:SourcePresentSuper41(donor)?3:2;
 d->sourceAttack41.timeline.shootQueued=true;LawnNet::NetPlaySourceSound284(key.app,56,.5f,1.f);return true;
}
bool HitNativeSourceGoldScaryPot220_41(Plant*p){
 using namespace GoldScaryPot220Native41;if(!IsNativeSourceGoldScaryPot220_41(p)||!Host(p->mBoard)||p->mDead||p->mNetGhost||!Room(p->mBoard))return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;GoldScaryPot220Native41::World world(key.board);const auto*d=GetNativePlantData(p);const int col=p->mPlantCol,row=p->mRow;int32_t selected=-1;
 std::vector<uint16_t>pool;if(d->sourceGoldScaryPot22041.ulti||d->sourceAttributeCount41!=0){if(!Pool(p,pool))return false;for(auto kind:pool)if(!CanCreateNativeDroppedCard269(key.board,kind,0))return false;}
 // Real source creates GridItem11 before its random draw. Allocation and
 // complete outcome readiness are established before any source side effects.
 auto*g=GoldScaryPot220Native41::Create(key.board,col,row,-1);if(!g)return false;GoldScaryPot220Native41::ItemKey item(g);if(!world.Same())return true;
 if(!pool.empty()){selected=pool[size_t(RandRangeInt(0,int(pool.size())-1))];g=item.Get();if(!g)return true;g->mFusionScaryGold22041.plantKind=selected;}
 g=item.Get();if(!g)return true;g->mFusionScaryGold22041.invokePending=true;g->mFusionScaryGold22041.remaining=.25f;
 // Hitted4703E0 follows the actual random choice: Hammer child, sound93,
 // Invoke(OnHitted,.25), then the original Plant.Die0.
 LawnNet::NetPlaySourceSound284(key.app,93,.5f,1.f);if(!world.Same())return true;
 p=ResolveNativeAttributePlant41(key);if(p)p->Die(0);return true;
}
void UpdateNativeSourceScaryPotGoldGrid220_41(GridItem*g){
 using namespace GoldScaryPot220Native41;if(!g||!g->mFusionScaryGold22041.ready||g->mDead||g->mNetGhost||!Host(g->mBoard)||g->mBoard->mPaused||g->mApp->mGameScene!=SCENE_PLAYING)return;
 GoldScaryPot220Native41::ItemKey key(g);auto&s=g->mFusionScaryGold22041;if(s.hit||!s.invokePending)return;if(s.remaining>.01f){s.remaining-=.01f;++g->mGridItemCounter;return;}
 const int32_t kind=s.plantKind;if(kind>=0&&!CanCreateNativeDroppedCard269(g->mBoard,uint16_t(kind),0))return;
 s.remaining=0;s.invokePending=false;s.hit=true;++g->mGridItemCounter;const float x=g->mPosX,y=g->mPosY;auto*b=g->mBoard;
 // OnHitted4705F0: hit guard -> sound126 -> genuine dropped card -> GridItem.Die.
 LawnNet::NetPlaySourceSound284(g->mApp,126,.5f,1.f);if(!key.world.Same())return;
 if(kind>=0)(void)CreateNativeDroppedCard269(b,uint16_t(kind),0,x,y);
 if((g=key.Get()))g->GridItemDie();
}
bool InitializeNativeSourceGoldScaryPot220_41(Plant*p){
 using namespace GoldScaryPot220Native41;if(!IsNativeSourceGoldScaryPot220_41(p)||!Host(p->mBoard))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;d=GetNativePlantData(p);d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);
 d->sourceGoldScaryPot22041={};d->sourceAttribute41={};d->sourceAttributeCount41=0;d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceGoldScaryPot220_41(Plant*p){
 using namespace GoldScaryPot220Native41;if(!IsNativeSourceGoldScaryPot220_41(p))return false;if(!Host(p->mBoard)||p->mDead||p->mNetGhost||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;GetNativePlantData(p)->idleSeconds+=.01f*GetNativePlantData(p)->animationSpeed;
 (void)AdvanceNativeSourcePlantGraph41(key,SourceGoldScaryPotGraph220_41::profile,.01f,false,GoldScaryPot220Native41::NoEvent);return true;
}
bool GetNativeSourceGoldScaryPotPose220_41(const Plant*p,SourceAttackTimelinePose41&out){
 const auto*d=GetNativePlantData(p);if(!IsNativeSourceGoldScaryPot220_41(p)||!d->sourceAttack41.timeline.ready)return false;const auto&profile=SourceGoldScaryPotGraph220_41::profile;const auto&t=d->sourceAttack41.timeline;FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&clock){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));clock=rate>0?float((double(loops)*s.duration+seconds)/rate):0;};out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
