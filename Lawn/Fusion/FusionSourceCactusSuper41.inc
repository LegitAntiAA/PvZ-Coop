// Included in the Cactus controller's private scope. Actual UltimateCactus
// overrides Plant.OnFixedUpdate; it never ticks Shooter.FixedUpdate here.
bool CactusSuperBindings41(Plant*p)
{
 if(!SourceUltimateCactus4Kind41(GetNativePlantData(p)->kind))return true;
 const auto k=GetNativePlantData(p)->kind;
 if(!EnsureNativeProjectileVisuals(p->mBoard,k==933?100:102))return false;
 if(k==933){const uint16_t child=227;return FusionUsesSource41Zombie(child)&&EnsureNativeSourceZombieClosure280(p->mBoard,{&child,1});}
 return true;
}
bool CactusSuperRollDoom41(Plant*p)
{
 auto*d=GetNativePlantData(p);if(d->kind!=1191)return true;auto&s=d->sourceCactus4_41;
 // InitBool's 20 false entries and sole true entry retain their exact order.
 const int index=RandRangeInt(0,int(s.doomFalseRemaining));
 if(index==s.doomFalseRemaining){s.doomFalseRemaining=20;s.superQueued=true;}else --s.doomFalseRemaining;
 return true;
}
Projectile*CactusSuperShoot41(Plant*p,bool secondary)
{
 if(!Cactus4Bindings41(p)||!CactusSuperRollDoom41(p))return nullptr;
 Shooter33Owner41 owner(p);int raw=0;float x=0,y=0;
 if(!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,secondary?"Shoot2":"Shoot",x,y))return nullptr;
 const uint16_t kind=GetNativePlantData(p)->kind==933?100:102;
 auto*q=CreateNativeSourceCactus4Projectile41(p,kind,raw,x,y,secondary?4:0,kind==100?1000000:3,!secondary);
 // Ultimate.Shoot1 writes actual fromPlant after the inherited Cactus shot.
 // Inherited Shoot2 has no such assignment, despite its captured emitter.
 if(q&&owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 return q;
}
bool CactusSuperFixed41(Plant*p)
{
 auto*d=GetNativePlantData(p);if(!SourceUltimateCactus4Kind41(d->kind)||d->batchMode!=13||NativePlantDisabled363(p))return true;
 Shooter33Owner41 owner(p);float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 const float value=d->sourceAttack41.attributeSpeed;
 // Match native source cvttss2si, including its non-positive overflow result.
 const int count=value<1.f?1:value>=2147483648.f?(std::numeric_limits<int>::min)():int(value);
 if(count<=0)return true;
 if(count>p->mBoard->mProjectiles.mMaxSize-p->mBoard->mProjectiles.mSize)return false;
 for(int i=0;i<count;++i){p=owner.P();if(!p)return true;d=GetNativePlantData(p);int raw=0;
  if(!GetNativeSourceAttackDamage41(p,raw))return false;
  const float time=float(p->mBoard->mMainCounter)*.01f+.02f*(float(i)/float(count));
  const float cycle=(time*float(pi))*2.f;
  const float angle=(std::sin(cycle)*45.f)*float(pi/180.);
  if(!CreateNativeSourceCactus4Projectile41(p,d->kind==933?100:102,raw,x,y,5,d->kind==933?1000000:3,true,angle))return false;
 }
 return true;
}
