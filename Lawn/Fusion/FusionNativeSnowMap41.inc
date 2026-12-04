namespace {
struct SnowWorld41 {
 Board*b;LawnApp*app;uint64_t serial;uint32_t epoch;
 explicit SnowWorld41(Board*p):b(p),app(p->mApp),serial(GetNativeContextLifetimeSerial41(p)),epoch(GetNativeContext(p)->epoch){}
 bool Same()const{if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return false;const auto*c=GetNativeContext(b);return c&&c->epoch==epoch;}
};
bool SnowHost41(const Board*b)
{
 const auto*c=GetNativeContext(b);const auto*d=c&&c->sourceCampaign41Enabled?FindFusionCampaign41(c->sourceCampaign41Key):nullptr;
 return b&&b->mApp&&b->mApp->mBoard==b&&!b->mApp->NetIsClient()&&c&&d&&
  (d->scene==18||d->scene==20||d->scene==40)&&!c->adventureTeardown&&NativeSourceDamage41WorldSupported(b);
}
void SnowInfluence41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d)return;
 switch(d->kind){case 1468:InfluenceNativeSourcePlantwalker41ByIce(p);break;
 case 1469:InfluenceNativeSourceSwordByIce1469_41(p);break;
 case 1470:InfluenceNativeSourceWaterShield1470ByIce41(p);break;
 case 1479:InfluenceNativeLichen41ByIce(p);break;default:break;} // Actual base InfluenceByBigsnow is empty.
}
bool SnowFreeze41(Board*b)
{
 SnowWorld41 world(b);std::vector<NativePlant41Key> plants;
 if(!CaptureNativeSourcePlantListOrder41(b,plants))return false;
 for(const auto&key:plants){if(!FusionUsesSource41Plant(key.kind))return false;if(auto*p=ResolveNativeAttributePlant41(key))SnowInfluence41(p);if(!world.Same())return true;}
 for(int row=0;row<GetNativeFusionRowCount(b);++row){
  if(!CaptureNativeSourcePlantListOrder41(b,plants))return false;
  plants.erase(std::remove_if(plants.begin(),plants.end(),[&](const auto&key){const auto*p=ResolveNativeAttributePlant41(key);return !p||p->mRow!=row;}),plants.end());
  std::stable_sort(plants.begin(),plants.end(),[&](const auto&a,const auto&z){return ResolveNativeAttributePlant41(a)->mPlantCol<ResolveNativeAttributePlant41(z)->mPlantCol;});
  for(const auto&key:plants){auto*p=ResolveNativeAttributePlant41(key);if(!p)continue;
   // Actual37/947/1221/1222/1227/1259/1403: raw attributeCount+=59, TryBeDisable(1,false).
   switch(key.kind){case 37:case 947:case 1221:case 1222:case 1227:case 1259:case 1403:{
    auto*d=GetNativePlantData(p);d->sourceAttributeCount41=std::bit_cast<int32_t>(uint32_t(d->sourceAttributeCount41)+59U);
    if(!DisableNativePlant363(p,100))return false;break;}
   default:SnowInfluence41(p);break;}
   if(!world.Same())return true;p=ResolveNativeAttributePlant41(key);if(!p)continue;
   if(!CanFreezeNativeSourcePlant41(p,false))continue;
   const auto*frozen=FreezeNativeSourcePlant41(p,false);if(!world.Same())return true;
   if(!frozen)return false;break; // Actual first successful FreezePlant per row.
  }
 }
 return true;
}
int SnowBirdCount41(uint16_t level){return level==10?0:level<=12?2:level<=15?3:4;}
bool SnowBossStart41(Board*b)
{
 auto*c=GetNativeContext(b);FusionCampaign41Settings settings;
 if(!c||!FusionCampaign41InitialSettings(c->sourceCampaign41Key,settings))return false;
 if(!FusionCampaign41HasTag(settings,FusionCampaign41Field::snowBoss))return true;
 const int maximumHealth=c->adventure.sourceMode41==8?60000:90000;
 SnowWorld41 world(b);NativeSourceZombieSpawnRequest request;request.kind=228;request.row=2;
 // CreateZombie.SetZombie resolves its9.9 sentinel to last Mouse columnX+2.6.
 // SetZombiePosition459280 aligns the actual child named Shadow. The native
 // positioned factory consumes that same shadow anchor in BOARD PIXELS.
 const float lastColumnX=float(b->GetColumnCount()-1)*1.35f-4.8f;
 const float sourceX=lastColumnX+2.6f;float sourceY=0,pixelX=0,pixelY=0;
 if(!NativeSourceRowLandY313(b,sourceX,request.row,sourceY)||
    !NativeSourcePointToBoard313(b,request.row,float(b->GridToPixelY(0,request.row)+50),sourceX,sourceY,pixelX,pixelY))return false;
 request.positioned=true;request.shadowX=pixelX;request.withEffect=false;
 auto*z=SpawnNativeSourceZombie(b,request);if(!world.Same())return true;
 return z&&InitializeNativeSourceSnowBoss22841(z,maximumHealth);
}
bool SnowRegisteredStart41(Board*b)
{
 auto*c=GetNativeContext(b);if(c->adventure.sourceMode41!=8||c->adventure.run.level<10||c->adventure.run.level>18)return true;
 const auto level=c->adventure.run.level;SnowWorld41 world(b);
 if(level==14){static constexpr int preplants[][3]={{3,2,1467},{4,2,1469}};for(const auto&cell:preplants){
   if(!TryCreateNativeSourceFreeSet41(b,cell[0],cell[1],uint16_t(cell[2])))return false;if(!world.Same())return true;
  }}
 std::vector<int>rows;for(int row=0;row<GetNativeFusionRowCount(b);++row)rows.push_back(row);
 for(int i=0;i<SnowBirdCount41(level);++i){const int choice=RandRangeInt(0,int(rows.size())-1),row=rows[size_t(choice)];rows.erase(rows.begin()+choice);
  const int column=RandRangeInt(b->GetColumnCount()-5,b->GetColumnCount()-2);
  Plant*result=nullptr;const auto status=TryCreateNativeSourceSetPlant41(b,column,row,4001,result);
  if(!world.Same())return true;if(status==NativeSourceExistingPlacement41Result::Unavailable)return false;
 }
 if(level==10&&!StartNativeSourceBigSnow41(b,true))return false;
 return true;
}
}
bool NativeSourceSnowMap41Present(const Board*b)
{
 const auto*c=GetNativeContext(b);const auto*d=c&&c->sourceCampaign41Enabled?FindFusionCampaign41(c->sourceCampaign41Key):nullptr;
 return b&&b->mApp&&b->mApp->mBoard==b&&c&&!c->adventureTeardown&&d&&(d->scene==18||d->scene==20||d->scene==40);
}
bool NativeSourceBlizzard41(const Board*b)
{const auto*c=GetNativeContext(b);return NativeSourceSnowMap41Present(b)&&c&&c->sourceSnowMap41.blizzard;}
bool StartNativeSourceBigSnow41(Board*b,bool quick)
{
 if(!SnowHost41(b))return false;SnowWorld41 world(b);
 // Both BigSnow and QuickSnow start the same actual BigSnow task. Replacing
 // that task cancels its old ramp; QuickSnow additionally freezes immediately.
 if(!TriggerNativeSourceBigSnow20_41(b))return false;if(!world.Same())return true;
 auto&s=GetNativeContext(b)->sourceSnowMap41;s.blizzard=true;s.ramping=true;
 s.rampRemaining=4.98f;s.rampTick=.02f;s.emission=50;s.nextEmission=50.5f;
 if(quick){s.timer=1;s.emission=200;s.bigSnow=true;return SnowFreeze41(b);}return true;
}
bool StepNativeSourceSnowMap41(Board*b)
{
 if(!SnowHost41(b)||b->mPaused||b->mApp->mGameScene!=SCENE_PLAYING)return true;
 SnowWorld41 world(b);auto*c=GetNativeContext(b);
 if(!c->sourceSnowMap41.started){
  c->sourceSnowMap41.started=true;
  if(!SnowBossStart41(b))return false;if(!world.Same())return true;
  if(!SnowRegisteredStart41(b))return false;if(!world.Same())return true;
 }
 auto&s=GetNativeContext(b)->sourceSnowMap41;s.elapsed+=.01f;
 if(s.bigSnow){s.timer-=.01f;if(s.timer<0){s.timer=1;s.emission-=5;
  if(s.emission<30){s.emission=30;s.bigSnow=false;s.blizzard=false;}}}
 bool freeze=false;if(s.ramping){s.rampTick-=.01f;if(s.rampTick<=0){
  if(s.rampRemaining>0){s.emission=s.nextEmission;s.nextEmission+=.5f;s.rampRemaining-=.02f;s.rampTick=.02f;}
  else{s.ramping=false;s.bigSnow=true;freeze=true;}}}
 if(freeze&&!SnowFreeze41(b))return false;if(!world.Same())return true;
 c=GetNativeContext(b);if(c->adventure.sourceMode41!=8||c->adventure.run.level<10||c->adventure.run.level>18)return true;
 for(int row=0;row<GetNativeFusionRowCount(b);++row){
  c=GetNativeContext(b);auto&task=c->sourceSnowMap41.legions[size_t(row)];
  if(!task.started){if(c->sourceSnowMap41.elapsed<5.f+30.f*row)continue;task.started=true;}
  if(task.uid){if(b->mPlants.DataArrayTryToGet(task.uid))continue;task.uid=0;task.waiting=true;task.remaining=30;}
  if(task.waiting){task.remaining-=.01f;if(task.remaining>0)continue;task.waiting=false;}
  auto*p=TryCreateNativeSourceFreeSet41(b,0,row,4000);if(!world.Same())return true;if(!p)return false;
  GetNativeContext(b)->sourceSnowMap41.legions[size_t(row)].uid=b->mPlants.DataArrayGetID(p);
 }
 return true;
}
