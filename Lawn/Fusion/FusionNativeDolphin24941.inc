// Actual UltimateDolphin249. Animator root movement, base limbs and source
// damage stay in the shared313 paths. These three clocks are HOST ONLY.
namespace {
NativeNextZombie343State* Dolphin249State41(const Zombie*z)
{auto*c=z?GetNativeContext(z->mBoard):nullptr;if(!c)return nullptr;auto i=c->nextZombies343.find(z->mBoard->mZombies.DataArrayGetID(const_cast<Zombie*>(z)));return i==c->nextZombies343.end()?nullptr:&i->second;}
bool Dolphin249Authority41(const Zombie*z)
{return Host(z)&&Kind(z)==249&&FusionUsesSource41Zombie(249);}
bool Dolphin249Emit41(Zombie*z,bool attribute)
{
 if(!Dolphin249Authority41(z))return false;auto*s=EditNativeExtendedZombie313(z);auto*next=Dolphin249State41(z);if(!s||!next)return false;
 if(s->sourceStatus==1)return true;
 const uint16_t kind=s->sourceStatus==43?3:1;const uint8_t way=attribute?6:8;
 const auto&h=GetNativeExtendedZombie313Hooks();auto*b=z->mBoard;const int n=GetNativeFusionRowCount(b);
 if(attribute){
  // Every authored row is checked before the uniform source row draw.
  for(int row=0;row<n;++row)if(!CanCreateNativeSourceNpcCherry41(b,row,kind,way,s->attackDamage))return false;
 }else if(!CanCreateNativeSourceNpcCherry41(b,z->mRow,kind,way,s->attackDamage))return false;
 float x=0,y=0;int row=z->mRow;
 if(attribute){row=h.randomInt(b,0,n);if(row<0||row>=n)return false;x=11.f*1.35f-4.8f;if(!NativeSourceRowLandY313(b,x,row,y))return false;y+=.5f;}
 else if(!NativeSourcePoint313(z,Dolphin249Shoot41,x,y))return false;
 float bx=0,by=0;
 if(attribute){bx=float(b->GetCellCenterX(0,row))+(x+4.8f)*float(kFusionBasePixelsX);
  by=float(b->GetPosYBasedOnRow(bx,row)+50)-.5f*float(GetNativeFusionPixelsY(b));}
 else if(!GetNativeSourceZombie269NodePoint(z,Dolphin249Shoot41,bx,by))return false;
 if(!CreateNativeSourceNpcCherry41(b,row,bx,by,kind,way,s->attackDamage))return false;
 if(attribute){s->attributeCountdown=.5f;next->dolphinShots24941=std::bit_cast<int32_t>(uint32_t(next->dolphinShots24941)+1u);
  if(next->dolphinShots24941==2||s->sourceStatus==43){next->dolphinShots24941=0;auto*g=h.graph.stateFor(z);if(!g)return false;g->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot);}}
 return true;
}
bool UpdateDolphin24941(Zombie*z,NativeExtendedZombie313State&s)
{
 auto*next=Dolphin249State41(z);if(!next)return false;const auto&h=GetNativeExtendedZombie313Hooks();
 if(s.sourceStatus==1)return true;
 if(s.attributeCountdown>0){s.attributeCountdown-=.01f;if(s.attributeCountdown<=0){s.attributeCountdown=0;if(!Dolphin249Emit41(z,true))return false;}}
 if((z->mBoard->mMainCounter&1)==0){next->dolphinModeSeconds24941-=.02f;
  if(next->dolphinModeSeconds24941<=0){next->dolphinModeSeconds24941=10.f;
   if(s.sourceStatus==0){s.uniqueSpeed=2;s.sourceStatus=43;next->dolphinJumping24941=true;z->mIsEating=false;auto*g=h.graph.stateFor(z);if(!g)return false;g->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Jump);}
   else if(s.sourceStatus==43){s.uniqueSpeed=1;s.sourceStatus=0;} // Peace does not clear jumping.
  }}
 if(next->dolphinJumping24941)z->mIsEating=false;
 else{bool attacking=false;SmallDirect41Lifetime owner(z);if(!h.baseContact(z,attacking))return false;if((z=owner.Get()))z->mIsEating=attacking;}
 return true;
}
bool Dolphin249Event41(Zombie*z,FusionSourceGraph313Event event)
{
 if(event==FusionSourceGraph313Event::Shoot)return Dolphin249Emit41(z,false);
 if(event==FusionSourceGraph313Event::DolphinLanding24941){
  auto*next=Dolphin249State41(z);if(!next)return false;next->dolphinJumping24941=false;
  GetNativeExtendedZombie313Hooks().sound(z,74,.5f);
  // Exact Landing radius2 uses Entity.zombieLayer (LayerMask("Zombie")),
  // THEN TryGetComponent<Plant>. Actual ordinary Plant/TorchWood objects
  // are outside that mask. Preserve this empty typed intersection; never
  // replace it by a plant-layer slam. Layer retagging requires its own source
  // entry before that bounded world can be admitted.
  return true;
 }
 return false;
}
}
bool NativeDolphin24941Jumping(const Zombie*z)
{const auto*next=Dolphin249State41(z);return Dolphin249Authority41(z)&&next&&next->dolphinJumping24941;}
bool PreflightNativeDolphin24941Shoot(Zombie*z)
{auto*s=EditNativeExtendedZombie313(z);return Dolphin249Authority41(z)&&s&&(s->sourceStatus==1||CanCreateNativeSourceNpcCherry41(z->mBoard,z->mRow,s->sourceStatus==43?3:1,8,s->attackDamage));}
