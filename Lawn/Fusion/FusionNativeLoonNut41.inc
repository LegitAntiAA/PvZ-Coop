namespace {
bool LoonNutBlocked41(Plant*p,bool&blocked)
{
 uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags))return false;blocked=false;
 if(tags&Source41Generated::Tag41_pumpkinPlant)return true;
 Plant*q=nullptr;while(p->mBoard->IteratePlants(q))if(!q->mDead&&q->mIsOnBoard&&q->mRow==p->mRow&&q->mPlantCol==p->mPlantCol){if(!TryGetNativeSourcePlantTags41(q,tags))return false;if(tags&Source41Generated::Tag41_pumpkinPlant){blocked=true;break;}}return true;
}
bool UpdateLoonNut41(Zombie*z,NativeExtendedZombie313State&s,const NativeExtendedZombie313Hooks&h)
{
 if(s.sourceStatus==1)return true;NativeExtendedZombie313Input input;if(!h.input(z,input))return false;
 // Source312 is attributeCountDown, not an invented attack timer. Zombie.Update
 // subtracts real dt only while theSpeed is nonzero; the default event is empty.
 if(input.sourceSpeed!=0&&s.attributeCountdown>0)s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.01f);
 if(input.slope){if(input.sourceAxisX>=1.5f)s.uniqueSpeed=1;else if(z->mMindControlled)s.uniqueSpeed=.5f;else s.uniqueSpeed+=.01f;}
 // The inherited MoveYUpdate accumulates (LandY-axisY)*dt, independently of
 // the X root curve. Native row+altitude preserve this same world displacement.
 if(input.sourceSpeed!=0){const float target=input.landY+(input.slope?.3f:0.f);if(!SetNativeSourceAxis313(z,input.sourceAxisX,input.sourceAxisY+(target-input.sourceAxisY)*.01f))return false;}
 if(z->mMindControlled||s.attributeCountdown>0)return true;
 std::vector<NativeExtendedZombie313Ref>hits;if(!h.bodyContacts(z,hits))return false;auto*b=z->mBoard;auto*app=z->mApp;
 const auto owner=b->mZombies.DataArrayGetID(z);const auto token=GetNativeSourceZombieData(z)->instanceToken;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 for(const auto&hit:hits){if(hit.zombie)continue;auto*p=b->mPlants.DataArrayTryToGet(hit.localUID);const auto*pd=GetNativePlantData(p);if(!p||p->mDead||!p->mIsOnBoard||!pd||p->mRow!=z->mRow||!NativeSourcePlantColliderEnabled(p))continue;
  uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags))return false;if(tags&Source41Generated::Tag41_caltropPlant)continue;bool blocked=false;if(!LoonNutBlocked41(p,blocked))return false;if(blocked)continue;
  const auto victimId=p->mNetId;const auto victimToken=pd->instanceToken;const int raw=GetNativeSourceZombieBiteDamage(z,Kind(z)==89?100:200);
  // Source virtual31 changes logical row/sorting first; it does not use the
  // ChangeRowAndMove coroutine. The original target remains the damage victim.
  if(!MoveNativeSourceAdjacentRow41(z,true))return false;
  p=b->mPlants.DataArrayTryToGet(hit.localUID);pd=GetNativePlantData(p);if(p&&!p->mDead&&p->mNetId==victimId&&pd&&pd->instanceToken==victimToken)ApplyNativeSourcePlantDamage(p,raw,0);
  if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
  p=b->mPlants.DataArrayTryToGet(hit.localUID);pd=GetNativePlantData(p);if(p&&!p->mDead&&p->mNetId==victimId&&pd&&pd->instanceToken==victimToken)h.flash(p);
  z=b->mZombies.DataArrayTryToGet(owner);const auto*zd=GetNativeSourceZombieData(z);if(!z||z->mDead||!zd||zd->instanceToken!=token)return true;auto*current=EditNativeExtendedZombie313(z);if(!current)return false;current->attributeCountdown=1;h.sound(z,uint16_t(h.randomInt(b,54,56)),.5f);return true;
 }
 return true;
}
}
