namespace {
void BlackJackboxCurse41(Plant*p){SetNativeSourcePlantCurse41(p,10.f,false);}
bool BlackJackbox253Explosion41(Zombie*z,NativeJackbox300Explosion&e)
{
 float x=0,y=0;const auto*d=GetNativeSourceZombieData(z);if(!d||d->sourceLevel41>INT_MAX/1800||!NativeSourcePoint313(z,"axis",x,y)||!Explosion(z,z->mRow,x,y+.7f,e))return false;
 e.capturedZombieDamage41=d->sourceLevel41*1800;e.plantAfter41=BlackJackboxCurse41;return true;
}
bool UpdateBlackJackbox253(Zombie*z,NativeExtendedZombie313State&s,const NativeExtendedZombie313Hooks&h)
{
 const auto*d=GetNativeSourceZombieData(z);if(s.sourceStatus==1||d->beforeDying||s.attributeCountdown<=0)return true;
 NativeExtendedZombie313Input input;if(!h.input(z,input))return false;if(input.sourceSpeed==0)return true;
 s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.05f);if(s.attributeCountdown>0)return true;
 const int branch=h.randomInt(z->mBoard,0,3);if(branch<0||branch>2)return false;
 if(branch==0){s.sourceStatus=11;h.sound(z,uint16_t(h.randomInt(z->mBoard,90,92)),.5f);h.graph.stateFor(z)->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Pop);}
 else h.graph.stateFor(z)->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Throw);
 return true;
}
bool BlackJackbox253Event(Zombie*z,FusionSourceGraph313Event event,const NativeExtendedZombie313Hooks&h)
{
 if(event==FusionSourceGraph313Event::Throw){float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Zombie_jackbox_box",x,y))return false;return CreateNativeSourceBlackJackbox233(z,x,y)!=nullptr;}
 if(event==FusionSourceGraph313Event::Pop){auto*b=z->mBoard;auto*app=z->mApp;NativeJackbox300Explosion e;if(!BlackJackbox253Explosion41(z,e)||!CanEmitNativeSourceZombieExplosion343(b,e,nullptr,16)||!CanRetireNativeSourceZombie313(z,2))return false;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;if(!RetireNativeSourceZombie313(z,2))return false;
  if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;return EmitNativeSourceZombieExplosion343(b,e,16);}
 if(event==FusionSourceGraph313Event::Bite)return h.baseBite(z);
 if(event==FusionSourceGraph313Event::Destroy){h.retire(z,2);return true;}return false;
}
}
