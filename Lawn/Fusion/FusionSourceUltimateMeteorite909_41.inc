// Actual BigStar/type2 from GameAPP.prefabs[12], instantiated by
// Board.CreateUltimateMateorite476E60. Reuses the real falling AUX carrier.
namespace {
bool ImpactSourceUltimateMeteorite909_41(Projectile*p,NativeWorldRemainder269AuxState&s)
{
 if(s.family!=NativeWorldRemainder269Family::Meteorite||s.type!=2||s.sourceMeteoriteFromType41!=909)return false;
 if(s.impacted)return true;const auto shot=s;const DoomMeteoriteWorld41 world(p,2);
 const float x=p->mPosX+20,y=p->mPosY+20;s.impacted=true;p->Die(); // Source Object.Destroy is the synchronous Crash prefix.
 if(shot.sun&&world.Owner())(void)EmitNativeWorldRemainder269MeteoriteSun(world.b,x,y,10);
 if(!world.Owner())return true;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(world.b,order))return true;
 std::vector<NativePoisonRecipient41>targets;
 for(auto uid:order){auto*z=world.b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>polygon;uint8_t count=0;bool enabled=false,hit=false;
  if(!QueryNativeSourceRawRootCollider41(z,polygon,count,enabled)||!enabled||count<3)continue;
  for(unsigned i=0;i<count;++i)polygon[i]={(polygon[i].x-x)/float(kFusionBasePixelsX),(polygon[i].y-y)/float(GetNativeFusionPixelsY(world.b))};
  if(!TryMiasmaCirclePolygon41(0,0,11.f,{polygon.data(),count},hit))return true;
  NativePoisonRecipient41 target;if(hit&&CaptureNativePoisonRecipient41(z,target))targets.push_back(target);
 }
 const int raw=shot.sun?3600:1800; // Ordinary TA1017=false; Solar is captured by actual Start.
 for(const auto&target:targets){if(!world.Owner())return true;auto*z=ResolveNativePoisonRecipient41(target);
  if(z&&!z->mMindControlled&&GetNativeFusionZombieStatus(z)!=1)(void)ApplyNativeSourceTypedDamage41(z,10,raw,909,false);
 }
 if(!world.Owner())return true;LawnNet::NetPlaySourceSound284(world.app,41,1.f,1.f);
 // Crash calls ParticleManager51 AND CreateParticle51. Both map to the real
 // scriptless UltimateStarCloud prefab, retained as an explicit cosmetic tail;
 // neither is substituted with a legacy effect. Source camera shake is cosmetic.
 for(int ring=1;ring<=5;++ring)for(int direction=0;direction<36;++direction){
  if(!world.Owner())return true;const float angle=float(direction*10)*.01745329238474369f,radius=float(ring)*.5f;
  (void)EmitNativeSourceUltimateMeteorite49_41(world.b,x+std::cos(angle)*radius*float(kFusionBasePixelsX),y-std::sin(angle)*radius*float(GetNativeFusionPixelsY(world.b)),angle);
 }
 return true;
}
}
