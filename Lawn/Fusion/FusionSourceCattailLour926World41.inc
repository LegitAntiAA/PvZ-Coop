// Source926 Supply5C14A0 and async5CF530. Owner Destroy token, not Board-only.
namespace {
Plant* Lour926Owner41(Board*b,NativeWorldRemainder269Reference ref){auto*c=GetNativeContext(b);if(!c||!ref.id||!ref.token)return nullptr;for(auto&[uid,d]:c->plants){if(d.kind!=926||d.instanceToken!=ref.token)continue;auto*p=b->mPlants.DataArrayTryToGet(uid);if(p&&!p->mDead&&p->mNetId==ref.id)return p;}return nullptr;}
void RetireLourFly926_41(Projectile*p){auto*s=EditNativeWorldRemainder269AuxState(p);if(!s||!s->lourFly926_41.ready)return;const auto parent=s->parent;s->lourFly926_41.ready=false;if(auto*owner=Lour926Owner41(p->mBoard,parent)){auto&n=GetNativePlantData(owner)->sourceCattailLourCount926_41;if(n>0)--n;}p->Die();}
}
bool SupplyNativeSourceCattailLour926_41(Plant*p,bool onion){
 const auto*d=GetNativePlantData(p);if(!p||!d||d->kind!=926||!FusionUsesSource41Plant(926)||!Host(p)||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return false;
 if(d->sourceCattailLourCount926_41>100)return true;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"FlyPos",x,y)||!EnsureNativeWorldRemainder269Assets(p->mBoard,NativeWorldRemainder269Family::CattailLourFly41,0))return false;
 const auto parent=Ref(p);auto*q=CreateNativeAuxiliary269Carrier(p->mBoard,p->mRow,x,BoardY(p->mBoard,4));if(!q)return false;
 auto*s=EditNativeWorldRemainder269AuxState(q,true);if(!s){q->Die();return false;}*s={};s->family=NativeWorldRemainder269Family::CattailLourFly41;s->instanceToken=p->mBoard->mProjectiles.DataArrayGetID(q);s->parent=parent;
 s->lourFly926_41={true,onion,5,0,0,RandRangeFloat(-.1f,.1f),RandRangeFloat(-.1f,.1f)};++GetNativePlantData(p)->sourceCattailLourCount926_41;
 q->mRotation=q->mRotationSpeed=q->mVelX=q->mVelY=q->mVelZ=q->mPosZ=q->mAccZ=0;q->mRenderOrder=Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,p->mRow,-1000);
 // Async MoveNext runs synchronously up to its first Yield.
 return UpdateNativeSourceCattailLourFly926_41(q);
}
bool UpdateNativeSourceCattailLourFly926_41(Projectile*p){
 auto*s=EditNativeWorldRemainder269AuxState(p);if(!s||s->family!=NativeWorldRemainder269Family::CattailLourFly41)return false;if(!Playing(p)||p->mDead)return true;
 auto*owner=Lour926Owner41(p->mBoard,s->parent);if(!owner){RetireLourFly926_41(p);return true;}NativePlant41Key key;if(!TryBindNativePlant41(owner,key))return true;
 float tx=0,ty=0;if(!GetNativeSourcePlantNodePoint(owner,"FlyPos",tx,ty))return true;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));const float x=p->mPosX+20,y=p->mPosY+20;
 const float dx=(tx-x)/px,dy=(ty-y)/py;auto&state=s->lourFly926_41;
 if(std::hypot(dx,dy)>=.1f){const float blend=(std::min)(1.f,.01f*state.moveSpeed);Position(p,x+(tx-x)*blend,y+(ty-y)*blend);}
 else {state.timer-=.01f;if(state.timer<=0){state.timer=RandRangeFloat(.95f,1.05f)*.1f;if(state.onion){state.timer+=state.timer;state.shootCount+=6;}
   const auto uid=p->mBoard->mProjectiles.DataArrayGetID(p),token=s->instanceToken;const bool onion=state.onion;float sx=0,sy=0;if(!GetNativeWorldRemainder269AuxNodePoint(p,"Pos",sx,sy))return true;sx+=state.childX*px;sy-=state.childY*py;
   auto*q=CreateNativeSourceCattailLour926Bullet41(owner,sx,sy,0,true);if(!q)return true;owner=ResolveNativeAttributePlant41(key);if(!owner)return true;
   q=CreateNativeSourceCattailLour926Bullet41(owner,sx,sy,11,true);if(!q)return true;q->mVelX=-.01f*px;q->mVelY=-.01f*py;owner=ResolveNativeAttributePlant41(key);if(!owner)return true;
   q=CreateNativeSourceCattailLour926Bullet41(owner,sx,sy,11,true);if(!q)return true;q->mVelX=-.01f*px;q->mVelY=.01f*py;
   if(key.app->mBoard!=key.board||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial)return true;const auto*c=GetNativeContext(key.board);if(!c||c->epoch!=key.epoch||c->adventureTeardown)return true;
   p=key.board->mProjectiles.DataArrayTryToGet(uid);s=EditNativeWorldRemainder269AuxState(p);if(!p||p->mDead||!s||s->instanceToken!=token)return true;s->lourFly926_41.shootCount+=3;
   if(s->lourFly926_41.shootCount>59){RetireLourFly926_41(p);return true;}(void)onion;
  }s->lourFly926_41.moveSpeed=10;
 }p->mRow=owner->mRow;p->mRenderOrder=Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,p->mRow,-1000);return true;
}
void RemoveNativeSourceCattailLour926_41(Plant*p){const auto*d=GetNativePlantData(p);if(!p||!d||d->kind!=926||!FusionUsesSource41Plant(926)||p->mNetGhost||p->mApp->NetIsClient())return;auto*c=GetNativeContext(p->mBoard);if(!c)return;
 std::vector<uint32_t>ids;for(auto&[uid,s]:c->worldRemainder269Aux)if(s.family==NativeWorldRemainder269Family::CattailLourFly41&&s.parent.id==p->mNetId&&s.parent.token==d->instanceToken)ids.push_back(uid);
 for(auto uid:ids)if(auto*q=p->mBoard->mProjectiles.DataArrayTryToGet(uid))RetireLourFly926_41(q);GetNativePlantData(p)->sourceCattailLourCount926_41=0;
 for(auto&[uid,s]:c->worldRemainder269Shots)if(s.parent.id==p->mNetId&&s.parent.token==d->instanceToken)s.parent={};
}
