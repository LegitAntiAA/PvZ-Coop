bool SourceSword41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==249&&FusionUsesSource41Plant(249);}
bool SourceSwordBullet41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->kind==51&&d->sourceFromType41==249;}
bool SourceSwordTarget41(Projectile*p,Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);const auto*b=GetNativeProjectileData(p);return d&&b&&!z->mDead&&!z->mNetGhost&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&FusionRemainingLeaves269CanHit(51,b->specialType,GetNativeFusionZombieStatus(z),z->mRow==p->mRow,z->mMindControlled,true);}
bool SourceSwordCircle41(Zombie*z,float x,float y,float radius)
{std::array<MiasmaPoint41,8>a;uint8_t n=0;bool on=false,hit=false;if(!QueryNativeMiasmaRootCollider41(z,a,n,on)||!on)return false;for(unsigned i=0;i<n;++i){a[i].x=float((a[i].x-x)/kFusionBasePixelsX);a[i].y=float((a[i].y-y)/GetNativeFusionPixelsY(z->mBoard));}return TryMiasmaCirclePolygon41(0,0,radius,{a.data(),n},hit)&&hit;}
bool SourceSwordArea41(Plant*p,bool apply)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;y-=float(.3*GetNativeFusionPixelsY(p->mBoard));
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;int attack=0;if(!GetNativeSourceAttackDamage41(p,attack))return false;const int raw=int32_t(uint32_t(attack)*30u)/200;
 std::vector<ZombieID> hits;Zombie*z=nullptr;while(key.board->IterateZombies(z)){
  const auto*d=GetNativeSourceZombieData(z);const int s=GetNativeFusionZombieStatus(z);if(!d||z->mDead||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mMindControlled||std::abs(z->mRow-p->mRow)>1||s==1||s==7||s==10||s==12||s==16||(s>=20&&s<=24)||s==44||!SourceSwordCircle41(z,x,y,2))continue;
  if(!apply)return true;if(!CanApplyNativeSourceTypedDamage41(z,10,raw,249,false))return false;hits.push_back(key.board->ZombieGetID(z));}
 for(auto id:hits){if(!ResolveNativeAttributePlant41(key))return !hits.empty();z=key.board->ZombieTryToGet(id);if(z&&!z->mDead)(void)ApplyNativeSourceTypedDamage41(z,10,raw,249,false);}return !hits.empty();
}
bool SourceSwordTouches41(Projectile*p,Zombie*z)
{
 FusionAnimationBoxCollider303 collider;std::array<MiasmaPoint41,4> box;std::array<MiasmaPoint41,8> target;uint8_t n=0;bool active=false;
 if(!GetNativeSourceProjectileBox41(p,collider)||!collider.enabled||!collider.nodeActive||!QueryNativeMiasmaRootCollider41(z,target,n,active)||!active)return false;
 for(unsigned i=0;i<4;++i)box[i]={p->mPosX+20+collider.corners[i][0]*float(kFusionBasePixelsX),p->mPosY+p->mPosZ+20-collider.corners[i][1]*float(GetNativeFusionPixelsY(p->mBoard))};return SourceMine41PolygonsTouch(box,{target.data(),n});
}
void SourceSwordShoot41(Plant*p)
{
 int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return;
 for(unsigned i=0;i<5;++i){char path[]="Shoot1";path[5]=char('1'+i);std::array<float,6> pose;if(!GetNativeSourcePlantNodeTransform(p,path,pose))continue;
  const float angle=std::atan2(-pose[1],pose[0])+(i==2?float(3.141592653589793):0.f);(void)Emit(p,51,i==2?9:2,raw,path,angle);}
 ++GetNativePlantData(p)->batchShotCount;
}
