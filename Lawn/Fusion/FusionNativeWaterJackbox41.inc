namespace {
bool WaterJackboxDeath41(Zombie*z)
{
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;NativeJackbox300Explosion e;
 e.ownerId=z->mNetId;e.ownerToken=GetNativeSourceZombieData(z)->instanceToken;e.sourceKind=239;e.row=z->mRow;e.fromWave=z->mFromWave;e.controlled=z->mMindControlled;e.renderOrder=z->mRenderOrder;e.centerX=e.shadowX=x;e.centerY=e.shadowY=y-.5f*float(GetNativeFusionPixelsY(z->mBoard));
 return EmitNativeSourceZombieExplosion343(z->mBoard,e,16);
}
bool UpdateWaterJackbox41(Zombie*z,NativeExtendedZombie313State&s,const NativeExtendedZombie313Hooks&h)
{
 if(s.sourceStatus==1||z->mMindControlled||GetNativeSourceZombieData(z)->beforeDying)return true;
 std::vector<NativeExtendedZombie313Ref>hits;if(!h.bodyContacts(z,hits))return false;bool contact=false;for(const auto&hit:hits){if(hit.zombie)continue;auto*p=z->mBoard->mPlants.DataArrayTryToGet(hit.localUID);if(p&&!p->mDead&&p->mRow==z->mRow&&NativeSourcePlantColliderEnabled(p)){contact=true;break;}}
 if(!contact)return true;auto*b=z->mBoard;auto*app=z->mApp;const int rows=GetNativeFusionRowCount(b);FusionSourceDeathBudget319 budget;budget.projectiles=rows;
 if(!CanAllocateNativeSourceBudget319(b,budget)||!CanRetireNativeSourceZombie313(z,0))return false;
 float x=0,y=0,gx=0,gy=0,bx=0,by=0,ownLand=0;if(!NativeSourcePoint313(z,"axis",x,y)||!NativeSourceGroundAnchor313(z,gx,gy)||!NativeSourceRowLandY313(b,x,z->mRow,ownLand)||!NativeSourcePointToBoard313(b,z->mRow,gy,x,y+.5f,bx,by))return false;
 FusionSourceObstacle313Spawn base;base.kind=FusionSourceObstacle313Kind::JackboxBomb;base.ownerId=z->mNetId;base.ownerToken=GetNativeSourceZombieData(z)->instanceToken;base.fromHypno=z->mMindControlled;base.centerX=bx;base.centerY=by;base.renderOrder=z->mRenderOrder;base.jackboxPlantDamage41=500;base.jackboxZombieDamage41=1800;
 const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 if(!RetireNativeSourceZombie313(z,0))return false;
 for(int row=0;row<rows;++row){if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
  auto r=base;r.row=row;float land=0;if(!NativeSourceRowLandY313(b,x,row,land))return false;r.groundY=gy+(ownLand-land)*float(GetNativeFusionPixelsY(b));r.jackboxVelocityX41=RandRangeFloat(-3.f,3.f);r.jackboxVelocityY41=float(rows-row)+RandRangeFloat(5.f,8.f);
  if(!SpawnNativeSourceObstacle313(b,r))return false;}
 return true;
}
}
