namespace {
NativePlantData* SourceModifierAllocated41(const Attack41Key&key)
{
 if(!key.app||key.app->mBoard!=key.board||key.app->NetIsClient()||GetNativeContextLifetimeSerial41(key.board)!=key.serial)return nullptr;
 const auto*c=GetNativeContext(key.board);if(!c||c->epoch!=key.epoch||c->adventureTeardown)return nullptr;
 auto*p=key.board->mPlants.DataArrayTryToGet(key.uid);auto*d=GetNativePlantData(p);
 return p&&!p->mDead&&!p->mNetGhost&&d&&d->kind==key.kind&&d->instanceToken==key.token&&FusionUsesSource41Plant(d->kind)?d:nullptr;
}
std::shared_ptr<SourcePlantDamageDictionary41> SourceDamageDictionary41(const Attack41Key& key,bool allocated=false)
{
 auto*d=allocated?SourceModifierAllocated41(key):key.Resolve();if(!d)return {};auto*c=GetNativeContext(key.board);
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
 auto book=c->sourcePlantModifierBooks41.find(uid);if(book!=c->sourcePlantModifierBooks41.end()&&book->second.token==d->instanceToken&&book->second.netId==p->mNetId)c->sourcePlantModifierBooks41.erase(book);
 // Other members keep the actual managed Dictionary after this owner dies.
}

namespace {
bool SourceModifierAllocatedOwner41(Plant*p)
{
 if(!p||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||p->mNetGhost||p->mDead||p->mBoard->mPaused||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return false;
 const auto*d=GetNativePlantData(p);NativePlant41Key key;
 return d&&d->sourceDamage41.ready&&d->sourceTagsReady41&&TryBindNativePlant41(p,key)&&NativePlantSourceTags41Valid(*d)&&NativePlantSourceDamage41Valid(*d)&&NativePlantSourceAttack41Valid(*d)&&d->sourceAttack41.policy!=SourcePlantAttack41Policy::Unbound;
}
SourcePlantModifierBook41* SourceModifierBook41(const Attack41Key&key)
{
 auto*d=SourceModifierAllocated41(key);auto*c=d?GetNativeContext(key.board):nullptr;if(!c||c->adventureTeardown)return nullptr;
 auto*p=key.board->mPlants.DataArrayTryToGet(key.uid);if(!p)return nullptr;
 auto&book=c->sourcePlantModifierBooks41[key.uid];
 if(book.token!=key.token||book.epoch!=key.epoch||book.netId!=p->mNetId||book.kind!=key.kind||book.lifetimeSerial!=key.serial){
  book={};book.token=key.token;book.epoch=key.epoch;book.netId=p->mNetId;book.kind=key.kind;book.lifetimeSerial=key.serial;
  // selfSpeedPresent/selfSpeed already ARE the native canonical keySelf4,
  // including its zero-valued membership; never infer a key from speedAdder.
  if(d->sourceAttack41.selfSpeedPresent)book.speed.push_back({4,d->sourceAttack41.selfSpeed});
 }return &book;
}
auto SourceModifierEntry41(std::vector<SourceAttackContribution41>&entries,uint8_t key)
{return std::find_if(entries.begin(),entries.end(),[&](const auto&e){return e.key==key;});}
int SourceModifierTruncate41(float value)
{return !std::isfinite(value)||double(value)<-2147483648.||double(value)>=2147483648.?(std::numeric_limits<int>::min)():int(value);}
}
bool CaptureNativeSourcePlantModifierDictionaries41(Plant*p,SourcePlantModifierSnapshot41&out)
{
 if(!SourceModifierAllocatedOwner41(p))return false;Attack41Key key(p);auto*d=SourceModifierAllocated41(key);if(!d)return false;
 SourcePlantModifierSnapshot41 result;const auto shared=SourceDamageDictionary41(key,true);
 const auto&entries=shared?shared->entries:d->sourceAttack41.damageEntries;const unsigned count=shared?shared->count:d->sourceAttack41.damageCount;
 if(count>entries.size())return false;result.damage.assign(entries.begin(),entries.begin()+count);
 auto*book=SourceModifierBook41(key);if(!book)return false;result.speed=book->speed;result.health=book->health;
 out=std::move(result);return true; // Three real snapshots, before the caller's Die3.
}
bool ModifyNativeSourcePlantSpeed41(Plant*p,uint8_t index,float value)
{
 if(index>7||!std::isfinite(value)||!SourceModifierAllocatedOwner41(p))return false;Attack41Key key(p);auto*book=SourceModifierBook41(key);auto*d=SourceModifierAllocated41(key);
 if(!book||!d)return false;auto next=d->sourceAttack41;auto at=SourceModifierEntry41(book->speed,index);
 const float previous=at==book->speed.end()?0.f:at->value,delta=value-previous;
 next.attributeSpeed=delta+next.attributeSpeed;next.speedAdder=delta+next.speedAdder;
 auto candidate=*d;candidate.sourceAttack41=next;if(!NativePlantSourceAttack41Valid(candidate))return false;
 if(at==book->speed.end())book->speed.push_back({index,value});else at->value=value;
 d->sourceAttack41=std::move(next);return true; // Exact ModifySpeed4CFB30, both f32 additions in source order.
}
bool ModifyNativeSourcePlantHealth41(Plant*p,uint8_t index,float value,bool add)
{
 if(index>19||!std::isfinite(value)||!SourceModifierAllocatedOwner41(p))return false;Attack41Key key(p);auto*book=SourceModifierBook41(key);
 auto*d=SourceModifierAllocated41(key);const auto*def=d?FusionFindPlant(d->kind):nullptr;if(!book||!def||!def->hasStats||p->mPlantMaxHealth<=0)return false;
 auto entries=book->health;auto at=SourceModifierEntry41(entries,index);
 if(at==entries.end()){entries.push_back({index,value});at=entries.end()-1;}else at->value=add?at->value+value:value;
 if(!std::isfinite(at->value))return false;
 float sum=1.f;int extra=0;for(const auto&e:entries){if(e.key==2)extra=std::bit_cast<int32_t>(uint32_t(extra)+uint32_t(SourceModifierTruncate41(e.value)));else sum=sum+e.value;}
 const int maximum=(std::max)(1,std::bit_cast<int32_t>(uint32_t(SourceModifierTruncate41(sum*float(def->maxHealth)))+uint32_t(extra)));
 const int health=(std::max)(1,SourceModifierTruncate41(float(maximum)*(float(p->mPlantHealth)/float(p->mPlantMaxHealth))));
 book->health=std::move(entries);p->mPlantMaxHealth=maximum;p->mPlantHealth=health;return true;
 // Targets26/32/1496/1499 inherit this actual virtual Plant.ModifyHealth body.
 // It does not publish HealthChanged or convert HP into a dictionary entry.
}
bool ReplayNativeSourcePlantModifierDictionaries41(Plant*p,const SourcePlantModifierSnapshot41&copy)
{
 if(!SourceModifierAllocatedOwner41(p)||copy.damage.size()>66||copy.speed.size()>8||copy.health.size()>20)return false;Attack41Key key(p);
 for(const auto&e:copy.damage){auto*d=SourceModifierAllocated41(key);p=d?key.board->mPlants.DataArrayTryToGet(key.uid):nullptr;if(!p||!ModifyNativeSourcePlantDamage41(p,e.key,e.value,false,{}))return false;}
 for(const auto&e:copy.speed){auto*d=SourceModifierAllocated41(key);p=d?key.board->mPlants.DataArrayTryToGet(key.uid):nullptr;if(!p||!ModifyNativeSourcePlantSpeed41(p,e.key,e.value))return false;}
 for(const auto&e:copy.health){auto*d=SourceModifierAllocated41(key);p=d?key.board->mPlants.DataArrayTryToGet(key.uid):nullptr;if(!p||!ModifyNativeSourcePlantHealth41(p,e.key,e.value,false))return false;}
 return SourceModifierAllocated41(key)!=nullptr;
}
