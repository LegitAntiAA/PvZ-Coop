// Actual BigSnowBall228 is a MonoBehaviour, not Bullet_snowBall101. It has
// independent manual100Hz translation, gravity and one landing circle.
bool BigSnowBall22841(Projectile*p,NativeSourceObstacle313Data&d)
{
 if(!Host(p)||d.kind!=FusionSourceObstacle313Kind::BigSnowBall228)return false;
 if(p->mBoard->mMainCounter<=d.bigSnowBallBornFrame22841)return true;
 p->mPosX+=d.velocityX;p->mPosY+=d.velocityY;d.velocityY+=.000981f*float(GetNativeFusionPixelsY(p->mBoard));
 p->mVelX=d.velocityX;p->mVelY=d.velocityY;p->mVelZ=p->mAccZ=0;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 const float floor=float(p->mBoard->GetPosYBasedOnRow(p->mPosX+20,p->mRow)+50);if(p->mPosY+20<=floor)return true;
 d.landed=true;const int damage=d.bigSnowBallDamage22841;auto*b=p->mBoard;auto*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 const uint32_t uid=b->mProjectiles.DataArrayGetID(p),token=d.instanceToken;const uint16_t net=p->mNetId;
 const float cx=p->mPosX+20,cy=p->mPosY+20-.5f*float(GetNativeFusionPixelsY(b)),px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(b));
 std::vector<NativePlant41Key>plants;if(!CaptureNativeSourcePlantListOrder41(b,plants))return false;std::vector<NativePlant41Key>hits;
 for(const auto&key:plants){NativePlant41Facts facts;if(!TryReadNativePlant41(key,facts)||facts.dead)continue;auto*q=b->mPlants.DataArrayTryToGet(key.fullUid);if(!q||!NativeSourcePlantColliderEnabled(q))continue;
  uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(q,tags))return false;if(tags&((1u<<0)|(1u<<14)))continue;
  std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(q,boxes))return false;
  for(const auto&box:boxes){if(!box.enabled||!box.nodeActive)continue;std::array<MiasmaPoint41,4>quad;for(unsigned i=0;i<4;++i)quad[i]={(box.corners[i][0]-cx)/px,(cy-box.corners[i][1])/py};
   bool touches=false;if(!TryMiasmaCirclePolygon41(0,0,2,quad,touches))return false;if(touches)hits.push_back(key);}
 }
 for(const auto&key:hits){if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
  auto*actual=b->mProjectiles.DataArrayTryToGet(uid);const auto*data=GetNativeSourceObstacle313(actual);if(!actual||actual->mDead||actual->mNetId!=net||!data||data->instanceToken!=token)return true;
  NativePlant41Facts facts;if(!TryReadNativePlant41(key,facts)||facts.dead)continue;auto*q=b->mPlants.DataArrayTryToGet(key.fullUid);uint32_t tags=0;if(!q||!TryGetNativeSourcePlantTags41(q,tags))continue;
  if(!(tags&(1u<<4))&&b->GetPumpkinAt(q->mPlantCol,q->mRow))continue;
  ApplyNativeSourcePlantDamage(q,damage,0);if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
  if(TryReadNativePlant41(key,facts)&&!facts.dead)if((q=b->mPlants.DataArrayTryToGet(key.fullUid)))q->mEatenFlashCountdown=(std::max)(q->mEatenFlashCountdown,20);
 }
 // Actual CreateParticle97 is a scoped cosmetic tail. No mismatched old-ID FX.
 if(app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch){LawnNet::NetPlaySourceSound284(app,uint16_t(Sexy::Rand(3)),.5f,1.f);
  auto*actual=b->mProjectiles.DataArrayTryToGet(uid);const auto*data=GetNativeSourceObstacle313(actual);if(actual&&!actual->mDead&&actual->mNetId==net&&data&&data->instanceToken==token)actual->Die();}
 return true;
}
