namespace {
bool HorseRider41Kind(uint16_t k){return k==70||k==251||k==252;}
uint8_t HorseCrack41(float health,int maximum)
{const float full=float(maximum),third=full/3.f,upper=(full+full)/3.f;return health>upper?0:health>third?1:2;}
bool HorseRiderPlaying41(Zombie*z)
{return HorseAuthority41(z)&&HorseRider41Kind(Kind(z))&&!z->mBoard->mPaused&&z->mApp->mGameScene==SCENE_PLAYING;}
bool HorseRiderBirthsReady41(Zombie*z,bool flag)
{
 if(z->mMindControlled)return true;std::vector<uint16_t>children;
 if(flag){if(Kind(z)==251)return true;const uint16_t child=Kind(z)==252?251:69;for(int row=0;row<GetNativeFusionRowCount(z->mBoard);++row)
   if(z->mBoard->mPlantRow[row]!=PLANTROW_POOL)children.push_back(child);}
 else children.push_back(Kind(z)==251?303:225);
 return children.empty()||CanAllocateNativeSourceZombieBatch280(z->mBoard,children);
}
bool HorseRiderCurse41(Zombie*z,const NativeEternal41Contact&ref,bool returnedPlant)
{
 if(!returnedPlant||Kind(z)==70)return true;SmallDirect41Lifetime owner(z);auto*p=HorsePlant41(owner,ref);if(!p)return true;
 auto*s=EditNativeExtendedZombie313(z);if(!s)return false;float percent=1.f;
 if(Kind(z)==251&&s->sourceStatus==43){auto*g=EditNativeSourceGraph313(z);if(!g)return false;
  g->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Crash);s->sourceStatus=0;percent=5.f;
  // Source TravelDebuff40 adds an area branch. Ordinary world has no travel
  // debuffs; keep this actor's exact single-plant five-percent call.
 }
 return SetNativeSourcePlantCurse41(p,percent,false);
}
bool UpdateHorseRider41(Zombie*z,NativeExtendedZombie313State&s)
{
 SmallDirect41Lifetime owner(z);
 if(s.attributeCountdown>0){s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.01f);
  if(s.attributeCountdown==0){s.attributeCountdown=1.5f;
   const auto*row=GetNativeZombieGarlicData(z);if(Kind(z)!=251&&s.sourceStatus!=1&&!s.beforeDying&&!(row&&row->phase==GarlicActionPhase::Moving))
    EditNativeSourceGraph313(z)->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot);}}
 if((owner.b->mMainCounter&1)||!GeneratedKernel41GroundStatus(s.sourceStatus))return true;
 std::vector<NativeEternal41Contact>contacts;if(!CaptureNativeSourceCrashContacts41(z,contacts))return false;
 for(const auto&ref:contacts){z=owner.Get();if(!z)return true;bool plant=false;
  if(!ApplyNativeSourceBaseCrashContact41(z,ref,1.f,plant))return false;z=owner.Get();if(!z)return true;
  if(!HorseRiderCurse41(z,ref,plant))return false;}
 return true;
}
bool HorseRiderFlag41(Zombie*z)
{
 if(z->mMindControlled)return true;if(!HorseRiderBirthsReady41(z,true))return false;SmallDirect41Lifetime owner(z);
 const uint16_t child=Kind(z)==252?251:69;
 for(int row=0;row<GetNativeFusionRowCount(owner.b);++row){if(owner.b->mPlantRow[row]==PLANTROW_POOL)continue;
  z=owner.Get();if(!z)return true;float land=0;if(!NativeSourceRowLandY313(owner.b,9.9f,row,land))return false;
  auto*born=SpawnNativeExtendedZombieAtAxis313(owner.b,child,row,9.9f,land,false);if(!owner.Same())return true;if(!born)return false;
  z=owner.Get();if(!z)return true;if(child==69&&!BindNativeSourceHorse69Captain41(born,z))return false;}
 return true;
}
bool HorseRiderShot41(Zombie*z)
{
 auto*s=EditNativeExtendedZombie313(z);const auto*row=GetNativeZombieGarlicData(z);
 if(!s)return false;if(s->sourceStatus==1||s->beforeDying||(row&&row->phase==GarlicActionPhase::Moving))return true;
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Zombie/GatlingPea_head/Shoot",x,y))return false;
 const bool right=NativeSourceFacingRight41(z);x+=(right?.4f:-.4f)*float(kFusionBasePixelsX);
 if(!CreateNativeSourceHorseIron11(z->mBoard,z->mRow,x,y,80,right?0:6,!z->mMindControlled))return false;
 return LawnNet::NetPlaySourceSound284(z->mApp,uint16_t(RandRangeInt(3,4)),.5f);
}
bool HorseRiderRevive41(Zombie*z)
{
 SmallDirect41Lifetime owner(z);if(!HorseRiderBirthsReady41(z,false))return false;
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Zombie",x,y))return false;
 // Actual ParticleManager121 at first root child+(0,.5), source material
 // replay is explicitly cosmetic-deferred. Retain the real sound/shake.
 GetNativeExtendedZombie313Hooks().shake(owner.b,.15f);if(!LawnNet::NetPlaySourceSound284(owner.app,40,.5f))return false;
 if(!z->mMindControlled){float sx=0,sy=0,land=0;if(!NativeSourcePoint313(z,"Zombie",sx,sy)||!NativeSourceRowLandY313(owner.b,sx,z->mRow,land))return false;
  const uint16_t kind=Kind(z),child=kind==251?303:225;const int maximum=kind==70?1800:z->mBodyMaxHealth;
  auto*born=SpawnNativeExtendedZombieAtAxis313(owner.b,child,z->mRow,sx,land,false);if(!owner.Same())return true;if(!born)return false;
  auto*d=GetNativeSourceZombieData(born);if(!d)return false;d->health=float(maximum);born->mBodyMaxHealth=maximum;born->mBodyHealth=maximum;
  if(kind==70){born->mHelmHealth=1;if(!ApplyNativeSourceTypedDamage41(born,0,1,-1,false))return false;}}
 z=owner.Get();if(!z)return true;EditNativeExtendedZombie313(z)->sourceStatus=0;
 return RetireNativeSourceZombie313(z,2); // Explicit BaseDie2 skips this virtual Die0 override.
}
bool HorseRiderEvent41(Zombie*z,FusionSourceGraph313Event event)
{
 if(event==FusionSourceGraph313Event::HorseFlagUp41)return HorseRiderFlag41(z);
 if(event==FusionSourceGraph313Event::HorseRevive41)return HorseRiderRevive41(z);
 if(event==FusionSourceGraph313Event::HorseMountGone41){float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
  return SpawnNativeNpc41Effect(z->mBoard,11,x,y-.5f*float(GetNativeFusionPixelsY(z->mBoard)),z->mRenderOrder+1,true)!=nullptr;}
 if(event==FusionSourceGraph313Event::Shoot)return HorseRiderShot41(z);
 if(event==FusionSourceGraph313Event::Destroy)return BeginNativeSourceHorseFade41(z);
 return false;
}
}
bool ApplyNativeSourceHorseRiderBody41(Zombie*z,int damage)
{
 if(!HorseAuthority41(z)||!HorseRider41Kind(Kind(z))||damage<0)return false;auto*d=GetNativeSourceZombieData(z);auto*s=EditNativeExtendedZombie313(z);
 if(!d||!s)return false;auto&next=GetNativeContext(z->mBoard)->nextZombies343.at(z->mBoard->mZombies.DataArrayGetID(z));
 const float health=d->health-float(damage);if(!std::isfinite(health))return false;
 if(!next.horseSummoned41&&health<float(z->mBodyMaxHealth/2)&&!HorseRiderBirthsReady41(z,true))return false;
 d->health=health;z->mBodyHealth=NativeSourceZombieLivenessHealth(health);if(Kind(z)==70)s->bodyStage=HorseCrack41(health,z->mBodyMaxHealth);
 if(!next.horseSummoned41&&health<float(z->mBodyMaxHealth/2)){next.horseSummoned41=true;
  // Own251 controller has no flagup/shoot parameter. Unity's ignored
  // SetTrigger never invents a flag-up state or inherited69 summon callback.
  if(Kind(z)!=251)EditNativeSourceGraph313(z)->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Throw);}
 return true; // Actual override omits every Base head/arm/beforeDying callback.
}
bool ApplyNativeSourceHorseRiderArmor41(Zombie*z,int damage,int&remaining)
{
 if(!HorseAuthority41(z)||!HorseRider41Kind(Kind(z)))return false;
 auto*s=EditNativeExtendedZombie313(z);auto*d=GetNativeSourceZombieData(z);if(!s||!d||damage<0)return false;
 const int hp=z->mShieldHealth;
 if(damage>=hp){if(!HorseRiderBirthsReady41(z,false))return false;if(!LawnNet::NetPlaySourceSound284(z->mApp,142,.5f))return false;
  // SetBool(revive,true), clear the real reference/type, bodyHP0. The source
  // does NOT destroy this GameObject; its own hit clip controls its visuals.
  d->health=0;z->mBodyHealth=1;z->mShieldHealth=0;z->mShieldType=SHIELDTYPE_NONE;z->mHasObject=false;
  if(!CommitNativeSource41ArmorEvent(z,FusionSource41ArmorEvent::SecondRemoved))return false;
  remaining=damage-hp;return true;}
 z->mShieldHealth=hp-damage;s->secondArmorStage343=HorseCrack41(float(z->mShieldHealth),z->mShieldMaxHealth);remaining=0;return true;
}
bool ApplyNativeSourceHorseRiderDie41(Zombie*z,int&reason,bool&consumed)
{
 consumed=false;if(!HorseAuthority41(z)||!HorseRider41Kind(Kind(z)))return true;
 if(reason!=0)return true;auto*s=EditNativeExtendedZombie313(z);auto*g=EditNativeSourceGraph313(z);if(!s||!g)return false;
 if(s->sourceStatus==1){consumed=true;return true;}
 if(z->mMindControlled){reason=2;return true;}
 if(!HorseRiderBirthsReady41(z,false))return false;
 s->sourceStatus=1;g->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Die);
 z->mZombiePhase=PHASE_ZOMBIE_DYING;z->mIsEating=false;consumed=true;return true;
}
bool NativeSourceHorseRiderDefersBase41(const Zombie*z)
{
 if(NativeUltimateHorseDefersBase41(z))return true;
 const auto*d=GetNativeSourceZombieData(z);if(!d||!HorseRider41Kind(d->kind)||!FusionUsesSource41Zombie(d->kind)||!IsNativeSourceWorld313(z->mBoard))return false;
 const auto*s=GetNativeExtendedZombie313(z);const auto*c=GetNativeContext(z->mBoard);
 return s&&c&&s->sourceStatus==1&&!c->sourceDeathPoints313.contains(z->mBoard->mZombies.DataArrayGetID(const_cast<Zombie*>(z)));
}
