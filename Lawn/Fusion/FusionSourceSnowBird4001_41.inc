// Own4001 source bodies. The common NightWalker owns graph/root motion.
namespace {
Plant*SnowBird4001Allocated41(const NativePlant41Key&key)
{
 if(!key.app||key.app->mBoard!=key.board||key.app->NetIsClient()||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial)return nullptr;
 const auto*c=GetNativeContext(key.board);if(!c||c->epoch!=key.epoch||c->adventureTeardown)return nullptr;
 auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(p);
 return p&&d&&d->kind==4001&&d->instanceToken==key.instanceToken?p:nullptr;
}
bool SnowBird4001World41(const Plant*p)
{return p&&p->mApp&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&NativeSourceDamage41WorldSupported(p->mBoard);}
NativeSourceZombieSpawnRequest SnowBird4001SpawnRequest41(Plant*p,float x)
{NativeSourceZombieSpawnRequest r;r.kind=98;r.row=p->mRow;r.positioned=true;r.shadowX=x;r.friendly=false;r.withEffect=false;return r;}
bool SnowBird4001BeZombie41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!SnowBird4001World41(p)||p->mDead)return false;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;const auto request=SnowBird4001SpawnRequest41(p,x);
 if(!CanSpawnNativeSourceZombie(key.board,request))return false;
 p->Die(8); // Own DieEvent8 is RET; actual fresh hostile98 follows.
 if(!SnowBird4001Allocated41(key))return true;
 (void)SpawnNativeSourceZombie(key.board,request);
 if((p=SnowBird4001Allocated41(key)))GetNativePlantData(p)->sourceSnowBird4001Be41=true;
 return true;
}
bool SnowBird4001StartEvent41(Plant*p,FusionSourceGraph313Event e,int32_t)
{
 if(e!=FusionSourceGraph313Event::PlantAnimAttack41)return false;
 const auto*d=GetNativePlantData(p);Zombie*z=nullptr;while(p->mBoard->IterateZombies(z)){
  const auto*zd=GetNativeSourceZombieData(z);if(zd&&z->mNetId==d->waterTargetId&&zd->instanceToken==d->waterTargetToken)return SourceSnowBird4001Attack41(p,z);}
 return true;
}
}
bool SourceSnowBird4001Owned41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==4001&&FusionUsesSource41Plant(4001);}
bool SourceSnowBird4001SearchEnabled41(const Plant*p)
{return !SourceSnowBird4001Owned41(p)||GetNativePlantData(p)->sourceSnowBird4001Be41;}
bool SourceSnowBird4001Initialize41(Plant*p)
{
 if(!SourceSnowBird4001Owned41(p)||!SnowBird4001World41(p))return false;
 const uint16_t npc=98;if(!EnsureNativeSourceZombieClosure280(p->mBoard,{&npc,1})||!LawnNet::NetSourceSound284Ready(p->mApp,74))return false;
 auto*d=GetNativePlantData(p);d->sourceSnowBird4001Be41=false;
 d->sourcePlantwalker41.towards=0;d->sourceAttribute41={true,0,-1,0,false,0}; // Exact serialized defaults; Start invokes the event directly.
 // Own Start calls Plant.Start then virtual AttributeEvent immediately.
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;d->sourcePlantwalker41.startMove=true;
 if(!CrossFadeNativeSourcePlantGraph41(key,SourceNightWalker41Profile(4001),SourceAttackPhase41::GatlingShooting,.2f,SnowBird4001StartEvent41))return false;
 std::erase(GetNativeContext(key.board)->sourceGridPlantOrder41,key.fullUid);return true;
}
bool SourceSnowBird4001OnUpdate41(Plant*p)
{
 if(!SourceSnowBird4001Owned41(p))return false;if(!SnowBird4001World41(p)||p->mDead)return true;auto*d=GetNativePlantData(p);
 if(d->sourceSnowBird4001Be41)return true;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 const float first=float(p->mBoard->GetCellCenterX(0,p->mRow));
 const int column=int((x-first+float(kFusionBasePixelsX)*.5f)/float(kFusionBasePixelsX)),columns=p->mBoard->GetColumnCount();
 if(column>=columns-1)d->sourcePlantwalker41.towards=0;
 if(column<=columns-5)d->sourcePlantwalker41.towards=1;return true;
}
bool SourceSnowBird4001Attack41(Plant*p,Zombie*z)
{
 if(!SourceSnowBird4001Owned41(p)||!SnowBird4001World41(p)||!z)return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 int raw=0;if(!GetNativeSourceAttackDamage41(p,raw)||!ApplyNativeSourceTypedDamage41(z,1,raw,4001,false))return false;
 if(SnowBird4001Allocated41(key))LawnNet::NetPlaySourceSound284(key.app,74,.2f,1.f);return true;
}
bool SourceSnowBird4001Physics41(Plant*p)
{
 if(!SourceSnowBird4001Owned41(p))return false;if(!SnowBird4001World41(p)||p->mDead||!p->mIsOnBoard||GetNativePlantData(p)->sourceSnowBird4001Be41)return true;
 std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(p,boxes))return false;
 NativePlant41Key key;NativePlant41Facts facts;if(!TryBindNativePlant41(p,key)||!TryReadNativePlant41(key,facts))return false;
 // Native projectile collision rectangles are the approved physics adapter;
 // Team is the actual native friendly/hostile field, never report/source kind.
 Projectile*q=nullptr;while(key.board->IterateProjectiles(q)){const auto*d=GetNativeProjectileData(q);
  if(!q||q->mDead||q->mNetGhost||!d||GetNativeWorldRemainder269AuxState(q)||q->mRow!=p->mRow||(d->isZombieBullet?1:0)!=facts.team)continue;
  const auto rect=q->GetProjectileRect();const std::array<MiasmaPoint41,4>shot={MiasmaPoint41{float(rect.mX),float(rect.mY)},
   {float(rect.mX+rect.mWidth),float(rect.mY)},{float(rect.mX+rect.mWidth),float(rect.mY+rect.mHeight)},{float(rect.mX),float(rect.mY+rect.mHeight)}};
  bool hit=false;for(const auto&box:boxes){if(!box.enabled||!box.nodeActive)continue;std::array<MiasmaPoint41,4>bird;
   for(unsigned i=0;i<4;++i)bird[i]={box.corners[i][0],box.corners[i][1]};if(SourceMine41PolygonsTouch(bird,shot)){hit=true;break;}}
  if(!hit)continue;const uint32_t uid=key.board->mProjectiles.DataArrayGetID(q);const uint16_t net=q->mNetId;
  if(!SnowBird4001BeZombie41(p))return false;
  // Source invokes virtual Bullet.HitLand after BeZombie returns, even though
  // the retained Plant generation was synchronously retired by Die8.
  if(SnowBird4001Allocated41(key)){q=key.board->mProjectiles.DataArrayTryToGet(uid);if(q&&q->mNetId==net&&!q->mDead)q->DoImpact(nullptr);}
  return true;
 }return true;
}
void SourceSnowBird4001AfterDamage41(const NativePlant41Key&key)
{if(auto*p=SnowBird4001Allocated41(key))GetNativePlantData(p)->damageStage=SourceSnowBird4001Crack41(p->mPlantHealth,p->mPlantMaxHealth);}
bool SourceSnowBird4001Crashed41(Plant*p)
{if(!SourceSnowBird4001Owned41(p))return false;if(SnowBird4001World41(p)&&!p->mDead)ApplyNativeSourcePlantDamage(p,20,0);return true;}
void SourceSnowBird4001Removing41(Plant*p,int reason)
{
 if(!SourceSnowBird4001Owned41(p)||!SnowBird4001World41(p)||reason==8)return;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return;
 if(reason==7){auto request=SnowBird4001SpawnRequest41(p,x);if(CanSpawnNativeSourceZombie(p->mBoard,request))(void)SpawnNativeSourceZombie(p->mBoard,request);}
 else (void)CreateNativeSourceSunItemAt41(p->mBoard,0,x,y-.7f*float(GetNativeFusionPixelsY(p->mBoard)),0);
}
