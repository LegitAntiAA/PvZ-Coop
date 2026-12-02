// Actual ProtalZombie52. Attribute clock is canonical; shootCount is HOST AI.
namespace {
bool PortalDoor52CanBirth41(Zombie*z)
{
 if(!Host(z)||Kind(z)!=52)return false;const uint16_t kinds[]={0,2,4,8};
 if(!EnsureNativeSourceZombieClosure280(z->mBoard,kinds))return false;
 for(auto kind:kinds){NativeSourceZombieSpawnRequest r;r.kind=kind;r.row=z->mRow;r.friendly=z->mMindControlled;
  FusionSourceDeathBudget319 peak;if(!CanSpawnNativeSourceZombie(z->mBoard,r)||!GetNativeSourceZombieBirthBudget319(z->mBoard,std::span(&kind,1),peak)||!CanAllocateNativeSourceBudget319(z->mBoard,peak))return false;}
 float x=0,y=0;return NativeSourcePoint313(z,"Shoot",x,y)&&EnsureNativeSourceEffect269(z->mBoard,11);
}
bool UpdatePortalDoor52_41(Zombie*z,NativeExtendedZombie313State&s,const NativeExtendedZombie313Hooks&h)
{
 const SmallDirect41Lifetime owner(z);auto*c=GetNativeContext(z->mBoard);auto it=c->nextZombies343.find(owner.uid);
 if(it==c->nextZombies343.end()||!it->second.initialized)return false;
 if(s.attributeCountdown<=0)return true;
 const float next=s.attributeCountdown-.01f;if(next>0){s.attributeCountdown=next;return true;}
 NativeExtendedZombie313Input input;if(!h.input(z,input))return false;
 const auto*d=GetNativeSourceZombieData(z);const bool hasDoor=d->sourceSecondArmorPresent41;
 const int count=std::bit_cast<int32_t>(uint32_t(it->second.portalDoorShots52)+1u);
 const bool birth=hasDoor&&count==4&&input.sourceSpeed!=0;
 // Only the actual fourth nonzero-speed callback allocates. The complete
 // four-way closure is ready before the draw, counter reset or real spawn.
 if(birth&&!PortalDoor52CanBirth41(z))return false;
 s.attributeCountdown=0;if(hasDoor)it->second.portalDoorShots52=count;
 if(birth){
  it->second.portalDoorShots52=0;float x=0,y=0;if(!NativeSourcePoint313(z,"Shoot",x,y))return false;
  const uint16_t pool[]={0,2,4,8};const int draw=h.randomInt(z->mBoard,0,4);if(draw<0||draw>=4)return false;
  NativeSourceZombieSpawnRequest request;request.kind=pool[draw];request.row=z->mRow;request.friendly=z->mMindControlled;
  request.positioned=true;request.shadowX=float(z->mBoard->GetCellCenterX(0,z->mRow)+(x+4.8f)*kFusionBasePixelsX);
  auto*child=SpawnNativeSourceZombie(z->mBoard,request);if(!owner.Same())return true;if(!child)return false;float cx=0,cy=0;
  if(!NativeSourcePoint313(child,"",cx,cy)||!SetNativeSourceAxis313(child,x,cy))return false;
  if(!(z=owner.Get()))return true;if(!h.effect(z,11,x,y))return false;
 }
 if(!(z=owner.Get()))return true;auto*current=EditNativeExtendedZombie313(z);auto*g=EditNativeSourceGraph313(z);if(!current||!g)return false;
 current->attributeCountdown=1.5f;g->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot);return true;
}
}
bool CanShootNativePortalDoor52_41(Zombie*z)
{
 if(!Host(z)||Kind(z)!=52)return false;const auto*d=GetNativeSourceZombieData(z);if(d->beforeDying)return true;
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shoot",x,y))return false;
 return CanCreateNativeSourcePortalPea114(z->mBoard,z->mRow,20,NativeSourceFacingRight41(z)?0:6,!z->mMindControlled)&&
  LawnNet::NetSourceSound284Ready(z->mApp,3)&&LawnNet::NetSourceSound284Ready(z->mApp,4);
}
bool ShootNativePortalDoor52_41(Zombie*z)
{
 if(!CanShootNativePortalDoor52_41(z))return false;const auto*d=GetNativeSourceZombieData(z);if(d->beforeDying)return true;
 const SmallDirect41Lifetime owner(z);float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shoot",x,y)||
  !CreateNativeSourcePortalPea114(z->mBoard,z->mRow,x,y,20,NativeSourceFacingRight41(z)?0:6,!z->mMindControlled))return false;
 if((z=owner.Get()))GetNativeExtendedZombie313Hooks().sound(z,uint16_t(RandRangeInt(3,4)),.5f);return true;
}
bool FallNativePortalDoor52_41(Zombie*z)
{
 if(!Host(z)||Kind(z)!=52)return false;auto*g=EditNativeSourceGraph313(z);if(!g)return false;
 if(!CommitNativeSource41ArmorEvent(z,FusionSource41ArmorEvent::DoorSecondObjectDestroyed))return false;
 z->mShieldType=SHIELDTYPE_NONE;z->mHasObject=false;
 g->parameters.wait=true;g->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::LosePaper);return true;
}
bool ApplyNativePortalDoor52Armor41(Zombie*z,int damage,int&remaining)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||d->kind!=52||!FusionUsesSource41Zombie(52))return false;
 remaining=0;if(!Host(z)||z->mDead||damage<0)return true;const int hp=z->mShieldHealth;
 if(hp<=0){remaining=damage;return true;}
 if(damage<hp){z->mShieldHealth=hp-damage;return true;} // Actual SecondArmorBroken RET.
 if(!FallNativePortalDoor52_41(z))return true;z->mShieldHealth=0;remaining=damage-hp;
 CommitNativeSource41ArmorEvent(z,FusionSource41ArmorEvent::SecondRemoved);return true;
}
Coin* DropNativePortalDoor52Armor41(Zombie*z)
{
 if(!Host(z)||Kind(z)!=52||z->mMindControlled)return nullptr;
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y)||!CanCreateNativeEquipment(z->mBoard,FusionEquipmentType::PortalHeart))return nullptr;
 // Source52 and80 both load the ACTUAL Items/PortalHeart prefab. This is
 // the shared native equipment factory, never an equipment-type alias.
 return CreateNativeEquipment(z->mBoard,FusionEquipmentType::PortalHeart,x,y-float(GetNativeFusionPixelsY(z->mBoard)),true);
}
