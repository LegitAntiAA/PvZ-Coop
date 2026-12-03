namespace UltimateTorchBullet41 {
struct Key {
 LawnApp*app;Board*b;uint64_t lifetime;uint32_t epoch,uid;uint16_t net,kind;
 explicit Key(Projectile*p):app(p->mApp),b(p->mBoard),lifetime(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),uid(b->mProjectiles.DataArrayGetID(p)),net(p->mNetId),kind(GetNativeProjectileData(p)->kind){}
 bool World()const{const auto*c=app&&app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==lifetime?GetNativeContext(b):nullptr;return lifetime&&c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile*P()const{if(!World())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);const auto*d=GetNativeProjectileData(p);return p&&!p->mDead&&p->mNetId==net&&d&&d->sourceRevision41&&d->kind==kind?p:nullptr;}
 void Sound(const NativePoisonRecipient41*victim=nullptr)const{if(!World())return;FusionSource41ImpactSoundPlan sounds;
  if(victim){auto*z=ResolveNativePoisonRecipient41(*victim);FusionSource41ArmorFacts armor;const auto*d=GetNativeSourceZombieData(z);if(!d||!QueryNativeSource41ArmorFacts(z,armor)||!TryPlanGarlic177ImpactSound41(d->kind,armor,sounds))return;}
  else{sounds.groups=1;sounds.first[0]=0;sounds.count[0]=3;}
  for(uint8_t i=0;i<sounds.groups;++i)LawnNet::NetPlaySourceSound284(app,uint16_t(sounds.first[i]+Sexy::Rand(sounds.count[i])),.5f,1.f);
 }
 void Fx(uint16_t effect,int row)const{if(auto*p=P())(void)SpawnNativeSourceEffect269(b,effect,p->mPosX+20,p->mPosY+p->mPosZ+20,Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,1),true);}
};
bool Host(Projectile*p){return p&&p->mApp&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&!p->mDead&&!p->mBoard->mPaused&&p->mApp->mGameScene==SCENE_PLAYING&&NativeSourceDamage41WorldSupported(p->mBoard);}
bool Target(Projectile*p,Zombie*z,bool search=false){const auto*d=GetNativeProjectileData(p);const auto*s=GetNativeSourceZombieData(z);if(!d||!s||!z||z->mBoard!=p->mBoard||z->mDead||GetNativeFusionZombieHealth(z)<=0||z->mMindControlled!=d->isZombieBullet)return false;
 const int status=GetNativeFusionZombieStatus(z);if(search&&(s->beforeDying||status==1))return false;
 if(!search&&(d->sourceMovingWay41==3||d->sourceMovingWay41==12)&&p->mBoard->ZombieTryToGet(p->mTargetZombieID)!=z)return false;
 if(d->sourceMovingWay41==0||d->sourceMovingWay41==2||d->sourceMovingWay41==6||d->sourceMovingWay41==7)return (SourceTorchFumeInLand41(status)||status==7)&&(z->mRow==p->mRow||s->kind==44||s->kind==46);
 if(d->sourceMovingWay41==12)return SourceTorchFumeInLand41(status);
 if(d->sourceMovingWay41==3||d->sourceMovingWay41==14)return SourceTorchFumeInLand41(status)||status==7||status==10;
 return SourceTorchFumeInLand41(status);
}
bool Touches(Projectile*p,Zombie*z){FusionAnimationBoxCollider303 collider;if(!GetNativeSourceProjectileBox41(p,collider)||!collider.enabled||!collider.nodeActive)return false;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));std::array<MiasmaPoint41,4>box;for(unsigned i=0;i<4;++i)box[i]={p->mPosX+20+collider.corners[i][0]*px,p->mPosY+p->mPosZ+20-collider.corners[i][1]*py};
 std::array<MiasmaPoint41,8>poly;uint8_t n=0;bool enabled=false;return QueryNativeSourceRawRootCollider41(z,poly,n,enabled)&&enabled&&n>=3&&SourceMine41PolygonsTouch(box,{poly.data(),n});
}
}
bool IsNativeSourceUltimateTorchConverted41(const Projectile*p){const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&SourceUltimateTorchFlat41(d->kind)&&!(d->kind==0&&d->fireState)&&(d->lastTorchId&&d->lastTorchToken||d->sourceProjectileScale41!=1.f||d->kind==154&&!d->fireState);}
bool EmitNativeSourceUltimateTorchConversion41(Plant*torch,Projectile*old,uint16_t kind,int raw){
 using namespace UltimateTorchBullet41;NativePlant41Key owner;const auto*td=GetNativePlantData(torch);const auto*incoming=GetNativeProjectileData(old);
 if(!td||!incoming||!incoming->sourceRevision41||!((td->kind==948&&SourceUltimateTorchFlat41(kind))||(td->kind==902&&SourceSquashDoomOutput41(incoming->kind)==kind&&SourceSquashDoomClass41(kind)))||!TryBindNativePlant41(torch,owner)||!CanAttractNativeSourceBullet41(old)||raw<0)return false;
 auto*b=owner.board;if(b->mProjectiles.mSize>=b->mProjectiles.mMaxSize||!EnsureNativeProjectileVisuals(b,kind))return false;
 if(SourceSquashDoomClass41(kind)&&!LawnNet::NetSourceSound284Ready(owner.app,70))return false;
 const auto input=*incoming;float exist=0,rootScale=0;if(!SampleNativeProjectileSourceExist41(old,exist)||!GetNativeSourceProjectileUniformRootScale41(old,rootScale))return false;const uint8_t way=kind==145?3:input.sourceMovingWay41;
 NativeProjectileData shot;shot.kind=kind;shot.damage=raw;shot.specialType=way==3?6:way==5?2:way==6?9:way==7?1:way==16?15:0;shot.sourceCapturedAttack41=true;shot.lastTorchId=torch->mNetId;shot.lastTorchToken=td->instanceToken;shot.sourceNormalSpeed41=input.sourceNormalSpeed41==0?6.f:input.sourceNormalSpeed41;shot.sourceProjectileScale41=rootScale;shot.sourceShootByZombie41=input.sourceShootByZombie41;shot.sourceRogueStatus41=input.sourceRogueStatus41;
 if(!PrepareNativeProjectileSource41(shot,input.sourceFromType41,way,input.sourceBulletStatus41,exist))return false;
 const auto carrier=NativeProjectileMetadataType(shot);const auto motion=NativeProjectileMetadataMotion(shot);if(!NativeProjectileMetadataValid(shot,carrier,motion))return false;
 const float x=old->mPosX,y=old->mPosY+old->mPosZ,angle=old->mRotation,vx=old->mVelX,vy=old->mVelY+old->mVelZ,acc=old->mAccZ,shadow=y+20+.7f*float(GetNativeFusionPixelsY(b));
 auto*q=b->AddProjectile(int(x),int(y),old->mRenderOrder,old->mRow,PROJECTILE_PEA);if(!q)return false;
 if(SourceSquashDoomClass41(kind))(void)RandRangeFloat(1.8f,2.f); // Actual Squash.InitData, before FirePeas copies velocity.
 q->mProjectileType=carrier;q->mMotionType=motion;q->mPosX=x;q->mPosY=y;q->mPosZ=0;q->mX=int(x);q->mY=int(y);q->mShadowY=shadow;q->mVelX=vx;q->mVelY=vy;q->mVelZ=0;q->mAccZ=acc;q->mRotation=angle;q->mRotationSpeed=0;
 if(!AttachNativeProjectile(b,q,shot)||!InitializeNativeSource41ProjectileAnimation(q,kind)){q->Die();return false;}
 // Awake/InitData is fresh. In particular no old Pierce counter, owner, FC,
 // targetProjectiles, star capture, Armor provenance or modifier ledger is copied.
 GetNativeContext(b)->sourceFlatShootingFloat41.try_emplace(b->mProjectiles.DataArrayGetID(q),.3f);
 if(kind==87||kind==107)GetNativeContext(b)->lobberPierceLimits[b->mProjectiles.DataArrayGetID(q)]=3;
 LawnNet::NetPlaySourceSound284(owner.app,61,.5f,1.f);old->Die();return true;
}
bool ApplyNativeSourceFirePierceHit41(Projectile*p,Zombie*z){
 using namespace UltimateTorchBullet41;const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||(d->kind!=87&&d->kind!=107))return false;
 if(!Host(p))return true;Key key(p);if(!z){LawnNet::NetPlaySourceSound284(key.app,uint16_t(59+Sexy::Rand(2)),.5f,1.f);key.Fx(33,p->mRow);if((p=key.P()))p->Die();return true;}
 if(!Target(p,z))return true;NativePoisonRecipient41 victim;if(!CaptureNativePoisonRecipient41(z,victim))return true;
 if(!RememberFusionRollingHit(GetNativeContext(key.b)->rollingHits,key.uid,victim.localUID))return true;
 const int raw=d->damage,report=d->sourceFromType41,row=z->mRow;
 (void)ApplyNativeSourceProjectileDamage41(p,z,4,raw,report,false);if(!key.World())return true;
 // Actual B0BD60 dispatches virtual Zombie.SetJalaed57 AFTER damage, including
 // an allocated lethal victim. Warm is a different method and is not substituted.
 (void)SetNativeSourceJalaedAllocated41(victim);if(!key.World())return true;
 LawnNet::NetPlaySourceSound284(key.app,uint16_t(59+Sexy::Rand(2)),.5f,1.f);key.Fx(33,row);
 if((p=key.P())){const auto found=GetNativeContext(key.b)->lobberPierceLimits.find(key.uid);const int limit=found==GetNativeContext(key.b)->lobberPierceLimits.end()?3:found->second;if(++p->mNumPierced>=limit)p->Die();}return true;
}
bool HitNativeSourceUltimateTorchConverted41(Projectile*p,Zombie*z){
 using namespace UltimateTorchBullet41;if(!IsNativeSourceUltimateTorchConverted41(p))return false;const auto shot=*GetNativeProjectileData(p);
 if(shot.kind==87||shot.kind==107)return ApplyNativeSourceFirePierceHit41(p,z);
 if(shot.kind!=27&&shot.kind!=105&&shot.kind!=109&&shot.kind!=239)return false; // Other real classes use their existing public/central receiver.
 if(!Host(p))return true;Key key(p);NativePoisonRecipient41 victim;const bool has=z!=nullptr;if(has&&(!Target(p,z)||!CaptureNativePoisonRecipient41(z,victim)))return true;
 const int row=z?z->mRow:p->mRow;
 if(shot.kind==27||shot.kind==105){if(z){(void)ApplyNativeSourceFireZombieDamage41(p,z,true);if(!key.World())return true;if(shot.kind==105)if((z=ResolveNativePoisonRecipient41(victim)))ChargeNativeSourceTimeBomb41(z,shot.damage);}
  else{LawnNet::NetPlaySourceSound284(key.app,uint16_t(59+Sexy::Rand(2)),.5f,1.f);key.Fx(33,row);}if((p=key.P()))p->Die();return true;
 }
 if(z){(void)ApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,shot.sourceFromType41,false);if(!key.World())return true;key.Sound(&victim);}
 else key.Sound();if(!key.World())return true;
 if(shot.kind==109){if(z&&shot.sourceBulletStatus41==3){if((p=key.P()))(void)CreateNativeSourceSunItemAt41(key.b,0,p->mPosX+20,p->mPosY+p->mPosZ+20,2);} /* Actual CreateParticle96 pure visual tail. */}
 else key.Fx(154,row); // Actual Bullet_steelPea_fire.ParticleType override; fresh FC=0.
 if((p=key.P()))p->Die();return true;
}
bool MoveNativeSourceUltimateTorchConverted41(Projectile*p){
 using namespace UltimateTorchBullet41;if(!IsNativeSourceUltimateTorchConverted41(p))return false;const auto*d=GetNativeProjectileData(p);const uint8_t way=d->sourceMovingWay41;
 if(way==0||way==2||way==5||way==6||d->fireState&&way==7)return false; // Existing shared current-way driver owns these physical modes.
 if(!Host(p))return true;Key key(p);if(way!=3&&way!=7&&way!=8&&way!=12&&way!=16)return false;
 float exist=0;if(!SampleNativeProjectileSourceExist41(p,exist))return true;
 if(!(key.b->mMainCounter&1)){
  if(way==3||way==12){auto*z=key.b->ZombieTryToGet(p->mTargetZombieID);if(!z||!Target(p,z,true)){z=nullptr;Zombie*flying=nullptr;double closest=(std::numeric_limits<double>::max)(),flyingDistance=closest;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.b,order))return true;
    for(auto uid:order){auto*q=key.b->mZombies.DataArrayTryToGet(uid);float x=0,y=0;if(!Target(p,q,true)||!GetNativeSourceZombie269NodePoint(q,"",x,y))continue;const double dx=(x-p->mPosX-20)/kFusionBasePixelsX,dy=(y-p->mPosY-p->mPosZ-20)/GetNativeFusionPixelsY(key.b),dist=dx*dx+dy*dy;if(way==3&&GetNativeFusionZombieStatus(q)==10){if(dist<flyingDistance){flyingDistance=dist;flying=q;}}else if(dist<closest){closest=dist;z=q;}}
    if(flying)z=flying;p->mTargetZombieID=z?key.b->ZombieGetID(z):ZOMBIEID_NULL;}
   if(z){float x=0,y=0;bool enabled=false;if(QueryNativeSourceZombieColCenter41(z,x,y,enabled)){const float dx=(x-p->mPosX-20)/float(kFusionBasePixelsX),dy=-(y-p->mPosY-p->mPosZ-20)/float(GetNativeFusionPixelsY(key.b)),length=std::hypot(dx,dy);p->mVelX=length?dx/length*5.f*float(kFusionBasePixelsX)*.01f:0;p->mVelY=length?-dy/length*5.f*float(GetNativeFusionPixelsY(key.b))*.01f:0;if(way==12){float angle=0;if(!SourceSmoothTrack12Aim41(p->mRotation*57.29578f,std::atan2(dy,dx)*57.29578f,p->mRotationSpeed,.02f,angle))return true;p->mRotation=angle*.017453292f;p->mVelX=std::cos(p->mRotation)*5.f*float(kFusionBasePixelsX)*.01f;p->mVelY=-std::sin(p->mRotation)*5.f*float(GetNativeFusionPixelsY(key.b))*.01f;}else p->mRotation=std::atan2(dy,dx);}}
   else{p->mVelX=std::cos(p->mRotation)*5.f*float(kFusionBasePixelsX)*.01f;p->mVelY=-std::sin(p->mRotation)*5.f*float(GetNativeFusionPixelsY(key.b))*.01f;}
  }else if(way==8)p->mVelY+=p->mAccZ*2.f;
  else if(way==7){p->mVelX=-d->sourceNormalSpeed41*float(kFusionBasePixelsX)*.01f;p->mVelY=0;
   const double sourceX=(p->mPosX+20-key.b->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
   if(sourceX< -10){if(!ChangeNativeProjectileSourceMovingWay41(p,0))return true;auto*next=GetNativeProjectileData(p);next->specialType=0;next->lastTorchId=0;next->lastTorchToken=0;p->mMotionType=MOTION_STRAIGHT;}
  }else if(way==16){if(exist>.6f){if(!ChangeNativeProjectileSourceMovingWay41(p,5))return true;GetNativeProjectileData(p)->specialType=2;p->mMotionType=MOTION_STAR;p->mTargetZombieID=ZOMBIEID_NULL;}
   else{p->mVelX=std::cos(p->mRotation)*d->sourceNormalSpeed41*float(kFusionBasePixelsX)*.01f;p->mVelY=-std::sin(p->mRotation)*.4f*d->sourceNormalSpeed41*float(GetNativeFusionPixelsY(key.b))*.01f;}
  }
 }
 p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);float age=0;bool expired=false;
 if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(way,age,expired))return true;
 const double sx=(p->mPosX+20-key.b->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8,sy=2.3-(p->mPosY+20-key.b->GridToPixelY(0,0)-50)/GetNativeFusionPixelsY(key.b);
 if(expired||sx< -12||sx>1.35*(key.b->GetColumnCount()-1)-4.8+3.85||sy<2.3-(key.b->StageHasRoof()||GetNativeFusionRowCount(key.b)==6?85.:100.)/GetNativeFusionPixelsY(key.b)*(GetNativeFusionRowCount(key.b)-1)-.6||sy>6.5){p->Die();return true;}
 if(way==8&&!(key.b->mMainCounter&1)){bool land=false;if(!StepNativeSourceFlatBulletRoof41(p,.02f,land))return true;if(land){NativeSourceThrowLandEvent17Scope41 event17(p);p->DoImpact(nullptr);return true;}}
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.b,order))return true;
 for(auto uid:order){auto*z=key.b->mZombies.DataArrayTryToGet(uid);if(Target(p,z)&&Touches(p,z)){p->DoImpact(z);if(!(p=key.P()))return true;}}
 return true;
}
