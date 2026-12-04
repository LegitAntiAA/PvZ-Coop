namespace {
bool SnowPlantShadow22841(Plant*p,float&x,float&y)
{
 if(GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return true;
 NativePlant41Key key;NativePlant41Facts facts;if(!TryBindNativePlant41(p,key)||!TryReadNativePlant41(key,facts)||!facts.rootBoardPointAvailable||!p->GetShadowCenter(x,y))return false;
 x+=p->mShakeOffsetX;y+=p->mShakeOffsetY;return true;
}
bool SnowEligible22841(Zombie*z,Plant*p)
{
 if(!p||SnowPickaxeStar22841(GetNativePlantData(p)->kind))return false;uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags)||(tags&(1u<<0)))return false;
 float px=0,py=0,zx=0,zy=0;if(!SnowPlantShadow22841(p,px,py)||!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return false;return px<zx;
}
Plant* SnowSearch22841(Zombie*z)
{
 for(int col=z->mBoard->GetColumnCount()-1;col>=0;--col){std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(z->mBoard,col,z->mRow,cell))return nullptr;
  for(const auto&key:cell)if(auto*p=FleetPlant41(key);p&&SnowEligible22841(z,p))return p;}
 return nullptr;
}
bool SnowShoot1_22841(Zombie*z)
{
 const auto*s=GetNativeExtendedZombie313(z);if(!s)return false;if(s->sourceStatus==1)return true;SmallDirect41Lifetime owner(z);
 if(!LawnNet::NetPlaySourceSound284(owner.app,68,.5f,1.f))return false;auto*target=SnowSearch22841(z);if(!target)return true;
 const auto targetRef=SwordPlantRef24441(target);float tx=0,ty=0;if(!SnowPlantShadow22841(target,tx,ty))return false;ty-=.75f*float(GetNativeFusionPixelsY(owner.b));
 if(owner.b->mProjectiles.mSize+std::size(UltimateSnowShoots22841)>owner.b->mProjectiles.mMaxSize)return false;
 for(const char*muzzle:UltimateSnowShoots22841){z=owner.Get();if(!z)return true;target=SwordPlant24441(owner.b,targetRef);if(!target)return true;
  float x=0,y=0,gx=0,gy=0,bx=0,by=0;if(!NativeSourcePoint313(z,muzzle,x,y)||!NativeSourceGroundAnchor313(z,gx,gy)||!NativeSourcePointToBoard313(owner.b,target->mRow,gy,x,y,bx,by))return false;
  if(!CreateNativeIceSword14341(owner.b,target->mRow,bx,by,tx,ty,GetNativeSourceZombieBiteDamage(z,1000),!z->mMindControlled))return false;
 }
 return true;
}
bool SnowShoot2_22841(Zombie*z)
{
 if(GetNativeFusionZombieStatus(z)==1)return true;SmallDirect41Lifetime owner(z);const auto&h=GetNativeExtendedZombie313Hooks();
 if(!LawnNet::NetPlaySourceSound284(owner.app,133,.5f,h.randomFloat(owner.b,1.3f,1.8f)))return false;
 std::vector<NativePlant41Key>plants;if(!CaptureNativeSourcePlantListOrder41(owner.b,plants))return false;bool hit=false;
 for(const auto&key:plants){z=owner.Get();if(!z)return true;auto*p=FleetPlant41(key);if(!p)continue;
  uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags))return false;if(tags&(1u<<0))continue;
  float x=0,y=0,zx=0,zy=0;if(!SnowPlantShadow22841(p,x,y)||!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return false;if(x>=zx)continue;
  if(!(tags&(1u<<4))&&owner.b->GetPumpkinAt(p->mPlantCol,p->mRow))continue;
  const auto ref=SwordPlantRef24441(p);ApplyNativeSourcePlantDamage(p,GetNativeSourceZombieBiteDamage(z,1000),14);if(!owner.Same())return true;
  if((p=SwordPlant24441(owner.b,ref)))DisableNativePlant363(p,500);hit=true;
 }
 return !hit||LawnNet::NetPlaySourceSound284(owner.app,uint16_t(h.randomInt(owner.b,0,3)),.5f,1.f);
}
bool SnowGetSword22841(Zombie*z)
{
 if(GetNativeFusionZombieStatus(z)==1)return true;SmallDirect41Lifetime owner(z);const auto&h=GetNativeExtendedZombie313Hooks();
 if(!LawnNet::NetPlaySourceSound284(owner.app,133,.5f,h.randomFloat(owner.b,1.3f,1.8f)))return false;
 const int rows=GetNativeFusionRowCount(owner.b);if(owner.b->mProjectiles.mSize+rows>owner.b->mProjectiles.mMaxSize)return false;
 float x=0,y=0,gx=0,gy=0;if(!NativeSourcePoint313(z,"axis",x,y)||!NativeSourceGroundAnchor313(z,gx,gy))return false;
 for(int row=0;row<rows;++row){const float sx=x+h.randomFloat(owner.b,3,5),sy=h.randomFloat(owner.b,5,7);float bx=0,by=0;
  const float ground=gy+float(owner.b->GridToPixelY(0,row)-owner.b->GridToPixelY(0,z->mRow));
  if(!NativeSourcePointToBoard313(owner.b,row,ground,sx,sy,bx,by))return false;
  FusionSourceObstacle313Spawn shot;shot.kind=FusionSourceObstacle313Kind::BigSnowBall228;shot.row=row;shot.centerX=bx;shot.centerY=by;shot.groundY=ground;
  shot.renderOrder=Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0);
  shot.bigSnowBallDamage22841=GetNativeSourceZombieBiteDamage(z,1000);shot.bigSnowBallVelocityX22841=float(h.randomInt(owner.b,-7,-5)+row)*3.f;shot.bigSnowBallVelocityY22841=-15;
  if(!SpawnNativeSourceObstacle313(owner.b,shot))return false;if(!owner.Same())return true;
 }
 return true;
}
bool SnowVolley22841(Zombie*z)
{
 SmallDirect41Lifetime owner(z);const auto&h=GetNativeExtendedZombie313Hooks();const int rows=GetNativeFusionRowCount(owner.b),cols=owner.b->GetColumnCount();
 if(owner.b->mProjectiles.mSize+5>owner.b->mProjectiles.mMaxSize||!CanCreateNativeSourceSnowBall41(owner.b,0,50,8,true))return false;
 const float sourceX=float(cols)*1.35f-4.8f;
 for(int i=0;i<5;++i){const int row=h.randomInt(owner.b,0,rows);float land=0;if(!NativeSourceRowLandY313(owner.b,sourceX,row,land))return false;
  const float y=land+1+h.randomFloat(owner.b,0,1),x=sourceX+h.randomFloat(owner.b,0,1);float gx=0,gy=0,bx=0,by=0;
  if(!NativeSourceGroundAnchor313(z,gx,gy))return false;gy+=float(owner.b->GridToPixelY(0,row)-owner.b->GridToPixelY(0,z->mRow));
  if(!NativeSourcePointToBoard313(owner.b,row,gy,x,y,bx,by))return false;
  auto*p=CreateNativeSourceSnowBall41(owner.b,row,bx,by,50,8,true);if(!p)return false;
  const int column=h.randomInt(owner.b,0,cols);const float targetX=float(column)*1.35f-4.8f;float targetY=0,tx=0,ty=0;
  if(!NativeSourceRowLandY313(owner.b,targetX,row,targetY)||!NativeSourcePointToBoard313(owner.b,row,gy,targetX,targetY,tx,ty)||!ConfigureNativeSourceThrowToPoint22841(p,tx,ty,h.randomFloat(owner.b,1,2)))return false;
  if(!owner.Same())return true;z=owner.Get();if(!z)return true;
 }
 return true;
}
bool UpdateSnow22841(Zombie*z,NativeExtendedZombie313State&s)
{
 auto*n=FleetState41(z);if(!n)return false;SmallDirect41Lifetime owner(z);
 if(!n->ultimateHorseStarted41){if(owner.b->mMainCounter<=s.bornFrame)return true;n->ultimateHorseStarted41=true;}
 auto volleys=std::move(n->snowVolleys22841);n->snowVolleys22841.clear();for(float seconds:volleys){seconds-=.01f;
  if(seconds>0)n->snowVolleys22841.push_back(seconds);else{if(!SnowVolley22841(z))return false;z=owner.Get();if(!z)return true;n=FleetState41(z);if(!n)return false;}}
 if(GetNativeSourceZombieData(z)->sourceSnowBoss22841){
  n->snowBossTimer22841-=.01f;
  if(n->snowBossTimer22841<0){
   // UltimateSnowZombie.MoveUpdate6FE2A0 calls actual virtual67 Garliced(false,false).
   if(!BeginNativeSourceGarliced41(z,false))return false;
   z=owner.Get();if(!z)return true;n=FleetState41(z);if(!n)return false;n->snowBossTimer22841=30;
  }
 }
 if(s.attributeCountdown>0){s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.01f);if(s.attributeCountdown==0&&s.sourceStatus!=1){
  n->snowAttribute22841=std::bit_cast<int32_t>(uint32_t(n->snowAttribute22841)+1u);
  if(n->snowAttribute22841==5&&!FleetTrigger41(z,FusionSourceGraph313Param::SnowShoot3_41))return false;
  const float hp=GetNativeSourceZombieData(z)->health;const int limit=hp<float(z->mBodyMaxHealth)/6.f?2:hp<float(z->mBodyMaxHealth)/2.f?10:20;
  if(n->snowAttribute22841>limit){n->snowAttribute22841=0;if(!FleetTrigger41(z,FusionSourceGraph313Param::Shoot2)||!LawnNet::NetPlaySourceSound284(owner.app,138,.5f,1.f))return false;}
  else if(SnowSearch22841(z)&&!FleetTrigger41(z,FusionSourceGraph313Param::Shoot))return false;
  s.attributeCountdown=3;
 }}
 return true;
}
bool SnowEvent22841(Zombie*z,FusionSourceGraph313Event event)
{
 switch(event){
 case FusionSourceGraph313Event::SnowShoot1_22841:return SnowShoot1_22841(z);
 case FusionSourceGraph313Event::SnowShoot2_22841:return SnowShoot2_22841(z);
 case FusionSourceGraph313Event::SnowGetSword22841:return SnowGetSword22841(z);
 case FusionSourceGraph313Event::SnowShoot3_22841:{if(GetNativeFusionZombieStatus(z)==1)return true;SmallDirect41Lifetime owner(z);if(!SnowVolley22841(z))return false;z=owner.Get();if(z){auto*n=FleetState41(z);if(!n)return false;n->snowVolleys22841.push_back(.3f);}return true;}
 default:return false;
 }
}
}

bool TryGetNativeSourceSnowBoss22841(const Zombie*z,bool&boss)
{
 const auto*d=GetNativeSourceZombieData(z);
 if(!z||!d||d->kind!=228||!FusionUsesSource41Zombie(228)||!NativeSourceDamage41WorldSupported(z->mBoard))return false;
 boss=d->sourceSnowBoss22841;return true;
}
bool NativeSourceSnowBossStand22841(const Zombie*z,bool&stand)
{
 bool boss=false;if(!TryGetNativeSourceSnowBoss22841(z,boss))return false;stand=false;if(!boss)return true;
 float x=0,y=0;if(!NativeSourcePoint313(z,"Shadow",x,y))return false;
 const float column=(x+5.6f)/1.35f;
 if(!std::isfinite(column)||double(column)<-2147483648.||double(column)>=2147483648.)return false;
 stand=int(column)<=9;return true;
}

bool InitializeNativeSourceSnowBoss22841(Zombie*z,int maximumHealth)
{
 bool oldBoss=false;
 if(!TryGetNativeSourceSnowBoss22841(z,oldBoss)||!z->mApp||z->mApp->NetIsClient()||z->mNetGhost||z->mDead||
    (maximumHealth!=60000&&maximumHealth!=90000))return false;
 auto*d=GetNativeSourceZombieData(z);const auto uid=z->mBoard->mZombies.DataArrayGetID(z);
 if(!uid||!d||d->instanceToken!=uid||z->mBoard->mZombies.DataArrayTryToGet(uid)!=z)return false;
 // Source writes these fields directly; no TakeDamage/health-change event.
 d->health=float(maximumHealth);z->mBodyHealth=maximumHealth;z->mBodyMaxHealth=maximumHealth;
 d->sourceSnowBoss22841=true;d->sourceBaseAttackDamage41=100;return true;
}
