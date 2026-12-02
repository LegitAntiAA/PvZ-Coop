namespace {
bool ShooterGroup41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceShooterGroup41Kind(d->kind);}
bool ShooterGroup41Active(Plant*p)
{return Live(p)&&NativeSourcePlantDamage41WorldSupported(p->mBoard)&&!p->mIsAsleep&&!NativePlantDisabled363(p);}
bool ShooterGroup41Land(int status)
{if(status>=3&&status<=13)return status==4||status==5||status==6||status==8||status==11;if(status>=16&&status<=24)return status==17||status==18||status==19||status==22;return status>=0&&status<=48&&status!=44;}
bool ShooterGroup41Circle(Zombie*z,float x,float y,double radius)
{std::array<MiasmaPoint41,8> v{};uint8_t n=0;bool on=false;if(!QueryNativeMiasmaRootCollider41(z,v,n,on)||!on||n<3)return false;for(unsigned i=0;i<n;++i){v[i].x=float((v[i].x-x)/kFusionBasePixelsX);v[i].y=float((v[i].y-y)/GetNativeFusionPixelsY(z->mBoard));}bool hit=false;return TryMiasmaCirclePolygon41(0,0,radius,{v.data(),n},hit)&&hit;}
const char* ShooterGroup41Muzzle(uint16_t kind)
{return kind==1300?"body/Shoot":kind==1306?"GatlingPea_head/Shoot":kind==1358?"FumeShroom_head/Shoot":kind==1330||kind==1485?"headPos2/Shoot":kind==1497?"Mid/Shoot":"Shoot";}
bool ShooterGroup41Target(Plant*p,Zombie*z,bool close=false)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||z->mDead||z->mMindControlled||d->beforeDying||d->health<=0)return false;
 const auto kind=GetNativePlantData(p)->kind;float x=0,y=0,zx=0,zy=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y)||!GetNativeSourceZombie269NodePoint(z,"",zx,zy))return false;
 if(kind==1300&&close){float sx=0,sy=0;return std::abs(z->mRow-p->mRow)<3&&ShooterGroup41Land(GetNativeFusionZombieStatus(z))&&GetNativeSourcePlantNodePoint(p,ShooterGroup41Muzzle(kind),sx,sy)&&ShooterGroup41Circle(z,sx,sy,3);}
 if(zx<=x||zx>=p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX)return false;
 const int rows=kind==1330||kind==1472||kind==1497?1:kind==1485?GetNativeFusionRowCount(p->mBoard):0;
 return std::abs(z->mRow-p->mRow)<=rows&&FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),false,false);
}
bool ShooterGroup41HasTarget(Plant*p)
{Zombie*z=nullptr;while(p->mBoard->IterateZombies(z))if(ShooterGroup41Target(p,z)||GetNativePlantData(p)->kind==1300&&ShooterGroup41Target(p,z,true))return true;return false;}
void ShooterGroup41Sound(Plant*p,bool puff=false)
{LawnNet::NetPlaySourceSound284(p->mApp,puff?57:uint16_t(RandRangeInt(3,4)),.5f,1.f);}
Projectile* ShooterGroup41Emit(Plant*p,uint16_t kind,int row,float x,float y,uint8_t way=0,float angle=0)
{
 int raw=0;if(!ShooterGroup41Active(p)||row<0||row>=GetNativeFusionRowCount(p->mBoard)||!GetNativeSourceAttackDamage41(p,raw)||!EnsureNativeProjectileVisuals(p->mBoard,kind))return nullptr;
 const uint16_t owner=GetNativePlantData(p)->kind;NativeProjectileData shot;shot.kind=kind;shot.damage=raw;shot.specialType=way==2?(row<p->mRow?4:5):0;
 if(!PrepareNativeProjectileSource41(shot,owner,way)||!MarkNativeSourceCapturedAttack41(shot,p))return nullptr;
 if(owner==1497){shot.sourceParentId41=p->mNetId;shot.sourceParentToken41=GetNativePlantData(p)->instanceToken;}
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,row,kind==9?PROJECTILE_PUFF:PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=way==5?MOTION_STAR:way==2?MOTION_THREEPEATER:MOTION_STRAIGHT;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mShadowY=y;
 q->mVelX=float(6*std::cos(angle)*kFusionBasePixelsX*.01);q->mVelY=float(-6*std::sin(angle)*GetNativeFusionPixelsY(p->mBoard)*.01);q->mVelZ=q->mAccZ=0;q->mRotation=angle;q->mRotationSpeed=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}return q;
}
void ShooterGroup41Damage(Plant*p,uint8_t mode)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;float x=0,y=0;if(mode!=3&&!GetNativeSourcePlantNodePoint(p,mode==1?"":"body/Shoot",x,y))return;
 const auto kind=key.kind;if(mode==2&&!NativeSourcePlantShootEvent5Bindings41(key.board))return;std::vector<uint32_t> victims;if(!GetNativeSourceZombieBirthOrder313(key.board,victims))return;
 if(mode==1)std::reverse(victims.begin(),victims.end());bool hit=false;
 for(auto uid:victims){if(!(p=ResolveNativeAttributePlant41(key)))return;auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);float zx=0,zy=0;
  if(!z||z->mDead||!zd||z->mMindControlled||!ShooterGroup41Land(GetNativeFusionZombieStatus(z))||!GetNativeSourceZombie269NodePoint(z,"",zx,zy))continue;
  if(mode==1&&(z->mRow!=p->mRow||zx<=x))continue;
  if(mode==2&&(std::abs(z->mRow-p->mRow)>=3||!ShooterGroup41Circle(z,x,y,3)))continue;
  if(mode==3){int team=0;NativePlant41Facts facts;if(!TryReadNativePlant41(key,facts)||!TryReadNativeZombieTeam41(z,team)||team==facts.team||std::abs(z->mRow-p->mRow)>1)continue;float px=0,py=0;if(!GetNativeSourcePlantNodePoint(p,"",px,py)||zx<=px)continue;}
  int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return;
  if(mode==3&&(p->mRow==0||p->mRow+1==GetNativeFusionRowCount(key.board))&&z->mRow==p->mRow){if(raw>(std::numeric_limits<int>::max)()/2)return;raw*=2;}
  if(ApplyNativeSourceTypedDamage41(z,1,raw,kind,false))hit=true;
 }
 if(ResolveNativeAttributePlant41(key)&&hit)LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
}
void ShooterGroup41Lantern(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;std::vector<uint32_t> victims;if(!GetNativeSourceZombieBirthOrder313(key.board,victims))return;
 const int light=GetNativeFireLightLevel(p);const float range=light>2?10.f:5.f;
 for(auto uid:victims){if(!(p=ResolveNativeAttributePlant41(key)))return;auto*z=key.board->mZombies.DataArrayTryToGet(uid);float x=0,y=0,zx=0,zy=0;
  if(!z||z->mDead||z->mMindControlled||z->mRow!=p->mRow||!GetNativeSourceZombieData(z)||!ShooterGroup41Land(GetNativeFusionZombieStatus(z))||!GetNativeSourcePlantNodePoint(p,"",x,y)||!GetNativeSourceZombie269NodePoint(z,"",zx,zy)||zx<=x)continue;
  const int col=(std::clamp)(key.board->PixelToGridXKeepOnBoard(int(zx),int(zy)),0,key.board->GetColumnCount()-1);int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return;
  const float strength=(std::clamp)(1.f-float(col-p->mPlantCol)/range,0.f,1.f);
  const double damage=(strength*8.f)*float(raw)+float(raw)+float((int64_t(light)*raw)/2);if(damage>(std::numeric_limits<int>::max)())return;
  (void)ApplyNativeSourceTypedDamage41(z,1,int(damage),1358,false);
 }
 if((p=ResolveNativeAttributePlant41(key))){LawnNet::NetPlaySourceSound284(key.app,80,.5f,1.f);float x=0,y=0;if(GetNativeSourcePlantNodePoint(p,"FumeShroom_head/Shoot",x,y))ApplyNativeSourceLaserModifiers41(p,p->mRow,x,y,20);}
}
uint8_t ShooterGroup41NearHeads(Plant*p)
{
 // Actual pumpkin1200 bypass occurs before the overlap query.
 if(auto*cover=p->mBoard->GetPumpkinAt(p->mPlantCol,p->mRow))if(const auto*d=GetNativePlantData(cover);d&&d->kind==1200)return 0;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return 0;y-=float(.5*GetNativeFusionPixelsY(p->mBoard));uint8_t count=0;Zombie*z=nullptr;
 const std::array<MiasmaPoint41,4> box={{{x-1.25f*float(kFusionBasePixelsX),y-1.25f*float(GetNativeFusionPixelsY(p->mBoard))},{x+1.25f*float(kFusionBasePixelsX),y-1.25f*float(GetNativeFusionPixelsY(p->mBoard))},{x+1.25f*float(kFusionBasePixelsX),y+1.25f*float(GetNativeFusionPixelsY(p->mBoard))},{x-1.25f*float(kFusionBasePixelsX),y+1.25f*float(GetNativeFusionPixelsY(p->mBoard))}}};
 while(p->mBoard->IterateZombies(z)){const auto*d=GetNativeSourceZombieData(z);const int status=GetNativeFusionZombieStatus(z);
  if(!d||z->mDead||z->mMindControlled||d->beforeDying||d->health<=0||status==1||(status>=22&&status<=24)||status==44)continue;
  std::array<MiasmaPoint41,8> polygon{};uint8_t n=0;bool on=false;if(QueryNativeMiasmaRootCollider41(z,polygon,n,on)&&on&&SourceMine41PolygonsTouch(box,{polygon.data(),n})&&++count==3)break;
 }return count;
}
void ShooterGroup41Three(Plant*p,bool extra=false)
{
 const auto kind=GetNativePlantData(p)->kind;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,ShooterGroup41Muzzle(kind),x,y))return;
 const auto emit=[&](uint16_t payload,int row){(void)ShooterGroup41Emit(p,payload,row,x+.1f*float(kFusionBasePixelsX),y,row==p->mRow?0:2);};
 if(kind==1497){auto&s=GetNativePlantData(p)->sourceShooterGroup41;if(s.scaredHeads>=3||s.burst)return;s.selfSpeed=(std::min)(1.5f,s.selfSpeed+.05f);emit(0,p->mRow);if(s.scaredHeads<1)emit(0,(std::min)(p->mRow+1,GetNativeFusionRowCount(p->mBoard)-1));if(s.scaredHeads<2)emit(0,(std::max)(0,p->mRow-1));ShooterGroup41Sound(p);return;}
 if(kind==1485){
  std::vector<std::pair<int,float>> rows;std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return;
  for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);float zx=0,zy=0;if(!z||!ShooterGroup41Target(p,z)||!GetNativeSourceZombie269NodePoint(z,"",zx,zy))continue;
   auto it=std::find_if(rows.begin(),rows.end(),[&](const auto&r){return r.first==z->mRow;});if(it!=rows.end()){if(zx>=0)continue;it->second=zx;}else rows.push_back({z->mRow,zx});}
  std::stable_sort(rows.begin(),rows.end(),[](const auto&a,const auto&b){return a.second<b.second;});if(rows.size()>3)rows.resize(3);
  for(int row:{p->mRow,p->mRow-1,p->mRow+1})if(rows.size()<3&&row>=0&&row<GetNativeFusionRowCount(p->mBoard)&&std::none_of(rows.begin(),rows.end(),[&](const auto&r){return r.first==row;}))rows.push_back({row,0});
  for(const auto&row:rows)emit(NativeRemaining269SnowGatlingPayload(p),row.first);ShooterGroup41Sound(p);return;
 }
 emit(178,p->mRow);if(extra)return;ShooterGroup41Sound(p);
 if(p->mRow+1<GetNativeFusionRowCount(p->mBoard))emit(178,p->mRow+1);if(p->mRow>0)emit(178,p->mRow-1);
 if(p->mRow==0||p->mRow+1==GetNativeFusionRowCount(p->mBoard))GetNativePlantData(p)->sourceShooterGroup41.edgeWait=.2f;
}
void ShooterGroup41Shot(Plant*p,bool parentAnimShoot=true,Projectile** returned=nullptr)
{
 if(returned)*returned=nullptr;
 if(!Live(p)||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||(parentAnimShoot&&!ShooterGroup41Active(p)))return;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;
 if(parentAnimShoot){
  auto&parent=GetNativePlantData(p)->sourceShooterGroup41.parent;auto next=parent;SourceShooterParent41Plan plan;
  if(!TrySourceShooterParent41(next,false,false,false,true,plan)||(plan.event5&&!NativeSourcePlantShootEvent5Bindings41(p->mBoard)))return;parent=next;
  if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return;p=ResolveNativeAttributePlant41(key);if(!p)return;
 }
 const uint16_t kind=key.kind;
 if(kind==1298){GetNativePlantData(p)->sourceShooterGroup41.fuming=true;ShooterGroup41Damage(p,1);if((p=ResolveNativeAttributePlant41(key)))LawnNet::NetPlaySourceSound284(p->mApp,58,.5f,1.f);return;}
 if(kind==1472){GetNativePlantData(p)->sourceShooterGroup41.delayedFumes.push_back(.2f);LawnNet::NetPlaySourceSound284(p->mApp,58,.5f,1.f);return;}
 if(kind==1358){ShooterGroup41Lantern(p);return;}
 if(kind==1330||kind==1485||kind==1497){ShooterGroup41Three(p);return;}
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,ShooterGroup41Muzzle(kind),x,y))return;
 if(kind==1300){for(int degrees=0;degrees<360;degrees+=45)ShooterGroup41Emit(p,9,p->mRow,x,y,5,float(degrees)*float(pi)/180);LawnNet::NetPlaySourceSound284(p->mApp,57,.5f,1.f);return;}
 auto*d=GetNativePlantData(p);const uint16_t payload=++d->sourceAttributeCount41==12?168:11;if(payload==168)d->sourceAttributeCount41=0;
 auto*bullet=ShooterGroup41Emit(p,payload,p->mRow,x,y);if(returned)*returned=bullet;ShooterGroup41Sound(p);
}
void InitializeShooterGroup41(Plant*p)
{
 auto*d=GetNativePlantData(p);auto&s=d->sourceShooterGroup41;s={};s.ready=true;s.shootSpeed=1;TryInitializeSourceShooterParent41(s.parent);
 d->animationSpeed=RandRangeFloat(.9f,1.1f);const auto*def=FusionFindPlant(d->kind);s.countdown=(def?def->attackIntervalSeconds:1.5f)*RandRangeFloat(.2f,.8f);
 d->sourceAttributeCount41=0;d->batchMode=d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->shootSeconds=-1;d->idleSeconds=0;
 p->mLaunchCounter=p->mStateCountdown=p->mShootingCounter=p->mDoSpecialCountdown=0;p->mState=STATE_READY;
}
void ShooterGroup41PeaAura(Plant*p)
{
 if(p->mBoard->mMainCounter&1)return;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return;Projectile*q=nullptr;
 while(p->mBoard->IterateProjectiles(q)){auto*d=GetNativeProjectileData(q);if(q->mDead||!d||!d->sourceRevision41||d->kind!=0||d->sourceMovingWay41!=0||q->mRow!=p->mRow||q->mPosX+20<=x||d->damage==(std::numeric_limits<int>::max)()||d->sourcePeaFumeBoosts41==uint32_t((std::numeric_limits<int>::max)()))continue;
  if(!d->sourcePeaFumeBoosts41)d->sourcePeaFumeBaseDamage41=d->damage;++d->sourcePeaFumeBoosts41;++d->damage;d->sourceNormalSpeed41+=.2f;
  const double vx=q->mVelX/(kFusionBasePixelsX*.01),vy=q->mVelY/(GetNativeFusionPixelsY(q->mBoard)*.01)*(d->sourceMovingWay41==16?2.5:1);
  const double speed=std::hypot(vx,vy),ratio=speed>0?(speed+.2)/speed:1;
  q->mVelX=float(q->mVelX*ratio);q->mVelY=float(q->mVelY*ratio);
 }
}
bool UpdateShooterGroup41(Plant*p)
{
 if(!ShooterGroup41(p))return false;if(!ShooterGroup41Active(p))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);if(!d->sourceShooterGroup41.ready)return true;
 d->idleSeconds+=.01f;auto&s=d->sourceShooterGroup41;
 if(key.kind==1497){const auto nearbyHeads=ShooterGroup41NearHeads(p);if(nearbyHeads==3&&s.scaredHeads<3){s.selfSpeed=0;s.shooting=false;s.seconds=0;if(!s.burst){float x=0,y=0,rx=0,ry=0;if(GetNativeSourcePlantNodePoint(p,"Mid/Shoot",x,y)&&GetNativeSourcePlantNodePoint(p,"",rx,ry)){s.burst=20;s.burstWait=0;s.burstX=(x-rx)/float(kFusionBasePixelsX);s.burstY=(y-ry)/float(GetNativeFusionPixelsY(key.board));}}}s.scaredHeads=nearbyHeads;
  if(s.burst){s.burstWait-=.01f;if(s.burstWait<=0){float x=0,y=0;if(GetNativeSourcePlantNodePoint(p,"",x,y)){x+=s.burstX*float(kFusionBasePixelsX)+.1f*float(kFusionBasePixelsX);y+=s.burstY*float(GetNativeFusionPixelsY(key.board));for(int row:{p->mRow,(std::max)(0,p->mRow-1),(std::min)(GetNativeFusionRowCount(key.board)-1,p->mRow+1)})ShooterGroup41Emit(p,0,row,x,y,row==p->mRow?0:2);ShooterGroup41Sound(p);}--s.burst;s.burstWait+=.04f;}}
 }
 if(s.edgeWait>=0){s.edgeWait-=.01f;if(s.edgeWait<=0){s.edgeWait=-1;ShooterGroup41Three(p,true);if(!(p=ResolveNativeAttributePlant41(key)))return true;}}
 if(key.kind==1472){auto jobs=std::move(GetNativePlantData(p)->sourceShooterGroup41.delayedFumes);GetNativePlantData(p)->sourceShooterGroup41.delayedFumes.clear();for(float wait:jobs){wait-=.01f;if(wait<=0){ShooterGroup41Damage(p,3);if(!(p=ResolveNativeAttributePlant41(key)))return true;}else GetNativePlantData(p)->sourceShooterGroup41.delayedFumes.push_back(wait);}}
 d=GetNativePlantData(p);auto&state=d->sourceShooterGroup41;
 bool direct=false;auto parent=state.parent;if(!TryBeginSourceShooterFixed41(parent,.01f,true,direct))return true;state.parent=parent;
 if(direct){ShooterGroup41Shot(p);if(!(p=ResolveNativeAttributePlant41(key)))return true;}
 d=GetNativePlantData(p);TryFinishSourceShooterFixed41(d->sourceShooterGroup41.parent,.01f,true);
 if(d->sourceShooterGroup41.fuming)ShooterGroup41PeaAura(p);
 auto&now=d->sourceShooterGroup41;const auto*def=FusionFindPlant(key.kind);const float interval=def?def->attackIntervalSeconds:1.5f;
 now.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 if(now.countdown<0&&(key.kind!=1497||!now.shooting&&now.scaredHeads<3&&!now.burst&&ShooterGroup41HasTarget(p))){
  now.countdown=interval*RandRangeFloat(.95f,1.05f);
  if(ShooterGroup41HasTarget(p)){if(now.shooting)now.queued=true;else{now.shooting=true;now.seconds=0;}}
  if(key.kind==1497)now.shootSpeed=(std::max)(1.f,.5f/(std::max)(.01f,now.countdown/(std::max)(.01f,GetNativeSourceAttackSpeedFactor41(p))-.08f));
 }
 if(!now.shooting)return true;const float old=now.seconds;const float rate=key.kind==1300?1:((key.kind==1330||key.kind==1485)?1.1f*d->animationSpeed:key.kind==1497?now.shootSpeed:d->animationSpeed);now.seconds+=.01f*rate;const float after=now.seconds;
 constexpr float helmet[]={.33333334f,.5f,.6666667f,.8333333f};constexpr float gloom[]={.25f,.33333334f,.41666666f,.5f};
 if(key.kind==1306){for(float marker:helmet)if(old<marker&&after>=marker){ShooterGroup41Shot(p);if(!(p=ResolveNativeAttributePlant41(key)))return true;}}
 else if(key.kind==1300){for(size_t i=0;i<4;++i)if(old<gloom[i]&&after>=gloom[i]){if(i==1){ShooterGroup41Damage(p,2);if(!(p=ResolveNativeAttributePlant41(key)))return true;}ShooterGroup41Shot(p);if(!(p=ResolveNativeAttributePlant41(key)))return true;if(i!=1){ShooterGroup41Damage(p,2);if(!(p=ResolveNativeAttributePlant41(key)))return true;}}}
 else {const float marker=key.kind==1298||key.kind==1472?.35f:key.kind==1358?.25f:key.kind==1497?.3f:.5f;if(old<marker&&after>=marker){ShooterGroup41Shot(p);if(!(p=ResolveNativeAttributePlant41(key)))return true;}}
 d=GetNativePlantData(p);if(key.kind==1298&&after>=1.3166667f)d->sourceShooterGroup41.fuming=false;
 const float duration=key.kind==1298?1.4833333f:key.kind==1300?.6666667f:key.kind==1306||key.kind==1330||key.kind==1485?1.f:key.kind==1472?1.0166667f:.5f;
 if(after>=duration){auto&current=d->sourceShooterGroup41;current.shooting=current.queued;current.queued=false;current.seconds=0;current.fuming=false;}return true;
}
bool ShooterGroup41Projectile(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&SourceShooterGroup41Origin(d->sourceFromType41,d->kind);}
bool ShooterGroup41ProjectileTarget(const Projectile*p,Zombie*z)
{const auto*d=GetNativeProjectileData(p);const auto*s=GetNativeSourceZombieData(z);return d&&s&&!z->mDead&&z->mBoard==p->mBoard&&!z->mMindControlled&&s->collisionLayer41==MiasmaSourceLayer41::Zombie&&(d->sourceMovingWay41==5||z->mRow==p->mRow)&&GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z));}
bool MoveShooterGroup41Projectile(Projectile*p)
{
 if(!ShooterGroup41Projectile(p))return false;if(!Host(p)||p->mDead)return true;const auto*d=GetNativeProjectileData(p);
 float age=0;bool expired=false;if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(d->sourceMovingWay41,age,expired)||expired){Retire(p);return true;}
 if(d->sourceMovingWay41==2){const float py=float(GetNativeFusionPixelsY(p->mBoard)),land=p->mBoard->StageHasRoof()?GetNativeFusionRoofRowY350(p->mBoard,p->mPosX+20,p->mRow):float(p->mBoard->GridToPixelY(0,p->mRow));float dy=0;
  const float speed=d->sourceNormalSpeed41;if(!TryGetFusionSource41ThreeStep(land+50-py,p->mPosY+p->mPosZ+20,speed,dy)){Retire(p);return true;}p->mVelX=speed*float(kFusionBasePixelsX)*.01f;p->mVelY=dy;p->mShadowY=p->mPosY+p->mPosZ+20+.7f*py;}
 p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mShadowY+=p->mVelY;return true;
}
bool ShooterGroup41Impact(Projectile*p,Zombie*z)
{
 if(!ShooterGroup41Projectile(p))return false;if(!Host(p)||p->mDead)return true;if(z&&!ShooterGroup41ProjectileTarget(p,z))return true;
 SourcePuffShooter41Call call(p,z);const auto shot=*GetNativeProjectileData(p);
 if(z){
  if(shot.kind==178){auto*data=GetNativeSourceZombieData(z);if(data->sourceTimeBomb41.present){if(!ChargeNativeSourceTimeBomb41(z,call.raw))return true;if((z=call.Z()))(void)ApplyNativeSourceProjectileDamage41(p,z,0,call.raw,call.report,false);}else if(!SetNativeSourceTimeBomb41(z,call.raw,call.report))return true;}
  else if(shot.fireState){(void)ApplyNativeSourceFireZombieDamage41(p,z,true);}
  else if(shot.kind==15||shot.kind==97){int raw=call.raw;FusionColdDamageContext cold;FusionSource41ArmorFacts armor;if(!QueryNativeSource41ArmorFacts(z,armor)||!PrepareNativeColdHit(p,z,raw,cold))return true;const bool shield=armor.secondPresent;(void)ApplyNativeSourceProjectileDamage41(p,z,0,raw,call.report,false);if((z=call.Z()))NativeColdDamageAfterShield(z,cold,!shield);}
  else {int raw=call.raw;if(shot.kind==168){const int kind=GetNativeFusionZombieKind(z);if(kind==9||kind==66||kind==91||kind==109)ApplyNativeColdFreeze(z,200);}
   if(!(z=call.Z())||!(p=call.P()))return true;if(shot.kind==11&&!TryGetFusionIronDamage(raw,z->mShieldHealth,raw))return true;(void)ApplyNativeSourceProjectileDamage41(p,z,0,raw,call.report,false);if(shot.kind==11&&(z=call.Z()))ApplyNativeSourceCaltropKnockBack41(z,.2f);}
 }
 if(!call.Same())return true;const auto effect=shot.kind==9?PARTICLE_PUFF_SPLAT:shot.kind==15||shot.kind==97?PARTICLE_SNOWPEA_SPLAT:PARTICLE_PEA_SPLAT;
 call.app->AddTodParticle(call.x,call.y,call.order,effect);LawnNet::NetBroadcastParticle(call.app,call.x,call.y,call.order,effect);
 if((z=call.Z(true))){FusionSource41ArmorFacts armor;FusionSource41ImpactSoundPlan sound;if(QueryNativeSource41ArmorFacts(z,armor)&&TryPlanGarlic177ImpactSound41(GetNativeFusionZombieKind(z),armor,sound))for(uint8_t i=0;i<sound.groups;++i)LawnNet::NetPlaySourceSound284(call.app,uint16_t(sound.first[i]+RandRangeInt(0,sound.count[i]-1)),.5f,1.f);}else LawnNet::NetPlaySourceSound284(call.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 if(auto*q=call.P())Retire(q);return true;
}
bool ShooterGroup41Collision(Projectile*p)
{
 if(!ShooterGroup41Projectile(p))return false;if(!Host(p)||p->mDead)return true;FusionAnimationBoxCollider303 collider;if(!GetNativeSourceProjectileBox41(p,collider)||!collider.enabled||!collider.nodeActive)return true;
 std::array<MiasmaPoint41,4> box{};for(unsigned i=0;i<4;++i)box[i]={p->mPosX+20+collider.corners[i][0]*float(kFusionBasePixelsX),p->mPosY+p->mPosZ+20-collider.corners[i][1]*float(GetNativeFusionPixelsY(p->mBoard))};
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return true;for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!ShooterGroup41ProjectileTarget(p,z))continue;std::array<MiasmaPoint41,8> polygon{};uint8_t n=0;bool active=false;
  if(QueryNativeMiasmaRootCollider41(z,polygon,n,active)&&active&&SourceMine41PolygonsTouch(box,{polygon.data(),n})){ShooterGroup41Impact(p,z);break;}}
 return true;
}
}
