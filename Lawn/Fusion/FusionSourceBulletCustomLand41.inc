// Actual effective virtual slot18 callbacks. Included after the genuine source
// family receivers; movement/contact selectors never choose these methods.
namespace {
bool SourceMidBombLandStatus41(int status)
{switch(status){case 1:case 7:case 10:case 12:case 16:case 20:case 21:case 22:case 23:case 24:case 44:return false;default:return true;}}
struct SourceMidBombLand41 {
 SourcePhysicalBulletKey41 key;float x,y,radius;int row,raw,report,rowRange=1;std::vector<NativePoisonRecipient41> query;
 SourceMidBombLand41(Projectile*p,float centerX,float centerY,float range,int damage):key(p),x(centerX),y(centerY),radius(range),row(p->mRow),raw(damage),report(GetNativeProjectileData(p)->sourceFromType41){}
 bool Prepare()
 {
  std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.b,order))return false;
  const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(key.b));
  for(auto uid:order){auto*z=key.b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
   std::array<MiasmaPoint41,8>polygon;uint8_t n=0;bool enabled=false,hit=false;if(!QueryNativeSourceRawRootCollider41(z,polygon,n,enabled))return false;if(!enabled||n<3)continue;
   for(uint8_t i=0;i<n;++i)polygon[i]={(polygon[i].x-x)/px,(polygon[i].y-y)/py};
   if(!TryMiasmaCirclePolygon41(0,0,radius,{polygon.data(),n},hit))return false;if(!hit)continue;
   NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref))return false;
   if(!z->mMindControlled&&std::abs(z->mRow-row)<=rowRange&&SourceMidBombLandStatus41(GetNativeFusionZombieStatus(z))&&!CanApplyNativeSourceTypedDamage41(z,10,raw,report,false))return false;
   query.push_back(ref);
  }return key.P()!=nullptr;
 }
 void Apply()
 {
  // AoeDamage.Bomb84FB20 calls TakeDamage with a literal NULL source and type10.
  for(const auto&ref:query){if(!key.World())return;auto*z=ResolveNativePoisonRecipient41(ref);
   if(z&&!z->mMindControlled&&std::abs(z->mRow-row)<=rowRange&&SourceMidBombLandStatus41(GetNativeFusionZombieStatus(z)))(void)ApplyNativeSourceTypedDamage41(z,10,raw,report,false);}
 }
};
bool SourceMidBombBulletLand41(Projectile*p,bool apply)
{
 const auto shot=*GetNativeProjectileData(p);const float py=float(GetNativeFusionPixelsY(p->mBoard));
 const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20+(shot.kind==230?.5f*py:0.f),radius=shot.kind==80?2.f:1.5f;
 SourceMidBombLand41 bomb(p,x,y,radius,shot.kind==24?10:shot.kind==80?450:shot.damage);
 const int sound=shot.kind==24?70:shot.kind==80?41:shot.kind==230?43:47;
 if(!LawnNet::NetSourceSound284Ready(p->mApp,uint16_t(sound))||!bomb.Prepare())return false;if(!apply)return true;
 if(shot.kind==231){ // Source PS8 at sorting row11, then sound47, then MidBomb.
  LawnNet::NetPlaySourceSound284(bomb.key.app,47,.5f,1.f);bomb.Apply();
 }else if(shot.kind==24){bomb.Apply();if(!bomb.key.World())return true;LawnNet::NetPlaySourceSound284(bomb.key.app,70,.5f,1.f);}
 else if(shot.kind==80){bomb.Apply();if(!bomb.key.World())return true;bomb.key.b->ShakeBoard(3,-4);LawnNet::NetPlaySourceSound284(bomb.key.app,41,.5f,1.f);}
 else{bomb.Apply();if(!bomb.key.World())return true;LawnNet::NetPlaySourceSound284(bomb.key.app,43,.2f,1.f);}
 // Exact PS28/68/41/8 tails are proven presentation-only and deferred.
 if((p=bomb.key.P()))p->Die();return true;
}
bool SourceJackboxStarLand41(Projectile*p,bool apply)
{
 const auto shot=*GetNativeProjectileData(p);SourceMidBombLand41 bomb(p,p->mPosX+20,p->mPosY+p->mPosZ+20,1.5f,shot.damage);bomb.rowRange=0;
 if(!LawnNet::NetSourceSound284Ready(p->mApp,43)||!bomb.Prepare())return false;if(!apply)return true;
 bomb.Apply();if(!bomb.key.World())return true;
 // Exact CreateParticle41 BombKirov is presentation-only, explicitly deferred.
 LawnNet::NetPlaySourceSound284(bomb.key.app,43,.2f,1.f);if((p=bomb.key.P()))p->Die();return true;
}
bool SourceSunBulletLandCan41(const Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);if(!d||(d->kind!=8&&d->kind!=109&&d->kind!=96&&d->kind!=165))return false;
 const int count=d->kind==96?2:d->kind==165||d->sourceBulletStatus41==3?1:0;
 if(!NativeSourceSunCoinCanFit41(p->mBoard,count))return false;
 for(uint16_t s:{0,1,2})if(!LawnNet::NetSourceSound284Ready(p->mApp,s))return false;return true;
}
bool SourceSunBulletLand41(Projectile*p)
{
 SourcePhysicalBulletKey41 key(p);const auto shot=*GetNativeProjectileData(p);
 const auto birth=[&](uint16_t item){if((p=key.P()))(void)CreateNativeSourceSunItemAt41(key.b,item,p->mPosX+20,p->mPosY+p->mPosZ+20);};
 if(shot.kind==165)birth(2);else if(shot.kind==96||shot.sourceBulletStatus41==3)birth(13);
 if(!key.P())return true;
 // CreateParticle96 is the exact pure SunSplat tail, explicitly deferred.
 // 96 creates its second LittleSun AFTER its only integer sound draw.
 LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 if(shot.kind==96)birth(13);
 if((p=key.P()))p->Die();return true;
}
bool SourceSunCannon184Land41(Projectile*p,bool apply)
{
 SourcePhysicalBulletKey41 key(p);const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(key.b)),x=p->mPosX+20,y=p->mPosY+p->mPosZ+20-.5f*py;
 if(!LawnNet::NetSourceSound284Ready(key.app,40)||!NativeSourceSunCoinCanFit41(key.b,1))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.b,order))return false;std::vector<NativePoisonRecipient41>query;
 for(auto uid:order){auto*z=key.b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>polygon;uint8_t n=0;bool enabled=false,hit=false;if(!QueryNativeSourceRawRootCollider41(z,polygon,n,enabled))return false;if(!enabled||n<3)continue;
  for(uint8_t i=0;i<n;++i)polygon[i]={(polygon[i].x-x)/px,(polygon[i].y-y)/py};if(!TryMiasmaCirclePolygon41(0,0,2,{polygon.data(),n},hit))return false;if(!hit)continue;
  NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref))return false;
  if(!z->mMindControlled&&!CanApplyNativeSourceCharred315(z,GetNativeProjectileData(p)->damage,nullptr,GetNativeProjectileData(p)->sourceFromType41))return false;query.push_back(ref);
 }
 if(!apply)return key.P()!=nullptr;key.b->ShakeBoard(3,-4);LawnNet::NetPlaySourceSound284(key.app,40,.5f,1.f);
 // Actual CreateParticle100 LanternCloud is a proven pure PS, deferred.
 for(const auto&ref:query){p=key.P();if(!p)return true;auto*z=ResolveNativePoisonRecipient41(ref);if(z&&!z->mMindControlled){const auto shot=*GetNativeProjectileData(p);(void)ApplyNativeSourceCharred315(z,shot.damage,shot.sourceFromType41);}}
 if(!key.P())return true;(void)CreateNativeSourceSunItemAt41(key.b,1,x,y);if((p=key.P()))p->Die();return true;
}
bool SourceCherryBulletLand41(Projectile*p,bool apply)
{
 const auto shot=*GetNativeProjectileData(p);
 if((shot.kind==3||shot.kind==145)&&shot.isZombieBullet){if(shot.kind!=3)return false;return apply?InvokeNativeSourceHostileCherry3Land41(p):CanInvokeNativeSourceHostileCherry3Land41(p);}
 SourcePhysicalBulletKey41 key(p);const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;const int row=p->mRow,variant=shot.kind==180?5:2;
 if(!CanApplyNativeSourceCherry269ExplosionAt(key.b,x,y,row,variant,shot.sourceFromType41,shot.damage,shot.sourceFromType41==-1))return false;
 if(!apply)return key.P()!=nullptr;
 (void)ApplyNativeSourceCherry269ExplosionAt(key.b,x,y,row,variant,shot.sourceFromType41,shot.damage,shot.sourceFromType41==-1);
 if((p=key.P()))p->Die();return true;
}
bool SourceSpecialBulletLandKind41(uint16_t kind)
{
 switch(kind){
 case 8:case 109:case 96:case 165:case 43:case 199:
 case 65:case 68:case 69:case 73:case 83:case 84:case 166:case 187:case 192:
 case 24:case 80:case 230:case 231:case 14:case 139:case 184:
 case 3:case 145:case 167:case 180:case 233:case 89:case 116:
 case 101:case 224:case 172:case 173:case 152:case 207:case 247:return true;
 default:return false;
 }
}
bool SourceSpecialBulletLandCan41(const Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);if(!d)return false;
 switch(d->kind){
 case 8:case 109:case 96:case 165:return SourceSunBulletLandCan41(p);
 case 43:case 199:return SourceJackboxStarLand41(const_cast<Projectile*>(p),false);
 case 65:case 68:case 69:case 73:case 83:case 84:case 166:case 187:case 192:return CanInvokeNativeSourceCannonLand41(p);
 case 24:case 80:case 230:case 231:return SourceMidBombBulletLand41(const_cast<Projectile*>(p),false);
 case 14:return CanInvokeNativeSourcePuffLoveLand41(p);
 case 139:return CanInvokeNativeSourceLotus139Land41(p);
 case 184:return SourceSunCannon184Land41(const_cast<Projectile*>(p),false);
 case 3:case 145:case 167:case 180:return SourceCherryBulletLand41(const_cast<Projectile*>(p),false);
 case 233:return CanInvokeNativeSourceBlackJackbox233Land41(p);
 case 89:return IsNativeSourceUltimateChomperProjectile41(p)&&LawnNet::NetSourceSound284Ready(p->mApp,40);
 case 116:return CanInvokeNativeSourceIronPeaAir116Land41(p);
 case 101:case 224:case 172:case 173:return CanInvokeNativeSourceMelonClassLand41(p);
 case 152:return !d->hitLatched&&LawnNet::NetSourceSound284Ready(p->mApp,70);
 case 207:return LawnNet::NetSourceSound284Ready(p->mApp,70);
 case 247:return CanInvokeNativeSourceLunarEssence247Land41(p);
 default:return false;
 }
}
bool SourceSpecialBulletLand41(Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);if(!d)return false;
 switch(d->kind){
 case 8:case 109:case 96:case 165:return SourceSunBulletLand41(p);
 case 43:case 199:return SourceJackboxStarLand41(p,true);
 case 65:case 68:case 69:case 73:case 83:case 84:case 166:case 187:case 192:return InvokeNativeSourceCannonLand41(p);
 case 24:case 80:case 230:case 231:return SourceMidBombBulletLand41(p,true);
 case 14:return InvokeNativeSourcePuffLoveLand41(p);
 case 139:return InvokeNativeSourceLotus139Land41(p);
 case 184:return SourceSunCannon184Land41(p,true);
 case 3:case 145:case 167:case 180:return SourceCherryBulletLand41(p,true);
 case 233:return ApplyNativeSourceBlackJackbox233Hit41(p,p->mRow);
 case 89:return HitNativeSourceUltimateChomperProjectile41(p,nullptr);
 case 116:return ApplyNativeSourceIronPeaAir116Impact41(p,nullptr);
 case 101:case 224:case 172:case 173:return InvokeNativeSourceMelonClassLand41(p);
 case 152:return ApplyNativeSourceUmbrellaDoom152Impact41(p);
 case 247:return InvokeNativeSourceLunarEssence247Land41(p);
 case 207:{SourcePhysicalBulletKey41 key(p);Shooter33ProjectileKey41 source(p);(void)GraphLeafPoison207Area41(source,p->mRow);
  if(!key.P())return true; // Actual Particle143 has no gameplay component.
  LawnNet::NetPlaySourceSound284(key.app,70,.5f,1.f);if((p=key.P()))p->Die();return true;}
 default:return false;
 }
}
}
