// Actual67/68 are separate source Zombie descendants with direct body debit.
// Reuse existing extended313 host state, clocks, real entity contacts/factories.
namespace {
struct SmallDirect41Lifetime
{
 Board*b;LawnApp*app;uint64_t serial;uint32_t epoch,uid,token;uint16_t net,kind;
 explicit SmallDirect41Lifetime(Zombie*z):b(z->mBoard),app(z->mApp),serial(GetNativeContextLifetimeSerial41(b)),
  epoch(GetNativeContext(b)->epoch),uid(b->mZombies.DataArrayGetID(z)),token(GetNativeSourceZombieData(z)->instanceToken),net(z->mNetId),kind(Kind(z)){}
 bool Same()const{return app->mBoard==b&&serial&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch;}
 Zombie* Get()const{if(!Same())return nullptr;auto*z=b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  return z&&!z->mDead&&z->mNetId==net&&d&&d->kind==kind&&d->instanceToken==token?z:nullptr;}
};
bool ChickenImp68Death41(Zombie*z)
{
 if(!Host(z)||Kind(z)!=68)return false;SmallDirect41Lifetime owner(z);
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
 const int row=z->mRow,order=z->mRenderOrder;const bool friendly=z->mMindControlled;
 NativeSourceZombieSpawnRequest request;request.kind=37;request.row=row;request.friendly=friendly;request.positioned=true;request.shadowX=x;
 // Source DieEvent is already consumed by BeginExtended313 before this real
 // constructor. The newborn is37, not a reskinned/reused68 or an owned fake.
 auto*child=SpawnNativeSourceZombie(owner.b,request);if(!owner.Same())return true;if(!child)return false;
 SpawnNativeNpc41Effect(owner.b,11,x,y-.5f*float(GetNativeFusionPixelsY(owner.b)),order+1,true);
 return true;
}
bool UpdateMiniSand67Contacts41(Zombie*z,NativeExtendedZombie313State&s,const NativeExtendedZombie313Hooks&h)
{
 if(s.sourceStatus==1||z->mMindControlled||(z->mBoard->mMainCounter&1))return true;
 auto&next=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];
 if(!next.initialized||next.sandDodgeCount41>3||next.sandIgnoredPlants41.size()>3)return false;
 std::vector<NativeExtendedZombie313Ref> hits;if(!h.bodyContacts(z,hits))return false;SmallDirect41Lifetime owner(z);
 for(const auto&hit:hits)
 {
  if(hit.zombie||std::find(next.sandIgnoredPlants41.begin(),next.sandIgnoredPlants41.end(),hit.localUID)!=next.sandIgnoredPlants41.end())continue;
  auto*p=owner.b->mPlants.DataArrayTryToGet(hit.localUID);const auto*pd=GetNativePlantData(p);uint32_t tags=0;
  if(!p||p->mDead||!p->mIsOnBoard||p->mRow!=z->mRow||!pd)continue;
  if(!TryGetNativeSourcePlantTags41(p,tags))return false;
  // Source PlantTag offsets194/19F are flying/caltrop. All actual Bamboo
  // components are excluded before the RNG, including their derived actors.
  if((tags&((1u<<0)|(1u<<11)))||NativeFrozenPlant41Bamboo(pd->kind))continue;
  if(!CanRetireNativeSourceZombie313(z,0))return false;
  const int roll=h.randomInt(owner.b,0,3);if(roll<0||roll>=3)return false;
  if(roll!=0&&next.sandDodgeCount41>0)
  {next.sandIgnoredPlants41.push_back(hit.localUID);--next.sandDodgeCount41;continue;}
  const auto*d=GetNativeSourceZombieData(z);if(!d||!std::isfinite(d->health)||d->health<0||d->health>float(INT_MAX))return false;
  const int amount=int(d->health);h.sound(z,7,.5f);h.flash(p);
  // Actual collision hit Type14 uses remaining body HP, then virtual Die0.
  // The target may retire/replace actors during damage: re-resolve the source
  // full generation and Board lifetime before the trailing death callback.
  if(!h.plantDamage(p,amount,14))return false;z=owner.Get();if(!z)return true;
  h.retire(z,0);return true;
 }
 return true;
}
}
bool PlanNativeChickenImp68Death41(Zombie*z,FusionSourceDeathBudget319&out,std::string*error)
{
 if(!Host(z)||Kind(z)!=68)return false;const auto*s=GetNativeExtendedZombie313(z);if(!s||!s->initialized||s->failed)return false;
 if(s->deathConsumed){out={};return true;}
 const uint16_t child[]={37};return EnsureNativeNpc41Effect(z->mBoard,11,error)&&
  GetNativeSourceZombieBirthBudget319(z->mBoard,child,out,error);
}
