// Actual UmbrellaSquash/FumeSquash; included after the real shared Squash body.
struct NativeSourceUmbrellaSquash1495Batch41 {
 NativePlant41Key owner;std::map<std::pair<uint32_t,uint16_t>,int> assigned;std::map<uint32_t,int> born;
 bool Same()const{const auto*c=owner.app&&owner.app->mBoard==owner.board&&GetNativeContextLifetimeSerial41(owner.board)==owner.lifetimeSerial?GetNativeContext(owner.board):nullptr;return c&&c->epoch==owner.epoch&&!c->adventureTeardown;}
};
bool ApplyNativeSourceUmbrellaKnockBack1495_41(Zombie*z,float distance)
{NativePoisonRecipient41 key;if(!CaptureNativePoisonRecipient41(z,key)||!CanApplyNativeSourceKnockBackAllocated41(key,0))return false;if(!ApplyNativeSourceKnockBackAllocated41(key,distance,0))return false;z=ResolveNativePoisonRecipient41(key);return !z||(key.kind!=32&&key.kind!=34&&key.kind!=209)||NativeHeavyZombie313BActorLoseObject(z,0);}
namespace SquashRemainderNative41 {
bool World(const NativePlant41Key&k){const auto*c=k.app&&k.app->mBoard==k.board&&GetNativeContextLifetimeSerial41(k.board)==k.lifetimeSerial?GetNativeContext(k.board):nullptr;return c&&c->epoch==k.epoch&&!c->adventureTeardown;}
SourceIronVector41 Read(Board*b,float x,float y){return {(x-b->GetCellCenterX(0,0))/float(kFusionBasePixelsX)-4.8f,2.3f-(y-b->GridToPixelY(0,0)-50)/float(GetNativeFusionPixelsY(b)),0};}
void Pixels(Board*b,SourceIronVector41 v,float&x,float&y){x=b->GetCellCenterX(0,0)+(v.x+4.8f)*float(kFusionBasePixelsX);y=b->GridToPixelY(0,0)+50+(2.3f-v.y)*float(GetNativeFusionPixelsY(b));}
bool PlantPoint(Plant*p,const char*path,SourceIronVector41&v){float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,path,x,y))return false;v=Read(p->mBoard,x,y);return true;}
bool ZombiePoint(Zombie*z,SourceIronVector41&v){float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;v=Read(z->mBoard,x,y);return true;}
SourceSquashRecipient41 Ref(Zombie*z){return {z->mNetId,z->mBoard->mZombies.DataArrayGetID(z)};}
Zombie* Resolve(Board*b,SourceSquashRecipient41 r){auto*z=b->mZombies.DataArrayTryToGet(r.token);return z&&!z->mDead&&z->mNetId==r.id?z:nullptr;}
float Smooth(float t){t=std::clamp(t,0.f,1.f);return t*t*(3-2*t);}
bool Active(Plant*p){return !p->mDead&&!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p)&&GetNativePlantData(p)->animationSpeed>0;}
bool Alive(Zombie*z){const auto*d=GetNativeSourceZombieData(z);return z&&!z->mDead&&d&&d->health>0&&!d->beforeDying&&!z->mMindControlled;}
bool Land(Zombie*z){return Alive(z)&&SourceSquash41SearchStatus(GetNativeFusionZombieStatus(z));}
bool KnockTarget(Plant*p,Zombie*z){if(!Alive(z)||!FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),false,GetNativeSourceZombieData(z)->beforeDying)||z->mRow!=p->mRow||FusionSourceZombieIsDriver313(GetNativeSourceZombieData(z)->kind))return false;std::array<MiasmaPoint41,8>poly;uint8_t n=0;bool enabled=false;return QueryNativeSourceRawRootCollider41(z,poly,n,enabled)&&enabled&&n>=3;}
bool Circle(Plant*p,Zombie*z,float radius){SourceIronVector41 point;if(!PlantPoint(p,"",point))return false;point.y+=.5f;float x=0,y=0;Pixels(p->mBoard,point,x,y);std::array<MiasmaPoint41,8>poly;uint8_t n=0;bool enabled=false;if(!QueryNativeSourceRawRootCollider41(z,poly,n,enabled)||!enabled)return false;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));for(unsigned i=0;i<n;++i){poly[i].x=(poly[i].x-x)/px;poly[i].y=(poly[i].y-y)/py;}bool hit=false;return TryMiasmaCirclePolygon41(0,0,radius,{poly.data(),n},hit)&&hit;}
bool UseBlock(Plant*p){auto&v=GetNativePlantData(p)->sourceUmbrellaSquash1495_41;if(!Active(p)||v.blockCount>=3)return false;++v.blockCount;if(!v.blocking){v.blocking=true;v.blockQueued=true;}return true;}
bool EmptyAttribute(const NativePlant41Key&k){return ResolveNativeAttributePlant41(k)!=nullptr;}
bool BlockImpact(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto&s=GetNativePlantData(p)->sourceUmbrellaSquash1495_41;const auto pending=std::move(s.pending);s.pending.clear();std::vector<SourceSquashRecipient41> targets;
 if(Active(p))for(auto ref:pending)if(auto*z=Resolve(key.board,ref);KnockTarget(p,z))targets.push_back(ref);if(targets.empty())return true;
 LawnNet::NetPlaySourceSound284(key.app,106,.5f,1.f);if(!(p=ResolveNativeAttributePlant41(key)))return true;
 const float distance=GetNativeDefenderPotKind(p)==1133?3.f:2.f;
 for(auto ref:targets){if(!(p=ResolveNativeAttributePlant41(key)))return true;auto*z=Resolve(key.board,ref);SourceIronVector41 before;if(!z||!ZombiePoint(z,before))continue;
  if(!ApplyNativeSourceUmbrellaKnockBack1495_41(z,distance))return false; // Real virtual79/default reason0 plus source Pogo.LoseJumper(0) tail.
  if(!(p=ResolveNativeAttributePlant41(key)))return true;z=Resolve(key.board,ref);SourceIronVector41 after;if(z&&Alive(z)&&ZombiePoint(z,after)&&after.x>before.x+.0001f)(void)ApplyNativeSourceTypedDamage41(z,0,600,1495,false);
 }
 if((p=ResolveNativeAttributePlant41(key)))(void)ApplyNativeSourcePlantDamage(p,targets.size()==1?100:targets.size()<5?150:250,0);return true;
}
bool GatherKnock(Plant*p)
{
 auto*d=GetNativePlantData(p);if(!Active(p)||d->sourceUmbrellaSquash1495_41.blockCount>=3||d->sourceAttribute41.remaining>0)return true;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(p,boxes))return false;bool touched=false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!KnockTarget(p,z))continue;std::array<MiasmaPoint41,8>poly;uint8_t n=0;bool enabled=false;if(!QueryNativeSourceRawRootCollider41(z,poly,n,enabled)||!enabled)continue;
  for(const auto&box:boxes){std::array<MiasmaPoint41,4>a;for(unsigned i=0;i<4;++i)a[i]={box.corners[i][0],box.corners[i][1]};if(SourceUmbrella41PolygonsTouch(a,{poly.data(),n})){touched=true;break;}}if(touched)break;}
 if(!touched)return true;std::vector<SourceSquashRecipient41> hits;for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(KnockTarget(p,z)&&Circle(p,z,2))hits.push_back(Ref(z));}
 if(hits.empty()||!UseBlock(p))return true;d=GetNativePlantData(p);d->sourceAttribute41.remaining=1;
 for(auto ref:hits)if(std::none_of(d->sourceUmbrellaSquash1495_41.pending.begin(),d->sourceUmbrellaSquash1495_41.pending.end(),[&](auto r){return r.id==ref.id&&r.token==ref.token;}))d->sourceUmbrellaSquash1495_41.pending.push_back(ref);return true;
}
Zombie* BodyTarget(Plant*p)
{
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;SourceIronVector41 own;if(!PlantPoint(p,"Shadow",own))return nullptr;Zombie*best=nullptr;float closest=std::numeric_limits<float>::max();bool same=false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!NativeSourceIronStrikeTarget41(z)||!Land(z)||(!SourceSquash41HitStatus(GetNativeFusionZombieStatus(z),false)&&GetNativeFusionZombieStatus(z)!=7))continue;SourceIronVector41 pos;if(!ZombiePoint(z,pos))return nullptr;const auto delta=pos-own;const float distance=delta.x*delta.x+delta.y*delta.y;const bool row=z->mRow==p->mRow;if(!best||(row&&!same)||(row==same&&distance<closest)){best=z;same=row;closest=distance;}}
 return best;
}
bool ReparentCrown(Plant*p)
{
 auto&s=GetNativePlantData(p)->sourceUmbrellaSquash1495_41;std::array<float,6>a,b;if(!GetNativeSourcePlantNodeTransform(p,"Umbrellaleaf_body",a)||!GetNativeSourcePlantNodeTransform(p,"leaves",b))return false;const float det=a[0]*a[3]-a[1]*a[2];if(std::abs(det)<1e-12f)return false;
 s.crownLocal={(a[3]*b[0]-a[2]*b[1])/det,(-a[1]*b[0]+a[0]*b[1])/det,(a[3]*b[2]-a[2]*b[3])/det,(-a[1]*b[2]+a[0]*b[3])/det,(a[3]*(b[4]-a[4])-a[2]*(b[5]-a[5]))/det,(-a[1]*(b[4]-a[4])+a[0]*(b[5]-a[5]))/det};s.reparented=true;return true;
}
bool BodyUpdate(Plant*p)
{
 auto*d=GetNativePlantData(p);auto&s=d->sourceUmbrellaSquash1495_41;const auto*shell=GetNativePlantData(p->mBoard->GetPumpkinAt(p->mPlantCol,p->mRow));const bool held=shell&&shell->kind==1202&&!p->mBoard->IsPoolSquare(p->mPlantCol,p->mRow);
 if(s.blockCount>=3&&!s.squashReady&&!s.blocking&&!held){if(!ReparentCrown(p))return false;s.squashReady=true;s.exhaustQueued=true;}
 if(!s.squashReady||s.jumping||held)return true;auto*z=BodyTarget(p);if(!z)return true;SourceIronVector41 target,own;if(!ZombiePoint(z,target)||!PlantPoint(p,"Shadow",own))return false;
 d->waterTargetId=z->mNetId;d->waterTargetToken=p->mBoard->mZombies.DataArrayGetID(z);if(!PlantPoint(p,"",s.root))return false;s.originalTarget=target;s.row=uint8_t(z->mRow);s.jumpTick=uint32_t(p->mBoard->mMainCounter);s.jumping=true;
 d->sourceAttack41.timeline.shootQueued=target.x<=own.x;d->sourceAttack41.timeline.shoot2Queued=target.x>own.x;LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(72,73)),.5f,1.f);return true;
}
bool BodyAttack(Plant*p)
{auto&s=GetNativePlantData(p)->sourceUmbrellaSquash1495_41;if(s.attackStarted)return true;if(s.moving){s.attackPending=true;return true;}s.attackStarted=true;s.attackPending=false;p->mRow=s.row;return SquashTail4Attack41(p);}
bool BodyMove(Plant*p)
{
 auto*d=GetNativePlantData(p);auto&s=d->sourceUmbrellaSquash1495_41;SourceIronVector41 start;if(!PlantPoint(p,"Shadow",start))return false;auto end=s.originalTarget+SourceIronVector41{0,1.75f,0};
 auto*z=p->mBoard->mZombies.DataArrayTryToGet(d->waterTargetToken);if(z&&!z->mDead&&z->mNetId==d->waterTargetId){SourceIronVector41 pos;if(!ZombiePoint(z,pos))return false;const float elapsed=std::max(.001f,float(uint32_t(p->mBoard->mMainCounter)-s.jumpTick)*.01f);end=pos+SourceIronVector41{(pos.x-s.originalTarget.x)/elapsed*.5f,1.75f,0};s.row=uint8_t(z->mRow);}
 const float length=SourceIronLength41(end-start);s.start=start;s.end=end;s.elapsed=0;s.duration=std::min(length/(8.f*(length>2?length*.5f:1.f)),.1f/std::max(.01f,d->sourceTowerNutSpeed41));s.moving=s.duration>0;RemoveNativeSourcePlantListOrder41(p);return true;
}
bool Motion(Plant*p)
{
 auto&s=GetNativePlantData(p)->sourceUmbrellaSquash1495_41;if(!s.moving)return true;const float t=std::clamp(s.elapsed/s.duration,0.f,1.f),ease=t<.5f?2*t*t:1-2*(1-t)*(1-t);SourceIronVector41 now;if(!PlantPoint(p,"Shadow",now))return false;
 s.root=s.root+(s.start+(s.end-s.start)*ease-now);if(s.elapsed>=s.duration){s.moving=false;s.root=s.root+(s.end-(s.start+(s.end-s.start)*ease));if(s.attackPending)return BodyAttack(p);}else s.elapsed+=.01f;return true;
}
bool FumeTarget(Plant*p,Zombie*z)
{if(!Alive(z)||!FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),false,GetNativeSourceZombieData(z)->beforeDying))return false;SourceIronVector41 target,own;if(!ZombiePoint(z,target)||!PlantPoint(p,"Shadow",own))return false;const float left=-10.f,right=1.35f*float(p->mBoard->GetColumnCount()-1)-4.8f+1.85f;return target.x>=left&&target.x<right;}
void ResetFume(Plant*p,bool hide)
{auto&s=GetNativePlantData(p)->sourceFumeSquash1498_41;s.phase=0;s.elapsed=s.returnTime=0;s.target={};if(hide){s.visible=false;s.layer={};s.layer.ready=true;s.layer.phase=SourceAttackPhase41(17);s.events=0;}}
bool UpdateLanding(Plant*p)
{auto&s=GetNativePlantData(p)->sourceFumeSquash1498_41;auto*z=Resolve(p->mBoard,s.target);if(FumeTarget(p,z)){if(!ZombiePoint(z,s.landing))return false;s.row=uint8_t(z->mRow);}return true;}
bool FumePositions(Plant*p,float t,bool falling)
{auto&s=GetNativePlantData(p)->sourceFumeSquash1498_41;const float horizontal=Smooth(t),vertical=falling?t*t*t:1-std::pow(1-t,3.f);for(unsigned i=0;i<2;++i){auto aim=s.landing;aim.x+=i?.2f:-.2f;if(!falling)aim.y+=2.25f;auto v=s.start[i]+(aim-s.start[i])*horizontal;v.y=s.start[i].y+(aim.y-s.start[i].y)*vertical;if(!falling)v.y+=(1-t)*t*3*(1-t)*(std::max(s.start[i].y-aim.y,0.f)+.75f);s.position[i]=v;}return true;}
bool BeginFumeJump(Plant*p)
{
 auto*d=GetNativePlantData(p);if(d->sourceAttribute41.remaining!=0||d->sourceFumeSquash1498_41.phase)return true;ResetFume(p,false);auto&s=d->sourceFumeSquash1498_41;SourceIronVector41 own;if(!PlantPoint(p,"Shadow",own))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;Zombie*best=nullptr;float nearest=std::numeric_limits<float>::max();bool same=false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!FumeTarget(p,z))continue;SourceIronVector41 v;if(!ZombiePoint(z,v))return false;const float distance=SourceIronLength41(v-own);const bool row=z->mRow==p->mRow;if(!best||(row&&!same)||(row==same&&distance<nearest)){best=z;nearest=distance;same=row;}}
 if(!best){ResetFume(p,true);return true;}s.target=Ref(best);s.visible=true;if(!UpdateLanding(p))return false;
 for(unsigned i=0;i<2;++i){const char*root=i?"RightSquash":"LeftSquash";const char*body=i?"RightSquash/Squash_body":"LeftSquash/Squash_body";SourceIronVector41 v;if(!PlantPoint(p,root,v))return false;std::array<float,6>matrix;if(!GetNativeSourcePlantNodeTransform(p,body,matrix))return false;float bottom=-std::numeric_limits<float>::max();for(auto point:SourceFumeSquash1498BodyVertices41)bottom=std::max(bottom,matrix[1]*point[0]+matrix[3]*point[1]+matrix[5]);v.y=Read(p->mBoard,0,bottom).y;s.start[i]=s.position[i]=v;}
 s.phase=1;s.elapsed=0;return true;
}
bool FumeCrash(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto&s=GetNativePlantData(p)->sourceFumeSquash1498_41;if(s.phase!=3)return true;FumePositions(p,1,true);s.phase=4;s.returnTime=0;const int row=s.row;const auto positions=s.position;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 for(auto uid:order)for(unsigned i=0;i<2;++i){if(!(p=ResolveNativeAttributePlant41(key)))return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);if(!z||z->mRow!=row||!FumeTarget(p,z))continue;SourceIronVector41 pos;if(!ZombiePoint(z,pos))return false;if(std::abs(pos.x-positions[i].x)>.65f)continue;int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;raw=std::bit_cast<int32_t>(uint32_t(raw)*20U);if(!CanApplyNativeSourceTypedDamage41(z,11,raw,1498,false))return false;(void)ApplyNativeSourceTypedDamage41(z,11,raw,1498,false);}
 if((p=ResolveNativeAttributePlant41(key))){LawnNet::NetPlaySourceSound284(key.app,74,.5f,1.f);if((p=ResolveNativeAttributePlant41(key))){key.board->ShakeBoard(1,4);if((p=ResolveNativeAttributePlant41(key)))GetNativePlantData(p)->sourceAttribute41.remaining=10;}}return true;
}
bool FumeTick(Plant*p)
{auto&s=GetNativePlantData(p)->sourceFumeSquash1498_41;if(!s.phase)return true;if(s.phase==4){s.returnTime+=.01f;if(s.returnTime>=1)ResetFume(p,true);return true;}if(s.layer.phase!=SourceAttackPhase41(18)){ResetFume(p,false);return true;}if(s.phase==2){return UpdateLanding(p)&&FumePositions(p,1,false);}const bool fall=s.phase==3;s.elapsed+=NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished?0.f:.01f*GetNativePlantData(p)->sourceTowerNutSpeed41*GetNativeSourceAttackSpeedFactor41(p);if(!fall&&!UpdateLanding(p))return false;return FumePositions(p,std::clamp(s.elapsed/.21666667f,0.f,1.f),fall);}
bool ShootFume(Plant*p)
{NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;if(!FireNativeSource41Fume(p))return false;if(!(p=ResolveNativeAttributePlant41(key)))return true;auto*d=GetNativePlantData(p);if(d->sourceAttribute41.remaining==0&&!d->sourceFumeSquash1498_41.phase){d->sourceFumeSquash1498_41.visible=true;d->sourceFumeSquash1498_41.queued=true;LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(72,73)),.5f,1.f);}return true;}
bool Event(Plant*p,FusionSourceGraph313Event e,int32_t)
{
 using E=FusionSourceGraph313Event;auto*d=GetNativePlantData(p);
 if(d->kind==1495){switch(e){case E::UmbrellaSquashBlockImpact1495_41:return BlockImpact(p);case E::UmbrellaSquashFinishBlock1495_41:d->sourceUmbrellaSquash1495_41.blocking=false;d->sourceUmbrellaSquash1495_41.pending.clear();return true;case E::PlantSquashAnimMove41:return BodyMove(p);case E::PlantAttackZombie41:return BodyAttack(p);case E::PlantSquashDie41:p->Die(0);return true;default:return false;}}
 auto&s=d->sourceFumeSquash1498_41;switch(e){case E::PlantAnimShoot41:return ShootFume(p);case E::FumeSquashJumpStart1498_41:return BeginFumeJump(p);case E::FumeSquashJumpEnd1498_41:if(s.phase==1){s.phase=2;s.elapsed=0;return UpdateLanding(p)&&FumePositions(p,1,false);}return true;case E::FumeSquashFallStart1498_41:if(s.phase==2){if(!UpdateLanding(p))return false;s.start=s.position;s.phase=3;s.elapsed=0;}return true;case E::FumeSquashFallEnd1498_41:return FumeCrash(p);default:return false;}
}
}
bool IsNativeSourceSquashRemainder41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&SourceSquashRemainder41Kind(d->kind)&&FusionUsesSource41Plant(d->kind);}
bool IsNativeSourceUmbrellaSquash1495_41(const Plant*p){return IsNativeSourceSquashRemainder41(p)&&GetNativePlantData(p)->kind==1495;}
bool NativeSourceUmbrellaSquash1495CanBlock41(const Plant*p){return IsNativeSourceUmbrellaSquash1495_41(p)&&SquashRemainderNative41::Active(const_cast<Plant*>(p))&&GetNativePlantData(p)->sourceUmbrellaSquash1495_41.blockCount<3;}
bool NativeSourceSquashRemainderInvincible41(const Plant*p){return IsNativeSourceUmbrellaSquash1495_41(p)&&GetNativePlantData(p)->sourceUmbrellaSquash1495_41.jumping;}
bool ReadNativeSourceSquashRemainder41Input(const Plant*p,FusionSourceGraph313Parameters&i)
{const auto*d=GetNativePlantData(p);if(!IsNativeSourceSquashRemainder41(p))return false;i.speed=d->sourceTowerNutSpeed41*GetNativeSourceAttackSpeedFactor41(p);if(d->kind==1495){const auto&s=d->sourceUmbrellaSquash1495_41;if(s.blockQueued)i.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantBlock41);if(s.exhaustQueued)i.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantUmbrellaExhausted1495_41);}else if(d->sourceFumeSquash1498_41.queued)i.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantSmallSquash1498_41);return true;}
bool ConsumeNativeSourceSquashRemainder41Input(Plant*p,FusionSourceGraph313TriggerMask mask)
{auto*d=GetNativePlantData(p);if(!IsNativeSourceSquashRemainder41(p))return false;if(d->kind==1495){auto&s=d->sourceUmbrellaSquash1495_41;if(mask&FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantBlock41))s.blockQueued=false;if(mask&FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantUmbrellaExhausted1495_41))s.exhaustQueued=false;if(mask&FusionSourceGraph313Trigger(FusionSourceGraph313Param::SquashLookRight41))d->sourceAttack41.timeline.shoot2Queued=false;}else if(mask&FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantSmallSquash1498_41))d->sourceFumeSquash1498_41.queued=false;return true;}
bool ReadNativeSourceFumeSquash1498Layer41(const Plant*p,SourceAttackTimeline41&t,uint32_t&e){const auto*d=GetNativePlantData(p);if(!d||d->kind!=1498)return false;t=d->sourceFumeSquash1498_41.layer;e=d->sourceFumeSquash1498_41.events;return true;}
bool WriteNativeSourceFumeSquash1498Layer41(Plant*p,const SourceAttackTimeline41&t,uint32_t e){auto*d=GetNativePlantData(p);if(!d||d->kind!=1498)return false;d->sourceFumeSquash1498_41.layer=t;d->sourceFumeSquash1498_41.events=e;return true;}
bool InitializeNativeSourceSquashRemainder41(Plant*p)
{
 using namespace SquashRemainderNative41;if(!IsNativeSourceSquashRemainder41(p)||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||p->mNetGhost||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return false;auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(d->kind);if(!def||!def->hasStats)return false;
 d->animationSpeed=RandRangeFloat(.9f,1.1f);d->sourceTowerNutSpeed41=RandRangeFloat(.9f,1.1f);const bool fume=d->kind==1498;const float countdown=fume?def->attackIntervalSeconds*RandRangeFloat(.2f,.8f):0;
 if(!TryInitializeSourcePlantAttack41(fume?SourcePlantAttack41Policy::Shooter:SourcePlantAttack41Policy::DamageOnly,def->damage,fume?def->attackIntervalSeconds:0,countdown,d->sourceAttack41))return false;
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41(17);d->sourceAttribute41={true,0,-1,0,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};d->batchMode=d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->damageStage=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;d->waterTargetId=d->waterTargetToken=0;
 if(fume){auto&s=d->sourceFumeSquash1498_41;s={};s.ready=true;s.visible=true;s.layer.ready=true;s.layer.phase=SourceAttackPhase41(17);}else{auto&s=d->sourceUmbrellaSquash1495_41;s={};s.ready=true;s.row=uint8_t(p->mRow);if(!PlantPoint(p,"",s.root))return false;}
 p->mState=STATE_READY;p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool UpdateNativeSourceSquashRemainder41(Plant*p)
{
 using namespace SquashRemainderNative41;if(!IsNativeSourceSquashRemainder41(p))return false;if(!Host(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,EmptyAttribute);if(!(p=ResolveNativeAttributePlant41(key)))return true;auto*d=GetNativePlantData(p);const bool active=Active(p);
 if(key.kind==1495){if(!active)return true;if(!Motion(p)||!(p=ResolveNativeAttributePlant41(key)))return true;if(!(key.board->mMainCounter&1)){if(!GatherKnock(p)||!BodyUpdate(p))return true;}if((p=ResolveNativeAttributePlant41(key)))(void)AdvanceNativeSourcePlantGraph41(key,SourceUmbrellaSquash1495Profile41(),.01f,true,Event);return true;}
 if(!(key.board->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,active,direct))return true;d->sourceAttack41.parent=parent;if(direct&&!ShootFume(p))return true;if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);parent=d->sourceAttack41.parent;if(!TryFinishSourceShooterFixed41(parent,.02f,active))return true;d->sourceAttack41.parent=parent;}
 if(!StepNativeSourceAttack41(p,.01f,d->sourceTowerNutSpeed41,active)||!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);if(active&&d->sourceAttack41.countdown<0){d->sourceAttack41.countdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f);if(FindNativeBaseShooterTarget(p,p->mRow))d->sourceAttack41.timeline.shootQueued=true;}
 if(!FumeTick(p)||!active)return true;const SourcePlantGraph41Profile*profiles[]={&SourceFumeSquash1498Profile41(),&SourceFumeSquash1498LayerProfile41()};const bool secondary[]={false,false};(void)AdvanceNativeSourcePlantGraphs41(key,profiles,2,.01f,secondary,Event);return true;
}
void RemoveNativeSourceSquashRemainder41(Plant*p){if(IsNativeSourceSquashRemainder41(p)&&GetNativePlantData(p)->kind==1498)SquashRemainderNative41::ResetFume(p,false);}
bool GetNativeSourceSquashRemainderPose41(const Plant*p,SourceAttackTimelinePose41&out)
{if(!IsNativeSourceSquashRemainder41(p))return false;const auto*d=GetNativePlantData(p);const auto&g=d->kind==1495?SourceUmbrellaSquash1495Profile41():SourceFumeSquash1498Profile41();const auto&t=d->sourceAttack41.timeline;if(!SourceSquashRemainderAttack41Valid(d->kind,d->sourceAttack41,d->batchShotCount))return false;const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&clock){const auto&s=g.graph->states[SourcePlantGraph41Index(g,phase)];name=s.nativeTrack;clock=float((double(loops)*s.duration+seconds)/(s.speed*d->animationSpeed));};out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;}

namespace SquashRemainderNative41 {
Projectile* Flight(Board*b,uint32_t uid,uint16_t net){auto*q=b->mProjectiles.DataArrayTryToGet(uid);const auto*d=GetNativeWorldRemainder269AuxState(q);return q&&!q->mDead&&q->mNetId==net&&d&&d->family==NativeWorldRemainder269Family::UmbrellaSquashProjectile1495_41?q:nullptr;}
void Place(Projectile*q,SourceIronVector41 v){float x=0,y=0;Pixels(q->mBoard,v,x,y);q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);}
void Release(NativeSourceUmbrellaSquash1495Batch41&g,const SourceIronStrike41State&s){if(!s.targetToken)return;auto i=g.assigned.find({s.targetToken,s.targetId});if(i==g.assigned.end())return;if(--i->second<=0)g.assigned.erase(i);}
Zombie* Choose(NativeSourceUmbrellaSquash1495Batch41&g)
{std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(g.owner.board,order))return nullptr;std::vector<uint32_t>pool;int least=INT32_MAX;for(auto uid:order){auto*z=g.owner.board->mZombies.DataArrayTryToGet(uid);if(!NativeSourceIronStrikeTarget41(z))continue;auto i=g.assigned.find({uid,z->mNetId});const int n=i==g.assigned.end()?0:i->second;if(n<least){least=n;pool.clear();}if(n==least)pool.push_back(uid);}if(pool.empty())return nullptr;const auto uid=pool[size_t(Sexy::Rand(int(pool.size())))];auto*z=g.owner.board->mZombies.DataArrayTryToGet(uid);if(z)++g.assigned[{uid,z->mNetId}];return z;}
void Deform(SourceUmbrellaSquash1495Projectile41&v)
{auto&s=v.motion;const float oldX=std::hypot(v.basis[0],v.basis[1]),oldY=(v.basis[0]*v.basis[3]-v.basis[1]*v.basis[2])/oldX,oldAngle=std::atan2(v.basis[1],v.basis[0]);const float stretch=1+std::clamp(SourceIronLength41(s.velocity)/18.f,0.f,1.f)*.3f,w=1-std::exp(-14.f*.01f);const float x=oldX+(1/stretch-oldX)*w,y=oldY+(stretch-oldY)*w,angle=oldAngle+std::remainder(std::clamp(-s.velocity.x*3.f,-28.f,28.f)*.017453292f-oldAngle,6.283185307f)*w;const float c=std::cos(angle),a=std::sin(angle);v.basis={c*x,a*x,-a*y,c*y};}
void ImpactPose(Projectile*q,SourceUmbrellaSquash1495Projectile41&v)
{auto&s=v.motion;const float t=std::clamp(s.impactElapsed/.18f,0.f,1.f),wave=std::sin(t*3.1415927f),mix=Smooth(t/.3f),oldX=std::hypot(s.impactBasis[0],s.impactBasis[1]),oldY=(s.impactBasis[0]*s.impactBasis[3]-s.impactBasis[1]*s.impactBasis[2])/oldX;const float x=oldX+(1+wave*.45f-oldX)*mix,y=oldY+(1-wave*.5f-oldY)*mix,angle=std::atan2(s.impactBasis[1],s.impactBasis[0])*(1-Smooth(t));v.basis={std::cos(angle)*x,std::sin(angle)*x,-std::sin(angle)*y,std::cos(angle)*y};auto p=s.contact;p.y+=std::sin(std::clamp((t-.4f)/.6f,0.f,1.f)*3.1415927f)*.08f;Place(q,p);}
}
bool BlockNativeSourceUmbrellaSquash1495_41(Plant*p,Projectile*q)
{
 using namespace SquashRemainderNative41;if(!NativeSourceUmbrellaSquash1495CanBlock41(p)||!q||q->mDead||q->mNetGhost||q->mApp->NetIsClient()||p->mBoard!=q->mBoard)return false;const auto*shot=GetNativeProjectileData(q);if(!shot||!shot->sourceRevision41||shot->sourceBlocked41||shot->sourceMovingWay41!=8)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||key.board->mProjectiles.mSize>=key.board->mProjectiles.mMaxSize)return false;auto*c=GetNativeContext(key.board);SourceFrozenBulletVisual41 frozen;float x=0,y=0;int raw=0;if(!c||!c->visuals||!GetNativeSourceAttackDamage41(p,raw)||!c->visuals->CaptureProjectileVisual41(q,frozen,x,y))return false;
 const auto kind=shot->kind;const uint32_t original=key.board->mProjectiles.DataArrayGetID(q);const uint16_t net=q->mNetId;auto*copy=CreateNativeAuxiliary269Carrier(key.board,q->mRow,x,y);if(!copy)return false;
 if(!UseBlock(p)){copy->Die();return false;}auto*aux=EditNativeWorldRemainder269AuxState(copy,true);if(!aux){copy->Die();return false;}*aux={};aux->family=NativeWorldRemainder269Family::UmbrellaSquashProjectile1495_41;aux->instanceToken=key.board->mProjectiles.DataArrayGetID(copy);auto&v=aux->umbrellaSquash1495_41;v.ready=true;v.frozen=std::move(frozen);auto&s=v.motion;s.ready=true;s.batch=key.fullUid;s.damage=raw/3;s.moveDuration=.7f;s.start=Read(key.board,x,y);s.moveStart=s.start;s.hitVelocity={0,-24,0};s.originalBasis={1,0,0,1};
 auto&group=c->sourceUmbrellaSquash1495Batches41[key.fullUid];if(!group){group=std::make_shared<NativeSourceUmbrellaSquash1495Batch41>();group->owner=key;}group->born[aux->instanceToken]=key.board->mMainCounter;
 q=key.board->mProjectiles.DataArrayTryToGet(original);if(q&&!q->mDead&&q->mNetId==net){GetNativeProjectileData(q)->sourceBlocked41=true;AddNativeSourceStarMissionCount41(key.board,53);LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);if(World(key)){q=key.board->mProjectiles.DataArrayTryToGet(original);if(q&&!q->mDead&&q->mNetId==net)q->Die();}}
 if((kind==3||kind==233)&&(p=ResolveNativeAttributePlant41(key))){if(kind==233)(void)SetNativeSourcePlantCurse41(p,10.f);if((p=ResolveNativeAttributePlant41(key))){(void)ApplyNativeSourcePlantDamage(p,100,0);if((p=ResolveNativeAttributePlant41(key)))p->mEatenFlashCountdown=25;}}return true;
}
bool UpdateNativeSourceUmbrellaSquash1495Projectile41(Projectile*q)
{
 using namespace SquashRemainderNative41;auto*aux=EditNativeWorldRemainder269AuxState(q);if(!aux||aux->family!=NativeWorldRemainder269Family::UmbrellaSquashProjectile1495_41)return false;if(q->mDead||q->mNetGhost||q->mApp->NetIsClient()||q->mBoard->mPaused)return true;auto*c=GetNativeContext(q->mBoard);if(!c)return true;const auto found=c->sourceUmbrellaSquash1495Batches41.find(aux->umbrellaSquash1495_41.motion.batch);if(found==c->sourceUmbrellaSquash1495Batches41.end()){q->Die();return true;}auto group=found->second;const auto uid=q->mBoard->mProjectiles.DataArrayGetID(q);const auto net=q->mNetId;if(!group->Same()||group->born[uid]==q->mBoard->mMainCounter)return true;
 auto&v=aux->umbrellaSquash1495_41;auto&s=v.motion;const auto retire=[&](){if(!group->Same())return;if(auto*p=Flight(group->owner.board,uid,net)){Release(*group,EditNativeWorldRemainder269AuxState(p)->umbrellaSquash1495_41.motion);group->born.erase(uid);p->Die();}};
 if(s.impact){s.impactElapsed=std::min(.18f,s.impactElapsed+.01f);ImpactPose(q,v);if(s.impactElapsed>=.18f)retire();return true;}
 s.elapsed+=.01f;auto*z=Resolve(group->owner.board,{s.targetId,s.targetToken});if(!NativeSourceIronStrikeTarget41(z)){
  Release(*group,s);s.targetId=0;s.targetToken=0;if(s.attempts++>2){retire();return true;}z=Choose(*group);if(!z){retire();return true;}s.targetId=z->mNetId;s.targetToken=group->owner.board->mZombies.DataArrayGetID(z);SourceIronVector41 center;if(!NativeSourceIronStrikeCenter41(z,center))return true;s.aim=center;s.aimVelocity={};
  if(s.aimed){s.moveStart=Read(q->mBoard,q->mPosX+20,q->mPosY+20);s.moveVelocity=s.velocity;s.moveBegin=s.elapsed-.01f;}s.moveDuration=std::max(.7f,SourceIronLength41(s.moveStart-(s.aim+SourceIronVector41{0,3,0}))/12.f);if(!s.aimed)s.moveVelocity={(s.aim.x-s.start.x<0?-1.f:1.f)*2*RandRangeFloat(.65f,1),6/s.moveDuration,0};s.aimed=true;q->mRow=z->mRow;q->mRenderOrder=Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,z->mRow,0);
 }
 SourceIronVector41 center;if(!NativeSourceIronStrikeCenter41(z,center))return true;s.aim=SourceIronSmoothAim41(s.aim,center,s.aimVelocity,.01f);const float t=s.elapsed-s.moveBegin;
 if(t<s.moveDuration){const auto point=SourceIronCurve41(s.moveStart,s.moveVelocity,s.aim+SourceIronVector41{0,3,0},{},t,s.moveDuration,s.velocity);Place(q,point);s.velocity=s.velocity+s.aimVelocity*Smooth(t/s.moveDuration);}
 else if(t<s.moveDuration+.2f){Place(q,s.aim+SourceIronVector41{0,3,0});s.velocity=s.aimVelocity;}
 else {const float fall=t-s.moveDuration-.2f;const auto offset=SourceIronCurve41({0,3,0},{},{},s.hitVelocity,fall,.25f,s.velocity);Place(q,s.aim+offset);s.velocity=s.velocity+s.aimVelocity;if(fall>=.25f){if(!CanApplyNativeSourceTypedDamage41(z,11,s.damage,1495,false))return true;Place(q,center);const int damage=s.damage;(void)ApplyNativeSourceTypedDamage41(z,11,damage,1495,false);if(!group->Same()||!(q=Flight(group->owner.board,uid,net)))return true;LawnNet::NetPlaySourceSound284(group->owner.app,74,.5f,1.f);if(!group->Same()||!(q=Flight(group->owner.board,uid,net)))return true;auto&state=EditNativeWorldRemainder269AuxState(q)->umbrellaSquash1495_41;state.motion.impact=true;state.motion.impactElapsed=0;state.motion.contact=Read(q->mBoard,q->mPosX+20,q->mPosY+20);state.motion.impactBasis=state.basis;return true;}}
 Deform(v);return true;
}
void PruneNativeSourceUmbrellaSquash1495Batches41(Board*b)
{auto*c=GetNativeContext(b);if(!c)return;for(auto i=c->sourceUmbrellaSquash1495Batches41.begin();i!=c->sourceUmbrellaSquash1495Batches41.end();){auto&born=i->second->born;std::erase_if(born,[&](auto item){auto*q=b->mProjectiles.DataArrayTryToGet(item.first);if(q&&!q->mDead)return false;if(q)if(const auto*d=GetNativeWorldRemainder269AuxState(q);d&&d->family==NativeWorldRemainder269Family::UmbrellaSquashProjectile1495_41)SquashRemainderNative41::Release(*i->second,d->umbrellaSquash1495_41.motion);return true;});if(born.empty())i=c->sourceUmbrellaSquash1495Batches41.erase(i);else ++i;}}
