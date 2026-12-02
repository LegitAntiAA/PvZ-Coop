// Own1349/1464 methods; shared Pumpkin base is exactly WallNut.
namespace {
bool SourcePumpkinAttribute41(const NativePlant41Key& key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;
 if(key.kind!=1349)return false;
 // Actual Recover(50,type0,particle=true,continuous=false), not direct HP+=.
 (void)RecoverNativeSourcePlantTyped41(p,50,0);
 if(!(p=ResolveNativeAttributePlant41(key)))return true;
 auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;
 if(!c||!TryAssignSourceAttributeCountdown41(*c,3.f,next))return false;
 *c=next;return true;
}
}
bool NativeSourcePumpkinCrashed41(Plant* p)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1464||!FusionUsesSource41Plant(1464))return false;
 // CaltropPumpkin overrides Crashed. It does not enter base's generic
 // Invincible/component-destruction path. Ordinary TravelRogue protection=false.
 if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return true;
 if(d->crushFlags366&1)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 GetNativePlantData(p)->crushFlags366|=1;
 ApplyNativeSourcePlantDamage(p,500,0);
 // FlashOnce first checks actual isDead. It writes only flashTime=.2;
 // the existing native20-tick visual mirror is separate from FlashCountDown.
 if((p=ResolveNativeAttributePlant41(key)))p->mEatenFlashCountdown=20;
 return true;
}
