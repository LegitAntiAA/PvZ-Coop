namespace {
bool SourceSeaFed41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&(d->kind==1297||d->kind==1305)&&FusionUsesSource41Plant(d->kind);}
bool SourceSeaFed41Land(int s)
{
 // Actual Lawnf.InLandStatus888D80, distinct from the projectile GroundFilter.
 if(s<0||s>48)return false;
 if(s>=3&&s<=13)return s==4||s==5||s==6||s==8||s==11;
 if(s>=16&&s<=24)return s==17||s==18||s==19||s==22;
 return s!=44;
}
void SourceSeaFed41Begin(Plant*p)
{
 auto*d=GetNativePlantData(p);d->batchMode=1;d->batchBagCount=0;d->shootSeconds=0;
 p->mStateCountdown=d->kind==1297?177:100;p->mDoSpecialCountdown=p->mShootingCounter=0;
}
bool SourceSeaFed41Event(Plant*p)
{
 NativePlant41Key key;float x=0,y=0;if(!TryBindNativePlant41(p,key)||!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 if(key.kind==1305){NativeSourceZombieSpawnRequest spawn;spawn.kind=11;spawn.row=p->mRow;spawn.shadowX=x;spawn.positioned=true;spawn.friendly=true;spawn.withEffect=true;
  (void)SpawnNativeSourceZombie(key.board,spawn);return true;
 }
 std::vector<std::pair<uint32_t,uint32_t>> victims;Zombie*z=nullptr;const double py=GetNativeFusionPixelsY(key.board);
 while(key.board->IterateZombies(z)){
  const auto*d=GetNativeSourceZombieData(z);if(z->mDead||!d||z->mMindControlled||std::abs(z->mRow-p->mRow)>1||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||!SourceSeaFed41Land(GetNativeFusionZombieStatus(z)))continue;
  std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool active=false,touch=false;
  if(!QueryNativeMiasmaRootCollider41(z,points,count,active)||!active)continue;
  for(uint8_t i=0;i<count;++i)points[i]={float((points[i].x-x)/kFusionBasePixelsX),float((points[i].y-y)/py)};
  if(TryMiasmaCirclePolygon41(0,0,2,{points.data(),count},touch)&&touch){if(!CanApplyNativeSourceTypedDamage41(z,3,20,1297,false))return false;victims.emplace_back(key.board->mZombies.DataArrayGetID(z),d->instanceToken);}
 }
 for(auto[uid,token]:victims){if(!(p=ResolveNativeAttributePlant41(key)))return true;z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||d->instanceToken!=token)continue;
  (void)ApplyNativeSourceTypedDamage41(z,3,20,1297,false);if(!(p=ResolveNativeAttributePlant41(key)))return true;
  z=key.board->mZombies.DataArrayTryToGet(uid);d=GetNativeSourceZombieData(z);if(z&&!z->mDead&&d&&d->instanceToken==token)(void)ApplyNativeColdFreeze(z,400);
 }
 if((p=ResolveNativeAttributePlant41(key))){key.app->AddTodParticle(x,y,p->mRenderOrder+1,PARTICLE_ICE_TRAP);LawnNet::NetBroadcastParticle(key.app,x,y,p->mRenderOrder+1,PARTICLE_ICE_TRAP);}return true;
}
bool UpdateSourceSeaFed41(Plant*p)
{
 if(!SourceSeaFed41(p))return false;if(!Host(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 auto*d=GetNativePlantData(p);d->idleSeconds+=.01f;if(!d->batchMode)return true;
 const int duration=d->kind==1297?177:100,marker=d->kind==1297?140:84;
 const int elapsed=(std::max)(0,duration-p->mStateCountdown);d->shootSeconds=elapsed*.01f;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(!(d->batchBagCount&1)&&elapsed>=marker){d->batchBagCount|=1;(void)SourceSeaFed41Event(p);if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);}
 if(!p->mStateCountdown){const bool queued=(d->batchBagCount&2)!=0;d->batchMode=d->batchBagCount=0;d->shootSeconds=-1;if(queued)SourceSeaFed41Begin(p);}
 return true;
}
}
bool FeedNativeSourceSeaFed41(Plant*p)
{
 if(!SourceSeaFed41(p)||!Host(p)||p->mDead||!p->mIsOnBoard||!NativeSourceDamage41WorldSupported(p->mBoard))return false;
 auto*d=GetNativePlantData(p);
 //1297 has idle->freezed only;1305 uses a self-interruptible AnyState eat layer.
 if(d->kind==1297&&d->batchMode){d->batchBagCount|=2;return true;}
 SourceSeaFed41Begin(p);return true;
}
