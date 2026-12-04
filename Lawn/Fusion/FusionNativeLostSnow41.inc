namespace {
bool LostSnow41Alive(Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return z&&!z->mDead&&d&&!d->beforeDying&&GetNativeFusionZombieStatus(z)!=1&&d->health>0;}
bool LostSnow41Event(Zombie*z,FusionSourceGraph313Event ev,const NativeExtendedZombie313Hooks&h)
{
 if(ev==FusionSourceGraph313Event::Land){auto*s=EditNativeExtendedZombie313(z);if(!s)return false;s->sourceStatus=0;return true;}
 if(ev==FusionSourceGraph313Event::Bite){const auto kind=Kind(z);Owner owner(z);if(!NativeSourcePickaxeBite41(z))return false;if(kind==95)if((z=owner.Get()))h.sound(z,74,.5f);return true;}return false;
}
bool UpdateLostSnow41(Zombie*z,NativeExtendedZombie313State&s,const NativeExtendedZombie313Hooks&h)
{
 if(s.sourceStatus==1)return true;auto*c=GetNativeContext(z->mBoard);auto i=c->nextZombies343.find(GetNativeSourceZombieData(z)->instanceToken);if(i==c->nextZombies343.end())return false;
 auto&v=i->second;
 if(v.lostBreakTicks41&&!--v.lostBreakTicks41){const auto phase=v.lostBreakPhase41;v.lostBreakPhase41=0;
  const auto kind=Kind(z);Owner owner(z);
  // The actual recovery clears IsBroken before its IsAlive/Animator calls.
  if(kind==96&&phase==2)GetNativeSourceZombieData(z)->sourceLostBroken41=false;
  if(LostSnow41Alive(z)){const char*state=kind==95?"walk":phase==1?"walk2":"walk";if(!PlayNativeSourceGraph313(z,*h.graph.stateFor(z),0,state,0,h.graph))return false;
   z=owner.Get();if(!z)return true;
   if(kind==96&&phase==2)h.graph.stateFor(z)->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::LostSnowGreen96_41);}
  if(kind==96&&phase==1&&!z->mMindControlled){auto&next=GetNativeContext(z->mBoard)->nextZombies343.at(GetNativeSourceZombieData(z)->instanceToken);next.lostBreakPhase41=2;next.lostBreakTicks41=600;}}
 if(!LostSnow41Alive(z))return true;
 if(Kind(z)==95&&s.sourceStatus==43){std::vector<NativeExtendedZombie313Ref>hits;if(!h.bodyContacts(z,hits))return false;Owner owner(z);for(const auto&hit:hits){bool reacted=false;if(!h.eatContact(z,hit,reacted))return false;z=owner.Get();if(!z)return true;
   if(!hit.zombie&&NativeSourceSnowMap41Present(z->mBoard)){
    auto*p=z->mBoard->mPlants.DataArrayTryToGet(hit.localUID);const auto*d=GetNativePlantData(p);
    // LostPenguin.OnTriggerStay checks actual isCrashed(+21A), not invincibility.
    if(p&&d&&(d->crushFlags366&2)&&!SourcePlantwalkerSnowExcluded41(d->kind))if(!StartNativeSourceBigSnow41(z->mBoard))return false;
   }
  }return true;}
 bool attacking=false;if(!h.baseContact(z,attacking))return false;z->mIsEating=attacking;return true;
}
}
bool HasNativeSourceBreakdown41(const Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return d&&(FusionLostSnow41Kind(d->kind)||FusionLostMachine41SignalKind(d->kind))&&d->sourceLostBroken41;}
bool SetNativeSourceBreakdown41(Zombie*z)
{
 if(FusionLostMachine41SignalKind(Kind(z)))return BreakDownNativeSourceLostMachine41(z);
 if(!Host(z)||!FusionLostSnow41Kind(Kind(z)))return false;auto*d=GetNativeSourceZombieData(z);if(d->sourceLostBroken41||!LostSnow41Alive(z))return true;
 auto*c=GetNativeContext(z->mBoard);auto i=c->nextZombies343.find(d->instanceToken);if(i==c->nextZombies343.end())return false;const auto&h=GetNativeExtendedZombie313Hooks();auto*s=EditNativeExtendedZombie313(z);if(!s)return false;
 d->sourceLostBroken41=true;if(Kind(z)==95)s->sourceStatus=0;i->second.lostBreakTicks41=401;i->second.lostBreakPhase41=1;Owner owner(z);h.sound(z,64,.5f);
 z=owner.Get();if(!z)return true;
 if(!PlayNativeSourceGraph313(z,*h.graph.stateFor(z),0,"idle",0,h.graph))return false;
 z=owner.Get();if(!z)return true;
 if(Kind(z)==96)h.graph.stateFor(z)->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::LostSnowBlue96_41);
 return true;
}
