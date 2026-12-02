namespace {
std::shared_ptr<SourcePlantDamageDictionary41> SourceDamageDictionary41(const Attack41Key& key)
{
 auto*d=key.Resolve();if(!d)return {};auto*c=GetNativeContext(key.board);
 auto at=c->sourcePlantDamageAliases41.find(key.uid);if(at==c->sourcePlantDamageAliases41.end())return {};
 const auto& a=at->second;auto*p=key.board->mPlants.DataArrayTryToGet(key.uid);
 if(!p||a.token!=key.token||a.kind!=key.kind||a.netId!=p->mNetId||!a.dictionary||
    a.dictionary->epoch!=key.epoch||a.dictionary->lifetimeSerial!=key.serial){c->sourcePlantDamageAliases41.erase(at);return {};}
 return a.dictionary;
}
bool PrepareSourceDictionaryWrite41(const Attack41Key& key,SourcePlantAttack41State& next)
{
 const auto shared=SourceDamageDictionary41(key);
 return !shared||TryUseSourcePlantDamageDictionary41(next,shared->entries,shared->count);
}
bool CommitSourceModifier41(const Attack41Key& key,SourcePlantAttack41State&& next,bool dictionaryWrite=false)
{
 auto*d=key.Resolve();if(!d)return false;const auto shared=SourceDamageDictionary41(key);
 if(shared&&!dictionaryWrite){
  // Merely ticking clocks must not refresh another owner's cached calculation.
  next.damageEntries=d->sourceAttack41.damageEntries;next.damageCount=d->sourceAttack41.damageCount;next.damage=d->sourceAttack41.damage;
 }
 auto candidate=*d;candidate.sourceAttack41=std::move(next);if(!NativePlantSourceAttack41Valid(candidate))return false;
 if(shared&&dictionaryWrite){shared->entries=candidate.sourceAttack41.damageEntries;shared->count=candidate.sourceAttack41.damageCount;}
 d->sourceAttack41=std::move(candidate.sourceAttack41);return true;
}
}
bool ShareNativeSourcePlantDamageDictionary41(Plant* parent,Plant* child)
{
 // A real UniTask may assign the Dictionary while its live parent is held by
 // Glove. Only actual Destroy cancels it; assignment is not a plant-list query.
 if(!parent||!parent->mApp||!parent->mBoard||parent==child||parent->mApp->mBoard!=parent->mBoard||parent->mDead||parent->mNetGhost||
    parent->mApp->NetIsClient()||parent->mBoard->mPaused||!NativeSourcePlantDamage41WorldSupported(parent->mBoard)||!Attack41Current(child,true)||
    parent->mBoard!=child->mBoard||!parent->mNetId||!child->mNetId)return false;
 const auto*pd=GetNativePlantData(parent);const auto*cd=GetNativePlantData(child);
 if(!pd||!FusionUsesSource41Plant(pd->kind)||!pd->sourceDamage41.ready||!pd->sourceTagsReady41||!NativePlantSourceTags41Valid(*pd)||
    !NativePlantSourceDamage41Valid(*pd)||!NativePlantSourceAttack41Valid(*pd)||!NativePlantSourceAttack41Valid(*cd)||!pd->sourceAttack41.baseDamage||!cd->sourceAttack41.baseDamage)return false;
 Attack41Key pk(parent),ck(child);auto*c=GetNativeContext(pk.board);
 if(!c||c->adventureTeardown||!pk.uid||pk.board->mPlants.DataArrayTryToGet(pk.uid)!=parent||!pk.serial)return false;
 std::shared_ptr<SourcePlantDamageDictionary41> shared;
 auto at=c->sourcePlantDamageAliases41.find(pk.uid);
 if(at!=c->sourcePlantDamageAliases41.end()){
  const auto&a=at->second;
  if(a.token==pk.token&&a.kind==pk.kind&&a.netId==parent->mNetId&&a.dictionary&&a.dictionary->epoch==pk.epoch&&a.dictionary->lifetimeSerial==pk.serial)shared=a.dictionary;
  else c->sourcePlantDamageAliases41.erase(at);
 }
 if(!shared){
  shared=std::make_shared<SourcePlantDamageDictionary41>();shared->entries=pd->sourceAttack41.damageEntries;shared->count=pd->sourceAttack41.damageCount;
  shared->epoch=pk.epoch;shared->lifetimeSerial=pk.serial;
 }
 c->sourcePlantDamageAliases41[pk.uid]={pk.token,parent->mNetId,pk.kind,shared};
 c->sourcePlantDamageAliases41[ck.uid]={ck.token,child->mNetId,ck.kind,shared};
 return true; // Assignment itself does not call ModifyDamage on either owner.
}
void RemoveNativeSourcePlantDamageDictionary41(Plant* p)
{
 if(!p||!p->mBoard||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient())return;
 auto*c=GetNativeContext(p->mBoard);const auto*d=GetNativePlantData(p);if(!c||!d)return;
 const auto uid=p->mBoard->mPlants.DataArrayGetID(p);auto i=c->sourcePlantDamageAliases41.find(uid);
 if(i!=c->sourcePlantDamageAliases41.end()&&i->second.token==d->instanceToken&&i->second.netId==p->mNetId)c->sourcePlantDamageAliases41.erase(i);
 // Other members keep the actual managed Dictionary after this owner dies.
}
