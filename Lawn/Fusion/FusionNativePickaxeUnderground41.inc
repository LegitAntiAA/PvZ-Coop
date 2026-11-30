namespace {
NativeNextZombie343State* PickaxeUnderground41State(Zombie*z)
{auto*c=GetNativeContext(z?z->mBoard:nullptr);const auto*d=GetNativeSourceZombieData(z);if(!c||!d)return nullptr;auto i=c->nextZombies343.find(d->instanceToken);return i==c->nextZombies343.end()?nullptr:&i->second;}
bool ReleasePickaxeUnderground41(Zombie*z)
{
 auto*s=PickaxeUnderground41State(z);if(!s)return false;if(s->pickaxeReleased41)return true;
 const auto kinds=s->pickaxeCaptured41;auto*b=z->mBoard;auto*app=z->mApp;float x=0,y=0;if(!NativeSourcePoint313(z,"axis",x,y)||(!kinds.empty()&&!CanAllocateNativeSourceZombieBatch280(b,kinds)))return false;
 const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;const int row=z->mRow;
 // Source RiseEvent always SetZombie, never MC, even for a controlled parent.
 s->pickaxeReleased41=true;for(auto kind:kinds){float land=0;if(!NativeSourceRowLandY313(b,x,row,land)||!SpawnNativeExtendedZombieAtAxis313(b,kind,row,x,land,false))return false;
  if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;}return true;
}
bool CapturePickaxeUnderground41(Zombie*z)
{
 float x=0,y=0;if(!NativeSourcePoint313(z,"axis",x,y))return false;auto*b=z->mBoard;std::vector<uint32_t> targets;Zombie*q=nullptr;
 while(b->IterateZombies(q)){const auto*d=GetNativeSourceZombieData(q);if(q==z||q->mDead||!d||q->mMindControlled||q->mRow!=z->mRow||d->kind==54||d->kind==320||SourceChomper41Gargantuar(d->kind)||SourceCaltrop41Driver(d->kind))continue;const int status=GetNativeFusionZombieStatus(q);if(status==10||status==12)continue;
  float qx=0,qy=0;if(!NativeSourcePoint313(q,"axis",qx,qy))return false;if(std::abs(qx-x)<1){if(!CanRetireNativeSourceZombie313(q,2))return false;targets.push_back(b->mZombies.DataArrayGetID(q));}}
 Owner owner(z);auto*app=z->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 for(auto uid:targets){q=b->mZombies.DataArrayTryToGet(uid);if(!q||q->mDead)continue;const auto kind=Kind(q);if(!RetireNativeSourceZombie313(q,2))return false;
  if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;z=owner.Get();if(!z)return true;auto*s=PickaxeUnderground41State(z);if(!s)return false;s->pickaxeCaptured41.push_back(kind);}
 return true;
}
bool PickaxeUnderground41Rise(Zombie*z,const NativeExtendedZombie313Hooks&h)
{auto*s=EditNativeExtendedZombie313(z);if(!s||s->sourceStatus!=12)return true;s->sourceStatus=13;h.graph.stateFor(z)->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Rise);return true;}
bool UpdatePickaxeUnderground41(Zombie*z,NativeExtendedZombie313State&s,const NativeExtendedZombie313Hooks&h)
{
 if(s.sourceStatus==1)return true;Owner owner(z);
 if(s.attributeCountdown>0&&GetNativeSourceZombieData(z)->originSpeed>0&&z->mIceTrapCounter==0&&z->mButteredCounter==0){s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.01f);if(s.attributeCountdown==0&&!CapturePickaxeUnderground41(z))return false;z=owner.Get();if(!z)return true;}
 auto*current=EditNativeExtendedZombie313(z);if(!current)return false;
 if(current->sourceStatus==0)return UpdateNativeSourcePickaxeProgress41(z,Kind(z)==319?80.f:160.f);
 if(current->sourceStatus!=12||z->mBoard->mMainCounter%2)return true;
 NativeExtendedZombie313Input input;auto*next=PickaxeUnderground41State(z);if(!next||!h.input(z,input))return false;
 if(int((input.sourceAxisX+5.6f)/1.35f)<=next->pickaxeRiseColumn41)return PickaxeUnderground41Rise(z,h);
 std::vector<NativeExtendedZombie313Ref> hits;if(!h.bodyContacts(z,hits))return false;
 for(const auto&hit:hits){if(hit.zombie)continue;auto*p=z->mBoard->mPlants.DataArrayTryToGet(hit.localUID);const auto*d=GetNativePlantData(p);if(!p||p->mDead||!d||p->mRow!=z->mRow)continue;const auto k=d->kind;
  if(k==925||k==935||k==1099)return PickaxeUnderground41Rise(z,h);
  if(k==911||k==922){std::vector<Plant*> connected;if(!QueryNativeSourceMagnetRecipients41(p,connected))return false;for(auto*v:connected)if(const auto*vd=GetNativePlantData(v);vd&&(vd->kind==935||vd->kind==1099))return PickaxeUnderground41Rise(z,h);}}
 return true;
}
bool PickaxeUnderground41Event(Zombie*z,FusionSourceGraph313Event ev,const NativeExtendedZombie313Hooks&h)
{
 if(ev==FusionSourceGraph313Event::FallComplete){auto*s=EditNativeExtendedZombie313(z);if(!s)return false;s->sourceStatus=0;return true;}
 if(ev==FusionSourceGraph313Event::Land)return Kind(z)==320?ReleasePickaxeUnderground41(z):true;
 if(ev==FusionSourceGraph313Event::Bite)return NativeSourcePickaxeBite41(z);
 if(ev==FusionSourceGraph313Event::Destroy){h.retire(z,2);return true;}
 if(ev==FusionSourceGraph313Event::FallSound){h.sound(z,7,.5f);return true;}return false;
}
}
bool ApplyNativePickaxeUndergroundArmor41(Zombie*z,int raw,int&overflow)
{
 if(!z||(!FusionPickaxeUnderground41Kind(Kind(z))&&Kind(z)!=253))return false;overflow=0;if(!Host(z)||raw<0)return true;
 auto*s=EditNativeExtendedZombie313(z);if(!s)return true;const int hp=z->mHelmHealth;if(raw>=hp){z->mHelmHealth=0;z->mHelmType=HELMTYPE_NONE;CommitNativeSource41ArmorEvent(z,FusionSource41ArmorEvent::FirstRemoved);overflow=raw-hp;}
 else{z->mHelmHealth=hp-raw;const float h=float(z->mHelmHealth),m=float(z->mHelmMaxHealth);s->firstArmorStage=h>(m+m)/3.f?0:h>m/3.f?1:2;}return true;
}
