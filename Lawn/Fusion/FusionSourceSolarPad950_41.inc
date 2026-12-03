// Source SolarPad576EC0/576D60. Included inside the shared producer TU.
namespace {
bool SolarPad950Update41(Plant*p){
 auto*s=EditNativeSourceProducer41(p);if(!s||GetNativePlantData(p)->kind!=950)return false;
 const ProducerPlant41 key(p);bool callback=false;
 // Invoke advances even when Animator is disabled. Schedule after the old Invoke.
 if(s->pending>=0){s->pending-=.01f;if(s->pending<=0){s->pending=-1;callback=true;}}
 if(!NativePlantDisabled363(p)&&!p->mIsAsleep){s->remaining-=.01f;if(s->remaining<=0){
  const float ratio=(std::clamp)(float(p->mBoard->mSunMoney)/15000.f,0.f,1.f);
  s->remaining=(std::max)(3.f,RandRangeFloat(.9f,1.1f)*s->interval*ratio);s->pending=.5f;
  // Source Bright IEnumerator is cosmetic; no unrelated native flash substitute.
 }}
 if(callback)(void)ApplyNativeSourceProducerCallback41(p);
 p=key.Resolve();if(p)(void)UpdateNativeWater267(p); // Own MixUpdate only; never mimic.
 return true;
}
}
