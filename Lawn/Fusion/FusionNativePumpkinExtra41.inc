namespace {
bool PumpkinExtraAttribute41(const NativePlant41Key&key){
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);auto*b=key.board;
 if(key.kind==1091){
  const int row=p->mRow,start=p->mPlantCol;NativePlantData child;child.kind=22;child.owner=LawnNet::NET_SHARED_OWNER;
  for(int col=start;col<10&&col<b->GetColumnCount();++col){
   auto*made=TrySpawnNativeFusionPlant(b,col,row,child);
   if(!ResolveNativeAttributePlant41(key))return true;
   if(made){float x=0,y=0;if(GetNativeSourcePlantNodePoint(made,"",x,y))SpawnNativeSourceEffect269(b,11,x,y-float(.5*GetNativeFusionPixelsY(b)),made->mRenderOrder,true);break;}
  }
  if((p=ResolveNativeAttributePlant41(key))){auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;if(c&&TryAssignSourceAttributeCountdown41(*c,30,next))*c=next;}return true;
 }
 SourceAttributeClock41 next;if(TryAssignSourceAttributeCountdown41(d->sourceAttribute41,.5f,next))d->sourceAttribute41=next;
 if(d->sourceAttributeCount41<100)++d->sourceAttributeCount41;
 if(d->sourceAttributeCount41<100)return true;
 const int col=p->mPlantCol,row=p->mRow;std::vector<NativePlant41Key> recipients;Plant*q=nullptr;
 while(b->IteratePlants(q))if(!q->mDead&&q->mPlantCol==col&&q->mRow==row){NativePlant41Key r;if(TryBindNativePlant41(q,r))recipients.push_back(r);}
 for(auto ref:recipients){
  p=ResolveNativeAttributePlant41(key);q=ResolveNativeAttributePlant41(ref);if(!p)return true;if(!q)continue;
  const auto*recipe=FindFusionRecipe(ref.kind,11);if(!recipe||SourceIsUltiPlant41(recipe->result)||GetNativeSeedForPlant(recipe->result)==SEED_NONE)continue;
  NativePlantData child;child.kind=recipe->result;child.owner=LawnNet::NET_SHARED_OWNER;q->Die(0);
  p=ResolveNativeAttributePlant41(key);if(!p)return true;
  b->AddPlant(col,row,GetNativeSeedForPlant(child.kind),SEED_NONE,&child);
  if((p=ResolveNativeAttributePlant41(key)))GetNativePlantData(p)->sourceAttributeCount41-=100;break;
 }
 return true;
}
void UpdateNutPumpkin41(Plant*p){
 auto*d=GetNativePlantData(p);if(d->sourceNutGrowth41>=1)return;
 d->sourceNutGrowth41+=.01f*.02f;if(d->sourceNutGrowth41<1)return;d->sourceNutGrowth41=.01f;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;const int col=p->mPlantCol,row=p->mRow;
 std::vector<NativePlant41Key> recipients;Plant*q=nullptr;
 while(key.board->IteratePlants(q))if(q!=p&&!q->mDead&&std::abs(q->mPlantCol-col)<=1&&std::abs(q->mRow-row)<=1){
  uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(q,tags)||!(tags&(1u<<4))||q->mPlantHealth>=q->mPlantMaxHealth)continue;
  NativePlant41Key r;if(TryBindNativePlant41(q,r))recipients.push_back(r);
 }
 int remaining=1000;
 for(auto ref:recipients){if(!ResolveNativeAttributePlant41(key))return;if(!(q=ResolveNativeAttributePlant41(ref)))continue;
  const int needed=q->mPlantMaxHealth-q->mPlantHealth,amount=(std::min)(needed,remaining);RecoverNativeSourcePlant41(q,amount);remaining-=amount;if(remaining<=0)break;
 }
 p=ResolveNativeAttributePlant41(key);if(!p||remaining!=1000)return;d=GetNativePlantData(p);if(d->sourceAttributeCount41<=0)return;
 --d->sourceAttributeCount41;float x=0,y=0;if(GetNativeSourcePlantNodePoint(p,"",x,y))CreateNativeRemaining269DroppedCard(p,3,x,y-float(.5*GetNativeFusionPixelsY(key.board)));
}
}
