namespace {
bool Levitation53Authority41(Zombie*z)
{return Host(z)&&Kind(z)==53&&FusionUsesSource41Zombie(53)&&NativeSourceDamage41WorldSupported(z->mBoard);}
}
bool ApplyNativeLevitation53Body41(Zombie*z,int damage)
{
 if(!Levitation53Authority41(z)||damage<0)return false;auto*d=GetNativeSourceZombieData(z);auto*s=EditNativeExtendedZombie313(z);
 if(!d||!s||!std::isfinite(d->health))return false;const int64_t hp=int64_t(d->health)-damage,max=z->mBodyMaxHealth;
 if(double(hp)<-2147483648.||double(hp)>=2147483648.)return false;
 d->health=float(hp);z->mBodyHealth=NativeSourceZombieLivenessHealth(d->health);
 // Source6A51C0 has a genuine no-write tie at exact integral max/3:
 // Core.Lawnf.ValueBetween is min<value<=max, and its final F32 test is <.
 if(hp>(max+max)/3)s->bodyStage=0;
 if(float(hp)>float(max/3)&&float(hp)<=float((max+max)/3))s->bodyStage=1;
 if(float(hp)<float(max)/3.f)s->bodyStage=2;
 return true;
}
bool NativeLevitation53AnimatorMove41(Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||d->kind!=53||!FusionUsesSource41Zombie(53))return true;
 if(!Levitation53Authority41(z))return false;auto*s=EditNativeExtendedZombie313(z);if(!s)return false;
 // Actual6A5990 runs AFTER Base.OnAnimatorMove, including a zero-rate frame.
 const volatile float decay=.01f*.1f;const volatile float next=s->uniqueSpeed-decay;
 s->uniqueSpeed=next;if(s->uniqueSpeed< -1.f)s->uniqueSpeed=-1.f;return UpdateNativeDisablePlant53_41(z);
}
bool DestroyNativeLevitation53_41(Zombie*z)
{
 if(!Levitation53Authority41(z))return false;SmallDirect41Lifetime owner(z);
 if(!LawnNet::NetPlaySourceSound284(owner.app,43,.5f))return false;
 // Source CreateParticle34 at Shadow+(0,.5), its detached sprite/PS, is
 // explicitly cosmetic deferred. No unrelated ParticleManager asset alias.
 z=owner.Get();return !z||RetireNativeSourceZombie313(z,2);
}
bool HandleNativeLevitation53Edge41(Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||d->kind!=53||!FusionUsesSource41Zombie(53))return false;
 if(!Levitation53Authority41(z)||z->mBoard->mPaused||z->mApp->mGameScene!=SCENE_PLAYING)return true;
 const auto*s=GetNativeExtendedZombie313(z);if(!s||s->sourceStatus==1)return true;
 float x=0,y=0,low=0,high=0,top=0;if(!NativeSourcePoint313(z,"Shadow",x,y)||!NativeSourceBounds313(z->mBoard,low,high,top))return true;
 if(x<=high&&x>=low)return true;SmallDirect41Lifetime owner(z);
 if(x>high){
  // Source OverRangeDie6A59F0 creates these THREE actual hostile types, even
  // when this actor is mind-controlled. Water-invalid attempts remain null.
  std::vector<uint16_t> roots;
  for(uint16_t kind:{uint16_t(51),uint16_t(49),uint16_t(50)}){uint16_t emitted=kind;
   if(ResolveFusionSourceRandom41DirectKind(kind,owner.b->mPlantRow[z->mRow]==PLANTROW_POOL,emitted))roots.push_back(emitted);}
  FusionSourceDeathBudget319 peak;
  if(!EnsureNativeSourceZombieClosure280(owner.b,roots)||!GetNativeSourceZombieBirthBudget319(owner.b,roots,peak)||!CanAllocateNativeSourceBudget319(owner.b,peak)){
   if(auto*state=EditNativeExtendedZombie313(z))state->failed=true;return true;}
  for(auto kind:roots){z=owner.Get();if(!z)return true;NativeSourceZombieSpawnRequest request;request.kind=kind;request.row=z->mRow;request.fromWave=0;
   // The genuine shared source factory's ordinary sentinel is9.9; no parent,
   // no friendly/effect inheritance, no replacement of source-terrain null.
   if(!SpawnNativeSourceZombie(owner.b,request)){if((z=owner.Get()))if(auto*state=EditNativeExtendedZombie313(z))state->failed=true;return true;}}
 }
 z=owner.Get();if(z)(void)RetireNativeSourceZombie313(z,2);return true;
}
