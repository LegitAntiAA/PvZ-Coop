// Source CherryBlover518DC0..519960, a genuine Plant, not CherryBomb/Blover.
namespace SourceCherryBlover1244Native41 {
bool Owned(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1244&&FusionUsesSource41Plant(1244);}
bool PlayingPlant(const Plant*p)
{return Host(p)&&!p->mDead&&p->mIsOnBoard&&!p->mBoard->mPaused&&p->mApp->mGameScene==SCENE_PLAYING&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
Zombie* Target(Board*b,const SourceCherryBlover1244_41State&s)
{if(!s.targetId||!s.targetToken)return nullptr;Zombie*z=nullptr;while(b->mZombies.IterateNext(z)){
 const auto*d=GetNativeSourceZombieData(z);if(!z->mDead&&z->mNetId==s.targetId&&d&&d->instanceToken==s.targetToken)return z;}return nullptr;}
bool Check(Plant*p,Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return z&&d&&!z->mMindControlled&&!d->beforeDying&&std::abs(z->mRow-p->mRow)<2&&GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z));}
bool Bounds(Zombie*z,float&x,float&y,bool&enabled)
{
 std::array<MiasmaPoint41,8>points;uint8_t count=0;if(!QueryNativeMiasmaRootCollider41(z,points,count,enabled))return false;if(!enabled){x=y=0;return true;}if(!count)return false;
 float minX=points[0].x,maxX=minX,minY=points[0].y,maxY=minY;
 for(unsigned i=1;i<count;++i){minX=(std::min)(minX,points[i].x);maxX=(std::max)(maxX,points[i].x);minY=(std::min)(minY,points[i].y);maxY=(std::max)(maxY,points[i].y);}
 x=(minX+maxX)*.5f;y=(minY+maxY)*.5f;return std::isfinite(x)&&std::isfinite(y);
}
bool Scan(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));y-=.6f*py;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 for(auto uid:order){p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>points;uint8_t count=0;bool enabled=false;if(!QueryNativeMiasmaRootCollider41(z,points,count,enabled))return false;if(!enabled||!count)continue;
  for(unsigned i=0;i<count;++i){points[i].x=(points[i].x-x)/px;points[i].y=(points[i].y-y)/py;}
  bool overlap=false;if(!TryMiasmaCirclePolygon41(0,0,3,{points.data(),count},overlap))return false;
  if(overlap&&Check(p,z)){auto&s=GetNativePlantData(p)->sourceCherryBlover1244_41;s.targetId=z->mNetId;s.targetToken=d->instanceToken;}
 }return true; // Actual loop overwrites the target; the last eligible overlap wins.
}
void ClearTarget(Plant*p)
{auto&s=GetNativePlantData(p)->sourceCherryBlover1244_41;s.targetId=0;s.targetToken=0;}
bool Move(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto&s=GetNativePlantData(p)->sourceCherryBlover1244_41;
 auto*z=Target(key.board,s);std::array<float,6>root;if(!GetNativeSourcePlantNodeTransform(p,"",root))return false;
 const float det=root[0]*root[3]-root[1]*root[2];if(!std::isfinite(det)||std::abs(det)<1e-12f)return false;
 const auto world=[&](float lx,float ly){return std::array<float,2>{root[0]*lx+root[2]*ly+root[4],root[1]*lx+root[3]*ly+root[5]};};
 if(!z){
  // Source deliberately compares original LOCAL(0,0) to current WORLD after
  // setting localPosition. Preserve this mixed-space snap instead of fixing it.
  s.headLocalX+=(0.f-s.headLocalX)*(.01f*5.f);s.headLocalY+=(0.f-s.headLocalY)*(.01f*5.f);
  const auto point=world(s.headLocalX,s.headLocalY);const auto source=Source(key.board,point[0],point[1]);
  if(std::hypot(source.x,source.y)<.5f)s.headLocalX=s.headLocalY=0;return true;
 }
 if(!Check(p,z)){ClearTarget(p);return true;}
 float tx=0,ty=0;bool enabled=false;if(!Bounds(z,tx,ty,enabled))return false;if(!enabled){ClearTarget(p);return true;}
 const auto before=world(s.headLocalX,s.headLocalY);
 const float nextX=before[0]+(tx-before[0])*(.01f*5.f),nextY=before[1]+(ty-before[1])*(.01f*5.f);
 const float dx=nextX-root[4],dy=nextY-root[5];
 s.headLocalX=(root[3]*dx-root[2]*dy)/det;s.headLocalY=(-root[1]*dx+root[0]*dy)/det;
 const auto after=world(s.headLocalX,s.headLocalY);
 const float distance=std::hypot((after[0]-tx)/float(kFusionBasePixelsX),(after[1]-ty)/float(GetNativeFusionPixelsY(key.board)));
 if(distance>=.5f)return true;
 int raw=0;const int row=z->mRow;if(!GetNativeSourceAttackDamage41(p,raw)||!CanApplyNativeSourceCherry269ExplosionAt(key.board,after[0],after[1],row,2,1244,raw))return false;
 if(!ApplyNativeSourceCherry269ExplosionAt(key.board,after[0],after[1],row,2,1244,raw))return false;
 // Real immediate BombCherry callbacks may destroy the owner or replace Board.
 p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*c=EditNativeAttributeClock41(p);if(!c)return false;
 SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(*c,15.f,next))return false;*c=next;ClearTarget(p);return true;
}
bool AttributeNoop(const NativePlant41Key&){return true;} // Actual inherited Plant.AttributeEvent RET.
}
bool IsNativeSourceCherryBlover1244_41(const Plant*p){return SourceCherryBlover1244Native41::Owned(p);}
bool InitializeNativeSourceCherryBlover1244_41(Plant*p)
{
 using namespace SourceCherryBlover1244Native41;if(!Owned(p)||!Host(p)||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!EnsureNativePlantVisuals(p->mBoard,1244))return false;
 auto*d=GetNativePlantData(p);SourcePlantAttack41State attack;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::DamageOnly,300,0,0,attack))return false;
 d->sourceAttack41=std::move(attack);d->sourceCherryBlover1244_41={};d->sourceAttributeCount41=0;d->sourceAttribute41={};
 auto*c=EditNativeAttributeClock41(p);if(!c)return false;c->ready=true;
 d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.2f,.8f);
 d->idleSeconds=0;d->shootSeconds=-1;d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=0;d->productionTicks=d->pendingProductionTicks=0;
 p->mState=STATE_READY;p->mShootingCounter=p->mLaunchCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceCherryBlover1244_41(Plant*p)
{
 using namespace SourceCherryBlover1244Native41;if(!Owned(p))return false;if(!PlayingPlant(p))return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 const bool active=!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished;
 if(active){const auto&state=GetNativePlantData(p)->sourceCherryBlover1244_41;
  if(!(p->mBoard->mMainCounter&1)&&!Target(key.board,state)&&GetNativePlantData(p)->sourceAttribute41.remaining==0)(void)Scan(p);
  p=ResolveNativeAttributePlant41(key);if(!p)return true;(void)AdvanceNativeAttributeClock41(p,.01f,AttributeNoop);
 }
 p=ResolveNativeAttributePlant41(key);if(!p)return true;
 // Own Update runs MoveUpdate after base Plant.Update, including inactive tail.
 (void)Move(p);p=ResolveNativeAttributePlant41(key);if(p)GetNativePlantData(p)->idleSeconds+=.01f;return true;
}
void NativeSourceCherryBloverGridMoved1244_41(Plant*p)
{if(IsNativeSourceCherryBlover1244_41(p))SourceCherryBlover1244Native41::ClearTarget(p);}
