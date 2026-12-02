// Genuine PotatoSeed MonoBehaviour, distinct from Bullet_puffPotato7.
// Start owns a WaitForSeconds(1.5); Update translates before accelerating.
bool ConfigureNativeSourceThrowToPoint22841(Projectile*,float,float,float);
namespace {
bool UpdateNativeSourcePotatoSeed41(Projectile*p)
{
 if(!p||p->mDead||!Playing(p))return true;auto*b=p->mBoard;auto*app=p->mApp;
 const auto lifetime=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 auto*s=EditNativeWorldRemainder269AuxState(p);if(!s||s->family!=NativeWorldRemainder269Family::PotatoSeed41)return false;
 const auto cell=s->potatoSeed41;if(!SourcePotatoSeed41Valid(cell)||!b->IsValidGridCell(cell.column,cell.row))return true;
 if(!s->ready){
  // GetPlantPosition(type4) in the shared native cell/own prefab projection.
  // Source4's exact ROOT->Shadow rest offset is (.025,.2625).
  const float x=float(b->GetCellCenterX(cell.column,cell.row))-.025f*float(kFusionBasePixelsX);
  const float y=float(b->GetPosYBasedOnRow(x,cell.row)+50)+.2625f*float(GetNativeFusionPixelsY(b));
  if(!ConfigureNativeSourceThrowToPoint22841(p,x,y,1.5f))return true;
  s->ready=true;s->targetX=x;s->targetY=y;s->nextShotAge=p->mProjectileAge+150;
 }
 if(p->mProjectileAge>=s->nextShotAge){
  p->Die(); // Source destroys the seed GameObject before asking CreatePlant.
  if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=lifetime||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
  Plant*result=nullptr;const auto placed=TryCreateNativeSourceSetPlant41(b,cell.column,cell.row,4,result);
  if(placed==NativeSourceExistingPlacement41Result::Placed&&result){
   const auto*d=GetNativePlantData(result);if(d&&d->kind==4)if(auto*clock=EditNativeAttributeClock41(result)){
    SourceAttributeClock41 next;if(TryAssignSourceAttributeCountdown41(*clock,.5f,next))*clock=next;
   }
  }
  return true;
 }
 p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mVelY+=p->mAccZ;
 p->mX=int(p->mPosX);p->mY=int(p->mPosY);p->mShadowY=s->targetY;return true;
}
}
bool CanCreateNativeSourcePotatoSeed41(const NativePlant41Key&key,int column,int row)
{
 NativePlant41Facts facts;return key.kind==1364&&FusionUsesSource41Plant(1364)&&TryReadNativePlant41(key,facts)&&
  key.app&&!key.app->NetIsClient()&&NativeSourcePlantDamage41WorldSupported(key.board)&&key.board->IsValidGridCell(column,row)&&
  key.board->mProjectiles.mSize<key.board->mProjectiles.mMaxSize&&
  EnsureNativeWorldRemainder269Assets(key.board,NativeWorldRemainder269Family::PotatoSeed41,0);
}
Projectile*CreateNativeSourcePotatoSeed41(const NativePlant41Key&key,int column,int row,float x,float y,int sourceOrderRow)
{
 if(!CanCreateNativeSourcePotatoSeed41(key,column,row))return nullptr;
 auto*p=CreateNativeAuxiliary269Continuation41(key,sourceOrderRow,x,y);if(!p)return nullptr;
 auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return nullptr;}
 *s={};s->family=NativeWorldRemainder269Family::PotatoSeed41;s->instanceToken=key.board->mProjectiles.DataArrayGetID(p);
 s->potatoSeed41={uint8_t(column),uint8_t(row)};return p;
}
