namespace {
bool PeaMineGatling41Plant(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1432&&FusionUsesSource41Plant(1432);}
constexpr const char* kPeaMineGatling41Muzzle="PotatoMine_body/hat/Shooter/paokou3_mid";
bool PeaMineGatling41Bindings(Plant*p)
{float x=0,y=0;return PeaMineGatling41Plant(p)&&Host(p)&&!p->mDead&&p->mIsOnBoard&&
 NativeSourcePlantDamage41WorldSupported(p->mBoard)&&NativeSourcePlantShootEvent5Bindings41(p->mBoard)&&
 GetNativeSourcePlantNodePoint(p,kPeaMineGatling41Muzzle,x,y)&&GetNativeSourcePlantNodePoint(p,"Shadow",x,y)&&
 EnsureNativeProjectileVisuals(p->mBoard,7)&&EnsureNativeSourceEffect269(p->mBoard,8);}
bool PeaMineGatling41Attribute(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;float x=0,y=0;int raw=0;
 if(!PeaMineGatling41Bindings(p)||!GetNativeSourcePlantNodePoint(p,kPeaMineGatling41Muzzle,x,y)||!GetNativeSourceAttackDamage41(p,raw))return false;
 // Actual source sinf3C09E0(timer*pi*2)*45, with its intermediate F32 round.
 float phase=GetNativePlantData(p)->sourceGatlingTimer41*3.14159274101257324219f;phase+=phase;
 const float angle=std::sin(phase)*45.f;
 for(unsigned i=0;i<3;++i){if(!(p=ResolveNativeAttributePlant41(key)))return true;
  // This own override never writes Bullet.fromType after fresh SetBullet.
  (void)EmitPotatoPea7_41(p,raw,x,y,i==1?angle:i==2?-angle:0.f,i?5:0,true);}
 if(!(p=ResolveNativeAttributePlant41(key)))return true;LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 if(!(p=ResolveNativeAttributePlant41(key)))return true;auto*d=GetNativePlantData(p);SourceAttributeClock41 next;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,d->sourceGatlingTimer41==0&&!d->batchBagCount?0.f:.02f,next))return false;d->sourceAttribute41=next;return true;
}
bool PeaMineGatling41StartBase(Plant*p,float timer)
{return PeaMineGatling41Bindings(p)&&StartSourceGatling41Core(p,timer,PeaMineGatling41Attribute);}
bool PeaMineGatling41Start(Plant*p,float timer)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!PeaMineGatling41StartBase(p,timer))return false;
 std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantListOrder41(key.board,plants))return false;
 for(const auto&other:plants){if(other.kind!=1432||other.fullUid==key.fullUid)continue;
  if(!key.app||key.app->mBoard!=key.board||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial||!GetNativeContext(key.board)||GetNativeContext(key.board)->epoch!=key.epoch)return true;
  auto*q=ResolveNativeAttributePlant41(other);if(q&&GetNativePlantData(q)->sourceGatlingTimer41==0)
   // Actual NONvirtual SuperSnowGatling.SuperShoot2(5); no rebroadcast.
   (void)PeaMineGatling41StartBase(q,5.f);
 }return true;
}
Projectile* PeaMineGatling41Shoot1(Plant*p)
{
 if(!PeaMineGatling41Bindings(p)||GetNativePlantData(p)->sourceGatlingTimer41>0)return nullptr;
 if(RandRangeInt(0,99)<2||GetNativePlantData(p)->batchBagCount){(void)PeaMineGatling41Start(p,5.f);return nullptr;}
 float x=0,y=0;int raw=0;if(!GetNativeSourcePlantNodePoint(p,kPeaMineGatling41Muzzle,x,y)||!GetNativeSourceAttackDamage41(p,raw))return nullptr;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return nullptr;auto*q=EmitPotatoPea7_41(p,raw,x+.1f*float(kFusionBasePixelsX),y,0,0,false);
 if(key.app->mBoard==key.board&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial)LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return q;
}
bool PeaMineGatling41AnimShoot(Plant*p,Projectile*&returned)
{returned=nullptr;NativePlant41Key key;if(!PeaMineGatling41Bindings(p)||!TryBindNativePlant41(p,key)||!DispatchNativeSourcePlantOnShoot41(p))return false;
 if((p=ResolveNativeAttributePlant41(key)))returned=PeaMineGatling41Shoot1(p);return true;}
bool PeaMineGatling41Event(Plant*p,FusionSourceGraph313Event event,int32_t)
{if(event!=FusionSourceGraph313Event::PlantAnimShoot41)return false;Projectile*q=nullptr;return PeaMineGatling41AnimShoot(p,q);}
bool InitializePeaMineGatling41(Plant*p)
{
 if(!PeaMineGatling41Bindings(p))return false;auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(1432);if(!def||!def->hasStats)return false;
 const float speed=RandRangeFloat(.9f,1.1f),countdown=def->attackIntervalSeconds*RandRangeFloat(.2f,.8f);
 SourcePlantAttack41State state;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::Shooter,def->damage,def->attackIntervalSeconds,countdown,state))return false;
 state.timeline.ready=true;state.timeline.phase=SourceAttackPhase41::ShooterEmpty;auto next=*d;next.sourceAttack41=std::move(state);
 next.animationSpeed=speed;next.idleSeconds=0;next.shootSeconds=-1;next.damageStage=0;next.batchMode=next.batchBagCount=next.batchShotCount=next.batchRageTicks=next.sourceAttributeCount41=0;
 next.sourceAttribute41={true,0,-1,0,false,0};next.sourceFurnace41={};next.sourceGatlingTimer41=0;
 if(!NativePlantSourceAttack41Valid(next))return false;*d=std::move(next);p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;return true;
}
bool UpdatePeaMineGatling41(Plant*p)
{
 if(!PeaMineGatling41Plant(p))return false;if(!Host(p)||p->mDead||!PeaMineGatling41Bindings(p))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);
 if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter||!StepNativeSourceAttack41(p,.01f,1,false))return true;
 const bool active=!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p)&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;
 if(active&&!(key.board->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!PeaMineGatling41AnimShoot(p,q))return true;}
  if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 if(active&&d->sourceGatlingTimer41==0){auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
  if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);if(Shooter33BaseShootable41(p))s.timeline.shootQueued=true;}}
 const auto result=AdvanceNativeAttributeClock41(p,.01f,PeaMineGatling41Attribute);if(result==NativeAttributeStep41Result::Refused||!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);
 if(active&&d->sourceGatlingTimer41>0&&!d->batchBagCount){d->sourceGatlingTimer41-=.01f;if(d->sourceGatlingTimer41<=0)d->sourceGatlingTimer41=0;}
 if(active){d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(key,SourcePeaMineGatling41Profile(),.01f,false,PeaMineGatling41Event);}return true;
}
}
bool ReadNativeSourcePeaMineGatling41Parameters(const Plant*p,FusionSourceGraph313Parameters&input)
{const auto*d=GetNativePlantData(p);if(!d||!PeaMineGatling41Plant(p))return false;input.shooting=d->sourceGatlingTimer41>0;return true;}
bool IsNativeSourcePeaMineGatling41(const Plant*p){return PeaMineGatling41Plant(p);}
bool UpdateNativeSourcePeaMineGatling41(Plant*p){return UpdatePeaMineGatling41(p);}
void NativeSourcePeaMineGatling41Removing(Plant*p,int reason)
{
 // Actual virtual53 is skipped only for9/10/13 (and native teardown255).
 if(!PeaMineGatling41Plant(p)||reason==9||reason==10||reason==13||reason==255||!Host(p))return;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;auto*d=GetNativePlantData(p);float x=0,y=0;
 if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return;const int row=p->mRow;const int raw=std::bit_cast<int32_t>(uint32_t(d->sourceAttack41.damage)*60u);
 // Source315 currently admits nonnegative raw; retain unchecked source math,
 // with the same explicit overflow-domain boundary as existing blast actors.
 if(raw<0||!CanApplyNativeSourcePotatoArea41(key.board,x,y,row,raw,1432))return;
 (void)ApplyNativeSourcePotatoArea41(key.board,x,y,row,raw,1432);
 if(key.app->mBoard!=key.board||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial||!GetNativeContext(key.board)||GetNativeContext(key.board)->epoch!=key.epoch)return;
 NativePlant41Facts facts;if(!TryReadNativePlant41(key,facts))return;p=key.board->mPlants.DataArrayTryToGet(key.fullUid);if(!p)return;
 if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return;
 (void)SpawnNativeSourceEffect269(key.board,8,x,y,Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,11,0),true);
 LawnNet::NetPlaySourceSound284(key.app,47,.5f,1.f);key.board->ShakeBoard(3,-4);
}
bool GetNativeSourcePeaMineGatling41Pose(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!PeaMineGatling41Plant(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;
 if(!t.ready&&d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound){out={};return true;}
 const auto&profile=SourcePeaMineGatling41Profile();if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,false))return false;out={};
 if(t.phase!=SourceAttackPhase41::ShooterEmpty){out.state="shoot";out.seconds=t.seconds/d->animationSpeed;}return true;
}
