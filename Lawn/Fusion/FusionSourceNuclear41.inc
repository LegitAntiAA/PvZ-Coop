// Included by FusionNativeWorldRemainder269.cpp in namespace LawnFusion.
namespace {
struct NuclearWorld41 {
 Board*b;LawnApp*app;uint64_t serial;uint32_t epoch,uid;uint16_t net;
 explicit NuclearWorld41(Board*board):b(board),app(board->mApp),serial(GetNativeContextLifetimeSerial41(board)),epoch(GetNativeContext(board)->epoch),uid(0),net(0){}
 explicit NuclearWorld41(Projectile*p):NuclearWorld41(p->mBoard){uid=b->mProjectiles.DataArrayGetID(p);net=p->mNetId;}
 bool Same()const{const auto*c=app&&app->mBoard==b&&serial==GetNativeContextLifetimeSerial41(b)?GetNativeContext(b):nullptr;return serial&&c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile* P()const{if(!Same()||!uid)return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);return p&&!p->mDead&&p->mNetId==net?p:nullptr;}
 Projectile* Radiation()const{auto*p=P();const auto*s=GetNativeWorldRemainder269AuxState(p);return s&&s->instanceToken==uid&&s->family==NativeWorldRemainder269Family::Radiation41?p:nullptr;}
 Projectile* Bullet()const{auto*p=P();const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->kind==181?p:nullptr;}
};
struct NuclearTarget41 {uint32_t uid,token;uint16_t net;};
Zombie* NuclearTarget41Get(const NuclearWorld41&world,const NuclearTarget41&ref,bool retired=false)
{
 if(!world.Same())return nullptr;auto*z=world.b->mZombies.DataArrayTryToGet(ref.uid);const auto*d=GetNativeSourceZombieData(z);
 return z&&(retired||!z->mDead)&&z->mNetId==ref.net&&d&&d->instanceToken==ref.token?z:nullptr;
}
bool NuclearCircle41(Board*b,Zombie*z,float x,float y,float radius,bool&hit)
{
 std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool enabled=false;
 if(!QueryNativeMiasmaRootCollider41(z,points,count,enabled))return false;if(!enabled){hit=false;return true;}
 for(unsigned i=0;i<count;++i){points[i].x=float((points[i].x-x)/kFusionBasePixelsX);points[i].y=float((points[i].y-y)/GetNativeFusionPixelsY(b));}
 return TryMiasmaCirclePolygon41(0,0,radius,{points.data(),count},hit);
}
bool UpdateSourceRadiation41(Projectile*p)
{
 const NuclearWorld41 world(p);auto*s=EditNativeWorldRemainder269AuxState(p);if(!s||!NativeSourceDamage41WorldSupported(world.b))return true;
 // Real Board100Hz supplies scaled Update delta; the existing even-tick
 // source fixed phase supplies .02, as for the other admitted source actors.
 if(!(world.b->mMainCounter&1)){
  s->radiation41.timer-=.02f;
  if(s->radiation41.timer<=0){
   s->radiation41.timer=.5f;const auto state=s->radiation41;const float x=p->mPosX+20,y=p->mPosY+20;
   const auto fixedUpdate=[&](){
   std::vector<NuclearTarget41> targets;Zombie*z=nullptr;
   while(world.b->IterateZombies(z)){
    const auto*d=GetNativeSourceZombieData(z);if(z->mDead||z->mNetGhost||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
    bool hit=false;if(!NuclearCircle41(world.b,z,x,y,5,hit))return;if(!hit)continue;
    FusionSource41ArmorFacts armor;int raw=0;
    if(!QueryNativeSource41ArmorFacts(z,armor)||!SourceRadiation41Damage(state.damage,state.lifeTimer,armor.firstPresent,raw)||!CanApplyNativeSourceTypedDamage41(z,1,raw,state.fromType,false))return;
    targets.push_back({world.b->mZombies.DataArrayGetID(z),d->instanceToken,z->mNetId});
   }
   for(const auto&ref:targets){
    if(!world.Same())return;z=NuclearTarget41Get(world,ref);if(!z)continue;
    FusionSource41ArmorFacts armor;int raw=0;
    if(!QueryNativeSource41ArmorFacts(z,armor)||!SourceRadiation41Damage(state.damage,state.lifeTimer,armor.firstPresent,raw))return;
    // Radiation is damageFrom=null; do not run a Bullet.AfterDamage callback.
    (void)ApplyNativeSourceTypedDamage41(z,1,raw,state.fromType,false);
   }
   };fixedUpdate();
  }
 }
 if((p=world.Radiation())){s=EditNativeWorldRemainder269AuxState(p);s->radiation41.lifeTimer-=.01f;if(s->radiation41.lifeTimer<=0)p->Die();}
 return true;
}
bool SourceNuclear41Target(Projectile*p,Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);
 // movingWay5 has only GroundFilter: no row filter. Bullet.CheckZombie
 // additionally checks Team and actual current health before HitZombie.
 return d&&!z->mDead&&!z->mNetGhost&&z->mBoard==p->mBoard&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&!z->mMindControlled&&GetNativeFusionZombieHealth(z)>0&&GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z));
}
void NuclearCell41(Board*b,int col,int row,float&x,float&y)
{x=float(b->GetCellCenterX(col,row)-.3*kFusionBasePixelsX);y=float(b->GetPosYBasedOnRow(x,row)+50-.2*GetNativeFusionPixelsY(b));}
}
bool IsNativeSourceNuclear181(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->kind==181&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);}
bool MoveNativeSourceNuclear181(Projectile*p)
{
 if(!IsNativeSourceNuclear181(p))return false;if(!Playing(p)||p->mDead)return true;
 float age=0;bool expired=false;const auto*d=GetNativeProjectileData(p);
 if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(d->sourceMovingWay41,age,expired))return true;
 if(expired){p->Die();return true;}
 const double x=p->mPosX+20,y=p->mPosY+p->mPosZ+20,py=GetNativeFusionPixelsY(p->mBoard);
 // Board.SetBoundaries -> Bullet min/max -> MoveDieUpdate (minX-2/maxX+1),
 // the same real source Board projection used by Source91.
 if(x<p->mBoard->GetCellCenterX(0,0)-7.2*kFusionBasePixelsX||x>p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+3.85*kFusionBasePixelsX||y<p->mBoard->GridToPixelY(0,0)+50-4.2*py||y>p->mBoard->GridToPixelY(0,GetNativeFusionRowCount(p->mBoard)-1)+50+.6*py){p->Die();return true;}
 p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mShadowY=p->mPosY+20+.7f*float(GetNativeFusionPixelsY(p->mBoard));return true;
}
bool ApplyNativeSourceNuclear181Impact(Projectile*p,Zombie*z)
{
 if(!IsNativeSourceNuclear181(p))return false;if(!Playing(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 const NuclearWorld41 world(p);const auto shot=*GetNativeProjectileData(p);const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;
 if(!z){
  // Exact HitLand: source Particle27 + sound70; Root's source-scope bridge
  // keeps this ParticleType distinct from the DoomType1/2 object factories.
  if(!EmitNativeSourceNuclear181Land41(world.b,x,y,p->mRow))return true;
  if((p=world.Bullet()))p->Die();return true;
 }
 if(p->mNumPierced>=3||!SourceNuclear41Target(p,z))return true;
 const auto*zd=GetNativeSourceZombieData(z);const NuclearTarget41 target{world.b->mZombies.DataArrayGetID(z),zd->instanceToken,z->mNetId};
 int row=z->mRow;float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"",zx,zy))return true;
 int col=world.b->PixelToGridXKeepOnBoard(int(zx),int(zy));float dx=0,dy=0;NuclearCell41(world.b,col,row,dx,dy);
 if(!CanApplyNativeSourceCherry269ExplosionAt(world.b,x,y,row,2,shot.sourceFromType41,shot.damage)||!CanApplyNativeSourceDoom41(world.b,dx,dy,col,row,false,false,shot.damage,shot.sourceFromType41)||!EnsureNativeSourceNuclearDoom41(world.b,2))return true;
 auto*c=GetNativeContext(world.b);if(!c||!RememberFusionRollingHit(c->rollingHits,world.uid,target.uid))return true;
 // Actual Bullet_nuclear override has no direct hit/base damage. Its two
 // synchronous world calls keep their own real source recipient policies.
 (void)ApplyNativeSourceCherry269ExplosionAt(world.b,x,y,row,2,shot.sourceFromType41,shot.damage);
 if(!world.Same())return true;
 if(auto*same=NuclearTarget41Get(world,target,true)){row=same->mRow;float tx=0,ty=0;if(GetNativeSourceZombie269NodePoint(same,"",tx,ty)){zx=tx;zy=ty;col=world.b->PixelToGridXKeepOnBoard(int(zx),int(zy));}}
 NuclearCell41(world.b,col,row,dx,dy);
 (void)ApplyNativeSourceDoom41(world.b,dx,dy,col,row,false,false,shot.damage,shot.sourceFromType41);
 if(!world.Same())return true;
 if(auto*same=NuclearTarget41Get(world,target,true)){float tx=0,ty=0;if(GetNativeSourceZombie269NodePoint(same,"",tx,ty)){zx=tx;zy=ty;}}
 // Root bridge samples actual GameConfig.distablexplodeFlash for Nuclear2.
 (void)EmitNativeSourceNuclearDoom41(world.b,2,zx,zy,row);
 if((p=world.Bullet())&&++p->mNumPierced>=3)p->Die();return true;
}
bool HandleNativeSourceNuclear181Collision(Projectile*p)
{
 if(!IsNativeSourceNuclear181(p))return false;if(!Playing(p)||p->mDead)return true;const NuclearWorld41 world(p);
 std::vector<NuclearTarget41> targets;Zombie*z=nullptr;
 while(world.b->IterateZombies(z)){
  const auto*d=GetNativeSourceZombieData(z);if(z->mDead||z->mNetGhost||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool enabled=false,touch=false;
  if(!QueryNativeMiasmaRootCollider41(z,points,count,enabled))return true;if(!enabled)continue;
  if(!SourceNuclear41Touches(p->mPosX+20,p->mPosY+p->mPosZ+20,p->mRotation,float(kFusionBasePixelsX),float(GetNativeFusionPixelsY(world.b)),{points.data(),count},touch))return true;
  if(touch)targets.push_back({world.b->mZombies.DataArrayGetID(z),d->instanceToken,z->mNetId});
 }
 for(const auto&ref:targets){
  p=world.Bullet();z=NuclearTarget41Get(world,ref);if(!p)return true;if(!z)continue;
  // A rejected OnTrigger still installs IgnoreCollision before CheckZombie.
  // Eligible callbacks install it inside Impact, after whole-call preflight.
  if(!SourceNuclear41Target(p,z)){auto*c=GetNativeContext(world.b);if(c)(void)RememberFusionRollingHit(c->rollingHits,world.uid,ref.uid);continue;}
  (void)ApplyNativeSourceNuclear181Impact(p,z);
 }
 return true;
}
bool CanCreateNativeSourceRadiation41(Board*b,int raw,int report,float life)
{
 return b&&Host(b)&&GetNativeContext(b)&&NativeSourceDamage41WorldSupported(b)&&SourceRadiation41Valid({.5f,life,life,report,raw})&&FusionUsesSource41Plant(uint16_t(report))&&b->mProjectiles.mSize<b->mProjectiles.mMaxSize;
}
Projectile* CreateNativeSourceRadiation41(Board*b,float x,float y,int row,int raw,int report,float life)
{
 if(!b||!std::isfinite(x)||!std::isfinite(y)||row<0||row>=GetNativeFusionRowCount(b)||!CanCreateNativeSourceRadiation41(b,raw,report,life))return nullptr;
 const NuclearWorld41 world(b);std::vector<uint32_t> previous;Projectile*p=nullptr;
 while(b->IterateProjectiles(p))if(!p->mDead)if(const auto*s=GetNativeWorldRemainder269AuxState(p);s&&s->family==NativeWorldRemainder269Family::Radiation41)previous.push_back(b->mProjectiles.DataArrayGetID(p));
 p=CreateNativeAuxiliary269Carrier(b,row,x,y);if(!p)return nullptr;
 auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return nullptr;}
 *s={};s->family=NativeWorldRemainder269Family::Radiation41;s->instanceToken=b->mProjectiles.DataArrayGetID(p);s->radiation41={.5f,life,life,report,raw};
 const NuclearWorld41 birth(p);
 // Awake's singleton replacement is independent of every plant lifetime.
 for(auto uid:previous){if(!world.Same())return nullptr;if(auto*old=b->mProjectiles.DataArrayTryToGet(uid);old&&!old->mDead)old->Die();}
 return birth.Radiation();
}
bool CaptureNativeSourceNuclearSquash41(Plant*p,const NativePlant41Key&key,float x,float y,int raw,NativeSourceNuclearSquash41Birth&birth)
{
 const auto*d=GetNativePlantData(p);float life=0;
 if(key.kind!=965||!d||!d->sourceAttribute41.ready||!SourceNuclear41Life(d->sourceAttribute41.remaining,HasNativeTravelAdvanced369(key.board,30),life)||!NativeSourcePlantDamage41WorldSupported(key.board)||raw<0)return false;
 NativeProjectileData shot;shot.kind=181;shot.sourceNormalSpeed41=10.f;shot.damage=raw;
 if(!PrepareNativeProjectileSource41(shot,965,5)||!MarkNativeSourceCapturedAttack41(shot,p)||!NativeProjectileMetadataValid(shot,PROJECTILE_PEA,MOTION_STAR))return false;
 birth={x,y,life,p->mRow,p->mRenderOrder-1,raw};
 const int col=key.board->PixelToGridXKeepOnBoard(int(x),int(y));float dx=0,dy=0;NuclearCell41(key.board,col,p->mRow,dx,dy);
 return key.board->mProjectiles.mMaxSize-key.board->mProjectiles.mSize>=37&&EnsureNativeProjectileVisuals(key.board,181)&&CanCreateNativeSourceRadiation41(key.board,raw,965,life)&&EnsureNativeSourceNuclearDoom41(key.board,1)&&CanApplyNativeSourceDoom41(key.board,dx,dy,col,p->mRow,true,false,raw,965);
}
bool CaptureNativeSourceNuclearCherry41(Plant*p,const NativePlant41Key&key,int raw,NativeSourceNuclearSquash41Birth&birth)
{
 if(key.kind!=959||!p||raw<0||!NativeSourcePlantDamage41WorldSupported(key.board))return false;float x=0,y=0;
 if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 NativeProjectileData shot;shot.kind=181;shot.sourceNormalSpeed41=10.f;shot.damage=raw;
 if(!PrepareNativeProjectileSource41(shot,959,5)||!MarkNativeSourceCapturedAttack41(shot,p)||!NativeProjectileMetadataValid(shot,PROJECTILE_PEA,MOTION_STAR))return false;
 const float life=HasNativeTravelAdvanced369(key.board,30)?10.f:7.f;birth={x,y,life,p->mRow,p->mRenderOrder-1,raw,p->mPlantCol};
 float dx=0,dy=0;NuclearCell41(key.board,birth.column,birth.row,dx,dy);
 return key.board->mProjectiles.mMaxSize-key.board->mProjectiles.mSize>=37&&EnsureNativeProjectileVisuals(key.board,181)&&CanCreateNativeSourceRadiation41(key.board,raw,959,life)&&EnsureNativeSourceNuclearDoom41(key.board,1)&&CanApplyNativeSourceDoom41(key.board,dx,dy,birth.column,birth.row,true,false,raw,959);
}
bool EmitNativeSourceNuclearSquash41(const NativePlant41Key&key,const NativeSourceNuclearSquash41Birth&birth)
{return key.kind==965&&EmitNativeSourceNuclear41(key,birth);}
bool EmitNativeSourceNuclear41(const NativePlant41Key&key,const NativeSourceNuclearSquash41Birth&birth)
{
 if((key.kind!=959&&key.kind!=965)||!key.app||key.app->mBoard!=key.board||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial||!GetNativeContext(key.board))return false;
 NuclearWorld41 world(key.board);if(!world.Same()||world.serial!=key.lifetimeSerial||world.epoch!=key.epoch)return false;
 const int col=key.kind==959?birth.column:world.b->PixelToGridXKeepOnBoard(int(birth.x),int(birth.y));float x=0,y=0;NuclearCell41(world.b,col,birth.row,x,y);
 (void)ApplyNativeSourceDoom41(world.b,x,y,col,birth.row,true,false,birth.damage,key.kind);if(!world.Same())return true;
 // Source static Doom.SetDoom(Nuclear1, null, sprit:true), root y-.5.
 (void)EmitNativeSourceNuclearDoom41(world.b,1,birth.x,birth.y+(key.kind==965?.5f:0.f)*float(GetNativeFusionPixelsY(world.b)),birth.row);if(!world.Same())return true;
 if(!CreateNativeSourceRadiation41(world.b,birth.x,birth.y,birth.row,birth.damage,key.kind,birth.life))return false;
 for(int degrees=0;degrees<360;degrees+=10){
  if(!world.Same())return true;const float angle=float(degrees)*.01745329238474369f,sx=birth.x,sy=birth.y-.5f*float(GetNativeFusionPixelsY(world.b));
  auto*q=world.b->AddProjectile(int(sx-20),int(sy-20),birth.order,birth.row,PROJECTILE_PEA);if(!q)return false;
  q->mMotionType=MOTION_STAR;Position(q,sx,sy);q->mShadowY=sy+.7f*float(GetNativeFusionPixelsY(world.b));q->mVelX=float(std::cos(angle)*.1*kFusionBasePixelsX);q->mVelY=float(-std::sin(angle)*.1*GetNativeFusionPixelsY(world.b));q->mVelZ=q->mAccZ=0;q->mRotation=angle;q->mRotationSpeed=0;
  NativeProjectileData shot;shot.kind=181;shot.sourceNormalSpeed41=10.f;shot.damage=birth.damage;
  if(!PrepareNativeProjectileSource41(shot,key.kind,5,q->mProjectileAge)){q->Die();return false;}shot.sourceCapturedAttack41=true;
  if(!AttachNativeProjectile(world.b,q,shot)){q->Die();return false;}
 }
 return true;
}
