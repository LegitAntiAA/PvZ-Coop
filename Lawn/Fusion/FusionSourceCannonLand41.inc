// Bullet_cannon.B04410. Included in the existing Cannon TU's private namespace.
// cannonPos is the real independent B8 field, never the current shadow/old way.
struct SourceCannonLandKey41 {
 LawnApp*app;Board*b;uint64_t lifetime;uint32_t epoch,uid;uint16_t net;
 explicit SourceCannonLandKey41(Projectile*p):app(p->mApp),b(p->mBoard),lifetime(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),uid(b->mProjectiles.DataArrayGetID(p)),net(p->mNetId){}
 bool Same()const{const auto*c=app&&app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==lifetime?GetNativeContext(b):nullptr;return c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile*P()const{if(!Same())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);return p&&!p->mDead&&p->mNetId==net?p:nullptr;}
};
bool SourceCannonLandCan41(const Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);if(!p||!d||!d->sourceRevision41||!SourceCannonPosition41Kind(d->kind)||p->mDead||!Host(p)||p->mBoard->mPaused||
  !NativeSourceDamage41WorldSupported(p->mBoard)||!NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType))return false;
 float x=0,y=0;if(!GetNativeSourceCannonPosWorld41(p,x,y))return false;
 if(d->kind==73||d->kind==83)return LawnNet::NetSourceSound284Ready(p->mApp,104)&&LawnNet::NetSourceSound284Ready(p->mApp,105);
 return LawnNet::NetSourceSound284Ready(p->mApp,41);
}
bool SourceCannonLand41(Projectile*p)
{
 if(!SourceCannonLandCan41(p))return false;
 const auto shot=*GetNativeProjectileData(p);
 if(shot.kind==84)return ApplyNativeSourceUltimateCannon84Impact41(p);
 if(shot.kind==166)return ApplyNativeSourceUltimateExplode166Impact41(p);
 SourceCannonLandKey41 key(p);float x=0,y=0;if(!GetNativeSourceCannonPosWorld41(p,x,y))return true;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(key.b));const int row=p->mRow;
 const bool melon=shot.kind==73||shot.kind==83,prefixOnly=shot.kind==187||shot.kind==192;
 std::vector<NativePoisonRecipient41>victims;
 if(!prefixOnly){Zombie*z=nullptr;while(key.b->IterateZombies(z)){
  const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>polygon;uint8_t n=0;bool enabled=false,hit=false;if(!QueryNativeSourceRawRootCollider41(z,polygon,n,enabled))return true;if(!enabled||n<3)continue;
  for(uint8_t i=0;i<n;++i)polygon[i]={(polygon[i].x-x)/px,(polygon[i].y-y)/py};if(!TryMiasmaCirclePolygon41(0,0,2,{polygon.data(),n},hit))return true;if(!hit)continue;
  NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref))return true;
  if(!z->mMindControlled&&std::abs(z->mRow-row)<=1){
   if(melon?!CanApplyNativeSourceProjectileDamage41(p,z,1,shot.damage,shot.sourceFromType41,false):!CanApplyNativeSourceCharred315(z,shot.damage,nullptr,shot.sourceFromType41))return true;
   if(shot.kind==68&&!CanSetNativeSourceJalaed41(z))return true;
  }victims.push_back(ref);
 }}
 std::vector<NativePlant41Key>plants;
 if(shot.kind==68||shot.kind==69){Plant*q=nullptr;while(key.b->IteratePlants(q)){
  const auto*d=GetNativePlantData(q);if(!q||q->mDead||!d||!NativeSourcePlantColliderEnabled(q))continue;uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(q,tags))return true;
  if(tags&((1u<<4)|(1u<<14)))continue;
  std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(q,boxes))return true;bool overlap=false;
  for(const auto&box:boxes){if(!box.enabled||!box.nodeActive)continue;std::array<MiasmaPoint41,4>polygon;for(uint8_t i=0;i<4;++i)polygon[i]={(box.corners[i][0]-x)/px,(box.corners[i][1]-y)/py};bool hit=false;
   if(!TryMiasmaCirclePolygon41(0,0,2,polygon,hit))return true;if(hit){overlap=true;break;}}
  if(!overlap)continue;NativePlant41Key ref;if(!TryBindNativePlant41(q,ref))return true;
  const uint16_t material=shot.kind==68?16:10;
  if(std::abs(q->mRow-row)<=1&&FindSourceSetPlantRecipe41(d->kind,material)&&ProbeNativeSourceSetPlant41(key.b,q->mPlantCol,q->mRow,material)==NativeSourceExistingPlacement41Result::Unavailable)return true;
  plants.push_back(ref);
 }}
 struct GridRef {uint32_t uid;bool frozen;};std::vector<GridRef>grids;
 if(!melon){GridItem*g=nullptr;while(key.b->IterateGridItems(g)){
  if(g->mDead||std::abs(g->mGridY-row)>1)continue;bool hit=false;
  if(g->mGridItemType==GRIDITEM_FUSION_FREEZED){if(!NativeSourceFrozenPlant41CircleHit(g,x,y,2,hit))return true;}
  else if(g->mGridItemType==GRIDITEM_LADDER){const float cx=key.b->GetCellCenterX(g->mGridX,g->mGridY)+.3f*px,cy=key.b->GridToPixelY(g->mGridX,g->mGridY)+50-.6f*py;
   const float dx=(std::max)(0.f,std::abs((cx-x)/px)-.343f),dy=(std::max)(0.f,std::abs((cy-y)/py)-.7315f);hit=dx*dx+dy*dy<=4;}
  if(hit)grids.push_back({key.b->mGridItems.DataArrayGetID(g),g->mGridItemType==GRIDITEM_FUSION_FREEZED});
 }}
 // Prefix runs before the kind switch, including the default187/192 branch.
 if(!melon){key.b->ShakeBoard(3,-4);LawnNet::NetPlaySourceSound284(key.app,41,.5f,1.f);
  for(auto ref:grids){p=key.P();if(!p)return true;auto*g=key.b->mGridItems.DataArrayTryToGet(ref.uid);if(g&&!g->mDead){if(ref.frozen)(void)DamageNativeFrozenPlant41(g,GetNativeProjectileData(p)->damage,false);else g->GridItemDie();}}
 }
 if(prefixOnly){if((p=key.P()))p->Die();return true;}
 // Exact CreateParticle59/55/71 presentation is deferred. No melon/stock alias.
 for(const auto&ref:victims){p=key.P();if(!p)return true;auto*z=ResolveNativePoisonRecipient41(ref);if(!z||z->mMindControlled||std::abs(z->mRow-row)>1)continue;
  if(shot.kind==68){(void)SetNativeSourceJalaedAllocated41(ref);p=key.P();if(!p)return true;z=ResolveNativePoisonRecipient41(ref);if(!z)continue;}
  const auto current=*GetNativeProjectileData(p);
  if(melon)(void)ApplyNativeSourceProjectileDamage41(p,z,1,current.damage,current.sourceFromType41,false);
  else(void)ApplyNativeSourceCharred315(z,current.damage,current.sourceFromType41);
  if(!key.Same())return true;if(shot.kind==69)(void)ApplyNativeColdFreezeAllocated41(ref,500,0);
 }
 if(melon){if(!key.P())return true;LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(104,105)),.5f,1.f);}
 if(shot.kind==68||shot.kind==69){const uint16_t material=shot.kind==68?16:10;
  for(auto ref:plants){if(!key.P())return true;auto*q=ResolveNativeAttributePlant41(ref);if(!q||std::abs(q->mRow-row)>1||!FindSourceSetPlantRecipe41(GetNativePlantData(q)->kind,material))continue;
   Plant*born=nullptr;(void)TryCreateNativeSourceSetPlant41(key.b,q->mPlantCol,q->mRow,material,born);
  }
 }
 if((p=key.P()))p->Die();return true;
}
