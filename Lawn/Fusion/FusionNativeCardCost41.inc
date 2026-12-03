// Included by NativeGameplay, which owns authoritative native card identities.
bool NativeSourceCardUI41World(const Board*b)
{
 const auto*c=GetNativeContext(b);
 return b&&b->mApp&&b->mApp->mBoard==b&&c&&!c->adventureTeardown&&IsNativeFusionBoard(b)&&c->epoch==b->mApp->mNativeFusionEpoch&&
  (c->validation||(c->adventure.enabled&&c->sourceCampaign41Enabled&&
    c->sourceCampaign41Key==FusionCampaign41Key{c->adventure.sourceMode41,c->adventure.run.level}));
}
bool InitializeNativeSourceBankCardCost41(Board*b,NativePacketData&data,const NativePacketData*previous)
{
 if(!NativeSourceCardUI41World(b)||!FusionUsesSource41Plant(data.kind)||GetNativeBankPolicy308(b)==FusionBankPolicy::SourceConveyor)return true;
 if(previous&&previous->selectionId==data.selectionId&&previous->kind==data.kind&&previous->isExtra==data.isExtra&&previous->randomOrigin==data.randomOrigin){
  data.price=previous->price;data.rechargeSeconds=previous->rechargeSeconds;data.sourceCardCostFlags41=previous->sourceCardCostFlags41;return true;
 }
 // Start from actual CardUI.Awake data. Native random-card pricing is applied
 // after the source Start writes, not reversed from an already rounded price.
 FusionBankEligibleCard raw;if(!TryMakeFusionEligibleCard(data.kind,data.isExtra,raw))return false;
 data.price=raw.baseCost;data.rechargeSeconds=raw.rechargeSeconds;
 const auto*c=GetNativeContext(b);const auto*d=c->sourceCampaign41Enabled?FindFusionCampaign41(c->sourceCampaign41Key):nullptr;
 const bool night=d?(d->scene==1||d->scene==3||d->scene==40):b->StageIsNight();
 const bool mushroom=SourceCardNightExtra41Kind(data.kind);
 const int32_t surcharge=!night&&mushroom?(data.isExtra?150:75):0;
 bool refundableSnow=false;const bool snow=d&&(d->scene==18||d->scene==20||d->scene==40);
 if(SourceSeedLibrarySnowSurcharge41(data.kind,snow,refundableSnow))data.price=SourceCardCostAdd41(data.price,75);
 if(refundableSnow)data.sourceCardCostFlags41|=SourceCardSnowCost41;
 const int32_t original=data.price;
 const auto result=[&](int level,int value){return GetNativeSourceStarMissionResult41(b,level,uint8_t(value));};
 // The native campaign's new talent profile is empty. Source talent3/11/15/
 // 16/25/26 and Travel multipliers are not fabricated from mission results.
 if(data.kind==1&&result(13,1))data.price=SourceCardCostAdd41(data.price,-5);
 if(data.kind==12&&result(25,2))data.price=0;
 if(data.kind==27&&result(50,2))data.price=0;
 if(data.kind==35&&result(61,2))data.price=0;
 if(data.kind==36&&result(62,1))data.price=SourceCardCostAdd41(data.price,-50);
 if(data.kind==38&&result(65,1))data.price=SourceCardCostAdd41(data.price,-50);
 if(data.kind==20&&result(38,1)){data.price=SourceCardCostAdd41(data.price,-10);data.rechargeSeconds*=.7f;}
 if(data.kind==14&&result(27,2))data.price=SourceCardCostAdd41(data.price,-75);
 if(data.kind==6&&result(13,2))data.rechargeSeconds*=.8f;
 if(data.kind==11&&result(18,2))data.rechargeSeconds*=.9f;
 if(data.kind==15&&result(28,2))data.rechargeSeconds*=.8f;
 if(c->adventure.enabled&&c->adventure.sourceMode41==10)data.price=original<=0?original:(std::max)(0,data.price);
 data.price=SourceCardCostAdd41(data.price,surcharge);
 if(surcharge)data.sourceCardCostFlags41|=SourceCardNightCost41;
 const auto*star=b->mApp->mNetManager?b->mApp->mNetManager->mConfig.GetFusionSourceProfile41(10):nullptr;
 const bool saved16=c->adventure.enabled&&c->adventure.sourceMode41==10?result(16,2):star&&SourceStarMissionResult41(star->sourceStarMissionResults41,16)==2;
 if(saved16){
  if(night)data.rechargeSeconds*=.9f;
  else if(mushroom){data.price=SourceCardCostAdd41(data.price,data.isExtra?-20:-10);data.sourceCardCostFlags41&=~SourceCardNightCost41;}
 }
 data.price=FusionBankPacketCost(data.price,data.randomOrigin);return true;
}
bool ApplyNativeSourceCoffeeCardCosts211_41(Board*b,int col,int row)
{
 if(!NativeSourceCardUI41World(b)||!NativeSourceDamage41WorldSupported(b)||b->mApp->NetIsClient()||!b->IsValidGridCell(col,row))return false;
 std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantGridCellOrder41(b,col,row,plants))return false;
 auto*c=GetNativeContext(b);
 for(const auto&plant:plants){
  if(!ResolveNativeAttributePlant41(plant))continue;
  for(auto&entry:c->packets)if(entry.second.kind==plant.kind&&FusionUsesSource41Plant(entry.second.kind)){
   auto&card=entry.second;SourceCoffeeCardCost211_41(card.price,card.sourceCardCostFlags41,card.isExtra);
  }
 }
 return true;
}
bool ApplyNativeSourceStarCardDiscount49_41(Board*b)
{
 if(!NativeSourceCardUI41World(b)||!NativeSourceDamage41WorldSupported(b)||b->mApp->NetIsClient())return false;
 auto*c=GetNativeContext(b);if(c->sourceCampaign41Key==FusionCampaign41Key{10,22})return true; // Actual first6 cards are NPCs; their prices derive the same saved49.First below.
 unsigned count=0;
 // Source uses active CardSlotManager slots. The native co-op slot mapping is
 // canonical selection order shared by every peer, not the per-viewer layout.
 // Native per-viewer SeedBank sorting must not decide the six recipients.
 for(const auto&selected:c->selection.State().packets){
  if(count++==6)break;
  auto found=std::find_if(c->packets.begin(),c->packets.end(),[&](const auto&entry){return entry.second.selectionId==selected.id;});
  if(found==c->packets.end()||found->second.kind!=selected.kind)return false;
  if(found->second.price>5)found->second.price-=5;
 }
 return true;
}
bool CreditNativeSourceMoney41(Board*b,float value)
{
 if(!NativeSourceCardUI41World(b)||!NativeSourceDamage41WorldSupported(b)||b->mApp->NetIsClient())return false;
 auto*c=GetNativeContext(b);FusionCampaign41Settings settings;
 if(QueryNativeSourceCampaignSettings41(b,settings)&&FusionCampaign41HasTag(settings,FusionCampaign41Field::lessSun))value*=.5f;
 // Actual cvttss2si/unchecked I32 arithmetic, followed by source bounds. The
 // ordinary profile has efficiency1 and is not raw shooting-mode6.
 const int32_t integer=std::isfinite(value)&&double(value)>=-2147483648.&&double(value)<2147483648.?int32_t(value):INT32_MIN;
 c->money=SourceCardCostAdd41(c->money,integer);
 c->sourceMoneyEarnedStatistics41=SourceCardCostAdd41(c->sourceMoneyEarnedStatistics41,integer);
 c->money=(std::max)(0,(std::min)(99999,c->money));return true;
}
