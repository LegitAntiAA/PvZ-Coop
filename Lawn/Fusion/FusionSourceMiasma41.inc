namespace
{
bool SourceMiasmaWorld41(Board* b,int row,float x,float y)
{
    return b&&CanApplyNativeFusionGameplay(b)&&!b->mApp->NetIsClient()&&GetNativeContextLifetimeSerial41(b)&&
        row>=0&&row<GetNativeFusionRowCount(b)&&std::isfinite(x)&&std::isfinite(y)&&std::abs(x)<=4096&&std::abs(y)<=4096;
}
bool PruneSourceMiasmaOrder41(Board* b)
{
    auto* c=GetNativeContext(b);if(!c)return false;
    auto& order=c->sourceMiasmaOrder41;
    // Source's List removes the cloud in OnDestroy. Keep an allocated Die-requested
    // carrier until native end-of-frame cleanup actually disposes its full UID.
    std::erase_if(order,[&](uint32_t uid){
        if(b->mProjectiles.DataArrayTryToGet(uid)&&c->worldMiasmas41.contains(uid))return false;
        c->worldMiasmas41.erase(uid);return true;});
    return order.size()==c->worldMiasmas41.size();
}
NativeMiasma41BirthResult BirthSourceMiasma41(Board* b,int row,float x,float y,uint8_t mode)
{
    if(!EnsureNativeMiasma41Presentation(b,mode!=0))return NativeMiasma41BirthResult::Rejected;
    auto* p=CreateNativeAuxiliary269Carrier(b,row,x,y);if(!p)return NativeMiasma41BirthResult::Rejected;
    const auto uid=b->mProjectiles.DataArrayGetID(p);auto* c=GetNativeContext(b);
    NativeWorld269Miasma41State state;state.instanceToken=uid;state.mode=mode;
    if(mode==2){state.range=2;state.pulseRemaining=.5f;}
    c->worldMiasmas41.emplace(uid,state);c->sourceMiasmaOrder41.push_back(uid);
    if(mode){
        // Actual Instantiate/Add precedes the two random draws. Vector3.Normalize
        // returns zero at length<=1e-5, otherwise divides by the f32 length.
        const float dx=RandRangeFloat(-1.f,1.f),dy=RandRangeFloat(-1.f,1.f);
        const float squared=dx*dx+dy*dy,length=float(std::sqrt(double(squared)));
        if(length>.00001f){auto& s=c->worldMiasmas41.at(uid);s.directionX=dx/length;s.directionY=dy/length;}
    }
    ReconcileNativeMiasma41Presentation(b);return NativeMiasma41BirthResult::Born;
}
}
NativeMiasma41BirthResult SpawnNativeNormalMiasma41(Board* b,int row,float x,float y)
{
    if(!SourceMiasmaWorld41(b,row,x,y)||!PruneSourceMiasmaOrder41(b))return NativeMiasma41BirthResult::Rejected;
    const auto* c=GetNativeContext(b);
    // Actual normal Find checks row alone, including existing sniper gas.
    for(auto uid:c->sourceMiasmaOrder41)if(auto* p=b->mProjectiles.DataArrayTryToGet(uid);p&&p->mRow==row)return NativeMiasma41BirthResult::ExistingRow;
    return BirthSourceMiasma41(b,row,x,y,0);
}
bool CanSpawnNativeSniperMiasma41(Board* b,int row,float x,float y,bool big)
{
    (void)big;
    if(!SourceMiasmaWorld41(b,row,x,y)||!NativePoison41WorldSupported(b)||!NativeSourceDamage41WorldSupported(b)||
       !PruneSourceMiasmaOrder41(b)||!EnsureNativeMiasma41Presentation(b,true))return false;
    const auto* c=GetNativeContext(b);
    return c->sourceMiasmaOrder41.size()>30||b->mProjectiles.mSize<b->mProjectiles.mMaxSize;
}
NativeMiasma41BirthResult SpawnNativeSniperMiasma41(Board* b,int row,float x,float y,bool big)
{
    if(!CanSpawnNativeSniperMiasma41(b,row,x,y,big))return NativeMiasma41BirthResult::Rejected;
    auto* c=GetNativeContext(b);
    if(c->sourceMiasmaOrder41.size()<=30)return BirthSourceMiasma41(b,row,x,y,big?2:1);
    // Enumerable.OrderBy(distance).FirstOrDefault is stable at equal distances.
    // Use real birth order; full UIDs are never reconstructed by map/key sorting.
    uint32_t nearest=0;float best=(std::numeric_limits<float>::max)();
    for(auto uid:c->sourceMiasmaOrder41)if(auto* p=b->mProjectiles.DataArrayTryToGet(uid)){
        const float dx=(p->mPosX+20-x)/float(kFusionBasePixelsX),dy=(p->mPosY+20-y)/float(GetNativeFusionPixelsY(b));
        const float distance=float(std::sqrt(double(dx*dx+dy*dy)));
        if(distance<best){best=distance;nearest=uid;}}
    if(!nearest)return NativeMiasma41BirthResult::Rejected;
    auto& state=c->worldMiasmas41.at(nearest);state.range=state.range+.1f;state.damageMultiplier=state.damageMultiplier+.1f;
    return NativeMiasma41BirthResult::StrengthenedExisting;
}
bool UpdateNativeWorld269Miasma41(Projectile* p)
{
    if(!IsNativeWorld269Miasma41(p))return false;if(!Playing(p)||p->mDead)return true;
    auto* b=p->mBoard;auto* app=p->mApp;auto* c=GetNativeContext(b);const auto uid=b->mProjectiles.DataArrayGetID(p);
    const uint64_t serial=GetNativeContextLifetimeSerial41(b);const auto epoch=c->epoch;
    const auto current=[&](){return app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch&&!GetNativeContext(b)->adventureTeardown;};
    const auto owner=[&]()->Projectile*{if(!current())return nullptr;auto* q=b->mProjectiles.DataArrayTryToGet(uid);const auto* s=GetNativeWorld269Miasma41(q);return q&&!q->mDead&&s&&s->instanceToken==uid?q:nullptr;};
    auto state=c->worldMiasmas41.at(uid);state.ageTicks=p->mProjectileAge;
    NativeWorld269Miasma41State next;bool due=false;if(!TryBeginFusionMiasma41Step(state,.01f,true,next,due))return true;
    c->worldMiasmas41.at(uid)=next;
    if(due)
    {
        int weight=0;Plant* plant=nullptr;while(b->IteratePlants(plant))if(!plant->mDead&&plant->mIsOnBoard&&plant->mRow==p->mRow)if(const auto* d=GetNativePlantData(plant))weight+=FusionMiasma41PlantWeight(d->kind);
        struct Victim {uint32_t uid,token;uint16_t netId;};std::vector<Victim> victims;
        Zombie* z=nullptr;const float x=p->mPosX+20,y=p->mPosY+20;const auto gas=next;
        while(b->IterateZombies(z))
        {
            const auto* d=GetNativeSourceZombieData(z);
            if(z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||(!gas.mode&&z->mRow!=p->mRow)||!FusionMiasma41StatusAllowed(GetNativeFusionZombieStatus(z)))continue;
            std::array<MiasmaPoint41,8> points;uint8_t count=0;bool enabled=false;
            const bool geometry=gas.mode||FusionUsesSource41Zombie(d->kind)?
                c->zombieVisuals&&c->zombieVisuals->MiasmaRootCollider41(z,points,count,enabled,true):
                QueryNativeMiasmaRootCollider41(z,points,count,enabled);
            if(!geometry||!enabled)continue;
            for(unsigned i=0;i<count;++i){points[i].x=(points[i].x-x)/kFusionBasePixelsX;points[i].y=(points[i].y-y)/GetNativeFusionPixelsY(b);}
            bool hit=false;if(TryMiasmaCirclePolygon41(0,0,gas.range,{points.data(),count},hit)&&hit)
                victims.push_back({b->mZombies.DataArrayGetID(z),d->instanceToken,z->mNetId});
        }
        for(const auto victim:victims)
        {
            if(!(p=owner()))return true;
            const auto target=[&]()->Zombie*{if(!current())return nullptr;auto* q=b->mZombies.DataArrayTryToGet(victim.uid);const auto* d=GetNativeSourceZombieData(q);
                return q&&d&&d->instanceToken==victim.token&&q->mNetId==victim.netId?q:nullptr;};
            z=target();if(!z||z->mDead)continue;
            const auto* d=GetNativeSourceZombieData(z);if(d->kind==244)return true; // Actual whole-Update early return.
            if(!gas.mode){
                if(!AddNativePoisonLevel41(z))return true;
                if(weight>0)z->TakeDamage(weight*20,1U); // Existing native bridge: actual Shieldless4, report-1; preserves legacy.
            }else{
                if(!SetNativePoison41(z,10.f))return true;
                if(!current())return true;z=target();if(!z)return true;
                if(GetNativePoisonLevel(z)<=0){if(!ApplyNativeSourceTypedDamage41(z,4,300,1329,false))return true;}
                else if(!DamageNativeSourcePoison41(z,GetNativeContext(b)->worldMiasmas41.at(uid).damageMultiplier))return true;
                // The synchronous source body continues after its own typed hit,
                // including a retired-but-still-allocated recipient generation.
                if(!current())return true;z=target();if(!z)continue;
                d=GetNativeSourceZombieData(z);
                if(d->beforeDying||d->health<=0){
                    float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return true;
                    if(SpawnNativeSniperMiasma41(b,z->mRow,zx,zy,gas.mode==2)==NativeMiasma41BirthResult::Rejected)return true;
                    if(!current())return true;z=target();if(!z)continue;
                    auto* currentData=GetNativeSourceZombieData(z);if(currentData->health>0){currentData->health=0;z->mBodyHealth=0;}
                }
            }
        }
    }
    if(!(p=owner()))return true;c=GetNativeContext(b);state=c->worldMiasmas41.at(uid);
    // Source moves before advancing lifeTimer, including the final Destroy tick.
    p->mPosX+=state.directionX*(.01f*.2f)*float(kFusionBasePixelsX);
    p->mPosY-=state.directionY*(.01f*.2f)*float(GetNativeFusionPixelsY(b));
    p->mShadowY=p->mPosY+20;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
    bool retire=false;if(!TryFinishFusionMiasma41Step(state,.01f,true,false,next,retire))return true;
    c->worldMiasmas41.at(uid)=next;
    if(retire){RetireNativeMiasma41Presentation(p);p->Die();return true;}
    return true;
}
