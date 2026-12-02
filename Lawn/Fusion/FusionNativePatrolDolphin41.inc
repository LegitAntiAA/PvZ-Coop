namespace {
bool PatrolDolphin41CanAttack(const Zombie*z)
{
 if(!z||!z->mHasHead)return false;
 return Kind(z)==61?!NativeSource41ZombieHasFirstArmor(z):
  int64_t(z->mHelmHealth)<=int64_t(z->mHelmMaxHealth)*2/3;
}
bool RotatePatrolDolphin41Root(Zombie*z,bool right)
{
 if(NativeSourceFacingRight41(z)==right)return true;
 float beforeX=0,beforeY=0,afterX=0,afterY=0;
 if(!GetNativeSourceZombie269NodePoint(z,"",beforeX,beforeY)||!SetNativeSourceFacing41(z,right)||
    !GetNativeSourceZombie269NodePoint(z,"",afterX,afterY))return false;
 // FixedUpdate sets the actual root Quaternion. Native projection normally
 // anchors Shadow; compensate that projection so this genuine root pivot
 // stays fixed and the asymmetric Shadow moves exactly with the Y rotation.
 const float next=z->mPosX+beforeX-afterX;if(!std::isfinite(next))return false;
 z->mPosX=next;z->mX=int(next);NativeClockOnlyZombieClear309(z);return true;
}
bool UpdatePatrolDolphin41(Zombie*z,NativeExtendedZombie313State&s,const NativeExtendedZombie313Hooks&h)
{
 // Both source FixedUpdate overrides run at Physics2D50Hz after base FixedUpdate.
 // Base contact is sampled each native tick by this owning controller below.
 if(!(z->mBoard->mMainCounter&1)&&!z->mMindControlled)
 {
  float x=0,y=0;if(!NativeSourcePoint313(z,"Shadow",x,y)||!std::isfinite((x+5.6f)/1.35f))return false;
  const float raw=(x+5.6f)/1.35f;if(raw<float(INT_MIN)||raw>=float(INT_MAX))return false;
  const int column=int(raw);const bool old=s.rootFlip;
  if(column<=1||column>=9)
  {
   const bool right=column<=1;if(!RotatePatrolDolphin41Root(z,right))return false;
   if(Kind(z)==61&&old!=right&&NativeSource41ZombieHasFirstArmor(z))
   {
    // Actual source restores FIRST armor only while its object still exists.
    // No body heal, replacement helmet factory, or third-party revival occurs.
    z->mHelmHealth=z->mHelmMaxHealth;
    if(!RefreshNativeSourceFirstArmorBroken41(z))return false;
   }
  }
 }
 SmallDirect41Lifetime owner(z);
 if(Kind(z)==134&&!(owner.b->mMainCounter&1))
 {
  std::vector<NativeExtendedZombie313Ref> hits;if(!h.bodyContacts(z,hits))return false;
  for(const auto& hit:hits)
  {
   if(hit.zombie)continue;auto*p=owner.b->mPlants.DataArrayTryToGet(hit.localUID);uint32_t tags=0;
   if(!p||p->mDead||!p->mIsOnBoard||p->mRow!=z->mRow)continue;
   if(!TryGetNativeSourcePlantTags41(p,tags))return false;if(tags&1u)continue;
   // Actual TallNutFootballDolphin.OnTriggerStay: Effect108 duration5, value1.
   // Includes its controlled state; allegiance does not disable this callback.
   if(!SetNativeSourcePlantWet41(p,5.f))return false;z=owner.Get();if(!z)return true;
  }
 }
 if(s.sourceStatus==0&&!s.beforeDying&&PatrolDolphin41CanAttack(z))
 {bool attacking=false;if(!h.baseContact(z,attacking))return false;z=owner.Get();if(!z)return true;z->mIsEating=attacking;}
 else NativeClockOnlyZombieClear309(z);
 return true;
}
}
