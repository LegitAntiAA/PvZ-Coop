// Source PuffSeaShroom inherits SmallPuff, with three real serialized heads.
Projectile*CreateSeaMelee5Projectile41(Plant*,uint16_t,int,float,float);
bool PuffSea1302Search41(Plant*p)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 const float vision=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX);
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);float zx=0,zy=0;if(!z||z->mDead||z->mMindControlled||z->mRow!=p->mRow||!GetNativeSourceZombie269NodePoint(z,"axis",zx,zy))continue;
  if(zx<vision&&zx>x&&zx<x+float(4.5*kFusionBasePixelsX)&&FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),false,false))return true;}
 // Inherited Shooter.Shootable also checks real SearchBoss and GoldMagnet.
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(z&&!z->mDead&&d&&(d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return true;}
 return NativeGoldMagnet269CanTrigger(p);
}
bool PuffSea1302Init41(Plant*p)
{auto*d=GetNativePlantData(p);if(!d||d->kind!=1302||d->sourceAttribute41.ready)return false;d->sourceAttribute41.ready=true;return Drone939Assign41(p,15.f);}
Projectile*PuffSea1302Shoot41(Plant*p)
{
 Shooter33Owner41 owner(p);const auto*d=GetNativePlantData(p);const unsigned heads=d->batchMode?3:2;
 constexpr const char*paths[]={"SeaShroom_body/SeaShroom_mouth","SeaShroom_body_1/SeaShroom_mouth","SeaShroom_body_2/SeaShroom_mouth"};
 for(unsigned i=0;i<heads;++i){p=owner.P();if(!p)break;float x=0,y=0;int raw=0;
  if(!GetNativeSourcePlantNodePoint(p,paths[i],x,y)||!GetNativeSourceAttackDamage41(p,raw))return nullptr;
  if(!CreateSeaMelee5Projectile41(p,9,raw,x,y))return nullptr;}
 if(owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,57,.5f,1.f);return nullptr; // Actual return, not last bullet.
}
bool PuffSea1302Attribute41(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p||key.kind!=1302)return false;auto*d=GetNativePlantData(p);
 if(!d->batchMode)d->batchMode=1;
 else {
  const auto result=FeedNativeSourceSeaCell41(key.board,p->mPlantCol+1,p->mRow);
  if(result==NativeSourceSeaFeed41Result::Refused)return false;
  if(result==NativeSourceSeaFeed41Result::None){float x=0,y=0;p=ResolveNativeAttributePlant41(key);if(!p)return true;
   if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||!CreateNativeDroppedCard269(key.board,19,0,x,y,true))return false;}
 }
 p=ResolveNativeAttributePlant41(key);return !p||Drone939Assign41(p,15.f); // Setter AFTER real feeding/card factory.
}
