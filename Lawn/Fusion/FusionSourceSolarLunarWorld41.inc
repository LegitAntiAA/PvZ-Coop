namespace {
struct SolarLunarWorld41 {
 LawnApp*app;Board*b;uint64_t serial;uint32_t epoch,uid;uint16_t net;
 explicit SolarLunarWorld41(Projectile*p):app(p->mApp),b(p->mBoard),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),uid(b->mProjectiles.DataArrayGetID(p)),net(p->mNetId){}
 bool Same()const{const auto*c=app&&app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial?GetNativeContext(b):nullptr;return c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile*P()const{if(!Same())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);const auto*s=GetNativeWorldRemainder269AuxState(p);return p&&!p->mDead&&p->mNetId==net&&s&&s->family==NativeWorldRemainder269Family::SolarLunar41&&s->instanceToken==uid?p:nullptr;}
};
Projectile* SolarLunarInstance41(const Board*b,bool lunar){
 const auto*c=GetNativeContext(b);if(!b||!b->mApp||b->mApp->mBoard!=b||!c)return nullptr;
 for(const auto&[uid,s]:c->worldRemainder269Aux){if(s.family!=NativeWorldRemainder269Family::SolarLunar41||(s.type!=0)!=lunar||s.instanceToken!=uid)continue;
  auto*p=const_cast<Board*>(b)->mProjectiles.DataArrayTryToGet(uid);if(p&&!p->mDead&&p->mNetId)return p;}
 return nullptr;
}
bool SolarLunarPlants41(Board*b,std::vector<NativePlant41Key>&plants){return CaptureNativeSourcePlantListOrder41(b,plants,true);}
int SolarLunarCount41(Board*b,uint16_t kind){std::vector<NativePlant41Key> plants;if(!SolarLunarPlants41(b,plants))return 0;int n=0;for(const auto&key:plants)if(key.kind==kind)++n;return n;}
bool SolarLunarRedBirth41(Board*b){
 constexpr uint16_t kinds[]={203,204,225,36,209};int row=0;
 for(;row<GetNativeFusionRowCount(b);++row)if(b->GetGridSquareTypeAt(0,row)!=GRIDSQUARE_POOL)break;
 if(row==GetNativeFusionRowCount(b))return true; // GetFreeBoxes then has no water cells to summon into.
 for(uint16_t kind:kinds){NativeSourceZombieSpawnRequest r;r.kind=kind;r.row=row;r.friendly=true;r.positioned=true;r.shadowX=float(b->GetCellCenterX(0,row));if(!CanSpawnNativeSourceZombie(b,r))return false;}return true;
}
bool SolarLunarHeal41(const SolarLunarWorld41&w){
 std::vector<NativePlant41Key> plants;if(!SolarLunarPlants41(w.b,plants))return false;
 const int n=(std::max)(1,SolarLunarCount41(w.b,955));const int amount=n*(NativeSourceSolarLunarPresent41(w.b,false)?100:50);
 NativePlant41Key lowest;bool have=false;float ratio=(std::numeric_limits<float>::max)();
 for(const auto&key:plants){if(!w.P())return true;NativePlant41Facts f;if(!TryReadNativePlant41(key,f))continue;auto*p=w.b->mPlants.DataArrayTryToGet(key.fullUid);if(!p)continue;
  if(p->mPlantHealth<p->mPlantMaxHealth)(void)RecoverNativeSourcePlantAllocated41(key,amount);
  if(!w.P())return true;if(!TryReadNativePlant41(key,f))continue;p=w.b->mPlants.DataArrayTryToGet(key.fullUid);if(!p||p->mPlantMaxHealth==0)continue;
  const float value=float(p->mPlantHealth)/float(p->mPlantMaxHealth);if(value<ratio){ratio=value;lowest=key;have=true;}}
 if(have&&w.P()){auto*p=w.b->mPlants.DataArrayTryToGet(lowest.fullUid);NativePlant41Facts f;
  if(TryReadNativePlant41(lowest,f)&&p&&p->mPlantHealth<p->mPlantMaxHealth)(void)RecoverNativeSourcePlantAllocated41(lowest,amount*2);}
 return true;
}
bool SolarLunarSummon41(const SolarLunarWorld41&w){
 std::vector<std::pair<int,int>> cells;const int columns=w.b->GetColumnCount(),rows=GetNativeFusionRowCount(w.b);
 for(int col=0;col<columns;++col)for(int row=0;row<rows;++row)if(w.b->GetGridSquareTypeAt(col,row)!=GRIDSQUARE_POOL)cells.push_back({col,row});
 std::vector<NativePlant41Key> plants;if(!SolarLunarPlants41(w.b,plants))return false;
 for(const auto&key:plants)if(key.kind==955||key.kind==302){NativePlant41Facts f;if(!TryReadNativePlant41(key,f))continue;auto*p=w.b->mPlants.DataArrayTryToGet(key.fullUid);if(!p)continue;
  std::erase_if(cells,[&](const auto&cell){return std::abs(cell.first-p->mPlantCol)<=1&&std::abs(cell.second-p->mRow)<=1;});}
 const float multiplier=(std::max)(1.f,float(SolarLunarCount41(w.b,302))*.5f+1.f);const size_t count=cells.size()/4;
 constexpr uint16_t kinds[]={203,204,225,36,209};
 // Source HashSet.ToList preserves its column-major insertion order. It picks
 // with replacement; neither selected cell nor selected NPC is filtered out.
 for(size_t i=0;i<count;++i){if(!w.P())return true;const auto cell=cells[BoardRandomInteger(w.b,0,int(cells.size()))];const auto kind=kinds[BoardRandomInteger(w.b,0,5)];
  const float sourceX=float((w.b->GetCellCenterX(cell.first,cell.second)-w.b->GetCellCenterX(0,cell.second))/kFusionBasePixelsX)-4.8f;float sourceY=0;
  if(!NativeSourceRowLandY313(w.b,sourceX,cell.second,sourceY))return false;
  auto*z=SpawnNativeExtendedZombieAtAxis313(w.b,kind,cell.second,sourceX,sourceY,true);if(!z)continue;
  NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref))return false;auto*d=GetNativeSourceZombieData(z);if(!d)return false;
  // Real Lawnf.ReduceZombieHealth88A3D0 writes all six current/max fields.
  d->health=float(int64_t(float(d->health)*multiplier));z->mBodyHealth=NativeSourceZombieLivenessHealth(d->health);z->mBodyMaxHealth=int(float(z->mBodyMaxHealth)*multiplier);
  z->mHelmHealth=int(float(z->mHelmHealth)*multiplier);z->mHelmMaxHealth=int(float(z->mHelmMaxHealth)*multiplier);
  z->mShieldHealth=int(float(z->mShieldHealth)*multiplier);z->mShieldMaxHealth=int(float(z->mShieldMaxHealth)*multiplier);d->sourceBaseAttackDamage41=int(float(d->sourceBaseAttackDamage41)*multiplier);
  if(kind==36||kind==204)d->originSpeed*=3.f; // Real Zombie.originSpeed136, not native displacement/velocity.
  else if(kind==203){z->mShieldHealth=0;(void)ApplyNativeSourceTypedDamage41(z,0,1,-1,false);}
  else if(kind==209){d->health=1;z->mBodyHealth=1;} // +638 is slot80 UpdateHealthText, not LoseJumper.
  if(!w.P())return true;z=ResolveNativePoisonRecipient41(ref);if(!z)continue;
  float x=0,y=0;if(GetNativeSourceZombie269NodePoint(z,"",x,y))SpawnNativeNpc41Effect(w.b,11,x,y-.5f*float(GetNativeFusionPixelsY(w.b)),Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,z->mRow,0),true);
  // Virtual UpdateColor10 is a cosmetic red tint; its material override is
  // explicitly deferred, while the actual friendly identity/stats are retained.
 }
 return true;
}
bool SolarLunarDamage41(const SolarLunarWorld41&w,int cached){
 int raw=cached+60;if(w.b->mSunMoney>15000){(void)w.b->TakeSunMoney(200);raw*=3;}
 if(!w.P())return true;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(w.b,order))return false;
 std::vector<NativePoisonRecipient41> targets;
 for(auto it=order.rbegin();it!=order.rend();++it){auto*z=w.b->mZombies.DataArrayTryToGet(*it);if(!z||z->mDead||z->mMindControlled)continue;
  const int status=GetNativeFusionZombieStatus(z);if(status==1||status==12||status==13||status==21)continue;NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref))return false;targets.push_back(ref);}
 for(const auto&ref:targets){if(!w.P())return true;auto*z=ResolveNativePoisonRecipient41(ref);if(z)(void)ApplyNativeSourceTypedDamage41(z,4,raw,934,false);}return true;
}
}
bool NativeSourceSolarLunarPresent41(const Board*b,bool lunar){return SolarLunarInstance41(b,lunar)!=nullptr;}
bool CanCreateNativeSourceSolarLunar41(Board*b,bool lunar){
 if(!Host(b)||!NativeSourceDamage41WorldSupported(b))return false;const uint8_t type=lunar?(SolarLunarCount41(b,302)?2:1):0;
 if(!EnsureNativeWorldRemainder269Assets(b,NativeWorldRemainder269Family::SolarLunar41,type))return false;
 return type!=2||SolarLunarRedBirth41(b);
}
bool RefreshNativeSourceSolar41(Board*b){
 auto*p=SolarLunarInstance41(b,false);if(!Host(b)||!p)return false;auto*s=EditNativeWorldRemainder269AuxState(p);
 s->solarLunar41.life+=15.f;s->solarLunar41.damage=SolarLunarCount41(b,934)*40;return true;
}
bool RefreshNativeSourceLunar41(Board*b,bool extend){
 auto*p=SolarLunarInstance41(b,true);if(!Host(b)||!p)return false;EditNativeWorldRemainder269AuxState(p)->solarLunar41.life=extend?30.f:15.f;return true;
}
bool CreateNativeSourceSolarLunar41(Board*b,bool lunar){
 if(!CanCreateNativeSourceSolarLunar41(b,lunar))return false;
 if(SolarLunarInstance41(b,lunar))return lunar?RefreshNativeSourceLunar41(b,false):RefreshNativeSourceSolar41(b);
 const uint8_t type=lunar?(SolarLunarCount41(b,302)?2:1):0;const int row=0;
 const float x=lunar?float(b->GetCellCenterX(b->GetColumnCount(),0))+5.f*float(kFusionBasePixelsX):BoardX(b,-25.f);
 const float y=lunar?float(b->GridToPixelY(0,0)+50)-5.f*float(GetNativeFusionPixelsY(b)):BoardY(b,35.f);
 auto*p=CreateNativeAuxiliary269Carrier(b,row,x,y);if(!p)return false;auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return false;}
 *s={};s->family=NativeWorldRemainder269Family::SolarLunar41;s->instanceToken=b->mProjectiles.DataArrayGetID(p);s->type=type;
 s->solarLunar41={true,0,15,0,lunar?3.f:0.f,false};p->mVelX=p->mVelY=p->mVelZ=p->mAccZ=p->mRotation=p->mRotationSpeed=p->mPosZ=0;
 if(!lunar)return RefreshNativeSourceSolar41(b);return true;
}
void UpdateNativeSourceSolarLunarBoard41(Board*b){
 if((!FusionUsesSource41Plant(934)&&!FusionUsesSource41Plant(955)&&!FusionUsesSource41Plant(302))||!Host(b)||b->mPaused||b->mApp->mGameScene!=SCENE_PLAYING||!CanApplyNativeFusionGameplay(b))return;
 auto*c=GetNativeContext(b);if(c->sourceSolarLastTick41==b->mMainCounter)return;c->sourceSolarLastTick41=b->mMainCounter;
 // One actual Board.MeteoriteUpdate clock: independent of BigStar's three clocks.
 if(c->sourceSolarCountDown41<=0)return;c->sourceSolarCountDown41-=.01f;if(c->sourceSolarCountDown41>0)return;c->sourceSolarCountDown41=30;
 if(NativeSourceSolarLunarPresent41(b,false))(void)RefreshNativeSourceSolar41(b);
 else if(SolarLunarCount41(b,934)){std::vector<NativePlant41Key> plants;if(SolarLunarPlants41(b,plants))for(const auto&key:plants)if(key.kind==934){auto*p=ResolveNativeAttributePlant41(key);if(p)GetNativePlantData(p)->sourceAttack41.timeline.shoot2Queued=true;}
  if(CreateNativeSourceSolarLunar41(b,false))LawnNet::NetPlaySourceSound284(b->mApp,95,.5f,1);}
 if(!NativeSourceSolarLunarPresent41(b,true)&&(SolarLunarCount41(b,955)||SolarLunarCount41(b,302))){
  std::vector<NativePlant41Key> plants;if(SolarLunarPlants41(b,plants))for(const auto&key:plants)if(key.kind==955||key.kind==302){auto*p=ResolveNativeAttributePlant41(key);if(p)GetNativePlantData(p)->sourceAttack41.timeline.shoot2Queued=true;}
  if(CreateNativeSourceSolarLunar41(b,true))LawnNet::NetPlaySourceSound284(b->mApp,95,.5f,1);}
}
bool UpdateNativeSourceSolarLunarAux41(Projectile*p){
 const auto*old=GetNativeWorldRemainder269AuxState(p);if(!old||old->family!=NativeWorldRemainder269Family::SolarLunar41)return false;
 if(!Host(p->mBoard)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 const SolarLunarWorld41 w(p);auto*s=EditNativeWorldRemainder269AuxState(p);s->ageTicks=p->mProjectileAge;const uint8_t type=s->type;auto&state=s->solarLunar41;
 if(type==0){const float x=BoardX(w.b,-10.5f),y=BoardY(w.b,7.5f);p->mPosX+=(x-(p->mPosX+20))*.05f;p->mPosY+=(y-(p->mPosY+20))*.05f;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
  const float dx=((p->mPosX+20)-x)/float(kFusionBasePixelsX),dy=((p->mPosY+20)-y)/float(GetNativeFusionPixelsY(w.b));if(dx*dx+dy*dy<.25f)state.arrived=true;
  if(!state.arrived)return true;state.timer-=.01f;state.timer2-=.01f;if(state.timer2<0)state.timer2=9;
  if(state.timer<0){state.timer=.5f;const int cached=state.damage;(void)SolarLunarDamage41(w,cached);if(!w.P())return true;}
 }else if(type==1){state.timer-=.01f;if(state.timer<=0){state.timer=1;(void)SolarLunarHeal41(w);if(!w.P())return true;}}
 else{state.timer2-=.01f;if(state.timer2<=0){state.timer2=10;(void)SolarLunarSummon41(w);if(!w.P())return true;}}
 p=w.P();if(!p)return true;s=EditNativeWorldRemainder269AuxState(p);s->solarLunar41.life-=.01f;
 if(type==0?s->solarLunar41.life<0:s->solarLunar41.life<=0)p->Die();return true;
}
