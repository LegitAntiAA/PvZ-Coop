namespace SuperMachineNut1151Native41 {
Zombie* Linked(Plant*p){const auto ref=GetNativePlantData(p)->sourceMachineNutLinked1151_41;Zombie*z=nullptr;while(p->mBoard->mZombies.IterateNext(z)){const auto*d=GetNativeSourceZombieData(z);if(!z->mDead&&z->mNetId==ref.id&&d&&d->instanceToken==ref.token)return z;}return nullptr;}
bool Host(Plant*p){return IsNativeSourceSuperMachineNut1151_41(p)&&p->mApp&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
}
bool IsNativeSourceSuperMachineNut1151_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==1151&&FusionUsesSource41Plant(1151);}
int NativeSourceSuperMachineNut1151HealthLimit41(const Plant*){
 // LimHealth584A50 reads Board.theCurrentSurvivalRound(+144), not the
 // adventure level/wave. Ordinary native0/8/10 binds that source field to0.
 // Future Survival/Eve entry needs its own real round/mode binding.
 constexpr int survivalRound=0;return (std::max)(1,(std::min)(survivalRound,21))*640000;
}
bool UseNativeSourceSuperMachineNutItem1151_41(Plant*p,Coin*item){
 if(!SuperMachineNut1151Native41::Host(p)||p->mDead)return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 // UseItem584E60 ignores BucketType. Slot28(+2F8) is GetShield, not Grow.
 const int shield=PlantDamageSourceInt32(float(p->mPlantMaxHealth)*.6f);if(!AddNativeSourcePlantShield41(p,float(shield)))return false;
 if((p=ResolveNativeAttributePlant41(key)))(void)RecoverNativeSourcePlant41(p,PlantDamageSourceInt32(float(p->mPlantMaxHealth)*.6f));
 // The actual method destroys the Bucket gameObject after the virtual calls.
 return !item||ConsumeNativeEquipment(item);
}
bool FeedNativeSourceSuperMachineNut1151_41(Plant*p){
 if(!SuperMachineNut1151Native41::Host(p)||p->mDead||p->mBoard->mPaused)return false;NativePlant41Key key;float x=0,y=0;
 if(!TryBindNativePlant41(p,key)||!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 NativeSourceZombieSpawnRequest req;req.kind=p->mBoard->IsPoolSquare(p->mPlantCol,p->mRow)?200:211;req.row=p->mRow;req.fromWave=-1;req.positioned=true;req.friendly=true;req.withEffect=true;req.shadowX=x+float(kFusionBasePixelsX);
 if(!CanSpawnNativeSourceZombie(key.board,req))return false;
 if(auto*old=SuperMachineNut1151Native41::Linked(p)){if(!RetireNativeSourceZombie313(old,0))return false;if(!(p=ResolveNativeAttributePlant41(key)))return true;}
 GetNativePlantData(p)->sourceMachineNutLinked1151_41={};auto*z=SpawnNativeSourceZombie(key.board,req);if(!(p=ResolveNativeAttributePlant41(key)))return true;if(!z)return false;
 auto*zd=GetNativeSourceZombieData(z);if(!zd)return false;GetNativePlantData(p)->sourceMachineNutLinked1151_41={z->mNetId,zd->instanceToken};
 const int health=p->mPlantHealth/100;zd->health=float(health);z->mBodyMaxHealth=health;z->mBodyHealth=health;zd->sourceArmor41+=900.f;
 // Summon sets current/max to CURRENT plantHP/100 before Mouse's separate
 // Recover(maxHP). Particle11 is presentation only; never another effect ID.
 if(EnsureNativeSourceEffect269(key.board,11)){float zx=0,zy=0;if(GetNativeSourceZombie269NodePoint(z,"",zx,zy))(void)SpawnNativeSourceEffect269(key.board,11,zx,zy-.5f*float(GetNativeFusionPixelsY(key.board)),p->mRenderOrder,true);}
 if((p=ResolveNativeAttributePlant41(key)))(void)RecoverNativeSourcePlant41(p,p->mPlantMaxHealth);return true;
}
void NativeSourceSuperMachineNut1151DeathMust41(Plant*p){
 if(!SuperMachineNut1151Native41::Host(p))return;if(auto*z=SuperMachineNut1151Native41::Linked(p))(void)RetireNativeSourceZombie313(z,0);
}
bool RecoverNativeSourceSuperMachineBucketDeath1151_41(Board*b){
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourcePlantDamage41WorldSupported(b))return false;
 std::vector<NativePlant41Key> order,recipients;if(!CaptureNativeSourcePlantListOrder41(b,order,false))return false;
 for(const auto&key:order)if(key.kind==1151)recipients.push_back(key);if(recipients.empty())return false;
 // Bucket.Die4B... calls Recover first and GetShield second. Both amounts
 // read the recipient's current maxHP and divide in float by the full list.
 for(const auto&key:recipients){auto*p=ResolveNativeAttributePlant41(key);if(!p)continue;
  (void)RecoverNativeSourcePlant41(p,float(p->mPlantMaxHealth)*.6f/float(recipients.size()));
  if((p=ResolveNativeAttributePlant41(key)))(void)AddNativeSourcePlantShield41(p,float(p->mPlantMaxHealth)*.6f/float(recipients.size()));
 }
 return true;
}
bool TryRedirectNativeSourceSuperMachine1151Damage41(Plant*p,int raw){
 if(!p||p->mDead||raw<=0||!p->mBoard||!NativeSourcePlantInsteadAllowed41(p))return false;
 const auto*self=GetNativePlantData(p);if(!self||!FusionUsesSource41Plant(self->kind)||self->kind==1151)return false;
 const auto*profile=FindSourceSetPlantProfile41(self->kind);if(!profile||(profile->categories&(1u<<6)))return false;
 std::vector<NativePlant41Key> order;if(!CaptureNativeSource3x3PlantOrder41(p->mBoard,p->mPlantCol,p->mRow,order))return false;
 for(const auto&key:order)if(key.kind==1151)if(auto*q=ResolveNativeAttributePlant41(key)){ApplyNativeSourcePlantDamage(q,raw,0);if((q=ResolveNativeAttributePlant41(key)))q->mEatenFlashCountdown=20;return true;}
 return false;
}
