namespace {
bool CanRandomGarg121Fall41(Zombie*z,std::string*error)
{
 if(!Host(z)||!FusionUsesSource41Zombie(121)||GetNativeSourceZombieData(z)->kind!=121)return false;auto*s=EditNativeExtendedZombie313(z);if(!s)return false;if(s->randomGargReplacement41)return true;
 constexpr uint16_t kinds[]={36,122,124,123};FusionSourceDeathBudget319 peak;
 for(auto kind:kinds){FusionSourceDeathBudget319 one;if(!GetNativeSourceZombieBirthBudget319(z->mBoard,std::span(&kind,1),one,error))return false;
#define RG121_MAX(field) peak.field=(std::max)(peak.field,one.field)
  RG121_MAX(zombies);RG121_MAX(projectiles);RG121_MAX(reanimations);RG121_MAX(attachments);RG121_MAX(coins);RG121_MAX(droppedCards);RG121_MAX(particleSystems);RG121_MAX(emitters);
#undef RG121_MAX
 }
 return CanAllocateNativeSourceBudget319(z->mBoard,peak,error)&&CanRetireNativeSourceZombie313(z,2,error);
}
}
bool NativeSourceRandomGarg121FirstArmorFall41(Zombie*z)
{
 if(!CanRandomGarg121Fall41(z,nullptr))return false;auto*s=EditNativeExtendedZombie313(z);if(s->randomGargReplacement41)return true;
 auto*b=z->mBoard;auto*app=z->mApp;const auto uid=b->mZombies.DataArrayGetID(z),token=GetNativeSourceZombieData(z)->instanceToken;const auto id=z->mNetId;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 const int row=z->mRow,order=z->mRenderOrder;float x=0,y=0;if(!NativeSourcePoint313(z,"axis",x,y))return false;
 constexpr uint16_t kinds[]={36,122,124,123};s->randomGargReplacement41=true;const int selected=GetNativeExtendedZombie313Hooks().randomInt(b,0,4);if(selected<0||selected>=4)return false;
 NativeSourceZombieSpawnRequest request;request.kind=kinds[selected];request.row=row;request.friendly=z->mMindControlled;request.positioned=true;request.shadowX=float(b->GetCellCenterX(0,row)+(x+4.8f)*kFusionBasePixelsX);
 // Exact four-entry List + Random.Range(0,Count): equal1/1/1/1 weights.
 if(!SpawnNativeSourceZombie(b,request))return false;
 if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
 z=b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(z&&!z->mDead&&z->mNetId==id&&d&&d->instanceToken==token&&!RetireNativeSourceZombie313(z,2))return false;
 if(app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch){float land=0;if(NativeSourceRowLandY313(b,x,row,land)){const float bx=float(b->GetCellCenterX(0,row)+(x+4.8f)*kFusionBasePixelsX),by=float(b->GetPosYBasedOnRow(bx,row)+79);SpawnNativeSourceEffect269(b,11,bx,by-(y+.5f-land)*float(GetNativeFusionPixelsY(b)),order,true);}}
 return true;
}
namespace {
bool ApplyRandomGarg121Armor41(Zombie*z,int raw,int&overflow,const NativeExtendedZombie313Hooks&h)
{
 if(GetNativeSourceZombieData(z)->kind!=121)return false;overflow=0;if(!Host(z)||raw<0)return true;auto*s=EditNativeExtendedZombie313(z);if(!s)return true;
 const int hp=z->mHelmHealth;if(raw>=hp){if(!CanRandomGarg121Fall41(z,nullptr)){s->failed=true;h.failed(z->mBoard,"Source121 replacement capacity unavailable before first armor debit.");return true;}
  auto*b=z->mBoard;auto*app=z->mApp;const auto uid=b->mZombies.DataArrayGetID(z);const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
  z->mHelmHealth=0;z->mHelmType=HELMTYPE_NONE;if(!NativeSourceRandomGarg121FirstArmorFall41(z)&&app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch){z=b->mZombies.DataArrayTryToGet(uid);if(z&&!z->mDead)if(auto*current=EditNativeExtendedZombie313(z))current->failed=true;h.failed(b,"Source121 accepted armor replacement failed; no replay.");}return true;}
 z->mHelmHealth=hp-raw;const float current=float(z->mHelmHealth),maximum=float(z->mHelmMaxHealth);s->firstArmorStage=current>maximum*2/3?0:current>maximum/3?1:2;return true;
}
}
