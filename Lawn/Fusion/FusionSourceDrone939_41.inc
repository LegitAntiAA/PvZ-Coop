// UltimateGatlingBlover: actual Shoot1 is RET-null; its attribute event owns
// emission. The ordinary coordination field is0 (writer belongs to Travel3006).
bool Shooter33AnimShoot41(Plant*,Projectile*&,bool);
bool Shooter33Animator41(const Shooter33Owner41&);
bool Drone939Assign41(Plant*p,float seconds)
{
 auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;
 if(!c||!TryAssignSourceAttributeCountdown41(*c,seconds,next))return false;*c=next;return true;
}
bool Drone939Attribute41(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);int raw=0;float x=0,y=0;
 if(!p||key.kind!=939||!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,"PeaShooter_Head/Shoot",x,y))return false;
 auto*q=EmitNativeSourceFlatCherry3_41(p,raw,x,y,0,6,0);
 if(q)LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 return q!=nullptr;
}
bool Drone939Init41(Plant*p)
{
 auto*d=GetNativePlantData(p);if(!d||d->kind!=939||d->sourceAttribute41.ready||!EnsureNativePlantVisuals(p->mBoard,901))return false;
 d->sourceAttribute41.ready=true; // Plant.Awake's genuine attribute clock, no Start assignment.
 std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantListOrder41(p->mBoard,plants))return false;
 unsigned count=0;for(auto key:plants)if(key.kind==939)++count;
 if(count<=unsigned(GetNativeFusionRowCount(p->mBoard)*2))return true;
 Shooter33Owner41 owner(p);float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"PeaShooter_Head/Shoot",x,y))return false;
 if(!CreateNativeDroppedCard269(p->mBoard,901,0,x,y,true))return false;
 if((p=owner.P()))p->Die(0);return true; // Pure InGameText capacity notice deferred.
}
bool Drone939Interval41(Plant*p)
{
 std::vector<NativePlant41Key> cell;if(!CaptureNativeSourcePlantGridCellOrder41(p->mBoard,p->mPlantCol,p->mRow,cell))return false;
 float interval=1.5f;
 for(auto key:cell){auto*q=ResolveNativeAttributePlant41(key);float value=0;
  if(q&&q!=p&&Shooter33PlantInterval41(q,value)&&value>0&&value<interval)interval=value;}
 auto&s=GetNativePlantData(p)->sourceAttack41;s.interval=interval;s.shootSpeedWritten=true;
 s.shootSpeed=1.f/(interval<.1f?.1f:interval);return std::isfinite(s.shootSpeed)&&s.shootSpeed>0;
}
bool Drone939Update41(Plant*p)
{
 if(!Host(p)||p->mDead)return true;auto*d=GetNativePlantData(p);const bool active=Shooter33Active41(p);
 if(!StepNativeSourceAttack41(p,.01f,1.f,false)||!active)return true;Shooter33Owner41 owner(p);
 if(!(p->mBoard->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;
  if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!Shooter33AnimShoot41(p,q,false))return true;}p=owner.P();if(!p)return true;d=GetNativePlantData(p);
  if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 d->sourceAttack41.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 // Unlike base PlantShootUpdate, a missed Shootable query leaves the negative
 // countdown untouched. It resets only when this actual source action begins.
 if(d->sourceAttack41.countdown<0&&Shooter33BaseShootable41(p)){
  d->sourceAttack41.timeline.shootQueued=true;if(!Drone939Interval41(p))return true;
  d=GetNativePlantData(p);d->sourceAttack41.countdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f);
  if(!Drone939Assign41(p,d->sourceAttack41.countdown*.3f))return true; // Actual PE182A9CB34.
 }
 (void)AdvanceNativeAttributeClock41(p,.01f,Drone939Attribute41);p=owner.P();if(!p)return true;d=GetNativePlantData(p);
 d->idleSeconds+=.01f*d->animationSpeed;(void)Shooter33Animator41(owner);return true;
}
void Drone939Die41(Plant*p,int reason)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=939||!FusionUsesSource41Plant(939)||reason!=7)return;
 Shooter33Owner41 owner(p);float x=0,y=0;if(!owner.World()||p->mApp->NetIsClient()||!GetNativeSourcePlantNodePoint(p,"PeaShooter_Head/Shoot",x,y))return;
 if(CanCreateNativeDroppedCard269(p->mBoard,901,0))(void)CreateNativeDroppedCard269(p->mBoard,901,0,x,y,true);
}
