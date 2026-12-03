namespace MagnetNut1279Native41 {
struct World {LawnApp*app;Board*b;uint32_t epoch;uint64_t serial;explicit World(Board*board):app(board->mApp),b(board),epoch(GetNativeContext(board)->epoch),serial(GetNativeContextLifetimeSerial41(board)){}bool Same()const{if(!app||app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return false;const auto*c=GetNativeContext(b);return c&&c->epoch==epoch&&!c->adventureTeardown;}};
struct BulletRef {uint16_t id=0;uint32_t token=0;};
Projectile* Bullet(const World&w,uint16_t id,uint32_t token){if(!w.Same()||!id||!token)return nullptr;auto*p=w.b->mProjectiles.DataArrayTryToGet(token);const auto*d=GetNativeProjectileData(p);return p&&p->mNetId==id&&d&&d->sourceRevision41?p:nullptr;}
bool Active(Plant*p){return !p->mDead&&!NativeSourcePlantAnimatorStopped36341(p)&&GetNativeSourceAttackSpeedFactor41(p)>0&&!p->mSquished&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;}
bool Search(Plant*p){
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;World world(key.board);float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 std::vector<BulletRef> candidates;Projectile*q=nullptr;
 while(key.board->IterateProjectiles(q)){
  const auto*d=GetNativeProjectileData(q);if(!d||!d->sourceRevision41||!SourceActualBulletClass41(d->kind)||q->mDead)continue;
  bool hit=false;auto*visuals=GetNativeContext(key.board)->visuals.get();
  if(!visuals||!visuals->SourceProjectileCircle41(q,x,y,2.2f,hit))return false;
  if(hit)candidates.push_back({q->mNetId,key.board->mProjectiles.DataArrayGetID(q)});
 }
 for(const auto&ref:candidates){
  p=ResolveNativeAttributePlant41(key);if(!p)return true;q=Bullet(world,ref.id,ref.token);if(!q||q->mDead)continue;auto*d=GetNativeProjectileData(q);int team=0;
  if(!TryReadNativeSourceBulletTeam41(q,team))return false;if(team!=0||d->kind==165||(d->sourceMovingWay41!=0&&d->sourceMovingWay41!=2))continue;
  if(!SetNativeSourceBulletFree41(q))return false;q=Bullet(world,ref.id,ref.token);p=ResolveNativeAttributePlant41(key);if(!p)return true;if(!q)return true;
  GetNativePlantData(p)->sourceMagnetNut1279_41.bullets.push_back({ref.id,ref.token});d=GetNativeProjectileData(q);d->sourceNormalSpeed41=0;
  // Source writes SortingGroup bullet11, not Rigidbody velocity or acceleration.
  q->mRenderOrder=Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,11,0);
  if(d->sourceFromType41!=1279){
   float sx=0,sy=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",sx,sy))return false;const float vx=(q->mPosX+20-sx)/float(kFusionBasePixelsX),vy=-(q->mPosY+q->mPosZ+20-(sy-.5f*GetNativeFusionPixelsY(key.board)))/float(GetNativeFusionPixelsY(key.board));
   float angle=std::atan2(vy,vx);if(angle<0)angle+=6.283185307179586f;if(!SetNativeSourceBulletAngle41(q,angle))return false;
   auto&counts=GetNativePlantData(p)->sourceMagnetNut1279_41.counts;auto i=std::find_if(counts.begin(),counts.end(),[&](const auto&v){return v.kind==d->kind;});
   if(i==counts.end())counts.push_back({d->kind,1});else i->count=std::bit_cast<int64_t>(uint64_t(i->count)+1u);
  }
 }
 return true;
}
bool Orbit(Plant*p){
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;World world(key.board);auto refs=GetNativePlantData(p)->sourceMagnetNut1279_41.bullets;
 for(size_t n=refs.size();n-->0;){
  p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*q=Bullet(world,refs[n].id,refs[n].token);auto*d=GetNativeProjectileData(q);
  int maxHits=d&&d->sourcePierceMaxHits41>0?d->sourcePierceMaxHits41:1;
  if(q){const auto*c=GetNativeContext(key.board);const auto found=c->lobberPierceLimits.find(key.board->mProjectiles.DataArrayGetID(q));if(found!=c->lobberPierceLimits.end())maxHits=found->second;}
  if(!q||q->mDead||!d||d->sourceMovingWay41!=5||q->mNumPierced>=maxHits){
   auto&list=GetNativePlantData(p)->sourceMagnetNut1279_41.bullets;const auto i=std::find_if(list.begin(),list.end(),[&](const auto&v){return v.id==refs[n].id&&v.token==refs[n].token;});if(i!=list.end())list.erase(i);continue;}
  float x=0,y=0,angle=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||!GetNativeSourceBulletAngle41(q,angle))return false;
  const float level=float(GetNativePlantData(p)->sourceShootingLevel41),radius=(level*.12f+1)*2.f;
  angle+=.01f*((level*.8f+1)*3.f/radius);if(!SetNativeSourceBulletAngle41(q,angle))return false;
  const float tx=x+std::cos(angle)*radius*float(kFusionBasePixelsX),ty=y-(.5f+std::sin(angle)*radius)*float(GetNativeFusionPixelsY(key.board));
  q->mPosX+=(tx-(q->mPosX+20))*.05f;q->mPosY+=(ty-(q->mPosY+q->mPosZ+20))*.05f;q->mX=int(q->mPosX);q->mY=int(q->mPosY+q->mPosZ);
 }
 return true;
}
}
bool IsNativeSourceMagnetNut1279_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==1279&&FusionUsesSource41Plant(1279);}
bool InitializeNativeSourceMagnetNut1279_41(Plant*p){
 if(!IsNativeSourceMagnetNut1279_41(p)||!Host(p)||!InitializeNativeSourceWallNut41(p))return false;GetNativePlantData(p)->sourceMagnetNut1279_41.ready=true;return true;
}
bool UpdateNativeSourceMagnetNut1279_41(Plant*p){
 if(!IsNativeSourceMagnetNut1279_41(p))return false;if(!Host(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!StepNativeSourceWallNutFixed41(p))return true;
 if(!(key.board->mMainCounter&1)&&MagnetNut1279Native41::Active(p)&&GetNativePlantData(p)->sourceMagnetNut1279_41.bullets.size()<100){if(!MagnetNut1279Native41::Search(p))return true;p=ResolveNativeAttributePlant41(key);if(!p)return true;}
 if(MagnetNut1279Native41::Active(p)){if(!MagnetNut1279Native41::Orbit(p))return true;p=ResolveNativeAttributePlant41(key);if(!p)return true;}
 auto*d=GetNativePlantData(p);d->idleSeconds+=.01f*d->sourceTowerNutSpeed41;
 (void)AdvanceNativeSourcePlantGraph41(key,*FindSourceWallNut41Profile(1279),.01f,false,[](Plant*,FusionSourceGraph313Event,int32_t){return false;});return true;
}
void RemoveNativeSourceMagnetNut1279_41(Plant*p){
 if(!IsNativeSourceMagnetNut1279_41(p)||!Host(p))return;const MagnetNut1279Native41::World world(p->mBoard);const auto refs=GetNativePlantData(p)->sourceMagnetNut1279_41.bullets;
 for(const auto&ref:refs)if(auto*q=MagnetNut1279Native41::Bullet(world,ref.id,ref.token);q&&!q->mDead)GetNativeProjectileData(q)->sourceNormalSpeed41=6;
}
