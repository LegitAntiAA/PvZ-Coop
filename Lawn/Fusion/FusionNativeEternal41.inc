// Actual EternalZombie_a family. Descendants inherit this genuine custom
// animation destruction callback, not a normal death or child-spawn alias.
namespace {
bool Eternal41PlantAllowed(Plant*p,int row)
{
 if(!p||p->mDead||!p->mIsOnBoard||!GetNativePlantData(p)||!NativeSourcePlantListed41(p)||std::abs(p->mRow-row)>1)return false;
 uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags)||tags&(Source41Generated::Tag41_caltropPlant|Source41Generated::Tag41_flyingPlant))return false;
 PlantsOnLawn cell{};p->mBoard->GetPlantsOnLawn(p->mPlantCol,p->mRow,&cell);
 return !cell.mPumpkinPlant||cell.mPumpkinPlant->mDead||(tags&Source41Generated::Tag41_pumpkinPlant);
}
bool Eternal41AttackPlants(const SmallDirect41Lifetime&owner,float x,float y,int row,int damage)
{
 if(!owner.Same())return true;std::vector<LevitationPlant41Ref>targets;Plant*p=nullptr;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(owner.b));
 while(owner.b->IteratePlants(p)){
  if(!Eternal41PlantAllowed(p,row))continue;std::vector<FusionAnimationBoxCollider303>boxes;
  if(!GetNativeSourcePlantRootBoxes41(p,boxes))return false;
  // Physics2D returns actual collider components. Preserve multiplicity if
  // one Plant really owns several qualifying root BoxCollider2D components.
  for(const auto&box:boxes){if(!box.enabled||!box.nodeActive)continue;if(!box.contactCaptureKnown)return false;if(!box.contactCaptureLayers)continue;
   std::array<MiasmaPoint41,4>poly;for(unsigned i=0;i<4;++i)poly[i]={(box.corners[i][0]-x)/px,(y-box.corners[i][1])/py};bool touch=false;
   if(!TryMiasmaCirclePolygon41(0,0,2,poly,touch))return false;if(touch)targets.emplace_back(p);}
 }
 for(const auto&ref:targets){if(!owner.Same())return true;if((p=ref.Get(owner))){
  p->mEatenFlashCountdown=(std::max)(p->mEatenFlashCountdown,20); // Source lightCountDown .2 cosmetic adapter.
  ApplyNativeSourcePlantDamage(p,damage,0);}}
 return true;
}
bool DestroyEternal41(Zombie*z)
{
 SmallDirect41Lifetime owner(z);auto*s=EditNativeExtendedZombie313(z);if(!s||s->eternalDestroyed41)return s&&s->eternalDestroyed41;
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y)||!EnsureNativeSourceEffect269(owner.b,36))return false;
 const int row=z->mRow,order=z->mRenderOrder,damage=GetNativeSourceZombieBiteDamage(z,FindFusionExtendedZombie347Profile(owner.kind)->biteDamage)/2;
 const bool friendly=z->mMindControlled;s->eternalDestroyed41=true;
 if(!SpawnNativeSourceEffect269(owner.b,36,x,y-float(GetNativeFusionPixelsY(owner.b)),order,true))return false;
 if(!owner.Same())return true;if(!LawnNet::NetPlaySourceSound284(owner.app,40,.5f,1.f))return false;
 z=owner.Get();if(!z)return true;
 // Source schedules Object.Destroy before hostile AttackPlants. The full
 // board/target generations support that continuation without a dead owner.
 if(!RetireNativeSourceZombie313(z,2))return false;
 return friendly||Eternal41AttackPlants(owner,x,y-.75f*float(GetNativeFusionPixelsY(owner.b)),row,damage);
}
}
