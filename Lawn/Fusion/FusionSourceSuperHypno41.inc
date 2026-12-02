// Actual SuperHypnoDoom_sp.AnimExplode5840D0/Effect584370/async58E270.
namespace {
struct SuperHypnoCall41 {World world;};
bool SuperHypnoReady41(Zombie*z,void*opaque)
{
 auto&w=static_cast<SuperHypnoCall41*>(opaque)->world;const auto*d=GetNativeSourceZombieData(z);
 if(!w.Same()||!z||!d)return false;
 const auto policy=FusionZombieControlPolicy41(d->kind,FusionControlOperation41::SetMindControl);
 if(policy==FusionControlVirtual41::Held)return false;
 if(!FusionZombieControlAllowed41(policy,0)||GetNativeFusionZombieStatus(z)==1||z->mMindControlled)return true;
 if(IsNativeZombie313(z)){
  bool allowed=false;if(!NativeZombie313StatusTarget(z,FusionExtendedEffect313::MindControl,allowed))return false;
  if(allowed){FusionSourceDeathBudget319 budget;if(!PrepareNativeSourceMindControl313(z->mBoard,budget)||!CanAllocateNativeSourceBudget319(z->mBoard,budget))return false;}
 }
 return true;
}
void SuperHypnoEffect41(Zombie*z,void*opaque)
{
 auto&w=static_cast<SuperHypnoCall41*>(opaque)->world;if(!w.Same()||!z||z->mDead)return;
 const auto*d=GetNativeSourceZombieData(z);if(!d)return;const uint32_t token=d->instanceToken;
 const Ref ref{w.b->mZombies.DataArrayGetID(z),z->mNetId};
 const int64_t current=int64_t(GetNativeFusionZombieHealth(z))+z->mHelmHealth+z->mShieldHealth;
 const int64_t total=int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth+z->mShieldMaxHealth;
 const auto*a=GetNativeZombieActionData(z);
 if((a&&a->doomOnDeath)||current<(total*3)/4)z->StartMindControlled();
 z=w.Resolve(ref);d=GetNativeSourceZombieData(z);if(!z||!d||d->instanceToken!=token)return;
 // Actual isDoom=true, doomWithPit=false; this is the existing canonical
 // source death-tag path (ordinary1800, anonymous report, no pit).
 if(auto*edit=GetOrCreateNativeZombieActionData(z))edit->doomOnDeath=true;
 // Virtual54 UpdateColor is presentation; the existing doom tag is available
 // to that renderer. No invented PS/resource is needed for this operation.
}
bool ApplySourceSuperHypno41(Plant*p,const NativePlant41Key&key,int raw)
{
 auto*b=key.board;SuperHypnoCall41 call{World(b)};float rootX=0,rootY=0;
 if(key.kind!=5006||!GetNativeSourcePlantNodePoint(p,"",rootX,rootY)||!LawnNet::NetSourceSound284Ready(key.app,39))return false;
 const int col=p->mPlantCol,row=p->mRow;const uint16_t children[]={212,43};
 if(!EnsureNativeSourceZombieClosure280(b,children)||!CanAllocateNativeSourceZombieBatch280(b,{children,1}))return false;
 const float x=float(b->GetCellCenterX(col,row)-.3*kFusionBasePixelsX);
 const float y=float(b->GetPosYBasedOnRow(x,row)+50-.2*GetNativeFusionPixelsY(b));
 const NativeSourceBlastAfter41 after{SuperHypnoReady41,SuperHypnoEffect41,&call};
 if(!CanApplyNativeSourceDoom41(b,x,y,col,row,true,false,raw,key.kind,&after))return false;
 // Source order is Die0 -> own pit-creating Doom/Effect -> friendly212.
 p->Die(0);if(!call.world.Same())return true;
 if(!ApplyNativeSourceDoom41(b,x,y,col,row,true,false,raw,key.kind,&after)||!call.world.Same())return true;
 NativeSourceZombieSpawnRequest request;request.kind=212;request.row=row;request.positioned=true;request.shadowX=rootX;request.friendly=true;request.withEffect=false;
 auto*z=SpawnNativeSourceZombie(b,request);if(!call.world.Same())return true;
 if(z&&!z->mDead&&z->mZombieAge>=0&&z->mZombieAge<=(std::numeric_limits<int>::max)()-600)
  if(auto*a=GetOrCreateNativeZombieActionData(z))a->sourceSuperHypnoTransformAnchorAge41=z->mZombieAge;
 return true;
}
}
void UpdateNativeSourceSuperHypnoTransform41(Zombie*z)
{
 if(!z||!z->mApp||z->mApp->mBoard!=z->mBoard||z->mNetGhost||z->mApp->NetIsClient())return;
 auto*a=GetNativeZombieActionData(z);const auto*d=GetNativeSourceZombieData(z);auto*c=GetNativeContext(z->mBoard);
 if(!a||a->sourceSuperHypnoTransformAnchorAge41<0||!d||d->kind!=212||!c)return;
 if(c->adventureTeardown){a->sourceSuperHypnoTransformAnchorAge41=-1;return;}
 if(z->mDead||z->mBoard->mPaused||z->mApp->mGameScene!=SCENE_PLAYING||!NativeSourceDamage41WorldSupported(z->mBoard))return;
 // No HP/MC/animator/freeze/eating test: the real UniTask owner lives until
 // GameObject destruction, including its allocated source dying phase.
 if(z->mZombieAge<a->sourceSuperHypnoTransformAnchorAge41||int64_t(z->mZombieAge)-a->sourceSuperHypnoTransformAnchorAge41<600)return;
 World world(z->mBoard);const uint32_t uid=world.b->mZombies.DataArrayGetID(z),token=d->instanceToken;const uint16_t net=z->mNetId;
 const int row=z->mRow;float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return;
 const uint16_t child=43;FusionSourceDeathBudget319 birth;
 if(!EnsureNativeSourceZombieClosure280(world.b,{&child,1})||!GetNativeSourceZombieBirthBudget319(world.b,{&child,1},birth)||
    !CanRetireNativeSourceZombieBatch313(world.b,{&uid,1},2,birth))return;
 z=world.b->mZombies.DataArrayTryToGet(uid);d=GetNativeSourceZombieData(z);a=GetNativeZombieActionData(z);
 if(!z||z->mDead||z->mNetId!=net||!d||d->instanceToken!=token||!a)return;
 a->sourceSuperHypnoTransformAnchorAge41=-1; // Consume before recursive Die2 callbacks.
 if(!RetireNativeSourceZombie313(z,2)||!world.Same())return;
 NativeSourceZombieSpawnRequest request;request.kind=43;request.row=row;request.positioned=true;request.shadowX=x;request.friendly=true;request.withEffect=false;
 (void)SpawnNativeSourceZombie(world.b,request);
 // Actual Particle11 at old root+Y1 is a deferred cosmetic tail. It is not
 // aliased to an unrelated particle/projectile and cannot block the factory.
}
