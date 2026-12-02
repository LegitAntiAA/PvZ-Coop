// Actual DisablePlant attached to Source53/Square; its Box61 is independent
// of the NPC root collider and its HashSet records real Plant generations.
namespace {
Plant* DisablePlant53Resolve41(Board*b,const std::pair<uint32_t,uint16_t>&ref)
{auto*p=b->mPlants.DataArrayTryToGet(ref.first);const auto*d=GetNativePlantData(p);return p&&!p->mDead&&d&&d->instanceToken==ref.first&&p->mNetId==ref.second?p:nullptr;}
bool DisablePlant53Release41(Board*b,std::vector<std::pair<uint32_t,uint16_t>> refs)
{for(const auto&ref:refs)if(auto*p=DisablePlant53Resolve41(b,ref))if(!ActivateNativeManualPlant363(p))return false;return true;}
bool DisablePlant53Touches41(const std::array<float,6>&m,const FusionAnimationBoxCollider303&box,bool&touch)
{
 // Map the actual recipient polygon into this exact child's local Box61.
 // Matrix313 is the same full source TRS/placed-root pose used by Draw.
 const double det=double(m[0])*m[3]-double(m[1])*m[2];if(!std::isfinite(det)||std::abs(det)<1e-12)return false;
 std::array<MiasmaPoint41,4>local;
 for(unsigned n=0;n<4;++n){const double x=box.corners[n][0]-m[4],y=box.corners[n][1]-m[5];
  local[n]={float((m[3]*x-m[2]*y)/det),float((-m[1]*x+m[0]*y)/det)};}
 constexpr double ox=-.032584712,oy=.1716964,hx=.51719224*.5,hy=.59645087*.5;
 return FusionShulkBoxPolygon41(ox-hx,oy-hy,ox+hx,oy+hy,local,touch);
}
}
bool UpdateNativeDisablePlant53_41(Zombie*z)
{
 if(!Host(z)||Kind(z)!=53||!FusionUsesSource41Zombie(53)||!NativeSourceDamage41WorldSupported(z->mBoard))return false;
 auto*c=GetNativeContext(z->mBoard);auto*d=GetNativeSourceZombieData(z);if(!c||!d)return false;
 const uint32_t uid=z->mBoard->mZombies.DataArrayGetID(z);auto&state=c->sourceDisablePlant53_41[uid];
 if(state.epoch&&state.epoch!=c->epoch)state.plants.clear();state.epoch=c->epoch;
 // Actual DisablePlant.Update disables col permanently at MC/beforeDying/status1.
 if(z->mMindControlled||NativeSourceDeathIgnoresGarlic313(z)||GetNativeFusionZombieStatus(z)==1)d->sourceDisablePlant53Stopped41=true;
 if(d->sourceDisablePlant53Stopped41){auto before=std::move(state.plants);state.plants.clear();return DisablePlant53Release41(z->mBoard,std::move(before));}
 if(z->mBoard->mMainCounter&1)return true; // Genuine existing50Hz collision cadence.
 std::array<float,6>matrix;if(!c->zombieVisuals||!c->zombieVisuals->Matrix313(z,"Square",matrix))return false;
 std::vector<std::pair<uint32_t,uint16_t>> inside;Plant*p=nullptr;
 while(z->mBoard->IteratePlants(p)){
  const auto*pd=GetNativePlantData(p);if(!p||p->mDead||!p->mIsOnBoard||!pd)continue;
  std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(p,boxes))return false;
  bool touches=false;for(const auto&box:boxes){if(!box.enabled||!box.nodeActive)continue;bool hit=false;
   if(!DisablePlant53Touches41(matrix,box,hit))return false;if(hit){touches=true;break;}}
  if(touches&&p->mRow==z->mRow)inside.emplace_back(z->mBoard->mPlants.DataArrayGetID(p),p->mNetId);
 }
 // Resolve every candidate before the first TryBeDisable callback. Immune
 // receivers still enter the source HashSet and receive a matching exit call.
 for(const auto&ref:inside)if(std::find(state.plants.begin(),state.plants.end(),ref)==state.plants.end())
  if((p=DisablePlant53Resolve41(z->mBoard,ref))&&!CanDisableNativeManualPlant363(p))return false;
 std::vector<std::pair<uint32_t,uint16_t>> exits;
 for(const auto&ref:state.plants)if(std::find(inside.begin(),inside.end(),ref)==inside.end())exits.push_back(ref);
 for(const auto&ref:inside)if(std::find(state.plants.begin(),state.plants.end(),ref)==state.plants.end())
  if((p=DisablePlant53Resolve41(z->mBoard,ref))&&!DisableNativeManualPlant363(p))return false;
 state.plants=std::move(inside);return DisablePlant53Release41(z->mBoard,std::move(exits));
}
void PruneNativeDisablePlant53_41(Board*b)
{
 auto*c=GetNativeContext(b);if(!c||!b||!b->mApp||b->mApp->NetIsClient())return;
 for(auto i=c->sourceDisablePlant53_41.begin();i!=c->sourceDisablePlant53_41.end();){
  auto*z=b->mZombies.DataArrayTryToGet(i->first);const auto*d=GetNativeSourceZombieData(z);
  if(i->second.epoch!=c->epoch){i=c->sourceDisablePlant53_41.erase(i);continue;}
  if(!z||z->mDead||!d||d->kind!=53||d->instanceToken!=i->first){auto refs=std::move(i->second.plants);i=c->sourceDisablePlant53_41.erase(i);
   if(!DisablePlant53Release41(b,std::move(refs)))LawnNet::NetTrace("Source53 DisablePlant stale-owner exit refused");}
  else ++i;
 }
}
