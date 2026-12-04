// Genuine Pumpkin Chest / Ender Pumpkin Chest managed storage and coroutine.
namespace PumpinerChestNative41 {
bool Owned(const Plant*p){const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourcePumpinerChest41Kind(d->kind);}
bool Host(Board*b){const auto*c=GetNativeContext(b);return b&&b->mApp&&b->mApp->mBoard==b&&!b->mApp->NetIsClient()&&c&&!c->adventureTeardown&&NativeSourceDamage41WorldSupported(b);}
Plant* Allocated(const NativePlant41Key&key){NativePlant41Facts f;if(!TryReadNativePlant41(key,f))return nullptr;return key.board->mPlants.DataArrayTryToGet(key.fullUid);}
SourcePumpinerDictionary41* Dictionary(Plant*p){if(!Owned(p))return nullptr;auto*d=GetNativePlantData(p);auto*c=GetNativeContext(p->mBoard);return d->kind==5002?(c?&c->sourceEndChestDictionary41:nullptr):&d->sourcePumpinerChest41.local;}
const SourcePumpinerDictionary41* Dictionary(const Plant*p){return Dictionary(const_cast<Plant*>(p));}
bool Land(Plant*p,bool rejectPumpkin){uint32_t tags=0;return p&&GetNativePlantData(p)&&TryGetNativeSourcePlantTags41(p,tags)&&
 !(tags&(Source41Generated::Tag41_flyingPlant|Source41Generated::Tag41_potPlant|(rejectPumpkin?Source41Generated::Tag41_pumpkinPlant:0u)))&&!FusionLily267PlantKind(GetNativePlantData(p)->kind);}
void Close(Board*b){auto*c=GetNativeContext(b);if(!c||!c->sourcePumpinerChestOpen41.owner.id)return;c->sourcePumpinerChestOpen41={};b->mPaused=false;if(b->mApp->mNetManager&&b->mApp->mNetManager->IsHosting())b->mApp->mNetManager->SendPauseState(false);}
bool Add(Plant*p,uint16_t kind,bool ignoreStack,bool fromPumpiner){if(!Owned(p)||!Host(p->mBoard)||p->mDead)return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 auto*d=GetNativePlantData(p);auto*dict=Dictionary(p);if(!dict||!SourcePumpinerAdd41(d->sourcePumpinerChest41,*dict,kind,ignoreStack))return false;
 // Base Add appends contains after its dictionary write. The ordinary prefabs
 // have no onOpenChest persistent callbacks and gambling=false.
 if(key.kind==5002&&!fromPumpiner)(void)AddNativeSourcePlantShield41(p,1000.f);return true;
}
void OnRemove(Plant*p){if(!Owned(p)||GetNativePlantData(p)->kind!=5002)return;auto&shield=GetNativePlantData(p)->sourceDamage41.shield;shield=(std::max)(0,SourcePlantDamage41Subtract(shield,p->mPlantMaxHealth/16));}
bool Check(Plant*p){if(GetNativePlantData(p)->kind==5002)return true;NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;
 std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(owner.board,p->mPlantCol,p->mRow,cell))return false;
 for(const auto&key:cell){if(key.fullUid==owner.fullUid)continue;auto*q=ResolveNativeAttributePlant41(key);if(!Land(q,false))continue;
  float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;World world(owner.board);p->Die(8);if(!world.Same())return true;(void)CreateNativeDroppedCard269(owner.board,1410,0,x,y);return true;
 }return true;
}
bool Take(Plant*p,uint16_t kind){if(!Owned(p)||!Host(p->mBoard))return false;NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;auto*dict=Dictionary(p);if(!dict)return false;const int slot=SourcePumpinerFind41(*dict,kind);if(slot<0)return false;
 World world(owner.board);float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y)||!CanCreateNativeDroppedCard269(owner.board,kind,0))return false;
 const int count=dict->slots[size_t(slot)].count;if(count<2)SourcePumpinerRemove41(*dict,kind);else SourcePumpinerWrite41(*dict,kind,std::bit_cast<int32_t>(uint32_t(count)-1u));
 auto&contains=GetNativePlantData(p)->sourcePumpinerChest41.contains;if(const auto i=std::find(contains.begin(),contains.end(),kind);i!=contains.end())contains.erase(i);OnRemove(p);
 LawnNet::NetPlaySourceSound284(owner.app,23,.5f,1.f);
 // Lawnf.RandomPos(...,.5) adapted to the native host RNG's uniform disk.
 const float angle=RandRangeFloat(0,2.f*std::numbers::pi_v<float>),radius=std::sqrt(RandRangeFloat(0,1))*.5f;x+=std::cos(angle)*radius*float(kFusionBasePixelsX);y-=std::sin(angle)*radius*float(GetNativeFusionPixelsY(owner.board));
 const float minY=RandRangeFloat(-4,4); // Actual DroppedCard.Awake RNG precedes velocity draws.
 auto*c=CreateNativeDroppedCard269(owner.board,kind,0,x,y,true);if(!world.Same())return true;if(!c)return false;auto*d=EditNativeDroppedCard269Data(c);if(!d)return false;d->sourceFromPumpiner41=true;
 if(NativeDroppedCard269Puff41(kind)){d->sourceMovingWay41=2;d->sourceMinY41=minY;} // TypeMgr.IsPuff8DD340, category14; not a water policy.
 return true;
}
bool AutoPlace(Plant*p){NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;World world(owner.board);std::vector<NativePlant41Key>all;
 if(!CaptureNativeSourcePlantListOrder41(owner.board,all))return false;std::vector<std::pair<int,int>>empty;SourcePumpinerDictionary41 counts;
 for(const auto&key:all){if(key.kind!=1444)continue;auto*endPumpkin=ResolveNativeAttributePlant41(key);if(!endPumpkin)continue;const int col=endPumpkin->mPlantCol,row=endPumpkin->mRow;
  std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(owner.board,col,row,cell))return false;Plant*land=nullptr;
  for(const auto&ref:cell)if(auto*q=ResolveNativeAttributePlant41(ref);Land(q,true)){land=q;break;}
  if(!land){empty.emplace_back(col,row);continue;}p=Allocated(owner);if(!p)return true;auto*dict=Dictionary(p);const uint16_t kind=GetNativePlantData(land)->kind;
  if(dict&&SourcePumpinerFind41(*dict,kind)>=0){const int i=SourcePumpinerFind41(counts,kind);SourcePumpinerWrite41(counts,kind,i<0?1:std::bit_cast<int32_t>(uint32_t(counts.slots[size_t(i)].count)+1u));}
 }
 p=Allocated(owner);if(!p||empty.empty())return true;int32_t selected=GetNativePlantData(p)->sourcePumpinerChest41.lastPlacedPlant;
 if(SourcePumpinerDictionaryCount41(counts)){const SourcePumpinerEntry41*best=nullptr;for(const auto&e:counts.slots)if(e.kind!=0xffff&&(!best||e.count>best->count))best=&e;if(best)selected=best->kind;}
 if(selected<0||selected>65535)return true;auto*dict=Dictionary(p);int i=dict?SourcePumpinerFind41(*dict,uint16_t(selected)):-1;if(i<0||dict->slots[size_t(i)].count<1)return true;int32_t remaining=dict->slots[size_t(i)].count;
 for(auto[col,row]:empty){if(remaining<1||!world.Same())return true;Plant*created=nullptr;const auto result=TryCreateNativeSourceSetPlant41(owner.board,col,row,uint16_t(selected),created,false);
  if(result==NativeSourceExistingPlacement41Result::Unavailable)return false;if(!world.Same())return true;if(!created)continue;
  p=Allocated(owner);if(!p)return true;GetNativePlantData(p)->sourcePumpinerChest41.lastPlacedPlant=selected;dict=Dictionary(p);if(!dict)return false;remaining=std::bit_cast<int32_t>(uint32_t(remaining)-1u);SourcePumpinerWrite41(*dict,uint16_t(selected),remaining);if(!remaining)SourcePumpinerRemove41(*dict,uint16_t(selected));OnRemove(p);
 }return true;
}
bool Collect(Plant*p){NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;World world(owner.board);float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 std::vector<std::pair<uint32_t,uint32_t>>cards;Coin*c=nullptr;while(owner.board->mCoins.IterateNext(c)){const auto*d=GetNativeDroppedCard269Data(c);if(c->mDead||!d||d->sourceFromPumpiner41||d->heldSlot!=255)continue;
  // The actual source layer is Coin. Native card collider/position is its
  // authoritative co-op receiver; no projectile or legacy pickup alias.
  const float cx=c->mPosX+25,cy=c->mPosY+35;const float nearestX=(std::clamp)(x,cx-25,cx+25),nearestY=(std::clamp)(y,cy-35,cy+35);
  const float dx=(nearestX-x)/float(kFusionBasePixelsX),dy=(nearestY-y)/float(GetNativeFusionPixelsY(owner.board));if(dx*dx+dy*dy<=25)cards.emplace_back(owner.board->mCoins.DataArrayGetID(c),d->instanceToken);
 }
 for(auto[uid,token]:cards){if(!world.Same())return true;p=Allocated(owner);if(!p||p->mDead)return true;c=owner.board->mCoins.DataArrayTryToGet(uid);const auto*d=GetNativeDroppedCard269Data(c);if(!c||c->mDead||!d||d->instanceToken!=token||d->heldSlot!=255||d->sourceFromPumpiner41)continue;
  if(!Add(p,d->kind,false,false))continue;if(!world.Same())return true;c=owner.board->mCoins.DataArrayTryToGet(uid);if(c&&GetNativeDroppedCard269Data(c)&&GetNativeDroppedCard269Data(c)->instanceToken==token)c->Die();
  // Particle11 absorption remains an explicit cosmetic tail.
 }
 if(!world.Same())return true;p=Allocated(owner);return !p||AutoPlace(p);
 // ChangePlant requires both actual TravelAdvanced46 and47; held ordinaryfalse.
}
}
bool InitializeNativeSourcePumpinerChest41(Plant*p){if(!PumpinerChestNative41::Owned(p))return false;auto*d=GetNativePlantData(p);NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;
 (void)RandRangeFloat(.9f,1.1f);/* Ctor defaults already own storage; Start never clears it. */if(d->kind==5002)d->sourcePumpinerChest41.collectRemaining=1;d->sourceAttribute41={};d->sourceFurnace41={};d->sourceAttributeCount41=d->kind==5002?1:0;d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;p->mState=STATE_READY;p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=p->mStateCountdown=0;
 if(!NativePlantSourceAttack41Valid(*d)||!NativePlantSourceAttribute41Valid(*d)||!PumpinerChestNative41::Check(p))return false;
 p=ResolveNativeAttributePlant41(owner);if(!p||owner.kind!=5002)return true;GetNativePlantData(p)->sourcePumpinerChest41.collectRemaining=1;return PumpinerChestNative41::Collect(p);
}
bool UpdateNativeSourcePumpinerChest41(Plant*p){if(!PumpinerChestNative41::Owned(p))return false;if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||p->mBoard->mPaused||NativeSourcePlantAnimatorStopped36341(p))return true;
 NativePlant41Key key;if(TryBindNativePlant41(p,key))(void)AdvanceNativeSourcePlantGraph41(key,SourcePumpinerChestGraph41::profile,.01f,false,[](Plant*,FusionSourceGraph313Event,int32_t){return false;});return true;
}
bool SaveNativeSourcePumpinerChestCard41(Plant*p,Coin*coin){if(!PumpinerChestNative41::Owned(p)||!coin||coin->mDead||coin->mBoard!=p->mBoard)return false;const auto*data=GetNativeDroppedCard269Data(coin);if(!data)return false;NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;
 if(!PumpinerChestNative41::Add(p,data->kind,false,data->sourceFromPumpiner41))return false;if(PumpinerChestNative41::Allocated(owner))LawnNet::NetPlaySourceSound284(owner.app,22,.5f,1.f);return true;
}
bool StoreNativeSourcePumpinerChestAt41(Board*b,int col,int row,Coin*card){if(!PumpinerChestNative41::Host(b)||!b->IsValidGridCell(col,row))return false;std::vector<NativePlant41Key>cell;
 if(!CaptureNativeSourcePlantGridCellOrder41(b,col,row,cell))return false;World world(b);for(const auto&ref:cell){auto*p=ResolveNativeAttributePlant41(ref);if(PumpinerChestNative41::Owned(p)&&SaveNativeSourcePumpinerChestCard41(p,card))return true;if(!world.Same())return true;}return false;
}
void StepNativeSourcePumpinerChestWaits41(Board*b){if(!PumpinerChestNative41::Host(b)||b->mPaused||b->mApp->mGameScene!=SCENE_PLAYING)return;World world(b);std::vector<NativePlant41Key>all;if(!CaptureNativeSourcePlantListOrder41(b,all,false))return;
 for(const auto&key:all){if(key.kind!=5002)continue;if(!world.Same())return;auto*p=ResolveNativeAttributePlant41(key);if(!p)continue;auto&s=GetNativePlantData(p)->sourcePumpinerChest41;if(s.collectRemaining<0)continue;s.collectRemaining-=.01f;if(s.collectRemaining>0)continue;s.collectRemaining=1;(void)PumpinerChestNative41::Collect(p);}
}
void NativeSourcePumpinerChestOwnerRemoving41(Plant*p){if(!PumpinerChestNative41::Owned(p))return;auto*c=GetNativeContext(p->mBoard);const auto*d=GetNativePlantData(p);if(c&&c->sourcePumpinerChestOpen41.owner.id==p->mNetId&&c->sourcePumpinerChestOpen41.owner.token==d->instanceToken)PumpinerChestNative41::Close(p->mBoard);}
bool GetNativeSourcePumpinerChestPose41(const Plant*p,SourceAttackTimelinePose41&out){if(!PumpinerChestNative41::Owned(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;if(!SourcePlantGraph41TimelineValid(SourcePumpinerChestGraph41::profile,t,d->batchShotCount,false))return false;out={};out.state="idle";out.seconds=d->animationSpeed>0?float((double(t.loops)*2+t.seconds)/d->animationSpeed):0;out.incomingWeight=1;return true;}
