namespace {
bool CampaignRewards41(const Board*b)
{
 const auto*c=GetNativeContext(b);
 return b&&b->mApp&&b->mApp->mBoard==b&&c&&c->adventure.enabled&&!c->adventureTeardown&&
  c->adventure.sourceMode41==10&&c->sourceCampaign41Key==FusionCampaign41Key{10,c->adventure.run.level};
}
struct CampaignRewardWorld41 {
 Board*b;LawnApp*app;uint64_t serial;uint32_t epoch;
 explicit CampaignRewardWorld41(Board*board):b(board),app(board->mApp),serial(GetNativeContextLifetimeSerial41(board)),epoch(GetNativeContext(board)->epoch){}
 bool Same()const {const auto*c=app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial?GetNativeContext(b):nullptr;return c&&c->epoch==epoch;}
};
bool CampaignMixAncestor41(uint16_t kind,uint16_t parent,std::vector<uint16_t>&seen)
{
 if(kind==parent)return true;
 if(std::find(seen.begin(),seen.end(),kind)!=seen.end())return false;seen.push_back(kind);
 for(const auto&r:sourceSetSplits41)if(r.result==kind)return CampaignMixAncestor41(r.first,parent,seen)||CampaignMixAncestor41(r.second,parent,seen);
 return false;
}
bool CampaignDamage29_41(const Plant*p,uint32_t tags,float&bonus)
{
 bonus=0;auto*b=p->mBoard;const auto*d=GetNativePlantData(p);
 if(GetNativeSourceStarMissionResult41(b,27,1)){int count=0;if(!QueryNativeSourceCampaignPlantCount41(b,count))return false;if(count<13)bonus=.2f;}
 if(tags&Source41Generated::Tag41_flyingPlant){
  if(GetNativeSourceStarMissionResult41(b,40,2))bonus+=.3f;
  if(GetNativeSourceStarMissionResult41(b,28,1))bonus+=.2f;
 }
 if(GetNativeSourceStarMissionResult41(b,41,2)){std::vector<uint16_t>seen;if(CampaignMixAncestor41(d->kind,23,seen))bonus+=.2f;}
 return true;
}
bool CampaignFreshPlant41(Board*b,int col,int row,uint16_t kind)
{
 if(!b->IsValidGridCell(col,row)||!FusionUsesSource41Plant(kind)||!EnsureNativePlantVisuals(b,kind))return false;
 if(!b->mPlants.mBlock||b->mPlants.mSize>=b->mPlants.mMaxSize)return false;
 CampaignRewardWorld41 world(b);NativePlantData fresh;fresh.kind=kind;fresh.owner=LawnNet::NET_SHARED_OWNER;
 auto*p=b->AddPlant(col,row,GetNativeSeedForPlant(kind),SEED_NONE,&fresh);if(!world.Same())return true;
 const auto*d=GetNativePlantData(p);if(!p||p->mDead||!p->mNetId||!d||d->kind!=kind||d->instanceToken!=b->mPlants.DataArrayGetID(p))return false;
 NativeBatchPlantPlaced(p);return true;
}
}
bool QueryNativeSourceCampaignPlantCount41(Board*b,int&count)
{
 std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantListOrder41(b,plants))return false;
 count=int(plants.size());return true;
}
bool ApplyNativeSourceCampaignReinforce41(Plant*p)
{
 if(!p||!CampaignRewards41(p->mBoard))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||key.app->NetIsClient()||p->mNetGhost)return false;
 auto*d=GetNativePlantData(p);uint32_t tags=0;if(!d||!TryGetNativeSourcePlantTags41(p,tags))return false;
 if((tags&Source41Generated::Tag41_nutPlant)&&GetNativeSourceStarMissionResult41(key.board,4,1)){
  if(!ModifyNativeSourcePlantDamage41(p,28,1.f))return false;
  p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
 }
 // Source OnCreate/Pot dictionary writes precede parent Start/Reinforce29.
 // Preserve their real insertion order in the existing shared dictionary.
 float bonus=0;if(!CampaignDamage29_41(p,tags,bonus)||!ModifyNativeSourcePlantDamage41(p,29,bonus))return false;
 p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
 const auto*profile=FindSourceSetPlantProfile41(d->kind);
 if(profile&&(profile->categories&(1u<<25))&&GetNativeSourceStarMissionResult41(key.board,53,2)){
  const double maxAdd=double(float(p->mPlantMaxHealth)*.1f),hpAdd=double(float(p->mPlantHealth)*.1f);
  if(maxAdd>INT32_MAX-p->mPlantMaxHealth||hpAdd>INT32_MAX-p->mPlantHealth)return false;
  p->mPlantMaxHealth+=int(maxAdd);p->mPlantHealth+=int(hpAdd);
 }
 if((tags&Source41Generated::Tag41_pumpkinPlant)&&GetNativeSourceStarMissionResult41(key.board,42,2))d->sourceDamage41.defence*=.7f;
 if((tags&Source41Generated::Tag41_potatoPlant)&&GetNativeSourceStarMissionResult41(key.board,5,2)){
  auto*clock=EditNativeAttributeClock41(p);
  if(!clock||!clock->ready)return false;
  if(clock->remaining>.5f){SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(*clock,.5f,next))return false;*clock=next;}
 }
 if(SourceStarMissionPlantShort41(d->kind)&&!(tags&Source41Generated::Tag41_potPlant)&&GetNativeSourceStarMissionResult41(key.board,5,1)){
  // Source CreateItems.SetItem13 is the actual TinySun5, never a currency write.
  if(!EmitNativeSourceSun(p,13,false))return false;
  p=ResolveNativeAttributePlant41(key);if(!p)return true;
 }
 return true;
}
bool ApplyNativeSourceCampaignBoardStart41(Board*b,std::string*error)
{
 if(!CampaignRewards41(b)||b->mApp->NetIsClient())return true;
 const auto*c=GetNativeContext(b);const auto*d=FindFusionCampaign41(c->sourceCampaign41Key);if(!d)return false;
 CampaignRewardWorld41 world(b);
 const int within=(int(d->key.level)-1)%12;
 if(within<6){
  if(GetNativeSourceStarMissionResult41(b,2,2)&&!CampaignFreshPlant41(b,0,1,1))return false;if(!world.Same())return true;
  if(GetNativeSourceStarMissionResult41(b,1,1)&&!CampaignFreshPlant41(b,0,0,d->basePlant))return false;if(!world.Same())return true;
  if(GetNativeSourceStarMissionResult41(b,49,2))for(int row=0;row<d->rows;++row){if(!CampaignFreshPlant41(b,3,row,1184))return false;if(!world.Same())return true;}
 }
 if(GetNativeSourceStarMissionResult41(b,2,1))b->mSunMoney+=75;
 // Board.SetPrePlants47D230: source isRoof&&!isIZ always creates Pot27 in
 // columns0..2, row0..rowCount-1. Star does not enter the mode0 first-roof
 // tutorial branch which adds two more columns. Retain the source column/row
 // order; these are actual fresh plants with ordinary initializer callbacks.
 if(d->scene==4)for(int col=0;col<3;++col)for(int row=0;row<d->rows;++row){
  if(!CampaignFreshPlant41(b,col,row,27))return false;if(!world.Same())return true;
 }
 (void)error;return true;
}
bool ApplyNativeSourceCampaignGameStart41(Board*b)
{
 if(!CampaignRewards41(b)||b->mApp->NetIsClient())return true;
 auto*c=GetNativeContext(b);if(c->sourceCampaignStartRewards41)return true;
 c->sourceCampaignStartRewards41=true;CampaignRewardWorld41 world(b);
 if(c->sourceCampaign41Key==FusionCampaign41Key{10,71}){
  // AnimUIOver.Die: exact row2, root sentinel9.9, actual UltimateSnowZombie228.
  NativeSourceZombieSpawnRequest request;request.kind=228;request.row=2;request.positioned=true;
  request.shadowX=float(b->GetCellCenterX(b->GetColumnCount()-1,2))+2.6f*kFusionBasePixelsX;
  auto*z=SpawnNativeSourceZombie(b,request);if(!world.Same())return true;auto*d=GetNativeSourceZombieData(z);
  if(!z||!d||d->kind!=228)return false;
  float rootX=0,rootY=0;if(!GetNativeSourceZombie269NodePoint(z,"",rootX,rootY))return false;
  z->mPosX+=request.shadowX-rootX;z->mX=int(z->mPosX);
  z->mBodyMaxHealth=z->mBodyHealth=90000;d->health=90000;d->sourceBaseAttackDamage41=100;d->sourceSnowBoss22841=true;
 }
 if(GetNativeSourceStarMissionResult41(b,49,1)&&!ApplyNativeSourceStarCardDiscount49_41(b))return false;
 if(GetNativeSourceStarMissionResult41(b,15,1)){
  // Source884480 is GetBoxXFromColumn(0), not a random-box selector.
  for(int row=0;row<GetNativeFusionRowCount(b);++row){
   NativeSourceZombieSpawnRequest request;request.kind=b->mPlantRow[row]==PLANTROW_POOL?13:4;request.row=row;request.friendly=true;request.positioned=true;
   request.shadowX=float(b->GetCellCenterX(0,row));
   auto*z=SpawnNativeSourceZombie(b,request);if(!z){if(!world.Same())return true;return false;}
   if(!world.Same())return true;
   float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return false;
   z->mPosX+=request.shadowX-x;z->mX=int(z->mPosX); // Actual ROOT coordinate, not its nonzero Shadow offset.
  }
 }
 if(GetNativeSourceStarMissionResult41(b,54,2)&&b->mSunMoney>100){
  const int32_t old=b->mSunMoney;b->mSunMoney=100;
  const int32_t delta=std::bit_cast<int32_t>((uint32_t(old)-100U)*50U);
  if(!CreditNativeSourceMoney41(b,float(delta)))return false;
 }
 return true;
}
bool ApplyNativeSourceCampaignZombieData41(Board*b,Zombie*z,bool friendly,NativeSourceZombieData&data)
{
 if(!b||!z||!FusionUsesSource41Zombie(data.kind))return true;
 const bool ownAttack=data.kind==94||data.kind==132||data.kind==220||data.kind==241||data.kind==249;
 const auto*profile=FindFusionZombieProfile(data.kind);if(!profile)return false;
 if(!ownAttack)data.sourceBaseAttackDamage41=profile->biteDamage;
 FusionCampaign41Settings settings;if(!QueryNativeSourceCampaignSettings41(b,settings))return true;
 // CreateZombie.SetZombie458F50 halves the freshly instantiated root, without
 // calling BeSmall or applying a second health reduction. This also covers
 // friendly births; GetZombieData(true) itself keeps their original health.
 if(FusionCampaign41HasTag(settings,FusionCampaign41Field::smallZombie))z->mScaleZombie*=.5f;
 if(friendly)return true;
 float health=settings.zombieHealth>0?settings.zombieHealth:1.f,damage=(std::max)(1.f,settings.zombieDamage);
 if(data.kind!=105&&data.kind!=110&&data.kind!=215){health*=float(data.sourceLevel41);damage*=float(data.sourceLevel41);}
 if(FusionCampaign41HasTag(settings,FusionCampaign41Field::smallZombie))health*=.33f;
 const auto scale=[&](int value,int&out){const float result=float(value)*health;if(!std::isfinite(result)||result<0||double(result)>=2147483648.)return false;out=int(result);return true;};
 int body=0,first=0,second=0;
 if(!scale(z->mBodyMaxHealth,body)||!scale(z->mHelmMaxHealth,first)||!scale(z->mShieldMaxHealth,second))return false;
 z->mBodyHealth=z->mBodyMaxHealth=body;z->mHelmHealth=z->mHelmMaxHealth=first;z->mShieldHealth=z->mShieldMaxHealth=second;data.health=float(body);
 if(!ownAttack){const float attack=float(profile->biteDamage)*damage;
  if(!std::isfinite(attack)||double(attack)>=2147483648.)return false;data.sourceBaseAttackDamage41=int(attack);}
 else if(damage!=1.f)return false; // Their actual GetZombieData/Start ownership must be bound before admitting a non-unit multiplier.
 data.originSpeed*=settings.zombieSpeed;
 return std::isfinite(data.originSpeed)&&data.originSpeed>=0;
}
bool CanApplyNativeSourceCampaignZombieData41(Board*b,uint16_t kind,bool friendly)
{
 if(friendly||!FusionUsesSource41Zombie(kind))return true;FusionCampaign41Settings settings;
 if(!QueryNativeSourceCampaignSettings41(b,settings))return true;
 return (kind!=94&&kind!=132&&kind!=220&&kind!=241&&kind!=249)||(std::max)(1.f,settings.zombieDamage)==1.f;
}
