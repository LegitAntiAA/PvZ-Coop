// Genuine BigSword MonoBehaviour: independent board-owned flight/coroutine.
namespace BigSword300Native41 {
struct Key {
 LawnApp*app;Board*b;uint64_t serial;uint32_t epoch,uid;uint16_t net;
 explicit Key(Projectile*p):app(p->mApp),b(p->mBoard),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),uid(b->mProjectiles.DataArrayGetID(p)),net(p->mNetId){}
 bool Same()const{const auto*c=app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial?GetNativeContext(b):nullptr;return c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile*Get()const{if(!Same())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);const auto*s=GetNativeWorldRemainder269AuxState(p);return p&&!p->mDead&&p->mNetId==net&&s&&s->instanceToken==uid&&s->family==NativeWorldRemainder269Family::BigSword300_41?p:nullptr;}
};
Plant* Owner(Board*b,NativeWorldRemainder269Reference ref,bool live)
{auto*p=ref.token?b->mPlants.DataArrayTryToGet(ref.token):nullptr;const auto*d=GetNativePlantData(p);return p&&d&&p->mNetId==ref.id&&d->instanceToken==ref.token&&d->kind==300&&(!live||!p->mDead)?p:nullptr;}
int Damage(Projectile*p)
{auto*s=EditNativeWorldRemainder269AuxState(p);if(auto*owner=Owner(p->mBoard,s->parent,false)){const auto*d=GetNativePlantData(owner);s->parentDamage=d->sourceAttack41.damage;}return s->parentDamage;}
bool Start(Projectile*p)
{
 Key key(p);auto*b=key.b;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(b,order))return false;
 std::vector<uint32_t>list;for(auto uid:order){auto*z=b->mZombies.DataArrayTryToGet(uid);if(z&&!z->mDead&&!z->mMindControlled)list.push_back(uid);}
 float x=p->mPosX+20,y=BoardY(b,0);
 if(!list.empty()){auto*z=b->mZombies.DataArrayTryToGet(list[size_t(RandRangeInt(0,int(list.size())-1))]);if(!z||!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;}
 else if(auto*owner=Owner(b,GetNativeWorldRemainder269AuxState(p)->parent,true)){
  if(!GetNativeSourcePlantNodePoint(owner,"Shadow",x,y))return false;x+=RandRangeFloat(-6,6)*float(kFusionBasePixelsX);y-=RandRangeFloat(-3,3)*float(GetNativeFusionPixelsY(b));
 }
 x+=RandRangeFloat(-2,2)*float(kFusionBasePixelsX);y-=RandRangeFloat(-1,1)*float(GetNativeFusionPixelsY(b));
 p=key.Get();if(!p)return true;auto*s=EditNativeWorldRemainder269AuxState(p);s->targetX=x;s->targetY=y;s->ready=true;
 p->mRow=b->PixelToGridYKeepOnBoard(x,y);p->mRenderOrder=Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,p->mRow,0);return true;
}
void Attack(const Key&key,float x,float y)
{
 auto*p=key.Get();if(!p)return;auto*b=key.b;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(b,order))return;
 std::vector<NativePoisonRecipient41>list;
 for(auto uid:order){auto*z=b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>polygon;uint8_t count=0;bool enabled=false,hit=false;
  if(!QueryNativeSourceRawRootCollider41(z,polygon,count,enabled)||!enabled||count<3)continue;
  for(unsigned i=0;i<count;++i)polygon[i]={(polygon[i].x-x)/float(kFusionBasePixelsX),(polygon[i].y-y)/float(GetNativeFusionPixelsY(b))};
  if(!TryMiasmaCirclePolygon41(0,0,1.5f,{polygon.data(),count},hit))return;NativePoisonRecipient41 target;if(hit&&CaptureNativePoisonRecipient41(z,target))list.push_back(target);
 }
 for(const auto&target:list){p=key.Get();if(!p)return;auto*z=ResolveNativePoisonRecipient41(target);if(z&&!z->mMindControlled)(void)ApplyNativeSourceTypedDamage41(z,1,Damage(p),300,false);}
 if(!key.Get())return;LawnNet::NetPlaySourceSound284(key.app,134,.5f,RandRangeFloat(1.2f,1.4f));
 // Actual source PS101 is retained as a scriptless cosmetic tail; no substitute.
}
}
bool CanCreateNativeSourceBigSword300_41(const NativePlant41Key&key)
{
 NativePlant41Facts facts;return key.app&&!key.app->NetIsClient()&&key.kind==300&&TryReadNativePlant41(key,facts)&&NativeSourcePlantDamage41WorldSupported(key.board)&&EnsureNativeWorldRemainder269Assets(key.board,NativeWorldRemainder269Family::BigSword300_41,0);
}
Projectile* CreateNativeSourceBigSword300_41(const NativePlant41Key&key)
{
 if(!CanCreateNativeSourceBigSword300_41(key))return nullptr;
 const float x=BoardX(key.board,RandRangeFloat(-3,8)),y=BoardY(key.board,20);
 auto*p=CreateNativeAuxiliary269Continuation41(key,0,x,y);if(!p)return nullptr;auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return nullptr;}
 s->family=NativeWorldRemainder269Family::BigSword300_41;s->instanceToken=key.board->mProjectiles.DataArrayGetID(p);auto*boundOwner=key.board->mPlants.DataArrayTryToGet(key.fullUid);s->parent={boundOwner->mNetId,key.instanceToken};
 auto*owner=BigSword300Native41::Owner(key.board,s->parent,false);s->parentDamage=owner?GetNativePlantData(owner)->sourceAttack41.damage:1800;s->bigSword300_41.moveSpeed=20;p->mRotation=-1.5707963267948966f;return p;
}
bool UpdateNativeSourceBigSword300_41(Projectile*p)
{
 using namespace BigSword300Native41;const auto*raw=GetNativeWorldRemainder269AuxState(p);if(!raw||raw->family!=NativeWorldRemainder269Family::BigSword300_41)return false;
 if(!Playing(p)||p->mDead)return true;Key key(p);if(!raw->ready&&!Start(p)){if((p=key.Get()))p->Die();return true;}p=key.Get();if(!p)return true;
 (void)Damage(p);auto*s=EditNativeWorldRemainder269AuxState(p);auto&v=s->bigSword300_41;
 if(!s->impacted){
  const float x=p->mPosX+20,y=p->mPosY+20,dx=(s->targetX-x)/float(kFusionBasePixelsX),dy=(y-s->targetY)/float(GetNativeFusionPixelsY(key.b)),distance=std::hypot(dx,dy);
  if(distance>0)Position(p,x+dx/distance*v.moveSpeed*.01f*float(kFusionBasePixelsX),y-dy/distance*v.moveSpeed*.01f*float(GetNativeFusionPixelsY(key.b)));
  v.moveSpeed-=(-9.81f)*.01f;p->mRotation=std::atan2(dy,dx)*57.29578f*.017453292f;
  if(p->mPosY+20>=s->targetY){s->impacted=true;v.phase=1;v.remaining=1;Attack(key,p->mPosX+20,p->mPosY+20);}
 }else if(v.phase==1){v.remaining-=.01f;if(v.remaining<=0){v.phase=2;v.remaining=.5f;v.remaining-=.01f;}}
 else if(v.phase==2){if(v.remaining<=0){p->Die();return true;}v.remaining-=.01f;}
 if((p=key.Get())){auto&current=EditNativeWorldRemainder269AuxState(p)->bigSword300_41;current.existTimer+=.01f;if(current.existTimer>10)p->Die();}return true;
}
void RetainNativeSourceAbyssSword300Damage41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=300||!FusionUsesSource41Plant(300))return;auto*c=GetNativeContext(p->mBoard);if(!c)return;
 c->sourceAbyssSwordContacts300_41.erase(p->mBoard->mPlants.DataArrayGetID(p));
 for(auto&[uid,s]:c->worldRemainder269Aux)if(s.family==NativeWorldRemainder269Family::BigSword300_41&&s.parent.id==p->mNetId&&s.parent.token==d->instanceToken)s.parentDamage=d->sourceAttack41.damage;
 // BigSword owns its coroutine/action; the plant's removal does not cancel it.
}
