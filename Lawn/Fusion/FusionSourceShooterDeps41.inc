namespace {
bool SourceRay41(std::span<const MiasmaPoint41> points,float x,float y,double limit,double& at)
{
 if(points.size()<3)return false;bool inside=false;double best=limit+1;
 for(size_t i=0,j=points.size()-1;i<points.size();j=i++){
  const auto a=points[j],b=points[i];if((a.y>y)!=(b.y>y)){const double hit=(b.x-a.x)*(y-a.y)/(b.y-a.y)+a.x;if(x<hit)inside=!inside;const double d=hit-x;if(d>=0&&d<=limit)best=(std::min)(best,d);}
 }if(inside){at=0;return true;}if(best>limit)return false;at=best;return true;
}
bool LaserNpcRay41(Zombie*z,float x,float y,float length,float& hitX)
{
 std::array<MiasmaPoint41,8> points{};uint8_t n=0;bool active=false;if(!QueryNativeSourceRawRootCollider41(z,points,n,active)||!active)return false;double distance=0;
 if(!SourceRay41({points.data(),n},x,y,length*float(kFusionBasePixelsX),distance))return false;hitX=x+float(distance);return true;
}
bool LaserLens41(Plant*p,float x,float y,float length,double& distance)
{
 std::array<float,6> m{};if(!NativeSourcePlantColliderEnabled(p)||!GetNativeSourcePlantNodeTransform(p,"",m))return false;
 // All three actual lens prefabs serialize these same two root boxes.
 constexpr double boxes[][4]={{.018927813,2.3659651,4.293424,4.6467404},{1.0031693,2.5236955,2.0725713,4.5584106}};
 bool found=false;distance=length*float(kFusionBasePixelsX)+1;
 for(const auto&b:boxes){std::array<MiasmaPoint41,4> v{};const double cx[]={b[0]-b[2]/2,b[0]+b[2]/2,b[0]+b[2]/2,b[0]-b[2]/2},cy[]={b[1]-b[3]/2,b[1]-b[3]/2,b[1]+b[3]/2,b[1]+b[3]/2};for(unsigned i=0;i<4;++i)v[i]={float(m[0]*cx[i]+m[2]*cy[i]+m[4]),float(m[1]*cx[i]+m[3]*cy[i]+m[5])};
  double at=0;if(SourceRay41(v,x,y,length*float(kFusionBasePixelsX),at)){distance=(std::min)(distance,at);found=true;}}
 return found;
}
}
bool ApplyNativeSourceLaserModifiers41(Plant*source,int row,float x,float y,float length)
{
 NativePlant41Key key;if(!TryBindNativePlant41(source,key)||!Host(source)||!std::isfinite(length)||length<=0)return false;
 uint32_t lensUid=0;int hitType=0;double nearest=length*float(kFusionBasePixelsX)+1;Plant*p=nullptr;
 while(key.board->IteratePlants(p)){const auto*d=GetNativePlantData(p);if(!d||p->mDead||p->mRow!=row)continue;
  const int type=d->kind==1338?1:d->kind==1341?2:d->kind==1379?3:0;if(!type)continue;double at=0;
  if(LaserLens41(p,x,y,length,at)&&at<nearest){nearest=at;lensUid=key.board->mPlants.DataArrayGetID(p);hitType=type;}}
 if(!hitType)return true;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 if(hitType==3){auto*lens=key.board->mPlants.DataArrayTryToGet(lensUid);NativePlant41Key lensKey;int raw=0;if(!lens||!TryBindNativePlant41(lens,lensKey)||!GetNativeSourceAttackDamage41(lens,raw))return false;
  for(const char*path:{"Shoot1","Shoot2"}){lens=ResolveNativeAttributePlant41(lensKey);float sx=0,sy=0;if(!lens||!GetNativeSourcePlantNodePoint(lens,path,sx,sy))return true;const int splitRow=lens->mRow;
   for(auto uid:order){if(!ResolveNativeAttributePlant41(key))return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);float at=0;
    if(z&&!z->mDead&&GetNativeSourceZombieData(z)&&!z->mMindControlled&&z->mRow==splitRow&&ShooterGroup41Land(GetNativeFusionZombieStatus(z))&&LaserNpcRay41(z,sx,sy,length,at))(void)ApplyNativeSourceTypedDamage41(z,1,raw,key.kind,false);}}
  if(ResolveNativeAttributePlant41(key))LawnNet::NetPlaySourceSound284(key.app,80,.5f,1.f);return true;
 }
 for(auto uid:order){if(!ResolveNativeAttributePlant41(key))return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);float at=0;
  if(!z||z->mDead||!GetNativeSourceZombieData(z)||z->mMindControlled||z->mRow!=row||!ShooterGroup41Land(GetNativeFusionZombieStatus(z))||!LaserNpcRay41(z,x,y,length,at))continue;
  if(hitType==1)(void)ApplyNativeColdSlowFor41(z,1000);
  else if(CanApplyNativeSourcePotatoArea41(key.board,at,y,row,10,key.kind))(void)ApplyNativeSourcePotatoArea41(key.board,at,y,row,10,key.kind);
 }
 if(hitType==2&&ResolveNativeAttributePlant41(key))LawnNet::NetPlaySourceSound284(key.app,70,.5f,1.f);return true;
}
bool SetNativeSourceTimeBomb41(Zombie*z,int raw,int report)
{
 auto*d=GetNativeSourceZombieData(z);if(!d||!Host(z)||z->mDead||raw<0||(report!=-1&&!FusionFindPlant(report)))return false;
 if(d->sourceTimeBomb41.present)return false;
 std::array<MiasmaPoint41,8> polygon{};uint8_t n=0;bool active=false;float x=0,y=0;
 if(!QueryNativeMiasmaRootCollider41(z,polygon,n,active)||!active||!n||!GetNativeSourceZombie269NodePoint(z,"",x,y))return false;
 float left=polygon[0].x,right=left,top=polygon[0].y,bottom=top;for(unsigned i=1;i<n;++i){left=(std::min)(left,polygon[i].x);right=(std::max)(right,polygon[i].x);top=(std::min)(top,polygon[i].y);bottom=(std::max)(bottom,polygon[i].y);}
 SourceTimeBomb41State state;state.present=true;state.damage=raw;state.report=report;state.offsetX=((left+right)*.5f-x)/float(kFusionBasePixelsX);state.offsetY=((top+bottom)*.5f-y)/float(GetNativeFusionPixelsY(z->mBoard));d->sourceTimeBomb41=state;return true;
}
bool ChargeNativeSourceTimeBomb41(Zombie*z,int raw)
{
 auto*d=GetNativeSourceZombieData(z);if(!d||!Host(z)||z->mDead||!d->sourceTimeBomb41.present||raw<0)return false;
 const int64_t next=int64_t(d->sourceTimeBomb41.damage)+raw/4;if(next>(std::numeric_limits<int>::max)())return false;d->sourceTimeBomb41.damage=int(next);return true;
}
bool UpdateNativeSourceTimeBomb41(Zombie*z)
{
 auto*d=GetNativeSourceZombieData(z);if(!d||!d->sourceTimeBomb41.present||!Host(z)||z->mDead)return false;
 if(GetNativeFusionZombieStatus(z)==1){d->sourceTimeBomb41={};return false;}
 d->sourceTimeBomb41.seconds+=.01f;if(d->sourceTimeBomb41.seconds<=6)return false;
 const auto captured=d->sourceTimeBomb41;d->sourceTimeBomb41={};auto*b=z->mBoard;auto*app=z->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const uint32_t self=b->mZombies.DataArrayGetID(z);
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return false;x+=captured.offsetX*float(kFusionBasePixelsX);y+=captured.offsetY*float(GetNativeFusionPixelsY(b));
 const int row=z->mRow;const bool air=GetNativeFusionZombieStatus(z)==10;std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(b,order))return false;
 for(auto uid:order){if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return true;auto*q=b->mZombies.DataArrayTryToGet(uid);const auto*qd=GetNativeSourceZombieData(q);
  if(!q||q->mDead||!qd||qd->collisionLayer41!=MiasmaSourceLayer41::Zombie||q->mMindControlled||std::abs(q->mRow-row)>1||(air?GetNativeFusionZombieStatus(q)!=10:!ShooterGroup41Land(GetNativeFusionZombieStatus(q)))||!ShooterGroup41Circle(q,x,y,1.5))continue;
  (void)ApplyNativeSourceTypedDamage41(q,1,captured.damage,captured.report,false);
 }
 if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return true;
 app->AddTodParticle(x,y,Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,1),PARTICLE_POWIE);LawnNet::NetBroadcastParticle(app,x,y,Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,1),PARTICLE_POWIE);LawnNet::NetPlaySourceSound284(app,40,.2f,1.f);
 z=b->mZombies.DataArrayTryToGet(self);return !z||z->mDead;
}
