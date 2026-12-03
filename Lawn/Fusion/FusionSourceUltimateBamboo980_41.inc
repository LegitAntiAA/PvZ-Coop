// Source980 own class. Included in the existing genuine Bamboo41 TU.
namespace {
bool UltimateBamboo980Own41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==980&&FusionUsesSource41Plant(980);}
bool UltimateBamboo980Active41(const Plant*p)
{return Host(p)&&!p->mBoard->mPaused&&p->mApp->mGameScene==SCENE_PLAYING&&!NativePlantDisabled363(p)&&GetNativePlantData(p)->animationSpeed>0&&GetNativeSourceAttackSpeedFactor41(p)>0;}
bool UltimateBamboo980Jackbox41(Plant*p)
{
 std::vector<NativePlant41Key> cell;if(!CaptureNativeSourcePlantGridCellOrder41(p->mBoard,p->mPlantCol,p->mRow,cell))return false;
 const auto box=[](uint16_t k){return k==935||k==1098||k==1169;};
 for(const auto&key:cell){auto*q=ResolveNativeAttributePlant41(key);if(!q)continue;if(box(key.kind))return true;
  if(key.kind==911||key.kind==922){std::vector<Plant*> component;if(!QueryNativeSourceMagnetRecipients41(q,component))continue;
   for(auto*linked:component)if(const auto*d=GetNativePlantData(linked);linked&&!linked->mDead&&d&&box(d->kind))return true;
  }
 }return false;
}
// Native .2s flashTime presentation. Do not write the separate208 flashCountDown skill timer.
void UltimateBamboo980Flash41(Plant*p){if(p&&!p->mDead)p->mEatenFlashCountdown=20;}
bool UltimateBamboo980Crash41(Plant*p,Zombie*z)
{
 const auto*pd=GetNativePlantData(p);const auto*zd=GetNativeSourceZombieData(z);if(!pd||!zd||!z||SourceUltimateBamboo980Immune41(zd->kind))return false;
 const int32_t factor=SourceUltimateBamboo980Add41(SourceUltimateBamboo980Mul41(pd->sourceAttributeCount41,3),10);
 const int32_t raw=SourceUltimateBamboo980Mul41(factor,p->mPlantHealth);
 const int64_t first=int64_t(GetNativeFusionZombieHealth(z))+int64_t(z->mHelmHealth);
 if(first>int64_t(raw)||factor==0)return false;
 if(!CanApplyNativeSourceTypedDamage41(z,1,raw,980,false))return false;
 World world(p->mBoard);const uint32_t owner=world.b->mPlants.DataArrayGetID(p),token=pd->instanceToken,victim=world.b->mZombies.DataArrayGetID(z),victimToken=zd->instanceToken;
 const uint16_t ownerNet=p->mNetId;
 LawnNet::NetPlaySourceSound284(world.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);UltimateBamboo980Flash41(p);
 // 002D00(14,...) is a direct generic virtual slot14 thunk, NOT a global Event14.
 // Ordinary self virtual type0 stores damage first; NPC type1 follows with captured raw.
 ApplyNativeSourcePlantDamage(p,SourceUltimateBamboo980ToInt41(first/int64_t(factor)),0);
 if(!world.Same())return true;z=world.b->mZombies.DataArrayTryToGet(victim);zd=GetNativeSourceZombieData(z);
 if(z&&!z->mDead&&zd&&zd->instanceToken==victimToken)(void)ApplyNativeSourceTypedDamage41(z,1,raw,980,false);
 (void)world.PlantAt(owner,ownerNet,token);return true;
}
bool UltimateBamboo980Fixed41(Plant*&p)
{
 if(!UltimateBamboo980Own41(p)||!UltimateBamboo980Active41(p))return true;auto*d=GetNativePlantData(p);if(d->sourceStoredDamage980_41<=0)return true;
 World world(p->mBoard);const uint32_t uid=world.b->mPlants.DataArrayGetID(p),token=d->instanceToken;const uint16_t net=p->mNetId;
 const int32_t raw=SourceUltimateBamboo980Drain41(p->mPlantMaxHealth,d->sourceStoredDamage980_41);
 d->sourceStoredDamage980_41=SourcePlantDamage41Subtract(d->sourceStoredDamage980_41,raw); // BEFORE virtual TakeDamage19.
 ApplyNativeSourcePlantDamage(p,raw,19);
 if(!world.Same())return false;p=world.PlantAt(uid,net,token);if(!p||p->mDead)return false;UltimateBamboo980Flash41(p);return true;
}
bool UltimateBamboo980Initialize41(Plant*p)
{
 if(!UltimateBamboo980Own41(p))return false;auto*d=GetNativePlantData(p);d->sourceStoredDamage980_41=0;
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;
 (void)RandRangeFloat(.9f,1.1f); // Factory348 draw after Awake origin372; interval0/produce0 skip countdown RNG.
 // Inherited Bamboo.Start: actual completed Star66/result1 doubles BOTH current/max HP.
 if(GetNativeSourceStarMissionResult41(p->mBoard,66,1)){
  p->mPlantMaxHealth=SourceUltimateBamboo980Mul41(p->mPlantMaxHealth,2);
  p->mPlantHealth=SourceUltimateBamboo980Mul41(p->mPlantHealth,2);
 }
 return true;
}
}
bool ChargeNativeSourceUltimateBamboo980_41(Plant*p)
{
 if(!UltimateBamboo980Own41(p)||!Host(p))return false;
 return RecoverNativeSourcePlant41(p,PlantDamageF32(float(p->mPlantMaxHealth)*.01f));
}
bool TryNativeSourceUltimateBamboo980Damage41(Plant*p,int raw,int sourceType)
{
 if(!UltimateBamboo980Own41(p))return false;if(!Host(p))return true;
 if(sourceType==19){
  // Own593CF0 explicitly calls Bamboo50E980 -> Plant.TakeDamage(self,type19,report-1,fixfalse).
  // Base-depth permit prevents this derived prefix from recursing; Bamboo.Instead is false.
  ApplyNativeSourcePlantBaseDamage41(p,raw,19);return true;
 }
 auto*d=GetNativePlantData(p);if(d->sourceDamage41.timers[3]>0||(sourceType==16&&UltimateBamboo980Jackbox41(p)))return true;
 d->sourceStoredDamage980_41=SourceUltimateBamboo980Add41(d->sourceStoredDamage980_41,raw);
 // Actual virtual UpdateText only. This is not an HP/event14 debit.
 return true;
}
