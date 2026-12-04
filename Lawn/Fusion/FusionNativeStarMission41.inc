namespace {
Sexy::Rect StarMissionSubmitRect41(const Board*b)
{const int width=(std::min)(760,b->mWidth-40),x=(b->mWidth-width)/2;return {x+width-104,77,104,22};}
bool StarMissionWorld41(const Board*b)
{
 const auto*c=GetNativeContext(b);
 return b&&b->mApp&&b->mApp->mBoard==b&&c&&c->adventure.enabled&&!c->adventureTeardown&&
  c->adventure.sourceMode41==10&&c->sourceCampaign41Key==FusionCampaign41Key{10,c->adventure.run.level}&&
  SourceStarMission41HasTarget(c->adventure.run.level);
}
int StarMissionPlantCount41(Board*b,uint16_t kind)
{
 int count=0;Plant*p=nullptr;
 while(b->IteratePlants(p)){const auto*d=GetNativePlantData(p);if(!p->mDead&&p->mIsOnBoard&&d&&d->kind==kind)++count;}
 return count;
}
bool StarMissionHasCard41(Board*b,uint16_t kind)
{
 for(const auto&packet:GetNativeContext(b)->selection.State().packets)if(packet.kind==kind)return true;
 Coin*coin=nullptr;while(b->IterateCoins(coin))if(!coin->mDead)if(const auto*d=GetNativeDroppedCard269Data(coin);d&&d->kind==kind)return true;
 return false;
}
bool StarMissionEnemyCrossed41(Board*b,int line)
{
 Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&GetNativeSourceZombieData(z)){
  float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return true;
  // Zombie.Column7152E0 uses Shadow (root only if Shadow is Unity-null),
  // then Lawnf.GetColumnFromX8847B0: I32((worldX+5.6)/1.35), no clamp.
  const float sourceX=(x-float(b->GetCellCenterX(0,z->mRow)))/float(kFusionBasePixelsX)-4.8f;
  const float column=(sourceX+5.6f)/1.35f;
  if(!std::isfinite(column)||double(column)<-2147483648.||double(column)>=2147483648.||int(column)<line)return true;
 }
 return false;
}
int StarMissionPotCount41(Board*b,bool pot,int row=-1)
{
 std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantListOrder41(b,plants))return -1;int n=0;
 for(const auto&key:plants)if(auto*p=ResolveNativeAttributePlant41(key))if(row<0||p->mRow==row){
  uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags))return -1;
  if(bool(tags&Source41Generated::Tag41_potPlant)==pot)++n;
 }
 return n;
}
int StarMissionCardCount41(Board*b)
{
 int n=int(GetNativeContext(b)->selection.State().packets.size());Coin*c=nullptr;
 while(b->IterateCoins(c))if(!c->mDead&&GetNativeDroppedCard269Data(c))++n;return n;
}
uint8_t StarMissionTarget41(Board*b)
{
 auto*c=GetNativeContext(b);auto&m=c->adventure.sourceStarMission41;const int level=c->adventure.run.level;
 switch(level){
 case 1:return StarMissionPlantCount41(b,0)>=10?1:StarMissionPlantCount41(b,1030)>=5?2:0;
 case 2:if(b->mSunMoney<1500)return 0;b->TakeSunMoney(1500);return 1;
 case 3:{
  // Source Unity Time.time: use the existing application update clock, including
  // paused/menu intervals, rather than a second mission countdown.
  const float now=float(b->mApp->mUpdateCount)*.01f,sun=float(b->mSunMoney);
  if(m.timer<0||sun<m.previousSample41||(m.timer>0&&now-m.timer>1)){m.timer=now;m.previousSample41=sun;}
  return m.timer>0&&now-m.timer<=1&&sun-m.previousSample41>=250?1:0;
 }
 case 4:return c->sourceStarDamageTotals41[1004]>9999?1:0;
 case 5:{
  if(c->adventure.wave!=10)return 0;Plant*p=nullptr;bool any=false;
  while(b->IteratePlants(p))if(!p->mDead&&p->mIsOnBoard)if(const auto*d=GetNativePlantData(p)){
   any=true;if(!SourceStarMissionPlantShort41(d->kind))return 0;
  }
  return any?1:0;
 }
 case 6:{
  int n=0;for(uint16_t kind:{uint16_t(1011),uint16_t(1012),uint16_t(1014),uint16_t(1015),uint16_t(1016)})n+=StarMissionPlantCount41(b,kind);
  return n>4?1:m.count>=25?2:0;
 }
 case 13:if(StarMissionHasCard41(b,1))m.endResult=0;return 0;
 case 14:case 16:{
  Plant*p=nullptr;while(b->IteratePlants(p))if(!p->mDead&&p->mIsOnBoard&&GetNativePlantData(p))
   if(level==14?p->mPlantCol>3:p->mPlantCol<3){m.endResult=0;break;}
  return level==14&&m.count>=12?2:0;
 }
 case 15:return m.count>9?1:0;
 case 17:{int n=0;Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&GetNativeSourceZombieData(z)&&z->mIceTrapCounter>0)++n;return n>49?1:0;}
 case 18:return m.count>99?1:0;
 case 25:{
  std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantListOrder41(b,plants))return 0;
  if(!c->adventure.wave){int water=0;for(auto key:plants)if(auto*p=ResolveNativeAttributePlant41(key))if(b->IsPoolSquare(p->mPlantCol,p->mRow))++water;if(water>7)return 1;}
  for(int col=0;col<b->GetColumnCount();++col)for(int row=0;row<GetNativeFusionRowCount(b);++row)if(b->IsPoolSquare(col,row)){
   std::vector<NativePlant41Key> cell;if(!CaptureNativeSourcePlantGridCellOrder41(b,col,row,cell))return 0;
   bool lily=false;for(auto key:cell)if(const auto*p=FindSourceSetPlantProfile41(key.kind);p&&(p->categories&(1u<<7)))lily=true;
   if(!lily)return 0;
  }
  return 2;
 }
 case 26:return m.count>0?1:c->sourceStarDamageTotals41[1250]>=10001?2:0;
 case 27:{int count=0;if(!QueryNativeSourceCampaignPlantCount41(b,count))return 0;if(count>12)m.endResult=0;return 0;}
 case 28:{std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantListOrder41(b,plants))return 0;
  for(auto key:plants)if(auto*p=ResolveNativeAttributePlant41(key))if(!b->IsPoolSquare(p->mPlantCol,p->mRow)){m.endResult=0;break;}
  return m.count>=15?2:0;
 }
 case 29:{int n=0;std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantListOrder41(b,plants))return 0;
  for(auto key:plants)if(auto*p=ResolveNativeAttributePlant41(key))if(p->mPlantHealth<100)++n;
  return n>14?1:m.count>=100?2:0;
 }
 case 30:return c->sourceStarDamageTotals41[1063]>9999?1:0;
 case 37:if(c->sourceSunConsumedStatistics41>500)m.endResult=0;return 0;
 case 38:{
  if(!StarMissionHasCard41(b,20))return 1;int count=0;
  // Actual target enumerates each IGrid.GetPlants, including a genuine
  // double-cell plant in each cell; a unique global list would change this.
  for(int col=0;col<b->GetColumnCount();++col)for(int row=0;row<GetNativeFusionRowCount(b);++row){
   std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantGridCellOrder41(b,col,row,plants))return 0;
   count+=int(plants.size());
  }
  return count>=100?2:0;
 }
 case 39:{FusionCampaign41Settings settings;if(!QueryNativeSourceCampaignSettings41(b,settings))return 0;
  if(StarMissionEnemyCrossed41(b,settings.redLineColumn))m.endResult=0;
  return c->sourceStarDamageTotals41[1079]>=40001?2:0;
 }
 case 40:return m.count>9?1:0;
 case 41:return m.count>299?1:c->sourceStarDamageTotals41.contains(1437)?2:0;
 case 42:if(m.count>1)m.endResult=0;return 0;
 case 49:if(StarMissionPotCount41(b,true)<25)m.endResult=0;return StarMissionCardCount41(b)<7?1:0;
 case 50:return !c->adventure.wave&&StarMissionPotCount41(b,false)>9?1:StarMissionPotCount41(b,true)>=40?2:0;
 case 51:return m.count>49?1:0;
 case 52:if(c->sourceStarDamageTotals41[1118]>39999)return 1;
  if(StarMissionPotCount41(b,false,1)!=0||StarMissionPotCount41(b,false,3)!=0)m.endResult=0;return 0;
 case 53:{if(m.count>49)return 1;FusionCampaign41Settings settings;if(!QueryNativeSourceCampaignSettings41(b,settings))return 0;
  if(StarMissionEnemyCrossed41(b,settings.redLineColumn))m.endResult=0;return 0;}
 case 54:return !StarMissionHasCard41(b,1)?2:c->money>29999?1:0;
 case 61:if(m.count>=5)return 1;if(StarMissionPlantCount41(b,35)>=10&&c->adventure.wave==c->adventure.maximumWaves)m.endResult=2;return 0;
 case 62:return StarMissionPlantCount41(b,36)>=10?1:c->sourceStarDamageTotals41[36]>=30000?2:0;
 case 63:{
  if(m.count>=10000)return 1;const float now=float(b->mApp->mUpdateCount)*.01f,damage=float(c->sourceStarDamageTotals41[33]);
  if(m.timer<0||m.previousSample41>damage||(m.timer>0&&now-m.timer>1)){m.timer=now;m.previousSample41=damage;}
  return m.timer>0&&now-m.timer<=1&&damage-m.previousSample41>=1000?2:0;
 }
 case 64:if(m.count>=20)return 1;if(StarMissionPlantCount41(b,37)>=10&&c->adventure.wave==c->adventure.maximumWaves)m.endResult=2;return 0;
 case 65:case 66:return m.count>=30?1:0;
 }
 return 0;
}
void UpdateSourceStarMission41(Board*b,bool end)
{
 if(!StarMissionWorld41(b)||b->mApp->NetIsClient())return;
 auto&m=GetNativeContext(b)->adventure.sourceStarMission41;if(m.complete)return;
 if(end)m.end=true;
 if(!m.end)m.result=StarMissionTarget41(b);
 else if(m.endResult)m.result=m.endResult;
 if(m.result)m.complete=true;
 if(m.startEndResult&&!m.endResult)m.startEndResult=0; // Consumed source failure presentation witness.
}
}
bool HandleNativeSourceStarMissionSubmit41(Board*b)
{
 if(!StarMissionWorld41(b)||!Playing(b)||b->mApp->NetIsClient()||b->mTimeStopCounter>0)return false;
 auto*c=GetNativeContext(b);const auto level=c->adventure.run.level;const auto*profile=FindSourceStarSubmit41(level);
 if(!profile||c->adventure.sourceStarMission41.end||c->adventure.sourceStarMission41.complete||c->adventure.run.over)return false;
 std::vector<NativePlant41Key> plants,matching;if(!CaptureNativeSourcePlantListOrder41(b,plants))return false;
 for(const auto&key:plants)if(key.kind==profile->kind)matching.push_back(key);
 auto*app=b->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=c->epoch;
 const auto same=[&](){return app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch;};
 if(profile->firstCount){if(matching.size()<profile->firstCount)return true;matching.resize(profile->firstCount);}
 // Source82C450 snapshots GetPlants(type,board), then Die0 in reverse order.
 // The returned count is the ORIGINAL list size, even if a callback removes
 // another matching plant. Source-null/dead generations are never rebound.
 if(profile->firstCount){ // Snow65/66 own onSubmit explicitly consumes first5 in forward source-list order.
  for(const auto&key:matching){if(!same())return true;if(auto*p=ResolveNativeAttributePlant41(key))p->Die(0);if(!same())return true;}
 }else for(auto i=matching.rbegin();i!=matching.rend();++i){if(!same())return true;if(auto*p=ResolveNativeAttributePlant41(*i))p->Die(0);if(!same())return true;}
 auto&m=GetNativeContext(b)->adventure.sourceStarMission41;
 m.submitCount=std::bit_cast<int32_t>(uint32_t(m.submitCount)+uint32_t(matching.size()));
 if(m.submitCount>=profile->need){m.result=profile->result;m.complete=true;LawnNet::NetPlaySourceSound284(app,125,.5f,1.f);}
 return true;
}
void RecordNativeSourceSunConsumed41(Board*b,int32_t value)
{
 auto*c=GetNativeContext(b);if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!c||!c->adventure.enabled||c->adventure.sourceMode41!=10)return;
 c->sourceSunConsumedStatistics41=std::bit_cast<int32_t>(uint32_t(c->sourceSunConsumedStatistics41)+uint32_t(value));
}
void AddNativeSourceStarMissionCount41(Board*b,int level,int32_t value)
{
 if(!StarMissionWorld41(b)||b->mApp->NetIsClient()||GetNativeContext(b)->adventure.run.level!=level)return;
 auto&m=GetNativeContext(b)->adventure.sourceStarMission41;
 m.count=std::bit_cast<int32_t>(uint32_t(m.count)+uint32_t(value)); // Actual unchecked I32 counter.
}
void ReportNativeSourceDamageReporter41(Board*b,int report,int64_t damage)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||report<0||report>65535)return;
 auto*c=GetNativeContext(b);if(!c||!c->epoch||c->adventureTeardown)return;
 auto&total=c->sourceStarDamageTotals41[uint16_t(report)];total=std::bit_cast<int64_t>(uint64_t(total)+uint64_t(damage));
 // Ordinary profile has no Travel9/1004/2005 or talent44..46 writers.
}
void ReportNativeSourceStarMissionDamage41(Board*b,int report,int64_t damage,int type)
{
 if(!StarMissionWorld41(b)||b->mApp->NetIsClient()||report<0)return;
 const auto*profile=FindSourceSetPlantProfile41(uint16_t(report));if(!profile||(profile->categories&(1u<<25)))return;
 ReportNativeSourceDamageReporter41(b,report,type==14?5000:damage);
}
bool GetNativeSourceStarMissionResult41(const Board*b,int level,uint8_t result)
{
 const auto*c=GetNativeContext(b);
 return c&&c->adventure.enabled&&c->adventure.sourceMode41==10&&result>=1&&result<=2&&
  SourceStarMissionResult41(c->adventure.profile.sourceStarMissionResults41,level)==result;
}
void DrawNativeSourceStarMission41(Board*b,Sexy::Graphics*g)
{
 DrawNativeSourceNextWave45_41(b,g);DrawNativeSourceNpcCards22_41(b,g);DrawNativeSourceHammer19_41(b,g);
 if(!g||!StarMissionWorld41(b)||!Sexy::FONT_BRIANNETOD12||b->mApp->mGameScene!=SCENE_PLAYING)return;
 const auto&session=GetNativeContext(b)->adventure;const auto&m=session.sourceStarMission41;
 const auto key="fusion.star_mission_"+std::to_string(session.run.level);
 const auto text=LawnModText::Text(key.c_str());SexyString status;
 const auto*submit=FindSourceStarSubmit41(session.run.level);const bool canSubmit=submit&&!m.complete&&!m.end;
 if(m.complete)status=LawnModText::Text("fusion.star_mission_done")+(m.result==1?_S("A"):_S("B"));
 else if(SourceStarMission41InitialEnd(session.run.level)&&!m.endResult)status=LawnModText::Text("fusion.star_mission_failed");
 else if(session.run.level==6||session.run.level==14||session.run.level==15||session.run.level==18||session.run.level==26||session.run.level==28||session.run.level==29||session.run.level==40||session.run.level==41||session.run.level==42||session.run.level==51||session.run.level==53)status=LawnModText::Text("fusion.star_mission_count")+Sexy::StringToSexyString(std::to_string(m.count));
 if(canSubmit){const auto description=LawnModText::Text(("fusion.star_submit_"+std::to_string(session.run.level)).c_str());status=status.empty()?description:status+_S(" | ")+description;}
 const int width=(std::min)(760,b->mWidth-40),x=(b->mWidth-width)/2;
 g->PushState();g->SetColor(Sexy::Color(30,24,17,210));g->FillRect(x,77,width,status.empty()?22:39);
 NetUi::Literal(g,Sexy::FONT_BRIANNETOD12,NetUi::Fit(Sexy::FONT_BRIANNETOD12,text,width-(canSubmit?120:16)),b->mWidth/2-(canSubmit?52:0),93,NetUi::Cream(),0);
 if(canSubmit){const auto r=StarMissionSubmitRect41(b);g->SetColor(Sexy::Color(71,97,46));g->FillRect(r);
  const auto label=LawnModText::Text("fusion.star_mission_submit")+Sexy::StringToSexyString(" "+std::to_string(m.submitCount)+"/"+std::to_string(submit->need));
  NetUi::Literal(g,Sexy::FONT_BRIANNETOD12,NetUi::Fit(Sexy::FONT_BRIANNETOD12,label,r.mWidth-8),r.mX+r.mWidth/2,93,NetUi::Cream(),0);}
 if(!status.empty())NetUi::Literal(g,Sexy::FONT_BRIANNETOD12,status,b->mWidth/2,109,m.complete?Sexy::Color(150,240,130):NetUi::Cream(),0);
 g->PopState();
}
