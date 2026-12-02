namespace {
bool BedRock132ScalePlan41(Zombie*z,SourceZombieHealthScale41&out)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||!std::isfinite(d->health)||std::trunc(d->health)!=d->health||
  double(d->health)<-9223372036854775808.||double(d->health)>=9223372036854775808.)return false;
 const SourceZombieHealthScale41 before{int64_t(d->health),z->mBodyMaxHealth,z->mHelmHealth,z->mHelmMaxHealth,z->mShieldHealth,z->mShieldMaxHealth};
 return TrySourceZombieHealthScale41(before,.01f,out)&&out.maximum>=0&&out.maximum<=(std::numeric_limits<int>::max)();
}
bool UpdateBedRock13241(Zombie*z,NativeExtendedZombie313State&s)
{
 if(s.attributeCountdown>0){s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.01f);
  if(s.attributeCountdown==0&&!TurnNativeSourceSnowZombie41(z))return false;}
 if(!(z->mBoard->mMainCounter&1)&&s.attributeCountdown>0){float x=0,y=0;if(!NativeSourcePoint313(z,"Shadow",x,y))return false;
  if(int((x+5.6f)/1.35f)<=z->mBoard->GetColumnCount()/2-1)s.attributeCountdown=.01f;}
 return true;
}
bool BedRock132Death41(Zombie*z,const NativeExtendedZombie313Hooks&h)
{
 float x=0,y=0;if(!NativeSourcePoint313(z,"Shadow",x,y))return false;
 if(int((x+5.6f)/1.35f)>z->mBoard->GetColumnCount())return true; // Includes actual source col10.
 if(!CanCreateNativeDroppedCard269(z->mBoard,245,0)||!CanCreateNativeDroppedCard269(z->mBoard,256,0))return false;
 SmallDirect41Lifetime owner(z);float px=0,py=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",px,py))return false;
 const float draw=h.randomFloat(owner.b,0.f,1.f);if(!std::isfinite(draw)||draw<0||draw>1)return false;
 return CreateNativeDroppedCard269(owner.b,draw<.25f?245:256,0,px,py-.5f*float(GetNativeFusionPixelsY(owner.b)),true)!=nullptr;
}
}
bool ApplyNativeBedRock132MindControl41(Zombie*z,int level)
{
 if(!Host(z)||Kind(z)!=132||!FusionUsesSource41Zombie(132))return false;SourceZombieHealthScale41 next;
 if(!BedRock132ScalePlan41(z,next))return false;SmallDirect41Lifetime owner(z);
 // The subclass always executes its postwork after Base, including the
 // Base AlreadyMC/status1 return. Base alone owns loot/facing/FX conversion.
 if(!ApplyNativeSourceBaseMindControl313(z,level))return false;z=owner.Get();if(!z)return true;
 if(!BedRock132ScalePlan41(z,next))return false;auto*d=GetNativeSourceZombieData(z);auto*s=EditNativeExtendedZombie313(z);if(!d||!s)return false;
 d->health=float(next.health);z->mBodyHealth=NativeSourceZombieLivenessHealth(d->health);z->mBodyMaxHealth=int(next.maximum);
 z->mHelmHealth=next.first;z->mHelmMaxHealth=next.firstMaximum;z->mShieldHealth=next.second;z->mShieldMaxHealth=next.secondMaximum;
 s->attackDamage=std::bit_cast<int32_t>(uint32_t(s->attackDamage)*uint32_t(10)); // Exact unchecked source I32.
 return true; // Source trailing UpdateHealthText only; canonical HP/attack already expose these writes.
}
