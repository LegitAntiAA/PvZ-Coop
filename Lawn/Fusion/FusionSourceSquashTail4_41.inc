// Own source Squash graphs and movement; current ordinary parents retain their existing paths.
namespace {
bool SquashTail4Event41(Plant*,FusionSourceGraph313Event,int32_t);
bool SquashTail4SetRoot41(Plant*p,float x,float y)
{auto*d=GetNativePlantData(p);if(!d||!std::isfinite(x)||!std::isfinite(y))return false;auto&s=d->sourceSquashTail4_41;const float dx=x-s.rootX,dy=y-s.rootY;s.rootX=x;s.rootY=y;p->mX+=int(dx);p->mY+=int(dy);return true;}
bool SquashTail4SetShadow41(Plant*p,float x,float y)
{float sx=0,sy=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",sx,sy))return false;const auto&s=GetNativePlantData(p)->sourceSquashTail4_41;return SquashTail4SetRoot41(p,s.rootX+x-sx,s.rootY+y-sy);}
void SquashTail4Motion41(Plant*p)
{
 auto&s=GetNativePlantData(p)->sourceSquashTail4_41;if(!s.moving)return;
 const float t=std::clamp(s.elapsed/s.duration,0.f,1.f),ease=t<.5f?2*t*t:1-2*(1-t)*(1-t);
 const float x=s.startX+(s.endX-s.startX)*ease,y=s.startY+(s.endY-s.startY)*ease;
 if(s.elapsed>=s.duration){s.moving=false;(void)SquashTail4SetShadow41(p,s.endX,s.endY);return;}
 s.elapsed+=.01f;(void)SquashTail4SetShadow41(p,x,y);
}
bool SquashTail4Move41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto*d=GetNativePlantData(p);auto&s=d->sourceSquashTail4_41;
 float startX=0,startY=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",startX,startY))return false;
 float tx=s.originalTargetX,ty=startY-1.75f*float(GetNativeFusionPixelsY(key.board));
 auto*z=key.board->mZombies.DataArrayTryToGet(d->waterTargetToken);
 if(z&&z->mNetId==d->waterTargetId&&!z->mDead){float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
  const float time=float(uint32_t(key.board->mMainCounter)-s.targetTick)*.01f;
  tx=x+(time>0?(x-s.originalTargetX)/time*.5f:0);ty=y-1.75f*float(GetNativeFusionPixelsY(key.board));p->mRow=z->mRow;
 }
 if(key.kind==248&&s.squalourSkin248_41){tx-=float(kFusionBasePixelsX);ty+=1.75f*float(GetNativeFusionPixelsY(key.board));}
 if(key.kind==1463)ty-=4.630000114440918f*float(GetNativeFusionPixelsY(key.board));
 s.jumping=true;s.moving=true;s.startX=startX;s.startY=startY;s.endX=tx;s.endY=ty;s.elapsed=0;
 const float dx=(tx-startX)/float(kFusionBasePixelsX),dy=(ty-startY)/float(GetNativeFusionPixelsY(key.board)),distance=std::sqrt(dx*dx+dy*dy);
 s.duration=distance/(8.f*(distance>2?distance*.5f:1.f));if(!s.duration){s.moving=false;(void)SquashTail4SetShadow41(p,tx,ty);}
 p->mState=STATE_SQUASH_RISING;RemoveNativeSourcePlantListOrder41(p); // Actual RemoveFromList, separate from allocation.
 return true;
}
bool CactusSquash1463Shoot41(Plant*p)
{
 NativePlant41Key key;float x=0,y=0;int raw=0;if(!TryBindNativePlant41(p,key)||!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,"Squash_body",x,y))return false;
 auto&round=GetNativePlantData(p)->sourceSquashTail4_41.shootRound;const bool skip=(round++&1)!=0;if(skip)return true;
 if(key.board->mProjectiles.mMaxSize-key.board->mProjectiles.mSize<3||!EnsureNativeProjectileVisuals(key.board,37))return false;
 for(int i=0;i<3;++i){if(!SourceSquashBoardCurrent41(key))return true;
  NativeProjectileData shot;shot.kind=37;shot.damage=raw/90;if(!PrepareNativeProjectileSource41(shot,1463,8))return false;shot.sourceCapturedAttack41=true;
  if(!NativeProjectileMetadataValid(shot,PROJECTILE_SPIKE,MOTION_LOBBED))return false;
  auto*q=key.board->AddProjectile(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,p->mRow,0),p->mRow,PROJECTILE_SPIKE);if(!q)return false;
  q->mMotionType=MOTION_LOBBED;if(!AttachNativeProjectile(key.board,q,shot)){q->Die();return false;}
  const float angle=(225.f+45.f*i)*.01745329238474369f;q->mRotation=angle;q->mRotationSpeed=0;
  q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mVelX=std::cos(angle)*24.f*float(kFusionBasePixelsX)*.01f;
  q->mVelY=-std::sin(angle)*24.f*float(GetNativeFusionPixelsY(key.board))*.01f;q->mVelZ=q->mAccZ=0;q->mProjectileAge=q->mNumPierced=0;q->mShadowY=y;
 }return true;
}
bool SquashTail4Attack41(Plant*p,int* copiedRaw=nullptr)
{
 NativePlant41Key key;float x=0,y=0;int raw=0;if(!TryBindNativePlant41(p,key)||!GetNativeSourcePlantNodePoint(p,key.kind==1463?"Squash_body":"Shadow",x,y)||!GetNativeSourceAttackDamage41(p,raw))return false;
 const float halfX=(key.kind==1463?2.5f:.5f)*float(kFusionBasePixelsX),halfY=(key.kind==1463?2.5f:1.5f)*float(GetNativeFusionPixelsY(key.board));
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;std::vector<NativePoisonRecipient41>victims;
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);if(!z||z->mDead||!zd||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mRow!=p->mRow)continue;
  const int status=GetNativeFusionZombieStatus(z);if(!SourceSquash41HitStatus(status,z->mMindControlled)&&status!=7&&!(key.kind==1463&&status==10))continue;
  std::array<MiasmaPoint41,8>poly;uint8_t n=0;bool enabled=false,hit=false;if(!QueryNativeSourceRawRootCollider41(z,poly,n,enabled))return false;if(!enabled||n<3)continue;
  if(!FusionShulkBoxPolygon41(x-halfX,y-halfY,x+halfX,y+halfY,{poly.data(),n},hit))return false;if(!hit)continue;
  NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref))return false;victims.push_back(ref);
 }
 if(GetNativeSourceStarMissionResult41(key.board,26,1)){const int32_t add=int32_t(float(raw)*.1f*float(victims.size()));raw=std::bit_cast<int32_t>(uint32_t(raw)+uint32_t(add));if(!SetNativeSourceAttackDamage41(p,raw))return false;}
 if(copiedRaw)*copiedRaw=raw;
 for(const auto&ref:victims){auto*z=ResolveNativePoisonRecipient41(ref);if(z&&!CanApplyNativeSourceTypedDamage41(z,11,raw,key.kind,false))return false;}
 for(const auto&ref:victims){if(!SourceSquashBoardCurrent41(key))return true;if(auto*z=ResolveNativePoisonRecipient41(ref)){
  (void)ApplyNativeSourceTypedDamage41(z,11,raw,key.kind,false);
  if(key.kind==248)if(auto*owner=ResolveNativeAttributePlant41(key)){auto&own=GetNativePlantData(owner)->sourceSquashTail4_41;own.squalourCount248_41=std::bit_cast<int32_t>(uint32_t(own.squalourCount248_41)+1U);own.squalourHit248_41=true;}
 }}
 if(!SourceSquashBoardCurrent41(key))return true;if(victims.size()>=5)AddNativeSourceStarMissionCount41(key.board,26);
 p=ResolveNativeAttributePlant41(key);if(!p)return true;
 if(GetNativeSourceGridWaterLevel41(key.board,key.board->PixelToGridX(int(x),int(y)),p->mRow)>0){LawnNet::NetPlaySourceSound284(key.app,75,.5f,1.f);p->Die(8);return true;}
 LawnNet::NetPlaySourceSound284(key.app,74,.5f,1.f);key.board->ShakeBoard(1,4);return true;
}
bool Squalour248Die41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||key.kind!=248)return false;const auto state=GetNativePlantData(p)->sourceSquashTail4_41;
 const int count=state.squalourHit248_41?(std::max)(0,(std::min)(state.squalourCount248_41,3)):1;const bool spicy=state.squalourHit248_41&&state.squalourCount248_41>2;const uint16_t normal=state.squalourHit248_41?13:248;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;y+=.5f*float(GetNativeFusionPixelsY(key.board));
 if(key.board->mCoins.mMaxSize-key.board->mCoins.mSize<count+int(spicy)||(count&&!CanCreateNativeDroppedCard269(key.board,normal,0))||(spicy&&!CanCreateNativeDroppedCard269(key.board,1054,0)))return false;
 // Ordinary0/Star10/Snow8 do not enable GameAPP.hypnoPotatoMode(+AC).
 if(spicy&&!CreateNativeDroppedCard269(key.board,1054,0,x,y))return false;
 for(int i=0;i<count;++i){if(!SourceSquashBoardCurrent41(key))return true;if(!CreateNativeDroppedCard269(key.board,normal,0,x,y))return false;}
 if((p=ResolveNativeAttributePlant41(key)))p->Die(0);return true;
}
bool Squalour248Attack41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;const bool skin=GetNativePlantData(p)->sourceSquashTail4_41.squalourSkin248_41;
 if(!skin)return SquashTail4Attack41(p);const auto before=GetNativePlantData(p)->sourceSquashTail4_41;
 (void)SquashTail4SetRoot41(p,before.rootX+float(kFusionBasePixelsX),before.rootY);const bool okay=SquashTail4Attack41(p);
 if((p=ResolveNativeAttributePlant41(key))){const auto&now=GetNativePlantData(p)->sourceSquashTail4_41;(void)SquashTail4SetRoot41(p,now.rootX-float(kFusionBasePixelsX),now.rootY);}return okay;
}
bool SquashTail4Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 switch(event){
 case FusionSourceGraph313Event::PlantAnimSuperShoot41:return CreateNativeSourceGoldSquashShadows41(p);
 case FusionSourceGraph313Event::PlantSquashFinishSuper41:GetNativePlantData(p)->sourceSquashTail4_41.summoning=false;return true;
 case FusionSourceGraph313Event::PlantSquashAnimMove41:return SquashTail4Move41(p);
 case FusionSourceGraph313Event::PlantAnimShoot41:return GetNativePlantData(p)->kind==1463&&CactusSquash1463Shoot41(p);
 case FusionSourceGraph313Event::PlantAttackZombie41:{if(GetNativePlantData(p)->kind==248)return Squalour248Attack41(p);if(GetNativePlantData(p)->kind!=1494)return SquashTail4Attack41(p);
  auto&s=GetNativePlantData(p)->sourceSquashTail4_41;if(s.ironAttackStarted1494_41)return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;std::vector<NativeSourceIronItem41>items;
  if(!CollectNativeSourceMagnetSquashIron1494_41(p,items))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;GetNativePlantData(p)->sourceSquashTail4_41.ironAttackStarted1494_41=true;int raw=0;
  if(!SquashTail4Attack41(p,&raw))return false;if(!SourceSquashBoardCurrent41(key)||items.empty())return true;LawnNet::NetPlaySourceSound284(key.app,83,.5f,1.f);
  return !SourceSquashBoardCurrent41(key)||LaunchNativeSourceMagnetSquashIron1494_41(key,raw,items);
 }
 case FusionSourceGraph313Event::PlantSquashDie41:if(GetNativePlantData(p)->kind==248)return Squalour248Die41(p);p->Die(0);return true;
 default:return false;
 }
}
}
bool IsNativeSourceSquashTail4_41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&SourceSquashTail4Kind41(d->kind)&&FusionUsesSource41Plant(d->kind);}
bool ReadNativeSourceSquashTail4Input41(const Plant*p,FusionSourceGraph313Parameters&input)
{const auto*d=GetNativePlantData(p);if(!IsNativeSourceSquashTail4_41(p))return false;if(d->sourceSquashTail4_41.superQueued)input.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantSuper41);return true;}
bool ConsumeNativeSourceSquashTail4Input41(Plant*p,FusionSourceGraph313TriggerMask mask)
{if(!IsNativeSourceSquashTail4_41(p))return false;auto*d=GetNativePlantData(p);if(mask&FusionSourceGraph313Trigger(FusionSourceGraph313Param::SquashLookLeft41))d->sourceAttack41.timeline.shootQueued=false;if(mask&FusionSourceGraph313Trigger(FusionSourceGraph313Param::SquashLookRight41))d->sourceAttack41.timeline.shoot2Queued=false;if(mask&FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantSuper41))d->sourceSquashTail4_41.superQueued=false;return true;}
bool InitializeNativeSourceSquashTail4_41(Plant*p)
{
 if(!IsNativeSourceSquashTail4_41(p))return false;auto*d=GetNativePlantData(p);float x=0,y=0;
 if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;d->sourceSquashTail4_41={};auto&s=d->sourceSquashTail4_41;s.ready=true;s.rootX=x;s.rootY=y;
 auto&a=d->sourceAttack41;(void)RandRangeFloat(.9f,1.1f);a.countdown=a.interval!=0?a.interval*RandRangeFloat(.2f,.8f):0; // Actual SetPlant current348 draw; interval0 skips attack RNG.
 a.timeline.ready=true;a.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->batchMode=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=0;d->damageStage=0;d->shootSeconds=-1;d->idleSeconds=0;d->productionTicks=d->pendingProductionTicks=0;
 p->mState=STATE_NOTREADY;p->mStateCountdown=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool UpdateNativeSourceSquashTail4_41(Plant*p)
{
 if(!IsNativeSourceSquashTail4_41(p))return false;if(!Host(p)||p->mDead)return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 auto*d=GetNativePlantData(p);if(!d->sourceSquashTail4_41.ready)return true;
 if(key.kind==1502||key.kind==1503)PruneNativeSourceGoldSquashShadows41(p);
 if(!d->sourceSquashTail4_41.invincible){float rx=0,ry=0;if(!GetNativeSourcePlantNodePoint(p,"",rx,ry))return true;d->sourceSquashTail4_41.rootX=rx;d->sourceSquashTail4_41.rootY=ry;}
 if(d->waterTargetId){auto*z=key.board->mZombies.DataArrayTryToGet(d->waterTargetToken);if(!z||z->mDead||z->mNetId!=d->waterTargetId){d->waterTargetId=0;d->waterTargetToken=0;p->mTargetZombieID=ZOMBIEID_NULL;}}
 SquashTail4Motion41(p);
 if(NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;
 bool shadows=false;for(const auto&ref:d->sourceSquashTail4_41.shadows)shadows|=ref.id!=0;
 if(!(key.board->mMainCounter&1)&&!NativeSourceSquashPumpkin1202Holds41(p)&&!d->sourceSquashTail4_41.invincible&&!d->sourceSquashTail4_41.summoning&&!shadows){
  float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return true;
  const float range=key.kind==1463?5.f:3.f,cx=x+.5f*float(kFusionBasePixelsX);float distance=(std::numeric_limits<float>::max)();Zombie*selected=nullptr;
  std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return true;
  for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);if(!z||z->mDead||!zd||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mRow!=p->mRow)continue;
   const int status=GetNativeFusionZombieStatus(z);if(!SourceSquash41SearchStatus(status)&&!(key.kind==1463&&status==10))continue;
   std::array<MiasmaPoint41,8>poly;uint8_t n=0;bool enabled=false,hit=false;if(!QueryNativeSourceRawRootCollider41(z,poly,n,enabled))return true;if(!enabled||n<3)continue;
   const float hx=range*.5f*float(kFusionBasePixelsX),hy=range*.5f*float(GetNativeFusionPixelsY(key.board));if(!FusionShulkBoxPolygon41(cx-hx,y-hy,cx+hx,y+hy,{poly.data(),n},hit)||!hit)continue;
   float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return true;if(std::abs(zx-x)<distance){distance=std::abs(zx-x);selected=z;}
  }
  if(selected){float tx=0,ty=0;if(!GetNativeSourceZombie269NodePoint(selected,"Shadow",tx,ty))return true;
   auto&s=d->sourceSquashTail4_41;s.invincible=true;s.targetTick=uint32_t(key.board->mMainCounter);s.originalTargetX=tx;
   d->waterTargetId=selected->mNetId;d->waterTargetToken=key.board->mZombies.DataArrayGetID(selected);p->mTargetZombieID=key.board->ZombieGetID(selected);p->mState=STATE_SQUASH_LOOK;
   if(tx>x)d->sourceAttack41.timeline.shoot2Queued=true;else d->sourceAttack41.timeline.shootQueued=true;
   if(key.kind!=248)LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(72,73)),.5f,1.f); // Own Squalour.Sound is actual RET.
  }
 }
 (void)AdvanceNativeSourcePlantGraph41(key,SourceSquashTail4Profile41(key.kind),.01f,true,SquashTail4Event41);return true;
}
bool NativeSourceSquashTail4Invincible41(const Plant*p)
{return IsNativeSourceSquashTail4_41(p)&&GetNativePlantData(p)->sourceSquashTail4_41.invincible;}
bool GetNativeSourceSquashTail4Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!IsNativeSourceSquashTail4_41(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceSquashTail4Profile41(d->kind);
 if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,true))return false;FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=clip.nativeTrack;const float rate=FusionSourceGraph313Rate(clip,FusionSourceGraph313Multiplier(clip,input));time=rate>0?float((double(loops)*clip.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}

bool CanActivateNativeSourceGoldSquash1503_41(const Plant*p)
{
 const auto*d=GetNativePlantData(p);return p&&d&&d->kind==1503&&FusionUsesSource41Plant(1503)&&!p->mDead&&p->mIsOnBoard&&!p->mIsAsleep&&!p->mSquished&&
  !NativePlantDisabled363(p)&&d->sourceSquashTail4_41.ready&&!d->sourceSquashTail4_41.invincible&&!d->sourceSquashTail4_41.summoning&&NativeSourcePlantFlashSkillReady41(p);
}
bool TryActivateNativeSourceGoldSquash1503_41(Plant*p)
{
 NativePlant41Key key;if(!CanActivateNativeSourceGoldSquash1503_41(p)||!Host(p)||!TryBindNativePlant41(p,key)||!NativeSourceDamage41WorldSupported(key.board)||
  !EnsureNativeWorldRemainder269Assets(key.board,NativeWorldRemainder269Family::GoldSquashShadow41,0)||!EnsureNativeSourceEffect269(key.board,69)||!LawnNet::NetSourceSound284Ready(key.app,66))return false;
 GetNativePlantData(p)->sourceSquashTail4_41.summoning=true;if(!SetNativeSourcePlantFlashCountDown41(p,15.f))return false;
 (void)RecoverNativeSourcePlant41(p,p->mPlantMaxHealth);p=ResolveNativeAttributePlant41(key);if(!p)return true;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 (void)SpawnNativeSourceEffect269(key.board,69,x,y-.75f*float(GetNativeFusionPixelsY(key.board)),p->mRenderOrder,true);
 if(!SourceSquashBoardCurrent41(key))return true;LawnNet::NetPlaySourceSound284(key.app,66,.5f,1.f);
 if((p=ResolveNativeAttributePlant41(key)))GetNativePlantData(p)->sourceSquashTail4_41.superQueued=true;
 return true;
}
