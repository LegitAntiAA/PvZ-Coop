// Included inside SniperLeaves' actual source geometry namespace.
Plant*Sniper946Target41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d)return nullptr;const auto ref=d->sourceTargetPlant41;if(!ref.id)return nullptr;
 auto*q=p->mBoard->mPlants.DataArrayTryToGet(ref.token);const auto*qd=GetNativePlantData(q);
 return q&&qd&&qd->instanceToken==ref.token&&q->mNetId==ref.id?q:nullptr;
}
bool Sniper946Angle41(Plant*p,float tx,float ty,float&angle)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"HeadPos",x,y))return false;
 angle=float(std::atan2(-(ty-y)/GetNativeFusionPixelsY(p->mBoard),(tx-x)/kFusionBasePixelsX)*180./pi);return std::isfinite(angle);
}
bool Sniper946CanHit41(Zombie*z)
{if(!z||z->mDead||!GetNativeSourceZombieData(z)||z->mMindControlled)return false;const int s=GetNativeFusionZombieStatus(z);return s!=7&&s!=12&&s!=20&&s!=21;}
Zombie*Sniper946Search41(Plant*p)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,SniperLeavesMuzzle41(946),x,y))return nullptr;
 Zombie*best=nullptr;float closest=(std::numeric_limits<float>::max)();
 for(int angle=-10;angle<=10;angle+=5){const double a=angle*pi/180.;std::vector<SniperLeavesRayHit41>hits;
  if(!SniperLeavesRay41(p->mBoard,x,y,std::cos(a),std::sin(a),hits))return nullptr;
  for(auto hit:hits){auto*z=ResolveNativePoisonRecipient41(hit.recipient);if(!Sniper946CanHit41(z))continue;
   float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy)||zx<=x)continue;const float distance=std::abs(zx-x);
   if(distance<closest){closest=distance;best=z;}}
 }
 if(best){float zx=0,zy=0,angle=0;if(!Shooter33ZombieCenter41(best,zx,zy)||!Sniper946Angle41(p,zx,zy,angle))return nullptr;
  GetNativePlantData(p)->sourceSniperLeaves41.angle946=(std::clamp)(angle,-10.f,10.f);}
 return best;
}
bool Sniper946ValidateTarget41(Plant*p)
{
 auto*d=GetNativePlantData(p);auto*q=Sniper946Target41(p);if(!q)return true;const auto*qd=GetNativePlantData(q);
 float x=0,y=0,angle=0;
 if(q->mPlantHealth<1||q->mPlantCol<=p->mPlantCol+1||(qd->kind!=949&&qd->kind!=982)){d->sourceTargetPlant41={};return true;}
 if(!GetNativeSourcePlantNodePoint(q,"Shoot",x,y)||!Sniper946Angle41(p,x,y,angle))return false;
 if(std::abs(angle)>30.f)d->sourceTargetPlant41={};return true;
}
bool Sniper946SetTarget41(Plant*p,int col,int row)
{
 auto*d=GetNativePlantData(p);d->sourceTargetPlant41={};std::vector<NativePlant41Key>cell;
 if(!CaptureNativeSourcePlantGridCellOrder41(p->mBoard,col,row,cell))return false;
 // Source enumerates the real cell list and assigns EVERY matching kind; it
 // validates the LAST candidate after enumeration, never first-eligible.
 for(auto key:cell)if(key.kind==949||key.kind==982)if(auto*q=ResolveNativeAttributePlant41(key))d->sourceTargetPlant41={q->mNetId,key.instanceToken};
 return Sniper946ValidateTarget41(p);
}
int Sniper946F32I32_41(float v)
{return std::isfinite(v)&&double(v)>=-2147483648.&&double(v)<2147483648.?int(v):(std::numeric_limits<int>::min)();}
bool Sniper946Damage41(Plant*p,int&raw)
{
 const auto*d=GetNativePlantData(p);if(!d||p->mPlantMaxHealth<=0)return false;Shooter33Owner41 owner(p);
 const int attack=d->sourceAttack41.damage,three=SniperLeavesI32_41(uint32_t(attack)*3u);
 const float blend=(std::clamp)(1.f-float(p->mPlantHealth)/float(p->mPlantMaxHealth),0.f,1.f);
 const float value=(float(three)-float(attack))*blend+float(attack);raw=Sniper946F32I32_41(value);
 // Actual current health is sampled for damage BEFORE virtual self TakeDamage.
 // Source TravelUltimate20/21 are outside the ordinary supported world.
 if(p->mPlantHealth>p->mPlantMaxHealth/16)ApplyNativeSourcePlantDamage(p,p->mPlantMaxHealth/80,0);
 return owner.World();
}
void Sniper946ClearLines41(Plant*p)
{
 auto*c=GetNativeContext(p?p->mBoard:nullptr);const auto*d=GetNativePlantData(p);if(!c||!d)return;
 const auto uid=p->mBoard->mPlants.DataArrayGetID(p);auto i=c->sourceBigSniper946Lines41.find(uid);
 if(i!=c->sourceBigSniper946Lines41.end()&&i->second.token==d->instanceToken&&i->second.netId==p->mNetId)c->sourceBigSniper946Lines41.erase(i);
}
bool Sniper946Lines41(Plant*p,SourceBigSniper946LineList41&out)
{
 const auto*c=GetNativeContext(p?p->mBoard:nullptr);if(!c)return false;const auto uid=p->mBoard->mPlants.DataArrayGetID(p);auto i=c->sourceBigSniper946Lines41.find(uid);
 out={};if(i==c->sourceBigSniper946Lines41.end())return true;const auto&v=i->second;const auto*d=GetNativePlantData(p);
 if(!d||v.token!=d->instanceToken||v.netId!=p->mNetId||v.epoch!=c->epoch||v.lifetimeSerial!=c->lifetimeSerial)return false;
 out=v;return true;
}
bool Sniper946DrawLines41(Plant*p)
{
 Sniper946ClearLines41(p);Shooter33Owner41 owner(p);if(!owner.bound)return false;
 SourceBigSniper946LineList41 lines{owner.key.instanceToken,owner.key.epoch,owner.key.lifetimeSerial,owner.net,1};
 if(auto*q=Sniper946Target41(p)){
  if(!GetNativeSourcePlantNodePoint(q,"Shoot",lines.startX,lines.startY))return false;lines.count=5;
 }else if(!GetNativeSourcePlantNodePoint(p,"HeadPos/head/Shoot/T3_1/Start",lines.startX,lines.startY))return false;
 GetNativeContext(owner.key.board)->sourceBigSniper946Lines41[owner.key.fullUid]=lines;return true;
}
bool Sniper946Ray41(Plant*p,float x,float y,float angle,int hitType)
{
 Shooter33Owner41 owner(p);auto*d=GetNativePlantData(p);
 if(hitType!=946)if(auto*q=Sniper946Target41(p))hitType=GetNativePlantData(q)->kind;
 int raw=0;if(!Sniper946Damage41(p,raw))return false;if(!(p=owner.P(false)))return true;
 if(hitType==982){float amp=0;auto*q=Sniper946Target41(p);if(!q||!GetNativeSourceGoldPlantern982Amplification41(q,amp))return false;
  raw=SniperLeavesI32_41(uint32_t(raw)+uint32_t(Sniper946F32I32_41(float(raw)*amp)));}
 const double a=angle*pi/180.;std::vector<SniperLeavesRayHit41>hits;
 if(!SniperLeavesRay41(owner.key.board,x,y,std::cos(a),std::sin(a),hits))return false;bool hitAny=false;
 for(auto hit:hits){p=owner.P(false);if(!p)return true;auto*z=ResolveNativePoisonRecipient41(hit.recipient);if(!Sniper946CanHit41(z))continue;
  if(!CanApplyNativeSourceTypedDamage41(z,hitType==949?3:1,raw,946,false))return false;
  const float hx=x+float(std::cos(a)*hit.distance*kFusionBasePixelsX),hy=y-float(std::sin(a)*hit.distance*GetNativeFusionPixelsY(owner.key.board));
  const int bomb=Sniper946F32I32_41(float(raw)*.05f),row=z->mRow;
  if(hitType==949&&!CanApplyNativeSourceCherry269ExplosionAt(owner.key.board,hx,hy,row,2,946,bomb,false,nullptr,1.f,1))return false;
  (void)ApplyNativeSourceTypedDamage41(z,hitType==949?3:1,raw,946,false);if(!owner.World())return true;
  if(hitType==949){z=ResolveNativePoisonRecipient41(hit.recipient);const int currentRow=z?z->mRow:row;
   (void)ApplyNativeSourceCherry269ExplosionAt(owner.key.board,hx,hy,currentRow,2,946,bomb,false,nullptr,1.f,1);}
  else if(hitType==982){auto*c=GetNativeContext(owner.key.board);int after=0;if(!TryCreditFusionMoney(c->money,50,after))return false;c->money=after;}
  if(!owner.World())return true;p=owner.P(false);z=ResolveNativePoisonRecipient41(hit.recipient);if(!p)return true;
  d=GetNativePlantData(p);const auto*zd=GetNativeSourceZombieData(z);
  if(z&&zd&&d->sourceShootingLevel41>0&&!SourceSniper41Boss(zd->kind)){
   const int64_t current=int64_t(GetNativeFusionZombieHealth(z))+z->mHelmHealth+z->mShieldHealth;
   const int64_t maximum=int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth+z->mShieldMaxHealth;
   const int pct=SniperLeavesI32_41(uint32_t(d->sourceShootingLevel41)*10u);
   const float percentProduct=float(maximum)*float(pct);
   const int64_t threshold=int64_t(percentProduct*.01f);
   if(current<threshold){if(!CanForceNativeSourceCarred41(z,946))return false;(void)ForceNativeSourceCarred41(z,946);if(!owner.World())return true;}
  }
  hitAny=true; // Source PS27 for949 is a cosmetic tail after the real MidBomb.
 }
 if(hitAny&&owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);return true;
}
bool Sniper946Pulse41(Plant*p)
{
 Shooter33Owner41 owner(p);SourceBigSniper946LineList41 lines;if(!Sniper946Lines41(p,lines))return false;
 if(lines.count>=2){for(float angle:{0.f,10.f,-10.f}){p=owner.P(false);if(!p)return true;if(!Sniper946Ray41(p,lines.startX,lines.startY,angle,-1))return false;}return true;}
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"HeadPos",x,y))return false;
 return Sniper946Ray41(p,x,y,GetNativePlantData(p)->sourceSniperLeaves41.angle946,946);
}
bool Sniper946Shoot1_41(Plant*p)
{
 Shooter33Owner41 owner(p);if(!Sniper946DrawLines41(p))return false;
 LawnNet::NetPlaySourceSound284(owner.key.app,135,.3f,RandRangeFloat(.8f,1.2f));
 if((p=owner.P(false)))if(!Sniper946Pulse41(p))return false;
 if((p=owner.P(false)))GetNativePlantData(p)->batchMode=8;return true;
}
bool Sniper946ShootUpdate41(Plant*p)
{
 auto*d=GetNativePlantData(p);d->sourceAttack41.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 if(d->sourceAttack41.countdown>=0||d->batchMode!=8)return true;
 d->sourceAttack41.countdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f);
 if(!Sniper946ValidateTarget41(p))return false;
 if(auto*q=Sniper946Target41(p)){float x=0,y=0,angle=0;if(!GetNativeSourcePlantNodePoint(q,"Shoot",x,y)||!Sniper946Angle41(p,x,y,angle))return false;d->sourceSniperLeaves41.angle946=angle;}
 else if(!Sniper946Search41(p)&&!SniperLeavesBossShootable41(p)&&!NativeGoldMagnet269CanTrigger(p))return true;
 d->sourceAttack41.timeline.shootQueued=true;d->batchMode=28;return true;
}
