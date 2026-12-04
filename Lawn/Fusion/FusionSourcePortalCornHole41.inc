namespace {
struct PortalCornHoleWorld41 {
 Board*b;LawnApp*app;uint64_t serial;uint32_t epoch,uid;uint16_t net;
 explicit PortalCornHoleWorld41(Projectile*p):b(p->mBoard),app(p->mApp),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),uid(b->mProjectiles.DataArrayGetID(p)),net(p->mNetId){}
 bool Same()const{const auto*c=app&&app->mBoard==b&&serial==GetNativeContextLifetimeSerial41(b)?GetNativeContext(b):nullptr;return serial&&c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile* P()const{if(!Same())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);const auto*s=GetNativeWorldRemainder269AuxState(p);
  return p&&!p->mDead&&p->mNetId==net&&s&&s->instanceToken==uid&&s->family==NativeWorldRemainder269Family::PortalCornBlackHole41?p:nullptr;}
 Zombie* Z(const NativePortalCornHoleContact41&r)const{if(!Same())return nullptr;auto*z=b->mZombies.DataArrayTryToGet(r.fullUid);const auto*d=GetNativeSourceZombieData(z);
  return z&&z->mNetId==r.netId&&d&&d->instanceToken==r.instanceToken?z:nullptr;}
};
void PortalCornHoleSetSpeed41(Zombie*z,float speed)
{
 auto*d=GetNativeSourceZombieData(z);if(!d||!FusionUsesSource41Zombie(d->kind)||!SourceHoleSpeed41Valid(true,speed))return;
 if(d->sourceHoleSpeed41==speed)return;d->sourceHoleSpeed41=speed;
 if(!z->mDead)z->UpdateAnimSpeed(); // Existing native movement/Animator speed receiver.
}
void PortalCornHoleRelease41(Board*b,const std::vector<NativePortalCornHoleContact41>&contacts)
{
 auto*c=GetNativeContext(b);if(!c||c->adventureTeardown)return;
 const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=c->epoch;auto*app=b->mApp;
 for(const auto&r:contacts){if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return;
  auto*z=b->mZombies.DataArrayTryToGet(r.fullUid);const auto*d=GetNativeSourceZombieData(z);
  if(z&&z->mNetId==r.netId&&d&&d->instanceToken==r.instanceToken)PortalCornHoleSetSpeed41(z,1.f);
 }
}
bool PortalCornHoleShape41(const PortalCornHoleWorld41&w,std::vector<NativePortalCornHoleContact41>&out,bool circle)
{
 auto*p=w.P();const auto*c=GetNativeContext(w.b);if(!p||!c||!c->zombieVisuals)return false;
 const float x=p->mPosX+20,y=p->mPosY+20,py=float(GetNativeFusionPixelsY(w.b));
 // Exact root BoxCollider2D61061268324235159: enabled trigger3x2,
 // offset0/scale1. Only child Sprites scales/rotates in its source clips.
 const GeneratedKernel41Rect box{x-1.5*kFusionBasePixelsX,y-py,x+1.5*kFusionBasePixelsX,y+py};
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(w.b,order))return false;
 out.clear();for(uint32_t uid:order){auto*z=w.b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||!d||z->mDead||(circle&&d->collisionLayer41!=MiasmaSourceLayer41::Zombie))continue;
  std::array<MiasmaPoint41,8> shape{};uint8_t count=0;bool enabled=false;
  if(!c->zombieVisuals->MiasmaRootCollider41(z,shape,count,enabled,true))return false;if(!enabled)continue;
  bool touches=false;
  if(circle){for(uint8_t i=0;i<count;++i){shape[i].x=(shape[i].x-x)/kFusionBasePixelsX;shape[i].y=(shape[i].y-y)/py;}
   if(!TryMiasmaCirclePolygon41(0,0,2,{shape.data(),count},touches))return false;
  }else touches=GeneratedKernel41Touches(box,std::span<const MiasmaPoint41>(shape.data(),count));
  if(touches)out.push_back({uid,d->instanceToken,z->mNetId});
 }return true;
}
bool PortalCornHoleContacts41(const PortalCornHoleWorld41&w)
{
 std::vector<NativePortalCornHoleContact41> next;if(!PortalCornHoleShape41(w,next,false))return false;
 auto*c=GetNativeContext(w.b);const auto old=c->sourcePortalCornHoleContacts41[w.uid];
 c->sourcePortalCornHoleContacts41[w.uid]=next; // Native physics membership consumed before callbacks.
 for(const auto&r:old){if(!w.P())return true;const bool remains=std::any_of(next.begin(),next.end(),[&](const auto&q){return q.fullUid==r.fullUid&&q.netId==r.netId&&q.instanceToken==r.instanceToken;});
  if(!remains)if(auto*z=w.Z(r))PortalCornHoleSetSpeed41(z,1.f); // Actual OnTriggerExit resets unconditionally.
 }
 for(const auto&r:next){auto*p=w.P();if(!p)return true;auto*z=w.Z(r);
  if(!z||z->mDead||z->mMindControlled||z->mRow!=p->mRow||!SourcePortalCornHole41SlowStatus(GetNativeFusionZombieStatus(z)))continue;
  float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return false;
  const float distance=std::abs(float((x-p->mPosX-20)/kFusionBasePixelsX));
  const float value=.33f+.66999996f*(std::clamp)(distance/1.5f,0.f,1.f);
  const auto*d=GetNativeSourceZombieData(z);if(!d||!SourceHoleSpeed41Valid(true,d->sourceHoleSpeed41))return false;
  // shootLevel is actual InitData0 here, so no intermediate tick-damage call
  // can observe the temporary write before source Math.Min(old,current).
  PortalCornHoleSetSpeed41(z,(std::min)(d->sourceHoleSpeed41,value));
 }return true;
}
bool PortalCornHoleDetonate41(const PortalCornHoleWorld41&w)
{
 auto*p=w.P();if(!p)return false;const auto state=GetNativeWorldRemainder269AuxState(p)->portalCornHole41;
 if(state.detonated){p->Die();return true;}
 std::vector<NativePortalCornHoleContact41> targets;if(!PortalCornHoleShape41(w,targets,true))return false;
 for(const auto&r:targets)if(auto*z=w.Z(r);z&&!z->mDead&&GetNativeFusionZombieStatus(z)!=12){
  if(!CanApplyNativeSourceTypedDamage41(z,1,state.damage,state.report,false))return false;
  const auto*portal=ReadNativeSourcePortalEffect41(z);if(portal&&portal->present&&!std::isfinite(portal->elapsed+30.f))return false;
 }
 EditNativeWorldRemainder269AuxState(p)->portalCornHole41.detonated=true;
 // CreateParticle112 is the distinct purePS BombCloud_vision_hole prefab,
 // never ParticleManager112/HypnoImpact. That cosmetic tail is deferred.
 LawnNet::NetPlaySourceSound284(w.app,40,.2f,1.f);w.b->ShakeBoard(3,3); // Source shake.05 -> existing native adapter.
 for(const auto&r:targets){if(!w.P())return true;auto*z=w.Z(r);if(!z||z->mDead||GetNativeFusionZombieStatus(z)==12)continue;
  (void)ApplyNativeSourceTypedDamage41(z,1,state.damage,state.report,false);if(!w.P())return true;
  z=w.Z(r);auto*portal=EditNativeSourcePortalEffect41(z);
  // Actual TryGetComponent(Effect5).totalDuration +=30, AFTER typed damage.
  // SetPortaled would run a virtual setter/boss damage and would be wrong.
  if(portal&&portal->present&&std::isfinite(portal->elapsed+30.f))portal->elapsed+=30.f;
 }
 if(auto*live=w.P())live->Die();return true; // Collider pair unwinds through actual Projectile::Die hook.
}
bool CanSourcePortalCornHole41(const LobberOps41&n)
{return n.P()&&n.kind==120&&SourcePortalCornHole41Report(n.report)&&NativeSourceDamage41WorldSupported(n.board)&&
 EnsureNativeWorldRemainder269Assets(n.board,NativeWorldRemainder269Family::PortalCornBlackHole41,0)&&n.board->mProjectiles.mSize<n.board->mProjectiles.mMaxSize;}
Projectile* CreateSourcePortalCornHole41(const LobberOps41&n,float x,float y,int row)
{
 if(!CanSourcePortalCornHole41(n))return nullptr;auto*p=CreateNativeAuxiliary269Carrier(n.board,row,x,y);if(!p)return nullptr;
 auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return nullptr;}
 *s={};s->family=NativeWorldRemainder269Family::PortalCornBlackHole41;s->instanceToken=n.board->mProjectiles.DataArrayGetID(p);
 s->portalCornHole41={true,false,false,n.base,n.report};
 LawnNet::NetPlaySourceSound284(n.app,95,.5f,1.f); // Actual Awake executes during Instantiate, before bullet100/damage4.
 return p;
}
bool PortalCorn120Impact41(LobberOps41&n)
{
 if(!n.Playing()||!CanSourcePortalCornHole41(n))return true;n.ready=true;
 float x=n.x,y=n.y;int row=n.row;
 if(n.hasTarget){auto*z=n.Z();float unused=0;
  if(!z||!CanApplyNativeSourceProjectileDamage41(n.P(),z,4,n.base,n.report,false)||!GetNativeSourceZombie269NodePoint(z,"",x,unused))return true;
  row=z->mRow;y=SourceLobberLandBaseline41(n.board,x,row)-.3f*float(GetNativeFusionPixelsY(n.board));
 }
 GetNativeProjectileData(n.P())->hitLatched=true;
 if(!CreateSourcePortalCornHole41(n,x,y,row)){if(n.P())GetNativeProjectileData(n.P())->hitLatched=false;return true;}
 LawnNet::NetPlaySourceSound284(n.app,100,.5f,1.f);
 if(n.hasTarget&&n.P()&&n.Z())(void)ApplyNativeSourceTypedDamage41(n.Z(),4,n.base,n.report,false);
 n.Retire();return true;
}
}
bool TryGetNativeSourceZombieStatusSpeedFactor41(const Zombie*z,uint16_t kind,bool chilled,bool frozen,bool buttered,bool garlicWaiting,float&out)
{
 float next=0;if(!TryGetFusionZombieStatusSpeedFactor(kind,chilled,frozen,buttered,garlicWaiting,next))return false;
 const auto*d=GetNativeSourceZombieData(z);if(d&&FusionUsesSource41Zombie(d->kind)){
  if(!SourceHoleSpeed41Valid(true,d->sourceHoleSpeed41))return false;if(!SourceButterSpeed41Valid(true,d->sourceButterSpeed41))return false;next*=d->sourceHoleSpeed41*d->sourceButterSpeed41;}
 out=next;return true;
}
void NativeSourcePortalCornHoleRemoving41(Projectile*p)
{
 if(!p||!p->mBoard||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient())return;
 auto*c=GetNativeContext(p->mBoard);if(!c)return;const auto uid=p->mBoard->mProjectiles.DataArrayGetID(p);
 const auto found=c->sourcePortalCornHoleContacts41.find(uid);if(found==c->sourcePortalCornHoleContacts41.end())return;
 const auto contacts=std::move(found->second);c->sourcePortalCornHoleContacts41.erase(found);
 PortalCornHoleRelease41(p->mBoard,contacts);
}
void PruneNativeSourcePortalCornHoleContacts41(Board*b)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient())return;
 auto*c=GetNativeContext(b);if(!c)return;if(c->adventureTeardown){c->sourcePortalCornHoleContacts41.clear();return;}
 std::vector<NativePortalCornHoleContact41> removed;
 for(auto i=c->sourcePortalCornHoleContacts41.begin();i!=c->sourcePortalCornHoleContacts41.end();){
  auto*p=b->mProjectiles.DataArrayTryToGet(i->first);const auto*s=GetNativeWorldRemainder269AuxState(p);
  if(p&&!p->mDead&&s&&s->instanceToken==i->first&&s->family==NativeWorldRemainder269Family::PortalCornBlackHole41){++i;continue;}
  removed.insert(removed.end(),i->second.begin(),i->second.end());i=c->sourcePortalCornHoleContacts41.erase(i);
 }
 PortalCornHoleRelease41(b,removed); // Unwinds forced/cleared dead carriers as well as ordinary Die.
}
bool UpdateNativeSourcePortalCornHole41(Projectile*p)
{
 const auto*s=GetNativeWorldRemainder269AuxState(p);if(!s||s->family!=NativeWorldRemainder269Family::PortalCornBlackHole41)return false;
 if(s->type==1)return UpdateNativeSourceGoldBlackHole141_41(p);
 if(p->mDead||p->mNetGhost||!p->mApp||p->mApp->NetIsClient()||p->mApp->mBoard!=p->mBoard||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 PortalCornHoleWorld41 w(p);if(!w.P()||!SourcePortalCornHole41Valid(s->portalCornHole41)||!s->portalCornHole41.ready)return true;
 EditNativeWorldRemainder269AuxState(p)->ageTicks=p->mProjectileAge;
 if(!s->portalCornHole41.started){EditNativeWorldRemainder269AuxState(p)->portalCornHole41.started=true;
  (void)SpawnNativeNpc41Effect(w.b,11,p->mPosX+20,p->mPosY+20,p->mRenderOrder,true);}
 if(!(w.b->mMainCounter&1)&&!PortalCornHoleContacts41(w))return true;
 p=w.P();if(p&&p->mProjectileAge>=kSourcePortalCornHole41DamageAge)(void)PortalCornHoleDetonate41(w);return true;
}
