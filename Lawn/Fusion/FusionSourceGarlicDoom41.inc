namespace
{
struct GarlicDoomVictim41 {uint32_t uid,token;uint16_t netId;};
struct GarlicDoomBlast41 {
    LawnApp* app=nullptr;Board* board=nullptr;uint64_t serial=0;uint32_t epoch=0;
    uint32_t ownerUid=0,ownerToken=0;uint16_t ownerNetId=0;
    int row=0;float x=0,y=0;std::vector<GarlicDoomVictim41> victims;
    bool Same()const {return app&&app->mBoard==board&&GetNativeContextLifetimeSerial41(board)==serial&&GetNativeContext(board)&&GetNativeContext(board)->epoch==epoch;}
    Zombie* Resolve(const GarlicDoomVictim41& key)const {
        if(!Same())return nullptr;auto* z=board->mZombies.DataArrayTryToGet(key.uid);const auto* d=GetNativeSourceZombieData(z);
        return z&&!z->mDead&&d&&d->instanceToken==key.token&&z->mNetId==key.netId?z:nullptr;
    }
};
bool GarlicDoomLand41(int status)
{
    // Actual AoeDamage.InLandAoeRange84FD00, distinct from Miasma's InLandStatus.
    if(status<0)return false;
    switch(status){case 1:case 7:case 10:case 12:case 16:case 20:case 21:case 22:case 23:case 24:case 44:return false;default:return true;}
}
bool GatherGarlicDoomBlast41(Zombie* owner,GarlicDoomBlast41& out)
{
    if(!owner||owner->mDead||owner->mNetGhost||!owner->mApp||owner->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(owner->mBoard))return false;
    const auto* source=GetNativeSourceZombieData(owner);auto* c=GetNativeContext(owner->mBoard);
    if(!source||!FusionUsesSource41Zombie(source->kind)||!c||!c->zombieVisuals)return false;
    GarlicDoomBlast41 a;a.app=owner->mApp;a.board=owner->mBoard;a.serial=GetNativeContextLifetimeSerial41(a.board);a.epoch=c->epoch;a.row=owner->mRow;
    a.ownerUid=a.board->mZombies.DataArrayGetID(owner);a.ownerToken=source->instanceToken;a.ownerNetId=owner->mNetId;
    if(!a.serial||!a.Same()||!GetNativeSourceZombie269NodePoint(owner,"Shadow",a.x,a.y)||
       !EnsureNativeSourceEffect269(a.board,105)||!LawnNet::NetSourceSound284Ready(a.app,70))return false;
    a.y-=float(.5*GetNativeFusionPixelsY(a.board));
    Zombie* z=nullptr;while(a.board->IterateZombies(z)){
        const auto* d=GetNativeSourceZombieData(z);
        // Source already wrote the owner's status1 before this prefix; exclude
        // that same UID in the read-only preflight before native status mutation.
        if(z==owner||z->mDead||z->mMindControlled||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||
           std::abs(z->mRow-a.row)>1||!GarlicDoomLand41(GetNativeFusionZombieStatus(z)))continue;
        std::array<MiasmaPoint41,8> points;uint8_t count=0;bool enabled=false;
        if(!c->zombieVisuals->MiasmaRootCollider41(z,points,count,enabled,true))return false;if(!enabled)continue;
        for(unsigned n=0;n<count;++n){points[n].x=(points[n].x-a.x)/kFusionBasePixelsX;points[n].y=(points[n].y-a.y)/GetNativeFusionPixelsY(a.board);}
        bool hit=false;if(!TryMiasmaCirclePolygon41(0,0,2,{points.data(),count},hit))return false;
        if(hit){if(!CanApplyNativeSourceTypedDamage41(z,10,300,-1,false))return false;a.victims.push_back({a.board->mZombies.DataArrayGetID(z),d->instanceToken,z->mNetId});}
    }
    out=std::move(a);return true;
}
}
bool CanConsumeNativeGarlicDoom41(Zombie* z)
{
    const auto* action=GetNativeZombieActionData(z);if(!action||!action->garlicDoom41)return true;
    GarlicDoomBlast41 area;return GatherGarlicDoomBlast41(z,area);
}
bool ConsumeNativeGarlicDoom41(Zombie* z,int& reason)
{
    auto* action=GetNativeZombieActionData(z);if(!action||!action->garlicDoom41)return true;
    GarlicDoomBlast41 area;if(!GatherGarlicDoomBlast41(z,area))return false;
    LawnNet::NetPlaySourceSound284(area.app,70,.5f,1.f);
    if(!area.Same())return true;
    z=area.board->mZombies.DataArrayTryToGet(area.ownerUid);const auto* current=GetNativeSourceZombieData(z);
    if(!z||!current||current->instanceToken!=area.ownerToken||z->mNetId!=area.ownerNetId)return true;
    action=GetNativeZombieActionData(z);if(!action)return true;
    action->garlicDoom41=false;reason=2; // Consume before recursive MidBomb callbacks.
    SpawnNativeSourceEffect269(area.board,105,area.x,area.y,Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,area.row,0),true);
    for(const auto& key:area.victims){
        if(!area.Same())return true;
        if(auto* victim=area.Resolve(key))if(!ApplyNativeSourceTypedDamage41(victim,10,300,-1,false))return false;
    }
    return true;
}

bool ApplyNativeSourceDoomGarlicSuper41(Plant* plant)
{
    const auto* pd=GetNativePlantData(plant);NativePlant41Key key;
    if(!pd||pd->kind!=1355||!FusionUsesSource41Plant(1355)||!TryBindNativePlant41(plant,key)||!NativeSourceDamage41WorldSupported(key.board))return false;
    std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
    const int row=plant->mRow;
    for(auto uid:order){
        if(!ResolveNativeAttributePlant41(key))return true;
        auto* z=key.board->mZombies.DataArrayTryToGet(uid);const auto* d=GetNativeSourceZombieData(z);
        if(!z||z->mDead||!d||z->mRow!=row||!FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,d->beforeDying))continue;
        FusionGarlicNpcPolicy41 policy;if(!TryGetFusionGarlicNpcPolicy41(d->kind,policy))return false;
        const auto* old=GetNativeZombieGarlicData(z);
        const bool changing=old&&old->policy==FusionGarlicPolicy::Reference231&&old->phase==GarlicActionPhase::Moving;
        if(!FusionSource41EatGarlicAllowed(policy,GetNativeFusionZombieStatus(z),d->beforeDying,changing,old&&old->waitTicks))continue;
        if(!Source41HostZombie(z))return false;
        auto* state=GetOrCreateNativeZombieGarlicData(z,FusionGarlicPolicy::Source41);
        if(!state||!ValidateFusionGarlicAction(*state,Rows(key.board)))return false;
        auto next=*state;next.policy=FusionGarlicPolicy::Source41;next.phase=GarlicActionPhase::Waiting;next.waitTicks=10;next.certainRow=false;
        *state=next;z->UpdateAnimSpeed(); // Null Plant: no FlashOnce, bite damage or8/9 draw.
    }
    return true;
}
