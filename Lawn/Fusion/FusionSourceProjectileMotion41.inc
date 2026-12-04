#include "FusionNativeCattailLour926_41.h"
Projectile*AllocateNativeSourceBulletCarrier41(Board*b,int x,int y,int order,int row,ProjectileType actualType)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||row<0||row>=GetNativeFusionRowCount(b)||
  !b->mProjectiles.mBlock||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return nullptr;
 auto*p=b->mProjectiles.DataArrayAlloc();if(!p)return nullptr;
 // Only internal C++ base initialization uses PEA to avoid native Snow/Fire PS.
 // The actual carrier type is installed before Source class data/callbacks.
 p->ProjectileInitializeNetGhost(x,y,order,row,PROJECTILE_PEA);
 p->mProjectileType=actualType;p->mNetGhost=false;p->mNetId=b->NetAllocId();
 if(!p->mNetId){p->Die();return nullptr;}return p;
}
bool NativeSourceCurrentMovementCanHit41(const Projectile*p,Zombie*z)
{
 if(const auto*d=GetNativeProjectileData(p);d&&d->sourceRevision41&&GetNativeStar269ProjectileState(p))return CanNativeSourceStarHitZombie41(p,z);
 const auto*d=GetNativeProjectileData(p);const auto*zd=GetNativeSourceZombieData(z);if(!p||!d||!zd||!z||z->mBoard!=p->mBoard||GetNativeFusionZombieHealth(z)<=0||z->mMindControlled!=d->isZombieBullet)return false;
 const int status=GetNativeFusionZombieStatus(z);
 if(d->sourceMovingWay41==5)return ShooterGroup41Land(status);
 if(d->sourceMovingWay41==0||d->sourceMovingWay41==2||d->sourceMovingWay41==6)return (ShooterGroup41Land(status)||status==7)&&(z->mRow==p->mRow||zd->kind==44||zd->kind==46);
 return false;
}
namespace {
struct SourcePhysicalBulletKey41 {
 LawnApp*app;Board*b;uint64_t lifetime;uint32_t epoch,uid;uint16_t net,kind;
 explicit SourcePhysicalBulletKey41(Projectile*p):app(p->mApp),b(p->mBoard),lifetime(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),uid(b->mProjectiles.DataArrayGetID(p)),net(p->mNetId),kind(GetNativeProjectileData(p)->kind){}
 bool World()const{const auto*c=app&&app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==lifetime?GetNativeContext(b):nullptr;return lifetime&&c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile*Allocated()const{if(!World())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);return p&&p->mNetId==net?p:nullptr;}
 Projectile*P()const{if(!World())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);const auto*d=GetNativeProjectileData(p);return p&&!p->mDead&&p->mNetId==net&&d&&d->kind==kind?p:nullptr;}
};
bool SourcePhysicalBulletBox41(Projectile*p,std::array<MiasmaPoint41,4>&out)
{
 FusionAnimationBoxCollider303 box;if(!GetNativeSourceProjectileBox41(p,box)||!box.enabled||!box.nodeActive)return false;
 const float py=float(GetNativeFusionPixelsY(p->mBoard));for(unsigned i=0;i<4;++i)out[i]={p->mPosX+20+box.corners[i][0]*float(kFusionBasePixelsX),p->mPosY+p->mPosZ+20-box.corners[i][1]*py};return true;
}
bool SourcePhysicalPlantHit41(Projectile*p,Plant*target)
{
 const auto*d=GetNativeProjectileData(p);if(!d||!target)return false;const auto method=SourceBulletHitPlantClass41(d->kind);
 if(method==SourceBulletHitPlant41::NoOp)return true; // Actual inherited3ED8E0 RET, not a generic damage fallback.
 if(method==SourceBulletHitPlant41::Basketball)return ApplyNativeSourceBasketballPlantHit41(p,target);
 if(method==SourceBulletHitPlant41::BlackJack)return ApplyNativeSourceBlackJackbox233PlantHit41(p,target);
 if(method==SourceBulletHitPlant41::SuperCherry)return QueueNativeSuperCherryStart(p,target,true);
 if(method==SourceBulletHitPlant41::DoomUlti)return NpcDoom194HitPlant41(p,target);
 if(method==SourceBulletHitPlant41::Curse){SourcePhysicalBulletKey41 key(p);if(!ApplyNativeSourceCursePea229Plant41(p,target)||!key.World())return true;LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);if((p=key.P()))p->Die();return true;}
 if(method==SourceBulletHitPlant41::Doom){
  SourcePhysicalBulletKey41 key(p);const auto shot=*d;const int col=target->mPlantCol,row=target->mRow;
  if(!EnsureNativeSourceEffect269(key.b,27))return true;(void)SpawnNativeSourceEffect269(key.b,27,p->mPosX+20,p->mPosY+p->mPosZ+20,p->mRenderOrder,true);LawnNet::NetPlaySourceSound284(key.app,70,.5f,1.f);if(!key.P())return true;
  if(shot.sourceBulletStatus41==6){std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantListOrder41(key.b,plants))return true;
   for(const auto&ref:plants){if(!key.P())return true;NativePlant41Facts facts;auto*q=TryReadNativePlant41(ref,facts)?key.b->mPlants.DataArrayTryToGet(ref.fullUid):nullptr;if(!q||q->mPlantCol!=col||q->mRow!=row)continue;uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(q,tags))return true;if(!(tags&1U))ApplyNativeSourcePlantDamage(q,shot.damage,18);}
  }else ApplyNativeSourcePlantDamage(target,shot.damage,18);
  if((p=key.P()))p->Die();return true;
 }
 return ApplyNativeSourceSimpleBulletPlantHit41(p,target);
}
bool SourcePhysicalBaseRebound41(Projectile*p,Plant*target)
{
 const auto*d=GetNativeProjectileData(p);const auto*td=GetNativePlantData(target);
 if(!d||!td||d->sourceMovingWay41==8||d->kind==256||(td->kind!=923&&td->kind!=1131)||!td->animationSpeed||NativePlantDisabled363(target))return false;
 SourcePhysicalBulletKey41 key(p);NativePlant41Key victim;if(!TryBindNativePlant41(target,victim))return true;
 auto next=*d;next.sourceMovingWay41=0;next.specialType=0;next.isZombieBullet=false;next.hitLatched=false;
 const uint16_t kind=d->kind;if(kind==3||kind==194)next.damage=1000;
 if(!NativeProjectileMetadataValid(next,NativeProjectileMetadataType(next),MOTION_STRAIGHT,GetNativeStar269ProjectileState(p))||!ChangeNativeProjectileSourceMovingWay41(p,0))return true;
 auto*state=GetNativeProjectileData(p);state->specialType=0;state->isZombieBullet=false;state->hitLatched=false;state->damage=next.damage;
 p->mMotionType=MOTION_STRAIGHT;p->mProjectileType=NativeProjectileMetadataType(*state);p->mNumPierced=0;p->mVelX=state->sourceNormalSpeed41*float(kFusionBasePixelsX)*.01f;p->mVelY=p->mVelZ=p->mAccZ=0;
 const int debit=kind==3||kind==194?200:kind==23||kind==101?50:kind==126?600:0;
 if(debit)ApplyNativeSourcePlantDamage(target,debit,0);if(!(p=key.P()))return true;
 NativePlant41Facts facts;target=TryReadNativePlant41(victim,facts)?key.b->mPlants.DataArrayTryToGet(victim.fullUid):nullptr;if(!target)return true;
 if(victim.kind==1131)GetNativePlantData(target)->batchShotCount+=uint32_t(GetNativeProjectileData(p)->damage);
 if(GetNativeDefenderPotKind(target)==1133){auto*shot=GetNativeProjectileData(p);shot->damage=std::bit_cast<int32_t>(uint32_t(shot->damage)*2u);}
 return true;
}
bool SourcePhysicalPlantContacts41(Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);if(!d||!d->isZombieBullet)return false;SourcePhysicalBulletKey41 key(p);
 std::array<MiasmaPoint41,4> shot;const float radius=NativeSourceBulletRootCircleRadius41(*d);
 if(!radius&&!SourcePhysicalBulletBox41(p,shot))return true;
 std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantListOrder41(key.b,plants))return true;
 for(const auto&ref:plants){if(!(p=key.P()))return true;NativePlant41Facts facts;auto*target=TryReadNativePlant41(ref,facts)&&!facts.dead?key.b->mPlants.DataArrayTryToGet(ref.fullUid):nullptr;
  if(!target||target->mPlantHealth<1||ref.kind==254||FusionSuperCherryPlantShort(ref.kind)||!NativeSourcePlantColliderEnabled(target)||(d->sourceMovingWay41!=5&&target->mRow!=p->mRow))continue;
  std::vector<FusionAnimationBoxCollider303> boxes;if(!GetNativeSourcePlantRootBoxes41(target,boxes))return true;
  bool hit=false;for(const auto&box:boxes){if(!box.enabled||!box.nodeActive)continue;std::array<MiasmaPoint41,4>body;for(unsigned i=0;i<4;++i)body[i]={box.corners[i][0],box.corners[i][1]};
   if(radius){const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(key.b));for(auto&v:body)v={(v.x-p->mPosX-20)/px,(v.y-p->mPosY-p->mPosZ-20)/py};bool touches=false;if(!TryMiasmaCirclePolygon41(0,0,radius,body,touches))return true;hit|=touches;}
   else hit|=SourceMine41PolygonsTouch(shot,body);
  }if(!hit)continue;
  if(TryReflectNativeSourceShieldProjectile41(p,target)||SourcePhysicalBaseRebound41(p,target))return true;if(!key.P())return true;
  ++p->mNumPierced; // Actual CheckPlant, before get_Pumpkin and virtual HitPlant.
  if(auto*cover=SelectNativeSuperCherryPlantTarget(p,target))target=cover;
  return SourcePhysicalPlantHit41(p,target);
 }return false;
}
bool SourcePhysicalBulletCollision41(Projectile*p)
{
 const auto*component=GetNativeProjectileData(p);if(component&&((GetNativeStar269ProjectileState(p)&&!NativeStar269ProjectileColliderEnabled(p))||(component->kind==267&&component->sourcePeaPultReceiver267_41.active)))return true;
 if(SourcePhysicalPlantContacts41(p))return true;
 SourcePhysicalBulletKey41 key(p);auto*d=GetNativeProjectileData(p);std::array<MiasmaPoint41,4> box;
 if(d&&((GetNativeStar269ProjectileState(p)&&!NativeStar269ProjectileColliderEnabled(p))||(d->kind==267&&d->sourcePeaPultReceiver267_41.active)))return true;
 if(!d)return true;const float circle=NativeSourceBulletRootCircleRadius41(*d);if(!circle&&!SourcePhysicalBulletBox41(p,box))return true;
 if(d->kind==141&&ResolveNativeSourceProjectileBlackHole41(p))return true; // Actual butter_portal.CheckZombie.
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.b,order))return true;
 std::vector<NativePoisonRecipient41> hits;std::unordered_set<uint32_t>physical;
 const uint8_t way=d->sourceMovingWay41;const bool ownTeam=d->isZombieBullet;
 for(auto uid:order){auto*z=key.b->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);if(!z||!zd||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>poly{};uint8_t count=0;bool enabled=false;
  if(!QueryNativeSourceRawRootCollider41(z,poly,count,enabled))return true;if(!enabled||count<3)continue;bool touches=false;
  if(circle){const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(key.b));for(unsigned i=0;i<count;++i)poly[i]={(poly[i].x-p->mPosX-20)/px,(poly[i].y-p->mPosY-p->mPosZ-20)/py};if(!TryMiasmaCirclePolygon41(0,0,circle,{poly.data(),count},touches))return true;}
  else touches=SourceMine41PolygonsTouch({box.data(),box.size()},{poly.data(),count});if(!touches)continue;
  physical.insert(uid);if(GetNativeFusionZombieHealth(z)<=0||z->mMindControlled!=ownTeam)continue;
  const int status=GetNativeFusionZombieStatus(z);
  // MoveWay_free's sole filter3 is real Land, all rows. right2 uses{0,3,5}.
  if(GetNativeStar269ProjectileState(p)){if(!CanNativeSourceStarHitZombie41(p,z))continue;}
  else if(way==5?!ShooterGroup41Land(status):(!ShooterGroup41Land(status)&&status!=7)||(z->mRow!=p->mRow&&zd->kind!=44&&zd->kind!=46))continue;
  NativePoisonRecipient41 ref;if(CaptureNativePoisonRecipient41(z,ref))hits.push_back(ref);
 }
 auto*c=GetNativeContext(key.b);std::unordered_set<uint32_t>previous;
 if(d->kind==257){previous=c->rollingHits[key.uid];c->rollingHits[key.uid]=physical;} // Actual contacts, committed before callbacks.
 for(const auto&ref:hits){if(!(p=key.P()))return true;if(d->kind==257&&previous.contains(ref.localUID))continue;
  auto*z=ResolveNativePoisonRecipient41(ref);if(z)p->DoImpact(z);if(!key.World())return true;d=GetNativeProjectileData(key.P());if(!d)return true;
 }return true;
}
}
Projectile*ResolveNativeSourceProjectileBlackHole41(const Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);if(!p||!d||!d->sourceRevision41||!d->sourceBlackHole41.id||!p->mApp||p->mApp->mBoard!=p->mBoard)return nullptr;
 const auto*c=GetNativeContext(p->mBoard);if(!c||!c->epoch||c->adventureTeardown)return nullptr;
 auto*hole=p->mBoard->mProjectiles.DataArrayTryToGet(d->sourceBlackHole41.token);const auto*s=GetNativeWorldRemainder269AuxState(hole);
 return hole&&!hole->mDead&&hole->mNetId==d->sourceBlackHole41.id&&s&&s->instanceToken==d->sourceBlackHole41.token&&s->family==NativeWorldRemainder269Family::PortalCornBlackHole41&&s->type==1?hole:nullptr;
}
bool GetNativeSourceCannonPos41(const Projectile*p,float&x,float&y)
{
 const auto*d=GetNativeProjectileData(p);const auto*c=GetNativeContext(p?p->mBoard:nullptr);
 if(!p||!d||!d->sourceRevision41||!SourceCannonPosition41Kind(d->kind)||!SourceCannonPosition41Valid(true,d->kind,d->sourceCannonPos41)||
  !p->mApp||p->mApp->mBoard!=p->mBoard||!c||!c->epoch||c->adventureTeardown||!GetNativeContextLifetimeSerial41(p->mBoard)||!NativeSourceDamage41WorldSupported(p->mBoard))return false;
 const auto uid=p->mBoard->mProjectiles.DataArrayGetID(const_cast<Projectile*>(p));if(!uid||p->mBoard->mProjectiles.DataArrayTryToGet(uid)!=p)return false;
 x=d->sourceCannonPos41[0];y=d->sourceCannonPos41[1];return true;
}
bool GetNativeSourceCannonPosWorld41(const Projectile*p,float&x,float&y)
{
 float sx=0,sy=0;if(!GetNativeSourceCannonPos41(p,sx,sy))return false;
 x=p->mBoard->GetCellCenterX(0,0)+(sx+4.8f)*float(kFusionBasePixelsX);
 y=p->mBoard->GridToPixelY(0,0)+50+(2.3f-sy)*float(GetNativeFusionPixelsY(p->mBoard));return std::isfinite(x)&&std::isfinite(y);
}
bool SetNativeSourceCannonPos41(NativeProjectileData&data,float x,float y)
{
 if(!data.sourceRevision41||!SourceCannonPosition41Kind(data.kind)||!std::isfinite(x)||!std::isfinite(y))return false;
 data.sourceCannonPos41={x,y};return true;
}
bool SetNativeSourceCannonPos41(Projectile*p,float x,float y)
{
 float sx=0,sy=0;if(!p||p->mDead||p->mNetGhost||!p->mApp||p->mApp->NetIsClient()||!GetNativeSourceCannonPos41(p,sx,sy))return false;
 return SetNativeSourceCannonPos41(*GetNativeProjectileData(p),x,y);
}
bool CanAttractNativeSourceBullet41(const Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);return p&&!p->mDead&&!p->mNetGhost&&d&&d->sourceRevision41&&SourceActualBulletClass41(d->kind)&&
  p->mApp&&!p->mApp->NetIsClient()&&p->mApp->mBoard==p->mBoard&&NativeSourceDamage41WorldSupported(p->mBoard)&&
  NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType,GetNativeStar269ProjectileState(p));
}
bool TryReadNativeSourceBulletTeam41(const Projectile*p,int&actualTeam)
{
 const auto*d=GetNativeProjectileData(p);if(!p||!d||!d->sourceRevision41||!SourceActualBulletClass41(d->kind)||!p->mBoard||!p->mApp||p->mApp->mBoard!=p->mBoard||
  !NativeSourceDamage41WorldSupported(p->mBoard)||p->mBoard->mProjectiles.DataArrayTryToGet(p->mBoard->mProjectiles.DataArrayGetID(const_cast<Projectile*>(p)))!=p)return false;
 actualTeam=d->isZombieBullet?1:0;return true;
}
bool ApplyNativeSourceRuntimePhysicalImpact41(Projectile*p,Zombie*z)
{
 const auto*d=GetNativeProjectileData(p);if(!d||!NativeSourceProjectilePhysicalMode41(*d))return false;
 if(d->kind==247)return ImpactNativeSourceLunarEssence247_41(p,z);
 if(d->kind==0||d->kind==15)return ApplyNativeSourceDayPea41Impact(p,z);
 if(d->kind==1)return ApplyNativeSourceNpcCherry1Hit41(p,z);
 if(d->kind==11)return z?ApplyNativeSourceIronPea11Hit41(p,z):false;
 if(d->kind==114)return ApplyNativeSourcePortalPea114Hit41(p,z);
 if(d->kind==143)return ApplyNativeIceSword143Impact41(p,z);
 if(d->kind==229){if(z)return ApplyNativeSourceCursePea229Zombie41(p,z);SourcePhysicalBulletKey41 key(p);LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);if((p=key.P()))p->Die();return true;}
 if(d->kind==256)return z?ApplyNativeSourceLostMachineRed256Impact(p,z):ApplyNativeSourceLostMachineRed256Land(p);
 if(d->kind==3&&d->isZombieBullet)return QueueNativeSuperCherryStart(p,nullptr,false);
 if(d->kind==233)return ApplyNativeSourceBlackJackbox233Hit41(p,z?z->mRow:p->mRow);
 return false;
}
bool GetNativeSourceBulletAngle41(const Projectile*p,float&angle)
{
 const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||!SourceActualBulletClass41(d->kind))return false;
 if(FusionStar269ProjectileClass(d->kind)){const auto*s=GetNativeStar269ProjectileState(p);if(!s)return false;angle=s->angle;}else angle=d->sourceBaseAngle41;return std::isfinite(angle);
}
bool SetNativeSourceBulletAngle41(Projectile*p,float angle)
{
 float prior=0;if(!p||!p->mApp||p->mApp->NetIsClient()||!std::isfinite(angle)||!GetNativeSourceBulletAngle41(p,prior))return false;
 auto*d=GetNativeProjectileData(p);if(FusionStar269ProjectileClass(d->kind)){auto*s=EditNativeStar269ProjectileState(p);if(!s)return false;s->angle=angle;}else d->sourceBaseAngle41=angle;return true;
}
bool CanSetNativeSourceBulletFree41(const Projectile*p)
{
 if(!CanAttractNativeSourceBullet41(p))return false;const auto*d=GetNativeProjectileData(p);if(d->sourceMovingWay41!=0&&d->sourceMovingWay41!=2)return false;
 auto final=*d;final.sourceMovingWay41=5;final.sourceNormalSpeed41=0; // Preflight the caller's actual post-setter fields.
 return NativeProjectileMetadataValid(final,NativeProjectileMetadataType(final),MOTION_STAR,GetNativeStar269ProjectileState(p));
}
bool SetNativeSourceBulletFree41(Projectile*p)
{
 if(!CanSetNativeSourceBulletFree41(p))return false;auto next=*GetNativeProjectileData(p);next.sourceMovingWay41=5;
 if(!NativeProjectileMetadataValid(next,NativeProjectileMetadataType(next),MOTION_STAR,GetNativeStar269ProjectileState(p))||!ChangeNativeProjectileSourceMovingWay41(p,5))return false;
 p->mMotionType=MOTION_STAR;p->mProjectileType=NativeProjectileMetadataType(*GetNativeProjectileData(p));
 GetNativeContext(p->mBoard)->sourceFlatShootingFloat41.try_emplace(p->mBoard->mProjectiles.DataArrayGetID(p),.3f);return true;
}
bool AttractNativeSourceBullet41(Projectile*p,uint16_t auxId,uint32_t auxToken,int report)
{
 if(!CanAttractNativeSourceBullet41(p)||!auxId||!auxToken||(report!=-1&&!FusionFindPlant(report)))return false;
 auto next=*GetNativeProjectileData(p);next.sourceMovingWay41=5;next.sourceBlackHole41={auxId,auxToken};next.sourceFromType41=report;
 if(!NativeProjectileMetadataValid(next,NativeProjectileMetadataType(next),MOTION_STAR,GetNativeStar269ProjectileState(p)))return false;
 auto*current=GetNativeProjectileData(p);const float velocityY=p->mVelY+p->mVelZ;
 if(!ChangeNativeProjectileSourceMovingWay41(p,5))return false;
 current=GetNativeProjectileData(p);current->sourceBlackHole41=next.sourceBlackHole41;current->sourceFromType41=report;
 // Change movement, preserving the actual root/velocity/acceleration and class.
 p->mPosY+=p->mPosZ;p->mPosZ=0;p->mVelY=velocityY;p->mVelZ=0;
 p->mMotionType=MOTION_STAR;p->mProjectileType=NativeProjectileMetadataType(*current);GetNativeContext(p->mBoard)->sourceFlatShootingFloat41.try_emplace(p->mBoard->mProjectiles.DataArrayGetID(p),.3f);return true;
}
bool RedirectNativeSourceBulletByGold41(Projectile*p,int actualRow)
{
 if(!CanAttractNativeSourceBullet41(p)||actualRow<0||actualRow>=GetNativeFusionRowCount(p->mBoard))return false;
 const auto*d=GetNativeProjectileData(p);if(d->goldAttracted||(d->sourceMovingWay41!=0&&d->sourceMovingWay41!=2))return false;
 auto next=*d;next.sourceMovingWay41=2;next.goldAttracted=true;
 if(!NativeProjectileMetadataValid(next,NativeProjectileMetadataType(next),MOTION_THREEPEATER,GetNativeStar269ProjectileState(p)))return false;
 if(!ChangeNativeProjectileSourceMovingWay41(p,2))return false;
 auto*current=GetNativeProjectileData(p);current->goldAttracted=true;p->mRow=actualRow;
 p->mMotionType=MOTION_THREEPEATER;p->mProjectileType=NativeProjectileMetadataType(*current);return true;
}
bool RedirectNativeSourceBulletByPudding41(Projectile*p,int actualRow,uint16_t torchId,uint32_t torchToken)
{
 if(!CanAttractNativeSourceBullet41(p)||!torchId||!torchToken||actualRow<0||actualRow>=GetNativeFusionRowCount(p->mBoard))return false;
 const auto*d=GetNativeProjectileData(p);auto next=*d;const uint8_t way=d->sourceMovingWay41==6||d->sourceMovingWay41==7?0:6;
 next.sourceMovingWay41=way;next.lastTorchId=torchId;next.lastTorchToken=torchToken;
 if(SourceUltimateTorchFlat41(next.kind)&&!(next.kind==0&&next.fireState)){float scale=0;if(!GetNativeSourceProjectileUniformRootScale41(p,scale))return false;next.sourceProjectileScale41=scale;}
 const auto motion=way==6?MOTION_BACKWARDS:MOTION_STRAIGHT;
 if(!NativeProjectileMetadataValid(next,NativeProjectileMetadataType(next),motion,GetNativeStar269ProjectileState(p)))return false;
 const float actualVelocityY=p->mVelY+p->mVelZ;
 if(!ChangeNativeProjectileSourceMovingWay41(p,way))return false;
 auto*current=GetNativeProjectileData(p);current->lastTorchId=torchId;current->lastTorchToken=torchToken;current->sourceProjectileScale41=next.sourceProjectileScale41;p->mRow=actualRow;
 // Source writes acceleration=Vector2.zero, not Rigidbody velocity. Preserve
 // current world position/velocity when retiring the lobbed carrier manager.
 p->mPosY+=p->mPosZ;p->mPosZ=0;p->mVelY=actualVelocityY;p->mVelZ=p->mAccZ=0;
 p->mMotionType=motion;p->mProjectileType=NativeProjectileMetadataType(*current);
 GetNativeContext(p->mBoard)->sourceFlatShootingFloat41.try_emplace(p->mBoard->mProjectiles.DataArrayGetID(p),.3f);return true;
}
bool NativeSourceProjectileUsesRuntimePhysical41(const Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);if(!p||!d||!d->sourceRevision41||!SourceActualBulletClass41(d->kind))return false;
 if(d->kind==247&&(d->sourceMovingWay41==0||d->sourceMovingWay41==2||d->sourceMovingWay41==5||d->sourceMovingWay41==6))return true;
 if(d->lastTorchId&&d->lastTorchToken&&d->sourceMovingWay41==2)return true;
 if(d->goldAttracted||d->sourceBlackHole41.id||d->sourceMovingWay41==5)return true;
 // Free is an actual current manager, including unowned natural Star5.
 // MoveNativeSourceRuntimePhysical41 runs the real class Update first; its
 // Star5->3 writers remain authoritative and resume the existing Track path.
 if(IsNativeSourceUltimateTorchConverted41(p)&&(d->sourceMovingWay41==0||d->sourceMovingWay41==2||d->sourceMovingWay41==5||d->sourceMovingWay41==6))return true;
 if(d->sourceMovingWay41!=0&&d->sourceMovingWay41!=6)return false;
 // A real inherited torch reference survives a manager change. Natural
 // factory carriers without a torch keep their existing own Update paths.
 return d->lastTorchId||!NativeProjectileMetadataValidClassSchema41(*d,p->mProjectileType,p->mMotionType,GetNativeStar269ProjectileState(p));
}
bool MoveNativeSourceRuntimePhysical41(Projectile*p)
{
 if(MoveNativeSourceUltimateTorchConverted41(p))return true;
 const auto*d=GetNativeProjectileData(p);if(!p||!d||!NativeSourceProjectileUsesRuntimePhysical41(p)||
  (d->sourceMovingWay41!=0&&d->sourceMovingWay41!=2&&d->sourceMovingWay41!=5&&d->sourceMovingWay41!=6))return false;
 if(p->mDead||p->mNetGhost||!p->mApp||p->mApp->NetIsClient()||p->mApp->mBoard!=p->mBoard||p->mBoard->mPaused||!CanApplyNativeFusionGameplay(p->mBoard))return true;
 if(!NativeSourceDamage41WorldSupported(p->mBoard)||!NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType,GetNativeStar269ProjectileState(p)))return true;
 if(d->kind==91)TickNativeSourceLourCactus91Class41(p);
 SourcePhysicalBulletKey41 key(p);
 if(UpdateNativeSuperCherryStart(p))return true;
 (void)StepNativeSourceStarClass41(p);if(!(p=key.P()))return true;d=GetNativeProjectileData(p);
 if(d->sourceMovingWay41!=0&&d->sourceMovingWay41!=2&&d->sourceMovingWay41!=5&&d->sourceMovingWay41!=6)return false;
 if(d->kind==267){(void)StepNativeSourcePeaPultReceiver267_41(p);if(!(p=key.P()))return true;d=GetNativeProjectileData(p);}
 if(MoveNativeSourceLunarStar41(p))return p->mDead?true:SourcePhysicalBulletCollision41(p);
 if(StepNativeSourceIceStarSpiral41(p))return p->mDead?true:SourcePhysicalBulletCollision41(p);
 float exist=0;bool expired=false;if(!SampleNativeProjectileSourceExist41(p,exist)||!LawnFusionGenerated41::TrySourceBaseLifetime41(d->sourceMovingWay41,exist,expired))return true;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));const float oldY=p->mPosY+p->mPosZ+20;
 const double sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/px-4.8,sy=2.3-(oldY-(p->mBoard->GridToPixelY(0,0)+50))/py;
 const double pitch=p->mBoard->StageHasRoof()||GetNativeFusionRowCount(p->mBoard)==6?85.:100.;
 if(expired||(d->kind==142&&exist>5.f)||sx< -12||sx>1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85||sy<2.3-pitch/py*(GetNativeFusionRowCount(p->mBoard)-1)-.6||sy>6.5){p->Die();return true;}
 if(d->sourceMovingWay41==2){
  if(!MoveNativeSourceWay2_41(p))return true;
  if(!(p->mBoard->mMainCounter&1)){
   if(d->kind==210){Shooter33ProjectileKey41 owner(p);if(!Shadow210FixedDamage41(owner)||!(p=key.P()))return true;}
   if(d->kind==227){Source41StarBurst(p);if(!(p=key.P()))return true;}
   if(d->kind==143)p->mRotation=std::atan2(-p->mVelY/py,p->mVelX/px)-1.57079637f;
   else if(d->kind==111||d->kind==222)p->mRotation=std::atan2(-p->mVelY/py,p->mVelX/px);
   else if(FindGeneratedKernel41(d->kind))p->mRotation+=GeneratedKernel41RotationStep(p->mBoard->mMainCounter,p->mVelX,d->sourceMovingWay41);
   else if(FindGeneratedLobber41(d->kind))p->mRotation+=GeneratedLobber41RotationStep(d->kind,p->mBoard->mMainCounter,p->mVelX,d->sourceMovingWay41);
  }return SourcePhysicalBulletCollision41(p);
 }
 if(!(p->mBoard->mMainCounter&1)){
  // Bullet.FreeUpdate leaves velocity untouched while blackHole is Unity-live.
  // Generated cabbage rotates child0; its SetBullet root rotation remains0.
  if(d->sourceMovingWay41==0||d->sourceMovingWay41==6){p->mVelX=(d->sourceMovingWay41==6?-1.f:1.f)*d->sourceNormalSpeed41*px*.01f;p->mVelY=0;}
  else if(!ResolveNativeSourceProjectileBlackHole41(p)){
   const auto*shape=FindGeneratedLobber41Shape(d->kind);const float angle=shape&&shape->rotatingNode&&*shape->rotatingNode?0.f:p->mRotation;
   p->mVelX=std::cos(angle)*d->sourceNormalSpeed41*px*.01f;p->mVelY=-std::sin(angle)*d->sourceNormalSpeed41*py*.01f;
  }
  p->mVelY+=p->mAccZ*2; // The same real acceleration survives MoveWay changes.
  GetNativeContext(p->mBoard)->sourceFlatShootingFloat41.try_emplace(p->mBoard->mProjectiles.DataArrayGetID(p),.3f);
  bool land=false;if(!StepNativeSourceFlatBulletRoof41(p,.02f,land))return true;if(land){(void)InvokeNativeSourceBulletHitLand41(p);return true;}
  if(d->kind==210){Shooter33ProjectileKey41 owner(p);if(!Shadow210FixedDamage41(owner)||!(p=key.P()))return true;}
  if(d->kind==227){Source41StarBurst(p);if(!(p=key.P()))return true;}
  if(d->kind==143)p->mRotation=std::atan2(-p->mVelY/py,p->mVelX/px)-1.57079637f; // Real iceSword.rb.rotation writer.
  else if(d->kind==111||d->kind==222)p->mRotation=std::atan2(-p->mVelY/py,p->mVelX/px);
  else if(FindGeneratedKernel41(d->kind))p->mRotation+=GeneratedKernel41RotationStep(p->mBoard->mMainCounter,p->mVelX,d->sourceMovingWay41);
  else if(FindGeneratedLobber41(d->kind))p->mRotation+=GeneratedLobber41RotationStep(d->kind,p->mBoard->mMainCounter,p->mVelX,d->sourceMovingWay41);
 }
 p->mShadowY=d->sourceMovingWay41==0||d->sourceMovingWay41==6?Shooter33LandY41(p->mBoard,p->mPosX+20,p->mRow)-.2f*py:oldY+.7f*py;
 p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 return SourcePhysicalBulletCollision41(p);
}

namespace {
bool SourceParticleLandReady41(const Projectile*p,const SourceParticleBulletLand41&plan)
{
 if(plan.route==1&&!EnsureNativeOrdinary7Effect41(p->mBoard,plan.effect))return false;
 if(plan.route==2&&!EnsureNativeLobberEffect41(p->mBoard,plan.effect))return false;
 if(plan.route>=3&&!EnsureNativeSourceEffect269(p->mBoard,plan.route==4?9045:plan.effect))return false;
 for(int sound=plan.first;sound<plan.lastExclusive;++sound)if(!LawnNet::NetSourceSound284Ready(p->mApp,uint16_t(sound)))return false;
 return true;
}
void SourceParticleLandEffect41(const SourcePhysicalBulletKey41&key,const SourceParticleBulletLand41&plan,float x,float y,int order)
{
 if(plan.route==1)(void)SpawnNativeOrdinary7Effect41(key.b,plan.effect,x,y,order,true);
 else if(plan.route==2)(void)SpawnNativeLobberEffect41(key.b,plan.effect,x,y,order,true);
 else if(plan.route>=3)(void)SpawnNativeSourceEffect269(key.b,plan.route==4?9045:plan.effect,x,y,order,true);
 // route0: only the pinned raw presentation tail is deferred, never gameplay.
}
bool SourceParticleLand41(Projectile*p,const SourceParticleBulletLand41&plan)
{
 SourcePhysicalBulletKey41 key(p);const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;const int order=Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,p->mRow,1);
 const auto sound=[&](){const int id=plan.lastExclusive==plan.first+1?plan.first:RandRangeInt(plan.first,plan.lastExclusive-1);LawnNet::NetPlaySourceSound284(key.app,uint16_t(id),.5f,1.f);};
 const auto setMax=[&](){if((p=key.P())){const auto*d=GetNativeProjectileData(p);p->mNumPierced=d->sourcePierceMaxHits41?d->sourcePierceMaxHits41:1;}};
 if(plan.effectAfterDie){setMax();sound();if((p=key.P()))p->Die();if((p=key.Allocated()))SourceParticleLandEffect41(key,plan,p->mPosX+20,p->mPosY+p->mPosZ+20,order);return true;}
 if(plan.soundFirst){sound();if(!key.P())return true;SourceParticleLandEffect41(key,plan,x,y,order);}
 else{SourceParticleLandEffect41(key,plan,x,y,order);if(!key.P())return true;if(plan.setMax)setMax();sound();}
 if((p=key.P()))p->Die();return true;
}
}
// Slot18 dispatch is independent of every current physics manager.
#include "FusionSourceBulletCustomLand41.inc"
bool CanInvokeNativeSourceBulletHitLand41(const Projectile*p)
{
 if(!CanAttractNativeSourceBullet41(p))return false;SourcePhysicalBulletKey41 key(const_cast<Projectile*>(p));SourceSimpleBulletLand41 plan;
 if(FindSourceSimpleBulletLand41(GetNativeProjectileData(p)->kind,plan)){
  for(int sound=plan.first;sound<plan.lastExclusive;++sound)if(!LawnNet::NetSourceSound284Ready(p->mApp,uint16_t(sound)))return false;
  return key.P()!=nullptr;
 }
 const auto kind=GetNativeProjectileData(p)->kind;SourceParticleBulletLand41 particle;
 if(FindSourceParticleBulletLand41(kind,particle))return SourceParticleLandReady41(p,particle)&&key.P();
 if(SourceSpecialBulletLandKind41(kind))return SourceSpecialBulletLandCan41(p)&&key.P();
 if(GetNativeStar269ProjectileState(p))return CanInvokeNativeSourceStarLand41(p)&&key.P();
 if(FindGeneratedKernel41(kind))return CanInvokeNativeSourceGeneratedKernelLand41(p)&&key.P();
 if(FindGeneratedLobber41(kind))return CanInvokeNativeSourceGeneratedLobberLand41(p)&&key.P();
 return false;
}
bool InvokeNativeSourceBulletHitLand41(Projectile*p)
{
 if(!CanInvokeNativeSourceBulletHitLand41(p))return false;SourcePhysicalBulletKey41 key(p);SourceSimpleBulletLand41 plan;const auto*d=GetNativeProjectileData(p);const auto kind=d->kind;
 if(FindSourceSimpleBulletLand41(kind,plan)){
  if(plan.setMax)p->mNumPierced=d->sourcePierceMaxHits41?d->sourcePierceMaxHits41:1; // Bullet ctor maxHitCount1, or its real canonical writer.
  if(plan.first<plan.lastExclusive)LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(plan.first,plan.lastExclusive-1)),.5f,1.f);
  if((p=key.P()))p->Die();return true;
 }
 SourceParticleBulletLand41 particle;if(FindSourceParticleBulletLand41(kind,particle))return SourceParticleLand41(p,particle);
 if(SourceSpecialBulletLandKind41(kind))return SourceSpecialBulletLand41(p);
 if(GetNativeStar269ProjectileState(p))return InvokeNativeSourceStarLand41(p);
 if(FindGeneratedKernel41(kind))return InvokeNativeSourceGeneratedKernelLand41(p);
 if(FindGeneratedLobber41(kind))return InvokeNativeSourceGeneratedLobberLand41(p);
 return false;
}
