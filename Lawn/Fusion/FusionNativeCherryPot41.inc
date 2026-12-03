// Included in LawnFusion after the existing native Pot helpers.
namespace {
void SourceInsteadRecover15_41(Plant*p)
{
 const auto*d=GetNativePlantData(p);const auto k=d->kind;
 if(k!=903&&k!=922&&k!=1003&&k!=1164&&k!=1169)return;
 const int col=p->mPlantCol,row=p->mRow;
 struct Ref{uint32_t uid,token;uint16_t id;};std::vector<Ref> pool;Plant*q=nullptr;
 while(p->mBoard->IteratePlants(q)){
  const auto*t=GetNativePlantData(q);
  if(!q->mDead&&q->mIsOnBoard&&t&&t->kind==1207&&t->sourceAttributeCount41<100&&
     std::abs(q->mPlantCol-col)<=1&&std::abs(q->mRow-row)<=1)
   pool.push_back({p->mBoard->mPlants.DataArrayGetID(q),t->instanceToken,q->mNetId});
 }
 if(pool.empty())return;const auto ref=pool[size_t(Sexy::Rand(int(pool.size())))];
 q=p->mBoard->mPlants.DataArrayTryToGet(ref.uid);auto*t=GetNativePlantData(q);
 if(!q||q->mDead||q->mNetId!=ref.id||!t||t->instanceToken!=ref.token||t->kind!=1207)return;
 // Actual1207's partial typed receiver, independent of whole actor admission.
 t->sourceAttributeCount41=(std::min)(100,t->sourceAttributeCount41+1);
 q->mEatenFlashCountdown=(std::max)(q->mEatenFlashCountdown,20); // Native .2s highlight; source alwaysLightUp visual is deferred.
 NativeDefenderHealthChanged(q);
}
}
bool RecoverNativeSourcePlantTyped41(Plant*p,int amount,int sourceType)
{
 if(sourceType!=0&&sourceType!=15)return false;
 NativePlant41Key key;const auto*d=GetNativePlantData(p);if(!d||!d->sourceDamage41.ready||!TryBindNativePlant41(p,key)||!Host(p)||amount<0)return false;
 if(sourceType==15&&amount>0&&NativeSourcePlantRecoveryAllowed41(p))SourceInsteadRecover15_41(p);
 p=ResolveNativeAttributePlant41(key);return p&&RecoverNativeSourcePlant41(p,amount);
}
bool SetNativeSourceCherryFastShoot41(Plant*p)
{
 const auto*data=GetNativePlantData(p);if(!data||!Host(p)||!FusionUsesSource41Plant(data->kind))return false;
 auto*d=GetNativePlantData(p);
 if(d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound&&
    !InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;
 auto next=GetNativePlantData(p)->sourceAttack41;if(!TrySetSourceCherryFastShoot106_41(next))return false;
 GetNativePlantData(p)->sourceAttack41=std::move(next);return true;
}
void UpdateNativeSourceCherryFastShoot41(Board*b)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||b->mPaused||
    b->mApp->mGameScene!=SCENE_PLAYING||!NativeSourcePlantDamage41WorldSupported(b))return;
 Plant*p=nullptr;while(b->IteratePlants(p)){
  auto*d=GetNativePlantData(p);if(!d||p->mDead||p->mNetGhost||!FusionUsesSource41Plant(d->kind)||(d->sourceAttack41.cherryFastRemaining106==0&&d->sourceAttack41.lotusFastRemaining107==0))continue;
  auto next=d->sourceAttack41;if(TryStepSourceCherryFastShoot106_41(next,.01f)&&TryStepSourceLotusFastShoot107_41(next,.01f))d->sourceAttack41=std::move(next);
 }
}
bool CanApplyNativeSourceCherryPotRecovery41(Plant*p)
{
 const auto*d=GetNativePlantData(p);return d&&(d->kind==1243||d->kind==1474)&&FusionUsesSource41Plant(d->kind)&&Host(p)&&NativeSourcePlantDamage41WorldSupported(p->mBoard);
}
bool ApplyNativeSourceCherryPotRecovery41(Plant*p,bool /*real*/)
{
 if(!CanApplyNativeSourceCherryPotRecovery41(p))return false;
 NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;
 for(const auto& ref:BloverPotCell41(owner)){
  if(!ResolveNativeAttributePlant41(owner))return true;auto*q=ResolveNativeAttributePlant41(ref);uint32_t tags=0;
  if(!q||!TryGetNativeSourcePlantTags41(q,tags)||(tags&Source41Generated::Tag41_flyingPlant))continue;
  (void)RecoverNativeSourcePlantTyped41(q,20,15);
  if(!ResolveNativeAttributePlant41(owner))return true;q=ResolveNativeAttributePlant41(ref);if(!q)continue;
  if(SourceCherryPot41BuffKind(ref.kind))(void)SetNativeSourceCherryFastShoot41(q);
 }
 return true;
}
