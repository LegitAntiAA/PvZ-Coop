namespace {
int64_t Dummy54Add41(int64_t a,int64_t b){return std::bit_cast<int64_t>(uint64_t(a)+uint64_t(b));}
bool UpdateTrainingDummy54(Zombie*z)
{
 auto*c=GetNativeContext(z->mBoard);auto*d=GetNativeSourceZombieData(z);if(!c||!d)return false;auto&s=c->nextZombies343.at(d->instanceToken);
 s.dummyLastTake54+=.01f;s.dummyUpdate54+=.01f;
 if(s.dummyUpdate54>=1.f){
  if(s.dummyLastTake54>10.f)d->sourceTrainingDummy54.totalDamage=0;
  s.dummyCurrentDps54=float(s.dummySecond54);s.dummyQueue54.push_back(s.dummyCurrentDps54);
  if(s.dummyQueue54.size()>10)s.dummyQueue54.erase(s.dummyQueue54.begin());
  float sum=0;for(float sample:s.dummyQueue54){const volatile float next=sum+sample;sum=next;}
  d->sourceTrainingDummy54.average10SecDps=sum/float(s.dummyQueue54.size());s.dummySecond54=0;s.dummyUpdate54=0;
 }
 return true;
}
}
bool CanApplyNativeTrainingDummy54Damage(Zombie*z,int type,int raw,int report,bool fix)
{
 (void)type; // Shared typed entry already admits the concrete DamageType domain.
 if(!Host(z)||Kind(z)!=54||!FusionUsesSource41Zombie(54))return false;int64_t preview=0;
 return ResolveNativeSourceBaseDamageLong41(z,raw,fix,preview,report,false);
}
bool ApplyNativeTrainingDummy54Damage(Zombie*z,int type,int raw,int report,bool fix)
{
 if(!CanApplyNativeTrainingDummy54Damage(z,type,raw,report,fix))return false;SmallDirect41Lifetime owner(z);int64_t result=0;
 if(!ResolveNativeSourceBaseDamageLong41(z,raw,fix,result,report,true))return false;z=owner.Get();if(!z)return true;
 if(type==14)result=5000;auto*d=GetNativeSourceZombieData(z);auto&s=GetNativeContext(owner.b)->nextZombies343.at(owner.uid);
 z->mJustGotShotCounter=20;auto&view=d->sourceTrainingDummy54;view.lastDamage=result;view.totalDamage=Dummy54Add41(view.totalDamage,result);
 s.dummySecond54=Dummy54Add41(s.dummySecond54,result);s.dummyTakeTimes54=std::bit_cast<int32_t>(uint32_t(s.dummyTakeTimes54)+1U);s.dummyLastTake54=0;
 return true; // Actual whole TakeDamage override: no HP debit, armor/event/FireFly or Base OnTakeDamage.
}
