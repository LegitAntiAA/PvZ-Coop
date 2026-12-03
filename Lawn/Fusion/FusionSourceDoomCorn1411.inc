namespace {
struct DoomCornTarget41 {uint32_t uid,token;uint16_t net;};
Zombie* DoomCornTargetGet41(const NativePlant41Key&key,const DoomCornTarget41&r)
{
 if(!key.app||key.app->mBoard!=key.board||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial||!GetNativeContext(key.board)||GetNativeContext(key.board)->epoch!=key.epoch)return nullptr;
 auto*z=key.board->mZombies.DataArrayTryToGet(r.uid);const auto*d=GetNativeSourceZombieData(z);
 return z&&!z->mDead&&z->mNetId==r.net&&d&&d->instanceToken==r.token?z:nullptr;
}
bool DoomCornThreePool41(Plant*p,std::vector<DoomCornTarget41>&out)
{
 float px=0,py=0;if(!GetNativeSourcePlantNodePoint(p,"",px,py))return false;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;out.clear();
 const auto*c=GetNativeContext(p->mBoard);if(!c||!c->zombieVisuals)return false;
 for(uint32_t uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||!d||z->mDead||z->mMindControlled||d->beforeDying||std::abs(z->mRow-p->mRow)>1||!FusionSource41ThrowerStatusAllowed(GetNativeFusionZombieStatus(z)))continue;
  float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y)||x<=px)continue; // Actual CheckRange has no upper vision cap.
  std::array<MiasmaPoint41,8> shape{};uint8_t count=0;bool enabled=false;
  if(!c->zombieVisuals->MiasmaRootCollider41(z,shape,count,enabled,true))return false;
  if(enabled)out.push_back({uid,d->instanceToken,z->mNetId});
 }return true;
}
Projectile* PublicThreeThrower41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return nullptr;
 const auto kind=GetNativePlantData(p)->kind;const int row=p->mRow,rows=GetNativeFusionRowCount(p->mBoard);const bool corn=kind==1434;
 (void)Thrower41One(p,row?row-1:row,row?0:.5f,false,0,true);p=ResolveNativeAttributePlant41(key);if(!p)return nullptr;
 (void)Thrower41One(p,row<rows-1?row+1:row,row<rows-1?0:(corn?-.5f:.5f),false,0,true);p=ResolveNativeAttributePlant41(key);if(!p)return nullptr;
 if(corn){auto&count=GetNativePlantData(p)->sourceAttributeCount41;count=GeneratedLobber41Signed(uint32_t(count)+1U);
  if(count>=2){std::vector<DoomCornTarget41> pool;if(!DoomCornThreePool41(p,pool))return nullptr;
   for(int i=1;!pool.empty();++i){p=ResolveNativeAttributePlant41(key);if(!p)return nullptr;
    if(i>=GetNativePlantData(p)->sourceAttributeCount41)break;
    const auto ref=pool[size_t(RandRangeInt(0,int(pool.size())-1))];auto*z=DoomCornTargetGet41(key,ref);if(!z)continue;
    auto*q=Thrower41One(p,z->mRow,0,false,0,true);if(!q)return nullptr;const SourceThrowerChild41Ref child(q);
    z=DoomCornTargetGet41(key,ref);if(z){FusionLobberLaunch launch;
     if(!MakeNativeSourceLobberThrowTo41(key.board,q->mPosX+20,q->mPosY+q->mPosZ+20,z,1.5f,launch))return nullptr;
     q=child.Get();if(!q)return nullptr;GetNativeContext(key.board)->lobberPlantTargets.erase(child.uid);
     q->mPosX=float(launch.spawn.x-20);q->mPosZ=float(launch.spawn.y-q->mPosY-20);
     q->mVelX=float(launch.velocityX);q->mVelY=0;q->mVelZ=float(launch.velocityY);q->mAccZ=float(launch.accelerationY);
     q->mX=int(q->mPosX);q->mY=int(q->mPosY+q->mPosZ);
    }
   }
  }
 }
 p=ResolveNativeAttributePlant41(key);return p?Thrower41One(p,row,0,false,kind==1439?9:0,true):nullptr;
}
void DoomCornCopyShoot41(const NativePlant41Key&owner,const SourceThrowerChild41Ref&original,int column,float offset)
{
 auto*p=ResolveNativeAttributePlant41(owner);if(!p||!original.Get()||column<0||column>=p->mBoard->GetColumnCount())return;
 std::vector<NativePlant41Key> cell;if(!CaptureNativeSourcePlantGridCellOrder41(owner.board,column,p->mRow,cell))return;
 NativePlant41Key recipient;bool found=false;
 for(const auto&key:cell)if(FindSourceThrowerEmission41(key.kind)){recipient=key;found=true;break;} // Actual Where(is Thrower).FirstOrDefault.
 if(!found)return;auto*target=ResolveNativeAttributePlant41(recipient);if(!target)return;
 auto*copy=PublicShootNativeSourceThrower41(target);if(!copy)return;const SourceThrowerChild41Ref child(copy);
 auto*source=original.Get();copy=child.Get();p=ResolveNativeAttributePlant41(owner);if(!source||!copy||!p||!original.Same())return;
 // Source copies only the returned Bullet's Transform/vx/vy/ax/gravity.
 // Existing native source way8 has ax0; mVelY remains the native planar-neutral
 // axis. Preserve child report/damage/status/parent/chance and other births.
 const float x=source->mPosX+20+offset*float(kFusionBasePixelsX),y=source->mPosY+source->mPosZ+20;
 // PosY is the native ground/shadow basis, absent from Unity Transform.
 // Transfer that derived basis too, so another column's roof shadow cannot
 // change the copied trajectory's physical ground test.
 copy->mPosX=x-20;copy->mPosY=source->mPosY;copy->mPosZ=y-copy->mPosY-20;copy->mShadowY=source->mShadowY;
 copy->mVelX=source->mVelX;copy->mVelY=source->mVelY;copy->mVelZ=source->mVelZ;copy->mAccZ=source->mAccZ;
 copy->mX=int(copy->mPosX);copy->mY=int(copy->mPosY+copy->mPosZ);
 auto&count=GetNativePlantData(p)->sourceAttributeCount41;count=GeneratedLobber41Signed(uint32_t(count)-1U);
}
Projectile* DoomCorn1411Shoot2_41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return nullptr;auto*q=Thrower41One(p,p->mRow,0,true,0,false);if(!q)return nullptr;
 const SourceThrowerChild41Ref original(q);p=ResolveNativeAttributePlant41(key);if(!p)return original.Get();
 if(GetNativePlantData(p)->sourceAttributeCount41>=2){const int col=p->mPlantCol;
  DoomCornCopyShoot41(key,original,col-1,-.2f);DoomCornCopyShoot41(key,original,col+1,.2f);}
 return original.Get();
}
}
Projectile* EmitNativeSourceThrowerBase940_41(Plant*p)
{return p&&GetNativePlantData(p)&&GetNativePlantData(p)->kind==940?Thrower41One(p,p->mRow,0,false,0,true):nullptr;}
Zombie* FindNativeSourceSpring940Target41(Plant*p)
{return p&&GetNativePlantData(p)&&GetNativePlantData(p)->kind==940?Thrower8Enemy41(p,p->mRow):nullptr;}
Projectile* PublicShootNativeSourceThrower41(Plant*p)
{
 if(const auto*d=GetNativePlantData(p);d&&d->kind==940&&FusionUsesSource41Plant(940))return PublicShootNativeSourceSpring940_41(p);
 if(!Thrower41PublicOwner(p))return nullptr;auto*d=GetNativePlantData(p);
 if(d->kind==1433||d->kind==1434||d->kind==1439)return PublicThreeThrower41(p);
 if(d->kind==1491){auto&count=d->sourceAttributeCount41;count=GeneratedLobber41Signed(uint32_t(count)+1U);
  if(count==15){count=0;d->sourceAttack41.countdown=d->sourceAttack41.interval*10.f;}}
 return Thrower41One(p,p->mRow,0,false,0,true);
}
void NativeSourceDoomCorn1411ZombieEvent2(Zombie*z)
{
 if(!z||!z->mApp||z->mApp->NetIsClient()||z->mApp->mBoard!=z->mBoard||!NativeSourceDamage41WorldSupported(z->mBoard))return;
 const auto*a=GetNativeZombieActionData(z);if(!a||!a->sourceEmberActive41)return;const int row=z->mRow;
 std::vector<NativePlant41Key> listeners;if(!CaptureNativeSourcePlantListOrder41(z->mBoard,listeners,false))return;
 for(const auto&key:listeners){if(key.kind!=1411||!FusionUsesSource41Plant(1411))continue;
  auto*p=ResolveNativeAttributePlant41(key);if(!p||p->mRow!=row)continue;auto*d=GetNativePlantData(p);
  if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Thrower||!d->sourceAttack41.timeline.ready)continue;
  d->sourceAttributeCount41=GeneratedLobber41Signed(uint32_t(d->sourceAttributeCount41)+1U);
 }
}
