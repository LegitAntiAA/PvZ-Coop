namespace {
bool SnowBroad41Current(Board*b,LawnApp*a,uint64_t serial,uint32_t epoch)
{return a->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch;}
bool SnowBroad41Circle(Zombie*z,const NativeExtendedZombie313Hooks&h)
{
 float x=0,y=0;if(!NativeSourcePoint313(z,"axis",x,y))return false;std::vector<NativeExtendedZombie313Ref> hits;if(!h.contacts(z,{x,y,3,3},hits))return false;
 auto*b=z->mBoard;auto*a=z->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;Owner owner(z);const int row=z->mRow,raw=GetNativeSourceZombieBiteDamage(z,100);const bool controlled=z->mMindControlled;
 float gx=0,gy=0,bx=0,by=0;if(!NativeSourceGroundAnchor313(z,gx,gy)||!NativeSourcePointToBoard313(b,row,gy,x,y,bx,by))return false;
 const auto touches=[&](const Sexy::Rect&r){const float py=float(GetNativeFusionPixelsY(b));const double yy=by+(r.mY-by)*kFusionBasePixelsX/py;return FusionFireCircleTouchesRect(bx,by,1.5,r.mX,yy,r.mWidth,r.mHeight*kFusionBasePixelsX/py);};
 for(const auto&ref:hits)
 {z=owner.Get();if(!z)return true;if(ref.zombie){auto*q=b->mZombies.DataArrayTryToGet(ref.localUID);if(!q||q->mDead||q->mMindControlled==controlled||q->mRow!=row||!touches(q->GetZombieRect()))continue;const int status=GetNativeFusionZombieStatus(q);if(status==10||status==12)continue;if(!ApplyNativeSourceTypedDamage41(q,11,raw,controlled?268:-1,false))return false;}
  else if(!controlled){auto*p=b->mPlants.DataArrayTryToGet(ref.localUID);if(!p||p->mDead||p->mRow!=row||!NativeSourcePlantColliderEnabled(p)||!touches(p->GetPlantRect()))continue;uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags))return false;if(tags&1u)continue;ApplyNativeSourcePlantDamage(p,raw,0);}
  if(!SnowBroad41Current(b,a,serial,epoch))return true;}
 z=owner.Get();if(z){h.sound(z,74,.1f);h.shake(b,.05f);}return true;
}
bool SnowBroad41Event(Zombie*z,FusionSourceGraph313Event event,const NativeExtendedZombie313Hooks&h)
{
 auto*s=EditNativeExtendedZombie313(z);if(!s)return false;
 if(event==FusionSourceGraph313Event::Land){s->sourceStatus=0;s->visible=true;return true;}
 if(event==FusionSourceGraph313Event::Crash&&FusionPenguinBroad41Kind(Kind(z)))return SnowBroad41Circle(z,h);
 if(event==FusionSourceGraph313Event::Destroy){h.retire(z,2);return true;}
 if(event==FusionSourceGraph313Event::FallSound){h.sound(z,74,.5f);return true;}return false;
}
bool UpdateSnowBroad41(Zombie*z,NativeExtendedZombie313State&s,const NativeExtendedZombie313Hooks&h)
{
 const auto k=Kind(z);if(s.sourceStatus==1||GetNativeSourceZombieData(z)->beforeDying||!s.visible)return true;Owner owner(z);
 if(FusionPenguinBroad41Kind(k))
 {float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"axis",x,y))return false;
  // Actual Penguin fixed/update uses either the real row-ice boundary or
  // SnowMap.baofengxue. SuperPenguin.Start supplies its genuine QuickSnow.
  const bool ice=NativeSourceBlizzard41(z->mBoard)||(z->mBoard->mIceTimer[z->mRow]>0&&x>=z->mBoard->mIceMinX[z->mRow]);
  if((s.sourceStatus==0&&ice)||(s.sourceStatus==43&&!ice)){s.sourceStatus=ice?43:0;if(!PlayNativeSourceGraph313(z,*h.graph.stateFor(z),0,ice?"skating":"walk",0,h.graph))return false;}
  if(s.sourceStatus==0){bool attacking=false;if(!h.baseContact(z,attacking))return false;z->mIsEating=attacking;return true;}}
 std::vector<NativeExtendedZombie313Ref> hits;if(!h.bodyContacts(z,hits))return false;
 for(const auto&ref:hits)
 {z=owner.Get();if(!z)return true;
  if(k==62)
  {if(z->mMindControlled||ref.zombie)continue;auto*p=z->mBoard->mPlants.DataArrayTryToGet(ref.localUID);if(!p||p->mDead||p->mRow!=z->mRow||!NativeSourcePlantColliderEnabled(p))continue;uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags))return false;
   const auto*pd=GetNativePlantData(p);const bool bamboo=pd&&(pd->kind==39||pd->kind==947||pd->kind==980||pd->kind==1258||pd->kind==1259||pd->kind==1260||pd->kind==1264||pd->kind==1402);
   if(tags&((1u<<0)|(1u<<11))||bamboo)continue;const int raw=int(GetNativeSourceZombieData(z)->health);const auto uid=z->mBoard->mZombies.DataArrayGetID(z);auto*b=z->mBoard;auto*a=z->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
   h.sound(z,7,.5f);ApplyNativeSourcePlantDamage(p,raw,0);if(SnowBroad41Current(b,a,serial,epoch))if(auto*actual=b->mZombies.DataArrayTryToGet(uid);actual&&!actual->mDead)h.retire(actual,0);return true;}
  bool reacted=false;if(!h.eatContact(z,ref,reacted))return false;}
 return true;
}
}
bool NativeSnowBroad41CharredNoPicture(const Zombie*z)
{return z&&FusionPenguinBroad41Kind(Kind(z))&&FusionUsesSource41Zombie(Kind(z));}
