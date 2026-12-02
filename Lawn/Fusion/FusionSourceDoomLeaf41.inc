namespace {
struct DoomLeafTarget41 {uint32_t uid,token;uint16_t id;int row;float x,y;};
struct DoomLeafCall41 {
 NativePlant41Key owner;World world;float x,y;std::vector<DoomLeafTarget41> targets;
 bool Same()const {
  if(!world.Same())return false;auto*p=world.b->mPlants.DataArrayTryToGet(owner.fullUid);const auto*d=GetNativePlantData(p);
  return p&&p->mNetId&&d&&d->instanceToken==owner.instanceToken&&d->kind==owner.kind;
 }
 bool Remember(Zombie*z){
  const auto*d=GetNativeSourceZombieData(z);float zx=0,zy=0;
  if(!Same()||!d||!GetNativeSourceZombie269NodePoint(z,"",zx,zy))return false;
  const DoomLeafTarget41 ref{world.b->mZombies.DataArrayGetID(z),d->instanceToken,z->mNetId,z->mRow,zx,zy};
  for(auto&old:targets)if(old.uid==ref.uid){old=ref;return true;}targets.push_back(ref);return true;
 }
 const DoomLeafTarget41* Find(Zombie*z)const {
  if(!z||!Same())return nullptr;const auto*d=GetNativeSourceZombieData(z);if(!d)return nullptr;
  const auto uid=world.b->mZombies.DataArrayGetID(z);
  for(const auto&r:targets)if(r.uid==uid&&r.id==z->mNetId&&r.token==d->instanceToken)return &r;return nullptr;
 }
 NativeJackbox300Explosion Explosion(const DoomLeafTarget41&r)const {
  NativeJackbox300Explosion e;e.sourceOwnerless41=true;e.controlled=true;e.row=r.row;
  e.shadowX=e.centerX=r.x;e.shadowY=r.y;e.centerY=r.y-.5f*float(GetNativeFusionPixelsY(world.b));
  e.renderOrder=Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,r.row,0);
  e.capturedZombieDamage41=1800;e.capturedPlantDamage41=1000000;return e;
 }
};
bool DoomLeafReady41(Zombie*z,void*opaque)
{
 auto&a=*static_cast<DoomLeafCall41*>(opaque);if(!a.Same()||!z||!GetNativeSourceZombieData(z))return false;
 if(a.owner.kind==1239)return CanCreateNativeEquipment(a.world.b,FusionEquipmentType::Bucket);
 if(!a.Remember(z))return false;const auto*r=a.Find(z);if(!r)return false;
 return CanEmitNativeSourceZombieExplosion343(a.world.b,a.Explosion(*r),nullptr,16);
}
void DoomLeafAfter41(Zombie*z,void*opaque)
{
 auto&a=*static_cast<DoomLeafCall41*>(opaque);if(!a.Same())return;
 const auto*d=GetNativeSourceZombieData(z);
 // Actual Zombie+14D is beforeDying; neither lost-head nor mDead substitutes it.
 const bool destroyed=!z,terminal=d&&(GetNativeFusionZombieStatus(z)==1||d->beforeDying);
 if(!destroyed&&!terminal)return;
 if(a.owner.kind==1239){
  if(!CanCreateNativeEquipment(a.world.b,FusionEquipmentType::Bucket))return;
  // Actual Items/Bucket instantiation uses TWO independent Range(-2,+2).
  const float x=a.x+RandRangeFloat(-2,2)*float(kFusionBasePixelsX);
  const float y=a.y-RandRangeFloat(-2,2)*float(GetNativeFusionPixelsY(a.world.b));
  (void)CreateNativeEquipment(a.world.b,FusionEquipmentType::Bucket,x,y);return;
 }
 // Source1242 itself dereferences a Unity-null argument; that exceptional path
 // is held. A retired allocated victim retains the real generation/position.
 const auto*old=a.Find(z);if(!old)return;auto ref=*old;float x=0,y=0;
 if(GetNativeSourceZombie269NodePoint(z,"",x,y)){ref.x=x;ref.y=y;ref.row=z->mRow;}
 const auto e=a.Explosion(ref);
 (void)EmitNativeSourceZombieExplosion343(a.world.b,e,16);
}
bool ApplySourceDoomLeaf41(Plant*p,const NativePlant41Key&key,int raw)
{
 float rootX=0,rootY=0;if(!GetNativeSourcePlantNodePoint(p,"",rootX,rootY))return true;
 auto*b=key.board;const int col=p->mPlantCol,row=p->mRow;
 DoomLeafCall41 call{key,World(b),rootX,rootY,{}};
 const NativeSourceBlastAfter41 after{DoomLeafReady41,DoomLeafAfter41,&call,key.kind==1239};
 // Exact SetDoom position=zero tail, report=currentType, effect25, createPit.
 const float x=float(b->GetCellCenterX(col,row)-.3*kFusionBasePixelsX);
 const float y=float(b->GetPosYBasedOnRow(x,row)+50-.2*GetNativeFusionPixelsY(b));
 if(!CanApplyNativeSourceDoom41(b,x,y,col,row,true,false,raw,key.kind,&after))return true;
 p->Die(0);if(!call.Same())return true;
 (void)ApplyNativeSourceDoom41(b,x,y,col,row,true,false,raw,key.kind,&after);return true;
}
}
