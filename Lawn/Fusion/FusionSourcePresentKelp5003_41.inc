// Source5003 owns a genuine per-Zombie onDeath field, not Event2.
Projectile* CreateNativeSourceKelpBullet41(Board*b,int row,float x,float y,uint16_t kind,int raw,int report,uint8_t way,Plant*owner){
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||(kind!=32&&kind!=115)||raw<0||row<0||row>=GetNativeFusionRowCount(b)||(way!=0&&way!=2)||!std::isfinite(x)||!std::isfinite(y)||!EnsureNativeProjectileVisuals(b,kind))return nullptr;
 NativeProjectileData d;d.kind=kind;d.damage=raw;d.specialType=way==2?4:0;if(!PrepareNativeProjectileSource41(d,report,way)||(owner&&!MarkNativeSourceCapturedAttack41(d,owner)))return nullptr;
 auto*q=b->AddProjectile(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,PROJECTILE_PEA);if(!q)return nullptr;
 q->mMotionType=way==2?MOTION_THREEPEATER:MOTION_STRAIGHT;if(!(owner?AttachNativeTravelProjectile369(owner,q,d):AttachNativeProjectile(b,q,d))){q->Die();return nullptr;}
 q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelZ=q->mAccZ=0;q->mRotation=0;
 // Bullet_squash.InitData, inherited by32/115: one independent Random.Range.
 q->mRotationSpeed=RandRangeFloat(1.8f,2.f)*float(kFusionBasePixelsX*.01);q->mVelX=q->mRotationSpeed;q->mVelY=float(9.81*GetNativeFusionPixelsY(b)*.01);
 const float land=b->StageHasRoof()?GetNativeFusionRoofRowY350(b,x,row):float(b->GridToPixelY(0,row));q->mShadowY=land+50-.2f*float(GetNativeFusionPixelsY(b));q->mX=int(q->mPosX);q->mY=int(q->mPosY);return q;
}
bool NativeSourcePresentKelp5003BeforeShoot41(Plant*p){
 const auto*d=GetNativePlantData(p);if(!p||!d||d->kind!=5003||!FusionUsesSource41Plant(5003)||!Host(p))return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 const float sourceX=(x-p->mBoard->GetCellCenterX(0,0))/float(kFusionBasePixelsX)-4.8f-.5f;
 // Actual enemy DollGold22. SetHealthInTravel has no ordinary-world mutation.
 float sourceY=0;if(!NativeSourceRowLandY313(p->mBoard,sourceX,p->mRow,sourceY))return false;
 auto*z=SpawnNativeExtendedZombieAtAxis313(p->mBoard,22,p->mRow,sourceX,sourceY,false);
 if(!z)return true;NativePoisonRecipient41 victim;if(!CaptureNativePoisonRecipient41(z,victim))return false;
 if(!SetNativeSourceGold41(z))return false;p=ResolveNativeAttributePlant41(key);z=ResolveNativePoisonRecipient41(victim);if(!p||!z)return true;
 int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;
 // '=' overwrites exactly this fresh Zombie's callback, with managed owner.
 SourcePresentKelp5003Death41 callback;callback.owner=key;callback.ownerNet=p->mNetId;callback.zombieNet=z->mNetId;callback.zombieToken=victim.instanceToken;callback.retainedRaw=raw;
 GetNativeContext(key.board)->sourcePresentKelpDeaths41[victim.localUID]=callback;
 (void)SpawnNativeNpc41Effect(key.board,11,x-.5f*float(kFusionBasePixelsX),y-.7f*float(GetNativeFusionPixelsY(key.board)),p->mRenderOrder,true);return true;
}
void NativeSourcePresentKelp5003Fixed41(Plant*p){const auto*d=GetNativePlantData(p);if(!p||!d||d->kind!=5003||!FusionUsesSource41Plant(5003)||!Host(p))return;
 (void)ModifyNativeSourcePlantSpeed41(p,4,float(GetNativeSourceGridWaterLevel41(p->mBoard,p->mPlantCol,p->mRow))*.25f);
}
void NativeSourcePresentKelp5003OwnerRemoving41(Plant*p){const auto*d=GetNativePlantData(p);if(!p||!d||d->kind!=5003||!FusionUsesSource41Plant(5003)||p->mNetGhost||p->mApp->NetIsClient())return;
 const auto uid=p->mBoard->mPlants.DataArrayGetID(p);auto*c=GetNativeContext(p->mBoard);if(!c)return;
 for(auto&[zuid,job]:c->sourcePresentKelpDeaths41)if(job.owner.fullUid==uid&&job.owner.instanceToken==d->instanceToken&&job.ownerNet==p->mNetId){job.retainedRaw=d->sourceAttack41.damage;job.retained=true;}
}
void NativeSourcePresentKelp5003ZombieDeath41(Zombie*z){
 if(!z||!z->mBoard||!z->mApp||z->mApp->mBoard!=z->mBoard||z->mApp->NetIsClient()||z->mNetGhost)return;
 auto*b=z->mBoard;auto*c=GetNativeContext(b);const auto*zd=GetNativeSourceZombieData(z);if(!c||!zd||c->adventureTeardown)return;
 const auto uid=b->mZombies.DataArrayGetID(z);auto it=c->sourcePresentKelpDeaths41.find(uid);if(it==c->sourcePresentKelpDeaths41.end())return;
 const auto job=it->second;if(job.zombieNet!=z->mNetId||job.zombieToken!=zd->instanceToken)return;c->sourcePresentKelpDeaths41.erase(it); // Native Die-once guard, before recursive callbacks.
 if(job.owner.app!=z->mApp||job.owner.board!=b||job.owner.epoch!=c->epoch||job.owner.lifetimeSerial!=GetNativeContextLifetimeSerial41(b)||z->mZombieAge>1000)return;
 int raw=job.retainedRaw;if(!job.retained){auto*p=b->mPlants.DataArrayTryToGet(job.owner.fullUid);const auto*d=GetNativePlantData(p);
  if(p&&d&&d->instanceToken==job.owner.instanceToken&&p->mNetId==job.ownerNet)raw=d->sourceAttack41.damage;else return;}
 float x=0,y=0;if(raw<0||!GetNativeSourceZombie269NodePoint(z,"",x,y))return;const int row=z->mRow;y-=.7f*float(GetNativeFusionPixelsY(b));
 for(int i=0;i<3;++i){const auto*current=job.owner.app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==job.owner.lifetimeSerial?GetNativeContext(b):nullptr;if(!current||current->epoch!=job.owner.epoch||current->adventureTeardown)return;
  const float dx=RandRangeFloat(-.5f,.5f),dy=RandRangeFloat(-.5f,.5f);
  (void)CreateNativeSourceKelpBullet41(b,row,x+dx*float(kFusionBasePixelsX),y-dy*float(GetNativeFusionPixelsY(b)),115,raw,5003,0);
 }
}

bool NativeSourcePresentKelp5003Start41(Plant*p){
 const auto*d=GetNativePlantData(p);if(!p||!d||d->kind!=5003||!FusionUsesSource41Plant(5003))return false;
 if(!p->mBoard->IsPoolSquare(p->mPlantCol,p->mRow))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;p->Die(0);
 const auto*c=key.app->mBoard==key.board&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial?GetNativeContext(key.board):nullptr;
 if(c&&c->epoch==key.epoch&&!c->adventureTeardown)(void)CreateNativeDroppedCard269(key.board,5003,0,x,y-.5f*float(GetNativeFusionPixelsY(key.board)),true);return true;
}
