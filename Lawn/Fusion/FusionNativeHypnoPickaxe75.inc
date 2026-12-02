namespace {
bool UpdateHypnoPickaxe75(Zombie*z,NativeExtendedZombie313State&s,const NativeExtendedZombie313Hooks&h)
{
 if(s.sourceStatus==1)return true;NativeExtendedZombie313Input input;if(!h.input(z,input))return false;
 if(s.attributeCountdown>0&&input.sourceSpeed!=0){s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.01f);if(s.attributeCountdown==0&&!input.beforeDying&&!z->mMindControlled)return RetireAndEmitNativeHypnoFireRow41(z);}
 if(s.sourceStatus==0)return s.uniqueType==3?UpdateNativeHypnoPickaxe75Progress41(z):true;
 if(s.sourceStatus!=12||z->mBoard->mMainCounter%2)return true;
 auto&next=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];
 if(int((input.sourceAxisX+5.6f)/1.35f)<=next.pickaxeRiseColumn41){if(!PickaxeUnderground41Rise(z,h))return false;GetNativeSourceZombieData(z)->sourceStatusLevel=1;s.rootFlip=true;if(!SetNativeSourceAxis313(z,input.sourceAxisX,input.sourceAxisY))return false;s.attributeCountdown=h.randomFloat(z->mBoard,13.22f,22.68f);return true;}
 if(s.uniqueType!=3)return PickaxeUnderground41Rise(z,h);
 std::vector<NativeExtendedZombie313Ref>hits;if(!h.bodyContacts(z,hits))return false;
 for(const auto&hit:hits){if(hit.zombie)continue;auto*p=z->mBoard->mPlants.DataArrayTryToGet(hit.localUID);const auto*d=GetNativePlantData(p);if(!p||p->mDead||!d||p->mRow!=z->mRow)continue;const auto k=d->kind;
  if(k==925||k==935||k==1099)return PickaxeUnderground41Rise(z,h);
  if(k==911||k==922){std::vector<Plant*>connected;if(!QueryNativeSourceMagnetRecipients41(p,connected))return false;for(auto*q:connected)if(const auto*qd=GetNativePlantData(q);qd&&(qd->kind==935||qd->kind==1099))return PickaxeUnderground41Rise(z,h);}}
 return true;
}
bool HypnoPickaxe75Event(Zombie*z,FusionSourceGraph313Event event,const NativeExtendedZombie313Hooks&h)
{
 if(event==FusionSourceGraph313Event::FallComplete){auto*s=EditNativeExtendedZombie313(z);if(!s)return false;s->sourceStatus=0;return true;}
 if(event==FusionSourceGraph313Event::Land)return true; // Pickaxe_b.RiseEvent is RET.
 if(event==FusionSourceGraph313Event::Bite){const auto*s=GetNativeExtendedZombie313(z);return s&&(s->uniqueType==3?NativeSourcePickaxeBite41(z):h.baseBite(z));}
 if(event==FusionSourceGraph313Event::Destroy){h.retire(z,2);return true;}return false;
}
}
bool DisarmNativeSourceHypnoPickaxe75(Zombie*z)
{auto*s=EditNativeExtendedZombie313(z);if(!Host(z)||Kind(z)!=75||!s||!s->initialized||s->failed)return false;s->uniqueType=0;return true;}
