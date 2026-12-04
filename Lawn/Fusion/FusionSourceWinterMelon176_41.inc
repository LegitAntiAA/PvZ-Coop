// Actual Bullet_winterMelon_ultimate176 in the ordinary source world.
namespace {
struct Winter176Ref41 {uint32_t uid,token;uint16_t net;};
struct Winter176World41 {
 Board*b;LawnApp*app;uint64_t serial;uint32_t epoch,uid;uint16_t net;
 explicit Winter176World41(Projectile*p):b(p->mBoard),app(p->mApp),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),uid(b->mProjectiles.DataArrayGetID(p)),net(p->mNetId){}
 bool Same()const{const auto*c=app&&app->mBoard==b&&serial==GetNativeContextLifetimeSerial41(b)?GetNativeContext(b):nullptr;return serial&&c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile* P()const{if(!Same())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);const auto*d=GetNativeProjectileData(p);return p&&!p->mDead&&p->mNetId==net&&d&&d->sourceRevision41&&d->kind==176?p:nullptr;}
 Zombie* Z(Winter176Ref41 r,bool retired=false)const{if(!Same())return nullptr;auto*z=b->mZombies.DataArrayTryToGet(r.uid);const auto*d=GetNativeSourceZombieData(z);return z&&(retired||!z->mDead)&&z->mNetId==r.net&&d&&d->instanceToken==r.token?z:nullptr;}
};
bool Winter176Area41(const Winter176World41&w,float x,float y,int row,std::vector<Winter176Ref41>&out)
{
 const auto*c=GetNativeContext(w.b);if(!c||!c->zombieVisuals)return false;Zombie*z=nullptr;
 while(w.b->IterateZombies(z)){
  const auto*d=GetNativeSourceZombieData(z);if(z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8> shape{};uint8_t count=0;bool enabled=false,hit=false;
  if(!c->zombieVisuals->MiasmaRootCollider41(z,shape,count,enabled,true))return false;if(!enabled)continue;
  for(unsigned i=0;i<count;++i){shape[i].x=float((shape[i].x-x)/kFusionLobberPixelsX);shape[i].y=float((shape[i].y-y)/GetNativeFusionPixelsY(w.b));}
  if(!TryMiasmaCirclePolygon41(0,0,1.5f,{shape.data(),count},hit))return false;
  if(hit&&std::abs(z->mRow-row)<2&&!z->mMindControlled&&GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z)))out.push_back({w.b->mZombies.DataArrayGetID(z),d->instanceToken,z->mNetId});
 }
 return true;
}
bool Winter176Impact41(Projectile*p,Zombie*primary)
{
 const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||d->kind!=176)return false;
 if(p->mDead||p->mNetGhost||!p->mApp||p->mApp->NetIsClient()||p->mBoard->mPaused||d->hitLatched||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 const Winter176World41 world(p);const auto shot=*d;const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;const int order=p->mRenderOrder;
 if(shot.sourceBulletStatus41!=0||shot.damage<0||shot.damage>(std::numeric_limits<int>::max)()/4)return true;
 if(!EnsureNativeLobberEffect41(world.b,56)||!LawnNet::NetSourceSound284Ready(world.app,104)||!LawnNet::NetSourceSound284Ready(world.app,105))return true;
 if(!primary){
  GetNativeProjectileData(p)->hitLatched=true;
  (void)SpawnNativeLobberEffect41(world.b,56,x,y,order,true);if(!world.Same())return true;
  LawnNet::NetPlaySourceSound284(world.app,uint16_t(RandRangeInt(104,105)),.5f,1.f);
  if((p=world.P()))p->Die();return true;
 }
 const auto*pd=GetNativeSourceZombieData(primary);if(!pd)return true;
 const Winter176Ref41 selected{world.b->mZombies.DataArrayGetID(primary),pd->instanceToken,primary->mNetId};
 std::vector<Winter176Ref41> recipients;if(!Winter176Area41(world,x,y+float(GetNativeFusionPixelsY(world.b)),primary->mRow,recipients))return true;
 for(auto ref:recipients)if(auto*z=world.Z(ref)){
  if(!GetNativeColdPolicy(z).freezeImplemented||!GetNativeColdPolicy(z).coldImplemented||!CanSetNativeSourcePortaled41(z,1.5f)||!CanApplyNativeSourceProjectileDamage41(p,z,3,shot.damage*4,shot.sourceFromType41,false))return true;
 }
 GetNativeProjectileData(p)->hitLatched=true;std::vector<Winter176Ref41> hit;
 for(auto ref:recipients){if(!world.P())return true;auto*z=world.Z(ref);if(!z)continue;
  (void)AddNativeColdLevel(z,20,0,false);if(!world.P())return true;
  // Re-read PRIMARY.freezeSpeed after every recipient's AddfreezeLevel.
  auto*currentPrimary=world.Z(selected,true);const int amount=currentPrimary&&currentPrimary->mIceTrapCounter>0?shot.damage*4:shot.damage;
  // Whole-impact projectile/report preflight already completed. Keep this
  // synchronous typed continuation after an earlier last-kill award callback.
  if((z=world.Z(ref,true)))(void)ApplyNativeSourceTypedDamage41(z,3,amount,shot.sourceFromType41,false);
  if(!world.P())return true;hit.push_back(ref);
 }
 bool anyPortaled=false;for(auto ref:hit)if(auto*z=world.Z(ref,true)){const auto*s=ReadNativeSourcePortalEffect41(z);if(s&&s->present){anyPortaled=true;break;}}
 if(anyPortaled){int attempts=2+int(shot.melonEnhanced);
  for(auto ref:hit){if(!world.P())return true;auto*z=world.Z(ref,true);if(!z)continue;const auto*s=ReadNativeSourcePortalEffect41(z);if(s&&s->present)continue;
   // Raw source post-decrement condition gives ordinary2/enhanced3 calls.
   if(!z->mDead)(void)SetNativeSourcePortaled41(z,1.5f);if(--attempts==0)break;
  }
 }
 if(!world.P())return true;
 if(shot.sourceParentId41&&shot.sourceParentToken41){Plant*owner=nullptr;
  while(world.b->mPlants.IterateNext(owner))if(!owner->mDead&&owner->mNetId==shot.sourceParentId41)if(auto*state=GetNativePlantData(owner);state&&state->instanceToken==shot.sourceParentToken41&&state->kind==957&&FusionUsesSource41Plant(957)){
   state->sourceAttributeCount41=GeneratedLobber41Signed(uint32_t(state->sourceAttributeCount41)+1U);UpdateNativeSourceWinterMelonStage41(owner);break;
  }
 }
 if(!world.P())return true;(void)SpawnNativeLobberEffect41(world.b,56,x,y,order,true);if(!world.Same())return true;
 LawnNet::NetPlaySourceSound284(world.app,uint16_t(RandRangeInt(104,105)),.5f,1.f);
 if((p=world.P()))p->Die();return true;
}
bool Winter176Contact41(Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);GeneratedKernel41Rect rect{};
 if(!d||!SourceWinterMelon176Scale41Valid(d->sourceProjectileScale41)||!TryGeneratedLobber41Rect(176,p->mPosX+20,p->mPosY+p->mPosZ+20,kFusionLobberPixelsX,GetNativeFusionPixelsY(p->mBoard),rect,d->sourceProjectileScale41/.4f))return true;
 const Winter176World41 w(p);auto*c=GetNativeContext(w.b);if(!c||!c->zombieVisuals)return true;
 std::vector<Winter176Ref41> targets;Zombie*z=nullptr;
 while(w.b->IterateZombies(z)){
  const auto*s=GetNativeSourceZombieData(z);if(z->mDead||!s||s->collisionLayer41!=MiasmaSourceLayer41::Zombie||!GeneratedKernel41Target(s->kind,GetNativeFusionZombieStatus(z),z->mRow-p->mRow,z->mMindControlled,GetNativeFusionZombieHealth(z)>0))continue;
  std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool active=false;
  if(!c->zombieVisuals->MiasmaRootCollider41(z,points,count,active,true))return true;
  if(active&&GeneratedKernel41Touches(rect,std::span<const MiasmaPoint41>(points.data(),count)))targets.push_back({w.b->mZombies.DataArrayGetID(z),s->instanceToken,z->mNetId});
 }
 for(auto ref:targets){auto*live=w.P();if(!live)return true;if((z=w.Z(ref)))live->DoImpact(z);}
 if((p=w.P())&&FusionSource41LobberGroundHit(p->mPosZ,p->mVelZ,GetNativeFusionPixelsY(w.b)))p->DoImpact(nullptr);return true;
}
}
