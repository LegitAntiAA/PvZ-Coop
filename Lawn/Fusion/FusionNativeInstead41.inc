// Zombie.TakeDamage712250 invokes Instead(ToInt(raw)) before GetDamage only
// for hostile nonzero hits. A true result changes the owner's raw to1; it
// does not consume that own hit. UltimateHorse229 has the actual first254
// override; its fallback and all exact-base bodies use Board's real219 link.
namespace {
bool SourceInsteadAuthority41(const Zombie*z)
{return z&&z->mApp&&z->mApp->mBoard==z->mBoard&&!z->mDead&&!z->mNetGhost&&!z->mApp->NetIsClient()&&IsNativeSourceWorld313(z->mBoard);}
bool SourceInsteadBodyBound41(uint16_t kind)
{return SourceInsteadBaseBody41(kind)||kind==226||kind==243||kind==229||kind==230||kind==231||kind==244;}
bool SourceInsteadTarget41(Zombie*z,NativeEternal41Contact&target)
{
 target={};if(Kind(z)==229){std::vector<uint32_t>births;if(!GetNativeSourceZombieBirthOrder313(z->mBoard,births))return false;
  for(auto uid:births){auto*q=z->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(q);
   // GetCertainZombies(254)[0] has no MC exclusion. BaseDie removes list
   // membership immediately, before the retained death animation ends.
   if(q&&!q->mDead&&d&&d->kind==254&&!NativeSourceDeathIgnoresGarlic313(q)){target=FleetRef41(q);return true;}}
 }
 const auto*c=GetNativeContext(z->mBoard);if(!c)return false;const auto&r=c->sourceInsteadMachineNut41;
 auto*q=z->mBoard->mZombies.DataArrayTryToGet(r.uid);const auto*d=GetNativeSourceZombieData(q);
 // Unity's stored object remains present through BaseDie until destruction.
 // Keep that full generation; never select an older219 when it disappears.
 if(q&&!q->mDead&&q->mNetId==r.net&&d&&d->kind==219&&d->instanceToken==r.token)target=FleetRef41(q);
 return true;
}
bool SourceInsteadPlan41(Zombie*z,int raw,int&ownRaw,NativeEternal41Contact&target)
{
 ownRaw=raw;target={};const auto*d=GetNativeSourceZombieData(z);
 if(!d||!FusionUsesSource41Zombie(d->kind)||raw<0)return false;
 if(!raw||z->mMindControlled||!SourceInsteadBodyBound41(d->kind)||SourceInsteadRet41(d->kind))return true;
 if(!SourceInsteadTarget41(z,target))return false;
 if(!target.uid)return true;
 // An invalid self link is unavailable, rather than a recursive native
 // callback into a recycled slot. Actual219's own Instead is RETfalse.
 if(target.uid==z->mBoard->mZombies.DataArrayGetID(z))return false;
 auto*q=FleetResolve41(z->mBoard,target);if(!q)return false;
 if(!CanApplyNativeSourceTypedDamage41(q,0,raw,-1,false))return false;
 ownRaw=1;return true;
}
}
bool CanApplyNativeSourceInstead41(Zombie*z,int raw,int&ownRaw)
{NativeEternal41Contact target;return SourceInsteadAuthority41(z)&&SourceInsteadPlan41(z,raw,ownRaw,target);}
bool ApplyNativeSourceInstead41(Zombie*z,int raw,int&ownRaw,bool&ownerRetired)
{
 ownerRetired=false;NativeEternal41Contact target;if(!SourceInsteadAuthority41(z)||!SourceInsteadPlan41(z,raw,ownRaw,target))return false;
 if(!target.uid)return true;SmallDirect41Lifetime owner(z);auto*q=FleetResolve41(owner.b,target);if(!q)return false;
 if(!ApplyNativeSourceTypedDamage41(q,0,raw,-1,false))return false;
 ownerRetired=!owner.Get();return true;
}
bool StartNativeSourceInsteadMachineNut21941(Zombie*z)
{
 if(!Host(z)||Kind(z)!=219||!FusionUsesSource41Zombie(219))return false;auto*c=GetNativeContext(z->mBoard);auto*s=EditNativeExtendedZombie313(z);if(!c||!s)return false;
 auto&n=c->nextZombies343[z->mBoard->mZombies.DataArrayGetID(z)];if(n.insteadMachineNutStarted41||z->mBoard->mMainCounter<=s->bornFrame)return true;
 n.insteadMachineNutStarted41=true;if(z->mMindControlled)return true;const auto*d=GetNativeSourceZombieData(z);
 c->sourceInsteadMachineNut41={z->mBoard->mZombies.DataArrayGetID(z),d->instanceToken,z->mNetId};return true;
}
