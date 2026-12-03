// Source CreatePlant.CheckMix44F2C0, ordinary non-random native campaign.
namespace {
struct SourceSetMixWorld41 {
 LawnApp*app=nullptr;Board*board=nullptr;uint32_t epoch=0;uint64_t serial=0;
 explicit SourceSetMixWorld41(Board*b):app(b->mApp),board(b),epoch(GetNativeContext(b)->epoch),serial(GetNativeContextLifetimeSerial41(b)){}
 bool Same()const{if(!app||app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial)return false;const auto*c=GetNativeContext(board);return c&&c->epoch==epoch;}
};
struct SourceSetMixOne41 {
 NativePlant41Key parent;uint16_t result=0;bool copiedDamage=false;
 std::vector<NativePlant41Key> materials;
};
struct SourceSetMixPlan41 {std::vector<SourceSetMixOne41> births;};
int SourceSetMixPriority41(uint16_t kind)
{const auto*p=FindSourceSetPlantProfile41(kind);return p?(SourceSetCat41(*p,13)?2:SourceSetCat41(*p,5)?1:0):0;}
int SourceSetMixKindCount41(const SourceSetCell41&cell,uint16_t kind)
{int n=0;for(auto key:cell.plants)if(key.kind==kind&&ResolveNativeAttributePlant41(key))++n;return n;}
SourceSetResult41 SourceSetMixFail41(Board*b,const SourceSetCell41&cell,uint16_t kind)
{
 // The authored native access profile explicitly unlocks all source content.
 // isCheat=false: all NON-unlock source MixFail branches remain in force.
 static_assert(!SourceSetNativeAccess41::isCheat&&SourceSetNativeAccess41::allAdventureLevelsUnlocked&&SourceSetNativeAccess41::enableAllTravelPlant);
 const auto reject=SourceSetResult41::Rejected,ready=SourceSetResult41::Ready;
 const auto*p=FindSourceSetPlantProfile41(kind);if(!p)return SourceSetResult41::Unavailable;
 if(kind==939||kind==977||kind==990){int count=0;std::vector<NativePlant41Key>all;
  if(!CaptureNativeSourcePlantListOrder41(b,all))return SourceSetResult41::Unavailable;
  for(auto key:all)if(key.kind==kind&&ResolveNativeAttributePlant41(key))++count;
  if(count>=(kind==939?2*GetNativeFusionRowCount(b):GetNativeFusionRowCount(b)+2))return reject;
 }
 if(cell.box==1&&SourceSetHard41(*p)&&!SourceSetCat41(*p,13))return reject;
 if(SourceSetCaltrop41(*p)&&!SourceSetCat41(*p,13)&&cell.box==3)return reject;
 if(SourceSetWater41(*p)&&cell.box!=1)return reject;
 if(kind==1067&&(SourceSetLayerCount41(cell,0)||SourceSetLayerCount41(cell,3)))return reject;
 if(p->layer==4&&SourceSetLayerCount41(cell,4))return reject;
 if(kind==942)return !SourceSetMixKindCount41(cell,961)&&SourceSetMixKindCount41(cell,1152)<3?reject:ready;
 if(kind==943)return !SourceSetMixKindCount41(cell,945)&&SourceSetMixKindCount41(cell,1203)<3?reject:ready;
 if(kind==914)return !SourceSetMixKindCount41(cell,1126)&&!SourceSetMixKindCount41(cell,1119)&&SourceSetMixKindCount41(cell,952)<3?reject:ready;
 if(kind==1290)return SourceSetMixKindCount41(cell,6)<3?reject:ready;
 return ready;
}
SourceSetResult41 SourceSetMixMaterials41(Board*b,const SourceSetCell41&cell,uint16_t needed,uint16_t result,std::vector<NativePlant41Key>&out)
{
 if(cell.col+1>=b->GetColumnCount())return SourceSetResult41::Rejected;
 SourceSetCell41 right;if(!SourceSetCellRead41(b,cell.col+1,cell.row,right))return SourceSetResult41::Unavailable;
 const auto*p=FindSourceSetPlantProfile41(result);if(!p)return SourceSetResult41::Unavailable;
 NativePlant41Key a,c;
 if(SourceSetLayerCount41(cell,3)!=SourceSetLayerCount41(right,3)||
  !SourceSetDoubleGrid41(cell,SourceSetWater41(*p),needed,&a)||!SourceSetDoubleGrid41(right,SourceSetWater41(*p),needed,&c)||
  b->GetGraveStoneAt(cell.col+1,cell.row)||b->GetCraterAt(cell.col+1,cell.row)||!a.fullUid||!c.fullUid)return SourceSetResult41::Rejected;
 out={a,c};return SourceSetResult41::Ready;
}
int SourceSetMixSunCount41(uint16_t old,uint16_t result)
{
 // GetPlantData722780 returns PlantDataManager.PlantData: +0x28 is COST,
 // not DataAsset.Layer. Old SeaShroom19 refunds two only for nonzero cost.
 const auto*p=FusionFindPlant(result);return (old==19&&p&&p->sunCost!=0?2:old==27?1:0)+
  (result==1111?4:result==1125?6:result==1442?4:0);
}
bool SourceSetMixSkipsEvent41(uint16_t result)
{constexpr uint16_t skip[]={928,1002,1040,1198,1308,1317,1325,1327,1332,1336,1364,1367};return std::find(std::begin(skip),std::end(skip),result)!=std::end(skip);}
bool SourceSetMixNight41(const Board*b){const auto*c=GetNativeContext(b);const auto*source=c&&c->sourceCampaign41Enabled?FindFusionCampaign41(c->sourceCampaign41Key):nullptr;return b->StageIsNight()||(source&&source->scene==40);}
bool SourceSetMixPostSupported41(uint16_t){return true;} // All formerly held953/955/966 ordinary closures are now genuine.

SourceSetResult41 SourceSetPlanMix41(Board*b,int col,int row,uint16_t used,SourceSetMixPlan41&out)
{
 SourceSetCell41 cell;if(!SourceSetCellRead41(b,col,row,cell))return SourceSetResult41::Unavailable;
 for(auto key:cell.plants)if(key.kind==256&&ResolveNativeAttributePlant41(key))return SourceSetResult41::Rejected;
 auto sorted=cell.plants;
 std::stable_sort(sorted.begin(),sorted.end(),[](const auto&a,const auto&c){return SourceSetMixPriority41(a.kind)<SourceSetMixPriority41(c.kind);});
 SourceSetMixPlan41 plan;std::size_t count=0;int suns=0;
 for(auto key:sorted){
  auto*parent=ResolveNativeAttributePlant41(key);if(!parent)continue;
  const auto*recipe=FindSourceSetPlantRecipe41(key.kind,used);bool copied=false;
  if(!recipe&&(used==42||used==43)&&SourceSetMixKindCount41(cell,used==42?43:42)){
   recipe=FindSourceSetRemix41(key.kind,used);copied=recipe!=nullptr;
  }
  if(!recipe)continue;
  const auto fail=SourceSetMixFail41(b,cell,recipe->result);if(fail==SourceSetResult41::Unavailable)return fail;if(fail==SourceSetResult41::Rejected)continue;
  SourceSetMixOne41 one;one.parent=key;one.result=recipe->result;one.copiedDamage=copied;
  if(used==1120||used==1247){const auto material=SourceSetMixMaterials41(b,cell,key.kind,one.result,one.materials);
   if(material!=SourceSetResult41::Ready)return material;}
  else one.materials.push_back(key);
  // A real selected result stays selected. Missing native body/resources are
  // Unavailable; they never become source null or a replacement recipe.
  if(!CanCreateNativeSourceFreeSet41(b,one.result)||!SourceSetMixPostSupported41(one.result))return SourceSetResult41::Unavailable;
  if(one.result==955&&SourceSetMixNight41(b)&&!CanCreateNativeSourceFreeSet41(b,302))return SourceSetResult41::Unavailable;
  if(one.result==958&&!CanCreateNativeSourceFreeSet41(b,12))return SourceSetResult41::Unavailable;
  if(!SourceSetMixSkipsEvent41(one.result)&&used==40&&(!NativeSpruce41WorldSupported(b)||b->mProjectiles.mMaxSize-b->mProjectiles.mSize<12))return SourceSetResult41::Unavailable;
  count+=one.result==958?2:1;suns+=SourceSetMixSunCount41(key.kind,one.result);plan.births.push_back(std::move(one));
  const auto*p=FindSourceSetPlantProfile41(recipe->result);if(!p||!SourceSetCat41(*p,14))break;
 }
 if(plan.births.empty())return SourceSetResult41::Rejected;
 if(!b->mPlants.mBlock||b->mPlants.mSize>b->mPlants.mMaxSize||count>std::size_t(b->mPlants.mMaxSize-b->mPlants.mSize)||
  (suns&&!FusionProducerCanFitCallback(b->mCoins.mSize,b->mCoins.mMaxSize,suns)))return SourceSetResult41::Unavailable;
 out=std::move(plan);return SourceSetResult41::Ready;
}
void SourceSetPlantSound41(Board*b,int col,int row,uint16_t kind,bool fresh)
{
 if(fresh&&kind==252)LawnNet::NetPlaySourceSound284(b->mApp,uint16_t(RandRangeInt(81,82)),.5f,1.f);
 else if(fresh&&(kind==993||kind==994))(void)RandRangeInt(0,1); // Actual negative sourceSound -104/-103 resource tail.
 LawnNet::NetPlaySourceSound284(b->mApp,b->IsPoolSquare(col,row)?24:22,.5f,1.f);
}
bool SourceSetMixEvent41(Plant*p,uint16_t used)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 const auto*d=GetNativePlantData(p);if(!d||SourceSetMixSkipsEvent41(d->kind))return true;
 if(used!=2&&used!=10&&used!=11&&used!=16&&used!=40)return true;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 y-=.5f*float(GetNativeFusionPixelsY(key.board));const int col=p->mPlantCol,row=p->mRow;
 if(used==2)return ApplyNativeSourceCherry269ExplosionAt(key.board,x,y,row,0,2,1800);
 if(used==10)return ApplyNativeSourceGlobalFreeze41(key.board,x,y,400);
 if(used==11)return ApplyNativeSourceDoom41(key.board,x,y,col,row,true,false,1800,11);
 if(used==16)return ApplyNativeSourceJala41(key.board,row,1800,16);
 // Exact MixEvent40 shares the actual224/101 twelve-ray Source Thorns entry.
 // Both source functions use way5, thirty-degree steps, hostile indices4..8.
 const int order=p->mRenderOrder;SourceSetMixWorld41 world(key.board);
 EmitNativeSourceThornsBurst41(key.board,600,40,row,x,y,p->mNetId,d->instanceToken);if(!world.Same())return true;
 (void)SpawnNativeSourceEffect269(key.board,85,x,y,order,true);
 if(world.Same())LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 return true;
}
bool SourceSetMixAfter41(const SourceSetMixWorld41&world,const NativePlant41Key&born,uint16_t old,uint16_t used,float oldPotatoCountdown)
{
 auto*p=ResolveNativeAttributePlant41(born);if(!p)return true;
 auto*d=GetNativePlantData(p);const uint16_t kind=d->kind;
 NativeSourcePumpkinAfterMix41(p,old);
 if(kind==915&&!NativeSourceUltimateCannon915AfterMix41(p,old))return false;
 if(kind==964&&!NativeSourceUltimateMelon964AfterMix41(p,old))return false;
 if(kind==953&&!NativeSourceUltimateExplodeCannon953AfterMix41(p,old))return false;
 // Original CheckMix removes the remaining multi-Puff ingredients with Die0.
 const uint16_t removeKind=kind==942?1152:kind==943?1203:kind==914?952:kind==977?990:kind==1290?6:kFusionNoPlant;
 if(removeKind!=kFusionNoPlant){SourceSetCell41 cell;if(!SourceSetCellRead41(world.board,p->mPlantCol,p->mRow,cell))return false;
  for(auto key:cell.plants)if(key.kind==removeKind){auto*q=ResolveNativeAttributePlant41(key);if(q)q->Die(0);if(!world.Same())return true;}
 }
 if(!(p=ResolveNativeAttributePlant41(born)))return true;
 for(int i=0,n=SourceSetMixSunCount41(old,kind);i<n;++i){
  if(!EmitNativeSourceSun(p,0,false))return false;
  if(!world.Same()||!(p=ResolveNativeAttributePlant41(born)))return true;
 }
 if(!SourceSetMixEvent41(p,used))return false;
 if(!world.Same()||!(p=ResolveNativeAttributePlant41(born)))return true;
 const auto*profile=FindSourceSetPlantProfile41(kind);
 if(profile&&SourceSetCat41(*profile,12)&&kind!=1015){
  d=GetNativePlantData(p);SourceAttributeClock41 next;
  if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,oldPotatoCountdown==0.f?.5f:oldPotatoCountdown,next))return false;
  d->sourceAttribute41=next;
 }
 return true;
}
SourceSetResult41 SourceSetCommitMix41(Board*b,int col,int row,uint16_t used,Plant*&result)
{
 result=nullptr;SourceSetMixPlan41 plan;const auto probe=SourceSetPlanMix41(b,col,row,used,plan);if(probe!=SourceSetResult41::Ready)return probe;
 SourceSetMixWorld41 world(b);NativePlant41Key last;
 for(const auto&planned:plan.births){auto one=planned;
  if(!world.Same())return SourceSetResult41::Placed;
  auto*parent=ResolveNativeAttributePlant41(one.parent);if(!parent||parent->mDead)continue;
  SourceSetCell41 current;if(!SourceSetCellRead41(b,col,row,current))return SourceSetResult41::Unavailable;
  const auto fail=SourceSetMixFail41(b,current,one.result);if(fail==SourceSetResult41::Unavailable)return fail;if(fail==SourceSetResult41::Rejected)continue;
  if(one.copiedDamage&&!SourceSetMixKindCount41(current,used==42?43:42))continue;
  if(one.result==955){const int roll=BoardRandomInteger(b,0,100);if(roll<2&&SourceSetMixNight41(b))one.result=302;} // CheckMix44F2C0 ISIL760..777.
  std::vector<NativePlant41Key>materials=one.materials;
  if(used==1120||used==1247){const auto material=SourceSetMixMaterials41(b,current,one.parent.kind,one.result,materials);if(material!=SourceSetResult41::Ready)return material;}
  const auto*oldData=GetNativePlantData(parent);uint32_t tags=0;if(!oldData||!TryGetNativeSourcePlantTags41(parent,tags))return SourceSetResult41::Unavailable;
  const bool oldPotato=(tags&(1u<<10))!=0;
  // Source consumes selected recipient(s) BEFORE genuine fresh OnCreate.
  for(auto key:materials){auto*q=ResolveNativeAttributePlant41(key);if(q&&!q->mDead)q->Die(2);if(!world.Same())return SourceSetResult41::Placed;}
  parent=ResolveNativeAttributePlant41(one.parent);oldData=GetNativePlantData(parent);
  const float oldCountdown=oldPotato&&oldData?oldData->sourceAttribute41.remaining:15.f;
  const int oldDamage=oldData?oldData->sourceAttack41.damage:0;
  if(one.result==958){Plant*lily=nullptr;const auto made=TryCreateNativeSourceSetPlant41(b,col,row,12,lily);
   if(!world.Same())return SourceSetResult41::Placed;
   if(made==SourceSetResult41::Unavailable)return made;
  }
  // Ordinary CheckMix ISIL800 writes stack+30=1/isFreeSet and+38=1/effect.
  // This fresh result deliberately does not re-run CheckBox or recipe search.
  SourceSetPlantSound41(b,col,row,one.result,true);if(!world.Same())return SourceSetResult41::Placed;
  auto*p=TryCreateNativeSourceFreeSet41(b,col,row,one.result);if(!world.Same())return SourceSetResult41::Placed;
  if(!p||!TryBindNativePlant41(p,last))return SourceSetResult41::Unavailable;
  auto*d=GetNativePlantData(p);d->firstParent=one.parent.kind;d->secondParent=used; // AFTER actual OnCreate.
  if(one.copiedDamage&&!SetNativeSourceAttackDamage41(p,oldDamage))return SourceSetResult41::Unavailable;
  if(!SourceSetMixAfter41(world,last,one.parent.kind,used,oldCountdown))return SourceSetResult41::Unavailable;
  if(!world.Same())return SourceSetResult41::Placed;
 }
 result=last.fullUid?ResolveNativeAttributePlant41(last):nullptr;return SourceSetResult41::Placed;
}
}
