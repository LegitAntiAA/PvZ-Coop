// Actual SubMelon MonoBehaviour, not Bullet187/73. Only the real187 factory
// writes these constant report964/isDoublefalse instances in the supported world.
namespace SubMelonNative41 {
struct Key {Board*b;LawnApp*app;uint64_t serial;uint32_t epoch,uid,token;uint16_t net;
 explicit Key(Projectile*p):b(p->mBoard),app(p->mApp),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),uid(b->mProjectiles.DataArrayGetID(p)),token(GetNativeWorldRemainder269AuxState(p)->instanceToken),net(p->mNetId){}
 bool Same()const{const auto*c=app&&app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial?GetNativeContext(b):nullptr;return serial&&c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile*P()const{if(!Same())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);const auto*s=GetNativeWorldRemainder269AuxState(p);return p&&!p->mDead&&p->mNetId==net&&s&&s->instanceToken==token&&s->family==NativeWorldRemainder269Family::SubMelon41?p:nullptr;}
};
bool Land(Board*b,float x,int row,float&y){float sy=0;const float sx=(x-b->GetCellCenterX(0,0))/float(kFusionBasePixelsX)-4.8f;if(!NativeSourceRowLandY313(b,sx,row,sy))return false;y=float(b->GridToPixelY(0,0)+50)+(2.3f-sy)*float(GetNativeFusionPixelsY(b));return true;}
bool Start(const Key&key){
 auto*p=key.P();if(!p)return true;auto*s=EditNativeWorldRemainder269AuxState(p);std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.b,order))return false;
 std::vector<NativePoisonRecipient41>all,nearby;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(key.b));
 for(auto uid:order){auto*z=key.b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||!d||z->mMindControlled||d->beforeDying||GetNativeFusionZombieStatus(z)==1)continue;
  float x=0,y=0;bool enabled=false;if(!QueryNativeSourceZombieColCenter41(z,x,y,enabled))return false;if(!enabled)continue;
  NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref))return false;all.push_back(ref);const float dx=(x-s->targetX)/px,dy=(y-s->targetY)/py;if(std::sqrt(dx*dx+dy*dy)<1.5f)nearby.push_back(ref);
 }
 if(all.empty()){s->targetX=p->mPosX+20;if(!Land(key.b,s->targetX,p->mRow,s->targetY))return false;}
 else {const int draw=RandRangeInt(0,2);const auto&list=(draw!=0||s->subMelon41.doom)&&!nearby.empty()?nearby:all;auto*z=ResolveNativePoisonRecipient41(list[RandRangeInt(0,int(list.size())-1)]);float x=0,y=0;if(!z||!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;s->targetX=x;s->targetY=y;p->mRow=z->mRow;}
 s->ready=true;return true; // Actual TravelUltimate14 damage*4 is absent in this ordinary world.
}
bool Die(const Key&key){
 auto*p=key.P();if(!p)return true;const auto state=*GetNativeWorldRemainder269AuxState(p);const float x=p->mPosX+20,y=p->mPosY+20;
 if(state.subMelon41.doom){if(!ApplyNativeSourceIceDoomNoPit41(key.b,x,y,p->mRow,state.subMelon41.damage,964))return false;}
 else {
  std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.b,order))return false;std::vector<NativePoisonRecipient41>hits;
  for(auto uid:order){auto*z=key.b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
   std::array<MiasmaPoint41,8>poly;uint8_t n=0;bool enabled=false,hit=false;if(!QueryNativeSourceRawRootCollider41(z,poly,n,enabled))return false;if(!enabled||n<3)continue;
   for(unsigned i=0;i<n;++i){poly[i].x=(poly[i].x-x)/kFusionBasePixelsX;poly[i].y=(poly[i].y-y)/GetNativeFusionPixelsY(key.b);}
   if(!TryMiasmaCirclePolygon41(0,0,2,{poly.data(),n},hit))return false;if(hit){NativePoisonRecipient41 ref;if(CaptureNativePoisonRecipient41(z,ref))hits.push_back(ref);}
  }
  (void)SpawnNativeSourceEffect269(key.b,129,x,y,Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,p->mRow,0),true);if(!key.Same())return true;
  key.b->ShakeBoard(3,-4);LawnNet::NetPlaySourceSound284(key.app,41,.5f,1.f); // Only actual PS129; unbound resource remains a cosmetic tail.
  for(const auto&ref:hits){if(!key.Same())return true;auto*z=ResolveNativePoisonRecipient41(ref);if(!z||z->mMindControlled)continue;
   (void)ApplyNativeSourceCharred315(z,state.subMelon41.damage,964);if(!key.Same())return true;
   (void)ApplyNativeColdFreezeAllocated41(ref,400,0);if(!key.Same())return true;
   z=ResolveNativePoisonRecipient41(ref);auto*d=GetNativeSourceZombieData(z);if(d&&d->originSpeed>.9f)d->originSpeed-=.005f;
  }
 }
 if((p=key.P()))p->Die();return true;
}
}
bool CreateNativeSourceSubMelon187_41(Projectile*parent){
 const auto*d=GetNativeProjectileData(parent);if(!d||!d->sourceRevision41||d->kind!=187||d->sourceFromType41!=964||!Host(parent->mBoard)||parent->mDead||!NativeSourceDamage41WorldSupported(parent->mBoard))return false;
 auto*b=parent->mBoard;auto*app=parent->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;const auto uid=b->mProjectiles.DataArrayGetID(parent);const auto net=parent->mNetId;const int raw=d->damage,row=parent->mRow;const float x=parent->mPosX+20,y=parent->mPosY+parent->mPosZ+20,tx=parent->mCobTargetX,ty=parent->mShadowY;
 for(int i=0;i<10;++i){const float sx=x+RandRangeFloat(-3,3)*float(kFusionBasePixelsX),sy=y-RandRangeFloat(0,6)*float(GetNativeFusionPixelsY(b));
  if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
  if(!EnsureNativeWorldRemainder269Assets(b,NativeWorldRemainder269Family::SubMelon41,0))return false;auto*p=CreateNativeAuxiliary269Carrier(b,row,sx,sy);if(!p)continue;
  auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();continue;}s->family=NativeWorldRemainder269Family::SubMelon41;s->instanceToken=b->mProjectiles.DataArrayGetID(p);s->subMelon41.damage=raw;s->subMelon41.doom=i==0;s->targetX=tx;s->targetY=ty;p->mRotation=p->mRotationSpeed=0;
 }
 if(app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch)if(auto*p=b->mProjectiles.DataArrayTryToGet(uid);p&&!p->mDead){const auto*live=GetNativeProjectileData(p);if(live&&live->kind==187&&live->sourceRevision41&&live->sourceFromType41==964&&p->mNetId==net)p->Die();}return true;
}
bool UpdateNativeSourceSubMelon41(Projectile*p){
 using namespace SubMelonNative41;const auto*before=GetNativeWorldRemainder269AuxState(p);if(!before||before->family!=NativeWorldRemainder269Family::SubMelon41)return false;
 if(!Host(p->mBoard)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;Key key(p);auto*s=EditNativeWorldRemainder269AuxState(p);s->ageTicks=p->mProjectileAge;if(!s->ready&&!Start(key))return true;
 if(!(p=key.P()))return true;s=EditNativeWorldRemainder269AuxState(p);const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(key.b));const float dx=(s->targetX-p->mPosX-20)/px,dy=(s->targetY-p->mPosY-20)/py,distance=std::sqrt(dx*dx+dy*dy),move=(std::min)(.1f,distance);
 float ux=0,uy=0;if(distance>1e-5f){ux=dx/distance;uy=dy/distance;}p->mRotation=std::atan2(-uy,ux)-1.5707963267948966f;
 p->mPosX+=ux*move*px;p->mPosY+=uy*move*py;p->mPosZ=0;
 const float rx=(s->targetX-p->mPosX-20)/px,ry=(s->targetY-p->mPosY-20)/py;if(std::sqrt(rx*rx+ry*ry)<.1f){(void)Die(key);return true;}
 const double age=double(p->mProjectileAge)*.01,delta=(SourceSubMelon41RootY(age)-SourceSubMelon41RootY((std::max)(0.,age-.01)))*.3;
 p->mPosX+=float(ux*delta*px);p->mPosY+=float(uy*delta*py);p->mX=int(p->mPosX);p->mY=int(p->mPosY);p->mShadowY=p->mPosY+20;return true;
}
