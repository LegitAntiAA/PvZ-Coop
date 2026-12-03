// Actual GoldSquash.isShadowClone. Loader instantiates its own1503 prefab;
// Plant.Start/FixedUpdate/Die and planted-cell registration are deliberately absent.
namespace SourceGoldSquashShadowNative41 {
struct Key {
 Board*b;LawnApp*app;uint64_t lifetime;uint32_t epoch,uid,token;uint16_t net;
 explicit Key(Projectile*p):b(p->mBoard),app(p->mApp),lifetime(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),uid(b->mProjectiles.DataArrayGetID(p)),token(GetNativeWorldRemainder269AuxState(p)->instanceToken),net(p->mNetId){}
 bool Same()const{const auto*c=app&&app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==lifetime?GetNativeContext(b):nullptr;return lifetime&&c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile*P()const{if(!Same())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);const auto*s=GetNativeWorldRemainder269AuxState(p);return p&&!p->mDead&&p->mNetId==net&&s&&s->instanceToken==token&&s->family==NativeWorldRemainder269Family::GoldSquashShadow41?p:nullptr;}
};
bool Alive(Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return z&&!z->mDead&&d&&!d->beforeDying&&GetNativeFusionZombieStatus(z)!=1&&GetNativeFusionZombieHealth(z)>0;}
bool Target(Zombie*z)
{return Alive(z)&&!z->mMindControlled&&SourceSquash41SearchStatus(GetNativeFusionZombieStatus(z));}
bool SetShadow(Projectile*p,float x,float y)
{
 float sx=0,sy=0;if(!GetNativeWorldRemainder269AuxNodePoint(p,"Shadow",sx,sy))return false;
 p->mPosX+=x-sx;p->mPosY+=y-sy;p->mX=int(p->mPosX);p->mY=int(p->mPosY);return true;
}
Zombie* Selected(const Key&key)
{
 auto*p=key.P();if(!p)return nullptr;const auto&s=GetNativeWorldRemainder269AuxState(p)->goldSquashShadow41;
 auto*z=key.b->mZombies.DataArrayTryToGet(s.targetToken);return z&&z->mNetId==s.targetId?z:nullptr;
}
bool Choose(const Key&key)
{
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.b,order))return false;std::vector<uint32_t>pool;
 for(auto uid:order)if(Target(key.b->mZombies.DataArrayTryToGet(uid)))pool.push_back(uid);
 auto*p=key.P();if(!p)return true;auto&s=EditNativeWorldRemainder269AuxState(p)->goldSquashShadow41;
 if(pool.empty()){s.targetId=0;s.targetToken=0;return true;}
 const auto uid=pool[size_t(Sexy::Rand(int(pool.size())))];auto*z=key.b->mZombies.DataArrayTryToGet(uid);
 if(!Target(z))return false;s.targetId=z->mNetId;s.targetToken=uid;return true;
}
bool Ready(const Key&key)
{
 if(!Choose(key))return false;auto*p=key.P();if(!p)return true;auto*z=Selected(key);
 if(!z){float x=0,y=0;if(!GetNativeWorldRemainder269AuxNodePoint(p,"Shadow",x,y))return false;
  (void)SpawnNativeSourceEffect269(key.b,1,x,y,p->mRenderOrder,true);if((p=key.P()))p->Die();return true;}
 float tx=0,ty=0,sx=0,sy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",tx,ty)||!GetNativeWorldRemainder269AuxNodePoint(p,"Shadow",sx,sy))return false;
 auto&s=EditNativeWorldRemainder269AuxState(p)->goldSquashShadow41;s.targetTick=uint32_t(key.b->mMainCounter);s.originalTargetX=tx;
 if(tx>sx)s.timeline.shoot2Queued=true;else s.timeline.shootQueued=true;
 LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(72,73)),.5f,1.f);return true;
}
bool Move(const Key&key)
{
 auto*p=key.P();if(!p)return true;auto*z=Selected(key);if(!Target(z)){if(!Choose(key))return false;z=Selected(key);}
 p=key.P();if(!p)return true;if(!z){p->Die();return true;}
 float x=0,y=0,tx=0,ty=0,vx=0,vy=0;
 if(!GetNativeWorldRemainder269AuxNodePoint(p,"Shadow",x,y)||!GetNativeSourceZombie269NodePoint(z,"Shadow",tx,ty)||!QueryNativeSourceZombieKinematics41(z,vx,vy))return false;
 auto&s=EditNativeWorldRemainder269AuxState(p)->goldSquashShadow41;s.startX=x;s.startY=y;
 s.endX=tx+vx*.5f;s.endY=ty+vy*.5f-1.75f*float(GetNativeFusionPixelsY(key.b));s.elapsed=0;
 const float dx=(s.endX-x)/float(kFusionBasePixelsX),dy=(s.endY-y)/float(GetNativeFusionPixelsY(key.b));
 s.duration=(std::min)(.25f,std::sqrt(dx*dx+dy*dy)/8.f);s.moving=s.duration>0;s.airLayer=true;const int oldRow=p->mRow;p->mRow=z->mRow;
 p->mRenderOrder+=int(RENDER_LAYER_PROJECTILE)-int(RENDER_LAYER_PLANT)+(p->mRow-oldRow)*int(RENDER_LAYER_ROW_OFFSET);
 if(!s.moving)return SetShadow(p,s.endX,s.endY);return true;
}
bool Crash(const Key&key)
{
 auto*p=key.P();float x=0,y=0;if(!p)return true;if(!GetNativeWorldRemainder269AuxNodePoint(p,"Shadow",x,y))return false;
 const int row=p->mRow,raw=GetNativeWorldRemainder269AuxState(p)->goldSquashShadow41.damage;
 const float hx=.5f*float(kFusionBasePixelsX),hy=1.5f*float(GetNativeFusionPixelsY(key.b));
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.b,order))return false;std::vector<NativePoisonRecipient41>hits;
 for(auto uid:order){auto*z=key.b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!Alive(z)||z->mMindControlled||z->mRow!=row||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||!SourceSquash41HitStatus(GetNativeFusionZombieStatus(z),false))continue;
  std::array<MiasmaPoint41,8>poly;uint8_t n=0;bool enabled=false,hit=false;if(!QueryNativeSourceRawRootCollider41(z,poly,n,enabled))return false;if(!enabled||n<3)continue;
  if(!FusionShulkBoxPolygon41(x-hx,y-hy,x+hx,y+hy,{poly.data(),n},hit))return false;if(!hit)continue;
  NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref)||!CanApplyNativeSourceTypedDamage41(z,11,raw,1503,false))return false;hits.push_back(ref);
 }
 for(const auto&ref:hits){if(!key.P())return true;auto*z=ResolveNativePoisonRecipient41(ref);if(z)(void)ApplyNativeSourceTypedDamage41(z,11,raw,1503,false);}
 if(!key.P())return true;LawnNet::NetPlaySourceSound284(key.app,74,.5f,1.f);if(key.P())key.b->ShakeBoard(1,4);return true;
}
bool Event(const Key&key,FusionSourceGraph313Event event)
{
 switch(event){
 case FusionSourceGraph313Event::PlantSquashShadowReady41:return Ready(key);
 case FusionSourceGraph313Event::PlantSquashAnimMove41:return Move(key);
 case FusionSourceGraph313Event::PlantAttackZombie41:return Crash(key);
 case FusionSourceGraph313Event::PlantSquashDie41:if(auto*p=key.P())p->Die();return true;
 default:return false;
 }
}
bool Graph(const Key&key)
{
 const auto&profile=SquashTail1503Graph41::profile;const auto&g=*profile.graph;float left=.01f;
 for(unsigned split=0;left>0&&split<32;++split){auto*p=key.P();if(!p)return true;auto*s=EditNativeWorldRemainder269AuxState(p);auto t=s->goldSquashShadow41.timeline;uint32_t events=s->goldSquashShadow41.events;
  if(!SourcePlantGraph41TimelineValid(profile,t,events,true))return false;auto view=SourcePlantGraph41View(profile,t);auto input=SourcePlantGraph41Input(profile,t,1.f);
  const auto&state=g.states[view.state];const FusionSourceGraph313Cursor before{t.loops,t.seconds};
  const FusionSourceGraph313Edge*edge=nullptr;FusionSourceGraph313TriggerMask consumed=0;
  if(!SelectFusionSourceGraph313Edge(g,0,view,before,before,input,false,false,edge,consumed))return false;
  if(edge){if(!SourcePlantGraph41Enter(profile,t,events,*edge,consumed))return false;s->goldSquashShadow41.timeline=t;s->goldSquashShadow41.events=uint16_t(events);continue;}
  float boundary=0;if(!NextFusionSourceGraph313Boundary(g,0,view,before,input,boundary))return false;
  const float dt=(std::min)(left,boundary);FusionSourceGraph313Cursor after;if(!AdvanceFusionSourceGraph313(state,before,1.f,dt,after))return false;
  const auto currentBefore=events&255;uint32_t oldBefore=events>>8,oldAfter=oldBefore;const auto outgoing=view.outgoing;
  if(t.blending){const auto&old=g.states[outgoing];FusionSourceGraph313Cursor oldNext;if(!AdvanceFusionSourceGraph313(old,{t.outgoingLoops,t.outgoingSeconds},1.f,dt,oldNext))return false;
   t.outgoingLoops=uint32_t(oldNext.loop);t.outgoingSeconds=oldNext.seconds;oldAfter=SourcePlantGraph41Reached(old,oldNext.seconds);t.fadeElapsed=(std::min)(t.fadeDuration,t.fadeElapsed+dt);}
  t.loops=uint32_t(after.loop);t.seconds=after.seconds;const uint32_t currentAfter=SourcePlantGraph41Reached(state,t.seconds);events=currentAfter|(oldAfter<<8);
  if(t.blending&&t.fadeElapsed>=t.fadeDuration)SourcePlantGraph41ClearFade(t,events);
  s->goldSquashShadow41.timeline=t;s->goldSquashShadow41.events=uint16_t(events); // Commit every marker BEFORE its synchronous callback.
  const auto emit=[&](uint8_t index,uint32_t a,uint32_t b){for(uint32_t n=a;n<b;++n){auto*q=key.P();if(!q)return true;const auto event=g.states[index].markers[n].event;
   if(!Event(key,event))return false;}return true;};
  if(oldAfter>oldBefore&&!emit(outgoing,oldBefore,oldAfter))return false;if(!emit(view.state,currentBefore,currentAfter))return false;
  left=(std::max)(0.f,left-dt);if(!(p=key.P()))return true;s=EditNativeWorldRemainder269AuxState(p);t=s->goldSquashShadow41.timeline;events=s->goldSquashShadow41.events;
  view=SourcePlantGraph41View(profile,t);input=SourcePlantGraph41Input(profile,t,1.f);
  if(!SelectFusionSourceGraph313Edge(g,0,view,before,after,input,false,false,edge,consumed))return false;
  if(edge){if(!SourcePlantGraph41Enter(profile,t,events,*edge,consumed))return false;s->goldSquashShadow41.timeline=t;s->goldSquashShadow41.events=uint16_t(events);}
  if(dt==0&&!edge)return false;
 }return left<=0;
}
}
void PruneNativeSourceGoldSquashShadows41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||(d->kind!=1502&&d->kind!=1503))return;
 for(auto&ref:GetNativePlantData(p)->sourceSquashTail4_41.shadows){if(!ref.id)continue;
  auto*q=p->mBoard->mProjectiles.DataArrayTryToGet(ref.token);const auto*s=GetNativeWorldRemainder269AuxState(q);
  if(!q||q->mDead||q->mNetId!=ref.id||!s||s->instanceToken!=ref.token||s->family!=NativeWorldRemainder269Family::GoldSquashShadow41)ref={};
 }
}
bool CreateNativeSourceGoldSquashShadows41(Plant*owner)
{
 NativePlant41Key key;if(!TryBindNativePlant41(owner,key)||key.kind!=1503||owner->mDead||owner->mNetGhost||key.app->NetIsClient()||!NativeSourceDamage41WorldSupported(key.board))return false;
 PruneNativeSourceGoldSquashShadows41(owner);const auto*d=GetNativePlantData(owner);if(!d->sourceSquashTail4_41.summoning)return true;
 for(const auto&ref:d->sourceSquashTail4_41.shadows)if(ref.id)return true;
 int raw=0;float x=0,y=0;
 if(!GetNativeSourceAttackDamage41(owner,raw)||!GetNativeSourcePlantNodePoint(owner,"Shadow",x,y)||key.board->mProjectiles.mMaxSize-key.board->mProjectiles.mSize<3||
  !EnsureNativeWorldRemainder269Assets(key.board,NativeWorldRemainder269Family::GoldSquashShadow41,0)||!EnsureNativeSourceEffect269(key.board,1))return false;
 const int originalOrder=owner->mRenderOrder;constexpr float offsets[3][2]={{0,.4f},{-.6f,.05f},{.6f,.05f}};
 for(int i=0;i<3;++i){NativePlant41Facts facts;if(!TryReadNativePlant41(key,facts))return true;
  auto*p=CreateNativeAuxiliary269Continuation41(key,owner->mRow,x,y);if(!p)return false;
  auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return false;}
  s->family=NativeWorldRemainder269Family::GoldSquashShadow41;s->instanceToken=key.board->mProjectiles.DataArrayGetID(p);s->ready=true;
  auto&v=s->goldSquashShadow41;v.damage=raw/2;v.orderOffset=-3+i;v.timeline.ready=true;v.timeline.phase=SourceAttackPhase41(23);p->mRenderOrder=originalOrder+v.orderOffset;
  if(!SourceGoldSquashShadowNative41::SetShadow(p,x+offsets[i][0]*float(kFusionBasePixelsX),y-offsets[i][1]*float(GetNativeFusionPixelsY(key.board)))){p->Die();return false;}
  owner=ResolveNativeAttributePlant41(key);if(!owner)return true;
  GetNativePlantData(owner)->sourceSquashTail4_41.shadows[size_t(i)]={p->mNetId,s->instanceToken};
 }return true;
}
bool UpdateNativeSourceGoldSquashShadow41(Projectile*p)
{
 using namespace SourceGoldSquashShadowNative41;const auto*s=GetNativeWorldRemainder269AuxState(p);
 if(!s||s->family!=NativeWorldRemainder269Family::GoldSquashShadow41)return false;
 if(!Host(p->mBoard)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 const Key key(p);auto&v=EditNativeWorldRemainder269AuxState(p)->goldSquashShadow41;
 if(v.moving){v.elapsed=(std::min)(v.duration,v.elapsed+.01f);const float t=v.elapsed/v.duration,ease=t*t*(3-2*t);
  const float x=v.startX+(v.endX-v.startX)*ease,y=v.startY+(v.endY-v.startY)*ease;if(v.elapsed>=v.duration)v.moving=false;
  if(!SetShadow(p,x,y))return true;
 }
 (void)Graph(key);return true;
}
bool GetNativeSourceGoldSquashShadow41Pose(const Projectile*p,SourceAttackTimelinePose41&out)
{
 const auto*s=GetNativeWorldRemainder269AuxState(p);if(!s||s->family!=NativeWorldRemainder269Family::GoldSquashShadow41||!SourceGoldSquashShadow41Valid(s->goldSquashShadow41))return false;
 const auto&profile=SquashTail1503Graph41::profile;const auto&t=s->goldSquashShadow41.timeline;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loop,float seconds,const char*&name,float&time){const auto&st=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=st.nativeTrack;time=float((double(loop)*st.duration+seconds)/st.speed);};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
