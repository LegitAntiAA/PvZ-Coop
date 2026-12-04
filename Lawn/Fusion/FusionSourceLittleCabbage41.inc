namespace {
struct LittleCabbageWorld41 {
 Board*b;LawnApp*app;uint64_t serial;uint32_t epoch,uid;uint16_t net;
 explicit LittleCabbageWorld41(Projectile*p):b(p->mBoard),app(p->mApp),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),uid(b->mProjectiles.DataArrayGetID(p)),net(p->mNetId){}
 bool Same()const{const auto*c=app&&app->mBoard==b&&serial==GetNativeContextLifetimeSerial41(b)?GetNativeContext(b):nullptr;return serial&&c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile* P()const{if(!Same())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);const auto*s=GetNativeWorldRemainder269AuxState(p);
  return p&&!p->mDead&&p->mNetId==net&&s&&s->instanceToken==uid&&s->family==NativeWorldRemainder269Family::LittleCabbageSquash41?p:nullptr;}
};
struct LittleCabbageTarget41 {uint32_t uid,token;uint16_t net;};
Zombie* LittleCabbageTargetGet41(const LittleCabbageWorld41&w,const LittleCabbageTarget41&r)
{if(!w.Same())return nullptr;auto*z=w.b->mZombies.DataArrayTryToGet(r.uid);const auto*d=GetNativeSourceZombieData(z);return z&&!z->mDead&&z->mNetId==r.net&&d&&d->instanceToken==r.token?z:nullptr;}
bool LittleCabbageGather41(const LittleCabbageWorld41&w,std::vector<LittleCabbageTarget41>&out)
{
 auto*p=w.P();const auto*c=GetNativeContext(w.b);if(!p||!c||!c->zombieVisuals)return false;
 // Start runs before the first Animator evaluation. Serialized Center is a
 // direct child at(1.02,1.75), rootScale.2; no guessed animated offset.
 const float x=p->mPosX+20+(1.02f*.2f)*kFusionBasePixelsX,y=p->mPosY+20-(1.75f*.19999999f)*GetNativeFusionPixelsY(w.b);
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(w.b,order))return false;
 out.clear();for(uint32_t uid:order){auto*z=w.b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||!d||z->mDead||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8> shape{};uint8_t count=0;bool enabled=false;
  if(!c->zombieVisuals->MiasmaRootCollider41(z,shape,count,enabled,true))return false;if(!enabled)continue;
  for(uint8_t i=0;i<count;++i){shape[i].x=(shape[i].x-x)/kFusionBasePixelsX;shape[i].y=(shape[i].y-y)/GetNativeFusionPixelsY(w.b);}
  bool touches=false;if(!TryMiasmaCirclePolygon41(0,0,1,{shape.data(),count},touches))return false;
  if(touches&&z->mRow==p->mRow&&GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z)))out.push_back({uid,d->instanceToken,z->mNetId});
 }return true; // Actual Start has neither a team filter nor a NonAlloc cap.
}
int LittleCabbageColumn41(Board*b,float x)
{const float sx=float((x-b->GetCellCenterX(0,0))/kFusionBasePixelsX)-4.8f;return sx< -5.6f?0:(std::min)(int((sx+5.6f)/1.35f),b->GetColumnCount()-1);}
float SourceLobberLandBaseline41(Board*b,float x,int row)
{
 const float sx=float((x-b->GetCellCenterX(0,0))/kFusionBasePixelsX)-4.8f;
 // Actual Mouse.GetLandY; the native thrower retains its existing planar
 // 100Hz adapter and row/shadow basis instead of a second Unity Rigidbody.
 float sy=2.3f-row*(b->StageHasRoof()||GetNativeFusionRowCount(b)==6?1.45f:1.67f);
 if(b->StageHasRoof()&&sx<=1.5f)sy+=sx*.22f-.33f;
 return float(b->GridToPixelY(0,0)+50+(2.3f-sy)*GetNativeFusionPixelsY(b));
}
bool CanSourceLittleCabbage41(const LobberOps41&n)
{
 const auto*d=GetNativeProjectileData(n.P());return d&&n.kind==203&&n.report==1378&&d->sourceBulletStatus41<=2&&n.P()->mVelZ>0&&
  CanEmitNativeSourceLobberCopy41(n.board,203,n.report,n.base,false,d->sourceBulletStatus41)&&
  EnsureNativeWorldRemainder269Assets(n.board,NativeWorldRemainder269Family::LittleCabbageSquash41,0)&&n.board->mProjectiles.mSize<n.board->mProjectiles.mMaxSize;
}
Projectile* CreateSourceLittleCabbage41(const LobberOps41&n)
{
 if(!CanSourceLittleCabbage41(n))return nullptr;
 const uint8_t splitDepth=GetNativeProjectileData(n.P())->sourceBulletStatus41;const float dy=float(n.P()->mVelZ*100/GetNativeFusionPixelsY(n.board));
 auto*p=CreateNativeAuxiliary269Carrier(n.board,n.row,n.x-.21f*kFusionBasePixelsX,n.y+.45f*GetNativeFusionPixelsY(n.board));if(!p)return nullptr;
 auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return nullptr;}
 *s={};s->family=NativeWorldRemainder269Family::LittleCabbageSquash41;s->instanceToken=n.board->mProjectiles.DataArrayGetID(p);
 s->littleCabbage41={true,n.base,n.report,splitDepth,0,1,dy};return p;
}
bool LittleCabbageStart41(const LittleCabbageWorld41&w)
{
 auto*p=w.P();if(!p)return false;const auto state=GetNativeWorldRemainder269AuxState(p)->littleCabbage41;
 std::vector<LittleCabbageTarget41> targets;if(!LittleCabbageGather41(w,targets))return false;
 for(const auto&r:targets)if(auto*z=LittleCabbageTargetGet41(w,r);z&&!CanApplyNativeSourceTypedDamage41(z,11,state.damage,state.report,false))return false;
 auto&next=EditNativeWorldRemainder269AuxState(p)->littleCabbage41;next.speed=RandRangeFloat(.95f,1.05f);next.eventMask|=1;
 for(const auto&r:targets){if(!w.P())return true;if(auto*z=LittleCabbageTargetGet41(w,r))(void)ApplyNativeSourceTypedDamage41(z,11,state.damage,state.report,false);}
 p=w.P();if(!p)return true;const bool water=w.b->IsPoolSquare(LittleCabbageColumn41(w.b,p->mPosX+20),p->mRow);
 LawnNet::NetPlaySourceSound284(w.app,water?75:74,water?.5f:.2f,1.f);
 // SortingGroup is represented by the native row renderOrder. WaterSplat is
 // the explicit shared cosmetic tail; the actual splitDepth==2 Start still hurts.
 if(state.splitDepth==2)if(auto*live=w.P())live->Die();return true;
}
bool LittleCabbageShoot41(const LittleCabbageWorld41&w,unsigned event)
{
 auto*p=w.P();if(!p||event>1)return false;const auto state=GetNativeWorldRemainder269AuxState(p)->littleCabbage41;
 float x=0,y=0;if(!GetNativeSourceLittleCabbage41NodePoint(p,"Cabbagepult_cabbage/Cabbagepult_cabbage_1",kSourceLittleCabbage41Events[event],x,y)||
  !CanEmitNativeSourceLobberCopy41(w.b,203,state.report,state.damage/2,false,uint8_t(state.splitDepth+1)))return false;
 EditNativeWorldRemainder269AuxState(p)->littleCabbage41.eventMask|=uint8_t(2U<<event);
 FusionLobberLaunch launch;launch.spawn={x,y};launch.velocityX=(2.f+RandRangeFloat(-.3f,.3f))*kFusionBasePixelsX*.01;
 launch.velocityY=-(7.f+RandRangeFloat(-.3f,.3f))*GetNativeFusionPixelsY(w.b)*.01;
 launch.accelerationY=state.dy*GetNativeFusionPixelsY(w.b)*.0001;
 (void)EmitNativeSourceLobberCopy41(w.b,p->mRow,SourceLobberLandBaseline41(w.b,x,p->mRow),launch,203,state.damage/2,state.report,false,uint8_t(state.splitDepth+1));return true;
}
}
bool UpdateNativeSourceLittleCabbage41(Projectile*p)
{
 const auto*s=GetNativeWorldRemainder269AuxState(p);if(!s||s->family!=NativeWorldRemainder269Family::LittleCabbageSquash41)return false;
 if(!p||p->mDead||p->mNetGhost||!p->mApp||p->mApp->NetIsClient()||p->mApp->mBoard!=p->mBoard||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 LittleCabbageWorld41 w(p);if(!w.P()||!SourceLittleCabbage41Valid(s->littleCabbage41)||!s->littleCabbage41.ready)return true;
 EditNativeWorldRemainder269AuxState(p)->ageTicks=p->mProjectileAge;
 if(!(s->littleCabbage41.eventMask&1)&&!LittleCabbageStart41(w))return true;
 for(unsigned event=0;event<2;++event){p=w.P();if(!p)return true;const auto&state=GetNativeWorldRemainder269AuxState(p)->littleCabbage41;
  if(!(state.eventMask&(2U<<event))&&p->mProjectileAge*.01f*state.speed>=kSourceLittleCabbage41Events[event])if(!LittleCabbageShoot41(w,event))return true;
 }
 p=w.P();if(p&&p->mProjectileAge*.01f*GetNativeWorldRemainder269AuxState(p)->littleCabbage41.speed>=kSourceLittleCabbage41Events[2])p->Die();return true;
}
