// Source CabbageBlover.SearchZombie and the three Shoot1 overrides share one
// native projectile allocator, typed impact path and host-owned attack clock.
bool SourceWindLobber41(const Plant* p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceWindLobber41Kind(d->kind);}
Zombie* SourceWindLobber41Acquire(Plant* p)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return nullptr;
 const double pixelsY=GetNativeFusionPixelsY(p->mBoard);y-=float(pixelsY);
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;
 for(auto uid:order){
  auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||!d||z->mDead||z->mMindControlled||z->mRow!=p->mRow||
     d->collisionLayer41!=MiasmaSourceLayer41::Zombie||!GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z)))continue;
  std::array<MiasmaPoint41,8> poly{};uint8_t count=0;bool enabled=false,touch=false;
  if(!QueryNativeMiasmaRootCollider41(z,poly,count,enabled)||!enabled||count<3)continue;
  for(unsigned i=0;i<count;++i){poly[i].x=float((poly[i].x-x)/kFusionBasePixelsX);poly[i].y=float((poly[i].y-y)/pixelsY);}
  if(TryMiasmaCirclePolygon41(0,0,2,{poly.data(),count},touch)&&touch)return z;
 }
 return nullptr;
}
bool SourceWindLobber41Shot(Plant* p)
{
 if(!SourceWindLobber41(p))return false;
 if(!Live(p)||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 const uint16_t kind=GetNativePlantData(p)->kind;int raw=0;float x=0,y=0,rootX=0,rootY=0;
 if(!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,FindSourceWindLobber41Timing(kind)->muzzleNodePath,x,y)||
    !GetNativeSourcePlantNodePoint(p,"",rootX,rootY))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 const float py=float(GetNativeFusionPixelsY(p->mBoard));
 // Source Way8 writes xSpeed=-2/0/2, ySpeed=4 and gravity=-15.
 // CornBlover rolls its own payload independently for each projectile.
 for(int horizontal=-2;horizontal<=2;horizontal+=2){
  p=ResolveNativeAttributePlant41(key);if(!p)return true;
  const uint16_t payload=kind==1359?52:kind==1361?59:RandRangeInt(0,3)==0?55:54;
  const int damage=payload==55?raw+20:raw;
  FusionLobberLaunch launch;launch.spawn={x,y-.3f*py};
  launch.velocityX=float(horizontal)*float(kFusionBasePixelsX)*.01f;
  launch.velocityY=-4.f*py*.01f;launch.accelerationY=15.f*py*.0001f;
  // The unparented projectile retains captured damage/report after its plant
  // disappears. Its existing native lobber DTO carries all three velocities.
  (void)EmitNativeSource41CapturedLobberChild(p->mBoard,p->mRow,rootY,launch,payload,damage,kind,p);
 }
 return true;
}
