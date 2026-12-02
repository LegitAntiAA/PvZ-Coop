// Source Tower_threeMine: two genuine Animator layers and its independent SuperUpdate.
void TowerThree368Knock41(const NativePoisonRecipient41&victim)
{(void)ApplyNativeSourceKnockBackAllocated41(victim,1.f);}
bool TowerThree368Explode41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;float x=0,y=0;
 if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 const uint32_t bits=uint32_t(GetNativePlantData(p)->sourceAttack41.damage)*270u;
 const int raw=bits&0x80000000u?int(int64_t(bits)-0x100000000LL):int(bits);
 if(!CanApplyNativeSourcePotatoArea41(key.board,x,y,p->mRow,raw,368))return false;
 LawnNet::NetPlaySourceSound284(key.app,47,.5f,1.f);
 // Actual ParticleManager8 and camera shake are presentation tails, with no alias.
 (void)ApplyNativeSourcePotatoArea41(key.board,x,y,p->mRow,raw,368,nullptr,1.f,TowerThree368Knock41);
 if(!(p=Tower41Allocated(key)))return true;auto*d=GetNativePlantData(p);
 d->batchMode=30;d->sourceTowerMineInvincible41=false;d->batchRageTicks|=2;
 return TowerFiveAssign41(p,15.f);
}
bool TowerThree368AnimShoot41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 const int rows=GetNativeFusionRowCount(key.board),row=p->mRow;
 constexpr int sideOrder[]={-1,1,0};
 for(int side:sideOrder){
  if(!(p=Tower41Allocated(key)))return true;float x=0,y=0;int raw=0;const auto*d=GetNativePlantData(p);
  if(!GetNativeSourcePlantNodePoint(p,"headwhite/headred",x,y)||!Tower41Damage(p,raw))return false;
  const bool right=d->sourceTower41.towards==1;const int targetRow=row+side;
  const bool scatter=side&&targetRow>=0&&targetRow<rows;
  if(side&&!scatter)x+=.5f*float(kFusionBasePixelsX);
  if(!EmitPotatoPea7_41(p,raw,x,y,0,scatter?2:right?0:6,true,scatter?targetRow:row,scatter&&!right?-6.f:6.f))return false;
 }
 if(Tower41Allocated(key))LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return true;
}
Zombie* TowerThree368DetectFirst41(Plant*p)
{
 float x=0,y=0,shadowX=0,shadowY=0;if(!GetNativeSourcePlantNodePoint(p,"headwhite/headred",x,y)||!GetNativeSourcePlantNodePoint(p,"Shadow",shadowX,shadowY))return nullptr;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;
 Zombie*selected=nullptr;float closest=std::numeric_limits<float>::infinity();
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);
  if(!z||!zd||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie||!Tower41CheckZombie(p,z))continue;
  std::array<MiasmaPoint41,8> shape;uint8_t count=0;bool enabled=false;
  if(!QueryNativeSourceRawRootCollider41(z,shape,count,enabled)||!enabled||count<3)continue;
  for(unsigned i=0;i<count;++i){shape[i].x=(shape[i].x-x)/float(kFusionBasePixelsX);shape[i].y=-(shape[i].y-y)/float(GetNativeFusionPixelsY(p->mBoard));}
  // DetectFirstZombie's actual ray direction is Vector2.right, including a
  // left-facing plant. The virtual CheckZombie still uses actual towards.
  double hit=0;if(!TrySourceInfiniteRayPolygon41(1,0,{shape.data(),count},hit)||!std::isfinite(hit))continue;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))continue;
  const float distance=std::abs(zx-shadowX);if(distance<closest){closest=distance;selected=z;}
 }return selected;
}
bool TowerThree368Fixed41(Plant*p)
{
 if(p->mBoard->mMainCounter&1)return true;auto*d=GetNativePlantData(p);if(d->batchMode!=31)return true;
 // Fixed writes Plant.attackInterval340 from DetectFirstZombie; TowerPlant's
 // own ShootUpdate reads its separate immutable644 interval. There is no
 // gameplay reader of340 in this ancestry's controller, so no duplicate clock.
 (void)TowerThree368DetectFirst41(p);
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 if(d->sourceTowerThreeTimer41>0){
  const float oscillation=std::sin((d->sourceTowerThreeTimer41*float(pi))*2.f)*45.f;
  const float angle=oscillation+(d->sourceTower41.towards==0?180.f:0.f);
  for(unsigned i=0;i<3;++i){if(!(p=Tower41Allocated(key)))return true;float x=0,y=0;d=GetNativePlantData(p);
   if(!GetNativeSourcePlantNodePoint(p,"headwhite/headred",x,y))return false;
   if(!EmitPotatoPea7_41(p,d->sourceAttack41.damage,x,y,i==1?angle:i==2?-angle:0,i?5:d->sourceTower41.towards==1?0:6,true))return false;}
  if(!Tower41Allocated(key))return true;LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 }
 p=ResolveNativeAttributePlant41(key);if(!p)return true;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);
  if(z&&zd&&zd->collisionLayer41==MiasmaSourceLayer41::Zombie&&z->mRow==p->mRow&&!z->mMindControlled&&
     ShooterGroup41Land(GetNativeFusionZombieStatus(z))&&TowerNut41Contact(p,z))return TowerThree368Explode41(p);}
 return true;
}
void TowerThree368SuperUpdate41(Plant*p)
{
 auto*d=GetNativePlantData(p);if(d->batchMode!=31||d->sourceTower41.upgradeType!=3)return;
 if(d->sourceTowerThreeTimer41<=0){d->sourceTowerThreeCooldown41-=.01f;
  if(d->sourceTowerThreeCooldown41<0){d->sourceTowerThreeCooldown41=60.f;d->sourceTowerThreeTimer41=5.f;}}
 else {d->sourceTowerThreeTimer41-=.01f;if(d->sourceTowerThreeTimer41<=0)d->sourceTowerThreeTimer41=0;}
}
