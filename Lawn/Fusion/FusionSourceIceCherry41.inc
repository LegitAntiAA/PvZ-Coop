// Actual IceCherry: persistent bullet receiver; no CherryBomb fuse/clock.
namespace {
struct IceCherryShot41 {uint32_t uid;uint16_t net,kind;};
int IceCherryCharge41(const NativeProjectileData*d)
{
 // Exact IceCherry gate: canonical source normalSpeed(+12C), after actual
 // emitter/setter/conversion changes; independent of native motion velocity.
 if(!d||!d->sourceRevision41||d->isZombieBullet||d->sourceNormalSpeed41!=6.f)return 0;
 return d->kind==1?1:d->kind==3?10:d->kind==105?2:0;
}
Plant* IceCherryAllocated41(const NativePlant41Key&key)
{
 NativePlant41Facts facts;if(!TryReadNativePlant41(key,facts))return nullptr;
 return key.board->mPlants.DataArrayTryToGet(key.fullUid);
}
Projectile* IceCherryShotGet41(const World&w,const IceCherryShot41&ref)
{
 if(!w.Same())return nullptr;auto*q=w.b->mProjectiles.DataArrayTryToGet(ref.uid);const auto*d=GetNativeProjectileData(q);
 return q&&!q->mDead&&q->mNetId==ref.net&&d&&d->kind==ref.kind&&IceCherryCharge41(d)?q:nullptr;
}
bool IceCherryTouches41(const std::vector<FusionAnimationBoxCollider303>&plants,Projectile*q,bool&hit)
{
 FusionAnimationBoxCollider303 box;if(!GetNativeSourceProjectileBox41(q,box))return false;
 hit=false;if(!box.enabled||!box.nodeActive)return true;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(q->mBoard));std::array<MiasmaPoint41,4> shot;
 for(unsigned i=0;i<4;++i)shot[i]={q->mPosX+20+box.corners[i][0]*px,q->mPosY+q->mPosZ+20-box.corners[i][1]*py};
 for(const auto&plant:plants)if(plant.enabled&&plant.nodeActive){std::array<MiasmaPoint41,4> points;
  for(unsigned i=0;i<4;++i)points[i]={plant.corners[i][0],plant.corners[i][1]};
  if(SourceMine41PolygonsTouch(points,shot)){hit=true;break;}
 }return true;
}
bool UpdateIceCherry41(Plant*p)
{
 if(p->mBoard->mMainCounter&1)return true; // Actual Physics2D50Hz Enter.
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;World world(key.board);
 std::vector<FusionAnimationBoxCollider303> boxes;if(!GetNativeSourcePlantRootBoxes41(p,boxes))return true;
 std::vector<IceCherryShot41> contacts;Projectile*q=nullptr;
 while(key.board->mProjectiles.IterateNext(q)){
  const auto*d=GetNativeProjectileData(q);if(q->mDead||q->mNetGhost||q->mRow!=p->mRow||!IceCherryCharge41(d))continue;
  bool hit=false;if(!IceCherryTouches41(boxes,q,hit))return true;if(hit)contacts.push_back({key.board->mProjectiles.DataArrayGetID(q),q->mNetId,d->kind});
 }
 for(auto ref:contacts){
  if(!(p=ResolveNativeAttributePlant41(key)))return true;q=IceCherryShotGet41(world,ref);if(!q)continue;
  const int amount=IceCherryCharge41(GetNativeProjectileData(q));auto*d=GetNativePlantData(p);
  if(d->sourceAttributeCount41<0||d->sourceAttributeCount41>=100)return true;
  const bool reward=d->sourceAttributeCount41+amount>=100;
  if(!LawnNet::NetSourceSound284Ready(key.app,68)||(reward&&(!CanCreateNativeDroppedCard269(key.board,2,0)||!LawnNet::NetSourceSound284Ready(key.app,66))))return true;
  const float x=q->mPosX+20,y=q->mPosY+q->mPosZ+20;
  // Source PS24 is cosmetic; reuse its existing actual resource when present.
  (void)SpawnNativeSourceEffect269(key.board,24,x,y,q->mRenderOrder,true);
  d->sourceAttributeCount41+=amount;q->Die();if(!world.Same())return true;
  // Bullet.Die callbacks can retire the plant; its managed caller still owns
  // this allocated full generation until actual Destroy removes its metadata.
  p=IceCherryAllocated41(key);if(!p)return true;d=GetNativePlantData(p);
  LawnNet::NetPlaySourceSound284(key.app,68,.5f,1.f);
  if(d->sourceAttributeCount41>=100){
   d->sourceAttributeCount41=0;float dropX=0,dropY=0;if(!RootPoint(p,dropX,dropY))return true;
   (void)CreateNativeDroppedCard269(key.board,2,0,dropX,dropY-float(GetNativeFusionPixelsY(key.board)),true);
   if(!world.Same())return true;LawnNet::NetPlaySourceSound284(key.app,66,.5f,1.f);
  }
 }
 return true;
}
void IceCherryDeath41(Plant*p)
{
 auto*d=GetNativePlantData(p);if(!d||d->deathEventFlags&1)return;
 NativePlant41Key key;float x=0,y=0;
 if(!TryBindNativePlant41(p,key)||!RootPoint(p,x,y)||!NativeSourceDamage41WorldSupported(key.board)||
    d->sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly)return;
 const int raw=d->sourceAttack41.damage,row=p->mRow;y-=.5f*float(GetNativeFusionPixelsY(key.board));
 if(!CanApplyNativeSourceCherry269ExplosionAt(key.board,x,y,row,3,1212,raw))return;
 d->deathEventFlags|=1; // Consume before the first nested freeze/death callback.
 (void)ApplyNativeSourceCherry269ExplosionAt(key.board,x,y,row,3,1212,raw);
}
}
