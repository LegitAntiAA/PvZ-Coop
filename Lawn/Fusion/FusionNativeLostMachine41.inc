// Actual LostMachine92/93/94/99. Included in the existing Extended347 TU.
namespace {
NativeNextZombie343State* LostMachineState41(Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);auto*c=z?GetNativeContext(z->mBoard):nullptr;
 if(!d||!c||!FusionLostMachine41Kind(d->kind))return nullptr;
 auto it=c->nextZombies343.find(d->instanceToken);return it==c->nextZombies343.end()?nullptr:&it->second;
}
bool LostMachineArmorEntry12_41(Zombie*z,float value)
{
 auto*next=LostMachineState41(z);const auto*d=GetNativeSourceZombieData(z);if(!next||!d)return false;
 float entry=0,total=0;
 if(!TrySourceZombieArmorEntry41(d->sourceArmor41,next->machineArmor12_41,value,false,0,entry,total)||!SetNativeSourceArmor41(z,total))return false;
 next=LostMachineState41(z);if(!next)return false;next->machineArmor12_41=entry;return true;
}
bool LostMachineStart41(Zombie*z)
{
 auto*next=LostMachineState41(z);if(!next)return false;if(next->machineStarted41)return true;
 next->machineStarted41=true;next->machineListening41=true; // Actual Start registers20 before either random branch.
 if(GetNativeSourceZombieData(z)->sourceSecondArmorPresent41&&!LostMachineArmorEntry12_41(z,400.f))return false;
 SmallDirect41Lifetime owner(z);const auto&h=GetNativeExtendedZombie313Hooks();
 const int first=h.randomInt(z->mBoard,0,3);if(first<0||first>=3)return false;
 if(first==0){if(!ApplyNativeSourceLostMachineBigSnow41(z))return false;if(!(z=owner.Get()))return true;
  const int second=h.randomInt(z->mBoard,0,3);if(second<0||second>=3)return false;
  if(second==0&&!ApplyNativeSourceLostMachineBigSnow41(z))return false;}
 return true;
}
bool UpdateLostMachine41(Zombie*z,NativeExtendedZombie313State&s)
{
 auto*next=LostMachineState41(z);if(!next)return false;const int frame=z->mBoard->mMainCounter;
 if(next->machineArmorResetFrame41>=0&&next->machineArmorResetFrame41!=frame){
  next->machineArmorResetFrame41=-1;if(!LostMachineArmorEntry12_41(z,0.f))return false;}
 // OnBreakDown uses cancellation-on-destroy, one Yield, then Delay4000ms.
 // Frozen animation does not stop these independent UniTask world clocks.
 if(next->machineBreakPhase41==1&&next->machineBreakFrame41!=frame){
  next->machineBreakPhase41=2;next->machineBreakSeconds41=0;
  // Actual ParticleManager165 is a separate, explicitly deferred cosmetic.
 }else if(next->machineBreakPhase41==2){
  next->machineBreakSeconds41+=.01f;
  if(next->machineBreakSeconds41>=4.f){next->machineBreakPhase41=0;
   if(GeneratedKernel41GroundStatus(s.sourceStatus)){
    const auto&h=GetNativeExtendedZombie313Hooks();auto*g=h.graph.stateFor(z);
    if(!g||!CrossFadeNativeSourceGraph313(z,*g,0,"walk",.2f,h.graph))return false;}}
 }
 if(Kind(z)==99){
  if(s.attributeCountdown>0)s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.01f);
  if(s.attributeCountdown==0){s.attributeCountdown=1.5f;
   if(!GetNativeSourceZombieData(z)->beforeDying&&!GetNativeSourceZombieData(z)->sourceLostBroken41){
    auto*g=EditNativeSourceGraph313(z);if(!g)return false;g->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot);}}
 }
 return true;
}
struct LostMachineShotPlan41 {int32_t count=0,raw=0;uint8_t way=0;float x=0,y=0;bool enemy=false,skipped=true;};
bool LostMachinePlanShot99_41(Zombie*z,LostMachineShotPlan41&out)
{
 const auto*d=GetNativeSourceZombieData(z);auto*next=LostMachineState41(z);const auto*s=GetNativeExtendedZombie313(z);
 if(!d||!next||!s)return false;if(d->beforeDying||d->sourceLostBroken41){out={};return true;}
 const int32_t count=std::bit_cast<int32_t>(uint32_t(next->machineShots99_41)+1u);
 const auto*profile=FindFusionZombieProfile(99);if(!profile)return false;
 const int32_t raw=count==3?std::bit_cast<int32_t>(uint32_t(GetNativeSourceZombieBiteDamage(z,profile->biteDamage))*2u):20;
 if(raw<0)return false; // Native typed damage has no signed healing receiver.
 const bool right=NativeSourceFacingRight41(z),enemy=!z->mMindControlled;const uint8_t way=right?0:6;
 if(count==3?!CanCreateNativeSourceLostMachineRed256(z->mBoard,z->mRow,raw,way,enemy):
    !CanCreateNativeSourceSnowBall41(z->mBoard,z->mRow,raw,way,enemy,nullptr,true))return false;
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"head/Shoot",x,y))return false;
 if(right)x+=.4f*float(kFusionBasePixelsX); // Actual left branch has NO -.4 offset.
 out={count,raw,way,x,y,enemy,false};return true;
}
bool LostMachineShoot99_41(Zombie*z)
{
 LostMachineShotPlan41 shot;if(!LostMachinePlanShot99_41(z,shot))return false;if(shot.skipped)return true;
 auto*next=LostMachineState41(z);if(!next)return false;
 const SmallDirect41Lifetime owner(z);next->machineShots99_41=shot.count==3?0:shot.count;
 auto*p=shot.count==3?CreateNativeSourceLostMachineRed256(z->mBoard,z->mRow,shot.x,shot.y,shot.raw,shot.way,shot.enemy):
  CreateNativeSourceSnowBall41(z->mBoard,z->mRow,shot.x,shot.y,shot.raw,shot.way,shot.enemy,true);
 if(!p)return false;
 if(owner.Same())LawnNet::NetPlaySourceSound284(owner.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return true;
}
bool LostMachineDestroy41(Zombie*z)
{
 const SmallDirect41Lifetime owner(z);const auto&h=GetNativeExtendedZombie313Hooks();
 // Actual92.DestoryZombie calls Base Object.Destroy FIRST. ParticleManager163
 // at captured Shadow+1 is cosmetic-deferred; no different particle substitutes.
 h.retire(z,2);if(owner.Same())LawnNet::NetPlaySourceSound284(owner.app,7,.5f,1.f);return true;
}
}
bool NativeSourceLostMachineStarted41(const Zombie*z)
{auto*next=LostMachineState41(const_cast<Zombie*>(z));return next&&next->machineStarted41;}
bool StartNativeSourceLostMachine41(Zombie*z)
{return Host(z)&&FusionLostMachine41Kind(Kind(z))&&LostMachineStart41(z);}
bool ApplyNativeSourceLostMachineBigSnow41(Zombie*z)
{
 if(!Host(z)||!FusionLostMachine41Kind(Kind(z))||z->mDead)return false;
 auto*d=GetNativeSourceZombieData(z);auto*s=EditNativeExtendedZombie313(z);if(!d||!s)return false;
 if(!GeneratedKernel41GroundStatus(s->sourceStatus))return true;
 if(d->sourceSecondArmorPresent41){
  const int32_t healed=std::bit_cast<int32_t>(uint32_t(z->mShieldHealth)+200u);
  if(healed<0)return false;z->mShieldHealth=(std::min)(healed,z->mShieldMaxHealth);}
 // Both source templates are real children of ZombieHead-tagged head. Once
 // that GameObject is destroyed, Instantiate would throw; do not make new ice.
 if(!z->mHasHead)return false;
 const int hp=SourceLostMachineIceHealth41(z->mBodyMaxHealth,d->sourceFirstArmorPresent41);
 if(hp<0||!CommitNativeSource41ArmorEvent(z,FusionSource41ArmorEvent::LostMachineIceCreated41))return false;
 z->mHelmHealth=z->mHelmMaxHealth=hp;z->mHelmType=HELMTYPE_WALLNUT;s->firstArmorStage=SourceLostMachineCrack41(hp,hp);
 // Actual firstArmorType is intentionally unchanged (normal prefab value0).
 // Own source renderer templates are used by the cosmetic native adapter;
 // instantiated clone/orphan identities have no Collider/script gameplay.
 return true;
}
bool TriggerNativeSourceBigSnow20_41(Board*b)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(b,order))return false;
 struct Listener{uint32_t uid,token;uint16_t net,kind;};std::vector<Listener>listeners;
 for(auto uid:order){auto*z=b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(z&&!z->mDead&&d&&FusionLostMachine41Kind(d->kind))if(auto*next=LostMachineState41(z);next&&next->machineListening41)
   listeners.push_back({uid,d->instanceToken,z->mNetId,d->kind});}
 if(listeners.empty())return true;auto*z=b->mZombies.DataArrayTryToGet(listeners.front().uid);const SmallDirect41Lifetime world(z);
 for(const auto&listener:listeners){if(!world.Same())return true;z=b->mZombies.DataArrayTryToGet(listener.uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||z->mDead||z->mNetId!=listener.net||!d||d->instanceToken!=listener.token||d->kind!=listener.kind)continue;
  const auto*next=LostMachineState41(z);if(next&&next->machineListening41&&!ApplyNativeSourceLostMachineBigSnow41(z))return false;}
 return true;
}
bool FallNativeSourceLostMachine41(Zombie*z)
{
 if(!Host(z)||!FusionLostMachine41Kind(Kind(z)))return false;auto*next=LostMachineState41(z);if(!next)return false;
 // Base.SecondArmorFall activates only SAF renderer/Animator. It does NOT
 // destroy or clear the actual shield reference/HP/type; the caller owns that.
 if(next->machineArmorResetFrame41<0)next->machineArmorResetFrame41=z->mBoard->mMainCounter;
 if(Kind(z)==93)GetNativeSourceZombieData(z)->sourceLostBroken41=true;return true;
}
bool NativeSourceLostMachineBodyImmune41(const Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return d&&d->kind==93&&FusionUsesSource41Zombie(93)&&d->sourceSecondArmorPresent41;}
bool ApplyNativeSourceLostMachineArmor41(Zombie*z,bool first,int damage,int&remaining)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||!FusionLostMachine41Kind(d->kind)||!FusionUsesSource41Zombie(d->kind))return false;
 remaining=0;if(!Host(z)||z->mDead||damage<0)return true;auto*s=EditNativeExtendedZombie313(z);if(!s||s->failed)return true;
 int&hp=first?z->mHelmHealth:z->mShieldHealth;const bool present=first?d->sourceFirstArmorPresent41:d->sourceSecondArmorPresent41;
 if(!present){remaining=damage;return true;}const int before=hp;
 if(damage>=before){
  if(!first&&!FallNativeSourceLostMachine41(z)){s->failed=true;return true;}
  hp=0;remaining=damage-before;
  if(first)z->mHelmType=HELMTYPE_NONE;else z->mShieldType=SHIELDTYPE_NONE;
  if(!CommitNativeSource41ArmorEvent(z,first?FusionSource41ArmorEvent::FirstRemoved:FusionSource41ArmorEvent::SecondRemoved))s->failed=true;
 }else{hp=before-damage;
  if(first){const int third=z->mHelmMaxHealth/3;const bool outer=z->mHelmMaxHealth==SourceLostMachineIceHealth41(z->mBodyMaxHealth,true);
   s->firstArmorStage=SourceLostMachineCrack41(outer&&hp>third?hp-third:hp,outer?(hp>third?z->mHelmMaxHealth-third:third):z->mHelmMaxHealth);}
  else s->secondArmorStage343=SourceLostMachineCrack41(hp,z->mShieldMaxHealth);}
 return true;
}
bool BreakDownNativeSourceLostMachine41(Zombie*z)
{
 if(!Host(z)||!FusionLostMachine41SignalKind(Kind(z)))return false;
 auto*d=GetNativeSourceZombieData(z);auto*s=EditNativeExtendedZombie313(z);auto*next=LostMachineState41(z);if(!d||!s||!next)return false;
 if(z->mDead||d->sourceLostBroken41||!GeneratedKernel41GroundStatus(s->sourceStatus))return true;
 const auto&h=GetNativeExtendedZombie313Hooks();auto*g=h.graph.stateFor(z);if(!g)return false;
 d->sourceLostBroken41=true;
 if(Kind(z)==93){int remaining=0;if(!ApplyNativeSourceLostMachineArmor41(z,false,z->mShieldHealth,remaining)||s->failed)return false;}
 else{s->sourceStatus=0;if(Kind(z)==94)s->attackDamage=50;}
 h.sound(z,64,.5f); // CreateParticle107 / ParticleManager95 are cosmetic-deferred.
 if(!CrossFadeNativeSourceGraph313(z,*g,0,"idle",.2f,h.graph))return false;
 next->machineBreakPhase41=1;next->machineBreakFrame41=z->mBoard->mMainCounter;next->machineBreakSeconds41=0;return true;
}
bool CanShootNativeSourceLostMachine99_41(Zombie*z)
{if(!Host(z)||Kind(z)!=99)return false;LostMachineShotPlan41 shot;return LostMachinePlanShot99_41(z,shot);}
