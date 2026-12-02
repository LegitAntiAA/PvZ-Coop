// Own SniperCattail methods and HeadShot.MoveNext, not SniperPea behavior.
struct SourceCattailStreamWorld41 {
    LawnApp* app;Board* board;uint64_t serial;uint32_t epoch;
    explicit SourceCattailStreamWorld41(Board* b):app(b->mApp),board(b),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch){}
    bool Same()const {const auto*c=app->mBoard==board&&GetNativeContextLifetimeSerial41(board)==serial?GetNativeContext(board):nullptr;return c&&c->epoch==epoch;}
    Plant* Owner(const SourceDelayedAction41& a)const {
        if(!Same())return nullptr;auto*p=board->mPlants.DataArrayTryToGet(a.ownerFullUid);const auto*d=GetNativePlantData(p);
        return p&&!p->mDead&&p->mApp==app&&p->mBoard==board&&p->mNetId==a.ownerNetId&&d&&d->instanceToken==a.ownerToken&&d->kind==1478?p:nullptr;
    }
    Zombie* Target(const SourceDelayedAction41& a)const {
        if(!Same())return nullptr;auto*z=board->mZombies.DataArrayTryToGet(a.targetFullUid);const auto*d=GetNativeSourceZombieData(z);
        return z&&z->mApp==app&&z->mBoard==board&&z->mNetId==a.targetNetId&&d&&d->instanceToken==a.targetToken&&d->kind==a.targetKind?z:nullptr;
    }
};
bool SourceSniperCattailCheck41(Zombie* z,float& x,float& y)
{
    const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||z->mMindControlled||d->beforeDying||GetNativeFusionZombieHealth(z)<=0)return false;
    const int status=GetNativeFusionZombieStatus(z);if(status==1||status==12)return false;
    // Virtual slot17 is get_Alive. Own CheckZombie then tests actual col.enabled.
    bool enabled=false;return QueryNativeSourceZombieColCenter41(z,x,y,enabled)&&enabled;
}
Zombie* SourceSniperCattailNearest41(Plant* p,float& centerX,float& centerY)
{
    float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return nullptr;
    std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;
    Zombie* best=nullptr;float nearest=(std::numeric_limits<float>::max)();
    for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);float cx=0,cy=0,axisX=0,axisY=0;
        if(!SourceSniperCattailCheck41(z,cx,cy)||!GetNativeSourceZombie269NodePoint(z,"Shadow",axisX,axisY))continue;
        const float dx=(axisX-x)/kFusionBasePixelsX,dy=(axisY-y)/float(GetNativeFusionPixelsY(p->mBoard));
        const float distance=std::sqrt(dx*dx+dy*dy);
        if(distance<nearest){nearest=distance;best=z;centerX=cx;centerY=cy;}}
    return best;
}
void SourceSniperCattailCrosshair41(Plant* p)
{
    float x=0,y=0;auto*z=SourceSniperCattailNearest41(p,x,y);auto&s=GetNativePlantData(p)->sourceSniper41;
    s.crosshair=z!=nullptr;s.angleDegrees=0;
    if(z){s.crosshairX=x;s.crosshairY=y;s.crosshairOrder=Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,z->mRow,0);}
}
void SourceSniperCattailContinue41(Board* b,SourceDelayedAction41 action)
{
    SourceCattailStreamWorld41 world(b);auto*p=world.Owner(action);if(!p)return;
    auto*z=world.Target(action);float x=0,y=0;
    if(!SourceSniperCattailCheck41(z,x,y)){GetNativePlantData(p)->batchMode=0;return;}
    auto*d=GetNativePlantData(p);
    // Delay is canceled by actual destruction, not Active/held/asleep. The
    // canonical live attribute remains readable while the owner is off board.
    if(!NativePlantSourceAttack41Valid(*d)||d->sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly)return;
    const int raw=d->sourceAttack41.damage;
    action.ordinal=std::bit_cast<int32_t>(std::bit_cast<uint32_t>(action.ordinal)+1u);
    const int32_t degrees=std::bit_cast<int32_t>(std::bit_cast<uint32_t>(action.ordinal)*10u);
    const float angle=float(degrees)*float(pi/180.);
    const float shotX=x+2.f*std::cos(angle)*kFusionBasePixelsX;
    const float shotY=y-2.f*std::sin(angle)*float(GetNativeFusionPixelsY(b));
    auto*bullet=CreateNativeSourceTrack41(p,253,z->mRow,raw,shotX,shotY,0,3);
    if(!bullet||!world.Same())return;
    if(!(z=world.Target(action))||!(p=world.Owner(action)))return;
    bullet->mTargetZombieID=b->ZombieGetID(z);
    action.kind=SourceDelayedAction41Kind::SniperCattailStream;action.remaining=.05f;action.initialNativeTick=b->mMainCounter;
    GetNativeContext(b)->sourceDelayedActions41.push_back(action);
}
void SourceSniperCattailShoot41(Plant* p)
{
    float x=0,y=0;auto*z=SourceSniperCattailNearest41(p,x,y);if(!z)return;
    const auto*d=GetNativePlantData(p);const auto*zd=GetNativeSourceZombieData(z);if(!zd)return;
    int damage=0;if(!GetNativeSourceAttackDamage41(p,damage))return;
    const int count=d->sourceSniper41.shots+1;const bool critical=count>=6;
    const int raw=critical?1000000:damage,type=critical?14:4;
    if(!CanApplyNativeSourceTypedDamage41(z,type,raw,1478,false))return;
    SourceDelayedAction41 action;action.kind=SourceDelayedAction41Kind::SniperCattailStream;
    action.epoch=GetNativeContext(p->mBoard)->epoch;action.ownerFullUid=p->mBoard->mPlants.DataArrayGetID(p);action.ownerToken=d->instanceToken;action.ownerNetId=p->mNetId;
    action.targetFullUid=p->mBoard->mZombies.DataArrayGetID(z);action.targetToken=zd->instanceToken;action.targetNetId=z->mNetId;action.targetKind=zd->kind;
    SourceCattailStreamWorld41 world(p->mBoard);GetNativePlantData(p)->sourceSniper41.shots=critical?0:count;
    (void)ApplyNativeSourceTypedDamage41(z,type,raw,1478,false);
    if(!(p=world.Owner(action)))return;
    // Actual25 is PlantStatus.Raised. Only critical shots start HeadShot while
    // Default; ordinary inherited shooting remains available during the stream.
    if(critical&&GetNativePlantData(p)->batchMode==0){GetNativePlantData(p)->batchMode=25;SourceSniperCattailContinue41(world.board,action);}
    if((p=world.Owner(action)))LawnNet::NetPlaySourceSound284(p->mApp,40,.3f,1.f);
}
bool UpdateSourceSniperCattail41(Plant* p)
{
    if(!Live(p)||!SourceSniperBindings41(p))return true;
    auto*d=GetNativePlantData(p);if(!d->sourceSniper41.ready)return true;
    const bool active=!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;
    NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
    if(!(p->mBoard->mMainCounter&1)){
        bool direct=false;if(!TryBeginSourceShooterFixed41(d->sourceSniper41.parent,.02f,active,direct))return true;
        if(direct){SourceSniperShoot41(p,false);p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);}
        if(!TryFinishSourceShooterFixed41(d->sourceSniper41.parent,.02f,active))return true;
        if(!p->mBoard->ZombieTryToGet(p->mTargetZombieID))if(auto*z=FindNativeSourceCattail41Target(p))p->mTargetZombieID=p->mBoard->ZombieGetID(z);
    }
    if(!StepNativeSourceAttack41(p,.01f,1.f,false))return true;
    d=GetNativePlantData(p);auto&s=d->sourceSniper41;
    if(active){s.countdown=s.countdown-.01f*GetNativeSourceAttackSpeedFactor41(p);
        if(s.countdown<0){s.countdown=1.5f*RandRangeFloat(.95f,1.05f);
            if(FindNativeSourceCattail41Target(p)||NativeGoldMagnet269CanTrigger(p))
                if(!TrySetSourceAttackTimelineInputs41(d->sourceAttack41,true,false))return true;}}
    SourceSniperCattailCrosshair41(p);
    if(active)(void)AdvanceSourceSniperTimeline41(p,.01f);
    return true;
}
