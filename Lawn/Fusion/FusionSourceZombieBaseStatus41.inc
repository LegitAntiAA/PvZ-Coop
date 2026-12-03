// No factories, callbacks, independent clocks or inferred controller transitions.
bool ApplyNativeSourceZombieChangeStatus2_41(Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);if(!z||!d||!FusionUsesSource41Zombie(d->kind)||!z->mBoard||!z->mApp||z->mApp->mBoard!=z->mBoard||z->mNetGhost||z->mApp->NetIsClient())return false;
 auto*c=GetNativeContext(z->mBoard);const auto uid=z->mBoard->mZombies.DataArrayGetID(z);
 if(!c||c->adventureTeardown||!uid||z->mBoard->mZombies.DataArrayTryToGet(uid)!=z)return false;
 if(GetNativeFusionZombieStatus(z)==1||z->mDead)return true;
 if(auto*s=EditNativeExtendedZombie313(z)){s->sourceStatus=2;return true;}
 if(auto*s=EditNativeWaterZombie313(z)){s->sourceStatus=2;return true;}
 if(auto*s=EditNativeHeavyZombie313B(z)){
  if(d->kind==203||d->kind==223)s->gold.status=2;
  else {s->status=2;if(FusionBungeeShared41Kind(d->kind))s->bungee.status=2;}
  return true;
 }
 if(auto*s=EditNativeDayZombie273(z)){s->status=2;return true;}
 if(!SourceBaseStatus41Owner(d->kind))return false;
 GetNativeSourceZombieData(z)->sourceBaseStatus41=2;return true;
}

// Direct source field assignment performed by Tanglekelp.GrabUpdate.
bool ApplyNativeSourceZombieStatus0_41(Zombie*z){
 const auto*d=GetNativeSourceZombieData(z);if(!z||!d||z->mDead||!FusionUsesSource41Zombie(d->kind)||!z->mBoard||!z->mApp||z->mApp->mBoard!=z->mBoard||z->mNetGhost||z->mApp->NetIsClient())return false;
 auto*c=GetNativeContext(z->mBoard);const auto uid=z->mBoard->mZombies.DataArrayGetID(z);if(!c||c->adventureTeardown||!uid||z->mBoard->mZombies.DataArrayTryToGet(uid)!=z)return false;
 if(auto*s=EditNativeExtendedZombie313(z)){s->sourceStatus=0;return true;}if(auto*s=EditNativeWaterZombie313(z)){s->sourceStatus=0;return true;}
 if(auto*s=EditNativeHeavyZombie313B(z)){if(d->kind==203||d->kind==223)s->gold.status=0;else{s->status=0;if(FusionBungeeShared41Kind(d->kind))s->bungee.status=0;}return true;}
 if(auto*s=EditNativeDayZombie273(z)){s->status=0;return true;}if(!SourceBaseStatus41Owner(d->kind))return false;GetNativeSourceZombieData(z)->sourceBaseStatus41=0;return true;
}
