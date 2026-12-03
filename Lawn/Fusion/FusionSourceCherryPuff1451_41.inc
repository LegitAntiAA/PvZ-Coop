// CherryPuff5C21E0/5D08B0: exact DoomPuff virtual override; no own clock.
struct CherryPuff1451Call41 {
 NativePlant41Key key;bool set=false;
 bool Same()const {auto*c=key.app&&key.app->mBoard==key.board?GetNativeContext(key.board):nullptr;return c&&!c->adventureTeardown&&c->epoch==key.epoch&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial;}
 Plant* Allocated()const {if(!Same())return nullptr;auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(p);return d&&d->instanceToken==key.instanceToken&&d->kind==key.kind?p:nullptr;}
};
bool CherryPuff1451Ready41(Zombie*z,void* context) {
 auto&call=*static_cast<CherryPuff1451Call41*>(context);auto*p=call.Allocated();const auto*d=GetNativePlantData(p);const auto*zd=GetNativeSourceZombieData(z);
 return p&&d&&zd&&(zd->sourceTimeBomb41.present||CanSetNativeSourceTimeBomb41(z,d->sourceAttack41.damage,1451));
}
void CherryPuff1451Before41(Zombie*z,void* context) {
 auto&call=*static_cast<CherryPuff1451Call41*>(context);auto*p=call.Allocated();const auto*d=GetNativePlantData(p);const auto*zd=GetNativeSourceZombieData(z);
 if(!d||!zd||call.set||zd->sourceTimeBomb41.present)return;
 // Shared BombCherry invokes this BEFORE Charge and damage. Source b__0
 // commits set only after actual SetBomb, so exactly one unbound target wins.
 if(SetNativeSourceTimeBomb41(z,d->sourceAttack41.damage,1451))call.set=true;
}
bool CherryPuff1451Explode41(Plant*p) {
 auto*d=GetNativePlantData(p);NativePlant41Key key;
 if(!d||d->kind!=1451||!FusionUsesSource41Plant(1451)||!TryBindNativePlant41(p,key))return false;
 if(d->deathEventFlags&1)return true;
 if(key.app->NetIsClient()||!NativeSourceDamage41WorldSupported(key.board)||d->sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly)return true;
 float x=0,y=0;if(!RootPoint(p,x,y))return true;y-=.7f*float(GetNativeFusionPixelsY(key.board));
 CherryPuff1451Call41 call{key};NativeSourceBlastAfter41 after{CherryPuff1451Ready41,nullptr,&call,false,CherryPuff1451Before41};
 const int raw=d->sourceAttack41.damage,row=p->mRow;
 if(!LawnNet::NetSourceSound284Ready(key.app,40)||!CanApplyNativeSourceCherry269ExplosionAt(key.board,x,y,row,2,1451,raw,false,&after))return true;
 d->deathEventFlags|=1; // Actual exploded+270 is set before all callbacks.
 LawnNet::NetPlaySourceSound284(key.app,40,.5f,1.f);if(!call.Same())return true;key.board->ShakeBoard(3,-4);
 if(call.Same())(void)ApplyNativeSourceCherry269ExplosionAt(key.board,x,y,row,2,1451,raw,false,&after);
 return true;
}
