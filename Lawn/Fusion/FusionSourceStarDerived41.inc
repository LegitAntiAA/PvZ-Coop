bool StarWater41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1083&&FusionUsesSource41Plant(1083);}
int StarLight41(const Plant*p)
{int light=0;if(p)QueryNativeSourceTerrainLight41(p->mBoard,p->mPlantCol,p->mRow,light);return light;}
bool StarAuto41(const Plant*p)
{return SourceStarPlant41(p)&&(GetNativePlantData(p)->kind==1081||GetNativePlantData(p)->kind==1104)&&StarLight41(p)>=2;}
bool StarGround41(int s)
{return s>=0&&(s>=3&&s<=13?(s==4||s==5||s==6||s==8||s==11):s>=16&&s<=24?(s==17||s==18||s==19||s==22):s!=44);}
bool StarTargetCenter41(Zombie*z,float&x,float&y)
{
 std::array<MiasmaPoint41,8>a;uint8_t n=0;bool on=false;if(!QueryNativeMiasmaRootCollider41(z,a,n,on)||!on||n<3)return false;
 float left=a[0].x,right=left,top=a[0].y,bottom=top;for(unsigned i=1;i<n;++i){left=(std::min)(left,a[i].x);right=(std::max)(right,a[i].x);top=(std::min)(top,a[i].y);bottom=(std::max)(bottom,a[i].y);}x=(left+right)*.5f;y=(top+bottom)*.5f;return true;
}
bool StarDerivedTarget41(Plant*p,Zombie*&target)
{
 const auto kind=GetNativePlantData(p)->kind;
 if(kind==1457){
  std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return true;
  // Actual5E1F40 uses InLandStatus and virtual Alive; no team or ray filter.
  for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
   if(d&&!z->mDead&&!d->beforeDying&&GetNativeFusionZombieStatus(z)!=1&&GetNativeFusionZombieHealth(z)>0&&StarGround41(GetNativeFusionZombieStatus(z))){target=z;break;}}
  return true;
 }
 if(kind!=1085&&((kind!=1081&&kind!=1104)||StarLight41(p)==0))return false;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return true;
 const float vision=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX);
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);float x=0,y=0;if(!d||z->mDead||z->mMindControlled||!GetNativeSourceZombie269NodePoint(z,"",x,y)||x>=vision)continue;
  if(kind==1085?GetNativeFusionZombieStatus(z)==10:(z->mRow==p->mRow&&FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,d->beforeDying))){target=z;return true;}}
 return true;
}
bool StarGrowCallback41(const NativePlant41Key&key)
{auto*p=ResolveNativeAttributePlant41(key);if(!p||!StarWater41(p))return false;if(!GetNativePlantData(p)->sourceAttributeCount41){++GetNativePlantData(p)->sourceAttributeCount41;GetNativePlantData(p)->sourceStarGrowWait41=1.f/GetNativePlantData(p)->animationSpeed;p->mShootingCounter=0;LawnNet::NetPlaySourceSound284(p->mApp,56,.5f,1.f);}return true;}
bool StarDerivedUpdate41(Plant*&p)
{
 if(!StarWater41(p))return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 if(AdvanceNativeAttributeClock41(p,.01f,StarGrowCallback41)!=NativeAttributeStep41Result::Advanced)return false;
 p=ResolveNativeAttributePlant41(key);if(!p)return false;auto&wait=GetNativePlantData(p)->sourceStarGrowWait41;if(wait>=0){wait-=.01f;if(wait>=0)return false;}return true;
}
bool StarCanHit41(Projectile*p,Zombie*z)
{
 if(const auto*d=GetNativeProjectileData(p);d&&d->sourceRevision41&&GetNativeStar269ProjectileState(p))return CanNativeSourceStarHitZombie41(p,z);
 if(const auto*d=GetNativeProjectileData(p);d&&NativeSourceProjectilePhysicalMode41(*d))return NativeSourceCurrentMovementCanHit41(p,z);
 const auto*d=GetNativeProjectileData(p);const auto*zd=GetNativeSourceZombieData(z);if(!d||!zd||!z||z->mDead||z->mMindControlled||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie)return false;
 if(d->kind==42)return GetNativeFusionZombieStatus(z)==10;
 if(d->kind==48&&d->sourceMovingWay41==3&&d->sourceBulletStatus41!=4&&z->mRow!=p->mRow)return false;
 return SourceStar41CanHit(GetNativeFusionZombieStatus(z),z->mMindControlled,z->mRow-p->mRow,d->sourceMovingWay41);
}
