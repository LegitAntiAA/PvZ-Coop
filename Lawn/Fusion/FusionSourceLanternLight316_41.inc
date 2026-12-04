// Shared actual Plant.currentLightLevel316; cached by Plant.Update, never
// reconstructed during GetDamageAmplification or a held-reference callback.
namespace {
bool SourcePlantLight316Kind41(uint16_t k)
{return k==937||k==909||k==951||k==955||k==302||k==1079||k==975||k==949||k==982||k==1373||k==1381||k==1382||k==1383||k==984;}
bool SourcePlantLight316Identity41(const Plant*p,uint32_t&uid)
{
 const auto*d=GetNativePlantData(p);if(!p||!d||!SourcePlantLight316Kind41(d->kind)||!FusionUsesSource41Plant(d->kind)||
  !p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||p->mNetGhost||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return false;
 uid=p->mBoard->mPlants.DataArrayGetID(const_cast<Plant*>(p));return uid&&d->instanceToken&&p->mBoard->mPlants.DataArrayTryToGet(uid)==p;
}
}
bool IsNativeSourceLanternController41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&(d->kind==982||d->kind==949)&&FusionUsesSource41Plant(d->kind);}
bool InitializeNativeSourcePlantLight31641(Plant*p)
{
 uint32_t uid=0;if(!SourcePlantLight316Identity41(p,uid))return false;auto*c=GetNativeContext(p->mBoard);if(!c)return false;
 c->sourcePlantLight316_41[uid]={GetNativePlantData(p)->instanceToken,c->epoch,GetNativeContextLifetimeSerial41(p->mBoard),0};return true;
}
bool GetNativeSourcePlantLight31641(const Plant*p,int&out)
{
 uint32_t uid=0;if(!SourcePlantLight316Identity41(p,uid))return false;const auto*c=GetNativeContext(p->mBoard);if(!c)return false;
 const auto it=c->sourcePlantLight316_41.find(uid);if(it==c->sourcePlantLight316_41.end())return false;const auto&v=it->second;
 if(v.token!=GetNativePlantData(p)->instanceToken||v.epoch!=c->epoch||!v.lifetime||v.lifetime!=GetNativeContextLifetimeSerial41(p->mBoard))return false;
 out=v.value;return true;
}
bool UpdateNativeSourcePlantLight31641(Plant*p)
{
 int old=0;uint32_t uid=0;if(!GetNativeSourcePlantLight31641(p,old)||!SourcePlantLight316Identity41(p,uid)||p->mDead||p->mPlantHealth<=0||
  !p->mIsOnBoard||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING||!p->mBoard->IsValidGridCell(p->mPlantCol,p->mRow))return false;
 GetNativeContext(p->mBoard)->sourcePlantLight316_41[uid].value=GetNativeFireLightLevel(p);return true;
}
bool GetNativeSourceGoldPlantern982Amplification41(const Plant*p,float&out)
{
 const auto*d=GetNativePlantData(p);int level=0;if(!d||d->kind!=982||!GetNativeSourcePlantLight31641(p,level))return false;
 // Source ordinary-world immutable TravelAdvanced20=false contract. The
 // conditional money*.01/1000 multiplier is unreachable in this world.
 out=float(level)*.1f;return std::isfinite(out);
}
bool NativeSourceLantern41GridMoved(Plant*p,int originalColumn,int originalRow)
{
 const auto*d=GetNativePlantData(p);if(!p||!d||!FusionUsesSource41Plant(d->kind)||!SourceLantern41Kind(d->kind)||
  !p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||p->mNetGhost||p->mDead||
  !NativeSourcePlantDamage41WorldSupported(p->mBoard)||!p->mBoard->IsValidGridCell(originalColumn,originalRow)||
  !p->mBoard->IsValidGridCell(p->mPlantCol,p->mRow))return false;
 // AdjustLightLevel only adds to the bounded square, without external
 // callbacks. QueryNativeSourceTerrainLight41 derives that same registered
 // square from the already committed col/row: old -weight, new +weight.
 // The actor's cached316 remains unchanged until its actual next Update.
 return true;
}
