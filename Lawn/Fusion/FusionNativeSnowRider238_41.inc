// Actual SnowMonsterRider238, using the existing source owner/graph/colliders.
namespace {
bool Rider238Authority41(Zombie*z)
{return Host(z)&&Kind(z)==238&&FusionUsesSource41Zombie(238)&&NativeSourceDamage41WorldSupported(z->mBoard);}
Plant* Rider238Plant41(const NativePlant41Key& key)
{NativePlant41Facts f;if(!TryReadNativePlant41(key,f)||f.dead)return nullptr;auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(p);return p&&d&&!(d->crushFlags366&2)?p:nullptr;}
bool Rider238CrashPlant41(Zombie*z,const NativePlant41Key& key)
{
 if(!Rider238Authority41(z))return false;SmallDirect41Lifetime owner(z);auto*p=Rider238Plant41(key);if(!p)return true;
 uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags))return false;
 const int end=p->mPlantCol,row=p->mRow;int empty=-1;
 if(!(tags&(1u<<14)))for(int column=end-1;column>=0;--column){std::vector<NativePlant41Key>cell;
  if(!CaptureNativeSourcePlantGridCellOrder41(owner.b,column,row,cell))return false;
  if(cell.empty()){empty=column;break;}}
 if((tags&(1u<<14))||end<=0){const int sound=RandRangeInt(8,9);return ApplyNativeSourcePlantCrashed366(p,z,sound);}
 // Before the first sound/RNG/move, prove every involved real OnMove override.
 // The held families remain Unavailable; they must never become source null.
 for(int column=empty+1;column<=end;++column){std::vector<NativePlant41Key>cell;
  if(!CaptureNativeSourcePlantGridCellOrder41(owner.b,column,row,cell))return false;
  for(const auto&ref:cell){auto*q=Rider238Plant41(ref);uint32_t t=0;if(!q)continue;
   if(!TryGetNativeSourcePlantTags41(q,t))return false;if(t&1u)continue;
   if(column&&!SourceExistingOnMove41Supported(ref.kind))return false;}}
 for(int column=empty+1;column<=end;++column){std::vector<NativePlant41Key>cell;
  if(!CaptureNativeSourcePlantGridCellOrder41(owner.b,column,row,cell))return false;
  for(const auto&ref:cell){z=owner.Get();if(!z)return true;p=Rider238Plant41(ref);if(!p)continue;
   uint32_t t=0;if(!TryGetNativeSourcePlantTags41(p,t))return false;if(t&1u)continue;
   NativeSourceExistingPlacement41Result probe=NativeSourceExistingPlacement41Result::Rejected;
   if(column){probe=ProbeNativeSourceExistingPlacement41(p,column-1,row);if(probe==NativeSourceExistingPlacement41Result::Unavailable)return false;}
   if(!LawnNet::NetPlaySourceSound284(owner.app,uint16_t(RandRangeInt(72,73)),.5f))return false;
   if(column){
    p->mEatenFlashCountdown=(std::max)(p->mEatenFlashCountdown,20);
    if(probe==NativeSourceExistingPlacement41Result::Ready){Plant* result=nullptr;
     const auto placed=SetNativeSourceExistingPlacement41(p,column-1,row,result);
     if(placed==NativeSourceExistingPlacement41Result::Placed)continue;
     if(placed!=NativeSourceExistingPlacement41Result::Rejected)return false;
    }
   }
   z=owner.Get();if(!z)return true;p=Rider238Plant41(ref);if(!p)continue;
   if(!ApplyNativeSourcePlantCrashed366(p,z,RandRangeInt(8,9)))return false;
  }
 }
 return true;
}
bool Rider238Hard41(Zombie*z,const NativePlant41Key& key)
{
 SmallDirect41Lifetime owner(z);auto*p=Rider238Plant41(key);if(!p)return true;
 const auto*d=GetNativeSourceZombieData(z);const int damage=std::bit_cast<int32_t>(uint32_t(d->sourceLevel41)*500U);
 // Preserve exact unchecked Source I32 arithmetic. Current typed plant damage
 // accepts positive values; a wrapped negative branch is a bounded refusal.
 if(damage<0)return false;p->mEatenFlashCountdown=(std::max)(p->mEatenFlashCountdown,20);
 ApplyNativeSourcePlantDamage(p,damage,0,z);z=owner.Get();if(!z)return true;
 z->mPosX+=float(kFusionBasePixelsX)*(NativeSourceFacingRight41(z)?-1.f:1.f);z->mX=int(z->mPosX);
 return LawnNet::NetPlaySourceSound284(owner.app,uint16_t(RandRangeInt(72,73)),.5f);
}
bool Rider238Contact41(Zombie*z,const NativeEternal41Contact& ref)
{
 SmallDirect41Lifetime owner(z);
 if(ref.zombie){auto*q=owner.b->mZombies.DataArrayTryToGet(ref.uid);const auto*d=GetNativeSourceZombieData(q);
  if(!q||q->mDead||q->mNetId!=ref.net||!d||d->kind!=ref.kind||d->instanceToken!=ref.token||q->mRow!=z->mRow||q->mMindControlled==z->mMindControlled)return true;
  const int status=GetNativeFusionZombieStatus(q);return status==10||status==12||ApplyNativeSourceTypedDamage41(q,4,20,-1,false);}
 if(z->mMindControlled)return true;auto*p=owner.b->mPlants.DataArrayTryToGet(ref.uid);const auto*pd=GetNativePlantData(p);
 if(!p||p->mDead||p->mNetId!=ref.net||!pd||pd->kind!=ref.kind||pd->instanceToken!=ref.token||p->mRow!=z->mRow)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 bool spike=false,nut=false;int level=0;if(!GetNativeSpecialZombie269PlantTraits(p,spike,nut,level))return false;if(spike)return true;
 const uint16_t hardKinds[]={39,234,308,309,310,903,913,921,925,945,951,960,980,997,1151,1258,1259,1264,1266,1402,5002};
 const bool hard=NativeSourceShield43Guarding41(p)||std::find(std::begin(hardKinds),std::end(hardKinds),pd->kind)!=std::end(hardKinds)||
   (pd->sourceDamage41.jigsawMask&(1u<<7))||NativeSource41PotBlocksCrush(p);
 if(hard)return Rider238Hard41(z,key);
 if(pd->kind==931){if(!LawnNet::NetPlaySourceSound284(owner.app,77,.5f))return false;return Rider238Hard41(z,key);} // Base KillByCaltrop RET.
 if(pd->kind==222||pd->kind==251||pd->kind==255||pd->kind==1179||pd->kind==1198||pd->kind==1459)return true;
 if(nut&&level>=3)return Rider238Hard41(z,key);
 return Rider238CrashPlant41(z,key);
}
bool UpdateRider238_41(Zombie*z,NativeExtendedZombie313State& state)
{
 if(!Rider238Authority41(z))return false;if(state.sourceStatus==1||z->mBoard->mMainCounter&1)return true;
 SmallDirect41Lifetime owner(z);std::vector<NativeEternal41Contact> contacts;
 if(!CaptureNativeSourceCrashContacts41(z,contacts))return false;
 for(const auto&ref:contacts){z=owner.Get();if(!z)return true;if(!Rider238Contact41(z,ref))return false;}
 return true;
}
}
bool ApplyNativeSnowRider238Body41(Zombie*z,int damage)
{
 if(!Rider238Authority41(z)||damage<0)return false;auto*d=GetNativeSourceZombieData(z);auto*s=EditNativeExtendedZombie313(z);
 if(!d||!s||!std::isfinite(d->health))return false;const int64_t hp=int64_t(d->health)-int64_t(damage);
 if(double(hp)<-2147483648.||double(hp)>=2147483648.)return false;
 d->health=float(hp);z->mBodyHealth=NativeSourceZombieLivenessHealth(d->health);
 if(hp<int64_t(z->mBodyMaxHealth)/2&&s->sourceStatus==43){s->sourceStatus=0;auto*g=EditNativeSourceGraph313(z);if(!g)return false;
  g->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Jump);}
 s->bodyStage=GargCrack41(hp,z->mBodyMaxHealth);return true;
}
bool NativeSnowRider238Death41(Zombie*z)
{if(!Rider238Authority41(z))return false;z->mHasHead=false;return true;} // Actual head destruction; detached LoseHead PS is cosmetic-deferred.
