// Genuine ordinary4.1 SetJalaed and Zombie.JalaedExplode; legacy branch stays
// in NativeFire. Entity.zombieLayer is static Zombie, not the owner's layer.
namespace {
struct SourceJalaBlast41 {
    NativePoisonRecipient41 owner;int row=0,damage=0;float x=0,y=0;bool jala=true;
    std::vector<NativePoisonRecipient41> victims;
};
bool GatherSourceJalaBlast41(const NativePoisonRecipient41& owner,int raw,bool jala,SourceJalaBlast41& out)
{
    auto*z=ResolveNativePoisonRecipient41(owner);if(!z||!NativeSourceDamage41WorldSupported(owner.board)||raw<0)return false;
    const auto*c=GetNativeContext(owner.board);if(!c||!c->zombieVisuals||!LawnNet::NetSourceSound284Ready(owner.app,40))return false;
    SourceJalaBlast41 a;a.owner=owner;a.row=z->mRow;a.damage=raw;a.jala=jala;
    if(!GetNativeSourceZombie269NodePoint(z,"Shadow",a.x,a.y))return false;
    a.y-=.7f*float(GetNativeFusionPixelsY(owner.board));
    // Source70CC00 queries the saved latest result29.Second for both physical
    // radius and row range. Origin MC suppresses hits only.
    const bool reward=GetNativeSourceStarMissionResult41(owner.board,29,2);
    const float radius=reward?1.5f:1.f;const int rangeRow=reward?2:1;
    if(!z->mMindControlled){Zombie* target=nullptr;
        while(owner.board->IterateZombies(target)){
            const auto*d=GetNativeSourceZombieData(target);
            if(target==z||target->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||
               std::abs(target->mRow-a.row)>rangeRow||!SourceJalaExplosionStatus41(GetNativeFusionZombieStatus(target)))continue;
            std::array<MiasmaPoint41,8> points;uint8_t count=0;bool enabled=false;
            if(!c->zombieVisuals->MiasmaRootCollider41(target,points,count,enabled,true))return false;if(!enabled)continue;
            for(unsigned n=0;n<count;++n){points[n].x=(points[n].x-a.x)/kFusionBasePixelsX;points[n].y=(points[n].y-a.y)/GetNativeFusionPixelsY(owner.board);}
            bool hit=false;if(!TryMiasmaCirclePolygon41(0,0,radius,{points.data(),count},hit))return false;if(!hit)continue;
            NativePoisonRecipient41 key;
            if(!CanApplyNativeSourceTypedDamage41(target,4,raw,-1,false)||!CaptureNativePoisonRecipient41(target,key)||
               (jala&&!CanSetNativeSourceJalaed41(target)))return false;
            a.victims.push_back(key);
        }
    }
    out=std::move(a);return true;
}
}
bool CanSetNativeSourceJalaed41(const Zombie* zombie)
{
    if(const auto*d=GetNativeSourceZombieData(zombie);d&&d->kind==261&&FusionUsesSource41Zombie(261))return CanNativeRemaining6Effect41(const_cast<Zombie*>(zombie),1);
    if(const auto*d=GetNativeSourceZombieData(zombie);d&&FusionUsesSource41Zombie(d->kind)&&(d->kind==233||d->kind==241)){NativePoisonRecipient41 key;return NativeSourceDamage41WorldSupported(zombie->mBoard)&&CaptureNativePoisonRecipient41(const_cast<Zombie*>(zombie),key);}
    NativePoisonRecipient41 key;bool allowed=false;
    return zombie&&NativeSourceDamage41WorldSupported(zombie->mBoard)&&
        CaptureNativePoisonRecipient41(const_cast<Zombie*>(zombie),key)&&TrySourceJalaStatic41(key.kind,allowed);
}
bool SetNativeSourceJalaedAllocated41(const NativePoisonRecipient41& key)
{
    auto*z=ResolveNativePoisonRecipient41(key);bool allowed=false;
    if(!z||!NativeSourceDamage41WorldSupported(key.board))return false;
    if(key.kind==261&&FusionUsesSource41Zombie(261))return NativeRemaining6Effect41(z,1);
    if(FusionUsesSource41Zombie(key.kind)&&(key.kind==233||key.kind==241))allowed=NativeGarg41JalaAllowed(z);
    else if(!TrySourceJalaStatic41(key.kind,allowed))return false;
    if(!allowed)return true; // Actual virtual RET does not warm any effect.
    auto*c=GetNativeContext(key.board);auto [it,inserted]=c->zombieActions.try_emplace(key.localUID);
    if(inserted)it->second.scale=z->mScaleZombie;
    it->second.jalaedOnDeath=true; // JalaEffect membership before OnStart/removals.
    if(!RemoveNativePoisonAllocated41(key))return false;
    if(!(z=ResolveNativePoisonRecipient41(key)))return true;
    // RemoveBuff2/10/0. Only an existing FreezeEffect resets freezeLevel;
    // removing ColdEffect changes coldSpeed only. Preserve untimed stacks.
    const bool frozen=z->mIceTrapCounter>0;
    if(auto*cold=GetNativeZombieColdData(z)){
        if(frozen)cold->level=0;cold->chilledTicks=cold->frozenTicks=0;
    }
    z->SetColdCounters(0,0);
    // Source virtual54 is UpdateColor, not a control mutation. Complete color
    // averaging is an existing shared presentation debt acknowledged by Root.
    return true;
}
bool CanApplyNativeSourceJalaedExplosion41(Zombie* z,int raw,bool jala)
{
    NativePoisonRecipient41 key;SourceJalaBlast41 plan;
    return CaptureNativePoisonRecipient41(z,key)&&GatherSourceJalaBlast41(key,raw,jala,plan);
}
bool ApplyNativeSourceJalaedExplosion41(const NativePoisonRecipient41& owner,int raw,bool jala)
{
    SourceJalaBlast41 plan;if(!GatherSourceJalaBlast41(owner,raw,jala,plan))return false;
    AddNativeSourceStarMissionCount41(owner.board,29);
    for(const auto& key:plan.victims){
        if(!ResolveNativePoisonRecipient41(owner))return true;
        if(auto*z=ResolveNativePoisonRecipient41(key)){
            if(!z->mDead)(void)ApplyNativeSourceTypedDamage41(z,4,raw,-1,false);
            // Actual virtual SetJalaed follows a lethal typed hit on this same
            // allocated generation. Never substitute a live-only getter here.
            if(jala&&ResolveNativePoisonRecipient41(key))(void)SetNativeSourceJalaedAllocated41(key);
        }
    }
    if(!ResolveNativePoisonRecipient41(owner))return true;
    LawnNet::NetPlaySourceSound284(owner.app,40,.2f,1.f);
    if(!ResolveNativePoisonRecipient41(owner))return true;
    // Actual ob=false particle73 remains an explicit cosmetic tail until its
    // genuine PS binding is admitted. No native particle/other source alias.
    if(NativeSourceEffectParticle269(73)>=0&&EnsureNativeSourceEffect269(owner.board,73))
        SpawnNativeSourceEffect269(owner.board,73,plan.x,plan.y,Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,plan.row,0),true);
    return true;
}
