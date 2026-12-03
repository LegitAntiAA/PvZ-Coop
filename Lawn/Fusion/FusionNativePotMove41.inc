// Included in the actual native Defender TU; source cell order and full UID.
namespace {
bool PotMove41World(const Plant*p,bool retiring=false)
{
 const auto*d=GetNativePlantData(p);
 return p&&d&&FusionUsesSource41Plant(d->kind)&&p->mApp&&p->mApp->mBoard==p->mBoard&&
  !p->mApp->NetIsClient()&&!p->mNetGhost&&(retiring||!p->mDead)&&NativeSourcePlantDamage41WorldSupported(p->mBoard);
}
bool PotMove41TypePot(uint16_t k)
{uint32_t tags=0;return Source41Generated::TryGetPlantTags41(k,tags)&&(tags&Source41Generated::Tag41_potPlant);}
bool PotMove41IsLily(uint16_t k){return k==12||k==1473;}
bool PotMove41Cell(const NativePlant41Key&owner,int col,int row,std::vector<NativePlant41Key>&out,bool omitOwner=true)
{
 NativePlant41Facts facts;if(!TryReadNativePlant41(owner,facts))return false;
 if(!CaptureNativeSourcePlantGridCellOrder41(owner.board,col,row,out))return false;
 if(omitOwner)std::erase_if(out,[&](const auto&q){return q.fullUid==owner.fullUid&&q.instanceToken==owner.instanceToken;});
 return true;
}
bool PotMove41Eligible(Plant*p)
{
 uint32_t tags=0;const auto*d=GetNativePlantData(p);
 return d&&!PotMove41IsLily(d->kind)&&TryGetNativeSourcePlantTags41(p,tags)&&!(tags&Source41Generated::Tag41_potPlant);
}
int PotMove41Count(const std::vector<NativePlant41Key>&cell)
{
 int n=0;for(const auto&key:cell)if(auto*p=ResolveNativeAttributePlant41(key)){uint32_t tags=0;
  if(TryGetNativeSourcePlantTags41(p,tags)&&(tags&Source41Generated::Tag41_potPlant))++n;}
 return n;
}
bool PotMove41Interval(Plant*p,float value)
{
 auto*d=GetNativePlantData(p);if(!d||!std::isfinite(value)||value<=0)return false;
 if(d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound&&
    !InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;
 d=GetNativePlantData(p);auto next=d->sourceAttack41;
 if(next.policy==SourcePlantAttack41Policy::DamageOnly){
  if(!SourcePotPlainLobber41Kind(d->kind)||next.timeline.ready||!SourceShooterParent41Fresh(next.parent))return false;
  next.policy=SourcePlantAttack41Policy::PlainPlant;
 }
 next.interval=value;auto candidate=*d;candidate.sourceAttack41=next;
 if(!NativePlantSourceAttack41Valid(candidate))return false;d->sourceAttack41=std::move(next);return true;
}
bool PotMove41Lobber(Plant*p,const std::vector<NativePlant41Key>&cell)
{
 auto*d=GetNativePlantData(p);const auto kind=d->kind;float original=0,enhanced=0;
 if(SourceCabbagePot41Values(kind,original,enhanced)){
  bool cabbage=false;for(const auto&key:cell)if(key.kind==1112&&ResolveNativeAttributePlant41(key)){cabbage=true;break;}
  if(!PotMove41Interval(p,cabbage?enhanced:original))return false;
 }
 d=GetNativePlantData(p);
 if(SourceCornPot41Kind(kind)){
  // Actual8A7F30 returns after the first non-null source list member. A later
  // CornPot is not a substitute for that first member (e.g. Pumpkin then Pot).
  d->sourceButterP41=4;
  for(const auto&key:cell)if(ResolveNativeAttributePlant41(key)){d->sourceButterP41=key.kind==1114||key.kind==978?2:4;break;}
 }
 if(SourceMelonPot41Kind(kind)){
  d->sourceMelonSputter41=false;
  for(const auto&key:cell)if(key.kind==1125&&ResolveNativeAttributePlant41(key)){d->sourceMelonSputter41=true;break;}
 }
 return true;
}
bool PotMove41ResetCabbage(const NativePlant41Key&owner,Plant*q)
{
 // Actual type checks are PeaCabbage OR ThreeCabbage, not the Cabbage base.
 if(owner.kind!=1112||(GetNativePlantData(q)->kind!=1439&&GetNativePlantData(q)->kind!=1499))return true;
 const auto*def=FusionFindPlant(GetNativePlantData(q)->kind);return def&&def->hasStats&&PotMove41Interval(q,def->attackIntervalSeconds);
}
bool PotMove41Shift(const NativePlant41Key&owner,const std::vector<NativePlant41Key>&cell,float offset,bool reset)
{
 for(const auto&key:cell){NativePlant41Facts facts;if(!TryReadNativePlant41(owner,facts))return true;
  auto*q=ResolveNativeAttributePlant41(key);if(!q||!PotMove41Eligible(q))continue;
  auto*d=GetNativePlantData(q);const float y=d->sourcePotRootLift41+offset;if(!std::isfinite(y))return false;d->sourcePotRootLift41=y;
  if(reset&&!PotMove41ResetCabbage(owner,q))return false;
 }
 return true;
}
bool PotMove41Unique(const NativePlant41Key&owner,const std::vector<NativePlant41Key>&cell)
{
 for(const auto&key:cell){NativePlant41Facts facts;if(!TryReadNativePlant41(owner,facts))return true;
  auto*q=ResolveNativeAttributePlant41(key);if(!q)continue;auto*d=GetNativePlantData(q);
  if(owner.kind==1114)d->sourceButterP41=2;
  else if(owner.kind==1125)d->sourceMelonSputter41=key.kind!=1499; // Actual PeaCabbage type check.
  else if(owner.kind==1112){float interval=0;if(SourcePotUniqueCabbage41Interval(key.kind,interval)&&!PotMove41Interval(q,interval))return false;}
 }
 return true;
}
bool PotMove41BornBase(uint16_t k){return k==1195||SourcePotMovedBase41Kind(k);}
bool PotMove41DeathBase(uint16_t k){return k!=936&&k!=978&&(k==226||k==1195||SourcePotMovedBase41Kind(k));}
}
float GetNativeSourceLobberInterval41(Plant*p,float original)
{
 const auto*d=GetNativePlantData(p);if(!d||!FusionUsesSource41Plant(d->kind)||!SourceCabbagePot41Kind(d->kind))return original;
 // Before source OnCreate the real SetPlant countdown still uses raw stats.
 return d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound||d->sourceAttack41.policy==SourcePlantAttack41Policy::DamageOnly?
  original:d->sourceAttack41.interval;
}
int GetNativeSourceCornDenominator41(const Plant*p,int original)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceCornPot41Kind(d->kind)?d->sourceButterP41:original;}
bool GetNativeSourceMelonSputter41(const Plant*p,bool original)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)?d->sourceMelonSputter41:original;}
bool InitializeNativeSourcePotEffects41(Plant*p)
{
 if(!PotMove41World(p))return false;NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;
 std::vector<NativePlant41Key>cell;if(!PotMove41Cell(owner,p->mPlantCol,p->mRow,cell))return false;
 const bool lift=!PotMove41TypePot(owner.kind)&&owner.kind!=251&&owner.kind!=255&&PotMove41Count(cell)>0;
 GetNativePlantData(p)->sourcePotRootLift41=lift?.1f:0.f;
 // OnCreate sees the just-inserted owner in the cell's actual insertion order.
 std::vector<NativePlant41Key>withOwner;if(!PotMove41Cell(owner,p->mPlantCol,p->mRow,withOwner,false)||!PotMove41Lobber(p,withOwner))return false;
 if(PotMove41BornBase(owner.kind))return PotMove41Shift(owner,cell,.1f,false)&&PotMove41Unique(owner,withOwner);
 return true;
}
bool ApplyNativeSourcePotEffectsMoved41(Plant*p,int oldCol,int oldRow)
{
 if(!PotMove41World(p))return false;NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;
 std::vector<NativePlant41Key>oldCell,newCell;
 if(!PotMove41Cell(owner,oldCol,oldRow,oldCell)||!PotMove41Cell(owner,p->mPlantCol,p->mRow,newCell))return false;
 if(!PotMove41Lobber(p,newCell))return false;
 if(SourcePotMovedBase41Kind(owner.kind)){
  if(!PotMove41Count(oldCell)&&!PotMove41Shift(owner,oldCell,-.1f,true))return false;
  if(!PotMove41Count(newCell)&&!PotMove41Shift(owner,newCell,.1f,false))return false;
  if(!PotMove41Unique(owner,newCell))return false;
 }
 // SetPlant computed this destination point before OnMove, then assigned it
 // after the callback; a moved body's former pot displacement is overwritten.
 GetNativePlantData(p)->sourcePotRootLift41=!PotMove41TypePot(owner.kind)&&owner.kind!=251&&owner.kind!=255&&PotMove41Count(newCell)>0?.1f:0.f;
 return true;
}
void ApplyNativeSourcePotEffectsRemoving41(Plant*p)
{
 if(!PotMove41World(p,true))return;NativePlant41Key owner;if(!TryBindNativePlant41(p,owner)||!PotMove41DeathBase(owner.kind))return;
 std::vector<NativePlant41Key>cell;if(PotMove41Cell(owner,p->mPlantCol,p->mRow,cell))(void)PotMove41Shift(owner,cell,-.1f,true);
}
