// Ordinary BigStar0/1 shared by SuperStar1104. Reuses the native falling
// carrier, board cooldowns and actual source star receivers; no second world.
namespace {
bool ImpactSourceSuperStarMeteorite41(Projectile*p,NativeWorldRemainder269AuxState&s)
{
 if(!FusionUsesSource41Plant(1104)||(s.type!=0&&s.type!=1))return false;
 if(s.impacted)return true;s.impacted=true;const auto shot=s;
 DoomMeteoriteWorld41 w(p,shot.type);const float x=p->mPosX+20,y=p->mPosY+20;
 const int row=p->mRow;const float radius=shot.type==1?7.f:5.f;const int raw=shot.sun?3600:1800;
 // Crash49F340: radius5 (normal),7 (active), real raw baseDamage1800 (Solar doubles the impact to3600);
 // ordinary profile has no TravelAdvanced1017 damage contribution.
 std::vector<uint32_t> targets;Zombie*z=nullptr;
 while(w.b->IterateZombies(z)){
  const auto*zd=GetNativeSourceZombieData(z);if(!zd||z->mDead||z->mMindControlled||GetNativeFusionZombieStatus(z)==1||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8> polygon{};uint8_t count=0;bool active=false,hit=false;
  if(!QueryNativeMiasmaRootCollider41(z,polygon,count,active)||!active)continue;
  for(unsigned i=0;i<count;++i){polygon[i].x=float((polygon[i].x-x)/kFusionBasePixelsX);polygon[i].y=float((polygon[i].y-y)/GetNativeFusionPixelsY(w.b));}
  if(TryMiasmaCirclePolygon41(0,0,radius,{polygon.data(),count},hit)&&hit){
   if(!CanApplyNativeSourceTypedDamage41(z,10,raw,0,false))return true;targets.push_back(w.b->mZombies.DataArrayGetID(z));}
 }
 for(auto uid:targets){if(!w.Owner())return true;z=w.b->mZombies.DataArrayTryToGet(uid);
  if(z&&!z->mDead)(void)ApplyNativeSourceTypedDamage41(z,10,raw,0,false);}
 if(!w.Owner())return true;
 if(shot.sun)(void)EmitNativeWorldRemainder269MeteoriteSun(w.b,x,y,10);
 if(!w.Owner())return true;LawnNet::NetPlaySourceSound284(w.app,41,1.f,1.f);
 (void)CreateNativeWorldRemainder269ImpactEffect(w.b,49,x,y,row);
 // Actual CreateStars:180 children,5 rings (.5..2.5),36 angles, row2,
 // fromType0 (BigStar serialized default), movingWay5, own48 status4.
 for(int ring=1;ring<=5;++ring)for(int direction=0;direction<36;++direction){
  if(!w.Owner())return true;
  const float angle=float(direction*10)*.01745329238474369f,r=float(ring)*.5f;
  const float sx=x+std::cos(angle)*r*float(kFusionBasePixelsX),sy=y-std::sin(angle)*r*float(GetNativeFusionPixelsY(w.b));
  auto*q=w.b->AddProjectile(int(sx-20),int(sy-20),0,2,PROJECTILE_STAR);if(!q)continue;
  q->mMotionType=MOTION_STAR;Position(q,sx,sy);q->mShadowY=sy;
  q->mVelX=std::cos(angle)*.06f*float(kFusionBasePixelsX);q->mVelY=-std::sin(angle)*.06f*float(GetNativeFusionPixelsY(w.b));
  q->mVelZ=q->mAccZ=0;q->mRotation=angle;q->mRotationSpeed=0;
  NativeProjectileData data;data.kind=shot.type==1?48:39;data.damage=shot.type==1?60:20; // Source CreateStars49FE00 never reads Solar/sun; only coin births do.
  data.specialType=2;
  if(!PrepareNativeProjectileSource41(data,0,5,q->mProjectileAge)){q->Die();continue;}
  data.sourceBulletStatus41=shot.type==1?4:0;
  if(!AttachNativeProjectile(w.b,q,data)||!NativeStar269ProjectileCreated(q))q->Die();
 }
 if(auto*q=w.Owner())q->Die();return true;
}
}
