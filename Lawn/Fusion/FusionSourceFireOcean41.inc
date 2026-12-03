// Actual Particle106/FireOcean: persistent BoxCollider2D + typed damage, not cosmetic PS.
Projectile* CreateNativeSourceFireOcean41(Board*b,int row,float x,float y,int raw,int report,int shootingLevel)
{
 if(!b||!Host(b)||!NativeSourceDamage41WorldSupported(b)||raw<0||report< -1||!std::isfinite(x+y)||row<0||row>=GetNativeFusionRowCount(b))return nullptr;
 for(uint16_t sound:{uint16_t(59),uint16_t(60)})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return nullptr;
 auto*p=CreateNativeAuxiliary269Carrier(b,row,x,y);if(!p)return nullptr;auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return nullptr;}
 *s={};s->family=NativeWorldRemainder269Family::FireOcean41;s->instanceToken=b->mProjectiles.DataArrayGetID(p);
 s->fireOcean41={true,raw,report,3.f+float(shootingLevel),.5f};p->mRotation=p->mRotationSpeed=0;p->mPosZ=p->mVelX=p->mVelY=p->mVelZ=p->mAccZ=0;return p;
}
bool UpdateNativeSourceFireOcean41(Projectile*p)
{
 const auto*old=GetNativeWorldRemainder269AuxState(p);if(!old||old->family!=NativeWorldRemainder269Family::FireOcean41)return false;
 if(!Host(p->mBoard)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 Board*b=p->mBoard;LawnApp*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 const auto uid=b->mProjectiles.DataArrayGetID(p);const auto net=p->mNetId;const auto token=old->instanceToken;
 const auto same=[&](){const auto*c=app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial?GetNativeContext(b):nullptr;return c&&c->epoch==epoch&&!c->adventureTeardown;};
 const auto live=[&]()->Projectile*{if(!same())return nullptr;auto*q=b->mProjectiles.DataArrayTryToGet(uid);const auto*s=GetNativeWorldRemainder269AuxState(q);return q&&!q->mDead&&q->mNetId==net&&s&&s->instanceToken==token?q:nullptr;};
 auto*s=EditNativeWorldRemainder269AuxState(p);s->ageTicks=p->mProjectileAge;s->fireOcean41.remaining-=.01f;
 if(s->fireOcean41.remaining<0){p->Die();return true;}
 if(s->fireOcean41.remaining<1)s->fireOcean41.soundRemaining=10; // Actual emission-off tail; pure PS renderer deferred.
 s->fireOcean41.soundRemaining-=.01f;
 if(s->fireOcean41.soundRemaining<0){s->fireOcean41.soundRemaining=.5f;LawnNet::NetPlaySourceSound284(app,uint16_t(59+Sexy::Rand(2)),.5f,1.f);}
 if(!(p=live()))return true;s=EditNativeWorldRemainder269AuxState(p);if((b->mMainCounter&1)||s->fireOcean41.remaining<1)return true;
 const auto state=s->fireOcean41;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(b)),x=p->mPosX+20,y=p->mPosY+20;
 const GeneratedKernel41Rect area={x+(-.05151844-2.1334057/2)*px,y-(.67832613+1.7727766/2)*py,x+(-.05151844+2.1334057/2)*px,y-(.67832613-1.7727766/2)*py};
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(b,order))return true;std::vector<NativePoisonRecipient41> targets;
 for(auto id:order){auto*z=b->mZombies.DataArrayTryToGet(id);if(!z||z->mRow!=p->mRow||z->mMindControlled||!SourceFireOcean41Status(GetNativeFusionZombieStatus(z)))continue;
  std::array<MiasmaPoint41,8> polygon{};uint8_t count=0;bool enabled=false;if(!GetNativeContext(b)->zombieVisuals||!GetNativeContext(b)->zombieVisuals->MiasmaRootCollider41(z,polygon,count,enabled,true)||!enabled)continue;
  NativePoisonRecipient41 ref;if(GeneratedKernel41Touches(area,std::span<const MiasmaPoint41>(polygon.data(),count))&&CaptureNativePoisonRecipient41(z,ref))targets.push_back(ref);
 }
 for(const auto&ref:targets){if(!live())return true;auto*z=ResolveNativePoisonRecipient41(ref);if(!z)continue;
  if(ApplyNativeSourceTypedDamage41(z,1,state.damage,state.report,true)&&same())(void)WarmNativeSourceZombieAllocated41(ref);
 }
 return true;
}
