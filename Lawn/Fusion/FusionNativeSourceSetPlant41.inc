// Real Source4.1 CreatePlant.CheckBox/PlaceManager rules. This TU already owns
// the native birth/placement factories; no ordinary UI rule is weakened.
namespace {
using SourceSetResult41=NativeSourceExistingPlacement41Result;
struct SourceSetCell41 {int col=0,row=0,box=0;std::vector<NativePlant41Key> plants;};
bool SourceSetCat41(const SourceSetPlantProfile41&p,unsigned n){return (p.categories&(1u<<n))!=0;}
bool SourceSetWater41(const SourceSetPlantProfile41&p){return SourceSetCat41(p,7)||SourceSetCat41(p,8)||SourceSetCat41(p,9);}
bool SourceSetCaltrop41(const SourceSetPlantProfile41&p){return SourceSetCat41(p,10)||SourceSetCat41(p,11);}
bool SourceSetHard41(const SourceSetPlantProfile41&p){return p.kind==1190||SourceSetCaltrop41(p)||SourceSetCat41(p,12);}
bool SourceSetWorld41(Board*b)
{
 const auto*c=GetNativeContext(b);
 return b&&b->mApp&&b->mApp->mBoard==b&&Host(b)&&c&&!c->adventureTeardown&&
  (!c->sourceCampaign41Enabled||c->sourceCampaign41Key.mode==0)&&
  !b->mPaused&&b->mApp->mGameScene==SCENE_PLAYING&&c->selection.State().phase==FusionBankPhase::Playing&&
  NativeSourceDamage41WorldSupported(b);
}
bool SourceSetCellRead41(Board*b,int col,int row,SourceSetCell41&out)
{
 if(!SourceSetWorld41(b)||!b->IsValidGridCell(col,row))return false;
 SourceSetCell41 cell;cell.col=col;cell.row=row;const auto tile=b->GetGridSquareTypeAt(col,row);
 // The admitted ordinary native scenes have the authored Grass/Water/Roof
 // surfaces. Dirt/Stone/River/Lava must come from their real scene adapters.
 if(tile==GRIDSQUARE_POOL)cell.box=1;
 else if(tile==GRIDSQUARE_GRASS)cell.box=b->StageHasRoof()?3:0;
 else return false;
 if(!CaptureNativeSourcePlantGridCellOrder41(b,col,row,cell.plants))return false;
 for(const auto&key:cell.plants)if(!FindSourceSetPlantProfile41(key.kind))return false;
 out=std::move(cell);return true;
}
int SourceSetLayerCount41(const SourceSetCell41&cell,uint8_t layer)
{int count=0;for(const auto&key:cell.plants)if(ResolveNativeAttributePlant41(key))if(const auto*p=FindSourceSetPlantProfile41(key.kind);p&&p->layer==layer)++count;return count;}
bool SourceSetDoubleHere41(const SourceSetCell41&cell)
{
 for(const auto&key:cell.plants)if(auto*q=ResolveNativeAttributePlant41(key)){
  const auto*p=FindSourceSetPlantProfile41(key.kind);uint32_t tags=0;
  if(p&&(p->layer==0||p->layer==2)&&TryGetNativeSourcePlantTags41(q,tags)&&(tags&Source41Generated::Tag41_doubleBoxPlant))return true;
 }
 return false;
}
bool SourceSetPumpkinSupport41(const SourceSetCell41&cell)
{
 constexpr uint16_t support[]={12,252,366,950,958,1067,1068,1069,1473};
 for(const auto&key:cell.plants)if(ResolveNativeAttributePlant41(key)){
  const auto*p=FindSourceSetPlantProfile41(key.kind);if(!p||(p->layer!=0&&p->layer!=1))continue;
  if(std::find(std::begin(support),std::end(support),key.kind)!=std::end(support))return true;
 }
 return false;
}
bool SourceSetDoubleGrid41(const SourceSetCell41&cell,bool water,int needed=-1,NativePlant41Key*material=nullptr)
{
 int support=3;
 if(cell.box==0||cell.box==3){if(water)return false;if(cell.box==3&&!SourceSetLayerCount41(cell,3))return false;}
 else if(cell.box==1){support=1;if(bool(SourceSetLayerCount41(cell,1))==water)return false;}
 else if(cell.box==2||cell.box==4)return false;
 else return true;
 for(const auto&key:cell.plants)if(ResolveNativeAttributePlant41(key)){
  const auto*p=FindSourceSetPlantProfile41(key.kind);if(!p)return false;
  if(int(key.kind)==needed){if(material)*material=key;}
  else if(p->layer!=4&&p->layer!=support)return false;
 }
 return true;
}
bool SourceSetGloveExists41(Board*b)
{
 // Source PurplePlantRule reads Mouse.thePlantOnGlove, not targetPlant.
 // Co-op shares the authoritative set of actual held generations.
 const auto*c=GetNativeContext(b);if(!c)return false;
 for(const auto&hold:c->gloveHolds)if(hold.plantId&&hold.instanceToken){
  auto*p=b->mPlants.DataArrayTryToGet(hold.instanceToken);const auto*d=GetNativePlantData(p);
  if(p&&!p->mDead&&p->mNetId==hold.plantId&&d&&d->instanceToken==hold.instanceToken)return true;
 }
 return false;
}
bool SourceSetGridItemsClear41(Board*b,int col,int row,uint16_t kind)
{
 // Actual GridItemRule does not reject Ladder3. Frozen is the existing real
 // Source IceBlock8 adapter; no old numeric grid-item ID is reinterpreted.
 if(b->GetCraterAt(col,row)||b->GetScaryPotAt(col,row)||HasNativeFrozenPlant41(b,col,row))return false;
 return !b->GetGraveStoneAt(col,row)||kind==239||kind==361;
}
SourceSetResult41 SourceSetCheckBox41(Board*b,int col,int row,uint16_t kind)
{
 if(!SourceSetWorld41(b))return SourceSetResult41::Unavailable;
 if(kind==kFusionNoPlant||!b->IsValidGridCell(col,row))return SourceSetResult41::Rejected;
 const auto*p=FindSourceSetPlantProfile41(kind);if(!p)return SourceSetResult41::Unavailable;
 SourceSetCell41 cell;if(!SourceSetCellRead41(b,col,row,cell))return SourceSetResult41::Unavailable;
 const auto reject=SourceSetResult41::Rejected,ready=SourceSetResult41::Ready;
 if(SourceSetHard41(*p)){
  if(cell.box==1)return reject;
  if(SourceSetCat41(*p,19)&&col+1<b->GetColumnCount()){
   SourceSetCell41 right;if(!SourceSetCellRead41(b,col+1,row,right))return SourceSetResult41::Unavailable;
   if(right.box==1)return reject;
  }
 }
 // Actual ordered common rules. PuffLevelRule is RET true in ordinary mode0.
 if(kind!=239&&kind!=361&&b->IsIceAt(col,row))return reject;
 if(p->layer==4)return SourceSetLayerCount41(cell,4)?reject:ready;
 if(cell.box==4||!SourceSetGridItemsClear41(b,col,row,kind))return reject;
 if(col>0){SourceSetCell41 left;if(!SourceSetCellRead41(b,col-1,row,left))return SourceSetResult41::Unavailable;if(SourceSetDoubleHere41(left))return reject;}
 if(kind==1169){
  if(!SourceSetDoubleHere41(cell))return reject;
  for(const auto&key:cell.plants)if(key.kind==1169&&ResolveNativeAttributePlant41(key))return reject;
  return ready;
 }
 if(kind==221)return ready;
 if(p->layer==3)return cell.box==1||cell.box==2||SourceSetLayerCount41(cell,3)?reject:ready;
 if(cell.box==3&&(SourceSetCaltrop41(*p)||SourceSetWater41(*p)||!SourceSetLayerCount41(cell,3)))return reject;
 if(kind==245)return ready;
 if(kind==244){
  constexpr uint16_t compatible[]={14,25,5,19,28,1027,1070,26,990,17}; // Actual MixBomb.cctor dictionary keys.
  for(const auto&key:cell.plants)if(ResolveNativeAttributePlant41(key)&&
   std::find(std::begin(compatible),std::end(compatible),key.kind)!=std::end(compatible))return ready;
  return reject;
 }
 if(kind==256){
  bool empty=true;
  for(const auto&key:cell.plants)if(ResolveNativeAttributePlant41(key)){
   const auto*q=FindSourceSetPlantProfile41(key.kind);if(!q||q->layer!=0)continue;empty=false;
   for(uint16_t base=0;base<=32;++base)if(FindSourceSetPlantRecipe41(key.kind,base))return ready;
  }
  return empty?ready:reject;
 }
 if(SourceSetCat41(*p,29)&&!SourceSetGloveExists41(b))return reject;
 if(SourceSetCat41(*p,19)){
  if(col+1>=b->GetColumnCount())return reject;SourceSetCell41 right;
  if(!SourceSetCellRead41(b,col+1,row,right))return SourceSetResult41::Unavailable;
  if(SourceSetLayerCount41(cell,3)!=SourceSetLayerCount41(right,3)||
   !SourceSetDoubleGrid41(cell,SourceSetWater41(*p))||!SourceSetDoubleGrid41(right,SourceSetWater41(*p)))return reject;
  return b->GetGraveStoneAt(col+1,row)||b->GetCraterAt(col+1,row)?reject:ready; // Actual right-cell checks are grave/pit only.
 }
 if(p->layer==2)return SourceSetLayerCount41(cell,2)||SourceSetDoubleHere41(cell)||
  (cell.box==1&&!SourceSetPumpkinSupport41(cell))?reject:ready;
 if(SourceSetCat41(*p,14)){
  if(cell.box==2||(cell.box==1&&!SourceSetLayerCount41(cell,1)))return reject;
  int count=0;for(const auto&key:cell.plants)if(ResolveNativeAttributePlant41(key)){
   const auto*q=FindSourceSetPlantProfile41(key.kind);if(!q||q->layer!=0)continue;
   if(!SourceSetCat41(*q,14))return reject;++count;
  }
  return count<3?ready:reject;
 }
 if(cell.box==0&&SourceSetWater41(*p))return reject;
 if(cell.box==1&&SourceSetHard41(*p))return reject;
 if(cell.box==2&&!SourceSetCaltrop41(*p)&&!SourceSetCat41(*p,3)&&!SourceSetCat41(*p,4)&&!SourceSetCat41(*p,15)&&!SourceSetCat41(*p,12))return reject;
 if(cell.box==1){
  if(SourceSetWater41(*p)){if(SourceSetLayerCount41(cell,1)||SourceSetLayerCount41(cell,2)||SourceSetLayerCount41(cell,3))return reject;}
  else if(!SourceSetLayerCount41(cell,1))return reject;
 }
 return SourceSetLayerCount41(cell,0)?reject:ready;
}
SourceSetResult41 SourceSetNoMix41(Board*b,int col,int row,uint16_t used)
{
 SourceSetCell41 cell;if(!SourceSetCellRead41(b,col,row,cell))return SourceSetResult41::Unavailable;
 for(const auto&key:cell.plants)if(key.kind==256&&ResolveNativeAttributePlant41(key))return SourceSetResult41::Rejected;
 // Two source tools may inspect a recipient's real split-parent recipe even
 // when no ordinary ordered pair exists. That nonempty branch is not null.
 if((used==42||used==43)&&!cell.plants.empty())return SourceSetResult41::Unavailable;
 for(const auto&key:cell.plants)if(ResolveNativeAttributePlant41(key)&&FindSourceSetPlantRecipe41(key.kind,used))
  return SourceSetResult41::Unavailable; // Real MixFail/consumption/post-mix branch is handled by the next receiver packet.
 return SourceSetResult41::Rejected;
}
}
NativeSourceExistingPlacement41Result ProbeNativeSourceSetPlant41(Board*b,int col,int row,uint16_t kind)
{
 const auto check=SourceSetCheckBox41(b,col,row,kind);
 if(check==SourceSetResult41::Unavailable)return check;
 if(check==SourceSetResult41::Rejected){
  if(!b||!b->IsValidGridCell(col,row)||kind==kFusionNoPlant)return SourceSetResult41::Rejected;
  return SourceSetNoMix41(b,col,row,kind);
 }
 return CanCreateNativeSourceFreeSet41(b,kind)?SourceSetResult41::Ready:SourceSetResult41::Unavailable;
}
NativeSourceExistingPlacement41Result TryCreateNativeSourceSetPlant41(Board*b,int col,int row,uint16_t kind,Plant*&result)
{
 result=nullptr;const auto probe=ProbeNativeSourceSetPlant41(b,col,row,kind);if(probe!=SourceSetResult41::Ready)return probe;
 auto*app=b->mApp;const auto epoch=GetNativeContext(b)->epoch;const auto serial=GetNativeContextLifetimeSerial41(b);
 // Real source SetPlant(default withEffect=true): planting sound precedes
 // the real fresh birth. Particle1/32/134 are explicit cosmetic resource tails.
 if(kind==252)LawnNet::NetPlaySourceSound284(app,uint16_t(RandRangeInt(81,82)),.5f,1.f);
 else if(kind==993||kind==994){(void)RandRangeInt(0,1);} // Actual negative sourceSound -104/-103 draw retained; its resource adapter is cosmetic deferred.
 LawnNet::NetPlaySourceSound284(app,b->IsPoolSquare(col,row)?24:22,.5f,1.f);
 if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return SourceSetResult41::Placed;
 result=TryCreateNativeSourceFreeSet41(b,col,row,kind);
 if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch){result=nullptr;return SourceSetResult41::Placed;}
 return result?SourceSetResult41::Placed:SourceSetResult41::Unavailable;
}
