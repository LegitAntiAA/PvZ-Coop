// Source SolarPot:MoneyPot. Same canonical actual produce countdown492 and
// produce interval344 as existing SourceProducer41; no native integer timer.
namespace SourcePotTailNative41 {
bool Host(const Plant*p)
{return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mNetGhost&&!p->mApp->NetIsClient()&&
 !p->mDead&&p->mIsOnBoard&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
Plant* Allocated(const NativePlant41Key&key)
{NativePlant41Facts facts;return TryReadNativePlant41(key,facts)?key.board->mPlants.DataArrayTryToGet(key.fullUid):nullptr;}
bool SolarProduce(const NativePlant41Key&key)
{
 auto*p=Allocated(key);if(!p||!FusionProducerCanFitCallback(key.board->mCoins.mSize,key.board->mCoins.mMaxSize,1+NativeSourceSetCoinSunPeak41(key.board,2)))return false;
 const float x=float(key.board->GetCellCenterX(p->mPlantCol,p->mRow)),y=float(key.board->GridToPixelY(p->mPlantCol,p->mRow)+50);
 // CreateItem.SetCoin uses the cell, not a held/animated Plant axis. The two
 // actual CoinSun0 births keep the shared collector/OnGetSun callback paths.
 if(!EmitNativeMoneyItem(key.board,x,y,35))return false;
 for(int i=0;i<2;++i){p=Allocated(key);if(!p)return true;const float sx=float(key.board->GetCellCenterX(p->mPlantCol,p->mRow)),sy=float(key.board->GridToPixelY(p->mPlantCol,p->mRow)+50);if(!CreateNativeSourceSunItemAt41(key.board,0,sx,sy,0)&&!NativeSourceSetCoinSunNull41(key.board))return false;}
 return true;
}
}
bool IsNativeSourcePotTail41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&(d->kind==936||d->kind==978)&&FusionUsesSource41Plant(d->kind);}
bool InitializeNativeSourcePotTail41(Plant*p)
{
 if(!IsNativeSourcePotTail41(p)||!SourcePotTailNative41::Host(p))return false;auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(d->kind);if(!def||!def->hasStats)return false;
 if(d->kind==978&&(!EnsureNativeWorldRemainder269Assets(p->mBoard,NativeWorldRemainder269Family::LittleSquash41,0)||!LawnNet::NetSourceSound284Ready(p->mApp,74)))return false;
 SourcePlantAttack41State attack;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::DamageOnly,def->damage,0,0,attack))return false;
 d->sourceAttack41=std::move(attack);d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);
 if(d->kind==936&&!TryInitializeSourceProducer41(936,RandRangeFloat(4,7),d->sourceProducer41))return false;
 d->sourcePotTailTimer978_41=0;
 d->idleSeconds=0;d->shootSeconds=-1;d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=0;
 d->productionTicks=d->pendingProductionTicks=d->sourceAttributeCount41=0;d->sourceAttribute41={};
 p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=p->mStateCountdown=0;p->mState=STATE_READY;
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourcePotTail41(Plant*p)
{
 if(!IsNativeSourcePotTail41(p))return false;if(!SourcePotTailNative41::Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);
 if(d->kind==978){
  if(!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p)&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE){
   d->sourcePotTailTimer978_41-=.01f;
   if(d->sourcePotTailTimer978_41<=0){
    std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(key.board,p->mPlantCol,p->mRow,cell)){d->sourcePotTailTimer978_41=0;return true;}
    int maximum=-1;for(const auto&member:cell)if(auto*q=ResolveNativeAttributePlant41(member))if(q->mPlantMaxHealth>maximum)maximum=q->mPlantMaxHealth;
    if(maximum>=0)(void)CreateNativeSourceLittleSquash978_41(p,maximum);
    if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);d->sourcePotTailTimer978_41=8.f;
   }
  }d->idleSeconds+=.01f;return true;
 }
 auto&s=d->sourceProducer41;
 bool callback=false,unused=false;if(!TryStepSourceProducer41(s,.01f,false,callback,unused))return true;
 if(callback){(void)SourcePotTailNative41::SolarProduce(key);p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);}
 // MoneyPot.Update calls virtual MarigoldUpdate when GamePause==0, without
 // Plant.Active, asleep, Animator.speed or native IZombie producer gates.
 auto&current=d->sourceProducer41;current.remaining-=.01f;
 if(current.remaining<=0){
  const float random=RandRangeFloat(.9f,1.1f),ratio=std::clamp(float(p->mBoard->mSunMoney)/15000.f,0.f,1.f);
  current.remaining=(std::max)(3.f,random*current.interval*ratio);current.pending=.5f;
  // MoneyPot.Bright's exact colour averaging remains the shared visual debt;
  // its source coroutine is not replaced with a damage-flash timer.
 }
 d->idleSeconds+=.01f;return true;
}
void NativeSourcePotTailRemoving41(Plant*p,int reason)
{
 if(reason!=7||!IsNativeSourcePotTail41(p)||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||p->mNetGhost)return;
 float x=0,y=0;if(GetNativeSourcePlantNodePoint(p,"Shadow",x,y))CreateNativeDroppedCard269(p->mBoard,GetNativePlantData(p)->kind==936?950:970,0,x,y);
}
