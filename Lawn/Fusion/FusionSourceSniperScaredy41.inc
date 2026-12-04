// Included in the SourceSniper controller's private namespace.
// Actual SniperScaredy.GetNearZombies 18061D480 and its own FixedUpdate.
bool SourceSniperScaredyNear41(Plant* p,bool& nearby)
{
    const auto* context=GetNativeContext(p->mBoard);
    float x=0,y=0;if(!context||!context->zombieVisuals||!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
    if(auto* pumpkin=p->mBoard->GetPumpkinAt(p->mPlantCol,p->mRow))
        if(const auto* d=GetNativePlantData(pumpkin);d&&d->kind==1200){nearby=false;return true;}
    Zombie* z=nullptr;while(p->mBoard->IterateZombies(z))
    {
        const auto* d=GetNativeSourceZombieData(z);
        if(z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||
           !Source1425NearTarget41(GetNativeFusionZombieStatus(z),z->mMindControlled))continue;
        std::array<MiasmaPoint41,8> polygon{};uint8_t count=0;bool enabled=false;
        // Physics uses the real enabled col. Do not add normal-gas status/HP policies.
        if(!context->zombieVisuals->MiasmaRootCollider41(z,polygon,count,enabled,true))return false;
        if(!enabled)continue;
        std::array<SourceAttackPoint41,8> source{};
        for(unsigned n=0;n<count;++n)source[n]={(polygon[n].x-x)/kFusionBasePixelsX,-(polygon[n].y-y)/GetNativeFusionPixelsY(p->mBoard)};
        bool touches=false;if(!TrySource1425NearBox41(0,0,source.data(),count,touches))return false;
        if(touches){nearby=true;return true;}
    }
    nearby=false;return true;
}
void SourceSniperShoot41(Plant*,bool parentAnimShoot=true,bool parentShoot1Only=false);
bool AdvanceSourceSniperTimeline41(Plant* p,float dt)
{
    NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
    float remaining=dt;
    while(remaining>0)
    {
        p=ResolveNativeAttributePlant41(key);if(!p)return true;
        auto* d=GetNativePlantData(p);auto next=d->sourceAttack41;
        float used=0;bool marker=false;
        if(!TryStepSourceAttackTimeline41(next,d->animationSpeed,remaining,used,marker)||used<0||used>remaining)return false;
        d->sourceAttack41=std::move(next);remaining=remaining-used;
        // Commit the actual cursor before synchronous parent/Event5/virtual Shoot1.
        if(marker)SourceSniperShoot41(p,true);
        if(!ResolveNativeAttributePlant41(key))return true;
        if(used==0&&!marker)return false;
    }
    return true;
}
