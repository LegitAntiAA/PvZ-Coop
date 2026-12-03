// Source1494 CollectIron556E10 / CollectZombieIron557260 / AddIron5564A0.
// Every eligible attached source239 prefab slot was inspected: none owns a
// Bucket component. Those branches genuinely instantiate the item prefab;
//106/109 first return their own Bucket/Helmet, retained without a second birth.
namespace SourceMagnetIronCollectNative41 {
bool World(const NativePlant41Key&k){const auto*c=k.app&&k.app->mBoard==k.board&&GetNativeContextLifetimeSerial41(k.board)==k.lifetimeSerial?GetNativeContext(k.board):nullptr;return c&&c->epoch==k.epoch&&!c->adventureTeardown;}
struct Item {NativePoisonRecipient41 victim;int slot=0;uint8_t raw=0;FusionEquipmentType type=FusionEquipmentType::Bucket;float x=0,y=0,z=0;};
bool Alive(Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return z&&!z->mDead&&d&&!d->beforeDying&&GetNativeFusionZombieStatus(z)!=1&&d->health>0&&!z->mMindControlled;}
bool AddPlan(Zombie*z,int slot,uint8_t raw,FusionEquipmentType type,const char*path,std::vector<Item>&items)
{
 Item next;next.slot=slot;next.raw=raw;next.type=type;if(!CaptureNativePoisonRecipient41(z,next.victim)||!CanCreateNativeDisabledBucket41(z->mBoard,type))return false;
 if(slot==0&&(raw==7||raw==8)){
  if((raw==7&&next.victim.kind!=109)||(raw==8&&next.victim.kind!=106)||!CanRetireNativeSourceZombie313(z,0)||!GetNativeSourceZombie269NodePoint(z,"Shadow",next.x,next.y))return false;
  next.y-=float(GetNativeFusionPixelsY(z->mBoard));next.z=-2;
 }else if(!path||!*path||!GetNativeSourceZombie269NodePoint(z,path,next.x,next.y))return false;
 if(slot==2){if(raw==1&&!CanDisarmNativeJackbox309(z))return false;if((raw==2||raw==3)&&next.victim.kind!=75&&!GetNativeHeavyZombie313B(z))return false;
  if(raw>=4){const auto*s=GetNativeExtendedZombie313(z);if(!s||!s->initialized||s->failed||s->uniqueType!=raw)return false;}}
 items.push_back(next);return true;
}
bool Commit(Zombie*z,const Item&item)
{
 auto*d=GetNativeSourceZombieData(z);if(!d)return false;
 if(item.slot==0){z->mHelmType=HELMTYPE_NONE;z->mHelmHealth=0;if(!CommitNativeSource41ArmorEvent(z,FusionSource41ArmorEvent::FirstRemoved))return false;
  if(item.raw==7||item.raw==8){d=GetNativeSourceZombieData(z);d->beforeDying=true;return RetireNativeSourceZombie313(z,0);}return true;}
 if(item.slot==1){if(item.raw==3){z->mShieldHealth=0;return NativeHeavyZombie313BActorLoseObject(z);}z->ShowDoorArms(false);z->mShieldType=SHIELDTYPE_NONE;z->mShieldHealth=0;return CommitNativeSource41ArmorEvent(z,FusionSource41ArmorEvent::SecondRemoved);}
 if(item.raw==1)return CommitNativeJackbox309Disarm(z);
 if(item.raw==2)return NativeHeavyZombie313BActorLoseObject(z);
 if(item.raw==3)return d->kind==75?DisarmNativeSourceHypnoPickaxe75(z):NativeHeavyZombie313BActorLoseObject(z);
 // Actual LoseIronHead6985A0 is a GO removal/body renderer switch, with no
 // detached R part or damage callback. The existing renderer reads uniqueType0.
 auto*s=EditNativeExtendedZombie313(z);if(!s||s->uniqueType!=item.raw)return false;
 s->uniqueType=0;d->health=(std::min)(d->health,float(int64_t(z->mBodyMaxHealth)/3));z->mBodyHealth=NativeSourceZombieLivenessHealth(d->health);return true;
}
}
Coin* DropNativeSourceNutArmorBucket41(Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||(d->kind!=106&&d->kind!=109)||!FusionUsesSource41Zombie(d->kind))return nullptr;
 const uint8_t expected=d->kind==106?8:7;if(d->sourceFirstArmorType41!=expected||!d->sourceFirstArmorPresent41)return nullptr;
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return nullptr;
 // Source DropArmor instantiates the genuine item, then AddIron disables its
 // MonoBehaviour before Unity Start. No Bucket.Start impulse/RNG occurs here.
 return CreateNativeDisabledBucket41(z->mBoard,d->kind==106?FusionEquipmentType::Bucket:FusionEquipmentType::Helmet,x,y-float(GetNativeFusionPixelsY(z->mBoard)));
}
bool CollectNativeSourceMagnetSquashIron1494_41(Plant*p,std::vector<NativeSourceIronItem41>&out)
{
 using namespace SourceMagnetIronCollectNative41;NativePlant41Key key;if(!TryBindNativePlant41(p,key)||key.kind!=1494||!NativeSourceDamage41WorldSupported(key.board))return false;
 float cx=0,cy=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",cx,cy))return false;cy+=.5f*float(GetNativeFusionPixelsY(key.board));
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;std::vector<Item>items;
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!Alive(z)||std::abs(z->mRow-p->mRow)>2||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||!SourceTouch41(p,z,1.5f,cx,cy))continue;
  const auto*a=FindSourceMagnetAnchor41(d->kind);if(!a)return false;
  const uint8_t f=d->sourceFirstArmorType41,s=d->sourceSecondArmorType41;uint8_t u=0;if(!QueryNativeUniqueItemType41(z,u))return false;
  if((f==2||f==4||f==7||f==8)&&d->sourceFirstArmorPresent41&&!AddPlan(z,0,f,f==2||f==8?FusionEquipmentType::Bucket:FusionEquipmentType::Helmet,a->firstPath,items))return false;
  if((s==1||s==3)&&d->sourceSecondArmorPresent41&&!AddPlan(z,1,s,s==1?FusionEquipmentType::Door:FusionEquipmentType::Ladder,a->secondPath,items))return false;
  if(u>=1&&u<=5){const FusionEquipmentType kinds[]={FusionEquipmentType::None,FusionEquipmentType::Jackbox,FusionEquipmentType::Jumper,FusionEquipmentType::Pickaxe,FusionEquipmentType::IronHead,FusionEquipmentType::RedIronHead};if(!AddPlan(z,2,u,kinds[u],a->uniquePath,items))return false;}
 }
 struct Ladder {uint32_t uid;float x,y;};std::vector<Ladder>ladders;GridItem*g=nullptr;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(key.board));
 while(key.board->IterateGridItems(g))if(!g->mDead&&g->mGridItemType==GRIDITEM_LADDER&&!g->mFusionCurseLadder41&&std::abs(g->mGridY-p->mRow)<=2){
  const float x=key.board->GetCellCenterX(g->mGridX,g->mGridY)+.3f*px,y=key.board->GridToPixelY(g->mGridX,g->mGridY)+50-.6f*py;
  // Exact source Ladder prefab box .98x2.09, root scale.7, zero offset.
  const float dx=(std::max)(std::abs((x-cx)/px)-.98f*.7f*.5f,0.f),dy=(std::max)(std::abs((y-cy)/py)-2.09f*.7f*.5f,0.f);
  if(dx*dx+dy*dy<=1.5f*1.5f)ladders.push_back({key.board->mGridItems.DataArrayGetID(g),x,y});
 }
 if(items.size()+ladders.size()>key.board->mCoins.mMaxSize-key.board->mCoins.mSize||!LawnNet::NetSourceSound284Ready(key.app,83)||!LawnNet::NetSourceSound284Ready(key.app,74)||(!ladders.empty()&&!CanCreateNativeDisabledBucket41(key.board,FusionEquipmentType::Ladder)))return false;
 for(const auto&item:items){if(!World(key))return true;auto*z=ResolveNativePoisonRecipient41(item.victim);if(!z||z->mDead)continue;
  if(item.slot==0&&(item.raw==7||item.raw==8))GetNativeSourceZombieData(z)->beforeDying=true; // Source writes this before virtual DropArmor.
  Coin*c=item.slot==0&&(item.raw==7||item.raw==8)?DropNativeSourceNutArmorBucket41(z):CreateNativeDisabledBucket41(key.board,item.type,item.x,item.y);if(!c)return false;
  const NativeSourceIronItem41 ref{c->mNetId,GetNativeEquipmentData(c)->instanceToken,item.z};SourceIronStrikeNative41::Prepare(c,key,item.z,0);if(!Commit(z,item)){if(World(key))if(auto*live=ResolveNativeEquipment(key.board,ref.id,ref.token))RetireNativeEquipment(live,false);return false;}out.push_back(ref);
 }
 for(const auto&item:ladders){if(!World(key))return true;auto*g=key.board->mGridItems.DataArrayTryToGet(item.uid);if(!g||g->mDead)continue;
  auto*c=CreateNativeDisabledBucket41(key.board,FusionEquipmentType::Ladder,item.x,item.y);if(!c)return false;SourceIronStrikeNative41::Prepare(c,key,0,0);out.push_back({c->mNetId,GetNativeEquipmentData(c)->instanceToken,0});g->GridItemDie();
 }
 return true;
}
