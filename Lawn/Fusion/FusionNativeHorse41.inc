// Actual69/232 leaves and shared Zombie.CrashEntity/FadeDeath receivers.
namespace {
bool HorseAuthority41(const Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return z&&z->mBoard&&z->mApp&&d&&FusionUsesSource41Zombie(d->kind)&&
 IsNativeSourceWorld313(z->mBoard)&&!z->mNetGhost&&!z->mApp->NetIsClient()&&!z->mDead;}
Plant* HorsePlant41(const SmallDirect41Lifetime&owner,const NativeEternal41Contact&ref)
{auto*p=owner.Same()?owner.b->mPlants.DataArrayTryToGet(ref.uid):nullptr;const auto*d=GetNativePlantData(p);
 return p&&!p->mDead&&p->mIsOnBoard&&d&&!(d->crushFlags366&2)&&d->kind==ref.kind&&d->instanceToken==ref.token&&p->mNetId==ref.net?p:nullptr;}
Zombie* HorseZombie41(const SmallDirect41Lifetime&owner,const NativeEternal41Contact&ref)
{auto*q=owner.Same()?owner.b->mZombies.DataArrayTryToGet(ref.uid):nullptr;const auto*d=GetNativeSourceZombieData(q);
 return q&&!q->mDead&&d&&d->kind==ref.kind&&d->instanceToken==ref.token&&q->mNetId==ref.net?q:nullptr;}
bool HorseProtect1048_41(Plant*p,Zombie*z,bool&protectedPlant)
{
 protectedPlant=false;SmallDirect41Lifetime owner(z);NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 // This caller is the exact1048 CaltropNut lineage branch. Ordinary other
 // plants never call TryProtectByCaltropPumpkin in Zombie.CrashEntity.
 std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(owner.b,p->mPlantCol,p->mRow,cell))return false;
 for(const auto&cover:cell){NativePlant41Facts facts;if(!TryReadNativePlant41(cover,facts)||facts.dead||cover.kind!=1464)continue;
  auto*q=owner.b->mPlants.DataArrayTryToGet(cover.fullUid);if(!q||q->mPlantHealth<=0)continue;
  protectedPlant=true;return ApplyNativeSourcePlantCrashed366(q,z);}
 return true;
}
bool HorseCrashHard41(Zombie*z,const NativeEternal41Contact&ref,float knockback,bool flash,bool damage)
{
 SmallDirect41Lifetime owner(z);auto*p=HorsePlant41(owner,ref);if(!p)return true;
 if(flash)p->mEatenFlashCountdown=(std::max)(p->mEatenFlashCountdown,20);
 if(damage){const auto*d=GetNativeSourceZombieData(z);ApplyNativeSourcePlantDamage(p,std::bit_cast<int32_t>(uint32_t(d->sourceLevel41)*500U),20);}
 z=owner.Get();if(!z)return true;
 // Transform.Translate(local x), including the actual root reflection.
 z->mPosX+=float(kFusionBasePixelsX)*knockback*(NativeSourceFacingRight41(z)?-1.f:1.f);z->mX=int(z->mPosX);
 return LawnNet::NetPlaySourceSound284(owner.app,uint16_t(RandRangeInt(72,73)),.5f);
}
bool UpdateHorseReceiver41(Zombie*z,NativeExtendedZombie313State&s)
{
 if(z->mBoard->mMainCounter&1)return true;SmallDirect41Lifetime owner(z);std::vector<NativeEternal41Contact>contacts;
 if(!CaptureNativeSourceCrashContacts41(z,contacts))return false;
 if(Kind(z)==69){for(const auto&ref:contacts){z=owner.Get();if(!z)return true;bool plant=false;
   if(!ApplyNativeSourceBaseCrashContact41(z,ref,1.f,plant))return false;z=owner.Get();if(!z)return true;
   auto*live=EditNativeExtendedZombie313(z);if(plant&&live&&live->sourceStatus==0){
    auto*graph=EditNativeSourceGraph313(z);if(!graph)return false;
    // The existing trigger slot carries this graph's actual source "wait".
    graph->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Stop);live->sourceStatus=35;
    if(!LawnNet::NetPlaySourceSound284(owner.app,141,.5f))return false;}}
  return true;}
 auto&next=GetNativeContext(owner.b)->nextZombies343.at(owner.uid);std::vector<NativeEternal41Contact>enters;
 for(const auto&ref:contacts)if(std::find(next.eternalContacts41.begin(),next.eternalContacts41.end(),ref)==next.eternalContacts41.end())enters.push_back(ref);
 next.eternalContacts41=std::move(contacts);
 // Actual SummonedHorse overrides Enter only. It has no owner-MC, flying
 // status or beforeDying gate; a friendly factory bypasses SetMindControl RET.
 for(const auto&ref:enters){z=owner.Get();if(!z)return true;
  if(ref.zombie){auto*q=HorseZombie41(owner,ref);if(q&&q->mMindControlled&&q->mRow==z->mRow&&GetNativeFusionZombieStatus(q)!=10)
    if(!RetireNativeSourceZombie313(q,0))return false;continue;}
  auto*p=HorsePlant41(owner,ref);if(!p||p->mRow!=z->mRow)continue;uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags))return false;
  if(tags&1u)continue;bool pumpkin=false;
  if(!(tags&(1u<<4))){std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(owner.b,p->mPlantCol,p->mRow,cell))return false;
   for(const auto&key:cell){NativePlant41Facts f;if(!TryReadNativePlant41(key,f)||f.dead)continue;uint32_t t=0;
    auto*cover=owner.b->mPlants.DataArrayTryToGet(key.fullUid);if(cover&&!TryGetNativeSourcePlantTags41(cover,t))return false;
    if(cover&&(t&(1u<<4))){pumpkin=true;break;}}}
  if(pumpkin)continue;ApplyNativeSourcePlantDamage(p,1000,0);
  if((p=HorsePlant41(owner,ref)))p->mEatenFlashCountdown=(std::max)(p->mEatenFlashCountdown,20);
 }
 return true;
}
}
bool CaptureNativeSourceCrashContacts41(Zombie*z,std::vector<NativeEternal41Contact>&out)
{
 if(!HorseAuthority41(z))return false;std::array<MiasmaPoint41,8>self;uint8_t n=0;bool active=false;
 if(!QueryNativeMiasmaRootCollider41(z,self,n,active))return false;if(!active){out.clear();return true;}
 const std::span<const MiasmaPoint41>root{self.data(),n};std::vector<NativeEternal41Contact>current;Plant*p=nullptr;
 while(z->mBoard->IteratePlants(p)){
  const auto*d=GetNativePlantData(p);if(!d||p->mDead||!p->mIsOnBoard||(d->crushFlags366&2))continue; // Actual Plant component removed; this native tail renders only.
  std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(p,boxes))return false;
  for(const auto&box:boxes){if(!box.enabled||!box.nodeActive)continue;std::array<MiasmaPoint41,4>poly;
   for(unsigned i=0;i<4;++i)poly[i]={box.corners[i][0],box.corners[i][1]};
   if(SourceMine41PolygonsTouch(root,poly))current.push_back({z->mBoard->mPlants.DataArrayGetID(p),d->instanceToken,p->mNetId,d->kind,box.fileId,false});}}
 Zombie*q=nullptr;while(z->mBoard->IterateZombies(q)){
  const auto*d=GetNativeSourceZombieData(q);if(q==z||q->mDead||!d)continue;std::array<MiasmaPoint41,8>poly;uint8_t count=0;bool enabled=false;
  if(!QueryNativeMiasmaRootCollider41(q,poly,count,enabled))return false;
  if(enabled&&SourceMine41PolygonsTouch(root,{poly.data(),count}))current.push_back({z->mBoard->mZombies.DataArrayGetID(q),d->instanceToken,q->mNetId,d->kind,0,true});}
 out.swap(current);return true;
}
bool ApplyNativeSourceBaseCrashContact41(Zombie*z,const NativeEternal41Contact&ref,float knockback,bool&returnedPlant,bool inWater)
{
 returnedPlant=false;if(!HorseAuthority41(z)||!std::isfinite(knockback)||!NativeSourceDamage41WorldSupported(z->mBoard))return false;
 SmallDirect41Lifetime owner(z);const auto*data=GetNativeSourceZombieData(z);
 if(ref.zombie){auto*q=HorseZombie41(owner,ref);if(!q||q->mRow!=z->mRow||q->mMindControlled==z->mMindControlled)return true;
  const int status=GetNativeFusionZombieStatus(q);if(status==10||status==12)return true;
  return ApplyNativeSourceTypedDamage41(q,4,std::bit_cast<int32_t>(uint32_t(data->sourceLevel41)*20U),268,false);}
 if(z->mMindControlled)return true;auto*p=HorsePlant41(owner,ref);if(!p)return true;
 bool spike=false,nut=false;int defense=0;if(!GetNativeSpecialZombie269PlantTraits(p,spike,nut,defense))return false;if(spike||p->mRow!=z->mRow)return true;
 const auto*d=GetNativePlantData(p);const uint16_t uncrashable[]={39,234,308,309,310,903,913,921,925,945,951,960,980,997,1151,1258,1259,1264,1266,1402,5002};
 const bool hard=NativeSourceShield43Guarding41(p)||std::find(std::begin(uncrashable),std::end(uncrashable),d->kind)!=std::end(uncrashable)||
  (d->sourceDamage41.jigsawMask&(1u<<7))||NativeSource41PotBlocksCrush(p);
 returnedPlant=true;
 if(hard)return HorseCrashHard41(z,ref,knockback,true,true);
 if(d->kind==931){if(!LawnNet::NetPlaySourceSound284(owner.app,77,.5f))return false;
  if(Kind(z)==223&&!ApplyNativeUltimatePaper223Caltrop41(z))return false;z=owner.Get();return !z||HorseCrashHard41(z,ref,knockback,true,true);}
 if(d->kind==1048){const uint16_t affected[]={16,18,31,112,201,216,222,223,321,322,323,333,334,335};
  if(std::find(std::begin(affected),std::end(affected),Kind(z))!=std::end(affected)){
   if(!LawnNet::NetPlaySourceSound284(owner.app,77,.5f))return false;
   if(Kind(z)==223&&!ApplyNativeUltimatePaper223Caltrop41(z))return false;
   z=owner.Get();if(!z)return true;if((p=HorsePlant41(owner,ref)))p->mEatenFlashCountdown=(std::max)(p->mEatenFlashCountdown,20);}
  z=owner.Get();if(!z)return true;p=HorsePlant41(owner,ref);if(!p)return true;bool protectedPlant=false;
  if(!HorseProtect1048_41(p,z,protectedPlant))return false;z=owner.Get();if(!z)return true;
  if(protectedPlant)return HorseCrashHard41(z,ref,knockback,false,false);
  p=HorsePlant41(owner,ref);if(!p)return true;}
 if(nut&&defense>=3)return HorseCrashHard41(z,ref,knockback,true,true);
 // Actual Crashed(level0, random sound8/9, damageMaker=this). The shared
 // native366 receiver owns real callbacks and the retained flattened tail.
 if(inWater&&!LawnNet::NetPlaySourceSound284(owner.app,75,.5f))return false;
 const int sound=RandRangeInt(8,9);return ApplyNativeSourcePlantCrashed366(p,z,sound);
}
bool BindNativeSourceHorse69Captain41(Zombie*horse,Zombie*captain)
{
 if(!HorseAuthority41(horse)||Kind(horse)!=69||!HorseAuthority41(captain)||Kind(captain)!=70||horse->mBoard!=captain->mBoard)return false;
 auto&n=GetNativeContext(horse->mBoard)->nextZombies343.at(horse->mBoard->mZombies.DataArrayGetID(horse));const auto*d=GetNativeSourceZombieData(captain);
 n.horseCaptain69=captain->mBoard->mZombies.DataArrayGetID(captain);n.horseCaptainToken69=d->instanceToken;n.horseCaptainNet69=captain->mNetId;return true;
}
bool ResolveNativeSourceHorse69Raw41(Zombie*z,int raw,int&result)
{
 if(!HorseAuthority41(z)||Kind(z)!=69||raw<0)return false;const auto*c=GetNativeContext(z->mBoard);const auto i=c->nextZombies343.find(z->mBoard->mZombies.DataArrayGetID(z));if(i==c->nextZombies343.end())return false;
 const auto&n=i->second;auto*captain=z->mBoard->mZombies.DataArrayTryToGet(n.horseCaptain69);const auto*d=GetNativeSourceZombieData(captain);
 // Unity Object existence includes the captain's allocated dying/fading tail.
 result=captain&&!captain->mDead&&d&&d->kind==70&&d->instanceToken==n.horseCaptainToken69&&captain->mNetId==n.horseCaptainNet69?raw/3:raw;return true;
}
bool BeginNativeSourceHorseFade41(Zombie*z)
{
 if(!HorseAuthority41(z)||!FusionHorseFade41Kind(Kind(z)))return false;
 if(!LawnNet::NetPlaySourceSound284(z->mApp,142,.5f))return false;
 // ParticleManager120 Shadow+(0,1), and its unique source material shader,
 // are explicitly cosmetic-deferred. No unrelated effect substitutes for120.
 if(z->mZombieFade<0)z->mZombieFade=51;return true; // An existing older coroutine still wins destruction.
}
bool UpdateNativeSourceHorseFade41(Zombie*z)
{
 if(!HorseAuthority41(z)||!FusionHorseFade41Kind(Kind(z))||z->mZombieFade<0)return false;
 if(z->mBoard->mPaused||z->mApp->mGameScene!=SCENE_PLAYING)return true;
 SmallDirect41Lifetime owner(z);if(!UpdateNativeExtendedZombie313Bridge(z)){if(auto*s=EditNativeExtendedZombie313(z))s->failed=true;}
 z=owner.Get();if(!z)return true;
 if(!(owner.b->mMainCounter&1)&&--z->mZombieFade<=0)z->DieNoLoot();
 return true; // Excludes native100Hz fade decrement and its second destruction.
}
bool NativeSourceSummonedHorse232WorldContact41(const Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return d&&d->kind==232&&FusionUsesSource41Zombie(232)&&IsNativeSourceWorld313(z->mBoard);}
bool HandleNativeSourceSummonedHorse232Edge41(Zombie*z)
{
 if(!NativeSourceSummonedHorse232WorldContact41(z))return false;
 if(!HorseAuthority41(z)||z->mBoard->mPaused||z->mApp->mGameScene!=SCENE_PLAYING)return true;
 float x=0,y=0;if(!NativeSourcePoint313(z,"",x,y))return true;
 const float right=1.35f*float(z->mBoard->GetColumnCount()-1)-4.8f+4.f;
 if(x>right||x< -10.f)(void)RetireNativeSourceZombie313(z,2);return true;
}
int NativeSourceHorseFadeAlpha41(const Zombie*z,int ordinaryAlpha)
{const auto*d=GetNativeSourceZombieData(z);return d&&FusionHorseFade41Kind(d->kind)&&FusionUsesSource41Zombie(d->kind)&&IsNativeSourceWorld313(z->mBoard)?FusionHorseFade41Alpha(z->mZombieFade):ordinaryAlpha;}
