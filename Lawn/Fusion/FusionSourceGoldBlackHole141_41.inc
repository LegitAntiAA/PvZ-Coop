namespace {
bool Gold141GatherZombies41(const PortalCornHoleWorld41&w,std::vector<NativePoisonRecipient41>&out,bool blast)
{
 auto*p=w.P();if(!p)return false;const auto state=GetNativeWorldRemainder269AuxState(p)->goldBlackHole141_41;
 const float x=p->mPosX+20,y=p->mPosY+20,px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(w.b));
 const GeneratedKernel41Rect box{x-1.5f*state.rootScale*px,y-state.rootScale*py,x+1.5f*state.rootScale*px,y+state.rootScale*py};
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(w.b,order))return false;out.clear();
 for(auto uid:order){auto*z=w.b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||!d||(blast&&d->collisionLayer41!=MiasmaSourceLayer41::Zombie))continue;
  std::array<MiasmaPoint41,8>shape{};uint8_t count=0;bool enabled=false;
  if(!QueryNativeSourceRawRootCollider41(z,shape,count,enabled))return false;if(!enabled||count<3)continue;bool hit=false;
  if(blast){for(unsigned i=0;i<count;++i)shape[i]={(shape[i].x-x)/px,(shape[i].y-y)/py};if(!TryMiasmaCirclePolygon41(0,0,10,{shape.data(),count},hit))return false;}
  else hit=GeneratedKernel41Touches(box,std::span<const MiasmaPoint41>(shape.data(),count));
  NativePoisonRecipient41 target;if(hit&&CaptureNativePoisonRecipient41(z,target))out.push_back(target);
 }return true;
}
bool Gold141Contacts41(const PortalCornHoleWorld41&w)
{
 std::vector<NativePoisonRecipient41> next;if(!Gold141GatherZombies41(w,next,false))return false;
 auto*c=GetNativeContext(w.b);const auto old=c->sourcePortalCornHoleContacts41[w.uid];std::vector<NativePortalCornHoleContact41>current;
 for(const auto&r:next)current.push_back({r.localUID,r.instanceToken,r.netId});c->sourcePortalCornHoleContacts41[w.uid]=current;
 for(const auto&r:old){if(!w.P())return true;const bool remains=std::any_of(current.begin(),current.end(),[&](const auto&q){return q.fullUid==r.fullUid&&q.netId==r.netId&&q.instanceToken==r.instanceToken;});if(!remains)if(auto*z=w.Z(r))PortalCornHoleSetSpeed41(z,1.f);}
 for(const auto&r:next){auto*p=w.P();auto*z=ResolveNativePoisonRecipient41(r);if(!p)return true;
  if(!z||z->mMindControlled||!SourcePortalCornHole41SlowStatus(GetNativeFusionZombieStatus(z)))continue;
  const auto hole=*GetNativeWorldRemainder269AuxState(p);float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"",zx,zy))return false;
  const auto*d=GetNativeSourceZombieData(z);const float previous=d->sourceHoleSpeed41;
  const float distance=std::abs((zx-p->mPosX-20)/float(kFusionBasePixelsX));
  const float speed=.2f+.55f*(std::clamp)(distance/(hole.goldBlackHole141_41.rootScale*1.5f),0.f,1.f);
  PortalCornHoleSetSpeed41(z,speed); // Source writes before its optional damage callback.
  if(hole.goldBlackHole141_41.shootLevel>0&&hole.portalCornHole41.damage>0){
   const int product=GeneratedLobber41Signed(uint32_t(hole.portalCornHole41.damage)*uint32_t(hole.goldBlackHole141_41.shootLevel));
   const int raw=(std::max)(1,int((float(product)*.05f)*.02f));
   (void)ApplyNativeSourceTypedDamage41(z,0,raw,hole.portalCornHole41.report,false);if(!w.P())return true;
  }
  if((z=ResolveNativePoisonRecipient41(r))){const auto*live=GetNativeSourceZombieData(z);if(live)PortalCornHoleSetSpeed41(z,(std::min)(previous,live->sourceHoleSpeed41));}
 }return true;
}
struct Gold141BulletRef41{uint32_t uid;uint16_t net,kind;};
bool Gold141Attract41(const PortalCornHoleWorld41&w)
{
 auto*hole=w.P();if(!hole)return false;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(w.b));
 const float hx=hole->mPosX+20,hy=hole->mPosY+20;const auto*c=GetNativeContext(w.b);if(!c||!c->visuals)return false;
 std::vector<Gold141BulletRef41> bullets;Projectile*p=nullptr;
 while(w.b->IterateProjectiles(p)){const auto*d=GetNativeProjectileData(p);if(!p||p->mDead||!d||!d->sourceRevision41||!SourceActualBulletClass41(d->kind))continue;
  bool hit=false;if(!c->visuals->SourceProjectileCircle41(p,hx,hy,3,hit))return false;
  if(hit)bullets.push_back({w.b->mProjectiles.DataArrayGetID(p),p->mNetId,d->kind});
 }
 for(const auto&ref:bullets){hole=w.P();if(!hole)return true;p=w.b->mProjectiles.DataArrayTryToGet(ref.uid);auto*d=GetNativeProjectileData(p);
  if(!p||p->mDead||p->mNetId!=ref.net||!d||d->kind!=ref.kind)continue;
  auto*s=EditNativeWorldRemainder269AuxState(hole);if(d->kind==210)s->goldBlackHole141_41.garlic=true;
  if(!AttractNativeSourceBullet41(p,hole->mNetId,s->instanceToken,s->portalCornHole41.report))return false;
  if(!w.P())return true;p=w.b->mProjectiles.DataArrayTryToGet(ref.uid);d=GetNativeProjectileData(p);if(!p||p->mDead||!d)return true;
  const float dx=(hx-p->mPosX-20)/px,dy=-(hy-p->mPosY-p->mPosZ-20)/py;
  const float distance=std::hypot(dx,dy),nx=distance>1e-5f?dx/distance:0,ny=distance>1e-5f?dy/distance:0;
  s=EditNativeWorldRemainder269AuxState(w.P());if(!s)return true;
  if(distance>0){const float gravity=(9.81f*3.f*8.f)/(distance*distance)*.02f;p->mVelX+=nx*gravity*px*.01f;p->mVelY-=ny*gravity*py*.01f;} // Actual Physics2D.gravity.magnitude, not Rigidbody mass.
  if(!(distance<s->goldBlackHole141_41.rootScale*.5f+.5f))continue;
  if(d->kind==210){
   p->mVelX=(-ny*8.f+.02f*15.f*nx+.02f*6.f*nx)*px*.01f;
   p->mVelY=-(nx*8.f+.02f*15.f*ny+.02f*6.f*ny)*py*.01f;continue;
  }
  const float extra=float(d->damage)*.6f;if(!std::isfinite(extra)||extra>float((std::numeric_limits<int>::max)()))return false;
  const int sum=GeneratedLobber41Signed(uint32_t(s->portalCornHole41.damage)+uint32_t(int(extra)));if(sum<0)return false; // Existing signed315 capability boundary.
  s->goldBlackHole141_41.timer=0;s->portalCornHole41.damage=sum;
  s->goldBlackHole141_41.rootScale+=std::exp(s->goldBlackHole141_41.rootScale*-2.f)*1.1f;
  // Genuine141 has null onGetBullet; nut945 binds its real managed callback.
  if(s->portalCornHole41.report==945&&!OnNativeSourcePortalNut945Bullet41(w.P(),p))return false;
  if(!w.P())return true;p=w.b->mProjectiles.DataArrayTryToGet(ref.uid);if(!p||p->mDead||p->mNetId!=ref.net)return true;
  p->Die();if(!w.P())return true;
 }return true;
}
bool Gold141Detonate41(const PortalCornHoleWorld41&w)
{
 auto*p=w.P();if(!p)return false;const auto state=*GetNativeWorldRemainder269AuxState(p);if(state.portalCornHole41.detonated){p->Die();return true;}
 if(state.portalCornHole41.report==945){EditNativeWorldRemainder269AuxState(p)->portalCornHole41.detonated=true;LawnNet::NetPlaySourceSound284(w.app,state.goldBlackHole141_41.existTime>5.f?41:40,state.goldBlackHole141_41.existTime>5.f?.5f:.2f,1.f);w.b->ShakeBoard(3,3);if(auto*live=w.P())live->Die();return true;} // Actual nut early Destroy before NPC blast/final AttrackUpdate.
 std::vector<NativePoisonRecipient41>targets;if(!Gold141GatherZombies41(w,targets,true))return false;
 for(const auto&r:targets)if(auto*z=ResolveNativePoisonRecipient41(r);z&&!z->mDead)
  if(!CanApplyNativeSourceCharred315(z,state.portalCornHole41.damage,nullptr,state.portalCornHole41.report,false))return false;
 EditNativeWorldRemainder269AuxState(p)->portalCornHole41.detonated=true;
 // Exact PS88, or CreateParticle114 when existTime>5 and source GameAPP flag36
 // is false, are pure visual tails; no borrowed particle is emitted here.
 LawnNet::NetPlaySourceSound284(w.app,state.goldBlackHole141_41.existTime>5.f?41:40,state.goldBlackHole141_41.existTime>5.f?.5f:.2f,1.f);
 w.b->ShakeBoard(3,3);
 for(const auto&r:targets){if(!w.P())return true;auto*z=ResolveNativePoisonRecipient41(r);if(!z)continue;
  if(!z->mDead)(void)ApplyNativeSourceCharred315(z,state.portalCornHole41.damage,state.portalCornHole41.report,false);if(!w.P())return true;
  if(state.goldBlackHole141_41.garlic){
   if(!AddNativeSourcePoisonLevelsDirectAllocated41(r,29))return false;
   (void)SetNativePoisonAllocated41(r,10.f);if(!w.P())return true;
  }
 }
 // Source repeats the real attraction once after all blast callbacks and before
 // Destroy(this), which may change the scalar damage/scale but cannot rerun blast.
 if(!Gold141Attract41(w))return false;if((p=w.P()))p->Die();return true;
}
bool GoldBlackHole141Impact41(LobberOps41&n)
{
 if(!n.Playing()||n.kind!=141||!NativeSourceDamage41WorldSupported(n.board)||!SourcePortalCornHole41Report(n.report)||
  !EnsureNativeWorldRemainder269Assets(n.board,NativeWorldRemainder269Family::PortalCornBlackHole41,1)||n.board->mProjectiles.mSize>=n.board->mProjectiles.mMaxSize)return true;
 if(ResolveNativeSourceProjectileBlackHole41(n.P()))return true;
 float x=n.x,y=n.y;int row=n.row;
 if(n.hasTarget){auto*z=n.Z();float unused=0;NativePoisonRecipient41 target;if(!z||!CanApplyNativeSourceProjectileDamage41(n.P(),z,4,n.base,n.report,false)||!CaptureNativePoisonRecipient41(z,target)||!QueryNativeSourceZombieShadowAllocated41(target,x,unused))return true;
  row=z->mRow;y=SourceLobberLandBaseline41(n.board,x,row)-.3f*float(GetNativeFusionPixelsY(n.board));}
 const int level=GetNativeProjectileData(n.P())->sourceShootingLevel111_41;
 auto*p=CreateNativeAuxiliary269Carrier(n.board,row,x,y);if(!p)return true;auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return true;}
 *s={};s->family=NativeWorldRemainder269Family::PortalCornBlackHole41;s->type=1;s->instanceToken=n.board->mProjectiles.DataArrayGetID(p);
 s->portalCornHole41={true,false,false,n.base,n.report};s->goldBlackHole141_41.shootLevel=level;
 // Awake95 runs during Instantiate, before source bullet sound100/type4.
 LawnNet::NetPlaySourceSound284(n.app,95,.5f,1.f);LawnNet::NetPlaySourceSound284(n.app,100,.5f,1.f);
 if(n.hasTarget&&n.P()&&n.Z())(void)ApplyNativeSourceProjectileDamage41(n.P(),n.Z(),4,n.base,n.report,false);
 n.Retire();return true;
}
}
bool UpdateNativeSourceGoldBlackHole141_41(Projectile*p)
{
 const auto*s=GetNativeWorldRemainder269AuxState(p);if(!s||s->family!=NativeWorldRemainder269Family::PortalCornBlackHole41||s->type!=1)return false;
 if(p->mDead||p->mNetGhost||!p->mApp||p->mApp->NetIsClient()||p->mApp->mBoard!=p->mBoard||p->mBoard->mPaused||!CanApplyNativeFusionGameplay(p->mBoard))return true;
 PortalCornHoleWorld41 w(p);if(!w.P()||!SourcePortalCornHole41Valid(s->portalCornHole41)||!SourceGoldBlackHole141Valid41(s->goldBlackHole141_41))return true;
 auto*state=EditNativeWorldRemainder269AuxState(p);state->ageTicks=p->mProjectileAge;
 if(!state->portalCornHole41.started){state->portalCornHole41.started=true;(void)SpawnNativeNpc41Effect(w.b,11,p->mPosX+20,p->mPosY+20,p->mRenderOrder,true);if(!w.P())return true;}
 state=EditNativeWorldRemainder269AuxState(w.P());auto&gold=state->goldBlackHole141_41;
 gold.timer+=.01f;gold.existTime+=.01f;
 if(gold.dying)gold.dieSeconds+=.01f;
 else if(gold.timer>3.f||gold.existTime>7.5f){gold.dying=true;gold.dieSeconds=0;}
 if(!(w.b->mMainCounter&1)){if(!Gold141Attract41(w)||!w.P()||!Gold141Contacts41(w))return true;}
 p=w.P();if(p&&GetNativeWorldRemainder269AuxState(p)->goldBlackHole141_41.dying&&GetNativeWorldRemainder269AuxState(p)->goldBlackHole141_41.dieSeconds>=.5f)(void)Gold141Detonate41(w);
 return true;
}
