namespace {
bool UpdateSourcePuffJala41(Plant*p)
{
 auto*d=GetNativePlantData(p);if(NativePlantDisabled363(p))return true;
 d->idleSeconds+=.01f*d->animationSpeed;
 if(d->batchMode){
  if(d->shootSeconds<1.f)d->shootSeconds+=.01f*d->animationSpeed;
  if(d->shootSeconds>=1.f)(void)ApplyNativeReactiveBlast41(p);return true;
 }
 if(p->mBoard->mMainCounter&1)return true; // Actual FixedUpdate50Hz.
 NativePlant41Key key;NativePlant41Facts own;if(!TryBindNativePlant41(p,key)||!TryReadNativePlant41(key,own))return true;
 float x=0,y=0;if(!RootPoint(p,x,y))return true;
 const auto*c=GetNativeContext(p->mBoard);if(!c||!c->zombieVisuals)return true;
 unsigned contacts=0;Zombie*z=nullptr;
 while(p->mBoard->IterateZombies(z)){
  const auto*other=GetNativeSourceZombieData(z);int team=0;
  if(z->mDead||!other||other->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mRow!=p->mRow||!TryReadNativeZombieTeam41(z,team)||team==own.team)continue;
  std::array<MiasmaPoint41,8> points;uint8_t count=0;bool enabled=false,hit=false;
  if(!c->zombieVisuals->MiasmaRootCollider41(z,points,count,enabled,true)||!enabled)continue;
  for(unsigned i=0;i<count;++i){points[i].x=(points[i].x-x)/float(kFusionBasePixelsX);points[i].y=(points[i].y-y)/float(GetNativeFusionPixelsY(p->mBoard));}
  if(TryMiasmaCirclePolygon41(0,0,1.f,{points.data(),count},hit)&&hit)++contacts;
 }
 // The source overlap loop does not break after its first contact. The same
 // Animator.Play restarts at zero; each qualifying component plays sound39.
 if(contacts){d->batchMode=1;d->shootSeconds=0;for(unsigned i=0;i<contacts;++i)LawnNet::NetPlaySourceSound284(p->mApp,39,.5f,1.f);}
 return true;
}
}
