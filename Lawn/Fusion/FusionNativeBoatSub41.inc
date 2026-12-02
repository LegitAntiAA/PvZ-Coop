// Actual BoatImp71/CherrySubmarine237. Shared Zombie.CrashEntity water entry,
// source body crack helper, actual37 factory and full callback generations.
namespace {
NativeNextZombie343State* BoatSubState41(Zombie*z)
{auto*c=z?GetNativeContext(z->mBoard):nullptr;if(!c)return nullptr;auto i=c->nextZombies343.find(z->mBoard->mZombies.DataArrayGetID(z));return i==c->nextZombies343.end()?nullptr:&i->second;}
bool BoatSubAuthority41(const Zombie*z)
{return Host(z)&&FusionUsesSource41Zombie(Kind(z))&&FusionBoatSub41Kind(Kind(z));}
std::vector<int> BoatRows71_41(const Zombie*z,bool*sourceFallback=nullptr)
{
 std::vector<int>rows;
 // Exact cached BoatImp.GetZombieRow uses a row-valued counter starting at
 // own row, while its separate array pointer starts at rowType[0]. Retain it.
 const int n=GetNativeFusionRowCount(z->mBoard);
 for(int row=z->mRow,index=0;row<n;++row,++index)if(z->mBoard->mPlantRow[index]!=PLANTROW_POOL)rows.push_back(row);
 if(sourceFallback)*sourceFallback=rows.empty();if(rows.empty())rows.push_back(z->mRow);return rows;
}
bool BoatPop71_41(Zombie*z)
{
 if(!CanPopNativeBoat71_41(z))return false;
 if(z->mMindControlled)return RetireNativeSourceZombie313(z,2);
 SmallDirect41Lifetime owner(z);const auto&h=GetNativeExtendedZombie313Hooks();
 float shootX=0,shootY=0;if(!NativeSourcePoint313(z,BoatShoot71_41,shootX,shootY))return false;
 bool fallback=false;const auto rows=BoatRows71_41(z,&fallback);const int pick=fallback?0:h.randomInt(owner.b,0,int(rows.size()));if(pick<0||pick>=int(rows.size()))return false;
 const int row=rows[pick],origin=z->mRow;float land=0;
 if(!NativeSourceRowLandY313(owner.b,9.9f,row,land))return false;
 auto*child=SpawnNativeExtendedZombieAtAxis313(owner.b,37,row,9.9f,land,false);if(!child)return false;
 const uint32_t childUid=owner.b->mZombies.DataArrayGetID(child);const uint32_t token=GetNativeSourceZombieData(child)->instanceToken;const uint16_t net=child->mNetId;
 const auto born=[&]()->Zombie*{if(!owner.Same())return nullptr;auto*q=owner.b->mZombies.DataArrayTryToGet(childUid);const auto*d=GetNativeSourceZombieData(q);return q&&!q->mDead&&q->mNetId==net&&d&&d->kind==37&&d->instanceToken==token?q:nullptr;};
 // Source first changes the child's ROOT.x to shoot.x-1.5, keeping its factory
 // ROOT.y. Then AdjustPosition sets its SHADOW.y to the parent's Shadow.y-1.
 child=born();if(!child)return true;float rootX=0,rootY=0;
 if(!NativeSourcePoint313(child,"",rootX,rootY)||!h.placeRoot(child,shootX-1.5f,rootY))return false;
 z=owner.Get();child=born();if(!z||!child)return true;float cx=0,cy=0,px=0,py=0;
 if(!NativeSourcePoint313(child,"axis",cx,cy)||!NativeSourcePoint313(z,"axis",px,py)||!h.alignShadow(child,cx,py-1.f))return false;
 child=born();if(!child)return true;auto*s=EditNativeExtendedZombie313(child);if(!s||!ThrowNativeExtendedImp313(child,*s,h)||!SetNativeImpOriginalRow41(child,origin))return false;
 z=owner.Get();if(!z)return true;const int sound=h.randomInt(owner.b,110,112);if(sound<110||sound>=112)return false;h.sound(z,uint16_t(sound),.5f);return true;
}
bool UpdateBoatSub41(Zombie*z,NativeExtendedZombie313State&s)
{
 auto*next=BoatSubState41(z);if(!next)return false;const auto&h=GetNativeExtendedZombie313Hooks();
 if(!next->boatSubStarted41){if(z->mBoard->mMainCounter<=s.bornFrame)return true;
  next->boatSubStarted41=true;if(Kind(z)==237){z->mInPool=true;GetNativeSourceZombieData(z)->originSpeed/=3.f;}}
 if(z->mBoard->mMainCounter&1)return true;SmallDirect41Lifetime owner(z);
 if(Kind(z)==71){bool attack=false;if(!h.baseContact(z,attack))return false;z=owner.Get();if(!z)return true;z->mIsEating=attack;}
 else z->mIsEating=false; // Actual237 CanAttack is RETfalse.
 std::vector<NativeEternal41Contact>contacts;if(!CaptureNativeSourceCrashContacts41(z,contacts))return false;
 for(const auto&ref:contacts){z=owner.Get();if(!z)return true;
  if(Kind(z)==71&&!z->mMindControlled&&z->mIsEating){auto*g=EditNativeSourceGraph313(z);if(!g)return false;g->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Pop);}
  bool returned=false;if(!ApplyNativeSourceBaseCrashContact41(z,ref,Kind(z)==237?.3f:1.f,returned,true))return false;
 }
 return true;
}
bool BoatSubEvent41(Zombie*z,FusionSourceGraph313Event event)
{
 if(Kind(z)==71&&event==FusionSourceGraph313Event::Pop)return BoatPop71_41(z);
 if(Kind(z)==71&&event==FusionSourceGraph313Event::BoatPopOver41)return RetireNativeSourceZombie313(z,2);
 return false; // Neither actual controller has a death/Bite callback.
}
}
bool ApplyNativeBoatSub41Body(Zombie*z,int damage)
{
 if(!BoatSubAuthority41(z)||damage<0)return false;auto*d=GetNativeSourceZombieData(z);auto*s=EditNativeExtendedZombie313(z);if(!s)return false;
 const double hp=double(d->health)-damage;if(hp<(std::numeric_limits<int>::min)())return false;
 d->health=float(hp);z->mBodyHealth=NativeSourceZombieLivenessHealth(d->health);s->bodyStage=GargCrack41(int64_t(d->health),z->mBodyMaxHealth);return true;
}
bool CanPopNativeBoat71_41(Zombie*z,std::string*error)
{
 if(!BoatSubAuthority41(z)||Kind(z)!=71)return false;
 if(z->mMindControlled)return CanRetireNativeSourceZombie313(z,2,error);
 if(!EnsureNativeExtended347Resources(z->mBoard,71,error))return false;
 const uint16_t child[]={37};if(!CanAllocateNativeSourceZombieBatch280(z->mBoard,child,error))return false;
 float x=0,y=0;if(!NativeSourcePoint313(z,BoatShoot71_41,x,y))return false;
 // Each possible source row is accepted before the one RNG draw; never filter
 // the authored row candidates to fit a more convenient native terrain.
 for(int row:BoatRows71_41(z)){NativeSourceZombieSpawnRequest r;r.kind=37;r.row=row;if(!CanSpawnNativeSourceZombie(z->mBoard,r))return false;}
 return true;
}
bool NativeBoatSub41Death(Zombie*z)
{if(!BoatSubAuthority41(z))return false;GetNativeExtendedZombie313Hooks().sound(z,43,.5f);return true;} // Direct GameAPP.particles34 VFX explicitly deferred.
bool SetNativeImpOriginalRow41(Zombie*z,int row)
{
 const auto*d=GetNativeSourceZombieData(z);if(!Host(z)||!d||!FusionActualImpParent41Kind(d->kind)||!FusionUsesSource41Zombie(d->kind)||row<0||row>=GetNativeFusionRowCount(z->mBoard))return false;
 GetNativeContext(z->mBoard)->sourceImpOriginalRow41[z->mBoard->mZombies.DataArrayGetID(z)]=row;return true;
}
bool StartNativeImp37_41(Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);auto*s=EditNativeExtendedZombie313(z);if(!Host(z)||!d||!FusionActualImpParent41Kind(d->kind)||!FusionUsesSource41Zombie(d->kind)||!s)return false;
 auto*c=GetNativeContext(z->mBoard);const auto uid=z->mBoard->mZombies.DataArrayGetID(z);auto&next=c->nextZombies343[uid];if(next.impStarted41)return true;
 if(z->mBoard->mMainCounter<=s->bornFrame)return true;next.impStarted41=true;
 NativeExtendedZombie313Input i;if(!GetNativeExtendedZombie313Hooks().input(z,i))return false;
 const int column=i.sourceShadowX< -5.6f?0:(std::min)(z->mBoard->GetColumnCount()-1,int((i.sourceShadowX+5.6f)/1.35f));
 s->impMaximumVx=column<=5?-2.f:-3.f;
 const auto it=c->sourceImpOriginalRow41.find(uid);const int origin=it==c->sourceImpOriginalRow41.end()?0:it->second;
 if(origin==z->mRow)s->impVerticalSpeed=1.f;
 else if(origin>z->mRow)s->impVerticalSpeed*=float(origin-z->mRow);
 else s->impVerticalSpeed/=float(z->mRow-origin);
 return std::isfinite(s->impVerticalSpeed);
}
int NativeImpGravityRowDelta41(const Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);const auto*c=z?GetNativeContext(z->mBoard):nullptr;
 if(!d||!c||!FusionActualImpParent41Kind(d->kind)||!FusionUsesSource41Zombie(d->kind))return 1;
 const auto it=c->sourceImpOriginalRow41.find(z->mBoard->mZombies.DataArrayGetID(const_cast<Zombie*>(z)));const int origin=it==c->sourceImpOriginalRow41.end()?0:it->second;
 return origin==z->mRow?1:z->mRow-origin;
}
