// Source GoldHypnoDoom532370/532510/5325D0 and Board47BF20/47B660/475410.
namespace {
bool Gold41Authority(const Board*b)
{return b&&b->mApp&&b->mApp->mBoard==b&&!b->mApp->NetIsClient()&&NativeSourceDamage41WorldSupported(b)&&GetNativeContext(b);}
bool Gold41Boss(int k)
{switch(k){case 43:case 44:case 46:case 212:case 218:case 219:case 220:case 221:case 222:case 223:case 224:case 228:case 229:case 230:case 231:case 234:case 235:case 243:case 244:case 249:case 259:case 260:case 261:case 339:return true;default:return false;}}
bool Gold41Leader(int k)
{switch(k){case 212:case 218:case 219:case 220:case 221:case 222:case 223:case 224:case 228:case 229:case 230:case 234:case 243:case 244:case 249:case 259:return true;default:return false;}}
struct Gold41World {
 Board*b;LawnApp*app;uint64_t serial;uint32_t epoch;
 explicit Gold41World(Board*board):b(board),app(board->mApp),serial(GetNativeContextLifetimeSerial41(board)),epoch(GetNativeContext(board)->epoch){}
 bool Same()const{return app->mBoard==b&&serial&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch;}
 Zombie* Resolve(uint32_t uid,uint16_t net)const{if(!Same())return nullptr;auto*z=b->mZombies.DataArrayTryToGet(uid);return z&&z->mNetId==net?z:nullptr;}
};
bool Gold41Wet(Zombie*z,float x,float y)
{return z->mBoard->IsPoolSquare(z->mBoard->PixelToGridXKeepOnBoard(int(x),int(y)),z->mRow);}
struct GoldHypnoCall41 {Gold41World world;int report;bool sp;};
bool Gold938Ready41(Zombie*z,void*context)
{
 auto&call=*static_cast<GoldHypnoCall41*>(context);if(!call.world.Same())return false;
 if(!z||!GetNativeSourceZombieData(z))return false;
 if(Gold41Boss(GetNativeFusionZombieKind(z)))return CanApplyNativeSourceTypedDamage41(z,14,1000000,call.report,false);
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y)||!CanRetireNativeSourceZombie313(z,2))return false;
 if(Gold41Wet(z,x,y))return true;
 const uint16_t children[]={41,42};return EnsureNativeSourceZombieClosure280(z->mBoard,children)&&CanAllocateNativeSourceZombieBatch280(z->mBoard,{children,1});
}
void Gold938Turn41(Zombie*z,uint16_t child,int report)
{
 Gold41World world(z->mBoard);const auto uid=world.b->mZombies.DataArrayGetID(z);const auto net=z->mNetId;const int row=z->mRow;
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return;
 const bool boss=Gold41Boss(GetNativeFusionZombieKind(z)),water=Gold41Wet(z,x,y);
 if(boss){if(!ApplyNativeSourceTypedDamage41(z,14,1000000,report,false)||!world.Same())return;}
 if(boss||water){for(int i=0;i<3;++i){if(!world.Same())return;EmitNativeMoneyItem(world.b,x,float(y-GetNativeFusionPixelsY(world.b)),36);}if(!world.Same())return;LawnNet::NetPlaySourceSound284(world.app,117,.5f,1);}
 else {NativeSourceZombieSpawnRequest request;request.kind=child;request.row=row;request.positioned=true;request.shadowX=x;request.friendly=false;request.withEffect=false;(void)SpawnNativeSourceZombie(world.b,request);}
 if(!boss)if((z=world.Resolve(uid,net))&&!z->mDead)RetireNativeSourceZombie313(z,2);
}
void Gold938Effect41(Zombie*z,void*context)
{
 auto&call=*static_cast<GoldHypnoCall41*>(context);auto&w=call.world;if(!w.Same()||z->mDead)return;const auto uid=w.b->mZombies.DataArrayGetID(z);const auto net=z->mNetId;
 const int64_t current=int64_t(GetNativeFusionZombieHealth(z))+z->mHelmHealth+z->mShieldHealth;
 const int64_t total=int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth+z->mShieldMaxHealth;
 const auto*a=GetNativeZombieActionData(z);
 if(a&&a->sourceGold41&&(call.sp||current<(total*3)/4))Gold938Turn41(z,42,call.report);
 else if(current<(call.sp?(total*3)/4:total/2))Gold938Turn41(z,41,call.report);
 if((z=w.Resolve(uid,net))&&!z->mDead)(void)SetNativeSourceGold41(z);
}
}
bool SetNativeSourceGold41(Zombie*z)
{
 if(!z||z->mDead||!Gold41Authority(z->mBoard)||!FusionUsesSource41Zombie(GetNativeFusionZombieKind(z)))return false;
 auto*a=GetOrCreateNativeZombieActionData(z);if(!a)return false;a->sourceGold41=true;return true;
}
bool QueueNativeSourceGoldCurse41(Board*b,bool sp)
{
 if(!Gold41Authority(b)||b->mCurrentWave<0||b->mCurrentWave==(std::numeric_limits<int>::max)())return false;
 auto*c=GetNativeContext(b);auto&target=sp?c->sourceGoldSpCurseDueWave41:c->sourceGoldCurseDueWave41;
 if(target>0)return false;target=b->mCurrentWave+1;return true;
}
namespace {
void Gold41Reward(Zombie*z,int points)
{
 if(!z||z->mDead)return;
 if(auto*a=GetOrCreateNativeZombieActionData(z)){
  // Source installs independent one-shot on-death callbacks. Their amounts
  // aggregate canonically on this same NPC; repeated Effect13 refreshes1s.
  a->sourceGoldCurseReward41+=points;a->sourceGoldCurseRemaining41=1;
  GetNativeSourceZombieData(z)->sourceCurse13=true;
 }
}
}
bool NativeSourceIsLeaderZombie41(int kind){return Gold41Leader(kind);}
void NativeSourceNaturalGoldLeader41(Zombie*z,int wave)
{
 if(!z||z->mDead||!Gold41Authority(z->mBoard)||z->mMindControlled||GetNativeFusionZombieHealth(z)<=0||wave<=0||wave%10||!Gold41Leader(GetNativeFusionZombieKind(z)))return;
 auto*c=GetNativeContext(z->mBoard);if(c->sourceGoldCurseLeaderWave41==wave)return;
 const bool sp=c->sourceGoldSpCurseDueWave41>0&&c->sourceGoldSpCurseDueWave41<=wave&&c->sourceGoldSpCurseRewardWave41!=wave;
 const uint16_t child=212;
 if(sp&&(!EnsureNativeSourceZombieClosure280(z->mBoard,{&child,1})||!CanAllocateNativeSourceZombieBatch280(z->mBoard,{&child,1})))return;
 Gold41World world(z->mBoard);const int row=z->mRow;float x=0,y=0;if(sp&&!GetNativeSourceZombie269NodePoint(z,"",x,y))return;
 c->sourceGoldCurseLeaderWave41=wave;
 const int reward=HasNativeTravelAdvanced369(z->mBoard,19)?2000:1000;
 if(c->sourceGoldCurseDueWave41>0&&c->sourceGoldCurseDueWave41<=wave&&c->sourceGoldCurseRewardWave41!=wave){
  c->sourceGoldCurseDueWave41=-1;c->sourceGoldCurseRewardWave41=wave;Gold41Reward(z,reward);
 }
 if(sp){
  c->sourceGoldSpCurseDueWave41=-1;c->sourceGoldSpCurseRewardWave41=wave;Gold41Reward(z,reward);
  // Actual OnNaturalGoldLeader: ordinary SetZombie212, not friendly factory.
  NativeSourceZombieSpawnRequest request;request.kind=212;request.row=row;request.positioned=true;request.shadowX=x;request.friendly=false;request.withEffect=false;
  auto*extra=SpawnNativeSourceZombie(world.b,request);if(!world.Same())return;
  if(extra&&!extra->mDead)Gold41Reward(extra,2000);
 }
}
void UpdateNativeSourceGoldCurse41(Zombie*z)
{
 if(!z||z->mDead||!Gold41Authority(z->mBoard)||z->mBoard->mPaused||z->mApp->mGameScene!=SCENE_PLAYING)return;
 if(auto*a=GetNativeZombieActionData(z);a&&a->sourceGoldCurseRemaining41>0){
  a->sourceGoldCurseRemaining41=(std::max)(0.f,a->sourceGoldCurseRemaining41-.01f);
  if(a->sourceGoldCurseRemaining41==0)GetNativeSourceZombieData(z)->sourceCurse13=false;
 }
}
void NativeSourceGoldDeath41(Zombie*z)
{
 if(!z||!Gold41Authority(z->mBoard))return;auto*a=GetNativeZombieActionData(z);if(!a)return;Gold41World world(z->mBoard);
 const int reward=a->sourceGoldCurseReward41;a->sourceGoldCurseReward41=0; // Source paid latch before callbacks.
 if(reward)CreditNativeGoldPaper269SourcePoints(world.b,float(reward));
 if(!world.Same()||z->mMindControlled||!a->sourceGold41||a->sourceGoldDropCommitted41)return;a->sourceGoldDropCommitted41=true;
 auto*c=GetNativeContext(world.b);const int64_t maximum=int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth+z->mShieldMaxHealth;
 if(c->sourceGoldDropPoints41<500){const float amount=(std::min)(float(maximum)/10000.f,1.5f)*3.f;c->sourceGoldDropPoints41+=amount;CreditNativeGoldPaper269SourcePoints(world.b,amount);}
 if(!world.Same())return;float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return;
 if(Gold41Wet(z,x,y)){NativePlantData birth;birth.kind=1377;birth.owner=LawnNet::NET_SHARED_OWNER;(void)TrySpawnNativeFusionPlant(world.b,world.b->PixelToGridXKeepOnBoard(int(x),int(y)),z->mRow,birth);}
}
bool ApplyNativeSourceGoldHypno41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||(d->kind!=938&&d->kind!=5007)||!FusionUsesSource41Plant(d->kind))return false;
 if(!Playing(p)||p->mIsAsleep||!Gold41Authority(p->mBoard))return false;Gold41World world(p->mBoard);const int report=d->kind;const bool sp=report==5007;int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;
 const uint16_t extra=212;if(sp&&!EnsureNativeSourceZombieClosure280(p->mBoard,{&extra,1}))return false;
 const int col=p->mPlantCol,row=p->mRow;const float x=float(world.b->GetCellCenterX(col,row)-.3*kFusionBasePixelsX);
 const float y=float(world.b->GetPosYBasedOnRow(x,row)+50-.2*GetNativeFusionPixelsY(world.b));GoldHypnoCall41 call{world,report,sp};const NativeSourceBlastAfter41 after{Gold938Ready41,Gold938Effect41,&call};
 if(!CanApplyNativeSourceDoom41(world.b,x,y,col,row,true,false,raw,report,&after))return false;
 (void)QueueNativeSourceGoldCurse41(world.b,sp);p->Die(0);if(!world.Same())return true;
 (void)ApplyNativeSourceDoom41(world.b,x,y,col,row,true,false,raw,report,&after);return true;
}
bool ApplyNativeSourceGoldHypno938(Plant*p)
{const auto*d=GetNativePlantData(p);if(!d||d->kind!=938||!FusionUsesSource41Plant(938))return false;(void)ApplyNativeSourceGoldHypno41(p);return true;}
