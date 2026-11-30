// Included inside FusionNativeZombies.cpp's existing private controller namespace.
bool ElephantLand41(int s)
{switch(s){case 3:case 7:case 9:case 10:case 12:case 13:case 16:case 20:case 21:case 23:case 24:case 44:return false;default:return s>=0;}}
bool ElephantCircle41(Zombie* q,float x,float y,float radius,bool& hit)
{
    hit=false;std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool enabled=false;
    if(!QueryNativeMiasmaRootCollider41(q,points,count,enabled))return false;if(!enabled)return true;
    for(unsigned i=0;i<count;++i){points[i].x=float((points[i].x-x)/kFusionBasePixelsX);points[i].y=float((points[i].y-y)/GetNativeFusionPixelsY(q->mBoard));}
    return TryMiasmaCirclePolygon41(0,0,radius,{points.data(),count},hit);
}
struct ElephantVictim41 {uint32_t uid;uint16_t id;bool plant;};
bool ElephantKnockVictims41(Zombie* z,float x,float y,std::vector<ElephantVictim41>& knock,std::vector<ElephantVictim41>& area)
{
    const auto kind=GetNativeSourceZombieData(z)->kind;auto* b=z->mBoard;
    if(z->mMindControlled)return true;
    Zombie* q=nullptr;
    while(b->IterateZombies(q))
    {
        const auto* d=GetNativeSourceZombieData(q);if(!d||q->mDead||!ElephantLand41(GetNativeFusionZombieStatus(q)))continue;
        bool hit=false;
        if(d->collisionLayer41==MiasmaSourceLayer41::Zombie&&q->mRow==z->mRow&&!SourceChomper41Gargantuar(d->kind))
        {if(!ElephantCircle41(q,x,y,kind==88?1.f:1.5f,hit))return false;if(hit)knock.push_back({b->mZombies.DataArrayGetID(q),q->mNetId,false});}
        if(kind==338&&d->collisionLayer41==MiasmaSourceLayer41::Plant&&std::abs(q->mRow-z->mRow)<2)
        {if(!ElephantCircle41(q,x,y,2,hit))return false;if(hit){if(!CanApplyNativeSourceTypedDamage41(q,1,7200,268,false))return false;area.push_back({b->mZombies.DataArrayGetID(q),q->mNetId,false});}}
    }
    if(kind!=338)return true;
    Plant* p=nullptr;
    while(b->IteratePlants(p))
    {
        uint32_t tags=0;if(p->mDead||!p->mIsOnBoard||std::abs(p->mRow-z->mRow)>=2||!NativeSourcePlantColliderEnabled(p)||!TryGetNativeSourcePlantTags41(p,tags)||(tags&1))continue;
        const auto rect=p->GetPlantRect();
        if(FusionFireCircleTouchesRect(x,y,2,rect.mX,rect.mY,rect.mWidth,rect.mHeight))area.push_back({b->mPlants.DataArrayGetID(p),p->mNetId,true});
    }
    return true;
}
bool UpdateSourceElephant41(Zombie* z,NativeSourceZombieData& data)
{
    if(!HostPlaying(z))return true;
    if(!FlatLive(z)){ClearTarget(z,data);return true;}
    auto* body=Body(z);auto* cursor=Cursor(z);if(!body||!cursor)return true;
    auto& state=GetNativeContext(z->mBoard)->nextZombies343[data.instanceToken];
    if(data.targetEntity==NativeZombieTargetEntity::None)
    {state.elephantAttack241=false;if(!EatingBlocked(z))Acquire(z,data);return true;}
    if(!LockedPlant(z,data)&&!LockedZombie(z,data)){ClearTarget(z,data);state.elephantAttack241=false;return true;}
    const bool slow=data.kind==88||state.elephantAttack241;
    const float duration=slow?2.15f:.6666667f,event=slow?1.5166667f:.41666666f;
    FusionZombieClipPosition current;if(!ReadPosition(body,duration,current))return true;
    const bool fired=cursor->attackValid&&cursor->attackFrameStart==body->mFrameStart&&
        (uint64_t(current.loop)+(current.seconds>=event)>uint64_t(cursor->attack.loop)+(cursor->attack.seconds>=event));
    cursor->attack=current;cursor->attackFrameStart=body->mFrameStart;cursor->attackValid=true;
    if(!EatingBlocked(z)&&fired)
    {
        auto* b=z->mBoard;auto* app=z->mApp;const auto uid=b->mZombies.DataArrayGetID(z),token=data.instanceToken;
        const auto id=z->mNetId;const auto epoch=GetNativeContext(b)->epoch;const auto serial=GetNativeContextLifetimeSerial41(b);
        const auto kind=data.kind;const int raw=FindFusionZombieProfile(kind)->biteDamage;
        auto refresh=[&]() -> Zombie* {if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||GetNativeContext(b)->epoch!=epoch)return nullptr;auto* p=b->mZombies.DataArrayTryToGet(uid);const auto* d=GetNativeSourceZombieData(p);return p&&!p->mDead&&p->mNetId==id&&d&&d->instanceToken==token?p:nullptr;};
        float x=0,y=0;std::vector<ElephantVictim41> knock,area;
        if(slow&&(!GetNativeSourceZombie269NodePoint(z,"head",x,y)||!ElephantKnockVictims41(z,x,y,knock,area)))return true;
        if(auto* p=LockedPlant(z,data))
        {
            const auto puid=b->mPlants.DataArrayGetID(p);const auto pid=p->mNetId;
            if(slow)
            {
                // Exact inherited Zombie.CrashEntity705540 (not Garg.CrashPlant).
                bool cal=false,nut=false;int level=0;if(!GetNativeSpecialZombie269PlantTraits(p,cal,nut,level))return true;
                const auto* pd=GetNativePlantData(p);if(!pd)return true;
                if(pd->kind==1048)
                {Plant* cover=nullptr;while(b->IteratePlants(cover))if(!cover->mDead&&cover->mPlantCol==p->mPlantCol&&cover->mRow==p->mRow&&GetNativePlantData(cover)&&GetNativePlantData(cover)->kind==1464)return true;}
                if(!cal)
                {
                    const uint16_t uncrashable[]={39,234,308,309,310,903,913,921,925,945,951,960,980,997,1151,1258,1259,1264,1266,1402,5002};
                    const bool hard=std::find(std::begin(uncrashable),std::end(uncrashable),pd->kind)!=std::end(uncrashable)||
                        (pd->sourceDamage41.jigsawMask&(1u<<7))||NativeSource41PotBlocksCrush(p);
                    // Default KillByCaltrop slot81 is RET for this family.
                    const uint32_t wrapped=uint32_t(data.sourceLevel41)*500u;
                    const int crashDamage=(wrapped&0x80000000u)?int(int64_t(wrapped)-0x100000000LL):int(wrapped);
                    if(hard||pd->kind==935||(nut&&level>=3))ApplyNativeSourcePlantDamage(p,crashDamage,20);
                    else if(!ApplyNativeSourcePlantCrashed366(p,z))return true;
                }
            }
            else ApplyNativeSourcePlantDamage(p,raw,4);
            if(!(z=refresh()))return true;
            if(auto* q=b->mPlants.DataArrayTryToGet(puid);q&&!q->mDead&&q->mNetId==pid)q->mEatenFlashCountdown=25;
        }
        else if(auto* q=LockedZombie(z,data))
        {if(!CanApplyNativeSourceTypedDamage41(q,slow?1:4,raw,slow?268:-1,false)||!ApplyNativeSourceTypedDamage41(q,slow?1:4,raw,slow?268:-1,false))return true;if(!(z=refresh()))return true;}
        else{ClearTarget(z,data);return true;}
        app->PlayFoley(FOLEY_CHOMP);
        for(const auto& v:knock)
        {if(auto* q=b->mZombies.DataArrayTryToGet(v.uid);q&&!q->mDead&&q->mNetId==v.id)ApplyNativeSourceRealKnockBack41(q,kind==88?-.2f:-1.f);if(!(z=refresh()))return true;}
        for(const auto& v:area)
        {
            if(v.plant){auto* p=b->mPlants.DataArrayTryToGet(v.uid);if(p&&!p->mDead&&p->mNetId==v.id)ApplyNativeSourcePlantDamage(p,raw/3,0);}
            else{auto* q=b->mZombies.DataArrayTryToGet(v.uid);if(q&&!q->mDead&&q->mNetId==v.id)ApplyNativeSourceTypedDamage41(q,1,raw,268,false);}
            if(!(z=refresh()))return true;
        }
        auto* d=GetNativeSourceZombieData(z);if(!d)return true;
        if(!slow&&(kind==254||kind==337||kind==338))
        {
            // Actual postincrement compares OLD value10/3, hence11th/4th bite.
            if(++state.elephantBites41==(kind==338?4:11))
            {state.elephantBites41=0;state.elephantAttack241=true;z->PlayZombieReanim("anim_eat2",REANIM_PLAY_ONCE_AND_HOLD,0,0);cursor->attackValid=false;UpdateNativeSourceZombieAnimation(z);return true;}
        }
        if(!LockedPlant(z,*d)&&!LockedZombie(z,*d)){ClearTarget(z,*d);return true;}
    }
    if(state.elephantAttack241&&body->mLoopCount>0)
    {state.elephantAttack241=false;z->PlayZombieReanim("anim_eat",REANIM_LOOP,0,0);cursor->attackValid=false;UpdateNativeSourceZombieAnimation(z);}
    return true;
}
