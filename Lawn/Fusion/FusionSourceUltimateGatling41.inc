namespace {
bool UltimateGatling41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==927&&FusionUsesSource41Plant(927);}
void UltimateGatling41Mode(Plant*p,uint8_t mode)
{auto& s=GetNativePlantData(p)->sourceUltimateGatling41;s.mode=mode;s.seconds=0;s.gun=false;s.gunWait=0;p->mShootingCounter=0;GetNativePlantData(p)->shootSeconds=-1;}
void UltimateGatling41Energy(Plant*p,int value)
{
 auto*d=GetNativePlantData(p);if(!d||!UltimateGatling41(p)||!d->sourceUltimateGatling41.ready||!Current(p)||p->mDead)return;
 auto& s=d->sourceUltimateGatling41;if(s.mode==0||s.mode==4)return;
 d->sourceAttributeCount41=int32_t(uint32_t(d->sourceAttributeCount41)+uint32_t(value));
 if(d->sourceAttributeCount41>150000){d->sourceAttributeCount41=0;UltimateGatling41Mode(p,4);return;}
 s.rate=d->sourceAttributeCount41>100000?2.f:d->sourceAttributeCount41>50000?1.5f:1.f;
}
Zombie* UltimateGatling41Target(Plant*p)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return nullptr;Zombie*z=nullptr;
 const float right=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*PX);
 while(p->mBoard->IterateZombies(z)){const auto*d=GetNativeSourceZombieData(z);float zx=0,zy=0;
  if(d&&!z->mDead&&!d->beforeDying&&d->health>0&&!z->mMindControlled&&z->mRow==p->mRow&&
   FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),false,false)&&
   GetNativeSourceZombie269NodePoint(z,"",zx,zy)&&zx>x&&zx<right)return z;
 }return nullptr;
}
void UltimateGatling41Shoot(Plant*p)
{
 NativePlant41Key key;int raw=0;float x=0,y=0;
 if(!TryBindNativePlant41(p,key)||!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,"head/Shoot",x,y)||!EnsureNativeProjectileVisuals(p->mBoard,93))return;
 const auto& s=GetNativePlantData(p)->sourceUltimateGatling41;
 const float charge=(std::clamp)(float(GetNativePlantData(p)->sourceAttributeCount41)/150000.f,0.f,1.f);
 const int damage=int(float(raw)+(float(raw)*3.f-float(raw))*charge);
 const float speed=s.rate==1.5f?9.f:6.f; // Source637740 ordinary equality branch; Travel20 is excluded.
 for(int i=-1;i<=1;++i){
  if(!(p=ResolveNativeAttributePlant41(key)))return;auto*b=p->mBoard;const float at=y-float(i)*.3f*float(GetNativeFusionPixelsY(b));
  auto*q=b->AddProjectile(int(x-20),int(at-20),p->mRenderOrder-1,p->mRow,PROJECTILE_PEA);if(!q)continue;
  q->mMotionType=MOTION_STRAIGHT;q->mPosX=x-20;q->mPosY=at-20;q->mPosZ=0;q->mShadowY=at;
  q->mVelX=speed*float(PX)*.01f;q->mVelY=q->mVelZ=q->mAccZ=0;q->mRotation=q->mRotationSpeed=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
  NativeProjectileData shot;shot.kind=93;shot.damage=damage;shot.sourceNormalSpeed41=speed;
  if(!PrepareNativeProjectileSource41(shot,927,0)||!MarkNativeSourceCapturedAttack41(shot,p)||!AttachNativeTravelProjectile369(p,q,shot))q->Die();
 }
 if(!(p=ResolveNativeAttributePlant41(key)))return;LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 const int value=int(float(p->mPlantHealth)*.1f),minimum=p->mPlantMaxHealth/8;
 if(p->mPlantHealth<=minimum){UltimateGatling41Energy(p,value);return;}
 // RealTakeDamage raises Event14(value,real=true), bypassing shield/GetDamage.
 p->mPlantHealth=SourcePlantDamage41Subtract(p->mPlantHealth,value);NativePlantHealthChanged(p,value,false,true);
 if((p=ResolveNativeAttributePlant41(key))&&p->mPlantHealth<=minimum){p->mPlantHealth=minimum;NativePlantHealthChanged(p);}
}
bool UltimateGatling41Ray(std::span<const MiasmaPoint41> polygon,double dx,double dy)
{
 bool inside=false;for(size_t i=0,j=polygon.size()-1;i<polygon.size();j=i++){
  const auto a=polygon[j],b=polygon[i];
  if((a.y>0)!=(b.y>0))if(0<(b.x-a.x)*(-a.y)/(b.y-a.y)+a.x)inside=!inside;
  const double ex=b.x-a.x,ey=b.y-a.y,den=dx*ey-dy*ex;
  if(std::abs(den)<1.e-12)continue;
  const double t=(a.x*ey-a.y*ex)/den,u=(a.x*dy-a.y*dx)/den;
  if(t>=0&&t<=20&&u>=0&&u<=1)return true;
 }return inside;
}
void UltimateGatling41Sector(Plant*p)
{
 NativePlant41Key key;int raw=0;float x=0,y=0;
 if(!TryBindNativePlant41(p,key)||!GetNativeSourceAttackDamage41(p,raw)||raw>(std::numeric_limits<int>::max)()/36||!GetNativeSourcePlantNodePoint(p,"head/Shoot",x,y))return;
 auto*b=p->mBoard;const auto serial=GetNativeContextLifetimeSerial41(b);auto*app=p->mApp;std::vector<uint32_t> hits;
 Zombie*z=nullptr;while(b->IterateZombies(z)){const auto*d=GetNativeSourceZombieData(z);if(z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8> points{};uint8_t n=0;bool enabled=false;if(!QueryNativeMiasmaRootCollider41(z,points,n,enabled)||!enabled||n<3)continue;
  for(unsigned i=0;i<n;++i){points[i].x=float((points[i].x-x)/PX);points[i].y=float(-(points[i].y-y)/GetNativeFusionPixelsY(b));}
  for(int i=0;i<15;++i){const double a=(-15.+double(i)*2.142857)*pi/180.;if(UltimateGatling41Ray({points.data(),n},std::cos(a),std::sin(a))){hits.push_back(b->mZombies.DataArrayGetID(z));break;}}
 }
 for(auto uid:hits){if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!(p=ResolveNativeAttributePlant41(key)))return;
  z=b->mZombies.DataArrayTryToGet(uid);if(z&&!z->mDead)(void)ApplyNativeSourceTypedDamage41(z,1,raw*36,927,false);
 }
 if((p=ResolveNativeAttributePlant41(key)))for(int sound:{61,59,60})LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(sound),.5f,1.f);
}
void UltimateGatling41Interval(Plant*p)
{
 NativePlant41Key key;int raw=0;float x=0,y=0;
 if(!TryBindNativePlant41(p,key)||!GetNativeSourceAttackDamage41(p,raw)||raw>(std::numeric_limits<int>::max)()/18||!GetNativeSourcePlantNodePoint(p,"head/Shoot",x,y))return;
 auto*b=p->mBoard;auto*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const int row=p->mRow;
 if(!CanApplyNativeSourceFireLine363(b,row,false,nullptr,927,raw*18,true)||!CanApplyNativeSourceGlobalFreeze41(b,x,y,400))return;
 (void)ApplyNativeSourceFireLine363(b,row,false,927,raw*18,true);
 if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return;(void)ApplyNativeSourceGlobalFreeze41(b,x,y,400);
 if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return;
 std::vector<uint32_t> plants;Plant*q=nullptr;while(b->IteratePlants(q))if(!q->mDead&&q->mRow==row)plants.push_back(b->mPlants.DataArrayGetID(q));
 for(auto uid:plants){if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return;q=b->mPlants.DataArrayTryToGet(uid);
  if(!q||q->mDead||!NativeSourcePlantRecoveryAllowed41(q))continue;
  q->mPlantHealth=int((std::min)(int64_t(q->mPlantMaxHealth),int64_t(q->mPlantHealth)+1000));NativePlantHealthChanged(q,1000,true,false);
 }
}
void InitializeUltimateGatling41(Plant*p)
{
 auto*d=GetNativePlantData(p);d->sourceUltimateGatling41={};d->sourceUltimateGatling41.ready=true;d->sourceAttributeCount41=0;
 d->animationSpeed=RandRangeFloat(.9f,1.1f);d->batchMode=d->batchBagCount=d->batchRageTicks=d->batchShotCount=0;
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;d->shootSeconds=-1;
}
bool UpdateUltimateGatling41(Plant*p)
{
 if(!UltimateGatling41(p))return false;if(!Playing(p)||p->mDead)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);auto&s=d->sourceUltimateGatling41;
 if(!s.ready)return true;d->idleSeconds+=.01f;
 if(s.mode!=0&&s.mode!=4&&AdvanceNativeSourceAttackCounter41(p)<0){
  p->mLaunchCounter=int(std::ceil(.5f*RandRangeFloat(.95f,1.05f)*100));const bool target=UltimateGatling41Target(p)!=nullptr;
  if(target&&s.mode==1)UltimateGatling41Mode(p,2);else if(!target&&s.mode>=2)UltimateGatling41Mode(p,1);
 }
 const uint8_t mode=s.mode;const float before=s.seconds,step=.01f*d->animationSpeed*(mode==4?.4f:(mode==2||mode==3?s.rate:1.f));s.seconds+=step;
 if(mode==0){if(s.seconds>=2.6666667f)UltimateGatling41Mode(p,1);return true;}
 if(mode==1){s.seconds=std::fmod(s.seconds,2.f);return true;}
 if(mode==2||mode==3){
  constexpr float shoot[]={.33333334f,.5f,.6666667f,.8333333f,1,1.1666666f};
  const float after=s.seconds;
  if(mode==2){for(float at:shoot)if(before<at&&after>=at){UltimateGatling41Shoot(p);if(!(p=ResolveNativeAttributePlant41(key))||GetNativePlantData(p)->sourceUltimateGatling41.mode!=mode)return true;}}
  else if(before<.083333336f&&s.seconds>=.083333336f){UltimateGatling41Shoot(p);if(!(p=ResolveNativeAttributePlant41(key))||GetNativePlantData(p)->sourceUltimateGatling41.mode!=mode)return true;}
  auto&now=GetNativePlantData(p)->sourceUltimateGatling41;if(now.seconds>=(mode==2?1.25f:.16666667f))UltimateGatling41Mode(p,3);return true;
 }
 // Four actual Bigshoot bursts: source clips invoke StartBigShoot / sector / End / Interval.
 const float after=s.seconds;
 for(int burst=0;burst<4;++burst){const float start=.41666666f+.75f*burst,end=1.0833334f+.75f*burst;
  if(before<start&&after>=start){auto&now=GetNativePlantData(p)->sourceUltimateGatling41;now.gun=true;now.gunWait=0;now.rate=2;UltimateGatling41Shoot(p);if(!(p=ResolveNativeAttributePlant41(key)))return true;GetNativePlantData(p)->sourceUltimateGatling41.gunWait=.075f;}
  for(int i=0;i<7;++i){const float at=.5f+.75f*burst+float(i)/12.f;if(before<at&&after>=at){UltimateGatling41Sector(p);if(!(p=ResolveNativeAttributePlant41(key)))return true;}}
  if(before<end&&after>=end){auto&now=GetNativePlantData(p)->sourceUltimateGatling41;now.gun=false;now.gunWait=0;now.rate=1;}
  const float interval=1.1166667f+.75f*burst;if(before<interval&&after>=interval){UltimateGatling41Interval(p);if(!(p=ResolveNativeAttributePlant41(key)))return true;}
 }
 auto&now=GetNativePlantData(p)->sourceUltimateGatling41;if(now.gun){now.gunWait-=.01f;if(now.gunWait<=0){now.gunWait+=.075f;UltimateGatling41Shoot(p);if(!(p=ResolveNativeAttributePlant41(key)))return true;}}
 if(GetNativePlantData(p)->sourceUltimateGatling41.seconds>=3.6666667f)UltimateGatling41Mode(p,1);return true;
}
bool UltimateSteel41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&d->kind==93&&d->sourceFromType41==927&&d->sourceMovingWay41==0;}
bool UltimateSteel41Target(const Projectile*p,Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return z&&!z->mDead&&d&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&!z->mMindControlled&&z->mBoard==p->mBoard&&z->mRow==p->mRow&&GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z));}
bool UltimateSteel41Impact(Projectile*p,Zombie*z)
{
 if(!UltimateSteel41(p))return false;if(!Playing(p)||p->mDead||!UltimateSteel41Target(p,z))return true;
 auto*b=p->mBoard;auto*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto uid=b->mProjectiles.DataArrayGetID(p),zuid=b->mZombies.DataArrayGetID(z);const int raw=GetNativeProjectileData(p)->damage;const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;const int order=p->mRenderOrder;
 if(!ApplyNativeSourceProjectileDamage41(p,z,0,raw,927,false))return true;
 if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return true;
 app->AddTodParticle(x,y,order,PARTICLE_PEA_SPLAT);LawnNet::NetBroadcastParticle(app,x,y,order,PARTICLE_PEA_SPLAT);
 z=b->mZombies.DataArrayTryToGet(zuid);FusionSource41ArmorFacts armor;FusionSource41ImpactSoundPlan sound;
 if(z&&QueryNativeSource41ArmorFacts(z,armor)&&TryPlanGarlic177ImpactSound41(GetNativeFusionZombieKind(z),armor,sound))for(uint8_t i=0;i<sound.groups;++i)LawnNet::NetPlaySourceSound284(app,uint16_t(sound.first[i]+RandRangeInt(0,sound.count[i]-1)),.5f,1.f);
 p=b->mProjectiles.DataArrayTryToGet(uid);if(p&&!p->mDead&&GetNativeProjectileData(p))Retire(p);return true;
}
}
void NativeSourcePlantHealthEvent41(Plant*changed,int value,bool recovery,bool real)
{
 NativeSourceHugeNut997PlantHealth41(changed,value,recovery,real);
 if(!changed||!value||!Current(changed))return;(void)real;
 const auto*changedData=GetNativePlantData(changed);if(!changedData)return;
 const uint16_t changedKind=changedData->kind;uint32_t tags=0;const bool donorNut=TryGetNativeSourcePlantTags41(changed,tags)&&(tags&(1u<<8));
 auto*b=changed->mBoard;auto*app=changed->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);std::vector<uint32_t> subscribers;Plant*p=nullptr;
 while(b->IteratePlants(p))if(!p->mDead){const auto*d=GetNativePlantData(p);
    if(UltimateGatling41(p)||(recovery&&changedKind!=310&&d&&d->kind==310&&FusionUsesSource41Plant(310)))subscribers.push_back(b->mPlants.DataArrayGetID(p));}
 for(auto uid:subscribers){if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return;p=b->mPlants.DataArrayTryToGet(uid);if(!p||p->mDead)continue;
    const auto*d=GetNativePlantData(p);if(d&&d->kind==310)ReceiveNativeSourceMachineRecovery41(p,value,donorNut);else UltimateGatling41Energy(p,value);}
}
