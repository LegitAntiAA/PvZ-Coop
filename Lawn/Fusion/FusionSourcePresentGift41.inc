// Present56B3E0/56BDA0/56CB60 and LuckyBlover54F230/54F320.
// Every selected kind remains the real source kind. Availability never changes
// a pool, removes an RNG outcome, or turns a missing receiver into source null.
namespace PresentGiftNative41 {
bool lucky=false; // Actual process-static LuckyBlover.lucky, not a Board clock.
struct World {
 LawnApp* app=nullptr;Board* board=nullptr;uint64_t serial=0;uint32_t epoch=0;
 explicit World(Board*b):app(b?b->mApp:nullptr),board(b),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)?GetNativeContext(b)->epoch:0){}
 bool Same()const{if(!app||app->mBoard!=board||!serial||GetNativeContextLifetimeSerial41(board)!=serial)return false;const auto*c=GetNativeContext(board);return c&&c->epoch==epoch&&!c->adventureTeardown;}
};
bool Host(Board*b){return b&&b->mApp&&b->mApp->mBoard==b&&!b->mApp->NetIsClient()&&GetNativeContext(b)&&NativeSourceDamage41WorldSupported(b);}
bool Water(uint16_t kind){const auto*p=FindSourceSetPlantProfile41(kind);return p&&(p->categories&((1u<<7)|(1u<<8)|(1u<<9)));}
bool BareWater(Board*b,int col,int row){if(!b->IsPoolSquare(col,row))return false;std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(b,col,row,cell))return false;for(const auto&key:cell)if(ResolveNativeAttributePlant41(key))if(const auto*p=FindSourceSetPlantProfile41(key.kind);p&&p->layer==1)return false;return true;}
bool Eligible(const Plant*p){const auto*d=GetNativePlantData(p);uint32_t tags=0;if(!p||!d||!TryGetNativeSourcePlantTags41(p,tags))return false;using namespace Source41Generated;return !(tags&(Tag41_flyingPlant|Tag41_pumpkinPlant|Tag41_potPlant))&&d->kind!=12&&d->kind!=366&&d->kind!=950&&d->kind!=1473;}
void Lucky(Board*b,bool value){lucky=value;if(auto*c=GetNativeContext(b))c->sourceLuckyBlover22941=value;}
bool RandomPools(Board*b,int col,int row,std::vector<uint16_t>&all,std::vector<uint16_t>&terrain){
 all.assign(std::begin(sourceGiftBasicPlants41),std::end(sourceGiftBasicPlants41));terrain.clear();const bool water=BareWater(b,col,row);
 for(auto kind:all)if(Water(kind)==water)terrain.push_back(kind);
 const auto*c=GetNativeContext(b);if(c&&c->sourceCampaign41Enabled&&c->sourceCampaign41Key.mode==10){
  // AdvantureConfig816FB0: registered strategy.GetRandomPlantTypes. The sole
  // override is DaySub4(level10). Base831370 retains Basic and CheckPlantUnlock;
  // the accepted native co-op unlock-all profile supplies the latter predicate.
  all.clear();if(c->sourceCampaign41Key.level==10)all={0,1,2,4,3,5};
  else for(auto kind:sourcePresentAllPlants41)if(SourcePresentBasic41(kind))all.push_back(kind);
  if(all.empty())all.push_back(0);terrain=all;
 }
 return !all.empty()&&!terrain.empty();
}
bool CardReady(Board*b,const std::vector<uint16_t>&pool){if(pool.empty())return false;for(auto kind:pool)if(!FusionUsesSource41Plant(kind)||!CanCreateNativeDroppedCard269(b,kind,0))return false;return true;}
bool LuckyPool(Board*b,std::vector<uint16_t>&pool){pool.clear();for(auto kind:sourcePresentAllPlants41)if(SourcePresentSuper41(kind))pool.push_back(kind);return !pool.empty();}
bool Ready(Board*b,int col,int row,bool super,const SourcePresent256Fields41&fields,const Plant*opening=nullptr){
 if(!Host(b)||!b->IsValidGridCell(col,row)||!EnsureNativeSourceEffect269(b,11)||!CanCreateNativeDroppedCard269(b,256,0))return false;
 std::vector<uint16_t>all,terrain;std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(b,col,row,cell))return false;
 bool eligible=false;for(auto key:cell)if(auto*p=ResolveNativeAttributePlant41(key);p&&p!=opening)eligible|=Eligible(p);
 if(!super&&!eligible&&GetNativeSourceLuckyBlover229_41(b)){LuckyPool(b,all);return CardReady(b,all);}
 if(super){
  for(auto kind:sourcePresentAllPlants41){const auto*def=FusionFindPlant(kind);if(SourcePresentLim41(kind)||Water(kind)||(fields.ulti&&!SourceIsUltiPlant41(kind))||(!fields.ulti&&fields.minCost>0&&(!def||def->sunCost<fields.minCost)))continue;all.push_back(kind);}
  if(all.empty())all.push_back(0);if(BareWater(b,col,row)&&ProbeNativeSourceSetPlant41(b,col,row,12)==NativeSourceExistingPlacement41Result::Unavailable)return false;
  // The actual final isFreeSet differs from the two preceding Puff attempts.
  for(auto kind:all)if(!CanCreateNativeSourceFreeSet41(b,kind))return false;
 }else if(!RandomPools(b,col,row,all,terrain))return false;
 if(!super){for(auto kind:all)if(ProbeNativeSourceSetPlant41(b,col,row,kind)==NativeSourceExistingPlacement41Result::Unavailable)return false;}
 return true;
}
NativeSourcePresent41Result Set(Board*b,int col,int row,uint16_t kind,bool free,Plant*&result){
 const auto r=TryCreateNativeSourceSetPlant41(b,col,row,kind,result,free);
 if(r==NativeSourceExistingPlacement41Result::Unavailable)return NativeSourcePresent41Result::Unavailable;
 return result?NativeSourcePresent41Result::Plant:NativeSourcePresent41Result::SourceNull;
}
NativeSourcePresent41Result Drop(Board*b,uint16_t kind,float x,float y,Plant*&result){result=nullptr;return CreateNativeDroppedCard269(b,kind,0,x,y)?NativeSourcePresent41Result::SourceNull:NativeSourcePresent41Result::Unavailable;}
uint16_t Pick(const std::vector<uint16_t>&pool){return pool[size_t(RandRangeInt(0,int(pool.size())-1))];}
NativeSourcePresent41Result Random(Board*b,int col,int row,float x,float y,Plant*&result){
 PresentGiftNative41::World world(b);std::vector<uint16_t>all,terrain;if(!RandomPools(b,col,row,all,terrain))return NativeSourcePresent41Result::Unavailable;
 uint16_t selected=Pick(all); // This first draw occurs even when it is replaced.
 bool found=false;std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(b,col,row,cell))return NativeSourcePresent41Result::Unavailable;
 for(auto key:cell){auto*p=ResolveNativeAttributePlant41(key);if(!p||!Eligible(p))continue;found=true;
  while(!all.empty()){const int index=RandRangeInt(0,int(all.size())-1);selected=all[size_t(index)];if(FindSourceSetPlantRecipe41(key.kind,selected))break;all.erase(all.begin()+index);}
 }
 if(!found){if(GetNativeSourceLuckyBlover229_41(b)){Lucky(b,false);std::vector<uint16_t>pool;LuckyPool(b,pool);if(pool.empty())return NativeSourcePresent41Result::Unavailable;return Drop(b,Pick(pool),x,y,result);}selected=Pick(terrain);}
 if(selected==6){for(int i=0;i<2;++i){Plant*unused=nullptr;if(Set(b,col,row,selected,false,unused)==NativeSourcePresent41Result::Unavailable)return NativeSourcePresent41Result::Unavailable;if(!world.Same())return NativeSourcePresent41Result::SourceNull;}}
 const auto r=Set(b,col,row,selected,false,result);if(!world.Same()){result=nullptr;return NativeSourcePresent41Result::SourceNull;}if(r==NativeSourcePresent41Result::Unavailable)return r;
 return result?r:Drop(b,256,x,y,result);
}
NativeSourcePresent41Result Super(Board*b,int col,int row,float x,float y,const SourcePresent256Fields41&fields,bool free,Plant*&result){
 PresentGiftNative41::World world(b);std::vector<uint16_t>pool;
 for(auto kind:sourcePresentAllPlants41){const auto*def=FusionFindPlant(kind);if(SourcePresentLim41(kind)||Water(kind)||(fields.ulti&&!SourceIsUltiPlant41(kind))||(!fields.ulti&&fields.minCost>0&&(!def||def->sunCost<fields.minCost)))continue;pool.push_back(kind);}
 if(pool.empty())pool.push_back(0);const auto selected=Pick(pool);
 if(BareWater(b,col,row)){Plant*lily=nullptr;if(Set(b,col,row,12,false,lily)==NativeSourcePresent41Result::Unavailable)return NativeSourcePresent41Result::Unavailable;if(!world.Same())return NativeSourcePresent41Result::SourceNull;}
 if(const auto*profile=FindSourceSetPlantProfile41(selected);profile&&(profile->categories&(1u<<14)))for(int i=0;i<2;++i){Plant*unused=nullptr;if(Set(b,col,row,selected,false,unused)==NativeSourcePresent41Result::Unavailable)return NativeSourcePresent41Result::Unavailable;if(!world.Same())return NativeSourcePresent41Result::SourceNull;}
 const auto r=Set(b,col,row,selected,free,result);if(!world.Same()){result=nullptr;return NativeSourcePresent41Result::SourceNull;}if(r==NativeSourcePresent41Result::Unavailable)return r;return result?r:Drop(b,256,x,y,result);
}
bool Event(Plant*p,FusionSourceGraph313Event e,int32_t){
 if(GetNativePlantData(p)->kind==256&&e==FusionSourceGraph313Event::PlantGiftOpen41){Plant*result=nullptr;return OpenNativeSourcePresent256_41(p,result)!=NativeSourcePresent41Result::Unavailable;}
 if(GetNativePlantData(p)->kind!=229||e!=FusionSourceGraph313Event::PlantAnimBlow41)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;PresentGiftNative41::World world(key.board);LawnNet::NetPlaySourceSound284(key.app,87,.5f,1.f);if(!world.Same())return true;p=ResolveNativeAttributePlant41(key);if(!p)return true;
 Lucky(key.board,true);GetNativePlantData(p)->sourceLuckyDelay22941=2;
 // InGameText is a cosmetic UI adapter. The actual flag/Invoke/SFX are above.
 return true;
}
}
bool IsNativeSourcePresentGift41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&SourcePresentGift41Kind(d->kind)&&FusionUsesSource41Plant(d->kind);}
bool GetNativeSourceLuckyBlover229_41(Board*b){if(!b||!b->mApp||!GetNativeContext(b))return false;if(b->mApp->NetIsClient())return GetNativeContext(b)->sourceLuckyBlover22941;GetNativeContext(b)->sourceLuckyBlover22941=PresentGiftNative41::lucky;return PresentGiftNative41::lucky;}
bool GetNativeSourcePresentPlantTypes41(Board*b,std::vector<uint16_t>&out){if(!PresentGiftNative41::Host(b))return false;out.assign(std::begin(sourcePresentAllPlants41),std::end(sourcePresentAllPlants41));return true;} // GameAPP.cctor720380 initializes bannedInPVPScaryPot empty; PvP writers are not ordinary profiles.
bool CaptureNativeSourceAllPlantTypes41(Board*b,std::vector<uint16_t>&out){return GetNativeSourcePresentPlantTypes41(b,out);}
bool CaptureNativeSourceRandomPlantPool41(Board*b,std::vector<uint16_t>&out){
 if(!PresentGiftNative41::Host(b))return false;std::vector<uint16_t>pool;
 for(auto kind:sourcePresentAllPlants41){const Source41Generated::PlantTags41*tags=nullptr;for(const auto&entry:Source41Generated::plantTags41)if(entry.kind==kind){tags=&entry;break;}if(!tags)return false;using namespace Source41Generated;
  if((tags->categoryMask&(Tag41_waterPlant|Tag41_flyingPlant|Tag41_potPlant|Tag41_pumpkinPlant))||(kind>=350&&kind<500))continue;
  switch(kind){case 219:case 227:case 233:case 244:case 245:case 246:case 247:case 250:case 256:case 1169:continue;default:break;}pool.push_back(kind);
 }out=std::move(pool);return true;
}
bool GetNativeSourcePresentPlants41(const Plant*p,std::vector<uint16_t>&out){
 if(!IsNativeSourcePresentGift41(p)||GetNativePlantData(p)->kind!=256||!PresentGiftNative41::Host(p->mBoard))return false;out.clear();const auto f=GetNativePlantData(p)->sourcePresent25641;
 for(auto kind:sourcePresentAllPlants41){const auto*def=FusionFindPlant(kind);if(SourcePresentLim41(kind)||PresentGiftNative41::Water(kind)||(f.ulti&&!SourceIsUltiPlant41(kind))||(!f.ulti&&f.minCost>0&&(!def||def->sunCost<f.minCost)))continue;out.push_back(kind);}if(out.empty())out.push_back(0);return true;
}
bool SetNativeSourcePresent256Fields41(Plant*p,bool buff,int32_t minCost,bool ulti){if(!IsNativeSourcePresentGift41(p)||GetNativePlantData(p)->kind!=256||!PresentGiftNative41::Host(p->mBoard))return false;GetNativePlantData(p)->sourcePresent25641={buff,minCost,ulti};return true;}
NativeSourcePresent41Result OpenNativeSourcePresent256_41(Plant*p,Plant*&result){
 using namespace PresentGiftNative41;result=nullptr;if(!IsNativeSourcePresentGift41(p)||GetNativePlantData(p)->kind!=256||!Host(p->mBoard))return NativeSourcePresent41Result::Unavailable;
 NativePlant41Key key;float x=0,y=0;if(!TryBindNativePlant41(p,key)||!GetNativeSourcePlantNodePoint(p,"",x,y))return NativeSourcePresent41Result::Unavailable;const int col=p->mPlantCol,row=p->mRow;
 if(!Ready(key.board,col,row,false,GetNativePlantData(p)->sourcePresent25641,p))return NativeSourcePresent41Result::Unavailable;
 PresentGiftNative41::World world(key.board);if(!SpawnNativeSourceEffect269(key.board,11,x,y-.5f*float(GetNativeFusionPixelsY(key.board)),p->mRenderOrder,true))return NativeSourcePresent41Result::Unavailable;
 if(!world.Same())return NativeSourcePresent41Result::SourceNull;p=ResolveNativeAttributePlant41(key);if(!p)return NativeSourcePresent41Result::SourceNull;p->Die(0);
 if(!world.Same())return NativeSourcePresent41Result::SourceNull;
 // Synchronous source continuation survives its own Die. Cell/root operands
 // were captured from that exact generation; no new occupant of its UID is read.
 // Current ordinary native Adventure/Star/Snow profiles have no Eve-start
 // writer. The distinct real Super entry remains callable below, without
 // inventing a Travel/Happy/PvP board flag or treating it as normal Random.
 return Random(key.board,col,row,x,y,result);
}
NativeSourcePresent41Result SuperRandomNativeSourcePresent256_41(Plant*p,bool free,Plant*&result){
 using namespace PresentGiftNative41;result=nullptr;if(!IsNativeSourcePresentGift41(p)||GetNativePlantData(p)->kind!=256||!Host(p->mBoard))return NativeSourcePresent41Result::Unavailable;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return NativeSourcePresent41Result::Unavailable;
 const auto fields=GetNativePlantData(p)->sourcePresent25641;const int col=p->mPlantCol,row=p->mRow;if(!Ready(p->mBoard,col,row,true,fields))return NativeSourcePresent41Result::Unavailable;return Super(p->mBoard,col,row,x,y,fields,free,result);
}
bool CanOpenNativeSourcePresent256At41(Board*b,int col,int row,const Plant*retiring)
{return PresentGiftNative41::Ready(b,col,row,false,{},retiring);}
bool InitializeNativeSourcePresentGift41(Plant*p){
 using namespace PresentGiftNative41;if(!IsNativeSourcePresentGift41(p)||!Host(p->mBoard))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;d=GetNativePlantData(p);d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);
 d->sourceAttribute41={};d->sourceAttributeCount41=0;d->sourcePresentStartPending41=true;d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool StartNativeSourcePresentGift41(Plant*p){
 using namespace PresentGiftNative41;if(!IsNativeSourcePresentGift41(p)||!Host(p->mBoard))return true;auto*d=GetNativePlantData(p);if(!d->sourcePresentStartPending41)return true;
 if(p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return false;d->sourcePresentStartPending41=false;
 if(d->kind==256){if(!d->sourcePresent25641.buff){d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterShoot;d->batchShotCount=0;}}
 else d->sourceAttack41.timeline.shootQueued=true;return true;
}
bool UpdateNativeSourcePresentGift41(Plant*p){
 using namespace PresentGiftNative41;if(!IsNativeSourcePresentGift41(p))return false;if(!Host(p->mBoard)||p->mNetGhost||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);if(d->kind==229&&d->sourceLuckyDelay22941>0){d->sourceLuckyDelay22941=(std::max)(0.f,d->sourceLuckyDelay22941-.01f);if(d->sourceLuckyDelay22941==0){p->Die(0);return true;}}
 if(NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;
 if(d->kind==256&&d->sourceAttack41.timeline.phase==SourceAttackPhase41::ShooterShoot){
  const auto&t=d->sourceAttack41.timeline;FusionSourceGraph313Parameters input;const auto&profile=SourcePresentGiftGraph41::presentProfile;
  if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return true;const auto&s=profile.graph->states[1];const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));
  // An unavailable capability must not consume the real graph marker. No RNG,
  // source death, fallback card, or repeated hidden reward has run on this path.
  if(t.seconds<=1.25f&&t.seconds+.01f*rate>=1.25f&&!Ready(p->mBoard,p->mPlantCol,p->mRow,false,d->sourcePresent25641,p))return true;
 }
 d->idleSeconds+=.01f*d->animationSpeed;
 (void)AdvanceNativeSourcePlantGraph41(key,SourcePresentGiftGraph41::Profile(key.kind),.01f,false,Event);return true;
}
bool GetNativeSourcePresentGiftPose41(const Plant*p,SourceAttackTimelinePose41&out){
 const auto*d=GetNativePlantData(p);if(!IsNativeSourcePresentGift41(p)||!d->sourceAttack41.timeline.ready)return false;const auto&profile=SourcePresentGiftGraph41::Profile(d->kind);const auto&t=d->sourceAttack41.timeline;
 FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&clock){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));clock=rate>0?float((double(loops)*s.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
