// Actual UltimateFootballDrownBoss12-state cycle. Clocks are source F32 fields;
// source graph/native R owns Animator callbacks. No alternate attack timeline.
namespace {
using SP339=SourceStormPoint33941;using SQ339=SourceStormQuaternion33941;
bool StormAuthority339(Zombie*z){return Host(z)&&Kind(z)==339&&FusionUsesSource41Zombie(339)&&NativeSourceDamage41WorldSupported(z->mBoard);}
SourceStorm339State41* StormState339(Zombie*z){auto*d=GetNativeSourceZombieData(z);return d&&d->kind==339?&d->sourceStorm33941:nullptr;}
bool StormPoint339(Zombie*z,const char*path,SP339&out){return NativeSourcePoint313(z,path,out.x,out.y);}
bool StormGround339(Board*b,float x,int row,SP339&out)
{float y=0;if(!NativeSourceRowLandY313(b,x,row,y))return false;out={x,y+(b->StageHasRoof()?.3f:0.f)};return true;}
int StormRow339(Board*b,SP339 p)
{
 // Exact Mouse.GetRowFromY759250; MoveTo clamps the returned row afterwards.
 const int rows=GetNativeFusionRowCount(b);float y=p.y;
 if(!b->StageHasRoof())return y>3.7f?0:(std::min)(int((3.7f-y)/(rows==6?1.45f:1.67f)),rows-1);
 if(p.x>1.5f)return y>3.7f?0:(std::min)(int((4.f-y)/1.45f),rows-1);
 y-=p.x*.22f;y-=.5f;return y>1.6f?0:int((1.6f-y)/1.4f)+1;
}
bool StormMove339(Zombie*z,SP339 p,int row)
{
 row=(std::clamp)(row,0,GetNativeFusionRowCount(z->mBoard)-1);
 const float old=z->mPosY;float next=0;
 if(z->mBoard->StageHasRoof()){if(!GetNativeFusionRoofZombieRowY350(z,z->mPosX,row,next))return false;}
 else next=z->mBoard->GetPosYBasedOnRow(z->mPosX+40,row)-30.f;
 z->mRow=row;z->mPosY=next;z->mAltitude+=next-old;z->mY=int(next);z->mRenderOrder=Board::MakeRenderOrder(RENDER_LAYER_ZOMBIE,row,0);
 z->mVelX=z->mVelZ=0;return SetNativeSourceAxis313(z,p.x,p.y);
}
bool StormSet339(Zombie*z,uint8_t skill,FusionSourceGraph313Param trigger=FusionSourceGraph313Param::Count)
{
 auto*s=StormState339(z);auto*g=EditNativeSourceGraph313(z);if(!s||!g)return false;s->skill=skill;s->stateTime=0;s->eventHandled=false;
 if(trigger!=FusionSourceGraph313Param::Count){const auto die=g->parameters.triggers&FusionSourceGraph313Trigger(FusionSourceGraph313Param::Die);g->parameters.triggers=die|FusionSourceGraph313Trigger(trigger);}return true;
}
bool StormFace339(Zombie*z,bool right)
{SP339 shadow;return StormPoint339(z,"Shadow",shadow)&&SetNativeSourceFacing41(z,right)&&StormMove339(z,shadow,z->mRow);}
bool StormFinished339(Zombie*z,const char*name,float clip,bool timeoutOnly=false)
{
 const auto*s=StormState339(z);const auto*g=GetNativeSourceGraph313(z);const auto*def=FindFusionSourceGraph313(339);
 if(!s||!g||!def)return false;
 if(!timeoutOnly&&std::strcmp(def->states[g->layers[0].state].name,name)==0){auto*r=z->mApp->ReanimationTryToGet(z->mBodyReanimID);if(r&&r->mAnimTime>=.96f)return true;}
 return s->stateTime>=clip+.2f; // Actual AnimationTimedOut, PE CB2C=.2.
}
bool StormGather339(Zombie*z,bool inFront,std::vector<NativePlant41Key>&out)
{
 const auto*s=StormState339(z);std::vector<NativePlant41Key>list;if(!s||!CaptureNativeSourcePlantListOrder41(z->mBoard,list))return false;
 for(const auto&key:list){auto*p=ResolveNativeAttributePlant41(key);if(!p||p->mDead||p->mPlantHealth<=0||!p->mIsOnBoard||p->mPlantCol<0||p->mPlantCol>=z->mBoard->GetColumnCount())continue;
  SP339 pos;if(!GetNativeSourcePlantNodePoint(p,"Shadow",pos.x,pos.y))return false;
  if(inFront){float gx=0,gy=0,x=0,y=0;if(!NativeSourceGroundAnchor313(z,gx,gy)||!NativeBoardPointToSource313(z->mBoard,z->mRow,gy,pos.x,pos.y,x,y))return false;if(x>=s->home.x-.1f)continue;}
  out.push_back(key);
 }return true;
}
bool StormWeaponQuaternion339(Zombie*z,SQ339&out)
{
 auto*c=GetNativeContext(z->mBoard);std::array<float,6>m;if(!c||!c->zombieVisuals||!c->zombieVisuals->Matrix313(z,"Weapon",m))return false;
 const bool right=NativeSourceFacingRight41(z);const float angle=std::atan2(-m[1],right?-m[0]:m[0]);const auto q=Storm339RotateZ(angle);
 out=right?SQ339{q.z,q.w,0,0}:q;return true; // Actual root Y180 * planar local weapon quaternion.
}
bool StormBeginThrow339(Zombie*z)
{
 auto*s=StormState339(z);if(!s)return false;s->ballFadeTime=-1;
 if(!StormMove339(z,s->home,s->homeRow)||!StormFace339(z,false))return false;
 s=StormState339(z);s->weaponVisible=true;s->throwRecovered=false;s->lightningTarget=0;s->lightningTargetToken=0;
 return StormSet339(z,0,FusionSourceGraph313Param::StormThrow33941);
}
bool StormThrow339(Zombie*z)
{
 auto*s=StormState339(z);if(!s||!s->ready||s->dead||s->skill!=0||s->eventHandled)return true;
 SmallDirect41Lifetime owner(z);std::vector<NativePlant41Key>plants;if(!StormGather339(z,true,plants))return false;
 int targetRow=s->homeRow,targetCol=0;if(!plants.empty()){
  const auto&selected=plants[size_t(RandRangeInt(0,int(plants.size())-1))];auto*p=ResolveNativeAttributePlant41(selected);if(!p)return false;
  targetCol=p->mPlantCol;targetRow=p->mRow;
 }
 if(!StormGround339(owner.b,targetCol*1.35f-4.8f,targetRow,s->trident)||!StormPoint339(z,"Weapon/LightningTip",s->flightStart)||!StormWeaponQuaternion339(z,s->flightRotation))return false;
 s->eventHandled=true;s->tridentRow=uint8_t(targetRow);if(!StormPoint339(z,"Weapon",s->weapon))return false;s->weaponRotation=s->flightRotation;s->flightTipOffset={-4.28f,0};
 const float dx=s->trident.x-s->flightStart.x,dy=s->trident.y-s->flightStart.y;
 s->flightDuration=(std::clamp)(std::sqrt(dx*dx+dy*dy)/15.f,.46f,1.05f);s->weaponVisible=false;s->thrownPresent=true;s->tridentLanded=false;
 if(!LawnNet::NetPlaySourceSound284(owner.app,3,.5f))return false;z=owner.Get();return !z||StormSet339(z,1);
}
bool StormSummon339(Zombie*z)
{
 auto*s=StormState339(z);if(!s||!s->ready||s->dead||s->skill!=3||s->eventHandled)return true;
 SmallDirect41Lifetime owner(z);const int rows=GetNativeFusionRowCount(owner.b);std::vector<uint16_t>kinds(size_t(rows),317);FusionSourceDeathBudget319 budget;
 if(!GetNativeSourceZombieBirthBudget319(owner.b,kinds,budget)||!CanAllocateNativeSourceBudget319(owner.b,budget))return false;
 s->eventHandled=true;const float x=(owner.b->GetColumnCount()-1)*1.35f-4.8f;
 for(int row=0;row<rows;++row){z=owner.Get();if(!z)return true;NativeSourceZombieSpawnRequest request;request.kind=317;request.row=row;request.positioned=true;request.shadowX=float(owner.b->GetCellCenterX(0,row)+(x+4.8f)*kFusionBasePixelsX);
  if(!SpawnNativeSourceZombie(owner.b,request))return false;
 }return true; // Actual ignoreTerrain=true, hostile independent births; no parent.
}
bool StormBeginDash339(Zombie*z,bool returning)
{
 auto*s=StormState339(z);if(!s||!StormPoint339(z,"Shadow",s->moveStart))return false;s->moveEnd=returning?s->home:s->trident;s->afterimageTime=0;
 return StormFace339(z,returning)&&StormSet339(z,returning?7:5,returning?FusionSourceGraph313Param::StormDashBack33941:FusionSourceGraph313Param::StormDash33941);
}
bool StormNextRush339(Zombie*z)
{
 auto*s=StormState339(z);if(!s||!StormPoint339(z,"Shadow",s->moveStart))return false;
 if(s->rushStep>=10)s->moveEnd=s->home;
 else{const int rows=GetNativeFusionRowCount(z->mBoard),cols=z->mBoard->GetColumnCount(),half=(std::max)(1,cols/2);
  const int row=RandRangeInt(0,rows-1),col=(s->rushStep&1)?RandRangeInt(half,(std::max)(half+1,cols)-1):RandRangeInt(0,half-1);
  if(!StormGround339(z->mBoard,(std::clamp)(col,0,cols-1)*1.35f-4.8f,row,s->moveEnd))return false;}
 s->stateTime=0;return true;
}
bool StormCallLightning339(Zombie*z)
{
 auto*s=StormState339(z);if(!s||!s->ready||s->dead||s->skill!=8||s->eventHandled)return true;
 std::vector<NativePlant41Key>plants;if(!StormGather339(z,false,plants))return false;s->eventHandled=true;
 if(plants.empty())return StormSet339(z,11,FusionSourceGraph313Param::StormRecover33941);
 if(RandRangeInt(0,1)!=0){s->rushStep=0;s->ballAge=0;s->ballFadeTime=-1;
  return StormSet339(z,10,FusionSourceGraph313Param::StormRush33941)&&StormNextRush339(z);}
 const auto&key=plants[size_t(RandRangeInt(0,int(plants.size())-1))];auto*p=ResolveNativeAttributePlant41(key);if(!p)return false;
 s->lightningTarget=p->mNetId;s->lightningTargetToken=key.fullUid;s->damageTime=0;return StormSet339(z,9,FusionSourceGraph313Param::StormChannel33941);
}
bool StormPickup339(Zombie*z)
{
 auto*s=StormState339(z);if(!s||!s->ready||s->dead||s->skill!=6||s->eventHandled)return true;s->eventHandled=true;
 if(s->thrownPresent){s->pickupStart=s->weapon;s->pickupRotation=s->weaponRotation;s->pickupTime=0;}else s->weaponVisible=true;return true;
}
bool StormPickupUpdate339(Zombie*z)
{
 auto*s=StormState339(z);if(!s||s->pickupTime<0||!s->thrownPresent)return true;
 SP339 target;SQ339 rotation;if(!StormPoint339(z,"Weapon",target)||!StormWeaponQuaternion339(z,rotation))return false;
 s->pickupTime+=.01f;const float t=Storm339Smooth(s->pickupTime/.18f);s->weapon=Storm339Lerp(s->pickupStart,target,t);s->weaponRotation=Storm339Slerp(s->pickupRotation,rotation,t);
 if(t>=1){s->thrownPresent=false;s->pickupTime=-1;s->weaponVisible=true;}return true;
}
bool StormFlight339(Zombie*z)
{
 auto*s=StormState339(z);if(!s)return false;const float t=Storm339Clamp01(s->stateTime/s->flightDuration);
 if(s->thrownPresent&&!s->tridentLanded){const float height=(std::clamp)(std::abs(s->trident.x-s->flightStart.x)*.045f+1.15f,.4f,2.f);
  auto tip=Storm339Lerp(s->flightStart,s->trident,t);tip.y+=height*4*t*(1-t);
  const float angle=std::atan2(s->trident.y-s->flightStart.y+4*height*(1-2*t),s->trident.x-s->flightStart.x)+3.14159265358979323846f;
  s->weaponRotation=Storm339Slerp(s->flightRotation,Storm339RotateZ(angle),Storm339Smooth(t/.18f));const auto offset=Storm339Rotate(s->weaponRotation,s->flightTipOffset);
  s->weapon={tip.x-offset.x,tip.y-offset.y};s->landingRotation=s->weaponRotation;
 }
 if(t<1)return true;SmallDirect41Lifetime owner(z);
 if(!s->tridentLanded){std::vector<NativePlant41Key>plants;const int col=int((s->trident.x+5.6f)/1.35f);
  if(!CaptureNativeSourcePlantGridCellOrder41(owner.b,col,s->tridentRow,plants))return false;s->tridentLanded=true;
  for(const auto&key:plants){z=owner.Get();if(!z)return true;if(auto*p=ResolveNativeAttributePlant41(key))ApplyNativeSourcePlantDamage(p,1000000,14,z);}
 }
 z=owner.Get();if(!z)return true;s=StormState339(z);
 if(s->throwRecovered||s->stateTime>=s->flightDuration+.2f){s->summonTime=s->groundTime=0;return StormSet339(z,2);}return true;
}
bool StormWait339(Zombie*z)
{
 auto*s=StormState339(z);if(!s)return false;s->groundTime+=.01f;s->summonTime+=.01f;
 if(s->thrownPresent){const float angle=std::exp(-s->groundTime*9.f)*std::sin(s->groundTime*28.f)*4.f*.017453292f;
  const auto q=Storm339RotateZ(angle),a=s->landingRotation;
  s->weaponRotation={a.x*q.w+a.y*q.z,a.y*q.w-a.x*q.z,a.z*q.w+a.w*q.z,a.w*q.w-a.z*q.z};
  const auto offset=Storm339Rotate(s->weaponRotation,s->flightTipOffset);s->weapon={s->trident.x-offset.x,s->trident.y-offset.y};}
 if(s->skill==3){if(StormFinished339(z,"summon",.72f)){if(!StormSummon339(z))return false;return StormSet339(z,2);}return true;}
 if(s->groundTime>=9)return StormSet339(z,4,FusionSourceGraph313Param::StormDashReady33941);
 if(s->summonTime>=3){s->summonTime=0;return StormSet339(z,3,FusionSourceGraph313Param::StormSummon33941);}return true;
}
bool StormDashUpdate339(Zombie*z)
{
 auto*s=StormState339(z);if(!s)return false;const bool back=s->skill==7;const float t=Storm339Clamp01(s->stateTime/.32f);const auto p=Storm339Lerp(s->moveStart,s->moveEnd,Storm339Smooth(t));
 if(!StormMove339(z,p,t>=1?(back?s->homeRow:s->tridentRow):StormRow339(z->mBoard,p)))return false;
 s=StormState339(z);s->afterimageTime-=.01f;if(s->afterimageTime<=0)s->afterimageTime=.07f; // Procedural afterimage is explicitly cosmetic deferred.
 if(t<1)return true;if(back&&!StormFace339(z,false))return false;
 return StormSet339(z,back?8:6,back?FusionSourceGraph313Param::StormRaise33941:FusionSourceGraph313Param::StormPickup33941);
}
bool StormChannel339(Zombie*z)
{
 auto*s=StormState339(z);if(!s)return false;auto*p=z->mBoard->mPlants.DataArrayTryToGet(s->lightningTargetToken);const auto*d=GetNativePlantData(p);
 if(s->stateTime>=3||!p||p->mDead||p->mPlantHealth<=0||!d||d->instanceToken!=s->lightningTargetToken||p->mNetId!=s->lightningTarget)
  return StormSet339(z,11,FusionSourceGraph313Param::StormRecover33941);
 s->damageTime-=.01f;if(s->damageTime>0)return true;s->damageTime+=.25f;ApplyNativeSourcePlantDamage(p,120,14,z);return true;
}
bool StormRush339(Zombie*z)
{
 auto*s=StormState339(z);if(!s)return false;SP339 before;if(!StormPoint339(z,"Shadow",before))return false;
 const float t=Storm339Clamp01(s->stateTime/.18f);const auto next=Storm339Lerp(s->moveStart,s->moveEnd,t);if(!StormMove339(z,next,StormRow339(z->mBoard,next)))return false;
 SmallDirect41Lifetime owner(z);std::vector<NativePlant41Key>plants;if(!StormGather339(z,false,plants))return false;
 for(const auto&key:plants){z=owner.Get();if(!z)return true;auto*p=ResolveNativeAttributePlant41(key);if(!p)continue;
  float x=0,y=0,gx=0,gy=0;SP339 point;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||!NativeSourceGroundAnchor313(z,gx,gy)||!NativeBoardPointToSource313(owner.b,z->mRow,gy,x,y,point.x,point.y))return false;
  const double dx=next.x-before.x,dy=next.y-before.y,den=dx*dx+dy*dy;
  const double along=den>0?(std::clamp)(((point.x-before.x)*dx+(point.y-before.y)*dy)/den,0.,1.):0;
  const double ex=point.x-before.x-along*dx,ey=point.y-before.y-along*dy;
  if(ex*ex+ey*ey<=.65*.65)p->Die(0); // Actual virtual Plant.Die0, no damage/protection alias.
 }
 z=owner.Get();if(!z||t<1)return true;s=StormState339(z);
 if(s->rushStep<10){++s->rushStep;return StormNextRush339(z);}
 if(!StormMove339(z,s->home,s->homeRow))return false;s=StormState339(z);s->ballFadeTime=0;
 return StormSet339(z,11,FusionSourceGraph313Param::StormRecover33941);
}
}
bool UpdateNativeStorm339_41(Zombie*z)
{
 if(!StormAuthority339(z))return false;auto*s=StormState339(z);auto*ext=EditNativeExtendedZombie313(z);if(!s||!ext)return false;if(s->dead)return true;
 if(!s->ready){if(z->mBoard->mMainCounter<=ext->bornFrame)return true;s->ready=true;s->homeRow=uint8_t((std::clamp)(z->mRow,0,GetNativeFusionRowCount(z->mBoard)-1));
  if(!StormGround339(z->mBoard,(z->mBoard->GetColumnCount()-1)*1.35f-4.8f,s->homeRow,s->home))return false;return StormBeginThrow339(z);}
 s->stateTime+=.01f;s->ballAge+=.01f;if(s->ballFadeTime>=0)s->ballFadeTime+=.01f;
 if(!StormPickupUpdate339(z))return false;
 switch(s->skill){case 0:return !StormFinished339(z,"throw",1.41f,true)||StormThrow339(z);
 case 1:return StormFlight339(z);case 2:case 3:return StormWait339(z);
 case 4:return !StormFinished339(z,"dashReady",.25f)||StormBeginDash339(z,false);
 case 5:case 7:return StormDashUpdate339(z);
 case 6:if(StormFinished339(z,"pickup",.46f,true)){if(!StormPickup339(z))return false;if(StormState339(z)->ready&&StormState339(z)->skill==6)return StormBeginDash339(z,true);}return true;
 case 8:return !StormFinished339(z,"raise",.72f,true)||StormCallLightning339(z);
 case 9:return StormChannel339(z);case 10:return StormRush339(z);
 case 11:return !StormFinished339(z,"recover",.38f,true)||StormBeginThrow339(z);default:return false;}
}
bool DispatchNativeStorm339Event41(Zombie*z,int event)
{
 if(!StormAuthority339(z))return false;auto*s=StormState339(z);if(!s)return false;
 switch(FusionSourceGraph313Event(event)){
 case FusionSourceGraph313Event::StormThrow33941:return StormThrow339(z);
 case FusionSourceGraph313Event::StormFinishThrow33941:if(s->ready&&!s->dead)s->throwRecovered=true;return true;
 case FusionSourceGraph313Event::StormSummon33941:return StormSummon339(z);
 case FusionSourceGraph313Event::StormFinishSummon33941:return !s->ready||s->dead||s->skill!=3||StormSet339(z,2);
 case FusionSourceGraph313Event::StormPickup33941:return StormPickup339(z);
 case FusionSourceGraph313Event::StormFinishPickup33941:return !s->ready||s->dead||s->skill!=6||StormBeginDash339(z,true);
 case FusionSourceGraph313Event::StormCallLightning33941:return StormCallLightning339(z);
 case FusionSourceGraph313Event::StormFinishRecover33941:return !s->ready||s->dead||s->skill!=11||StormBeginThrow339(z);
 case FusionSourceGraph313Event::Destroy:return RetireNativeSourceZombie313(z,2);
 default:return false;}
}
bool ApplyNativeStorm339Body41(Zombie*z,int damage)
{
 if(!StormAuthority339(z)||damage<0)return false;auto*d=GetNativeSourceZombieData(z);auto*s=EditNativeExtendedZombie313(z);if(!d||!s)return false;
 const int64_t hp=int64_t(d->health)-damage;if(double(hp)<-2147483648.||double(hp)>=2147483648.)return false;
 d->health=float(hp);z->mBodyHealth=NativeSourceZombieLivenessHealth(d->health);s->bodyStage=GargCrack41(hp,z->mBodyMaxHealth);return true;
}
bool NativeStorm339Death41(Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||d->kind!=339||!FusionUsesSource41Zombie(339))return true;if(!StormAuthority339(z))return false;
 auto*s=StormState339(z);if(!s)return false;s->dead=true;s->ready=false;s->thrownPresent=false;s->pickupTime=-1;s->ballFadeTime=-1;return true;
}
