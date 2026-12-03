// Bullet_springMelon42C710/42BF70, ordinary world, including its own status7 children.
bool Spring111Gather41(LobberOps41&n,std::vector<NativePoisonRecipient41>&out)
{
 out.clear();std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(n.board,order))return false;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(n.board));
 for(auto uid:order){auto*z=n.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8> poly{};uint8_t count=0;bool enabled=false;
  if(!QueryNativeSourceRawRootCollider41(z,poly,count,enabled))return false;if(!enabled)continue;
  for(unsigned i=0;i<count;++i){poly[i].x=(poly[i].x-n.x)/px;poly[i].y=(poly[i].y-n.y)/py;}
  bool hit=false;NativePoisonRecipient41 ref;if(!TryMiasmaCirclePolygon41(0,0,3,{poly.data(),count},hit))return false;
  if(hit&&CaptureNativePoisonRecipient41(z,ref))out.push_back(ref);
 }return true;
}
bool Spring111Children41(LobberOps41&n)
{
 std::vector<NativePoisonRecipient41> targets;if(!Spring111Gather41(n,targets))return false;
 if(targets.size()>2)std::erase_if(targets,[&](const auto&r){return r.localUID==n.target.uid;});
 auto*parent=n.P();if(!parent)return true;const bool enhanced=GetNativeProjectileData(parent)->melonEnhanced;
 for(unsigned i=0;i<2&&!targets.empty();++i){
  const unsigned index=unsigned(Sexy::Rand(int(targets.size())));const auto ref=targets[index];targets.erase(targets.begin()+index);
  auto*z=ResolveNativePoisonRecipient41(ref);if(!z)continue;if(!n.P())return true;
  const float x=n.x,y=n.y-float(GetNativeFusionPixelsY(n.board));float tx=0,ty=0,vx=0,vy=0;
  if(!QueryNativeSourceZombieColliderPosition41(z,tx,ty)||!QueryNativeSourceZombieKinematics41(z,vx,vy))return false;
  const float flight=RandRangeFloat(.5f,1.f);FusionLobberLaunch launch;
  if(!TryMakeFusionLobberVelocityLaunch({x,y},{tx,ty},{vx,vy},flight,nullptr,launch,GetNativeFusionPixelsY(n.board)))return false;
  auto*child=EmitNativeSourceSpringMelon111_41(n.board,z->mRow,NativeSourceLobberShadowY41(n.board,x,z->mRow),launch,n.base,n.report,7,0,enhanced,nullptr,true);if(!child)return false;
  child->mRotation=std::atan2(-child->mVelZ/float(GetNativeFusionPixelsY(n.board)),child->mVelX/float(kFusionBasePixelsX));
 }return true;
}
bool Spring111Impact41(Projectile*p,Zombie*z)
{
 const auto*d=GetNativeProjectileData(p);if(!d||(d->kind!=111&&d->kind!=222))return false;
 if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 if(z&&d->sourceBulletStatus41!=0)return true; // Actual override RET; land keeps its own callback.
 LobberOps41 n(p,z);if(!n.Preflight())return true;const int level=d->sourceShootingLevel111_41;
 if(z){NativePoisonRecipient41 victim;if(!CaptureNativePoisonRecipient41(z,victim)||!Spring111Children41(n)||!n.P())return true;
  auto*target=n.Z(true);if(!target)return true;float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(target,"",x,y))return true;
  const float value=float(n.base)*.08f;if(!std::isfinite(value)||value<0||value>float((std::numeric_limits<int>::max)()))return true;
  if(!CreateNativeSourceFireOcean41(n.board,target->mRow,x,y,int(value),n.report,level))return true;
  if(!n.P())return true;
  n.Damage(6,n.base); // Type6 is the source spring-melon impact, distinct from generic FireMelon4.
  if(n.Same())(void)SetNativeSourceJalaedAllocated41(victim);
 }
 if(!n.P())return true;n.Splash(5);if(!n.P())return true;n.Sound(40,1);n.Retire();return true;
 // SourcePS105 at(root.y-.3) is pure cosmetic and explicitly deferred.
}
