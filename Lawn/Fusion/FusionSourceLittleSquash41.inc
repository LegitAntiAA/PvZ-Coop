// Actual LittleSquash MonoBehaviour; seven own prefabs, independent Board lifetime.
// This AUX deliberately has no Bullet component or Plant/Zombie controller cast.
namespace SourceLittleSquashNative41 {
struct Key {
 Board*b;LawnApp*app;uint64_t lifetime;uint32_t epoch,uid,token;uint16_t net;
 explicit Key(Projectile*p):b(p->mBoard),app(p->mApp),lifetime(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),uid(b->mProjectiles.DataArrayGetID(p)),token(GetNativeWorldRemainder269AuxState(p)->instanceToken),net(p->mNetId){}
 bool Same()const{const auto*c=app&&app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==lifetime?GetNativeContext(b):nullptr;return lifetime&&c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile*P(bool retired=false)const{if(!Same())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);const auto*s=GetNativeWorldRemainder269AuxState(p);return p&&(retired||!p->mDead)&&p->mNetId==net&&s&&s->instanceToken==token&&s->family==NativeWorldRemainder269Family::LittleSquash41?p:nullptr;}
};
bool Axis(Projectile*p,float&x,float&y){return GetNativeWorldRemainder269AuxNodePoint(p,"axis",x,y);}
bool Land(Projectile*p,float x,float&y)
{
 const float sx=(x-p->mBoard->GetCellCenterX(0,0))/float(kFusionBasePixelsX)-4.8f;float sy=0;
 if(!NativeSourceRowLandY313(p->mBoard,sx,p->mRow,sy))return false;
 y=float(p->mBoard->GridToPixelY(0,0)+50)+(2.3f-sy)*float(GetNativeFusionPixelsY(p->mBoard));return true;
}
void Translate(Projectile*p,float dx,float dy)
{p->mPosX+=dx;p->mPosY+=dy;p->mX=int(p->mPosX);p->mY=int(p->mPosY);}
bool Circle(const Key&key,float radius,std::vector<NativePoisonRecipient41>&out)
{
 auto*p=key.P();float x=0,y=0;if(!p||!Axis(p,x,y))return false;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.b,order))return false;
 for(auto uid:order){auto*z=key.b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8> v;uint8_t n=0;bool enabled=false;if(!QueryNativeSourceRawRootCollider41(z,v,n,enabled))return false;if(!enabled||n<3)continue;
  for(unsigned i=0;i<n;++i){v[i].x=(v[i].x-x)/kFusionBasePixelsX;v[i].y=(v[i].y-y)/GetNativeFusionPixelsY(key.b);}
  bool hit=false;if(!TryMiasmaCirclePolygon41(0,0,radius,{v.data(),n},hit))return false;
  if(hit){NativePoisonRecipient41 target;if(CaptureNativePoisonRecipient41(z,target))out.push_back(target);}
 }return true;
}
bool Next(const Key&key)
{
 auto*p=key.P();if(!p)return true;auto*s=EditNativeWorldRemainder269AuxState(p);auto&v=s->littleSquash41;
 if(v.status==2){v.status=3;v.timeline.shoot2Queued=true;return true;}if(v.status!=0)return true;
 std::vector<NativePoisonRecipient41> targets;if(!Circle(key,1.5f,targets))return false;float x=0,y=0;if(!Axis(p,x,y))return false;
 Zombie*best=nullptr;float closest=(std::numeric_limits<float>::max)();
 for(const auto&t:targets){auto*z=ResolveNativePoisonRecipient41(t);if(!z||z->mRow!=p->mRow||z->mMindControlled||SourceLittleSquash41Dodge(GetNativeFusionZombieStatus(z)))continue;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return false;const float dx=(zx-x)/float(kFusionBasePixelsX),dy=(zy-y)/float(GetNativeFusionPixelsY(key.b)),distance=std::sqrt(dx*dx+dy*dy);
  if(distance<closest){closest=distance;best=z;}
 }
 float tx=x+2.f*float(kFusionBasePixelsX),ty=y-1.5f*float(GetNativeFusionPixelsY(key.b));
 if(best){float vx=0,vy=0;if(!GetNativeSourceZombie269NodePoint(best,"Shadow",tx,ty)||!QueryNativeSourceZombieKinematics41(best,vx,vy))return false;
  tx+=vx*.5f;ty+=vy*.5f-1.5f*float(GetNativeFusionPixelsY(key.b));}
 p=key.P();if(!p)return true;s=EditNativeWorldRemainder269AuxState(p);s->targetX=tx;s->targetY=ty;s->littleSquash41.timeline.shootQueued=true;return true;
}
Projectile* ResolveChild(const Key&key,SourceLittleSquashRef41 ref)
{
 if(!key.Same()||!ref.id)return nullptr;Projectile*q=nullptr;
 while(key.b->IterateProjectiles(q))if(!q->mDead&&q->mNetId==ref.id){const auto*a=GetNativeWorldRemainder269AuxState(q);
  if(a&&a->family==NativeWorldRemainder269Family::LittleSquash41&&a->instanceToken==ref.token)return q;}
 return nullptr;
}
bool CrashCallback(const Key&key,const SourceLittleSquash41State&state,int row)
{
 if(!state.callback)return true;
 if(state.callback==1){
  // ButterPot978's separate captured Action queries AFTER direct damage.
  std::vector<NativePoisonRecipient41>hits;if(!Circle(key,1.f,hits))return false;
  for(const auto&t:hits){if(!key.P())return true;auto*z=ResolveNativePoisonRecipient41(t);
   if(z&&z->mRow==row&&GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z)))(void)ApplyNativeSourceButterAllocated41(t,100,true);}
  return true;
 }
 if(state.callback==4){
  if(!CanApplyNativeSourceFireLine363(key.b,row,false,nullptr,902,state.damage,false))return false;
  return ApplyNativeSourceFireLine363(key.b,row,false,902,state.damage,false,false); // Explicit source shake=false.
 }
 const uint16_t kind=state.callback==2?55:59;
 if(!CanEmitNativeSourceLobberCopy41(key.b,kind,state.report,state.damage))return false;
 if(state.callback==2&&RandRangeInt(0,3)!=0)return true;
 // The closure reads captured THIS.littleSquash, not the delegate's child.
 // callbackLastChild is the replicated value of that shared reference, also
 // retained after THIS's Unity GameObject is destroyed. No parent-live gate.
 auto*last=ResolveChild(key,state.callbackLastChild);if(!last)return false;
 float x=0,y=0;if(!GetNativeWorldRemainder269AuxNodePoint(last,"",x,y))return false;
 const float py=float(GetNativeFusionPixelsY(key.b));y-=.3f*py;
 FusionLobberLaunch launch;launch.spawn={x,y};launch.velocityX=0;launch.velocityY=-.05f*py;launch.accelerationY=.001f*py;
 return EmitNativeSourceLobberCopy41(key.b,row,NativeSourceLobberShadowY41(key.b,x,row),launch,kind,state.damage,state.report)!=nullptr;
}
bool NuclearCrash(const Key&key,const SourceLittleSquash41State&state,int row,float x,float y)
{
 if(state.report!=965)return true;y+=.5f*float(GetNativeFusionPixelsY(key.b));
 if(!CanApplyNativeSourceCherry269ExplosionAt(key.b,x,y,row,0,965,state.damage))return false;
 return ApplyNativeSourceCherry269ExplosionAt(key.b,x,y,row,0,965,state.damage);
}
bool NuclearLast(const Key&key,const SourceLittleSquash41State&state,int row,float axisX,float axisY,float rootX,float rootY)
{
 if(state.report!=965)return true;
 if(!key.P(true)||key.b->mProjectiles.mMaxSize-key.b->mProjectiles.mSize<12||!EnsureNativeProjectileVisuals(key.b,181)||
    !CanApplyNativeSourceCherry269ExplosionAt(key.b,axisX,axisY,row,0,965,state.damage))return false;
 (void)ApplyNativeSourceCherry269ExplosionAt(key.b,axisX,axisY,row,0,965,state.damage);
 for(int degrees=0;degrees<360;degrees+=30){if(!key.P(true))return true;
  if(!CreateNativeSourceNuclear181At41(key.b,row,rootX,rootY,float(degrees)*.01745329238474369f,state.damage,965))return false;}
 return true;
}
bool Crash(const Key&key)
{
 auto*p=key.P();if(!p)return true;const int row=p->mRow;const auto state=GetNativeWorldRemainder269AuxState(p)->littleSquash41;
 std::vector<NativePoisonRecipient41>hits;if(!Circle(key,.5f,hits))return false;
 for(const auto&t:hits)if(auto*z=ResolveNativePoisonRecipient41(t);z&&z->mRow==row&&!z->mMindControlled&&!SourceLittleSquash41Dodge(GetNativeFusionZombieStatus(z)))
  if(!CanApplyNativeSourceTypedDamage41(z,1,state.damage,state.report,false))return false;
 for(const auto&t:hits){if(!key.P())return true;auto*z=ResolveNativePoisonRecipient41(t);
  if(z&&z->mRow==row&&!z->mMindControlled&&!SourceLittleSquash41Dodge(GetNativeFusionZombieStatus(z)))
   if(!ApplyNativeSourceTypedDamage41(z,1,state.damage,state.report,false))return false;}
 if(!(p=key.P()))return true;const auto callbackState=GetNativeWorldRemainder269AuxState(p)->littleSquash41;if(!CrashCallback(key,callbackState,row))return false;
 if(!(p=key.P()))return true;++EditNativeWorldRemainder269AuxState(p)->littleSquash41.crashes;
 LawnNet::NetPlaySourceSound284(key.app,74,.3f,1.f);if(!(p=key.P()))return true;
 auto&current=EditNativeWorldRemainder269AuxState(p)->littleSquash41;current.status=0;current.timer=.3f;
 float x=0,y=0;if(!Axis(p,x,y))return false;
 if(current.crashes<6)return NuclearCrash(key,state,row,x,y);
 float rootX=0,rootY=0;if(state.report==965&&!GetNativeWorldRemainder269AuxNodePoint(p,"",rootX,rootY))return false;
 // Source Destroy(ownGO) -> lastAction(null here) -> virtual LastEvent.
 p->Die();if(!key.P(true))return true;return NuclearLast(key,state,row,x,y,rootX,rootY);
}
bool Graph(const Key&key)
{
 const auto&profile=SourceLittleSquash41Profile();const auto&g=*profile.graph;float left=.01f;
 for(unsigned split=0;left>0&&split<32;++split){auto*p=key.P();if(!p)return true;auto*s=EditNativeWorldRemainder269AuxState(p);auto t=s->littleSquash41.timeline;uint32_t events=s->littleSquash41.events;
  if(!SourcePlantGraph41TimelineValid(profile,t,events,true))return false;auto view=SourcePlantGraph41View(profile,t);auto input=SourcePlantGraph41Input(profile,t,1.f);
  const auto&state=g.states[view.state];const FusionSourceGraph313Cursor before{t.loops,t.seconds};
  const FusionSourceGraph313Edge*edge=nullptr;FusionSourceGraph313TriggerMask consumed=0;
  if(!SelectFusionSourceGraph313Edge(g,0,view,before,before,input,false,false,edge,consumed))return false;
  if(edge){if(!SourcePlantGraph41Enter(profile,t,events,*edge,consumed))return false;s->littleSquash41.timeline=t;s->littleSquash41.events=uint16_t(events);continue;}
  float boundary=0;if(!NextFusionSourceGraph313Boundary(g,0,view,before,input,boundary))return false;
  const float dt=(std::min)(left,boundary);FusionSourceGraph313Cursor after;if(!AdvanceFusionSourceGraph313(state,before,1.f,dt,after))return false;
  const auto currentBefore=events&255;uint32_t oldBefore=events>>8,oldAfter=oldBefore;const auto outgoing=view.outgoing;
  if(t.blending){const auto&old=g.states[outgoing];FusionSourceGraph313Cursor oldNext;if(!AdvanceFusionSourceGraph313(old,{t.outgoingLoops,t.outgoingSeconds},1.f,dt,oldNext))return false;
   t.outgoingLoops=uint32_t(oldNext.loop);t.outgoingSeconds=oldNext.seconds;oldAfter=SourcePlantGraph41Reached(old,oldNext.seconds);t.fadeElapsed=(std::min)(t.fadeDuration,t.fadeElapsed+dt);}
  t.loops=uint32_t(after.loop);t.seconds=after.seconds;const uint32_t currentAfter=SourcePlantGraph41Reached(state,t.seconds);events=currentAfter|(oldAfter<<8);
  if(t.blending&&t.fadeElapsed>=t.fadeDuration)SourcePlantGraph41ClearFade(t,events);
  s->littleSquash41.timeline=t;s->littleSquash41.events=uint16_t(events); // Commit every marker BEFORE its synchronous callback.
  const auto emit=[&](uint8_t index,uint32_t a,uint32_t b){for(uint32_t n=a;n<b;++n){auto*q=key.P();if(!q)return true;const auto event=g.states[index].markers[n].event;
   if(event==FusionSourceGraph313Event::LittleSquashAnimJump41)EditNativeWorldRemainder269AuxState(q)->littleSquash41.status=1;
   else if(event==FusionSourceGraph313Event::LittleSquashAnimCrash41){if(!Crash(key))return false;}
   else return false;}return true;};
  if(oldAfter>oldBefore&&!emit(outgoing,oldBefore,oldAfter))return false;if(!emit(view.state,currentBefore,currentAfter))return false;
  left=(std::max)(0.f,left-dt);if(!(p=key.P()))return true;s=EditNativeWorldRemainder269AuxState(p);t=s->littleSquash41.timeline;events=s->littleSquash41.events;
  view=SourcePlantGraph41View(profile,t);input=SourcePlantGraph41Input(profile,t,1.f);
  if(!SelectFusionSourceGraph313Edge(g,0,view,before,after,input,false,false,edge,consumed))return false;
  if(edge){if(!SourcePlantGraph41Enter(profile,t,events,*edge,consumed))return false;s->littleSquash41.timeline=t;s->littleSquash41.events=uint16_t(events);}
  if(dt==0&&!edge)return false;
 }return left<=0;
}
}
Projectile*CreateNativeSourceLittleSquash978_41(Plant*owner,int maximum)
{
 NativePlant41Key parent;if(!TryBindNativePlant41(owner,parent)||parent.kind!=978||!FusionUsesSource41Plant(978)||owner->mDead||owner->mNetGhost||parent.app->NetIsClient()||maximum<0||!NativeSourceDamage41WorldSupported(parent.board)||
  !EnsureNativeWorldRemainder269Assets(owner->mBoard,NativeWorldRemainder269Family::LittleSquash41,0)||!LawnNet::NetSourceSound284Ready(owner->mApp,74))return nullptr;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(owner,"Shadow",x,y))return nullptr;
 auto*p=CreateNativeAuxiliary269Carrier(owner->mBoard,owner->mRow,x,y);if(!p)return nullptr;
 auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return nullptr;}
 s->family=NativeWorldRemainder269Family::LittleSquash41;s->instanceToken=owner->mBoard->mProjectiles.DataArrayGetID(p);
 s->littleSquash41.damage=maximum;s->littleSquash41.report=978;s->littleSquash41.callback=1;s->littleSquash41.timer=.3f;s->littleSquash41.timeline.ready=true;s->littleSquash41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 return p;
}
Projectile* CreateNativeSourceNuclear181At41(Board*b,int row,float x,float y,float angle,int raw,int report)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!GetNativeContext(b)||!NativeSourceDamage41WorldSupported(b)||
    (report!=959&&report!=965)||!FusionUsesSource41Plant(uint16_t(report))||row<0||row>=GetNativeFusionRowCount(b)||
    !std::isfinite(x)||!std::isfinite(y)||!std::isfinite(angle)||raw<0||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return nullptr;
 NativeProjectileData shot;shot.kind=181;shot.sourceNormalSpeed41=10.f;shot.damage=raw;
 if(!PrepareNativeProjectileSource41(shot,report,5))return nullptr;shot.sourceCapturedAttack41=true;
 if(!NativeProjectileMetadataValid(shot,PROJECTILE_PEA,MOTION_STAR)||!EnsureNativeProjectileVisuals(b,181))return nullptr;
 auto*q=b->AddProjectile(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=MOTION_STAR;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mShadowY=y+.7f*float(GetNativeFusionPixelsY(b));
 q->mVelX=float(std::cos(angle)*.1*kFusionBasePixelsX);q->mVelY=float(-std::sin(angle)*.1*GetNativeFusionPixelsY(b));q->mVelZ=q->mAccZ=0;q->mRotation=angle;q->mRotationSpeed=0;
 q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!PrepareNativeProjectileSource41(shot,report,5,q->mProjectileAge)){q->Die();return nullptr;}shot.sourceCapturedAttack41=true;
 if(!AttachNativeProjectile(b,q,shot)){q->Die();return nullptr;}return q;
}
Projectile* CreateNativeSourceLittleSquash1202_41(Plant*owner,uint16_t report,int capturedDamage)
{
 NativePlant41Key parent;if(!TryBindNativePlant41(owner,parent)||parent.kind!=1202||!FusionUsesSource41Plant(1202)||
    !SourceSquashPumpkin1202Report41(report)||!FusionUsesSource41Plant(report)||capturedDamage<0||owner->mDead||owner->mNetGhost||
    parent.app->NetIsClient()||!NativeSourceDamage41WorldSupported(parent.board))return nullptr;
 const uint8_t type=SourceSquashPumpkin1202Variant41(report);
 if(!EnsureNativeWorldRemainder269Assets(parent.board,NativeWorldRemainder269Family::LittleSquash41,type)||!LawnNet::NetSourceSound284Ready(parent.app,22))return nullptr;
 if(report==1363&&!CanEmitNativeSourceLobberCopy41(parent.board,55,1363,capturedDamage))return nullptr;
 if(report==1343&&!CanEmitNativeSourceLobberCopy41(parent.board,59,1343,capturedDamage))return nullptr;
 if(report==965&&!EnsureNativeProjectileVisuals(parent.board,181))return nullptr;
 owner=ResolveNativeAttributePlant41(parent);if(!owner)return nullptr;float x=0,y=0;
 if(!GetNativeSourcePlantNodePoint(owner,"Shadow",x,y))return nullptr;
 const SourceLittleSquashRef41 ownerRef{owner->mNetId,parent.instanceToken};
 auto*p=CreateNativeAuxiliary269Carrier(parent.board,owner->mRow,x,y);if(!p)return nullptr;
 auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return nullptr;}
 *s={};s->family=NativeWorldRemainder269Family::LittleSquash41;s->type=type;s->instanceToken=parent.board->mProjectiles.DataArrayGetID(p);
 auto&state=s->littleSquash41;state.damage=capturedDamage;state.report=report;state.callback=SourceLittleSquashCallback41(report);state.owner=ownerRef;
 const SourceLittleSquashRef41 child{p->mNetId,s->instanceToken};state.callbackLastChild=child;
 state.timer=.3f;state.timeline.ready=true;state.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 if(!SourceLittleSquash41TypeValid(type,state)){p->Die();return nullptr;}
 if((owner=ResolveNativeAttributePlant41(parent)))GetNativePlantData(owner)->sourceLittleSquash1202_41=child;
 // Canonical snapshot representation of the shared captured THIS field. The
 // owner may later be destroyed; every delegate still observes the last write.
 Projectile*other=nullptr;while(parent.board->IterateProjectiles(other))if(!other->mDead){auto*current=EditNativeWorldRemainder269AuxState(other);
  if(current&&current->family==NativeWorldRemainder269Family::LittleSquash41&&current->littleSquash41.owner.id==ownerRef.id&&current->littleSquash41.owner.token==ownerRef.token)current->littleSquash41.callbackLastChild=child;}
 return p;
}
bool UpdateNativeSourceLittleSquash41(Projectile*p)
{
 using namespace SourceLittleSquashNative41;
 const auto*old=GetNativeWorldRemainder269AuxState(p);if(!old||old->family!=NativeWorldRemainder269Family::LittleSquash41)return false;
 if(!Host(p->mBoard)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;Key key(p);
 auto*s=EditNativeWorldRemainder269AuxState(p);s->ageTicks=p->mProjectileAge;float x=0,y=0,ground=0;if(!Axis(p,x,y)||!Land(p,x,ground))return true;
 if(!s->ready){Translate(p,0,ground-y);s->ready=true;p->mShadowY=ground;}
 auto&v=s->littleSquash41;if(v.timer>0){v.timer-=.01f;if(v.timer<=0&&!Next(key))return true;}
 if(!(p=key.P()))return true;s=EditNativeWorldRemainder269AuxState(p);if(!Axis(p,x,y))return true;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(key.b));
 if(s->littleSquash41.status==1){const float dx=(s->targetX-x)/px,dy=(s->targetY-y)/py,distance=std::sqrt(dx*dx+dy*dy);
  if(distance>0)Translate(p,dx/distance*.13f*px,dy/distance*.13f*py);
  float ax=0,ay=0;if(!Axis(p,ax,ay))return true;const float rx=(s->targetX-ax)/px,ry=(s->targetY-ay)/py;
  if(std::sqrt(rx*rx+ry*ry)<=.13f){Translate(p,s->targetX-ax,s->targetY-ay);s->littleSquash41.status=2;s->littleSquash41.timer=.2f;}}
 else if(s->littleSquash41.status==3){if(!Land(p,x,ground))return true;if(y<ground)Translate(p,0,.52f*py);if(!Axis(p,x,y))return true;if(y>=ground)Translate(p,0,ground-y);}
 if(Axis(p,x,y)&&Land(p,x,ground))p->mShadowY=ground;(void)Graph(key);return true;
}
bool GetNativeSourceLittleSquash41Pose(const Projectile*p,SourceAttackTimelinePose41&out)
{
 const auto*s=GetNativeWorldRemainder269AuxState(p);if(!s||s->family!=NativeWorldRemainder269Family::LittleSquash41||!SourceLittleSquash41Valid(s->littleSquash41))return false;
 const auto&profile=SourceLittleSquash41Profile();const auto&t=s->littleSquash41.timeline;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loop,float seconds,const char*&name,float&time){const auto&st=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=st.nativeTrack;time=float((double(loop)*st.duration+seconds)/st.speed);};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
