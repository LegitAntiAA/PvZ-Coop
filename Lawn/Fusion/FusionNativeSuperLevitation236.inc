// Actual SuperLevatation236, a direct Zombie descendant. Shared245 overlap,
// captured generation and terminal lifecycle; independent GetPlant/AnimShoot.
namespace {
bool LevitationPickaxeStar41(uint16_t kind)
{switch(kind){case 219:case 976:case 1095:case 3500:case 3501:case 3502:return true;default:return false;}} // Actual category21.
bool Levitation236GetPlant41(Zombie*z,Plant*&out)
{
 out=nullptr;float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
 const float py=float(GetNativeFusionPixelsY(z->mBoard)),px=float(kFusionBasePixelsX);
 const float centerY=y-.5f*py;bool bestPumpkin=false,bestFlying=false,bestPot=false;float bestDistance=0;
 Plant*p=nullptr;
 while(z->mBoard->IteratePlants(p)){
  const auto*d=GetNativePlantData(p);if(!d||p->mDead||!p->mIsOnBoard||LevitationPickaxeStar41(d->kind)||!LevitationPlantCircle41(p,x,centerY,4))continue;
  uint32_t tags=0;float tx=0,ty=0;if(!TryGetNativeSourcePlantTags41(p,tags)||!GetNativeSourcePlantNodePoint(p,"Shadow",tx,ty))return false;
  const bool pumpkin=(tags&Source41Generated::Tag41_pumpkinPlant)!=0,flying=(tags&Source41Generated::Tag41_flyingPlant)!=0,pot=(tags&Source41Generated::Tag41_potPlant)!=0;
  const float dx=(tx-x)/px,dy=(ty-y)/py,distance=float(std::sqrt(double(dx*dx+dy*dy)));
  // Source OrderBy pumpkin; ThenBy flying; ThenBy pot; ThenBy Vector2.Distance.
  // Ordinary source worlds bind TravelDebuff22=false. No same-row filter.
  if(!out||pumpkin<bestPumpkin||(pumpkin==bestPumpkin&&(flying<bestFlying||(flying==bestFlying&&(pot<bestPot||(pot==bestPot&&distance<bestDistance)))))){
   out=p;bestPumpkin=pumpkin;bestFlying=flying;bestPot=pot;bestDistance=distance;}
 }
 return true;
}
void Levitation236Flash41(Plant*p)
{
 // Source FlashOnce writes lightCountDown=.2, separate from flashCountDown.
 // Native highlight is its cosmetic adapter; alwaysLightUp remains cosmetic.
 p->mEatenFlashCountdown=(std::max)(p->mEatenFlashCountdown,20);
}
bool Levitation236Hit41(Zombie*z,Plant*p,int damage)
{
 SmallDirect41Lifetime owner(z);LevitationPlant41Ref target(p);const bool friendly=z->mMindControlled;
 if(friendly){if(!RecoverNativeSourcePlantTyped41(p,damage,0))return false;}
 else ApplyNativeSourcePlantDamage(p,damage,0);
 if(owner.Same())if((p=target.Get(owner)))Levitation236Flash41(p);return true;
}
bool Levitation236Attribute41(Zombie*z)
{
 Plant*p=nullptr;if(!Levitation236GetPlant41(z,p))return false;if(!p)return true;
 auto*s=EditNativeExtendedZombie313(z);auto*g=EditNativeSourceGraph313(z);if(!s||!g||!g->initialized||g->failed)return false;
 s->isThrow=true;g->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot);
 return LawnNet::NetPlaySourceSound284(z->mApp,127,.4f,1.f);
}
bool Levitation236Fixed41(Zombie*z,const NativeExtendedZombie313Hooks&h)
{
 SmallDirect41Lifetime owner(z);float x=0,y=0;if(!NativeSourcePoint313(z,"Shadow",x,y))return false;
 // Exact Lawnf.GetColumnFromX/Mouse source arithmetic; no native clamped mouse.
 const int column=int((x+5.6f)/1.35f);std::vector<LevitationPlant41Ref>targets;Plant*p=nullptr;
 while(owner.b->IteratePlants(p)){
  const auto*d=GetNativePlantData(p);if(!d||p->mDead||!p->mIsOnBoard||!NativeSourcePlantListed41(p)||p->mRow!=z->mRow||p->mPlantCol!=column||LevitationPickaxeStar41(d->kind))continue;
  targets.emplace_back(p);
 }
 // Source disables ParticleSystem emission and returns here when empty.
 // The retained ParticleSystem/emission itself is explicitly cosmetic-deferred.
 if(targets.empty())return true;
 for(const auto&ref:targets){z=owner.Get();if(!z)return true;if((p=ref.Get(owner)))if(!Levitation236Hit41(z,p,10))return false;}
 z=owner.Get();if(!z)return true;NativeExtendedZombie313Input input;if(!h.input(z,input)||!NativeSourcePoint313(z,"Shadow",x,y))return false;
 const float desired=float(column)*1.35f-4.8f,step=input.sourceSpeed*.6f*.02f;
 const float delta=desired-x,next=std::abs(delta)<=step?desired:x+(delta<0?-step:step);
 return SetNativeSourceAxis313(z,next,y);
}
bool UpdateLevitation236(Zombie*z,NativeExtendedZombie313State&s,const NativeExtendedZombie313Hooks&h)
{
 NativeClockOnlyZombieClear309(z);SmallDirect41Lifetime owner(z);
 if(s.attributeCountdown>0){s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.01f);
  if(s.attributeCountdown==0){if(!Levitation236Attribute41(z))return false;z=owner.Get();if(!z)return true;EditNativeExtendedZombie313(z)->attributeCountdown=2.f;}}
 return (owner.b->mMainCounter&1)||Levitation236Fixed41(z,h);
}
}
bool CanShootNativeSuperLevitation236(Zombie*z,std::string*e)
{
 if(!Host(z)||Kind(z)!=236)return false;Plant*p=nullptr;
 return LawnNet::NetSourceSound284Ready(z->mApp,128)&&Levitation236GetPlant41(z,p);
}
bool ShootNativeSuperLevitation236(Zombie*z)
{
 if(!Host(z)||Kind(z)!=236)return false;SmallDirect41Lifetime owner(z);Plant*p=nullptr;
 // Actual AnimShoot re-runs GetPlant. The earlier Attribute target is never
 // kept as a stale damage lease or replaced by an arbitrary same-cell target.
 if(!Levitation236GetPlant41(z,p))return false;
 if(!p){EditNativeExtendedZombie313(z)->isThrow=false;return true;}
 const LevitationPlant41Ref target(p);const int damage=GetNativeSourceZombieBiteDamage(z,300);
 if(!LawnNet::NetPlaySourceSound284(owner.app,128,.3f,1.f))return false;
 z=owner.Get();if(!z)return true;p=target.Get(owner);return !p||Levitation236Hit41(z,p,damage);
 // Source cloned LineRenderer/LaserFade and particle sorting are explicitly
 // cosmetic-deferred. Actual primary damage/recovery and shoot node are real.
}
