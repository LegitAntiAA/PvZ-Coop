// Actual SwordQi MonoBehaviour. No FusionBullet metadata, owner binding,
// impact retirement, team conversion, PlantTag filter or substitute sprite.
bool SwordQi41(Projectile*p,NativeSourceObstacle313Data&d)
{
 if(!Host(p)||d.kind!=FusionSourceObstacle313Kind::SwordQi)return false;
 if(p->mBoard->mMainCounter<=d.swordQiBornFrame41)return true;
 d.swordQiRemaining41-=.01f;if(d.swordQiRemaining41<=0){d.swordQiRemaining41=0;p->Die();return true;}
 p->mVelX=d.velocityX;p->mVelY=d.velocityY;p->mVelZ=p->mAccZ=0;
 if(p->mBoard->mMainCounter&1)return true;
 p->mPosX+=2*p->mVelX;p->mPosY+=2*p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 FusionAnimationBoxCollider303 box;if(!GetNativeSourceObstacle313Box(p,box))return false;
 if(!box.enabled||!box.nodeActive){d.swordQiContacts41.clear();return true;}
 std::array<MiasmaPoint41,4>root;for(unsigned i=0;i<4;++i)root[i]={p->mPosX+20+60*box.corners[i][0],p->mPosY+20-60*box.corners[i][1]};
 std::vector<NativeSwordQiContact41>current;std::vector<NativePlant41Key>plants;if(!CaptureNativeSourcePlantListOrder41(p->mBoard,plants))return false;
 for(const auto&key:plants){NativePlant41Facts facts;if(!TryReadNativePlant41(key,facts)||facts.dead||(!d.swordQiFree41&&facts.row!=p->mRow))continue;
  auto*target=p->mBoard->mPlants.DataArrayTryToGet(key.fullUid);if(!target||!NativeSourcePlantColliderEnabled(target))continue;
  std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(target,boxes))return false;
  for(const auto&b:boxes){if(!b.enabled||!b.nodeActive)continue;if(!b.contactCaptureKnown)return false;if(!b.contactCaptureLayers)continue;
   std::array<MiasmaPoint41,4>quad;for(unsigned i=0;i<4;++i)quad[i]={b.corners[i][0],b.corners[i][1]};
   if(SourceMine41PolygonsTouch(root,quad))current.push_back({key.fullUid,key.instanceToken,target->mNetId,key.kind,b.fileId});
  }
 }
 std::vector<NativeSwordQiContact41>entered;for(const auto&r:current)if(std::find(d.swordQiContacts41.begin(),d.swordQiContacts41.end(),r)==d.swordQiContacts41.end())entered.push_back(r);
 d.swordQiContacts41=std::move(current);
 auto*app=p->mApp;auto*b=p->mBoard;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 const uint32_t uid=b->mProjectiles.DataArrayGetID(p),token=d.instanceToken;const uint16_t net=p->mNetId;const int damage=d.swordQiDamage41;
 for(const auto&r:entered){if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
  auto*actual=b->mProjectiles.DataArrayTryToGet(uid);const auto*data=GetNativeSourceObstacle313(actual);if(!actual||actual->mDead||actual->mNetId!=net||!data||data->instanceToken!=token||data->kind!=FusionSourceObstacle313Kind::SwordQi)return true;
  auto*target=b->mPlants.DataArrayTryToGet(r.uid);const auto*plant=GetNativePlantData(target);if(!target||target->mDead||!plant||plant->instanceToken!=r.token||target->mNetId!=r.net||plant->kind!=r.kind)continue;
  ApplyNativeSourcePlantDamage(target,damage,0);
  if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
  target=b->mPlants.DataArrayTryToGet(r.uid);plant=GetNativePlantData(target);if(target&&!target->mDead&&plant&&plant->instanceToken==r.token&&target->mNetId==r.net)target->mEatenFlashCountdown=(std::max)(target->mEatenFlashCountdown,20);
 }
 return true;
}
