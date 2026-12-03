namespace {
bool SourceCabbageSdk1417Simple41(uint16_t kind)
{return kind==58||kind==135||kind==169||kind==170||kind==188;}
bool CabbageSdk1417Ready41(LobberOps41&n)
{
 if(!n.Playing()||!NativeSourceDamage41WorldSupported(n.board)||!EnsureWideLobberEffects41(n.board,n.kind))return false;
 n.ready=true;return true;
}
bool CabbageSdk1417Impact41(Projectile*p,Zombie*z)
{
 LobberOps41 n(p,z);if(!CabbageSdk1417Ready41(n))return true;
 if(n.kind==58){if(z)n.Damage(0,n.base);n.Retire();return true;} // Actual HitLand has no sound/PS.
 if(n.kind==169){if(!n.Preflight())return true;return z?RunGeneratedLobber41Hit(52,n):RunGeneratedLobber41Land(52,n);} // Literal same source RVAs as Bullet_cabbage.
 if(n.kind==170){if(z){n.Damage(4,n.base);n.MaterialSound();}else n.Sound(0,3);n.Retire();return true;} // Own pure PS111 is deferred, never aliased to cabbage0.
 if(n.kind==135){
  if(z){NativePoisonRecipient41 target;if(!CaptureNativePoisonRecipient41(z,target))return true;
   (void)AddNativeColdLevelAllocated41(target,40,0,true);z=ResolveNativePoisonRecipient41(target);if(!z||!n.P())return true;
   // Actual FreezeEffect2 OnStart writes freezeSpeed0; OnRemove/Unfreezing restores1.
   int raw=n.base;if(z->mIceTrapCounter>0)raw=GeneratedLobber41Signed(uint32_t(raw)*4U);
   raw=GeneratedLobber41Signed(uint32_t(raw)*2U);if(raw<0)return true;
   (void)ApplyNativeSourceProjectileDamage41(n.P(),z,3,raw,n.report,false);
   (void)ApplyNativeColdSlowAllocated41(target,1500,1);n.Effect(24);n.MaterialSound();
  }else {n.Effect(24);n.Sound(0,3);}
  n.Retire();return true;
 }
 if(n.kind==188){
  if(z){NativePoisonRecipient41 target;if(!CaptureNativePoisonRecipient41(z,target))return true;
   (void)SetNativeSourceJalaedAllocated41(target);z=ResolveNativePoisonRecipient41(target);if(!z||!n.P())return true;n.targetRow=z->mRow;}
  const int row=z?n.targetRow:n.row;
  if(!ApplyNativeSourceCherry269ExplosionAt(n.board,n.x,n.y,row,2,n.report,n.base,n.report==-1))return true;
  n.Retire();return true;
 }
 return false;
}
bool CabbageSdk222Gather41(LobberOps41&n,std::vector<NativePoisonRecipient41>&all)
{
 all.clear();std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(n.board,order))return false;
 const float py=float(GetNativeFusionPixelsY(n.board));
 for(uint32_t uid:order){auto*z=n.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>poly{};uint8_t count=0;bool enabled=false;
  if(!QueryNativeSourceRawRootCollider41(z,poly,count,enabled))return false;if(!enabled)continue;
  for(uint8_t i=0;i<count;++i)poly[i]={(poly[i].x-n.x)/float(kFusionBasePixelsX),(poly[i].y-n.y+.5f*py)/py};
  bool hit=false;NativePoisonRecipient41 target;if(!TryMiasmaCirclePolygon41(0,0,2,{poly.data(),count},hit))return false;
  if(hit&&CaptureNativePoisonRecipient41(z,target))all.push_back(target);
 }return true;
}
bool CabbageSdk222Land41(Projectile*p)
{
 LobberOps41 n(p,nullptr);if(!CabbageSdk1417Ready41(n))return true;
 uint32_t raw=uint32_t(n.base);Plant*plant=nullptr;
 while(n.board->IteratePlants(plant)){uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(plant,tags))return true;
  if(tags&((1U<<17)|(1U<<18)))raw+=uint32_t(n.base);}
 const int damage=GeneratedLobber41Signed(raw);if(damage<0)return true;
 std::vector<NativePoisonRecipient41>all;if(!CabbageSdk222Gather41(n,all))return true;
 for(const auto&target:all){if(!n.Same()||!n.P())return true;auto*z=ResolveNativePoisonRecipient41(target);
  if(z&&GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z)))
   (void)ApplyNativeSourceProjectileDamage41(n.P(),z,6,damage,-1,false); // Literal source fromType=-1; no MC/row restriction.
 }
 n.Sound(40,1);n.Retire();return true; // Actual PS150 at root+(0,-.3) is a proven pure cosmetic tail.
}
}
