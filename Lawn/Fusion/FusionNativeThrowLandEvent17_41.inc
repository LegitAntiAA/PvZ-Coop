namespace LawnFusion {
NativeSourceThrowLandEvent17Scope41::NativeSourceThrowLandEvent17Scope41(Projectile*p)
{
 if(!p||!p->mApp||!p->mBoard||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient())return;
 const auto*d=GetNativeProjectileData(p);const auto*c=GetNativeContext(p->mBoard);
 if(!d||!d->sourceRevision41||d->sourceMovingWay41!=8||!c||c->adventureTeardown)return;
 board=p->mBoard;app=p->mApp;serial=GetNativeContextLifetimeSerial41(board);epoch=c->epoch;uid=board->mProjectiles.DataArrayGetID(p);netId=p->mNetId;kind=d->kind;
}
NativeSourceThrowLandEvent17Scope41::~NativeSourceThrowLandEvent17Scope41()
{
 if(!board||!app||app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial)return;
 const auto*c=GetNativeContext(board);if(!c||c->adventureTeardown||c->epoch!=epoch)return;
 auto*p=board->mProjectiles.DataArrayTryToGet(uid);const auto*d=GetNativeProjectileData(p);
 if(p&&p->mNetId==netId&&d&&d->kind==kind)DispatchNativeSourceThrowLandEvent17_41(p);
}
bool RegisterNativeSourceThrowLandEvent17_41(Plant*p,NativeThrowLandEvent17Callback41 callback)
{
 if(!p||!callback||!p->mApp||!p->mBoard||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||p->mNetGhost||p->mDead)return false;
 auto*c=GetNativeContext(p->mBoard);const auto*d=GetNativePlantData(p);if(!c||!d||c->adventureTeardown||!FusionUsesSource41Plant(d->kind))return false;
 const NativeThrowLandEvent17Subscription41 ref{p->mBoard->mPlants.DataArrayGetID(p),d->instanceToken,d->kind,p->mNetId,callback};
 for(const auto&r:c->sourceThrowLandSubscribers17_41)if(r.uid==ref.uid&&r.token==ref.token&&r.callback==callback)return true;
 c->sourceThrowLandSubscribers17_41.push_back(ref);return true;
}
void UnregisterNativeSourceThrowLandEvent17_41(Plant*p,NativeThrowLandEvent17Callback41 callback)
{
 if(!p||!p->mBoard)return;auto*c=GetNativeContext(p->mBoard);const auto*d=GetNativePlantData(p);if(!c||!d)return;
 const uint32_t uid=p->mBoard->mPlants.DataArrayGetID(p),token=d->instanceToken;auto&list=c->sourceThrowLandSubscribers17_41;
 list.erase(std::remove_if(list.begin(),list.end(),[&](const auto&r){return r.uid==uid&&r.token==token&&r.callback==callback;}),list.end());
}
void DispatchNativeSourceThrowLandEvent17_41(Projectile*p)
{
 if(!p||!p->mBoard||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||p->mNetGhost)return;
 auto*b=p->mBoard;auto*app=p->mApp;auto*c=GetNativeContext(b);const auto*d=GetNativeProjectileData(p);
 if(!c||c->adventureTeardown||!d||!d->sourceRevision41)return;
 const auto serial=GetNativeContextLifetimeSerial41(b);const uint32_t epoch=c->epoch,uid=b->mProjectiles.DataArrayGetID(p);const auto net=p->mNetId;const auto kind=d->kind;
 const auto callbacks=c->sourceThrowLandSubscribers17_41;
 for(const auto&r:callbacks){
  if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return;c=GetNativeContext(b);if(!c||c->adventureTeardown||c->epoch!=epoch)return;
  p=b->mProjectiles.DataArrayTryToGet(uid);d=GetNativeProjectileData(p);if(!p||p->mNetId!=net||!d||d->kind!=kind)return;
  auto*owner=b->mPlants.DataArrayTryToGet(r.uid);const auto*data=GetNativePlantData(owner);
  if(owner&&owner->mNetId==r.netId&&data&&data->kind==r.kind&&data->instanceToken==r.token&&r.callback)r.callback(owner,p);
 }
}
}
