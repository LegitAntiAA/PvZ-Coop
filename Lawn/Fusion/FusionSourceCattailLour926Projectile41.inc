// Genuine Bullet_lourCactus91; ordinary prefab skin0. No235/5 substitution.
bool NativeSourceCattailLour926Projectile41(const Projectile*p){const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->kind==91;}
Projectile* CreateNativeSourceCattailLour926Bullet41(Plant*p,float x,float y,uint8_t way,bool drone){
 const auto*d=GetNativePlantData(p);if(!p||!d||d->kind!=926||!FusionUsesSource41Plant(926)||!Host(p)||p->mDead||(way!=0&&way!=3&&way!=11)||!EnsureNativeProjectileVisuals(p->mBoard,91))return nullptr;
 int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return nullptr;NativeProjectileData shot;shot.kind=91;shot.damage=raw;shot.specialType=way==3?6:0;shot.sourceTrackSpeed41=5;shot.sourceNormalSpeed41=drone?12:6;
 if(!PrepareNativeProjectileSource41(shot,926,way)||!MarkNativeSourceCapturedAttack41(shot,p))return nullptr;shot.sourceNormalSpeed41=drone?12:6;shot.sourceTrackSpeed41=5;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,p->mRow,0),p->mRow,PROJECTILE_SPIKE);if(!q)return nullptr;
 q->mMotionType=way==3?MOTION_HOMING:MOTION_STRAIGHT;if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}
 q->mPosX=x-20;q->mPosY=y-20;q->mX=int(q->mPosX);q->mY=int(q->mPosY);q->mPosZ=q->mVelZ=q->mAccZ=q->mRotation=q->mRotationSpeed=0;q->mVelX=way==11?0:float(shot.sourceNormalSpeed41*kFusionBasePixelsX*.01);q->mVelY=0;
 if(auto*s=EditNativeWorldRemainder269ShotState(q,true))*s={{p->mNetId,d->instanceToken},0};else{q->Die();return nullptr;}return q;
}
namespace {
bool Lour926Polygons41(std::span<const MiasmaPoint41>a,std::span<const MiasmaPoint41>b){const auto sep=[](auto x,auto y){for(size_t i=0;i<x.size();++i){const auto p=x[i],q=x[(i+1)%x.size()];const double nx=q.y-p.y,ny=p.x-q.x;double lo=nx*x[0].x+ny*x[0].y,hi=lo,l=nx*y[0].x+ny*y[0].y,h=l;for(auto v:x){const double k=nx*v.x+ny*v.y;lo=(std::min)(lo,k);hi=(std::max)(hi,k);}for(auto v:y){const double k=nx*v.x+ny*v.y;l=(std::min)(l,k);h=(std::max)(h,k);}if(hi<l||h<lo)return true;}return false;};return !a.empty()&&!b.empty()&&!sep(a,b)&&!sep(b,a);}
bool Lour926Touches41(Projectile*p,Zombie*z){FusionAnimationBoxCollider303 collider;if(!GetNativeSourceProjectileBox41(p,collider)||!collider.enabled||!collider.nodeActive)return false;
 std::array<MiasmaPoint41,4>box;const double py=GetNativeFusionPixelsY(p->mBoard);for(unsigned i=0;i<4;++i)box[i]={float(p->mPosX+20+collider.corners[i][0]*kFusionBasePixelsX),float(p->mPosY+20-collider.corners[i][1]*py)};
 std::array<MiasmaPoint41,8>victim;uint8_t n=0;bool enabled=false,touch=false;return QueryNativeSourceRawRootCollider41(z,victim,n,enabled)&&enabled&&Lour926Polygons41(box,{victim.data(),n});
}
bool Lour926Hit41(Projectile*p,Zombie*z){if(!CanApplyNativeSourceProjectileDamage41(p,z,0,GetNativeProjectileData(p)->damage,GetNativeProjectileData(p)->sourceFromType41,false))return true;
 SourceTrackKey41 key(p);const auto ref=NativeWorldRemainder269Reference{GetNativeProjectileData(p)->sourceParentId41,GetNativeProjectileData(p)->sourceParentToken41};const auto zid=z->mBoard->mZombies.DataArrayGetID(z),ztoken=GetNativeSourceZombieData(z)->instanceToken;const bool before=GetNativeSourceZombieData(z)->beforeDying;const auto hp=GetNativeFusionZombieHealth(z);
 (void)ApplyNativeSourceProjectileDamage41(p,z,0,GetNativeProjectileData(p)->damage,GetNativeProjectileData(p)->sourceFromType41,false);if(!key.Same())return true;z=key.board->mZombies.DataArrayTryToGet(zid);const auto*zd=GetNativeSourceZombieData(z);const bool killed=z&&zd&&zd->instanceToken==ztoken&&((!before&&zd->beforeDying)||(hp>0&&GetNativeFusionZombieHealth(z)<1&&!zd->beforeDying));
 LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1);if((p=key.P()))p->Die();if(!killed||!key.Same())return true;
 auto*c=GetNativeContext(key.board);for(auto&[uid,d]:c->plants){if(d.kind!=926||d.instanceToken!=ref.token)continue;auto*owner=key.board->mPlants.DataArrayTryToGet(uid);if(owner&&!owner->mDead&&owner->mNetId==ref.id){(void)SupplyNativeSourceCattailLour926_41(owner,false);break;}}return true;
}
}
bool ApplyNativeSourceLourCactus91Hit41(Projectile*p,Zombie*z){if(!NativeSourceCattailLour926Projectile41(p))return false;if(!z){if(p&&!p->mDead)p->Die();return true;}return Lour926Hit41(p,z);}
void TickNativeSourceLourCactus91Class41(Projectile*p){if(NativeSourceCattailLour926Projectile41(p)&&!p->mDead)GetNativeProjectileData(p)->sourceLourTimer926_41+=.01f;}
bool UpdateNativeSourceCattailLour926Projectile41(Projectile*p){
 if(!NativeSourceCattailLour926Projectile41(p))return false;if(p->mDead||p->mNetGhost||!p->mApp||!p->mBoard||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||!IsNativeFusionBoard(p->mBoard)||p->mBoard->mPaused||!CanApplyNativeFusionGameplay(p->mBoard))return true;
 auto*d=GetNativeProjectileData(p);if(Outside(p)||p->mProjectileAge>2000){p->Die();return true;}const float py=float(GetNativeFusionPixelsY(p->mBoard));
 if(d->sourceMovingWay41==3){auto*z=p->mBoard->ZombieTryToGet(p->mTargetZombieID);if(!SourceTrackSearch41(z)){z=SourceTrackNearest41(p);p->mTargetZombieID=z?p->mBoard->ZombieGetID(z):ZOMBIEID_NULL;}if(z){float x=0,y=0,cx=0,cy=0;if(SourceTrackRoot41(z,x,y,cx,cy))p->mRotation=float(std::atan2(-(cy-p->mPosY-20)/py,(cx-p->mPosX-20)/kFusionBasePixelsX));}p->mVelX=std::cos(p->mRotation)*d->sourceTrackSpeed41*float(kFusionBasePixelsX*.01);p->mVelY=-std::sin(p->mRotation)*d->sourceTrackSpeed41*py*.01f;}
 else if(d->sourceMovingWay41==0){p->mVelX=d->sourceNormalSpeed41*float(kFusionBasePixelsX*.01);p->mVelY=0;}
 p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);TickNativeSourceLourCactus91Class41(p);
 if(d->sourceMovingWay41==11&&d->sourceLourTimer926_41>.2f){if(ChangeNativeProjectileSourceMovingWay41(p,0)){d=GetNativeProjectileData(p);d->specialType=0;p->mMotionType=MOTION_STRAIGHT;}}
 if(auto*s=EditNativeWorldRemainder269ShotState(p))s->ageTicks=p->mProjectileAge;
 Zombie*z=nullptr;while(p->mBoard->IterateZombies(z)){if(!z||z->mDead||z->mMindControlled)continue;const int status=GetNativeFusionZombieStatus(z);if(d->sourceMovingWay41==3?(p->mBoard->ZombieTryToGet(p->mTargetZombieID)!=z||!SourceTrackSearch41(z)):(z->mRow!=p->mRow||!SourceTrackGround41(status)))continue;if(Lour926Touches41(p,z))return Lour926Hit41(p,z);}return true;
}
