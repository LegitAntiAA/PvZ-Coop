namespace {
struct LoonKey41 {
 Board*b;LawnApp*app;uint64_t lifetime;uint32_t epoch,uid,token;uint16_t net;uint8_t variant;
 explicit LoonKey41(Projectile*p):b(p->mBoard),app(p->mApp),lifetime(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),
  uid(b->mProjectiles.DataArrayGetID(p)),token(GetNativeWorldRemainder269AuxState(p)->instanceToken),net(p->mNetId),variant(GetNativeWorldRemainder269AuxState(p)->type){}
 bool Same()const{const auto*c=app&&app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==lifetime?GetNativeContext(b):nullptr;return lifetime&&c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile*Allocated()const{if(!Same())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);const auto*s=GetNativeWorldRemainder269AuxState(p);
  return p&&p->mNetId==net&&s&&s->instanceToken==token&&s->family==NativeWorldRemainder269Family::LoonNut41&&s->type==variant?p:nullptr;}
};
int LoonI32_41(float f){return std::isfinite(f)&&double(f)>=-2147483648.&&double(f)<2147483648.?int(f):(std::numeric_limits<int>::min)();}
bool LoonWorld41(Board*b,const NativePlant41Key*continuation)
{
 if(!b||!Host(b)||!NativeSourceDamage41WorldSupported(b))return false;
 if(continuation){NativePlant41Facts facts;return continuation->board==b&&FusionUsesSource41Plant(continuation->kind)&&TryReadNativePlant41(*continuation,facts);}
 return CanApplyNativeFusionGameplay(b);
}
float LoonHostSpeed41(Board*b)
{
 float speed=1;
#ifdef _REPLANTED_SPEED_CONTROL
 if(b->mAllowSpeedMod&&!b->mLevelAwardSpawned&&b->mApp->mGameScene==SCENE_PLAYING)speed=b->GetSpeedValue(b->mSpeedMod);
#endif
 return speed;
}
void LoonSort41(Projectile*p,int row)
{p->mRenderOrder=Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0);}
bool LoonDirection41(const LoonKey41&key,int row)
{
 auto*p=key.Allocated();if(!p)return true;auto*s=EditNativeWorldRemainder269AuxState(p);
 if(row==0)s->loonNut41.direction=2;
 else if(row==GetNativeFusionRowCount(key.b)-1)s->loonNut41.direction=1;
 else if(!s->loonNut41.direction)s->loonNut41.direction=RandRangeInt(0,1)==0?2:1;
 else s->loonNut41.direction=s->loonNut41.direction==1?2:1;
 if(s->loonNut41.direction==1&&row>0)LoonSort41(p,row-1);return true;
}
bool LoonTouch41(const std::vector<FusionAnimationBoxCollider303>&boxes,Zombie*z,bool&hit)
{
 hit=false;std::array<MiasmaPoint41,8> polygon;uint8_t count=0;bool enabled=false;
 if(!QueryNativeSourceRawRootCollider41(z,polygon,count,enabled))return false;if(!enabled)return true;
 for(const auto&box:boxes)if(box.enabled&&box.nodeActive){std::array<MiasmaPoint41,4> corners;
  for(unsigned i=0;i<4;++i)corners[i]={box.corners[i][0],box.corners[i][1]};
  if(SourceMine41PolygonsTouch(corners,{polygon.data(),count})){hit=true;break;}}
 return true;
}
bool LoonHitEffect41(const LoonKey41&key,const NativePoisonRecipient41&victim)
{
 auto*p=key.Allocated();auto*z=ResolveNativePoisonRecipient41(victim);if(!p||!z)return true;
 const auto*s=GetNativeWorldRemainder269AuxState(p);const auto kind=sourceLoonNut41Profiles[key.variant].kind;
 const int raw=LoonI32_41(float(s->loonNut41.damage)*1.f),hitCount=s->loonNut41.hitCount;
 if(raw<0)return false; // Existing source typed damage capability, never saturate cvtt/unchecked overflow.
 if(kind==1003){
  const float x=p->mPosX+20,y=p->mPosY+20-.5f*float(GetNativeFusionPixelsY(key.b));const int row=z->mRow;
  if(!ApplyNativeSourceCherry269ExplosionAt(key.b,x,y,row,0,-1,1800,true))return false;
  if((p=key.Allocated()))p->Die();return true;
 }
 if(kind==1012){
  if(!(hitCount&1)){LawnNet::NetPlaySourceSound284(key.app,49,.5f,1.f);
   if((z=ResolveNativePoisonRecipient41(victim)))return RetireNativeSourceZombie313(z,2);return true;}
  return ApplyNativeSourceTypedDamage41(z,0,raw,-1,true);
 }
 if(kind==1006){
  // The actual loop re-reads this object's current position before EACH coin.
  const int count=FusionRollingActor269DamageSum(hitCount,1);
  for(int i=0;i<count;++i){p=key.Allocated();if(!p)return true;
   if(!CreateNativeSourceSunItemAt41(key.b,13,p->mPosX+20,p->mPosY+20,0))return false;}
  if(!(p=key.Allocated())||!(z=ResolveNativePoisonRecipient41(victim)))return true;
 }
 return ApplyNativeSourceTypedDamage41(z,0,raw,kind,false);
}
bool UpdateNativeSourceLoonNut41(Projectile*p)
{
 const LoonKey41 key(p);auto*s=EditNativeWorldRemainder269AuxState(p);
 if(!s||!NativeWorldRemainder269AuxStateValid(*s)||!NativeSourceDamage41WorldSupported(key.b))return true;
 if(!s->ready){s->ready=true;LawnNet::NetPlaySourceSound284(key.app,53,.5f,1.f);if(!(p=key.Allocated())||p->mDead)return true;}
 const float right=float(key.b->GetCellCenterX(key.b->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX);
 if(p->mPosX+20>right){p->Die();return true;}
 const float previous=float((std::max)(0,p->mProjectileAge-1))*.01f,current=float(p->mProjectileAge)*.01f;
 const float dx=SourceLoonNut41RootPosition(current)-SourceLoonNut41RootPosition(previous);
 float x=p->mPosX+20+dx*float(kFusionBasePixelsX),y=p->mPosY+20;s=EditNativeWorldRemainder269AuxState(p);
 const int rows=GetNativeFusionRowCount(key.b);const uint8_t direction=s->loonNut41.direction;
 if(direction==1){if(p->mRow==0)s->loonNut41.direction=2;else{x+=dx*float(kFusionBasePixelsX);y-=dx*float(GetNativeFusionPixelsY(key.b));}}
 else if(direction==2){if(p->mRow==rows-1)s->loonNut41.direction=1;else{x+=dx*float(kFusionBasePixelsX);y+=dx*float(GetNativeFusionPixelsY(key.b));}}
 Position(p,x,y);
 // Start's ys list is immutable row geometry. Preserve FirstOrDefault/first
 // row priority and its source timeScale-dependent strict epsilon.
 const float epsilon=.1f*(std::max)(1.f,LoonHostSpeed41(key.b))*float(GetNativeFusionPixelsY(key.b));
 for(int row=0;row<rows;++row){const float rowY=float(key.b->GetPosYBasedOnRow(x,row)+50);
  if(std::abs(rowY-y)>=epsilon)continue;
  if(p->mRow!=row)s->loonNut41.hit=false;p->mRow=row;LoonSort41(p,row);break;
 }
 if((key.b->mMainCounter&1)||s->loonNut41.hit)return true;
 std::vector<FusionAnimationBoxCollider303> boxes;if(!QueryNativeSourceLoonNutRootBoxes41(p,boxes))return true;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.b,order))return true;
 std::vector<NativePoisonRecipient41> contacts;
 for(auto uid:order){auto*z=key.b->mZombies.DataArrayTryToGet(uid);
  if(!z||!GetNativeSourceZombieData(z)||NativeSourceDeathIgnoresGarlic313(z))continue;
  bool hit=false;if(!LoonTouch41(boxes,z,hit))return true;if(!hit)continue;
  NativePoisonRecipient41 victim;if(CaptureNativePoisonRecipient41(z,victim))contacts.push_back(victim);
 }
 for(const auto&victim:contacts){p=key.Allocated();if(!p||p->mDead)return true;s=EditNativeWorldRemainder269AuxState(p);
  auto*z=ResolveNativePoisonRecipient41(victim);if(!z||s->loonNut41.hit||z->mRow!=p->mRow||!GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z)))continue;
  const uint16_t kind=sourceLoonNut41Profiles[key.variant].kind;
  const int coins=FusionRollingActor269DamageSum(s->loonNut41.hitCount,1);
  if(kind==1003&&!CanApplyNativeSourceCherry269ExplosionAt(key.b,p->mPosX+20,p->mPosY+20-.5f*float(GetNativeFusionPixelsY(key.b)),z->mRow,0,-1,1800,true))return true;
  if(kind==1006&&coins>0&&!FusionProducerCanFitCallback(key.b->mCoins.mSize,key.b->mCoins.mMaxSize,coins))return true;
  if(kind==1012&&!(s->loonNut41.hitCount&1)&&!CanRetireNativeSourceZombie313(z,2))return true;
  s->loonNut41.hit=true;
  if(!LoonHitEffect41(key,victim))return true;
  // Cherry destroys this GameObject in HitEffect; the same allocated managed
  // receiver still runs this synchronous hitCount/sound/direction tail.
  if(!(p=key.Allocated()))return true;s=EditNativeWorldRemainder269AuxState(p);
  s->loonNut41.hitCount=FusionRollingActor269DamageSum(s->loonNut41.hitCount,1);
  LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(54,55)),.5f,1.f);
  if(!key.Same())return true;key.b->ShakeBoard(1,1);
  if((z=ResolveNativePoisonRecipient41(victim)))LoonDirection41(key,z->mRow);
 }
 return true;
}
}
NativeSourceLoonNut41Probe ProbeNativeSourceLoonNut41(Board*b,int column,int row,uint16_t kind,const NativePlant41Key*continuation)
{
 using R=NativeSourceLoonNut41Probe;if(!LoonWorld41(b,continuation))return R::Unavailable;
 const int variant=SourceLoonNut41Variant(kind);if(variant<0)return R::SourceNull;
 if(!SourceLoonNut41PayloadReady(kind)||row<0||row>=GetNativeFusionRowCount(b)||
    b->mProjectiles.mSize>=b->mProjectiles.mMaxSize||!EnsureNativeWorldRemainder269Assets(b,NativeWorldRemainder269Family::LoonNut41,uint8_t(variant)))return R::Unavailable;
 const double spacing=double(b->GetCellCenterX(1,row)-b->GetCellCenterX(0,row));
 const double x=double(b->GetCellCenterX(0,row))+double(column)*spacing;
 return std::isfinite(x)&&x-20>=-1024&&x-20<=2048?R::Ready:R::Unavailable;
}
bool CanCreateNativeSourceLoonNut41(Board*b,int column,int row,uint16_t kind,const NativePlant41Key*continuation)
{return ProbeNativeSourceLoonNut41(b,column,row,kind,continuation)==NativeSourceLoonNut41Probe::Ready;}
Projectile* CreateNativeSourceLoonNut41(Board*b,int column,int row,uint16_t kind,const NativePlant41Key*continuation)
{
 if(!CanCreateNativeSourceLoonNut41(b,column,row,kind,continuation))return nullptr;
 const int variant=SourceLoonNut41Variant(kind);const float spacing=float(b->GetCellCenterX(1,row)-b->GetCellCenterX(0,row));
 const float x=float(b->GetCellCenterX(0,row))+float(column)*spacing,y=float(b->GetPosYBasedOnRow(x,row)+50);
 auto*p=continuation?CreateNativeAuxiliary269Continuation41(*continuation,row,x,y):CreateNativeAuxiliary269Carrier(b,row,x,y);if(!p)return nullptr;
 auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return nullptr;}
 *s={};s->family=NativeWorldRemainder269Family::LoonNut41;s->instanceToken=b->mProjectiles.DataArrayGetID(p);s->type=uint8_t(variant);s->loonNut41.damage=370;
 const LoonKey41 key(p);LoonSort41(p,row);LawnNet::NetPlaySourceSound284(b->mApp,22,.5f,1.f);
 // Actual CreateParticle.SetParticle1 remains its own cosmetic birth tail;
 // it is not aliased to ParticleManager1 or a native smoke placeholder.
 return key.Allocated();
}
bool SetNativeSourceLoonNutDamage41(Projectile*p,int raw)
{
 if(!p||raw<0||p->mDead||!Host(p))return false;auto*s=EditNativeWorldRemainder269AuxState(p);
 if(!s||s->family!=NativeWorldRemainder269Family::LoonNut41||s->instanceToken!=p->mBoard->mProjectiles.DataArrayGetID(p))return false;s->loonNut41.damage=raw;return true;
}
bool SetNativeSourceLoonNutDirection41(Projectile*p,uint8_t direction)
{
 if(!p||direction>2||p->mDead||!Host(p))return false;auto*s=EditNativeWorldRemainder269AuxState(p);
 if(!s||s->family!=NativeWorldRemainder269Family::LoonNut41||s->instanceToken!=p->mBoard->mProjectiles.DataArrayGetID(p))return false;s->loonNut41.direction=direction;return true;
}
