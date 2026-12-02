// Included in LawnFusion by NativeZombies; uses the existing actor DTO and
// Board context lifetime. Observing animation cannot mutate locomotion.
Zombie* NativeAnimatorRoot41Update::Resolve()const
{
 if(!app||app->mBoard!=board||!board||GetNativeContextLifetimeSerial41(board)!=lifetime)return nullptr;
 const auto*c=GetNativeContext(board);if(!c||c->epoch!=epoch||c->adventureTeardown||app->NetIsClient())return nullptr;
 auto*z=board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
 return z&&z->mApp==app&&z->mBoard==board&&!z->mNetGhost&&d&&d->kind==kind&&d->instanceToken==token&&
  FusionUsesSource41Zombie(kind)?z:nullptr;
}
NativeAnimatorRoot41Update::NativeAnimatorRoot41Update(Zombie*z,bool bodyUpdate)
{
 if(!bodyUpdate||!z||!z->mApp||z->mApp->mBoard!=z->mBoard||z->mApp->NetIsClient()||z->mNetGhost||!IsNativeFusionBoard(z->mBoard))return;
 const auto*d=GetNativeSourceZombieData(z);const auto*c=GetNativeContext(z->mBoard);
 if(!d||!c||!FusionUsesSource41Zombie(d->kind))return;
 if(d->animatorRoot41.nativeTick==z->mBoard->mMainCounter)return; // No second body evaluation in this native update.
 app=z->mApp;board=z->mBoard;lifetime=GetNativeContextLifetimeSerial41(board);epoch=c->epoch;nativeTick=board->mMainCounter;
 uid=board->mZombies.DataArrayGetID(z);token=d->instanceToken;kind=d->kind;
 good=lifetime&&uid&&token&&Resolve()==z;
}
NativeAnimatorRoot41Update::~NativeAnimatorRoot41Update()
{
 // A failed/interrupted evaluation does not expose a partial sum as a whole
 // Animator.deltaPosition. An inactive Animator never creates this scope.
 if(!finished)if(auto*z=Resolve())GetNativeSourceZombieData(z)->animatorRoot41.ready=false;
}
bool NativeAnimatorRoot41Update::AddNativePixelsX(double value)
{return AddSourceWorldX(value/(72.0/1.35));}
bool NativeAnimatorRoot41Update::AddSourceWorldX(double value)
{
 if(!good||!std::isfinite(value)||!std::isfinite(sum+value)){good=false;return false;}
 sum+=value;return true;
}
bool NativeAnimatorRoot41Update::Finish()
{
 if(finished)return false;finished=true;auto*z=Resolve();if(!z)return false;
 const float value=float(sum);auto& mirror=GetNativeSourceZombieData(z)->animatorRoot41;
 if(!good||!std::isfinite(value)){mirror.ready=false;return false;}
 mirror={value,epoch,lifetime,true,nativeTick};return true;
}
bool NativeAnimatorRoot41TrackMatches(const Zombie*z,const char* track)
{
 if(!z||!z->mApp||!track)return false;
 auto* body=z->mApp->ReanimationTryToGet(z->mBodyReanimID);
 if(!body||!body->TrackExists(track))return false;
 int first=0,count=0;body->GetFramesForLayer(track,first,count);
 return count>0&&first==body->mFrameStart&&count==body->mFrameCount;
}
void PublishNativeAnimatorRootPixels41(Zombie*z,double pixels,bool known)
{
 NativeAnimatorRoot41Update update(z);
 if(known)(void)update.AddNativePixelsX(pixels);
 else if(!ProvesZeroNativeSourceAnimatorRoot41(z))update.Invalidate();
 (void)update.Finish();
}
bool QueryNativeSourceAnimatorRootX41(const Zombie*z,float&out)
{
 if(!z||!z->mApp||z->mApp->mBoard!=z->mBoard||z->mApp->NetIsClient()||z->mNetGhost||!IsNativeFusionBoard(z->mBoard))return false;
 auto*b=z->mBoard;const auto*c=GetNativeContext(b);const auto*d=GetNativeSourceZombieData(z);
 const auto uid=b->mZombies.DataArrayGetID(const_cast<Zombie*>(z));
 if(!c||c->adventureTeardown||!d||!FusionUsesSource41Zombie(d->kind)||!uid||b->mZombies.DataArrayTryToGet(uid)!=z||d->instanceToken!=uid)return false;
 const auto&m=d->animatorRoot41;
 if(m.ready&&m.epoch==c->epoch&&m.lifetimeSerial&&m.lifetimeSerial==GetNativeContextLifetimeSerial41(b)&&std::isfinite(m.sourceDeltaX)){
  out=m.sourceDeltaX;return true;
 }
 // Missing history may prove zero from the actual loaded active pose. This
 // performs no authored-curve evaluation, no body-clock update and no caching.
 if(!ProvesZeroNativeSourceAnimatorRoot41(z))return false;
 out=0;return true;
}
