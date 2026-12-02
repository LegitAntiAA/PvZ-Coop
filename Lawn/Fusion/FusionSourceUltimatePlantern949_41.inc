// Source949 ordinary-world closure. OnSuperCharge25/Shrink42 has explicit
// callers only in the TravelAdvanced3007 transfer path; that world is closed.
namespace {
bool UltimatePlantern949Pulse41(const NativePlant41Key&owner)
{
 auto*p=ResolveNativeAttributePlant41(owner);if(!p)return true;float x=0,y=0;int light=0;
 if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||!GetNativeSourcePlantLight31641(p,light))return false;
 y-=.5f*float(GetNativeFusionPixelsY(owner.board));
 const uint32_t bits=uint32_t(GetNativePlantData(p)->sourceAttack41.damage)*(uint32_t(light)+1u);
 const int raw=bits&0x80000000u?int(int64_t(bits)-0x100000000LL):int(bits);
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(owner.board,order))return false;std::vector<NativePoisonRecipient41> targets;
 for(auto uid:order){auto*z=owner.board->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);
  if(!z||!zd||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mMindControlled||std::abs(z->mRow-p->mRow)>1||GetNativeFusionZombieStatus(z)==12)continue;
  std::array<MiasmaPoint41,8> shape;uint8_t count=0;bool enabled=false;
  if(!QueryNativeSourceRawRootCollider41(z,shape,count,enabled))return false;if(!enabled||count<3)continue;
  for(unsigned i=0;i<count;++i){shape[i].x=(shape[i].x-x)/float(kFusionBasePixelsX);shape[i].y=(shape[i].y-y)/float(GetNativeFusionPixelsY(owner.board));}
  bool hit=false;if(!TryMiasmaCirclePolygon41(0,0,2.5,{shape.data(),count},hit))return false;if(!hit)continue;
  NativePoisonRecipient41 victim;if(!CaptureNativePoisonRecipient41(z,victim)||!CanApplyNativeSourceTypedDamage41(z,14,raw,949,true))return false;
  targets.push_back(victim);
 }
 bool any=false;for(const auto&victim:targets){if(!ResolveNativeAttributePlant41(owner))return true;auto*z=ResolveNativePoisonRecipient41(victim);if(!z)continue;
  (void)AddNativeColdLevel(z,30,0);if(!ResolveNativeAttributePlant41(owner))return true;
  if((z=ResolveNativePoisonRecipient41(victim)))(void)ApplyNativeColdSlowFor41(z,1500,1);
  if(!ResolveNativeAttributePlant41(owner))return true;
  if((z=ResolveNativePoisonRecipient41(victim)))(void)ApplyNativeSourceTypedDamage41(z,14,raw,949,true);any=true;
 }
 if(!(p=ResolveNativeAttributePlant41(owner)))return true;
 if(any)LawnNet::NetPlaySourceSound284(owner.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 // Actual Particle85 is a pure presentation tail, without another FX alias.
 SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(GetNativePlantData(p)->sourceAttribute41,3.f,next))return false;
 GetNativePlantData(p)->sourceAttribute41=next;return true;
}
}
bool UpdateNativeSourceLanternController41(Plant*p)
{
 if(!IsNativeSourceLanternController41(p))return false;if(!Host(p)||!SourcePlantLight316Kind41(GetNativePlantData(p)->kind)||
  p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(key.kind==949)(void)AdvanceNativeAttributeClock41(p,.01f,UltimatePlantern949Pulse41);
 if((p=ResolveNativeAttributePlant41(key))&&!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished)
  (void)UpdateNativeSeaLantern267Phase(p);return true;
}
void NativeSourceUltimatePlantern949Removing41(Plant*p,int reason)
{
 const auto*d=GetNativePlantData(p);if(!p||!d||d->kind!=949||!FusionUsesSource41Plant(949)||reason==2||!p->mApp||
  p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||p->mNetGhost||!NativeSourceDamage41WorldSupported(p->mBoard))return;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return;
 y-=.5f*float(GetNativeFusionPixelsY(key.board));(void)ApplyNativeSourceGlobalFreeze41(key.board,x,y,400);
 if(key.app->mBoard!=key.board||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial||!GetNativeContext(key.board)||GetNativeContext(key.board)->epoch!=key.epoch)return;
 // Source DelayAction10s closes over Board, surviving this actor's death.
 // Existing per-unit native light leases are the authoritative +10/-10 sum.
 for(unsigned i=0;i<10;++i)if(!AddNativeFireLight(key.board,1000))break;
}
