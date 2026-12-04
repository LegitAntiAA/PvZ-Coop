// Bullet_lunarEssence: own InitData maxHitCount999999, own HitZombie RET.
// Slot18 deliberately continues on the same allocated instance after base Die.
namespace {
bool LunarEssence247Host41(const Projectile*p)
{return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&NativeSourceDamage41WorldSupported(p->mBoard);}
int LunarEssence247Column41(const Projectile*p)
{
 const float x=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/float(kFusionBasePixelsX)-4.8f;
 const float value=(x+5.6f)/1.35f; // GetColumnFromX8847B0: CVTTSS2SI, not round/clamp.
 return value>=-2147483648.f&&value<2147483648.f?int(value):INT32_MIN;
}
}
bool IsNativeSourceLunarEssence247_41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return p&&d&&d->sourceRevision41&&d->kind==247&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);}
Projectile*CreateNativeSourceLunarEssence247_41(Board*b,int row,float x,float y,int raw,uint8_t way)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||row<0||row>=GetNativeFusionRowCount(b)||
  !std::isfinite(x)||!std::isfinite(y)||raw<0||(way!=0&&way!=2&&way!=5&&way!=6&&way!=8)||!b->mProjectiles.mBlock||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return nullptr;
 NativeProjectileData data;data.kind=247;data.damage=raw;
 if(!PrepareNativeProjectileSource41(data,-1,way))return nullptr;data.sourceCapturedAttack41=true;data.sourcePierceMaxHits41=999999;
 data.specialType=way==5?2:way==6?9:0;
 const auto motion=NativeProjectileMetadataMotion(data);
 if(!NativeProjectileMetadataValid(data,PROJECTILE_PEA,motion)||!EnsureNativeProjectileVisuals(b,247))return nullptr;
 auto*p=AllocateNativeSourceBulletCarrier41(b,int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,PROJECTILE_PEA);if(!p)return nullptr;
 p->mMotionType=motion;if(!AttachNativeProjectile(b,p,data)){p->Die();return nullptr;}
 p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=0;p->mShadowY=y;p->mVelX=p->mVelY=p->mVelZ=p->mAccZ=0;
 p->mNumPierced=p->mProjectileAge=0;p->mRotation=p->mRotationSpeed=0;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 return p; // Actual InitData zeroes velocity; the SetBullet caller owns SetSpeed.
}
bool CanInvokeNativeSourceLunarEssence247Land41(const Projectile*p)
{
 if(!IsNativeSourceLunarEssence247_41(p)||!LunarEssence247Host41(p)||p->mDead||!EnsureNativeSourceEffect269(p->mBoard,24))return false;
 for(uint16_t sound:{0,1,2})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return false;
 return true;
}
bool InvokeNativeSourceLunarEssence247Land41(Projectile*p)
{
 if(!CanInvokeNativeSourceLunarEssence247Land41(p))return false;
 SourcePhysicalBulletKey41 key(p);
 // Literal base HitLandAEA010, including its sole RNG draw and Die FIRST.
 p->mNumPierced=GetNativeProjectileData(p)->sourcePierceMaxHits41;
 LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 if((p=key.P()))p->Die();if(!(p=key.Allocated()))return true;
 const int row=p->mRow,col=LunarEssence247Column41(p);
 std::vector<NativePlant41Key>plants;if(!CaptureNativeSourcePlantListOrder41(key.b,plants))return true;
 // Get1x1Plants reads current grid membership and drops Unity-null entries.
 // Source passes (currentRow, computedColumn) to Get1x1Plants(column,row).
 if(row>=0&&row<key.b->GetColumnCount()&&col>=0&&col<GetNativeFusionRowCount(key.b))for(const auto&ref:plants){
  if(!key.Allocated())return true;auto*q=ResolveNativeAttributePlant41(ref);
  if(q&&q->mPlantCol==row&&q->mRow==col)(void)SetNativeSourcePlantTimer41(q,3,5.f);
 }
 p=key.Allocated();if(!p)return true;
 const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20-.7f*float(GetNativeFusionPixelsY(key.b));
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(key.b));
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.b,order))return true;
 std::vector<NativePoisonRecipient41>victims;
 for(auto uid:order){auto*z=key.b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>polygon;uint8_t n=0;bool enabled=false,hit=false;
  if(!QueryNativeSourceRawRootCollider41(z,polygon,n,enabled))return true;if(!enabled||n<3)continue;
  for(uint8_t i=0;i<n;++i)polygon[i]={(polygon[i].x-x)/px,(polygon[i].y-y)/py};
  if(!TryMiasmaCirclePolygon41(0,0,2,{polygon.data(),n},hit))return true;if(!hit)continue;
  NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref)||(!SourceCaltrop41Boss(d->kind)&&!CanRetireNativeSourceZombie313(z,1)))return true;victims.push_back(ref);
 }
 for(const auto&ref:victims){p=key.Allocated();if(!p)return true;auto*z=ResolveNativePoisonRecipient41(ref);const auto*d=GetNativeSourceZombieData(z);if(!z||!d||SourceCaltrop41Boss(d->kind))continue;
  // CurrentAllHealth = current body B0 + first C0 + second C8. No team/row/HP gate.
  const int64_t health=int64_t(d->health)+int64_t(z->mHelmHealth)+int64_t(z->mShieldHealth);
  ReportNativeSourceDamageReporter41(key.b,GetNativeProjectileData(p)->sourceFromType41,health);
  if(!key.Allocated())return true;if((z=ResolveNativePoisonRecipient41(ref)))(void)RetireNativeSourceZombie313(z,1);
 }
 if((p=key.Allocated()))(void)SpawnNativeSourceEffect269(key.b,24,p->mPosX+20,p->mPosY+p->mPosZ+20-.7f*py,Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,p->mRow,1),true);
 return true;
}
bool ImpactNativeSourceLunarEssence247_41(Projectile*p,Zombie*z)
{
 if(!IsNativeSourceLunarEssence247_41(p))return false;if(!LunarEssence247Host41(p)||p->mDead)return true;
 if(!z)return InvokeNativeSourceLunarEssence247Land41(p);
 // Native contact adapter performs base CheckZombie's count around the own RET.
 if(!(p->mBoard->mMainCounter&1)){++p->mNumPierced;if(p->mNumPierced>=GetNativeProjectileData(p)->sourcePierceMaxHits41)p->Die();}
 return true;
}
bool MoveNativeSourceLunarEssence247_41(Projectile*p)
{
 if(!IsNativeSourceLunarEssence247_41(p))return false;
 if(NativeSourceProjectileUsesRuntimePhysical41(p))return MoveNativeSourceRuntimePhysical41(p);
 const auto*d=GetNativeProjectileData(p);if(d->sourceMovingWay41!=8)return true;
 if(!LunarEssence247Host41(p)||p->mDead||p->mBoard->mPaused||p->mBoard->mTimeStopCounter||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 float age=0;bool expired=false;if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(8,age,expired))return true;
 const float sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/float(kFusionBasePixelsX)-4.8f;
 if(expired||sx< -10.f||sx>1.35f*(p->mBoard->GetColumnCount()-1)-4.8f+3.35f){p->Die();return true;}
 if(p->mBoard->mMainCounter&1)return true;SourcePhysicalBulletKey41 key(p);
 p->mShadowY=NativeSourceLobberShadowY41(p->mBoard,p->mPosX+20,p->mRow);
 if(p->mVelY>0&&p->mPosY+20>p->mShadowY-.5f*float(GetNativeFusionPixelsY(p->mBoard))){NativeSourceThrowLandEvent17Scope41 landed(p);(void)InvokeNativeSourceLunarEssence247Land41(p);return true;}
 p->mVelY+=p->mAccZ*2;p->mPosX+=p->mVelX*2;p->mPosY+=p->mVelY*2;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 if(key.P())(void)SourcePhysicalBulletCollision41(p);return true;
}
