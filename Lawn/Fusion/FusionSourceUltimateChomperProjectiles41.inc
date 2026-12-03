// Source89 is a genuine Bullet_garlicBomb; Source3 retains its own Cherry hit.
namespace {
struct UltimateChomperShotKey41 {
 LawnApp*app;Board*b;uint64_t serial;uint32_t epoch,uid;uint16_t net;
 explicit UltimateChomperShotKey41(Projectile*q):app(q->mApp),b(q->mBoard),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),uid(b->mProjectiles.DataArrayGetID(q)),net(q->mNetId){}
 bool Same()const{auto*c=app->mBoard==b?GetNativeContext(b):nullptr;return c&&!c->adventureTeardown&&c->epoch==epoch&&c->lifetimeSerial==serial;}
 Projectile*Get()const{if(!Same())return nullptr;auto*q=b->mProjectiles.DataArrayTryToGet(uid);return q&&!q->mDead&&q->mNetId==net?q:nullptr;}
};
bool UltimateChomperLand41(int status)
{switch(status){case 1:case 7:case 10:case 12:case 16:case 20:case 21:case 22:case 23:case 24:case 44:return false;default:return status>=0;}}
bool UltimateChomperProjectileTouches41(Projectile*q,Zombie*z,bool circle=false)
{
 auto*c=GetNativeContext(q->mBoard);std::array<MiasmaPoint41,8>a;uint8_t n=0;bool enabled=false,hit=false;
 if(!c||!c->zombieVisuals||!c->zombieVisuals->MiasmaRootCollider41(z,a,n,enabled,true)||!enabled)return false;
 const float x=q->mPosX+20,y=q->mPosY+20,py=float(GetNativeFusionPixelsY(q->mBoard));
 for(uint8_t i=0;i<n;++i){const float dx=(a[i].x-x)/kFusionBasePixelsX,dy=-(a[i].y-y)/py;
  a[i].x=dx*std::cos(q->mRotation)+dy*std::sin(q->mRotation);a[i].y=-dx*std::sin(q->mRotation)+dy*std::cos(q->mRotation);}
 if(circle)return TryMiasmaCirclePolygon41(0,0,1.5f,{a.data(),n},hit)&&hit;
 const bool garlic=GetNativeProjectileData(q)->kind==89;const float scale=garlic?.276256f:.25f,cx=garlic?-.003484249f:0,cy=garlic?-.07547948f:-.56675196f,w=garlic?2.2239718f:2.13f,h=garlic?1.7006075f:3.013503f;
 return FusionShulkBoxPolygon41((cx-w*.5f)*scale,(cy-h*.5f)*scale,(cx+w*.5f)*scale,(cy+h*.5f)*scale,{a.data(),n},hit)&&hit;
}
bool UltimateChomperProjectileTarget41(Projectile*q,Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);const auto*shot=GetNativeProjectileData(q);return z&&d&&!z->mDead&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&
 SourceChomperBlock41Target(GetNativeFusionZombieStatus(z),shot->sourceMovingWay41==5||shot->sourceMovingWay41==8||z->mRow==q->mRow,z->mMindControlled,GetNativeFusionZombieHealth(z));}
}
bool IsNativeSourceUltimateChomperProjectile41(const Projectile*q)
{
 const auto*d=GetNativeProjectileData(q);return d&&d->sourceRevision41&&((d->kind==89&&(d->sourceFromType41==-1||NativeSourceProjectilePhysicalMode41(*d))&&!d->sourceCapturedAttack41)||
  (d->kind==3&&(d->sourceFromType41==903||NativeCabbageFume1369Copy41(*d))&&d->sourceCapturedAttack41))&&NativeProjectileMetadataValid(*d,q->mProjectileType,q->mMotionType);
}
bool HitNativeSourceUltimateChomperProjectile41(Projectile*q,Zombie*hit)
{
 if(NativeSourceCabbageFume1369HitBlocked41(q,hit))return true;
 NativeSourceThrowHit1369Scope41 cabbageFumeScope41(q,hit);

 if(!IsNativeSourceUltimateChomperProjectile41(q))return false;
 if(q->mDead||q->mNetGhost||q->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(q->mBoard))return true;
 if(GetNativeProjectileData(q)->kind==3)return ApplyNativeShooterBatchProjectileImpact(q,hit);
 auto*d=GetNativeProjectileData(q);if(d->hitLatched)return true;UltimateChomperShotKey41 key(q);const int row=q->mRow,raw=d->damage,report=d->sourceFromType41;
 std::vector<NativePoisonRecipient41> victims;Zombie*z=nullptr;
 while(key.b->mZombies.IterateNext(z)){const auto*s=GetNativeSourceZombieData(z);
  if(!s||z->mDead||z->mMindControlled||s->collisionLayer41!=MiasmaSourceLayer41::Zombie||std::abs(z->mRow-row)>1||!UltimateChomperLand41(GetNativeFusionZombieStatus(z))||!UltimateChomperProjectileTouches41(q,z,true))continue;
  NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref)||!CanApplyNativeSourceProjectileDamage41(q,z,10,raw,report,false)||!CanSetNativePoison41(z,10))return true;victims.push_back(ref);}
 GetNativeProjectileData(q)->hitLatched=true;
 // Pure PS78 GarlicBombSplat is explicitly deferred; no legacy particle alias.
 for(const auto&v:victims){if(!(q=key.Get()))return true;if((z=ResolveNativePoisonRecipient41(v))){
  (void)ApplyNativeSourceProjectileDamage41(q,z,10,raw,report,false);if(!key.Same())return true;(void)SetNativePoisonAllocated41(v,10);}}
 if(key.Same())LawnNet::NetPlaySourceSound284(key.app,40,.2f,1.f);if((q=key.Get()))q->Die();return true;
}
bool UpdateNativeSourceUltimateChomperProjectile41(Projectile*q)
{
 if(!IsNativeSourceUltimateChomperProjectile41(q))return false;
 if(q->mDead||q->mNetGhost||q->mApp->NetIsClient()||!CanApplyNativeFusionGameplay(q->mBoard))return true;
 UltimateChomperShotKey41 key(q);const auto*d=GetNativeProjectileData(q);float age=0;bool expired=false;
 if(!SampleNativeProjectileSourceExist41(q,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(d->sourceMovingWay41,age,expired))return true;
 const double py=GetNativeFusionPixelsY(key.b);if(expired){q->Die();return true;}
 const float floor=GetNativeSourceBulletLandY41(key.b,q->mPosX+20,q->mRow);
 if(d->sourceMovingWay41==8){
  if(key.b->mMainCounter&1)return true;
  // Shared actual MoveWay_throw: test old position, then FixedUpdate velocity.
  if(q->mPosY+20>floor-.5f*float(py)&&q->mVelY>0){(void)HitNativeSourceUltimateChomperProjectile41(q,nullptr);return true;}
  q->mVelY+=float(14.715*.02*py*.01);q->mPosX+=q->mVelX*2;q->mPosY+=q->mVelY*2;q->mShadowY=floor;
 }else{
  if(!(key.b->mMainCounter&1)){
   if(d->kind==3){bool landed=false;if(!StepNativeSourceFlatBulletRoof41(q,.02f,landed))return true;if(landed){(void)HitNativeSourceUltimateChomperProjectile41(q,nullptr);return true;}}
   q->mVelX=float((d->sourceMovingWay41==5?std::cos(q->mRotation):1.f)*d->sourceNormalSpeed41*kFusionBasePixelsX*.01);q->mVelY=d->sourceMovingWay41==5?float(-std::sin(q->mRotation)*d->sourceNormalSpeed41*py*.01):0.f;
  }
  q->mShadowY=d->sourceMovingWay41==0?floor-.2f*float(py):q->mPosY+20+.7f*float(py);q->mPosX+=q->mVelX;q->mPosY+=q->mVelY;
 }
 q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 const double sx=(q->mPosX+20-key.b->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8,sy=2.3-(q->mPosY+20-(key.b->GridToPixelY(0,0)+50))/py;
 const double lower=2.3-(key.b->GridToPixelY(0,GetNativeFusionRowCount(key.b)-1)-key.b->GridToPixelY(0,0))/py-.6;
 if(sx< -12||sx>1.35*(key.b->GetColumnCount()-1)-4.8+3.85||sy<lower||sy>6.5){q->Die();return true;}
 Zombie*z=nullptr;while(key.b->IterateZombies(z))if(UltimateChomperProjectileTarget41(q,z)&&UltimateChomperProjectileTouches41(q,z)){(void)HitNativeSourceUltimateChomperProjectile41(q,z);return true;}return true;
}
