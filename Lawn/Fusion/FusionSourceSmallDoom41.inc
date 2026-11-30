// Actual BoardAction.SetSmallDoom48B270, sharing the existing area authority,
// native source colliders and typed315/plant-damage receivers.
namespace {
struct SmallDoom41 {
 Blast41 key;bool friendly;std::vector<BlastRef41> plants;
};
bool GatherSmallDoom41(SmallDoom41& a) {
 auto& k=a.key;
 if(!k.Same()||!CanonicalBoard(k.board)||k.app->NetIsClient()||!NativeSourceDamage41WorldSupported(k.board)||
    k.row<0||k.row>=GetNativeFusionRowCount(k.board)||k.raw<0||!std::isfinite(k.x)||!std::isfinite(k.y))return false;
 if(!a.friendly) {
  Plant* p=nullptr;while(k.board->IteratePlants(p)) {
   const auto* d=GetNativePlantData(p);if(!d||p->mDead||!p->mIsOnBoard||std::abs(p->mRow-k.row)>1||!NativeSourcePlantColliderEnabled(p))continue;
   const auto rect=p->GetPlantRect();if(!FusionBatchCircleTouchesRect(k.x,k.y,1.5f,rect.mX,rect.mY,rect.mWidth,rect.mHeight))continue;
   // Actual49CEA0 selects1236, flashes it and creates real Bullet103 instead
   // of applying either recipient list. That projectile remains a dependency.
   if(d->kind==1236)return false;
   a.plants.push_back({k.board->mPlants.DataArrayGetID(p),p->mNetId});
  }
 }
 Zombie* z=nullptr;while(k.board->IterateZombies(z)) {
  const auto* d=GetNativeSourceZombieData(z);if(!d||z->mDead||z->mMindControlled==a.friendly||std::abs(z->mRow-k.row)>1)continue;
  const int status=GetNativeFusionZombieStatus(z);if(status==7||status==12||status==20)continue;
  std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool enabled=false;
  if(!QueryNativeMiasmaRootCollider41(z,points,count,enabled))return false;if(!enabled)continue;
  for(unsigned i=0;i<count;++i){points[i].x=float((points[i].x-k.x)/kFusionBasePixelsX);points[i].y=float((points[i].y-k.y)/GetNativeFusionPixelsY(k.board));}
  bool hit=false;if(!TryMiasmaCirclePolygon41(0,0,1.5f,{points.data(),count},hit))return false;if(!hit)continue;
  if(!CanApplyNativeSourceTypedDamage41(z,10,k.raw,-1,false))return false;
  k.refs.push_back({k.board->mZombies.DataArrayGetID(z),z->mNetId});
 }
 return true;
}
SmallDoom41 SmallDoomArgs41(Board* b,float x,float y,int row,bool friendly,int raw)
{return {BlastArgs41(b,x,y,row,raw,-1,false,false),friendly,{}};}
}
bool CanApplyNativeSourceSmallDoom41(Board* b,float x,float y,int row,bool friendly,int raw) {
 auto a=SmallDoomArgs41(b,x,y,row,friendly,raw);return GatherSmallDoom41(a);
}
bool ApplyNativeSourceSmallDoom41(Board* b,float x,float y,int row,bool friendly,int raw) {
 auto a=SmallDoomArgs41(b,x,y,row,friendly,raw);if(!GatherSmallDoom41(a))return false;
 // Effect105/sound41/camera .15 are presentation only; retain the existing
 // native Doom presentation. No crater or BigDoom/Charred damage is borrowed.
 b->mApp->PlaySample(Sexy::SOUND_DOOMSHROOM);b->ShakeBoard(3,-4);Particle(b,x,y,PARTICLE_DOOM);
 for(auto ref:a.plants) {
  if(!a.key.Same())return true;auto* p=b->mPlants.DataArrayTryToGet(ref.uid);
  if(p&&!p->mDead&&p->mNetId==ref.net)ApplyNativeSourcePlantDamage(p,raw,18);
 }
 for(auto ref:a.key.refs) {
  if(!a.key.Same())return true;auto* z=a.key.Live(ref);
  if(z)ApplyNativeSourceTypedDamage41(z,10,raw,-1,false);
 }
 return true;
}
