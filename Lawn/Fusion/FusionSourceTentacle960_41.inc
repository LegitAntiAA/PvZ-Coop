// Actual UltimateSeaShroom.Tentacle; included by WorldRemainder269.
namespace {
struct TentacleWorld41 {
 Board*b;LawnApp*app;uint64_t serial;uint32_t epoch,uid;uint16_t net;
 explicit TentacleWorld41(Projectile*p):b(p->mBoard),app(p->mApp),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),uid(b->mProjectiles.DataArrayGetID(p)),net(p->mNetId){}
 bool Same()const{const auto*c=app&&app->mBoard==b&&serial==GetNativeContextLifetimeSerial41(b)?GetNativeContext(b):nullptr;return serial&&c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile*P()const{if(!Same())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);const auto*s=GetNativeWorldRemainder269AuxState(p);
  return p&&!p->mDead&&p->mNetId==net&&s&&s->instanceToken==uid&&s->family==NativeWorldRemainder269Family::Tentacle960_41?p:nullptr;}
};
struct TentacleTarget41 {uint32_t uid=0,token=0;uint16_t net=0;};
bool TentacleRef41(NativeWorldRemainder269Reference a,FusionWorld269Reference b){return a.id==b.id&&a.token==b.token;}
Zombie*TentacleTargetGet41(const TentacleWorld41&w,TentacleTarget41 r)
{if(!w.Same())return nullptr;auto*z=w.b->mZombies.DataArrayTryToGet(r.uid);const auto*d=GetNativeSourceZombieData(z);return z&&!z->mDead&&z->mNetId==r.net&&d&&d->instanceToken==r.token?z:nullptr;}
TentacleTarget41 TentacleTargetKey41(const TentacleWorld41&w,FusionWorld269Reference ref)
{
 if(!w.Same()||!ref.id||!ref.token)return {};for(const auto&[uid,d]:GetNativeContext(w.b)->sourceZombies){
  if(d.instanceToken!=ref.token)continue;auto*z=w.b->mZombies.DataArrayTryToGet(uid);if(z&&!z->mDead&&z->mNetId==ref.id)return {uid,ref.token,ref.id};}return {};
}
Plant*TentacleParent41(const TentacleWorld41&w,NativeWorldRemainder269Reference ref)
{
 if(!w.Same()||!ref.id||!ref.token)return nullptr;for(const auto&[uid,d]:GetNativeContext(w.b)->plants){
  if(d.kind!=960||d.instanceToken!=ref.token)continue;auto*p=w.b->mPlants.DataArrayTryToGet(uid);if(p&&!p->mDead&&p->mNetId==ref.id)return p;}return nullptr;
}
bool TentacleOtherOwner41(const TentacleWorld41&w,FusionWorld269Reference ref)
{
 if(!w.Same())return false;for(const auto&[uid,s]:GetNativeContext(w.b)->worldRemainder269Aux){
  if(uid==w.uid||s.family!=NativeWorldRemainder269Family::Tentacle960_41)continue;auto*p=w.b->mProjectiles.DataArrayTryToGet(uid);
  if(!p||p->mDead||s.instanceToken!=uid)continue;
  for(auto assigned:s.jumpTargets41)if(TentacleRef41(assigned,ref))return true;
 }return false;
}
bool TentacleCheck41(Zombie*z,uint8_t mode,bool requireCollider)
{
 const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||!FusionUsesSource41Zombie(d->kind)||d->beforeDying)return false;
 const int status=GetNativeFusionZombieStatus(z);if(status==1||status==12||status==13||(status>=21&&status<=24)||status==44)return false;
 if(mode==2?(!z->mMindControlled||d->kind==237):z->mMindControlled)return false;
 if(!requireCollider)return true;const auto*c=GetNativeContext(z->mBoard);std::array<MiasmaPoint41,8>shape{};uint8_t count=0;bool enabled=false;
 return c&&c->zombieVisuals&&c->zombieVisuals->MiasmaRootCollider41(z,shape,count,enabled,true)&&enabled;
}
void TentacleSpeed41(Zombie*z,float speed)
{auto*d=GetNativeSourceZombieData(z);if(!d||d->originSpeed==speed)return;d->originSpeed=speed;if(!z->mDead)z->UpdateAnimSpeed();}
float TentacleSourceX41(Board*b,float x){return float((x-b->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8);}
float TentacleSourceY41(Board*b,float y){return float(2.3-(y-b->GridToPixelY(0,0)-50)/GetNativeFusionPixelsY(b));}
bool TentacleWater41(const TentacleWorld41&w,Zombie*z)
{
 auto*p=w.P();if(!p)return false;float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
 const int col=w.b->PixelToGridX(int(x),int(y)),row=z->mRow;int best=(std::numeric_limits<int>::max)(),waterCol=-1,waterRow=-1;
 for(int c=0;c<w.b->GetColumnCount();++c)for(int r=0;r<GetNativeFusionRowCount(w.b);++r){
  if(w.b->mPlantRow[r]!=PLANTROW_POOL)continue;const int distance=std::abs(c-col)+std::abs(r-row);
  if(distance<best){best=distance;waterCol=c;waterRow=r;}}
 if(waterCol<0)return true;const float sx=1.35f*waterCol-4.8f;float sy=0;if(!NativeSourceRowLandY313(w.b,sx,waterRow,sy))return false;
 auto*s=EditNativeWorldRemainder269AuxState(p);s->targetX=BoardX(w.b,sx);s->targetY=BoardY(w.b,sy+2.f);p->mRow=waterRow;return true;
}
int TentacleI32_41(int64_t value)
{const uint32_t bits=uint32_t(value);return bits&0x80000000u?int(int64_t(bits)-0x100000000LL):int(bits);}
bool TentacleGrab41(const TentacleWorld41&w,TentacleTarget41 target)
{
 auto*p=w.P();auto*z=TentacleTargetGet41(w,target);if(!p||!z)return false;auto*s=EditNativeWorldRemainder269AuxState(p);
 s->tentacle960_41.grab=true;if(s->tentacle960_41.grabAnchorAge<0)s->tentacle960_41.grabAnchorAge=p->mProjectileAge;
 const auto copy=*s;LawnNet::NetPlaySourceSound284(w.app,62,.5f);
 if(copy.type!=3&&!SourceSniper41Boss(GetNativeSourceZombieData(z)->kind)){
  GetNativeSourceZombieData(z)->sourceColliderEnabled41=false;TentacleSpeed41(z,0.f);p=w.P();if(!p)return true;s=EditNativeWorldRemainder269AuxState(p);
  if(std::none_of(s->jumpTargets41.begin(),s->jumpTargets41.end(),[&](auto r){return r.id==target.net&&r.token==target.token;}))s->jumpTargets41.push_back({target.net,target.token});
  return TentacleWater41(w,z);
 }
 const int report=TentacleParent41(w,copy.parent)?960:-1;
 const int64_t total=int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth; // Actual TotalFirstHealth uses both maxima.
 if(copy.type!=3){
  const float value=float(total)*.05f;const int raw=std::isfinite(value)&&double(value)>=-2147483648.&&double(value)<2147483648.?int(value):(std::numeric_limits<int>::min)();
  if(!CanApplyNativeSourceTypedDamage41(z,4,raw,report,false))return false;(void)ApplyNativeSourceTypedDamage41(z,4,raw,report,false);
 }else {
  float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;const int col=w.b->PixelToGridX(int(x),int(y)),row=z->mRow;
  const float sx=1.35f*col-4.8f;float sy=0;if(!NativeSourceRowLandY313(w.b,sx,row,sy))return false;
  const float dx=BoardX(w.b,sx),dy=BoardY(w.b,sy);const int doomRaw=TentacleI32_41(int64_t(copy.parentDamage)*6);
  const int raw=TentacleI32_41(total/2);
  if(!CanApplyNativeSourceTypedDamage41(z,1,raw,report,false)||!CanApplyNativeSourceDoom41(w.b,dx,dy,col,row,false,false,doomRaw,report))return false;
  (void)ApplyNativeSourceTypedDamage41(z,1,raw,report,false);if(!w.Same())return true;
  (void)ApplyNativeSourceDoom41(w.b,dx,dy,col,row,false,false,doomRaw,TentacleParent41(w,copy.parent)?960:-1);
 }
 if((p=w.P()))p->Die();return true;
}
bool TentacleGrabOver41(const TentacleWorld41&w,TentacleTarget41 target)
{
 auto*p=w.P();auto*z=TentacleTargetGet41(w,target);if(!p||!z)return false;const auto copy=*GetNativeWorldRemainder269AuxState(p);const int row=p->mRow;const float actualX=p->mPosX+20;
 // Source decrements count1 and queues Destroy before its remaining callbacks.
 p->Die();z=TentacleTargetGet41(w,target);if(!z)return true;z->mRow=row;
 if(!ApplyNativeSourceZombieChangeStatus2_41(z))return false;if(!w.Same())return true;
 LawnNet::NetPlaySourceSound284(w.app,75,.5f); // WaterSplat .3 Down is a deferred cosmetic tail.
 if(copy.type==2){
  const float sx=TentacleSourceX41(w.b,actualX);float sy=0;if(!NativeSourceRowLandY313(w.b,sx,row,sy))return false;
  auto*child=SpawnNativeExtendedZombieAtAxis313(w.b,237,z->mRow,sx,sy,true);if(!child)return false;
  if(auto*d=GetNativeSourceZombieData(child))TentacleSpeed41(child,d->originSpeed*.5f);
  // Source explicitly swaps this child body1/body2; Root renderer binds that
  // cosmetic branch separately. Do not infer it from all friendly237 actors.
 }
 if(copy.tentacle960_41.eat)if(auto*plant=TentacleParent41(w,copy.parent))return EatNativeSourceSea960_41(plant,10);
 return true;
}
bool UpdateNativeSourceTentacle960_41(Projectile*p)
{
 TentacleWorld41 w(p);auto*s=EditNativeWorldRemainder269AuxState(p);if(!s||!SourceTentacle960_41Valid(s->tentacle960_41))return false;
 // Prune actual destroyed component generations; no velocity/collider unwind.
 auto&assigned=s->jumpTargets41;assigned.erase(std::remove_if(assigned.begin(),assigned.end(),[&](auto r){return !TentacleTargetKey41(w,{r.id,r.token}).uid;}),assigned.end());
 auto key=TentacleTargetKey41(w,s->tentacle960_41.targetZombie);auto*z=TentacleTargetGet41(w,key);
 if(!z){
  s->tentacle960_41.targetZombie={};s->tentacle960_41.grab=false;p->mRotation=pi*.5f;
  std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(w.b,order))return false;
  double best=s->type==3?-1.:(std::numeric_limits<double>::max)();FusionWorld269Reference selected;
  for(auto uid:order){auto*q=w.b->mZombies.DataArrayTryToGet(uid);if(!TentacleCheck41(q,s->type,s->type!=3))continue;
   double value=0;if(s->type==3)value=float(int64_t(q->mBodyMaxHealth)+q->mHelmMaxHealth);
   else {float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(q,"Shadow",x,y))return false;value=std::hypot((x-p->mPosX-20)/kFusionBasePixelsX,(y-p->mPosY-20)/GetNativeFusionPixelsY(w.b));}
   if(s->type==3?value>best:value<best){best=value;selected={q->mNetId,GetNativeSourceZombieData(q)->instanceToken};}
  }
  s->tentacle960_41.targetZombie=selected;s->tentacle960_41.timer+=.01f;if(s->tentacle960_41.timer>15.f)p->Die();return true;
 }
 const FusionWorld269Reference ref{key.net,key.token};
 if(!TentacleCheck41(z,s->type,false)){TentacleSpeed41(z,1.f);if((p=w.P()))EditNativeWorldRemainder269AuxState(p)->tentacle960_41.targetZombie={};return true;}
 if(TentacleOtherOwner41(w,ref)){s->tentacle960_41.targetZombie={};return true;}
 float x=0,y=0;if(s->tentacle960_41.grab){x=s->targetX;y=s->targetY;p->mRotation=pi*.5f;}
 else {if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;y-=1.5f*float(GetNativeFusionPixelsY(w.b));}
 const double dx=(x-p->mPosX-20)/kFusionBasePixelsX,dy=(y-p->mPosY-20)/GetNativeFusionPixelsY(w.b),distance=std::hypot(dx,dy);
 const double factor=distance>0?(std::min)(1.,.06/distance):0.;
 if(!s->tentacle960_41.grab)p->mRotation=float(std::atan2(-dy,dx));
 Position(p,p->mPosX+20+float((x-p->mPosX-20)*factor),p->mPosY+20+float((y-p->mPosY-20)*factor));
 if(s->tentacle960_41.grab){
  const float sx=TentacleSourceX41(w.b,p->mPosX+20),sy=TentacleSourceY41(w.b,p->mPosY+20)-2.f;
  if(!SetNativeSourceAxis313(z,sx,sy))return false;if(distance*(1.-factor)<.1)return TentacleGrabOver41(w,key);
 }else if(distance*(1.-factor)<.1)return TentacleGrab41(w,key);
 return true;
}
}
bool IsNativeSourceTentacle960Holding41(const Zombie*z)
{
 const auto*c=z?GetNativeContext(z->mBoard):nullptr;const auto*d=GetNativeSourceZombieData(z);if(!c||!d||z->mDead)return false;
 for(const auto&[uid,s]:c->worldRemainder269Aux){if(s.family!=NativeWorldRemainder269Family::Tentacle960_41)continue;auto*p=z->mBoard->mProjectiles.DataArrayTryToGet(uid);
  if(!p||p->mDead||s.instanceToken!=uid)continue;for(auto ref:s.jumpTargets41)if(ref.id==z->mNetId&&ref.token==d->instanceToken)return true;}
 return false;
}
Projectile*CreateNativeSourceTentacle960_41(const NativePlant41Key&owner,uint8_t mode,int damage,float x,float y,float homeX,float homeY,int row)
{
 auto*plant=ResolveNativeAttributePlant41(owner);if(!plant||owner.kind!=960||mode>3||damage<0||row<0||row>=GetNativeFusionRowCount(owner.board)||
  !EnsureNativeWorldRemainder269Assets(owner.board,NativeWorldRemainder269Family::Tentacle960_41,mode))return nullptr;
 auto*p=CreateNativeAuxiliary269Carrier(owner.board,row,x,y);if(!p)return nullptr;auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return nullptr;}
 *s={};s->family=NativeWorldRemainder269Family::Tentacle960_41;s->instanceToken=owner.board->mProjectiles.DataArrayGetID(p);s->parent={plant->mNetId,owner.instanceToken};
 s->targetX=homeX;s->targetY=homeY;s->parentDamage=damage;s->type=mode;s->tentacle960_41.ready=true;return p;
}
void ProjectNativeSourceTentacle960Frame41(NativeSnapshotFrame&frame)
{
 for(auto&record:frame.worldRemainder269Aux){auto&s=record.data;if(s.family!=NativeWorldRemainder269Family::Tentacle960_41)continue;
  const auto zombie=[&](auto ref){return std::any_of(frame.zombieIdentities.begin(),frame.zombieIdentities.end(),[&](const auto&z){return z.id==ref.id&&z.data==ref.token;});};
  if(s.parent.id&&std::none_of(frame.plants.begin(),frame.plants.end(),[&](const auto&p){return p.id==s.parent.id&&p.data.instanceToken==s.parent.token&&p.data.kind==960;}))s.parent={};
  if(s.tentacle960_41.targetZombie.id&&!zombie(s.tentacle960_41.targetZombie))s.tentacle960_41.targetZombie={};
  s.jumpTargets41.erase(std::remove_if(s.jumpTargets41.begin(),s.jumpTargets41.end(),[&](auto ref){return !zombie(ref);}),s.jumpTargets41.end());
 }
}
