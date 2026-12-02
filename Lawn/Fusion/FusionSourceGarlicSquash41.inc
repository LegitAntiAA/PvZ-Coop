// Included in the existing Source Squash native controller namespace.
bool SourceGarlicSquashAnimMove41(Plant* p,int originalRow)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||key.kind!=1501)return false;
 int attack=0;if(!GetNativeSourceAttackDamage41(p,attack))return false;
 struct Victim {uint32_t uid,token;uint16_t netId;};std::vector<Victim> victims;Zombie* z=nullptr;
 while(key.board->IterateZombies(z))
 {
  const auto* d=GetNativeSourceZombieData(z);const int status=GetNativeFusionZombieStatus(z);
  if(!d||z->mDead||z->mNetGhost||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mRow!=originalRow||
     !(SourceBamboo41LandStatus(status)||status==7)||!SourceSquashTouches41(p,z,false))continue;
  // IsGargantuar8DCE80 is the union of actual categories0 and15.
  if(!FusionSource41DriverKind(d->kind)&&!SourceChomper41Gargantuar(d->kind)&&
     int64_t(d->health)+int64_t(z->mHelmHealth)+int64_t(z->mShieldHealth)<attack&&!CanSetNativePoison41(z,10.f))return false;
  victims.push_back({key.board->mZombies.DataArrayGetID(z),d->instanceToken,z->mNetId});
 }
 for(const auto& hit:victims)
 {
  if(!SourceSquashBoardCurrent41(key))return true;
  z=key.board->mZombies.DataArrayTryToGet(hit.uid);const auto* d=GetNativeSourceZombieData(z);
  if(!z||z->mDead||z->mNetId!=hit.netId||!d||d->instanceToken!=hit.token)continue;
  // Actual virtual67 is Garliced(true,false), independent of ChangeRow31.
  if(!BeginNativeSourceGarliced41(z,false))return false;
  if(!SourceSquashBoardCurrent41(key))return true;
  z=key.board->mZombies.DataArrayTryToGet(hit.uid);d=GetNativeSourceZombieData(z);
  if(!z||z->mNetId!=hit.netId||!d||d->instanceToken!=hit.token)return false;
  if(FusionSource41DriverKind(d->kind)||SourceChomper41Gargantuar(d->kind)||
     int64_t(d->health)+int64_t(z->mHelmHealth)+int64_t(z->mShieldHealth)>=attack)continue;
  NativePoisonRecipient41 recipient;if(!CaptureNativePoisonRecipient41(z,recipient)||!SetNativeSourceScared41(z,8.f)||
     !SetNativePoisonAllocated41(recipient,10.f))return false;
 }
 return true;
}
