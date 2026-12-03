// Real PopCorn/CannonExplodeSplat MonoBehaviour, independent of bullet/plant
// destruction. Its existing full-generation AUX key owns all motion and removal.
Projectile* CreateNativeSourceCannonExplodeSplat41(Board*b,int row,float x,float y,int raw,int report){
 if(!b||!Host(b)||!NativeSourceDamage41WorldSupported(b)||row<0||row>=GetNativeFusionRowCount(b)||raw<0||report< -1||!std::isfinite(x+y)||
  !EnsureNativeWorldRemainder269Assets(b,NativeWorldRemainder269Family::CannonExplodeSplat41,0))return nullptr;
 const uint8_t variant=uint8_t(Sexy::Rand(3)); // Actual Awake child activation precedes launch fields.
 auto*p=CreateNativeAuxiliary269Carrier(b,row,x,y);if(!p)return nullptr;auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return nullptr;}
 *s={};s->family=NativeWorldRemainder269Family::CannonExplodeSplat41;s->instanceToken=b->mProjectiles.DataArrayGetID(p);s->cannonExplodeSplat41={true,raw,report,variant,RandRangeFloat(-2,2),RandRangeFloat(2,5)};
 p->mPosZ=p->mVelX=p->mVelY=p->mVelZ=p->mAccZ=p->mRotation=p->mRotationSpeed=0;return p;
}
bool UpdateNativeSourceCannonExplodeSplat41(Projectile*p){
 const auto*old=GetNativeWorldRemainder269AuxState(p);if(!old||old->family!=NativeWorldRemainder269Family::CannonExplodeSplat41)return false;
 if(!Host(p->mBoard)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 auto*b=p->mBoard;auto*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 const auto same=[&]{const auto*c=app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial?GetNativeContext(b):nullptr;return c&&c->epoch==epoch&&!c->adventureTeardown;};
 auto*s=EditNativeWorldRemainder269AuxState(p);s->ageTicks=p->mProjectileAge;auto&state=s->cannonExplodeSplat41;
 if(!(b->mMainCounter&1)){
  // FixedUpdate rotation -= velocity.x (degrees per callback), then genuine
  // Rigidbody2D gravity/integration at source fixedDeltaTime .02.
  p->mRotation-=state.velocityX*.017453292519943295f;
  state.velocityY-=9.81f*.02f;
  p->mPosX+=state.velocityX*.02f*float(kFusionBasePixelsX);
  p->mPosY-=state.velocityY*.02f*float(GetNativeFusionPixelsY(b));
  p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 }
 const float x=p->mPosX+20,y=p->mPosY+20;
 const float ground=b->StageHasRoof()?GetNativeFusionRoofRowY350(b,x,p->mRow)+50.f:float(b->GridToPixelY(0,p->mRow)+50);
 if(state.velocityY>=0||y<=ground-.5f*float(GetNativeFusionPixelsY(b)))return true;
 const auto captured=state;const int row=p->mRow;
 // Source destroys its own GameObject before CreateCherryExplode; the blast
 // remains ownerless and cannot be cancelled by this Mono's removal.
 p->Die();if(same())(void)ApplyNativeSourceCherry269ExplosionAt(b,x,y,row,2,captured.report,captured.damage,true);return true;
}
