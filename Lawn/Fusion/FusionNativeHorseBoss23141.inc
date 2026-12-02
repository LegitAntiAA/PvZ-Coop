// Actual HorseBoss231. Queue/coroutine state is host owned; raw status,
// health, root transform and source graph are the existing canonical views.
namespace {
constexpr uint16_t HorseBossSpawns23141[]={0,2,4,9,15,10,30,34,109,61,66,35,21};
bool HorseBossPosition23141(Zombie*z,int column,int row)
{float x=float(column)*1.35f-4.8f,y=0;return NativeSourceRowLandY313(z->mBoard,x,row,y)&&SetNativeSourceAxis313(z,x,y);}
bool HorseBossTarget23141(Zombie*z,float&x,float&y)
{auto*n=FleetState41(z);if(!n||n->horseBossTargets23141.empty())return false;const auto&t=n->horseBossTargets23141.front();x=float(t.first)*1.35f-4.8f;return NativeSourceRowLandY313(z->mBoard,x,t.second,y);}
bool HorseBossQi23141(Zombie*z,float vx,float vy,float radians,bool opposite,bool free)
{
 float x=0,y=0,gx=0,gy=0,bx=0,by=0;if(!NativeSourcePoint313(z,UltimateHorseMuzzle23141,x,y)||!NativeSourceGroundAnchor313(z,gx,gy)||!NativeSourcePointToBoard313(z->mBoard,z->mRow,gy,x,y,bx,by))return false;
 FusionSourceObstacle313Spawn shot;shot.kind=FusionSourceObstacle313Kind::SwordQi;shot.row=free?0:z->mRow;shot.variant=opposite?1:0;shot.centerX=bx;shot.centerY=by;shot.groundY=gy;
 shot.renderOrder=Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,shot.row,0);
 shot.swordQiDamage41=GetNativeSourceZombieBiteDamage(z,500);shot.swordQiRemaining41=3;shot.swordQiFree41=free;
 shot.swordQiVelocityX41=vx;shot.swordQiVelocityY41=vy;shot.swordQiRotation41=radians;
 return SpawnNativeSourceObstacle313(z->mBoard,shot)!=nullptr;
}
bool HorseBossSummon23141(Zombie*z,bool big)
{
 if(z->mMindControlled)return true;SmallDirect41Lifetime owner(z);const auto&h=GetNativeExtendedZombie313Hooks();
 std::vector<uint16_t>budget;for(int row=0;row<GetNativeFusionRowCount(owner.b);++row)if(owner.b->mPlantRow[row]!=PLANTROW_POOL)budget.push_back(big?232:0);
 if(!big&&!EnsureNativeSourceZombieClosure280(owner.b,HorseBossSpawns23141))return false;
 if(!CanAllocateNativeSourceZombieBatch280(owner.b,budget))return false;
 for(int row=0;row<GetNativeFusionRowCount(owner.b);++row){if(owner.b->mPlantRow[row]==PLANTROW_POOL)continue;
  const uint16_t kind=big?232:HorseBossSpawns23141[h.randomInt(owner.b,0,int(std::size(HorseBossSpawns23141)))];
  float land=0;if(!NativeSourceRowLandY313(owner.b,9.9f,row,land))return false;
  if(!SpawnNativeExtendedZombieAtAxis313(owner.b,kind,row,9.9f,land,false))return false;if(!owner.Same())return true;
 }
 return true;
}
bool HorseBossSkill23141(Zombie*z)
{
 auto*n=FleetState41(z);auto*s=EditNativeExtendedZombie313(z);if(!n||!s)return false;const auto&h=GetNativeExtendedZombie313Hooks();
 if(!NativeSourcePoint313(z,"axis",n->horseBossStartX23141,n->horseBossStartY23141))return false;
 constexpr uint8_t skills[]={0,1,3,1,2,1};const auto skill=skills[n->horseBossSkill23141];n->horseBossSkill23141=uint8_t((n->horseBossSkill23141+1)%std::size(skills));
 if(skill==0){s->sourceStatus=39;if(!FleetTrigger41(z,FusionSourceGraph313Param::HorseCharge41))return false;return LawnNet::NetPlaySourceSound284(z->mApp,141,1.f,1.f);}
 if(skill==2){s->sourceStatus=41;return FleetTrigger41(z,FusionSourceGraph313Param::HorseBigSummon41);}
 if(skill==3){s->sourceStatus=42;return FleetTrigger41(z,FusionSourceGraph313Param::HorseFlag3_41);}
 s->sourceStatus=40;const int rows=GetNativeFusionRowCount(z->mBoard),pattern=h.randomInt(z->mBoard,0,4);
 const int first=h.randomInt(z->mBoard,pattern<2?0:rows-2,pattern<2?2:rows),second=h.randomInt(z->mBoard,pattern<2?rows-2:0,pattern<2?rows:2);
 const int top=pattern<2?first:second,bottom=pattern<2?second:first;
 n->horseBossTargets23141.clear();
 if(pattern==0){n->horseBossTargets23141.push_back({1,top});n->horseBossTargets23141.push_back({4,bottom});}
 else if(pattern==1){n->horseBossTargets23141.push_back({4,top});n->horseBossTargets23141.push_back({1,bottom});}
 else if(pattern==2){n->horseBossTargets23141.push_back({4,bottom});n->horseBossTargets23141.push_back({1,top});}
 else{n->horseBossTargets23141.push_back({1,bottom});n->horseBossTargets23141.push_back({4,top});}
 n->horseBossTargets23141.push_back({z->mBoard->GetColumnCount()-1,h.randomInt(z->mBoard,0,rows)});
 return FleetTrigger41(z,FusionSourceGraph313Param::Jump);
}
bool HorseBossJumpStart23141(Zombie*z)
{
 auto*n=FleetState41(z);if(!n)return false;n->horseBossJumping23141=true;n->horseBossMoveElapsed23141=0;n->horseBossMoving23141=true;
 if(!NativeSourcePoint313(z,"axis",n->horseBossMoveX23141,n->horseBossMoveY23141)||!HorseBossTarget23141(z,n->horseBossTargetX23141,n->horseBossTargetY23141))return false;
 // StartCoroutine runs its first MoveNext synchronously, before the first yield.
 n->horseBossMoveElapsed23141=.01f;const float t=.01f/(2.f/3.f);
 return SetNativeSourceAxis313(z,n->horseBossMoveX23141+(n->horseBossTargetX23141-n->horseBossMoveX23141)*t,n->horseBossMoveY23141+(n->horseBossTargetY23141-n->horseBossMoveY23141)*t);
}
bool HorseBossJumpEnd23141(Zombie*z)
{
 auto*n=FleetState41(z);if(!n)return false;SmallDirect41Lifetime owner(z);if(!LawnNet::NetPlaySourceSound284(owner.app,74,.5f,1.f))return false;
 float x=0,y=0;if(!HorseBossTarget23141(z,x,y)||!SetNativeSourceAxis313(z,x,y))return false;
 n=FleetState41(z);n->horseBossMoving23141=false;n->horseBossJumping23141=false;
 if(n->horseBossTargets23141.empty()){EditNativeExtendedZombie313(z)->sourceStatus=0;EditNativeExtendedZombie313(z)->rootFlip=false;return FleetTrigger41(z,FusionSourceGraph313Param::JumpOver);}
 const int row=n->horseBossTargets23141.front().second;const float previousY=z->mPosY;float nextY=0;
 if(owner.b->StageHasRoof()){if(!GetNativeFusionRoofZombieRowY350(z,z->mPosX,row,nextY))return false;}else nextY=owner.b->GetPosYBasedOnRow(z->mPosX+40,row)-30;
 // Source changes only its row/sorting layer after landing. Rebase the native
 // terrain carrier while preserving the exact world pose already placed above.
 z->mRow=row;z->mPosY=nextY;z->mY=int(nextY);z->mAltitude+=nextY-previousY;z->mRenderOrder=Board::MakeRenderOrder(RENDER_LAYER_ZOMBIE,row,0);
 n->horseBossTargets23141.erase(n->horseBossTargets23141.begin());
 if(n->horseBossTargets23141.empty()){EditNativeExtendedZombie313(z)->sourceStatus=0;EditNativeExtendedZombie313(z)->rootFlip=false;return FleetTrigger41(z,FusionSourceGraph313Param::JumpOver);}
 if(n->horseBossTargets23141.front().first>FleetColumn41(z))EditNativeExtendedZombie313(z)->rootFlip=true;
 return FleetTrigger41(z,FusionSourceGraph313Param::Jump);
}
bool HorseBossContacts23141(Zombie*z)
{
 auto*n=FleetState41(z);const auto*s=GetNativeExtendedZombie313(z);if(!n||!s)return false;if(n->horseBossJumping23141||s->sourceStatus==1||GetNativeSourceZombieData(z)->health<=0)return true;
 std::vector<NativeEternal41Contact>contacts;if(!CaptureNativeSourceCrashContacts41(z,contacts))return false;SmallDirect41Lifetime owner(z);
 for(const auto&ref:contacts){z=owner.Get();if(!z)return true;
  if(ref.zombie){auto*q=owner.b->mZombies.DataArrayTryToGet(ref.uid);const auto*d=GetNativeSourceZombieData(q);if(!q||q->mDead||!d||d->instanceToken!=ref.token||q->mNetId!=ref.net||!q->mMindControlled||q->mRow!=z->mRow||GetNativeFusionZombieStatus(q)==10)continue;if(!RetireNativeSourceZombie313(q,0))return false;}
  else{auto*p=owner.b->mPlants.DataArrayTryToGet(ref.uid);const auto*d=GetNativePlantData(p);if(!p||p->mDead||!d||d->instanceToken!=ref.token||p->mNetId!=ref.net||p->mRow!=z->mRow)continue;
   uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags))return false;if(tags&(1u<<0))continue;
   if(d->kind==1048){Plant*pumpkin=owner.b->GetPumpkinAt(p->mPlantCol,p->mRow);const auto*pd=GetNativePlantData(pumpkin);if(pumpkin&&pd&&pd->kind==1464){if(!ApplyNativeSourcePlantCrashed366(pumpkin,z,0))return false;z=owner.Get();if(!z)return true;float x=0,y=0;if(!NativeSourcePoint313(z,"axis",x,y)||!SetNativeSourceAxis313(z,x+(EditNativeExtendedZombie313(z)->rootFlip?-1.f:1.f),y))return false;continue;}}
   p->Die(0);
  }
 }
 return true;
}
bool UpdateHorseBoss23141(Zombie*z,NativeExtendedZombie313State&s)
{
 auto*n=FleetState41(z);if(!n)return false;SmallDirect41Lifetime owner(z);
 if(!n->ultimateHorseStarted41){if(z->mBoard->mMainCounter<=s.bornFrame)return true;n->ultimateHorseStarted41=true;if(!HorseBossPosition23141(z,z->mBoard->GetColumnCount()-1,z->mRow))return false;}
 // This is the real yielded SmoothMove coroutine. OnAnimatorMove delegates to
 // base only while !jumping; no graph root delta is applied during this move.
 if(n->horseBossMoving23141){n->horseBossMoveElapsed23141+=.01f;const float t=(std::min)(1.f,n->horseBossMoveElapsed23141/(2.f/3.f));
  if(!SetNativeSourceAxis313(z,n->horseBossMoveX23141+(n->horseBossTargetX23141-n->horseBossMoveX23141)*t,n->horseBossMoveY23141+(n->horseBossTargetY23141-n->horseBossMoveY23141)*t))return false;
  if(t==1)n->horseBossMoving23141=false;
 }
 if(s.attributeCountdown>0){s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.01f);if(s.attributeCountdown==0){
  if(s.sourceStatus==0){if(--n->horseBossRest23141>0){s.attributeCountdown=GetNativeSourceZombieData(z)->health<float(z->mBodyMaxHealth)/2.f?4.f:7.f;if(!FleetTrigger41(z,FusionSourceGraph313Param::HorseSummon41))return false;}
   else{s.attributeCountdown=5.f;if(!HorseBossSkill23141(z))return false;n=FleetState41(z);if(!n)return false;n->horseBossRest23141=4;}}
  else if(s.sourceStatus>=38&&s.sourceStatus<=42)s.attributeCountdown=1.f;
 }}
 if(!(owner.b->mMainCounter&1)&&!HorseBossContacts23141(z))return false;z=owner.Get();if(!z)return true;
 if(GetNativeSourceZombieData(z)->health<=0)return RetireNativeSourceZombie313(z,0);return true;
}
bool HorseBossEvent23141(Zombie*z,FusionSourceGraph313Event event)
{
 switch(event){
 case FusionSourceGraph313Event::HorseRevive41:return UltimateHorseRevive22941(z);
 case FusionSourceGraph313Event::HorseMountGone41:return true; // Actual PM11 only.
 case FusionSourceGraph313Event::HorseDefault41:{auto*n=FleetState41(z);auto*s=EditNativeExtendedZombie313(z);if(!n||!s)return false;
  // SMBDefaultStatus calls ChangeStatus(0) before the delegate. Keep that
  // source order: DefaultStatus's status39 test then observes zero.
  if(s->sourceStatus!=1)s->sourceStatus=0;return true;}
 case FusionSourceGraph313Event::HorseFlagUp41:return HorseBossSummon23141(z,false);
 case FusionSourceGraph313Event::HorseBigSummon41:return HorseBossSummon23141(z,true);
 case FusionSourceGraph313Event::HorseCharge1_41:return HorseBossQi23141(z,-12,0,1.57079637f,false,false);
 case FusionSourceGraph313Event::HorseCharge2_41:return HorseBossQi23141(z,12,0,1.57079637f,true,false);
 case FusionSourceGraph313Event::HorseChargeSound41:return LawnNet::NetPlaySourceSound284(z->mApp,42,.5f,.8f);
 case FusionSourceGraph313Event::HorseFlag3_41:{SmallDirect41Lifetime owner(z);for(int i=0;i<3;++i){if(!HorseBossQi23141(z,-12,float(-15+15*i)/6.f*.5f,float(105-15*i)*.01745329238474369f,false,true))return false;z=owner.Get();if(!z)return true;}return true;}
 case FusionSourceGraph313Event::HorseJumpStart41:return HorseBossJumpStart23141(z);
 case FusionSourceGraph313Event::HorseJumpEnd41:return HorseBossJumpEnd23141(z);
 default:return false;
 }
}
}
bool NativeHorseBossOwnsMove41(const Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);const auto*n=FleetState41(z);return d&&d->kind==231&&FusionUsesSource41Zombie(231)&&n&&n->horseBossJumping23141;}
