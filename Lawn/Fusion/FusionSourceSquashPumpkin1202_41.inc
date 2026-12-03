// SquashPumpkin57BE30; same-cell getter57C870, Awake525EB0.
bool NativeSourceSquashPumpkin1202Holds41(const Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!p||!d||!FusionUsesSource41Plant(d->kind)||!FusionUsesSource41Plant(1202)||p->mDead||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return false;
 const auto*shell=GetNativePlantData(p->mBoard->GetPumpkinAt(p->mPlantCol,p->mRow));
 return shell&&shell->kind==1202&&!p->mBoard->IsPoolSquare(p->mPlantCol,p->mRow);
}
bool NativeSourceSquashPumpkin1202Attribute41(const NativePlant41Key&key)
{
 if(key.kind!=1202)return false;auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;
 if(key.app->NetIsClient()||p->mNetGhost||!NativeSourcePlantDamage41WorldSupported(key.board))return false;
 auto*clock=EditNativeAttributeClock41(p);SourceAttributeClock41 next;
 if(!clock||!TryAssignSourceAttributeCountdown41(*clock,2.5f,next))return false;*clock=next;
 std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(key.board,p->mPlantCol,p->mRow,cell))return false;
 Plant*target=nullptr;for(const auto&candidate:cell)if(SourceSquashPumpkin1202Report41(candidate.kind)){
  if(auto*current=ResolveNativeAttributePlant41(candidate)){target=current;break;}}
 if(!target||key.board->IsPoolSquare(p->mPlantCol,p->mRow))return true;
 const auto*donor=GetNativePlantData(target);if(!donor||!FusionUsesSource41Plant(donor->kind))return false;
 const auto ref=GetNativePlantData(p)->sourceLittleSquash1202_41;bool previousAlive=false;Projectile*q=nullptr;
 while(key.board->IterateProjectiles(q))if(!q->mDead&&q->mNetId==ref.id){const auto*a=GetNativeWorldRemainder269AuxState(q);if(a&&a->family==NativeWorldRemainder269Family::LittleSquash41&&a->instanceToken==ref.token){previousAlive=true;break;}}
 if(previousAlive&&donor->kind!=965)return true;
 const auto report=donor->kind;const int level=donor->sourceShootingLevel41;
 int raw=0;if(report!=902&&report!=1059&&!GetNativeSourceAttackDamage41(target,raw))return false;
 const int damage=SourceSquashPumpkin1202Damage41(report,raw,level);
 q=CreateNativeSourceLittleSquash1202_41(p,report,damage);if(!q)return false;
 if(!(p=ResolveNativeAttributePlant41(key)))return true;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 // Source creates Particle1 (Dirt) here. This presentation-only tail is
 // explicitly deferred until its exact static-array resource is admitted;
 // no legacy effect number is substituted.
 if(ResolveNativeAttributePlant41(key))LawnNet::NetPlaySourceSound284(key.app,22,.5f,1.f);
 return true;
}
