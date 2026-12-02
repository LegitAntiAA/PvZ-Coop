// Included in the existing Reactive unit; source world/factories stay shared.
namespace {
struct PortalDoomCall41 {World world;};
bool PortalDoomReady41(Zombie*z,void*opaque)
{
 auto&w=static_cast<PortalDoomCall41*>(opaque)->world;if(!w.Same()||!z)return false;
 const auto*s=ReadNativeSourcePortalEffect41(z);
 return s&&s->present?SourcePortalEffect41Valid(*s)&&std::isfinite(s->elapsed+108.f):CanSetNativeSourcePortaled41(z,4.f);
}
void PortalDoomAfter41(Zombie*z,void*opaque)
{
 auto&w=static_cast<PortalDoomCall41*>(opaque)->world;if(!w.Same()||!z||z->mDead)return;
 // Source existing Effect5 modifies BaseEffect.totalDuration(+1C), not its
 // remaining duration. New effects enter the actual virtual SetPortaled(4).
 auto*s=EditNativeSourcePortalEffect41(z);
 if(s&&s->present){s->elapsed+=108.f;return;}(void)SetNativeSourcePortaled41(z,4.f);
}
void InstantDoomPoint41(Board*b,int col,int row,float&x,float&y)
{x=float(b->GetCellCenterX(col,row)-.3*kFusionBasePixelsX);y=float(b->GetPosYBasedOnRow(x,row)+50-.2*GetNativeFusionPixelsY(b));}
struct DoomJalaPlant41 {NativePlant41Key key;uint16_t kind;float x,y;};
bool CaptureDoomJalaColumn41(Board*b,int col,int row,std::vector<DoomJalaPlant41>&out)
{
 Plant*p=nullptr;while(b->IteratePlants(p)){
  if(p->mDead||!p->mIsOnBoard||p->mPlantCol!=col||p->mRow!=row)continue;
  NativePlant41Key key;float x=0,y=0;const auto*d=GetNativePlantData(p);
  if(!d||!TryBindNativePlant41(p,key)||!GetNativeSourcePlantNodePoint(p,"",x,y)||!CanCreateNativeDroppedCard269(b,d->kind,0))return false;
  out.push_back({key,d->kind,x,y});
 }return true;
}
bool ApplySourceInstantBomb41(Plant*p,const NativePlant41Key&key,int raw)
{
 auto*b=key.board;World world(b);const int row=p->mRow,col=p->mPlantCol;float x=0,y=0;InstantDoomPoint41(b,col,row,x,y);
 if(key.kind==959){
  NativeSourceNuclearSquash41Birth birth;if(!CaptureNativeSourceNuclearCherry41(p,key,raw,birth))return false;
  p->Die(0);if(!world.Same())return true;return EmitNativeSourceNuclear41(key,birth);
 }
 if(key.kind==1214){
  PortalDoomCall41 call{World(b)};const NativeSourceBlastAfter41 after{PortalDoomReady41,PortalDoomAfter41,&call};
  if(!CanApplyNativeSourceDoom41(b,x,y,col,row,true,false,raw,key.kind,&after))return false;
  p->Die(0);if(!world.Same())return true;return ApplyNativeSourceDoom41(b,x,y,col,row,true,false,raw,key.kind,&after);
 }
 if(key.kind!=1317)return false;
 if(!CanApplyNativeSourceJala41(b,row,raw,key.kind)||!CanApplyNativeSourceDoom41(b,x,y,col,row,true,false,raw,key.kind))return false;
 // Preflight possible source Get1x1Plants recipients and the source 1/4
 // dropped-card outcomes before FireLine or RNG. Each column is recaptured
 // at its actual later source call after earlier recursive deaths.
 size_t possible=0;for(int other=0;other<b->GetColumnCount();++other)if(other!=col){
  std::vector<DoomJalaPlant41> plants;if(!CaptureDoomJalaColumn41(b,other,row,plants))return false;possible+=plants.size();
  if(!plants.empty()){float dx=0,dy=0;InstantDoomPoint41(b,other,row,dx,dy);if(!CanApplyNativeSourceDoom41(b,dx,dy,other,row,false,false,raw,key.kind))return false;}
 }
 size_t cards=0;Coin*coin=nullptr;while(b->IterateCoins(coin))if(!coin->mDead&&GetNativeDroppedCard269Data(coin))++cards;
 if(possible+cards>128||possible>size_t(b->mCoins.mMaxSize-b->mCoins.mSize))return false;
 // Actual order: CreateFireLine -> virtual Die0 -> own pit-creating Doom.
 (void)ApplyNativeSourceJala41(b,row,raw,key.kind);if(!world.Same())return true;
 if((p=ResolveNativeAttributePlant41(key)))p->Die(0);if(!world.Same())return true;
 (void)ApplyNativeSourceDoom41(b,x,y,col,row,true,false,raw,key.kind);if(!world.Same())return true;
 for(int other=0;other<b->GetColumnCount();++other)if(other!=col){
  std::vector<DoomJalaPlant41> plants;if(!CaptureDoomJalaColumn41(b,other,row,plants))return true;if(plants.empty())continue;
  for(const auto&plant:plants){
   if(!world.Same())return true;auto*q=ResolveNativeAttributePlant41(plant.key);if(!q)continue;
   float dropX=plant.x,dropY=plant.y;(void)GetNativeSourcePlantNodePoint(q,"",dropX,dropY);q->Die(0);if(!world.Same())return true;
   if(RandRangeInt(0,3)==0)(void)CreateNativeDroppedCard269(b,plant.kind,0,dropX,dropY-.5f*float(GetNativeFusionPixelsY(b)),true);
  }
  if(!world.Same())return true;float dx=0,dy=0;InstantDoomPoint41(b,other,row,dx,dy);
  (void)ApplyNativeSourceDoom41(b,dx,dy,other,row,false,false,raw,key.kind);
 }
 return true;
}
}
bool TryCrashedNativeSourceInstantBomb41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||!FusionUsesSource41Plant(d->kind)||(d->kind!=1002&&d->kind!=981&&d->kind!=40&&d->kind!=1384&&d->kind!=959&&d->kind!=1317&&d->kind!=5007))return false;
 if(p->mDead||p->mNetGhost||p->mApp->NetIsClient())return true;
 if(d->kind==1002){(void)ApplyBombExtra41(p);return true;}
 if(d->kind==981){(void)ExplodeUltimateIceDoom41(p,p->mPlantCol,p->mRow);return true;} // Actual OnCrash -> Explode, without a generic isCrashed write.
 if(d->kind==40||d->kind==1384){(void)ApplyNativeReactiveBlast41(p);return true;} // Actual OnCrash -> AnimExplode -> Die0, without a generic crush latch.
 if(d->kind==5007){(void)ApplyNativeSourceGoldHypno41(p);return true;} // Actual GoldHypno.Crashed has no isCrashed write.
 // Root calls after its actual TravelRogue crush-protection predicate.
 auto*edit=GetNativePlantData(p);if(edit->crushFlags366&1)return true;edit->crushFlags366|=1;
 (void)ApplyBombExtra41(p);return true;
}
