// Actual SnowShieldZombie50. Existing isThrow carries source bounding+2AC;
// secondArmorStage343 carries this actor's own Shield renderer/child stage.
namespace {
struct SnowShield50Bullet {
 uint32_t uid;uint16_t net,kind;float rootX,centerX,centerY;uint8_t way;
 Projectile* Get(const SmallDirect41Lifetime&owner)const {
  if(!owner.Same())return nullptr;auto*p=owner.b->mProjectiles.DataArrayTryToGet(uid);const auto*d=GetNativeProjectileData(p);
  return p&&!p->mDead&&p->mNetId==net&&d&&d->kind==kind&&d->sourceRevision41?p:nullptr;
 }
};
// -1 is the actual early return in both source methods, not an ignored bullet.
int SnowShield50Way(uint8_t way,bool controlled)
{if(way==0||way==16)return controlled?-1:1;if(way==6||way==7)return controlled?1:-1;return 0;}
bool SnowShield50Center(Zombie*z,float range,float&x,float&y)
{
 FusionAnimationBoxCollider303 box;float rootX=0,rootY=0;
 if(!GetNativeSourceZombieBody313(z,box,rootX,rootY))return false;
 const float scale=60*z->mScaleZombie;
 x=rootX+scale*(NativeSourceFacingRight41(z)?box.aabb[2]:box.aabb[0])+
  (NativeSourceFacingRight41(z)?range:-range)*float(kFusionBasePixelsX);
 y=rootY-scale*(box.aabb[1]+box.aabb[3])*.5f;return std::isfinite(x)&&std::isfinite(y);
}
bool SnowShield50Bullets(Zombie*z,float range,float width,std::vector<SnowShield50Bullet>&out)
{
 float x=0,y=0;if(!SnowShield50Center(z,range,x,y))return false;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(z->mBoard));
 const std::array<MiasmaPoint41,4>probe={{{x-width*.5f*px,y-1.5f*py},{x+width*.5f*px,y-1.5f*py},
  {x+width*.5f*px,y+1.5f*py},{x-width*.5f*px,y+1.5f*py}}};
 std::vector<SnowShield50Bullet>hits;Projectile*p=nullptr;
 while(z->mBoard->mProjectiles.IterateNext(p)){
  const auto*d=GetNativeProjectileData(p);
  if(p->mDead||!d||!d->sourceRevision41||p->mRow!=z->mRow||d->isZombieBullet==!z->mMindControlled)continue;
  FusionAnimationBoxCollider303 box;if(!GetNativeSourceProjectileBox41(p,box)||!box.enabled||!box.nodeActive)continue;
  std::array<MiasmaPoint41,4>body;float left=0,right=0,top=0,bottom=0;
  for(unsigned i=0;i<4;++i){body[i]={p->mPosX+20+box.corners[i][0]*px,p->mPosY+p->mPosZ+20-box.corners[i][1]*py};
   if(!i){left=right=body[i].x;top=bottom=body[i].y;}else{left=(std::min)(left,body[i].x);right=(std::max)(right,body[i].x);top=(std::min)(top,body[i].y);bottom=(std::max)(bottom,body[i].y);}}
  if(SourceMine41PolygonsTouch(probe,body))hits.push_back({z->mBoard->mProjectiles.DataArrayGetID(p),p->mNetId,d->kind,p->mPosX+20,(left+right)*.5f,(top+bottom)*.5f,d->sourceMovingWay41});
 }
 out.swap(hits);return true;
}
bool SnowShield50BlockerStatus(int status)
{switch(status){case 1:case 3:case 7:case 9:case 10:case 12:case 16:case 20:case 21:case 23:case 24:case 44:return false;default:return true;}}
bool SnowShield50Probe(Zombie*z,NativeExtendedZombie313State&s)
{
 std::vector<SnowShield50Bullet>hits;if(!SnowShield50Bullets(z,5.5f,.5f,hits))return false;
 float center=0,cy=0;if(!SnowShield50Center(z,1,center,cy))return false;
 const SnowShield50Bullet*best=nullptr;float closest=(std::numeric_limits<float>::max)();
 for(const auto&hit:hits){const int decision=SnowShield50Way(hit.way,z->mMindControlled);if(decision<0)return true;if(!decision)continue;
  const float distance=std::abs(hit.rootX-center);if(closest<=distance)continue;best=&hit;closest=distance;}
 if(!best)return true;
 float ownerX=0,ownerY=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",ownerX,ownerY))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(z->mBoard,order))return false;
 bool blocked=false;
 for(auto uid:order){auto*q=z->mBoard->mZombies.DataArrayTryToGet(uid);
  if(!q||q->mDead||q==z||!SnowShield50BlockerStatus(GetNativeFusionZombieStatus(q)))continue;
  if(q->mRow!=z->mRow){blocked=false;continue;}
  float otherX=0,otherY=0;if(!GetNativeSourceZombie269NodePoint(q,"Shadow",otherX,otherY))return false;
  // Source ValueBetween(min,value,max): min<value<=max. Source overwrites
  // the result for every surviving list entry, including other rows.
  blocked=z->mMindControlled?(ownerX<otherX&&otherX<=best->rootX):(best->rootX<otherX&&otherX<=ownerX);
 }
 if(!blocked){auto*g=EditNativeSourceGraph313(z);if(!g)return false;g->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Rebound);s.isThrow=true;}
 return true;
}
bool SnowShield50ReboundPlan(Zombie*z,std::vector<SnowShield50Bullet>&shots,bool&early,int&raw)
{
 const auto*d=GetNativeSourceZombieData(z);const auto*s=GetNativeExtendedZombie313(z);if(!d||!s)return false;
 shots.clear();early=false;raw=0;if(s->sourceStatus!=26||d->beforeDying)return true;
 const auto*profile=FindFusionZombieProfile(50);if(!profile)return false;raw=int(float(GetNativeSourceZombieBiteDamage(z,profile->biteDamage))*.4f);
 std::vector<SnowShield50Bullet>hits;if(!SnowShield50Bullets(z,1,1,hits))return false;
 for(const auto&hit:hits){const int decision=SnowShield50Way(hit.way,z->mMindControlled);if(decision<0){early=true;break;}if(decision)shots.push_back(hit);}
 if(shots.empty())return true;
 if(!CanCreateNativeSourceSnowBall41(z->mBoard,z->mRow,raw,z->mMindControlled?0:6,!z->mMindControlled))return false;
 FusionSourceDeathBudget319 peak;peak.projectiles=uint32_t(shots.size());
 return CanAllocateNativeSourceBudget319(z->mBoard,peak)&&
  (early||CanApplyNativeSourceTypedDamage41(z,14,raw,-1,false));
}
bool UpdateSnowShield50(Zombie*z,NativeExtendedZombie313State&s,const NativeExtendedZombie313Hooks&h)
{
 SmallDirect41Lifetime owner(z);
 if(!s.beforeDying&&s.sourceStatus!=1&&z->mHasHead){bool attacking=false;if(!h.baseContact(z,attacking))return false;z=owner.Get();if(!z)return true;z->mIsEating=attacking;}
 else NativeClockOnlyZombieClear309(z);
 return (owner.b->mMainCounter&1)||s.sourceStatus!=26||s.isThrow||s.beforeDying||SnowShield50Probe(z,s);
}
}
bool CanReboundNativeSnowShield50(Zombie*z,std::string*)
{if(!Host(z)||Kind(z)!=50)return false;std::vector<SnowShield50Bullet>shots;bool early=false;int raw=0;return SnowShield50ReboundPlan(z,shots,early,raw);}
bool ReboundNativeSnowShield50(Zombie*z)
{
 if(!Host(z)||Kind(z)!=50)return false;const auto*s=GetNativeExtendedZombie313(z);const auto*d=GetNativeSourceZombieData(z);
 if(!s||!d)return false;if(s->sourceStatus!=26||d->beforeDying)return true;
 std::vector<SnowShield50Bullet>shots;bool early=false;int raw=0;if(!SnowShield50ReboundPlan(z,shots,early,raw))return false;
 const SmallDirect41Lifetime owner(z);const bool controlled=z->mMindControlled;const int row=z->mRow;bool converted=false;
 for(const auto&shot:shots){z=owner.Get();if(!z)return true;auto*p=shot.Get(owner);if(!p)continue;
  // NEW actual101 before Bullet.Die on the real intercepted actor.
  if(!CreateNativeSourceSnowBall41(owner.b,row,shot.centerX,shot.centerY,raw,controlled?0:6,!controlled))return false;
  p=shot.Get(owner);if(p)p->Die();converted=true;}
 if(early)return true; // Actual branch196 skips sound/self-debit/bounding reset.
 z=owner.Get();if(!z)return true;
 if(converted){LawnNet::NetPlaySourceSound284(owner.app,131,.3f,RandRangeFloat(1.f,1.5f));
  z=owner.Get();if(!z)return true;if(!ApplyNativeSourceTypedDamage41(z,14,raw,-1,false))return false;}
 z=owner.Get();if(z)if(auto*current=EditNativeExtendedZombie313(z))current->isThrow=false;return true;
}
bool FallNativeSnowShield50(Zombie*z)
{
 if(!Host(z)||Kind(z)!=50)return false;auto*s=EditNativeExtendedZombie313(z);auto*g=EditNativeSourceGraph313(z);if(!s||!g)return false;
 // Source fall destroys the actual Shield reference and changes status0.
 // HP/type clearing belongs to SecondArmorTakeDamage, not this virtual.
 if(!CommitNativeSource41ArmorEvent(z,FusionSource41ArmorEvent::DoorSecondObjectDestroyed))return false;
 z->mShieldType=SHIELDTYPE_NONE;z->mHasObject=false;s->sourceStatus=0;
 g->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::LoseShield);return true;
}
bool ApplyNativeSnowShield50Armor(Zombie*z,int damage,int&remaining)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||d->kind!=50||!FusionUsesSource41Zombie(50))return false;
 remaining=0;if(!Host(z)||z->mDead||damage<0)return true;auto*s=EditNativeExtendedZombie313(z);if(!s||s->failed)return true;
 const int hp=z->mShieldHealth;if(hp<=0){remaining=damage;return true;}
 if(damage>=hp){if(!FallNativeSnowShield50(z)){s->failed=true;return true;}
  z->mShieldHealth=0;remaining=damage-hp;CommitNativeSource41ArmorEvent(z,FusionSource41ArmorEvent::SecondRemoved);}
 else{z->mShieldHealth=hp-damage;const int third=z->mShieldMaxHealth/3,upper=int(int64_t(z->mShieldMaxHealth)*2/3);
  s->secondArmorStage343=z->mShieldHealth<third?2:z->mShieldHealth>third&&z->mShieldHealth<=upper?1:0;}
 return true;
}
