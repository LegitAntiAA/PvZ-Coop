// Source SetPlant(targetPlant=existing). The instance and its source clocks
// survive a direct move; no card, glove lease, fresh OnCreate or HP gate.
namespace {
bool SourceExistingWorldSame41(const NativePlant41Key&key)
{
 if(!key.app||key.app->mBoard!=key.board||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial)return false;
 const auto*c=GetNativeContext(key.board);return c&&c->epoch==key.epoch;
}
Plant* SourceExistingResolve41(const NativePlant41Key&key)
{auto*p=ResolveNativeAttributePlant41(key);return p&&CurrentSourceExistingPlant41(key.board,p)?p:nullptr;}
SourceSetResult41 SourceExistingCover41(const Plant*p,NativePlant41Key&cover)
{
 cover={};const auto*d=GetNativePlantData(p);uint32_t tags=0;
 if(!d||!TryGetNativeSourcePlantTags41(p,tags))return SourceSetResult41::Unavailable;
 if(d->kind==1169||!(tags&Source41Generated::Tag41_doubleBoxPlant))return SourceSetResult41::Ready;
 // Plant.get_Pumpkin4D6D10: first mutable pumpkin-tag member of this cell,
 // otherwise first actual1169 to the left, and only when old column>=2.
 SourceSetCell41 cell;if(!SourceSetCellRead41(p->mBoard,p->mPlantCol,p->mRow,cell))return SourceSetResult41::Unavailable;
 for(const auto&key:cell.plants)if(auto*q=ResolveNativeAttributePlant41(key)){
  if(!TryGetNativeSourcePlantTags41(q,tags))return SourceSetResult41::Unavailable;
  if(tags&Source41Generated::Tag41_pumpkinPlant){if(key.kind==1169)cover=key;return SourceSetResult41::Ready;}
 }
 if(p->mPlantCol>=2){
  if(!SourceSetCellRead41(p->mBoard,p->mPlantCol-1,p->mRow,cell))return SourceSetResult41::Unavailable;
  for(const auto&key:cell.plants)if(key.kind==1169&&ResolveNativeAttributePlant41(key)){cover=key;break;}
 }
 return SourceSetResult41::Ready;
}
SourceSetResult41 SourceExistingDirect41(const NativePlant41Key&key,int col,int row,bool withEffect,Plant*&result)
{
 result=nullptr;auto*p=SourceExistingResolve41(key);if(!p)return SourceSetResult41::Unavailable;
 NativePlant41Key cover;const auto probe=SourceExistingCover41(p,cover);if(probe!=SourceSetResult41::Ready)return probe;
 if(cover.fullUid&&!SourceExistingResolve41(cover))return SourceSetResult41::Unavailable;
 const int oldColumn=p->mPlantCol;
 if(withEffect){
  // Recursive1169 uses isFreeSet=true, withEffect=true. Source root planting
  // PS1/32/134 remain the same explicit cosmetic resource tail as fresh birth.
  LawnNet::NetPlaySourceSound284(key.app,key.board->IsPoolSquare(col,row)?24:22,.5f,1.f);
  if(!(p=SourceExistingResolve41(key)))return SourceSetResult41::Placed;
 }
 const bool moved=key.board->MoveSourcePlant41(p,col,row);
 if(!SourceExistingWorldSame41(key))return SourceSetResult41::Placed;
 p=SourceExistingResolve41(key);if(!p)return SourceSetResult41::Placed;
 if(!moved)return SourceSetResult41::Unavailable;
 // This reset belongs to the actual SetPlant cell/root projection, not the
 // cosmetic Gravebuster.OnMove mask callback. Its elapsed clock is retained.
 ResetNativeSourceGraveRoot41(p);
 if(cover.fullUid){Plant* movedCover=nullptr;
  // The actual SAME cover bypasses CheckBox/CheckMix in this recursion.
  const auto placed=SourceExistingDirect41(cover,col,row,true,movedCover);
  if(!SourceExistingWorldSame41(key))return SourceSetResult41::Placed;
  if(placed!=SourceSetResult41::Placed)return placed;
 }
 p=SourceExistingResolve41(key);if(!p)return SourceSetResult41::Placed;
 // Source adds the main target AFTER recursive cover.SetPlant. Restore this
 // exact final cell order even when the cover already occupied this column.
 if(auto*c=GetNativeContext(key.board)){
  std::erase(c->sourceGridPlantOrder41,key.fullUid);c->sourceGridPlantOrder41.push_back(key.fullUid);
 }
 NativeCompanions269PlantMoved(p);
 if(!(p=SourceExistingResolve41(key)))return SourceSetResult41::Placed;
 NativeLaserConnections269PlantMoved(p,oldColumn);
 if(!(p=SourceExistingResolve41(key)))return SourceSetResult41::Placed;
 RebuildNativeEquipmentGraph(key.board);
 result=SourceExistingResolve41(key);return SourceSetResult41::Placed;
}
}
NativeSourceExistingPlacement41Result ProbeNativeSourceExistingPlacement41(const Plant*p,int col,int row)
{
 if(!p||!SourceSetWorld41(p->mBoard)||!CurrentSourceExistingPlant41(p->mBoard,p))return SourceSetResult41::Unavailable;
 if(!p->mBoard->IsValidGridCell(col,row))return SourceSetResult41::Rejected;
 const auto*d=GetNativePlantData(p);const auto check=SourceSetCheckBox41(p->mBoard,col,row,d->kind);
 if(check==SourceSetResult41::Unavailable)return check;
 if(check==SourceSetResult41::Rejected){SourceSetMixPlan41 plan;return SourceSetPlanMix41(p->mBoard,col,row,d->kind,plan);}
 if(!SourceExistingOnMove41Supported(d->kind))return SourceSetResult41::Unavailable;
 NativePlant41Key cover;const auto probe=SourceExistingCover41(p,cover);if(probe!=SourceSetResult41::Ready)return probe;
 return cover.fullUid&&!SourceExistingResolve41(cover)?SourceSetResult41::Unavailable:SourceSetResult41::Ready;
}
NativeSourceExistingPlacement41Result SetNativeSourceExistingPlacement41(Plant*p,int col,int row,Plant*&result)
{
 result=nullptr;const auto probe=ProbeNativeSourceExistingPlacement41(p,col,row);if(probe!=SourceSetResult41::Ready)return probe;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return SourceSetResult41::Unavailable;
 if(SourceSetCheckBox41(key.board,col,row,key.kind)==SourceSetResult41::Rejected){
  const auto placed=SourceSetCommitMix41(key.board,col,row,key.kind,result);
  if(!SourceExistingWorldSame41(key)){result=nullptr;return placed;}
  if(placed!=SourceSetResult41::Placed||!result)return placed;
  NativePlant41Key made;if(!TryBindNativePlant41(result,made)){result=nullptr;return SourceSetResult41::Placed;}
  // Source outer SetPlant consumes its existing target ONLY after a successful
  // real CheckMix result; this is separate from recipient Die2 before birth.
  if(auto*old=ResolveNativeAttributePlant41(key);old&&!old->mDead)old->Die(2);
  result=SourceExistingWorldSame41(key)?ResolveNativeAttributePlant41(made):nullptr;
  return SourceSetResult41::Placed;
 }
 // Actual238 passes withEffect=false at BOTH source SetPlant call sites.
 return SourceExistingDirect41(key,col,row,false,result);
}
