// Actual AirProjectile406170/406610/406240, shared by two genuine concrete
// classes. The existing obstacle map owns identity; no second actor registry.
namespace SourceAirNative41 {
bool Kind(FusionSourceObstacle313Kind kind)
{return kind==FusionSourceObstacle313Kind::DrownWeapon||kind==FusionSourceObstacle313Kind::SpiderWeapon;}
bool Same(const NativeSourceAirProjectile41Key&key)
{const auto*c=key.app&&key.app->mBoard==key.board&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial?GetNativeContext(key.board):nullptr;
 return key.lifetimeSerial&&c&&c->epoch==key.epoch&&!c->adventureTeardown&&IsNativeSourceWorld313(key.board);}
Projectile* Resolve(const NativeSourceAirProjectile41Key&key)
{
 if(!Same(key))return nullptr;auto*p=key.board->mProjectiles.DataArrayTryToGet(key.uid);const auto*d=GetNativeSourceObstacle313(p);
 // Queued Unity Destroy may still be observed by synchronous source delegates.
 return p&&p->mNetId==key.id&&d&&d->instanceToken==key.instanceToken&&uint8_t(d->kind)==key.kind&&Kind(d->kind)?p:nullptr;
}
}
bool TryBindNativeSourceAirProjectile41(Projectile*p,NativeSourceAirProjectile41Key&out)
{
 const auto*d=GetNativeSourceObstacle313(p);auto*c=p?GetNativeContext(p->mBoard):nullptr;
 if(!p||!d||!c||!SourceAirNative41::Kind(d->kind)||!d->instanceToken||!p->mNetId||!IsNativeSourceWorld313(p->mBoard)||c->adventureTeardown)return false;
 NativeSourceAirProjectile41Key key;key.board=p->mBoard;key.app=p->mApp;key.uid=p->mBoard->mProjectiles.DataArrayGetID(p);key.id=p->mNetId;
 key.instanceToken=d->instanceToken;key.epoch=c->epoch;key.lifetimeSerial=GetNativeContextLifetimeSerial41(p->mBoard);key.kind=uint8_t(d->kind);
 if(!SourceAirNative41::Resolve(key))return false;out=key;return true;
}
bool CaptureNativeSourceAirProjectileList41(Board*b,std::vector<NativeSourceAirProjectile41Key>&out)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!IsNativeSourceWorld313(b))return false;
 auto*c=GetNativeContext(b);if(!c||c->adventureTeardown)return false;
 std::vector<std::pair<uint64_t,NativeSourceAirProjectile41Key>>ordered;
 for(const auto&[uid,state]:c->sourceObstacles313)if(SourceAirNative41::Kind(state.kind)){
  auto*p=b->mProjectiles.DataArrayTryToGet(uid);if(!p)continue;
  NativeSourceAirProjectile41Key key;if(!state.sourceBirthOrdinal41||!TryBindNativeSourceAirProjectile41(p,key))return false;
  ordered.push_back({state.sourceBirthOrdinal41,key});}
 std::sort(ordered.begin(),ordered.end(),[](const auto&a,const auto&b){return a.first<b.first;});
 out.clear();for(const auto&entry:ordered)out.push_back(entry.second);return true;
}
bool QueryNativeSourceAirProjectileCenter41(const NativeSourceAirProjectile41Key&key,float&x,float&y,bool&hasCol,bool&enabled)
{
 hasCol=enabled=false;auto*p=SourceAirNative41::Resolve(key);const auto*d=GetNativeSourceObstacle313(p);if(!p||!d)return false;
 auto*visual=Visuals(key.board,false);return visual&&visual->AirCenter41(p,*d,x,y,hasCol,enabled);
}
bool QueryNativeSourceAirProjectileCollider41(const NativeSourceAirProjectile41Key&key,NativeSourceAirCollider41&out)
{
 auto*p=SourceAirNative41::Resolve(key);const auto*d=GetNativeSourceObstacle313(p);if(!p||!d)return false;
 auto*visual=Visuals(key.board,false);return visual&&visual->AirCollider41(p,*d,out);
}
int CountNativeSourceDrownAir41(const Board*b)
{
 const auto*c=b?GetNativeContext(b):nullptr;if(!c||!IsNativeSourceWorld313(b))return 0;int result=0;
 for(const auto&[uid,state]:c->sourceObstacles313)if(state.kind==FusionSourceObstacle313Kind::DrownWeapon&&(state.variant&2)&&!state.air41.dying)
  if(auto*p=const_cast<Board*>(b)->mProjectiles.DataArrayTryToGet(uid);p&&!p->mDead)++result;
 return result;
}
bool DieNativeSourceAirProjectile41(const NativeSourceAirProjectile41Key&key)
{
 auto*p=SourceAirNative41::Resolve(key);if(!p||key.app->NetIsClient())return false;
 auto*d=EditNativeSourceObstacle313(p);if(d->air41.dying)return true;
 d->air41.dying=true; // Source first writer; reentrant Die now returns.
 // Drown.OnDeath419A70 big: Board.drownProjectileCount--. The exact count is
 // represented by existing allocated big components with dying=false, so the
 // reader changes HERE, before Destroy. Spider inherits actual RET OnDeath.
 if((p=SourceAirNative41::Resolve(key)))p->Die();return true;
}
bool DamageNativeSourceAirProjectile41(const NativeSourceAirProjectile41Key&key,int raw,int*overflow)
{
 auto*p=SourceAirNative41::Resolve(key);if(!p||key.app->NetIsClient())return false;
 auto*d=EditNativeSourceObstacle313(p);const int before=d->air41.health;
 const int remainder=SourceAirProjectile41Overflow(before,raw);
 d->air41.health=SourceAirProjectile41Subtract(before,raw);d->air41.flashTimer=.2f;
 if(overflow)*overflow=remainder; // Captured before any synchronous teardown.
 return d->air41.health<=0?DieNativeSourceAirProjectile41(key):true;
}
bool SubtractNativeSourceDrownProjectileHealth41(Projectile*p,int raw)
{
 NativeSourceAirProjectile41Key key;if(!TryBindNativeSourceAirProjectile41(p,key)||key.kind!=uint8_t(FusionSourceObstacle313Kind::DrownWeapon)||key.app->NetIsClient())return false;
 auto*d=EditNativeSourceObstacle313(p);d->air41.health=SourceAirProjectile41Subtract(d->air41.health,raw);
 return d->air41.health<=0?DieNativeSourceAirProjectile41(key):true; // Own direct write does NOT set flashTimer.
}
bool InitializeNativeSourceAirProjectile41(Projectile*p)
{
 auto*d=EditNativeSourceObstacle313(p);if(!d)return false;if(!SourceAirNative41::Kind(d->kind))return true;
 NativeSourceAirProjectile41Key key;if(!TryBindNativeSourceAirProjectile41(p,key)||key.app->NetIsClient())return false;
 d->air41={};
 if(d->kind==FusionSourceObstacle313Kind::SpiderWeapon)d->air41.health=1000; // Actual Awake41AFE0, not serialized prefab0.
 else if(d->variant&2){auto*z=key.board->mZombies.DataArrayTryToGet(d->ownerToken);const auto*owner=GetNativeSourceZombieData(z);int64_t maximum=0;
  if(!z||!owner||z->mNetId!=d->ownerId||owner->instanceToken!=d->ownerToken||!TryGetNativeSourceTotalAllHealth41(z,maximum))return false;
  d->air41.health=SourceAirProjectile41ToInt(maximum);}
 // Drown's actual base ctor/prefabs and dynamic AddComponent leave health0.
 auto*c=GetNativeContext(key.board);if(!c||c->nextSourceObstacleOrdinal41==(std::numeric_limits<uint64_t>::max)())return false;
 d->sourceBirthOrdinal41=++c->nextSourceObstacleOrdinal41;return true;
}
