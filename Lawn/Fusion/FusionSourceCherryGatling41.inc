namespace {
bool SourceCherryGatling41Victim(SourcePuffShooter41Call&call,Zombie*z,int type)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||z->mDead)return false;
 const uint32_t uid=call.b->mZombies.DataArrayGetID(z),token=d->instanceToken;const uint16_t id=z->mNetId;
 if(!d->sourceTimeBomb41.present)return SetNativeSourceTimeBomb41(z,call.raw,call.report);
 auto*p=call.P();if(!p||!CanApplyNativeSourceProjectileDamage41(p,z,type,call.raw,call.report,false))return false;
 if(!ChargeNativeSourceTimeBomb41(z,call.raw)||!call.Same())return false;
 z=call.b->mZombies.DataArrayTryToGet(uid);d=GetNativeSourceZombieData(z);p=call.P();
 return z&&!z->mDead&&z->mNetId==id&&d&&d->instanceToken==token&&p&&
  ApplyNativeSourceProjectileDamage41(p,z,type,call.raw,call.report,false);
}
bool SourceCherryGatling41Impact(Projectile*p,Zombie*z)
{
 const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||d->sourceFromType41!=1331||(d->kind!=178&&d->kind!=179))return false;
 if(!Host(p)||p->mDead)return true;SourcePuffShooter41Call call(p,z);
 if(call.kind==179&&z)
 {
  const int row=z->mRow;
  (void)SpawnNativeSourceEffect269(call.b,127,call.x,call.y,call.order,true);
  if(!call.Same())return true;std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(call.b,order))return true;
  for(auto uid:order){if(!(p=call.P()))return true;auto*q=call.b->mZombies.DataArrayTryToGet(uid);const auto*s=GetNativeSourceZombieData(q);
   if(!q||q->mDead||!s||q->mMindControlled||std::abs(q->mRow-row)>1||!GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(q)))continue;
   std::array<MiasmaPoint41,8> poly{};uint8_t count=0;bool on=false,touch=false;
   if(!QueryNativeMiasmaRootCollider41(q,poly,count,on)||!on||count<3)continue;
   for(unsigned i=0;i<count;++i){poly[i].x=float((poly[i].x-call.x)/kFusionBasePixelsX);poly[i].y=float((poly[i].y-call.y)/GetNativeFusionPixelsY(call.b));}
   if(TryMiasmaCirclePolygon41(0,0,1,{poly.data(),count},touch)&&touch)(void)SourceCherryGatling41Victim(call,q,1);
  }
  if(!call.Same())return true;LawnNet::NetPlaySourceSound284(call.app,40,.2f,1.f);
 }
 else
 {
  if(z)(void)SourceCherryGatling41Victim(call,z,0);
  if(!call.Same())return true;(void)SpawnNativeSourceEffect269(call.b,10,call.x,call.y,call.order,true);
  if(auto*q=call.Z(true)){FusionSource41ArmorFacts armor;FusionSource41ImpactSoundPlan sound;
   if(QueryNativeSource41ArmorFacts(q,armor)&&TryPlanGarlic177ImpactSound41(GetNativeFusionZombieKind(q),armor,sound))for(unsigned i=0;i<sound.groups;++i)LawnNet::NetPlaySourceSound284(call.app,uint16_t(sound.first[i]+RandRangeInt(0,sound.count[i]-1)),.5f,1.f);
  }else LawnNet::NetPlaySourceSound284(call.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 }
 if(auto*q=call.P())Retire(q);return true;
}
}
