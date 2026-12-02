namespace {
bool SourceSunNut251Host41(Plant*p)
{
 return p&&Host(p)&&!p->mDead&&p->mIsOnBoard&&GetNativePlantData(p)&&
  GetNativePlantData(p)->kind==251&&FusionUsesSource41Plant(251)&&
  NativeSourcePlantDamage41WorldSupported(p->mBoard)&&GetNativeRollingActor269State(p);
}
}
bool ScaleNativeSourceBigSunNut251_41(Plant*p,float multiplier)
{
 if(!SourceSunNut251Host41(p)||!std::isfinite(multiplier)||multiplier<=0)return false;
 auto*s=EditNativeRollingActor269State(p);const float scale=s->sourceScale251_41*multiplier;
 if(!std::isfinite(scale)||scale<.3f)return false;s->sourceScale251_41=scale;return true;
}
bool SetNativeSourceBigSunNut251Flags41(Plant*p,bool ulti,bool jala)
{
 if(!SourceSunNut251Host41(p))return false;
 auto*s=EditNativeRollingActor269State(p);s->ulti251_41=ulti;s->jala251_41=jala;return true;
}
bool GrowNativeSourceBigSunNut251_41(Plant*p)
{
 if(!SourceSunNut251Host41(p))return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 auto*d=GetNativePlantData(p);auto*s=EditNativeRollingActor269State(p);
 const int count=FusionRollingActor269DamageSum(d->sourceAttributeCount41,1);
 if(count<1)return false;
 const float scale=s->sourceScale251_41+.1f*std::exp(s->sourceScale251_41*-2.f);
 const float addition=(std::max)(60.f,std::exp(float(count-1)*-.3f)*600.f);
 const int damage=FusionRollingActor269DamageSum(d->sourceAttack41.damage,int(addition));
 // The existing source damage transport admits nonnegative I32. Do not
 // silently saturate the source unchecked addition at that capability edge.
 if(damage<0||!std::isfinite(scale))return false;
 SourceAttributeClock41 clock;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,1.f,clock))return false;
 d->sourceAttribute41=clock;s->sourceScale251_41=scale;
 // Actual AdjustPositionY(GetPlantPosition(...).y): the native ground/shadow
 // anchor already represents that committed cell. X/root-motion is retained.
 d->sourceAttributeCount41=count;d->sourceAttack41.damage=damage;
 d->animationSpeed=(std::max)(1.f,2.f-float(count)*.1f);return true;
}
