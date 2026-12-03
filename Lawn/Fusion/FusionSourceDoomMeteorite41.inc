namespace {
struct DoomMeteoriteWorld41 {
 Board*b;LawnApp*app;uint64_t serial;uint32_t epoch,uid;uint16_t net;uint8_t type;
 explicit DoomMeteoriteWorld41(Projectile*p,uint8_t expectedType=6):b(p->mBoard),app(p->mApp),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),uid(b->mProjectiles.DataArrayGetID(p)),net(p->mNetId),type(expectedType){}
 bool Same()const{const auto*c=app&&app->mBoard==b&&serial==GetNativeContextLifetimeSerial41(b)?GetNativeContext(b):nullptr;return c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile* Owner()const{if(!Same())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);const auto& map=GetNativeContext(b)->worldRemainder269Aux;const auto it=map.find(uid);return p&&p->mNetId==net&&it!=map.end()&&it->second.instanceToken==uid&&it->second.family==NativeWorldRemainder269Family::Meteorite&&it->second.type==type?p:nullptr;}
};
bool ImpactSourceDoomMeteorite41(Projectile*p,NativeWorldRemainder269AuxState& state)
{
 if(state.family!=NativeWorldRemainder269Family::Meteorite||state.type!=6)return false;
 if(state.impacted)return true;
 const DoomMeteoriteWorld41 w(p);auto*c=GetNativeContext(w.b);if(!c)return true;
 const float x=p->mPosX+20,y=p->mPosY+20;
 struct Victim{uint32_t uid,token;uint16_t net;};std::vector<Victim> victims;Zombie*z=nullptr;
 while(w.b->IterateZombies(z)){
  const auto*d=GetNativeSourceZombieData(z);if(z->mDead||z->mMindControlled||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||GetNativeFusionZombieStatus(z)==1)continue;
  if(!c->zombieVisuals)return true;
  std::array<MiasmaPoint41,8> shape{};uint8_t count=0;bool enabled=false,hit=false;
  if(!c->zombieVisuals->MiasmaRootCollider41(z,shape,count,enabled,true))return true;if(!enabled)continue;
  for(unsigned i=0;i<count;++i){shape[i].x=(shape[i].x-x)/float(kFusionBasePixelsX);shape[i].y=(shape[i].y-y)/float(GetNativeFusionPixelsY(w.b));}
  if(!TryMiasmaCirclePolygon41(0,0,5.f,{shape.data(),count},hit))return true;
  if(hit){if(!CanApplyNativeSourceTypedDamage41(z,10,1800,0,false))return true;victims.push_back({w.b->mZombies.DataArrayGetID(z),d->instanceToken,z->mNetId});}
 }
 if(w.b->mProjectiles.mMaxSize-w.b->mProjectiles.mSize<180)return true;
 const bool sun=state.sun;state.impacted=true;p->Die(); // Source Object.Destroy precedes the synchronous Crash body.
 if(sun&&w.Owner())(void)EmitNativeWorldRemainder269MeteoriteSun(w.b,x,y,10);
 for(const auto&v:victims){
  if(!w.Owner())return true;z=w.b->mZombies.DataArrayTryToGet(v.uid);const auto*d=GetNativeSourceZombieData(z);
  if(z&&!z->mDead&&d&&d->instanceToken==v.token&&z->mNetId==v.net)(void)ApplyNativeSourceTypedDamage41(z,10,1800,0,false);
 }
 if(!w.Owner())return true;LawnNet::NetPlaySourceSound284(w.app,41,1.f,1.f);
 // CreateParticle27*3 is a deferred pure-PS flash. The own falling Sprite
 // and every real source41 star are rendered; no unrelated explosion alias.
 for(int ring=1;ring<=5;++ring)for(int direction=0;direction<36;++direction){
  if(!w.Owner())return true;
  const float angle=float(direction*10)*.01745329238474369f,radius=float(ring)*.5f;
  const float sx=x+std::cos(angle)*radius*float(kFusionBasePixelsX),sy=y-std::sin(angle)*radius*float(GetNativeFusionPixelsY(w.b));
  auto*q=w.b->AddProjectile(int(sx-20),int(sy-20),0,2,PROJECTILE_STAR);if(!q)continue;
  q->mMotionType=MOTION_STAR;Position(q,sx,sy);q->mShadowY=sy;q->mVelX=std::cos(angle)*.06f*float(kFusionBasePixelsX);q->mVelY=-std::sin(angle)*.06f*float(GetNativeFusionPixelsY(w.b));
  q->mVelZ=q->mAccZ=0;q->mRotation=angle;q->mRotationSpeed=0;
  NativeProjectileData shot;shot.kind=41;shot.damage=20;shot.specialType=2;
  if(!PrepareNativeProjectileSource41(shot,0,5,q->mProjectileAge)||!AttachNativeProjectile(w.b,q,shot)||!NativeStar269ProjectileCreated(q))q->Die();
 }
 return true;
}
}
bool CanCreateNativeSourceDoomMeteorite41(Board*b)
{
 bool solar=false;return b&&Host(b)&&CanApplyNativeFusionGameplay(b)&&NativeSourceDamage41WorldSupported(b)&&
  !NativeWorldRemainder269ShootingBoard(b)&&QueryNativeWorldRemainder269Solar(b,solar)&&
  b->mProjectiles.mSize<b->mProjectiles.mMaxSize&&EnsureNativeWorldRemainder269Assets(b,NativeWorldRemainder269Family::Meteorite,6)&&
  LawnNet::NetSourceSound284Ready(b->mApp,95)&&LawnNet::NetSourceSound284Ready(b->mApp,41);
}
Projectile* CreateNativeSourceDoomMeteorite41(const NativePlant41Key& key)
{
 NativePlant41Facts facts;if((key.kind!=364&&key.kind!=1277)||!TryReadNativePlant41(key,facts)||!CanCreateNativeSourceDoomMeteorite41(key.board))return nullptr;
 auto*b=key.board;const int rows=GetNativeFusionRowCount(b);const float pitch=rows==6||b->StageHasRoof()?1.45f:1.67f;
 // BigStar.Start4A0440 uses GetBoxYFromRow(rowNum/2)+.5 for ordinary5/6 rows.
 const float minY=BoardY(b,2.3f-float(rows/2)*pitch+.5f);
 auto*p=CreateNativeAuxiliary269Continuation41(key,rows/2,BoardX(b,-5.7f),BoardY(b,9.f));if(!p)return nullptr;
 auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return nullptr;}
 *s={};s->family=NativeWorldRemainder269Family::Meteorite;s->instanceToken=b->mProjectiles.DataArrayGetID(p);s->type=6;s->targetY=minY;bool sun=false;if(!QueryNativeWorldRemainder269Solar(b,sun)){p->Die();return nullptr;}s->sun=sun;
 p->mVelX=.07f*float(kFusionBasePixelsX);p->mVelY=p->mVelZ=p->mAccZ=0;p->mRotation=0;p->mRotationSpeed=-3.14159265358979323846f*.01f;
 LawnNet::NetPlaySourceSound284(key.app,95,1.f,1.f);return p;
}
