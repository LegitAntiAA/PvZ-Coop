// Source1494 IronCurve/StrikeIron/Impact: same real Coin UID throughout flight.
struct NativeSourceIronBatch41 {
 Board*b=nullptr;LawnApp*app=nullptr;uint64_t lifetime=0;uint32_t epoch=0;int bornTick=0;
 std::set<std::pair<uint32_t,uint32_t>> assigned;
 std::vector<NativeSourceIronItem41> items;
 bool Same()const{const auto*c=app&&app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==lifetime?GetNativeContext(b):nullptr;return c&&c->epoch==epoch&&!c->adventureTeardown;}
};
namespace SourceIronStrikeNative41 {
struct Key {
 std::shared_ptr<NativeSourceIronBatch41> group;uint32_t uid=0;uint16_t net=0;
 Coin* Get()const{if(!group||!group->Same())return nullptr;return ResolveNativeEquipment(group->b,net,uid);}
};
SourceIronVector41 ReadPosition(Coin*c,float z)
{auto*b=c->mBoard;return {(c->mPosX+20-b->GetCellCenterX(0,0))/float(kFusionBasePixelsX)-4.8f,2.3f-(c->mPosY+20-b->GridToPixelY(0,0)-50)/float(GetNativeFusionPixelsY(b)),z};}
void SetPosition(Coin*c,SourceIronVector41 p)
{auto*b=c->mBoard;c->mPosX=b->GetCellCenterX(0,0)+(p.x+4.8f)*float(kFusionBasePixelsX)-20;c->mPosY=b->GridToPixelY(0,0)+50+(2.3f-p.y)*float(GetNativeFusionPixelsY(b))-20;c->mX=c->mY=0;GetNativeEquipmentData(c)->sourceIronStrike41.currentZ=p.z;}
bool Target(Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||d->beforeDying||GetNativeFusionZombieStatus(z)==1||GetNativeFusionZombieHealth(z)<=0||z->mMindControlled)return false;
 const int status=GetNativeFusionZombieStatus(z);if(!SourceSquash41SearchStatus(status)&&status!=7&&status!=10)return false;
 std::array<MiasmaPoint41,8>poly;uint8_t n=0;bool enabled=false;return QueryNativeSourceRawRootCollider41(z,poly,n,enabled)&&enabled&&n>=3;
}
bool BoundsCenter(Zombie*z,SourceIronVector41&out)
{
 std::array<MiasmaPoint41,8>poly;uint8_t n=0;bool enabled=false;if(!QueryNativeSourceRawRootCollider41(z,poly,n,enabled)||!enabled||n<3)return false;
 float loX=poly[0].x,hiX=loX,loY=poly[0].y,hiY=loY;for(unsigned i=1;i<n;++i){loX=(std::min)(loX,poly[i].x);hiX=(std::max)(hiX,poly[i].x);loY=(std::min)(loY,poly[i].y);hiY=(std::max)(hiY,poly[i].y);}
 auto*b=z->mBoard;out={(.5f*(loX+hiX)-b->GetCellCenterX(0,0))/float(kFusionBasePixelsX)-4.8f,2.3f-(.5f*(loY+hiY)-b->GridToPixelY(0,0)-50)/float(GetNativeFusionPixelsY(b)),0};return true;
}
Zombie* Selected(const Key&key)
{auto*c=key.Get();if(!c)return nullptr;const auto&s=GetNativeEquipmentData(c)->sourceIronStrike41;auto*z=key.group->b->mZombies.DataArrayTryToGet(s.targetToken);return z&&z->mNetId==s.targetId?z:nullptr;}
Zombie* Choose(const Key&key)
{
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.group->b,order))return nullptr;std::vector<uint32_t>all,pool;
 for(auto uid:order){auto*z=key.group->b->mZombies.DataArrayTryToGet(uid);if(!Target(z))continue;all.push_back(uid);const auto*d=GetNativeSourceZombieData(z);if(!key.group->assigned.contains({uid,d->instanceToken}))pool.push_back(uid);}
 if(pool.empty()){key.group->assigned.clear();pool=std::move(all);}if(pool.empty())return nullptr;
 const auto uid=pool[size_t(Sexy::Rand(int(pool.size())))];auto*z=key.group->b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||!d)return nullptr;
 key.group->assigned.insert({uid,d->instanceToken});return z;
}
void Prepare(Coin*c,const NativePlant41Key&owner,float sourceZ,int raw)
{
 auto*d=GetNativeEquipmentData(c);ClearNativeEquipmentLease(owner.board,c->mNetId,d->instanceToken);d=GetNativeEquipmentData(c);if(!d)return;
 d->phase=NativeEquipmentPhase::IronStrike41;d->sourcePlantId=0;d->sourcePlantToken=0;d->claimSlot=255;d->disappear=false;d->flashing=false;d->weapon=false;d->gravity=0;c->mVelX=c->mVelY=0;c->mHitGround=true;
 if(auto*plant=owner.board->mPlants.DataArrayTryToGet(owner.fullUid)){const auto*pd=GetNativePlantData(plant);if(pd&&pd->instanceToken==owner.instanceToken&&pd->kind==owner.kind)c->mRenderOrder=Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,plant->mRow,30);}
 auto&s=d->sourceIronStrike41;s={};s.ready=true;s.batch=owner.fullUid;s.damage=raw;s.moveDuration=.4f+.3f;s.start=ReadPosition(c,sourceZ);s.moveStart=s.start;s.currentZ=sourceZ;s.hitVelocity={0,-24,0};s.originalBasis=d->attachmentBasis;
}
float Smooth(float t){t=std::clamp(t,0.f,1.f);return t*t*(3-2*t);}
struct Shape {float x=1,y=1,angle=0;};
Shape ReadShape(const std::array<float,4>&b)
{const float x=std::hypot(b[0],b[1]);return {x,(b[0]*b[3]-b[1]*b[2])/x,std::atan2(b[1],b[0])};}
std::array<float,4> Basis(Shape s)
{const float c=std::cos(s.angle),v=std::sin(s.angle);return {c*s.x,v*s.x,-v*s.y,c*s.y};}
float Angle(float a,float b,float t)
{return a+std::remainder(b-a,6.283185307179586f)*t;}
void Deform(Coin*c,const SourceIronStrike41State&s)
{
 const auto base=ReadShape(s.originalBasis),old=ReadShape(GetNativeEquipmentData(c)->attachmentBasis);
 const float stretch=1+std::clamp(SourceIronLength41(s.velocity)/18.f,0.f,1.f)*.3f,weight=1-std::exp(-14.f*.01f);
 Shape next;next.x=old.x+(base.x/stretch-old.x)*weight;next.y=old.y+(base.y*stretch-old.y)*weight;
 next.angle=Angle(old.angle,base.angle+std::clamp(-s.velocity.x*3.f,-28.f,28.f)*.017453292f,weight);GetNativeEquipmentData(c)->attachmentBasis=Basis(next);
}
void ImpactPose(Coin*c,const SourceIronStrike41State&s)
{
 const float t=std::clamp(s.impactElapsed/.18f,0.f,1.f),wave=std::sin(t*3.1415927f),blend=Smooth(t/.3f);
 const auto base=ReadShape(s.originalBasis),hit=ReadShape(s.impactBasis);
 Shape next;next.x=hit.x+(base.x*(1+wave*.45f)-hit.x)*blend;next.y=hit.y+(base.y*(1-wave*.5f)-hit.y)*blend;next.angle=Angle(hit.angle,base.angle,Smooth(t));
 GetNativeEquipmentData(c)->attachmentBasis=Basis(next);auto p=s.contact;p.y+=std::sin(std::clamp((t-.4f)/.6f,0.f,1.f)*3.1415927f)*.08f;SetPosition(c,p);
}
}
bool LaunchNativeSourceMagnetSquashIron1494_41(const NativePlant41Key&owner,int raw,const std::vector<NativeSourceIronItem41>&items)
{
 if(owner.kind!=1494||!FusionUsesSource41Plant(1494)||raw<0||!owner.app||owner.app->mBoard!=owner.board||GetNativeContextLifetimeSerial41(owner.board)!=owner.lifetimeSerial)return false;
 if(owner.app->NetIsClient()||!NativeSourceDamage41WorldSupported(owner.board))return false;
 auto*context=GetNativeContext(owner.board);if(!context||context->epoch!=owner.epoch||context->adventureTeardown)return false;if(items.empty())return true;
 auto group=std::make_shared<NativeSourceIronBatch41>();group->b=owner.board;group->app=owner.app;group->lifetime=owner.lifetimeSerial;group->epoch=owner.epoch;group->bornTick=owner.board->mMainCounter;group->items=items;
 context->sourceIronStrikeBatches41[owner.fullUid]=group;
 for(const auto&ref:items){if(!group->Same())return true;auto*c=ResolveNativeEquipment(owner.board,ref.id,ref.token);auto*d=GetNativeEquipmentData(c);if(!c||!d)continue;
  SourceIronStrikeNative41::Prepare(c,owner,ref.sourceZ,raw);
 }return true;
}
bool UpdateNativeSourceIronStrike41(Coin*c)
{
 using namespace SourceIronStrikeNative41;auto*d=GetNativeEquipmentData(c);if(!c||!d||d->phase!=NativeEquipmentPhase::IronStrike41)return false;
 if(c->mDead||c->mNetGhost||c->mApp->NetIsClient()||c->mApp->mBoard!=c->mBoard||c->mBoard->mPaused)return true;
 auto*context=GetNativeContext(c->mBoard);if(!context||context->adventureTeardown)return true;const auto found=context->sourceIronStrikeBatches41.find(d->sourceIronStrike41.batch);
 if(found==context->sourceIronStrikeBatches41.end())return true;const Key key{found->second,d->instanceToken,c->mNetId};if(!key.Get()||key.group->bornTick==c->mBoard->mMainCounter)return true;
 auto&s=d->sourceIronStrike41;
 if(s.impact){s.impactElapsed=(std::min)(.18f,s.impactElapsed+.01f);ImpactPose(c,s);if(s.impactElapsed>=.18f)RetireNativeEquipment(c,false);return true;}
 s.elapsed+=.01f;auto*z=Selected(key);
 if(!SourceIronStrikeNative41::Target(z)){
  if(s.attempts++>2){RetireNativeEquipment(c,false);return true;}z=Choose(key);if(!z){RetireNativeEquipment(c,false);return true;}
  s.targetToken=key.group->b->mZombies.DataArrayGetID(z);s.targetId=z->mNetId;
  SourceIronVector41 center;if(!BoundsCenter(z,center))return true;s.aim=center;s.aimVelocity={};
  if(s.aimed){s.moveStart=ReadPosition(c,s.currentZ);s.moveVelocity=s.velocity;s.moveBegin=s.elapsed-.01f;}
  s.moveDuration=(std::max)(.4f+.3f,SourceIronLength41(s.moveStart-(s.aim+SourceIronVector41{0,3,0}))/12.f);
  if(!s.aimed)s.moveVelocity={(s.aim.x-s.start.x<0?-1.f:1.f)*2.f*RandRangeFloat(.65f,1.f),6.f/s.moveDuration,0};
  s.aimed=true;c->mRenderOrder=Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,z->mRow,30);
 }
 SourceIronVector41 center;if(!BoundsCenter(z,center))return true;s.aim=SourceIronSmoothAim41(s.aim,center,s.aimVelocity,.01f);
 const float time=s.elapsed-s.moveBegin;
 if(time<s.moveDuration){const auto end=s.aim+SourceIronVector41{0,3,0};const auto p=SourceIronCurve41(s.moveStart,s.moveVelocity,end,{},time,s.moveDuration,s.velocity);SetPosition(c,p);s.velocity=s.velocity+s.aimVelocity*Smooth(time/s.moveDuration);}
 else if(time<s.moveDuration+.2f){SetPosition(c,s.aim+SourceIronVector41{0,3,0});s.velocity=s.aimVelocity;}
 else {
  const float fall=time-s.moveDuration-.2f;const auto offset=SourceIronCurve41({0,3,0},{},{},s.hitVelocity,fall,.25f,s.velocity);SetPosition(c,s.aim+offset);s.velocity=s.velocity+s.aimVelocity;
  if(fall>=.25f){if(!BoundsCenter(z,center)||!CanApplyNativeSourceTypedDamage41(z,11,s.damage,1494,false))return true;SetPosition(c,center);
   const int raw=s.damage;
   (void)ApplyNativeSourceTypedDamage41(z,11,raw,1494,false);if(!(c=key.Get()))return true;d=GetNativeEquipmentData(c);
   LawnNet::NetPlaySourceSound284(key.group->app,74,.5f,1.f);if(!(c=key.Get()))return true;d=GetNativeEquipmentData(c);
   auto&current=d->sourceIronStrike41;current.impact=true;current.impactElapsed=0;current.contact=ReadPosition(c,current.currentZ);current.impactBasis=d->attachmentBasis;return true;
  }
 }
 Deform(c,s);return true;
}
float NativeSourceIronStrike41Alpha(const Coin*c)
{const auto*d=GetNativeEquipmentData(c);if(!d||d->phase!=NativeEquipmentPhase::IronStrike41||!d->sourceIronStrike41.impact)return 1;return std::clamp((1-d->sourceIronStrike41.impactElapsed/.18f)/.35f,0.f,1.f);}
void RemoveNativeSourceIronStrikeCoin41(Coin*c)
{
 auto*context=GetNativeContext(c?c->mBoard:nullptr);const auto*d=GetNativeEquipmentData(c);if(!context||!d||d->phase!=NativeEquipmentPhase::IronStrike41)return;
 const auto found=context->sourceIronStrikeBatches41.find(d->sourceIronStrike41.batch);if(found==context->sourceIronStrikeBatches41.end())return;
 auto&items=found->second->items;const auto token=d->instanceToken;std::erase_if(items,[&](const auto&r){return r.id==c->mNetId&&r.token==token;});if(items.empty())context->sourceIronStrikeBatches41.erase(found);
}

bool NativeSourceIronStrikeTarget41(Zombie*z){return SourceIronStrikeNative41::Target(z);}
bool NativeSourceIronStrikeCenter41(Zombie*z,SourceIronVector41&v){return SourceIronStrikeNative41::BoundsCenter(z,v);}
