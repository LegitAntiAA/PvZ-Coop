bool NativeJackboxJumpHeadLost41(Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);auto*s=GetNativeHeavyZombie313B(z);if(!d||!s||!FusionJackboxJump41Kind(d->kind))return false;
 if(s->status==0)return true;auto*b=z->mBoard;auto*app=z->mApp;float x=0,y=0,gx=0,gy=0,bx=0,by=0;
 if(!NativeSourcePoint313(z,"axis",x,y)||!NativeSourceGroundAnchor313(z,gx,gy)||!NativeSourcePointToBoard313(b,z->mRow,gy,x,y+.6f,bx,by))return false;
 NativeJackbox300Explosion e;e.ownerId=z->mNetId;e.ownerToken=d->instanceToken;e.sourceKind=d->kind;e.row=z->mRow;e.fromWave=z->mFromWave;e.controlled=z->mMindControlled;e.renderOrder=z->mRenderOrder;e.centerX=e.shadowX=bx;e.centerY=e.shadowY=by;
 if(!CanEmitNativeSourceZombieExplosion343(b,e,nullptr,16)||!CanRetireNativeSourceZombie313(z,2))return false;
 auto&v=GetNativeContext(b)->nextZombies343[d->instanceToken];const bool birth=d->kind==326&&!z->mMindControlled&&v.jackboxLives41>0;const uint8_t lives=v.jackboxLives41;
 if(birth){const uint16_t kinds[]={326};if(!CanAllocateNativeSourceZombieBatch280(b,kinds))return false;}
 const auto uid=b->mZombies.DataArrayGetID(z),epoch=GetNativeContext(b)->epoch;const auto serial=GetNativeContextLifetimeSerial41(b);
 const auto same=[&](){return app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch;};
 if(birth){float land=0;if(!NativeSourceRowLandY313(b,x,e.row,land))return false;NativeSourceZombieSpawnRequest r;r.kind=326;r.row=e.row;r.positioned=true;r.shadowX=float(b->GetCellCenterX(0,e.row)+(x+4.8f)*kFusionBasePixelsX);r.withEffect=false;auto*child=SpawnNativeSourceZombie(b,r);if(!child)return false;if(!same())return true;
  if(!SetNativeSourceAxis313(child,x,land))return false;auto&next=GetNativeContext(b)->nextZombies343[GetNativeSourceZombieData(child)->instanceToken];next.jackboxRevived41=true;next.jackboxLives41=uint8_t(lives-1);}
 if(!EmitNativeSourceZombieExplosion343(b,e,16))return false;if(!same())return true;
 z=b->mZombies.DataArrayTryToGet(uid);if(z&&!z->mDead)return RetireNativeSourceZombie313(z,2);return true;
}
