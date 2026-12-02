// Own1349/1413/1435/1436/1464 methods; Pumpkin's parent is exactly WallNut.
namespace {
bool SourceIcePumpkinBlocked41=false; // Actual static IcePumpkin.blocked; synchronous host call only.
Plant* SourcePumpkinAllocated41(const NativePlant41Key& key)
{
 NativePlant41Facts facts;return TryReadNativePlant41(key,facts)?key.board->mPlants.DataArrayTryToGet(key.fullUid):nullptr;
}
bool SourcePumpkinAuthority41(Plant*p,NativePlant41Key& key)
{
 const auto*d=GetNativePlantData(p);
 return p&&d&&FusionUsesSource41Plant(d->kind)&&SourcePumpkin41Kind(d->kind)&&TryBindNativePlant41(p,key)&&
  !key.app->NetIsClient()&&!p->mNetGhost&&!p->mDead&&NativeSourcePlantDamage41WorldSupported(key.board);
}
bool UpdateSourceIfvPumpkinPrefix41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=935)return false;
 NativePlant41Key key;
 if(!d->batchMode||!SourcePumpkinAuthority41(p,key)||key.board->mPaused||key.app->mGameScene!=SCENE_PLAYING)return false;
 p->Die(0);return true; // Own Update invokes virtual Die BEFORE Plant.Update, regardless of Active/held.
}
bool SourcePumpkinBeforeBite41(Plant*p,Zombie*z)
{
 const auto*d=GetNativePlantData(p);if(!d||!FusionUsesSource41Plant(d->kind)||(d->kind!=1413&&d->kind!=1436))return false;
 NativePlant41Key owner;NativePoisonRecipient41 target;
 if(!SourcePumpkinAuthority41(p,owner)||!z||z->mBoard!=owner.board||!CaptureNativePoisonRecipient41(z,target))return true;
 if(d->kind==1413){
  const int raw=SourceJalaPumpkinBiteDamage41(d->sourceAttack41.damage,d->sourceAttributeCount41,d->batchMode);
  if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly||!CanSetNativeSourceJalaed41(z)||
     !CanApplyNativeSourceTypedDamage41(z,4,raw,1413,false))return true;
  (void)ApplyNativeSourceTypedDamage41(z,4,raw,1413,false);
  // Source invokes virtual SetJalaed after TakeDamage, including its lethal tail.
  (void)SetNativeSourceJalaedAllocated41(target);return true;
 }
 // Own1436: virtual SetCold(4,level0,fromFreeze=false), then nonvirtual AddfreezeLevel(5,force0).
 (void)ApplyNativeColdSlowFor41(z,400,0,true);
 if((z=ResolveNativePoisonRecipient41(target)))(void)AddNativeColdLevel(z,5,0,true);
 return true; // Actual base OnEat returns false; the native caller still bites.
}
bool SourcePumpkinAttribute41(const NativePlant41Key& key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;
 if(key.kind==1435)return true; // Base AttributeEvent is RET; its .02 cooldown still advances.
 if(key.kind==1436){
  GetNativePlantData(p)->sourceAttribute41.remaining=5.f;
  if(GetNativePlantData(p)->sourceAttributeCount41>1)(void)TryActivateNativeSourcePumpkin41(p);
  return true;
 }
 if(key.kind!=1349)return false;
 // Actual Recover(50,type0,particle=true,continuous=false), not direct HP+=.
 (void)RecoverNativeSourcePlantTyped41(p,50,0);
 if(!(p=ResolveNativeAttributePlant41(key)))return true;
 auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;
 if(!c||!TryAssignSourceAttributeCountdown41(*c,3.f,next))return false;
 *c=next;return true;
}
}
bool TryNativeSourcePumpkinFreezeStorage41(Board*b,float x,float y,bool commit,bool& consumed)
{
 consumed=false;
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourcePlantDamage41WorldSupported(b)||
    !std::isfinite(x)||!std::isfinite(y))return false;
 if(SourceIcePumpkinBlocked41)return true;
 std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantListOrder41(b,plants))return false;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(b));
 for(auto key:plants)if(key.kind==1436&&FusionUsesSource41Plant(1436)){
  auto*p=ResolveNativeAttributePlant41(key);const auto*d=GetNativePlantData(p);if(!p||!d||d->sourceAttributeCount41>=3)continue;
  float sx=0,sy=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",sx,sy))return false;
  const float dx=(x-(sx+.5f*px))/px,dy=(y-sy)/py;
  if(std::sqrt(dx*dx+dy*dy)>1.5f)continue;
  consumed=true;if(!commit)return true;
  // Real PS85 only. An unavailable cosmetic binding never emits a substitute.
  (void)SpawnNativeSourceEffect269(b,85,sx,sy-.5f*py,p->mRenderOrder,true);
  if((p=SourcePumpkinAllocated41(key)))++GetNativePlantData(p)->sourceAttributeCount41;
  // The actual virtual26 tail updates text only, not ReplaceSprite.
  return true;
 }
 return true;
}
bool ReceiveNativeSourcePumpkinEnergy41(Plant*p,int value)
{
 NativePlant41Key key;if(!SourcePumpkinAuthority41(p,key)||key.kind!=1413)return false;
 auto*d=GetNativePlantData(p);
 d->sourceAttributeCount41=std::bit_cast<int32_t>(uint32_t(d->sourceAttributeCount41)+uint32_t(value));
 if(d->sourceAttributeCount41>1000000)d->sourceAttributeCount41=1000000;
 return true; // UpdateText observes this canonical value.
}
void NativeSourceJalaPumpkinDeath41(Plant*p,Zombie*z)
{
 NativePlant41Key key;if(!SourcePumpkinAuthority41(p,key)||key.kind!=1413||!z||z->mBoard!=key.board||z->mRow!=p->mRow)return;
 const auto*action=GetNativeZombieActionData(z);if(!action||!action->jalaedOnDeath)return;
 auto*d=GetNativePlantData(p);
 // Event2 does not use EatEnergy's million cap. Preserve unchecked I32 addition.
 d->sourceAttributeCount41=std::bit_cast<int32_t>(uint32_t(d->sourceAttributeCount41)+60u);
}
void NativeSourceThreePumpkinDamage41(Plant*p,Zombie*z,int report,int64_t resolvedDamage)
{
 NativePlant41Key key;if(!SourcePumpkinAuthority41(p,key)||key.kind!=1435||report==1435||!z||z->mBoard!=key.board||
    GetNativePlantData(p)->sourceAttribute41.remaining!=0.f||std::abs(z->mRow-p->mRow)>1)return;
 float x=0,y=0;if(!QueryNativeSourceZombieColliderCenter41(z,x,y))return;
 const int row=z->mRow,raw=SourceThreePumpkinDamage41(resolvedDamage,report);
 auto*b=key.board;if(raw<0||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize||!EnsureNativeProjectileVisuals(b,0))return;
 NativeProjectileData shot;shot.kind=0;shot.damage=raw;
 if(!PrepareNativeProjectileSource41(shot,1435,2)||!NativeProjectileMetadataValid(shot,PROJECTILE_PEA,MOTION_THREEPEATER))return;
 auto*q=b->AddProjectile(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,PROJECTILE_PEA);
 if(!q)return;
 q->mMotionType=MOTION_THREEPEATER;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mShadowY=y;
 q->mVelX=6.f*float(kFusionBasePixelsX)*.01f;q->mVelY=q->mVelZ=q->mAccZ=0;q->mRotation=q->mRotationSpeed=0;
 q->mDamageRangeFlags=1;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!PrepareNativeProjectileSource41(shot,1435,2,q->mProjectileAge)||!AttachNativeProjectile(b,q,shot)){q->Die();return;}
 // Exact post-factory write; do not suppress a nested event with an early cooldown.
 if((p=SourcePumpkinAllocated41(key)))GetNativePlantData(p)->sourceAttribute41.remaining=.02f;
}
bool TryActivateNativeSourcePumpkin41(Plant*p)
{
 NativePlant41Key key;if(!SourcePumpkinAuthority41(p,key)||!SourcePumpkin41ClickKind(key.kind))return false;
 auto*d=GetNativePlantData(p);
 if(key.kind==1413){
  const int raw=d->sourceAttributeCount41;if(raw<1800)return true; // Own OnClicked always returns true.
  if(!CanApplyNativeSourceJala41(key.board,p->mRow,raw,1413,nullptr,false))return false;
  (void)ApplyNativeSourceJala41(key.board,p->mRow,raw,1413,nullptr,false);
  if((p=SourcePumpkinAllocated41(key)))GetNativePlantData(p)->sourceAttributeCount41=0;
  return true;
 }
 if(d->sourceAttributeCount41<=0)return false;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 y-=.5f*float(GetNativeFusionPixelsY(key.board));
 // Source deliberately bypasses every Pumpkin storage receiver during its release.
 // This is a set-true / set-false static flag, not a nesting-depth/provenance field.
 SourceIcePumpkinBlocked41=true;
 struct Unblock{~Unblock(){SourceIcePumpkinBlocked41=false;}}unblock;
 if(!CanApplyNativeSourceGlobalFreeze41(key.board,x,y,400))return false;
 (void)ApplyNativeSourceGlobalFreeze41(key.board,x,y,400);
 SourceIcePumpkinBlocked41=false;
 if((p=SourcePumpkinAllocated41(key)))--GetNativePlantData(p)->sourceAttributeCount41;
 return true;
}
bool NativeSourcePumpkinCrashed41(Plant* p)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1464||!FusionUsesSource41Plant(1464))return false;
 // CaltropPumpkin overrides Crashed. It does not enter base's generic
 // Invincible/component-destruction path. Ordinary TravelRogue protection=false.
 if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return true;
 if(d->crushFlags366&1)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 GetNativePlantData(p)->crushFlags366|=1;
 ApplyNativeSourcePlantDamage(p,500,0);
 // FlashOnce first checks actual isDead. It writes only flashTime=.2;
 // the existing native20-tick visual mirror is separate from FlashCountDown.
 if((p=ResolveNativeAttributePlant41(key)))p->mEatenFlashCountdown=20;
 return true;
}

void NativeSourcePumpkinAfterMix41(Plant*p,uint16_t oldParent)
{
 NativePlant41Key key;if(!SourcePumpkinAuthority41(p,key))return;
 auto*d=GetNativePlantData(p);
 if(key.kind==1327)d->sourcePumpkinSupplyTimer41=5.f; // CheckMix overrides Awake40 on the NEW result only.
 if(key.kind==935&&oldParent==935)d->batchMode=1; // Actual IFVPumpkin.temp=true; OLD935 + used23 -> NEW935.
}
void NativeSourceIfvPumpkinDeathMust41(Plant*p,int reason)
{
 const auto*d=GetNativePlantData(p);NativePlant41Key key;
 if(reason==255||!p||!d||d->kind!=935||!FusionUsesSource41Plant(935)||!d->batchMode||
    p->mNetGhost||!TryBindNativePlant41(p,key)||key.app->NetIsClient()||!NativeSourcePlantDamage41WorldSupported(key.board))return;
 // Called once after native firstRemoval/mDead and source list removal. The
 // genuine source slot54 runs for every reason, including9/10/13. Keep temp
 // unchanged; it is an actual source field, not a consumed callback marker.
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||!SourcePumpkinAllocated41(key))return;
 (void)CreateNativeDroppedCard269(key.board,976,0,x,y,true); // Actual Lawnf.SetDroppedCard(Shadow,976,cost0).
}
