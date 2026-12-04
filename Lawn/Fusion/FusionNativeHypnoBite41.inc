void ResumeNativeSourceUltimateGatling927_41(Board*,const SourceDelayedAction41&);
void ResumeNativeSourceUltimateGloom910_41(Board*,const SourceDelayedAction41&);
void ResumeNativeSourceHolyStar311Award41(Board*,const SourceDelayedAction41&);
void ResumeNativeSourceGoldTorch932Row41(Board*,const SourceDelayedAction41&);
void ResumeNativeSourceThreePeaterLeafExtra41(Board*,const SourceDelayedAction41&);
void ResumeNativeSourceMagma991_41(Board*,const SourceDelayedAction41&);
void ResumeNativeSourceKelpMine1232_41(Board*,const SourceDelayedAction41&);
void ResumeNativeSourceFumeChomper1458_41(Board*,const SourceDelayedAction41&);
// Actual StarHypno/MoneyHypnoShroom callbacks. Included by NativeHypno269.cpp.
void ResumeNativeSourceTowerSun41(Board*,const SourceDelayedAction41&);
void ResumeNativeSourceSniperCattail41(Board*,const SourceDelayedAction41&);
void ResumeNativeSourceGloomGatling41(Board*,const SourceDelayedAction41&);
void ResumeNativeSourceSPThree41(Board*,const SourceDelayedAction41&);
void ResumeNativeSourcePotatoMineRise41(Board*,const SourceDelayedAction41&);
void ResumeNativeSourceIceMine1401_41(Board*,const SourceDelayedAction41&);
void ResumeNativeSourceSunPuff209_41(Board*,const SourceDelayedAction41&);
void ResumeNativeSourceUltimateChomper41(Board*,const SourceDelayedAction41&);
namespace {
struct HypnoBiteWorld41 {
    LawnApp* app=nullptr;Board* board=nullptr;uint64_t serial=0;uint32_t epoch=0;
    explicit HypnoBiteWorld41(Board* b):app(b?b->mApp:nullptr),board(b),
        serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)?GetNativeContext(b)->epoch:0){}
    bool Current()const
    {
        if(!app||app->mBoard!=board||!serial||GetNativeContextLifetimeSerial41(board)!=serial)return false;
        const auto* context=GetNativeContext(board);return context&&context->epoch==epoch;
    }
};
bool HypnoBitePlaying41(const Board* board)
{
    const auto* context=GetNativeContext(board);
    return board&&board->mApp&&board->mApp->mBoard==board&&!board->mApp->NetIsClient()&&
        !board->mPaused&&board->mApp->mGameScene==SCENE_PLAYING&&
        NativeSourcePlantDamage41WorldSupported(board)&&context&&context->lifetimeSerial&&
        context->sourceCampaign41Enabled&&FusionCampaign41OrdinaryActorMode(context->sourceCampaign41Key.mode)&&
        context->adventure.enabled&&!context->adventureTeardown;
}
Plant* HypnoBiteAllocatedPlant41(const NativePlant41Key& key)
{
    NativePlant41Facts facts;if(!TryReadNativePlant41(key,facts))return nullptr;
    return key.board->mPlants.DataArrayTryToGet(key.fullUid);
}
Zombie* HypnoBiteZombie41(const HypnoBiteWorld41& world,const SourceDelayedAction41& action)
{
    if(!world.Current())return nullptr;
    auto* zombie=world.board->mZombies.DataArrayTryToGet(action.targetFullUid);
    const auto* data=GetNativeSourceZombieData(zombie);
    return zombie&&zombie->mApp==world.app&&zombie->mBoard==world.board&&
        zombie->mNetId==action.targetNetId&&data&&data->instanceToken==action.targetToken&&
        data->kind==action.targetKind?zombie:nullptr;
}
bool HypnoBiteCapture41(Zombie* zombie,Plant* plant,NativePlant41Key& key,SourceDelayedAction41& target)
{
    if(!zombie||!plant||zombie->mBoard!=plant->mBoard||zombie->mApp!=plant->mApp||
        !HypnoBitePlaying41(plant->mBoard)||zombie->mNetGhost||plant->mNetGhost||
        zombie->mDead||plant->mDead||!plant->mIsOnBoard||zombie->mMindControlled||
        zombie->mBodyHealth<=0||plant->mPlantHealth<=0||zombie->mRow!=plant->mRow||
        !TryBindNativePlant41(plant,key))return false;
    const auto* pd=GetNativePlantData(plant);const auto* zd=GetNativeSourceZombieData(zombie);
    if(!pd||!zd||!FusionUsesSource41Zombie(zd->kind)||!pd->sourceTagsReady41||
        !NativePlantSourceTags41Valid(*pd)||!pd->sourceDamage41.ready||!NativePlantSourceDamage41Valid(*pd)||
        FusionZombieControlPolicy41(zd->kind,FusionControlOperation41::SetMindControl)==FusionControlVirtual41::Held)return false;
    target.epoch=key.epoch;target.targetFullUid=key.board->mZombies.DataArrayGetID(zombie);
    target.targetToken=zd->instanceToken;target.targetKind=zd->kind;target.targetNetId=zombie->mNetId;
    return target.targetFullUid&&target.targetToken&&target.targetNetId&&
        HypnoBiteZombie41(HypnoBiteWorld41(key.board),target)==zombie;
}
bool HypnoBiteCellMoneyPoint41(Board* board,int column,int row,float& x,float& y)
{
    if(!board||!board->IsValidGridCell(column,row))return false;
    // CreateItem.SetCoin default position: Mouse.GetBoxXFromColumn,
    // Mouse.GetLandY(sourceX,row)+1. Native GridToPixelY is the row's top.
    x=float(board->GetCellCenterX(column,row));
    const float top=board->StageHasRoof()?GetNativeFusionRoofRowY350(board,x,row):float(board->GridToPixelY(column,row));
    y=top+50.f-float(GetNativeFusionPixelsY(board));
    return std::isfinite(x)&&std::isfinite(y);
}
bool HypnoBiteCapturedDamage41(const NativePlant41Key& key,int& damage)
{
    auto* plant=HypnoBiteAllocatedPlant41(key);const auto* data=GetNativePlantData(plant);
    if(!data||!NativePlantSourceAttack41Valid(*data)||data->sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly)return false;
    damage=data->sourceAttack41.damage;return damage>=0;
}
void HypnoBiteRunDelayed41(const HypnoBiteWorld41& world,const SourceDelayedAction41& action)
{
    auto* zombie=HypnoBiteZombie41(world,action);if(!zombie)return;
    float x=0,y=0;bool enabled=false;
    if(!QueryNativeSourceZombieColCenter41(zombie,x,y,enabled)||!enabled||!world.Current())return;
    // Read the CURRENT row and collider bounds in every callback. Neither
    // health, status nor present MC/team is a source predicate here.
    zombie=HypnoBiteZombie41(world,action);if(!zombie)return;
    const int row=zombie->mRow;
    if(row<0||row>=GetNativeFusionRowCount(world.board)||
        world.board->mProjectiles.mMaxSize-world.board->mProjectiles.mSize<5)return;
    (void)EmitNativeSourceHypnoStars41(world.board,row,Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),
        x,y,action.capturedDamage,action.index);
}
bool HypnoBiteMoneyPool41(Board* board,int row,float shadowX,std::vector<uint16_t>& candidates,bool& selectionFallback)
{
    const auto* context=GetNativeContext(board);if(!context)return false;
    const auto& scheduler=context->adventureScheduler;
    // Source InitZombieList has an empty wave0 sentinel. Native scheduler
    // deliberately stores wave1 at index0. Preserve entries and duplicates.
    if(scheduler.wave>0&&size_t(scheduler.wave)<=scheduler.waves.size())
        for(auto kind:scheduler.waves[size_t(scheduler.wave-1)])
            if(SourceMoneyHypno41Candidate(kind))candidates.push_back(kind);
    selectionFallback=candidates.empty();
    if(selectionFallback)candidates.push_back(4); // Actual source selection catch.
    // Native missing resources/capacity are not the source catch and never
    // replace a selected kind with4. Validate every possible factory first.
    std::vector<uint16_t> checked;
    for(auto kind:candidates)
    {
        if(std::find(checked.begin(),checked.end(),kind)!=checked.end())continue;
        checked.push_back(kind);const uint16_t one[]={kind};
        NativeSourceZombieSpawnRequest request;request.kind=kind;request.row=row;request.positioned=true;request.shadowX=shadowX;request.friendly=true;
        if(!FusionUsesSource41Zombie(kind)||!CanAllocateNativeSourceZombieBatch280(board,one)||!CanSpawnNativeSourceZombie(board,request))return false;
    }
    return true;
}
}
bool NativeSourceHypnoBite41OwnsReaction(const Plant* plant)
{
    const auto* data=GetNativePlantData(plant);
    return data&&SourceHypnoBite41Kind(data->kind)&&FusionUsesSource41Plant(data->kind);
}
bool InitializeNativeSourceHypnoBite41(Plant* plant)
{
    if(!NativeSourceHypnoBite41OwnsReaction(plant))return false;
    auto* data=GetNativePlantData(plant);
    plant->mLaunchCounter=plant->mLaunchRate=plant->mShootingCounter=plant->mDoSpecialCountdown=plant->mStateCountdown=0;
    plant->mState=STATE_NOTREADY;plant->SetSleeping(false);plant->mWakeUpCounter=0;plant->mSubclass=SUBCLASS_NORMAL;
    if(plant->mNetGhost||plant->mApp->NetIsClient())return true;
    if(!NativeSourcePlantDamage41WorldSupported(plant->mBoard))return false;
    data->animationSpeed=RandRangeFloat(.9f,1.1f);data->idleSeconds=0;data->shootSeconds=-1;
    if(data->kind==1365)
        return InitializeNativeSourceAttack41(plant,SourcePlantAttack41Policy::DamageOnly,0)&&EnsureNativeProjectileVisuals(plant->mBoard,39);
    return EnsureNativeNpc41Effect(plant->mBoard,11)&&LawnNet::NetSourceSound284Ready(plant->mApp,66);
}
bool UpdateNativeSourceHypnoBite41(Plant* plant)
{
    if(!NativeSourceHypnoBite41OwnsReaction(plant))return false;
    if(!plant->mDead&&!plant->mNetGhost&&HypnoBitePlaying41(plant->mBoard))GetNativePlantData(plant)->idleSeconds+=.01f;
    return true;
}
NativeSourceEatResult41 ApplyNativeSourceHypnoBite41(Zombie* zombie,Plant* plant)
{
    if(!NativeSourceHypnoBite41OwnsReaction(plant))return NativeSourceEatResult41::Unbound;
    NativePlant41Key key;SourceDelayedAction41 target;
    if(!HypnoBiteCapture41(zombie,plant,key,target))return NativeSourceEatResult41::SkipBite;
    HypnoBiteWorld41 world(key.board);
    if(key.kind==1365)
    {
        int attack=0;
        if(!GetNativeSourceAttackDamage41(plant,attack)||!EnsureNativeProjectileVisuals(key.board,39))return NativeSourceEatResult41::SkipBite;
        auto* context=GetNativeContext(key.board);
        context->sourceDelayedActions41.reserve(context->sourceDelayedActions41.size()+60);
        plant->Die(); // StarHypno: Die0 BEFORE victim virtual SetMindControl.
        if(!world.Current())return NativeSourceEatResult41::ActorsRetired;
        zombie=HypnoBiteZombie41(world,target);
        if(zombie&&NativeSource41ControlAllowed(zombie,FusionControlOperation41::SetMindControl))zombie->StartMindControlled();
        if(!world.Current()||!HypnoBiteCapturedDamage41(key,attack))return NativeSourceEatResult41::ActorsRetired;
        context=GetNativeContext(key.board);
        target.capturedDamage=attack;target.initialNativeTick=key.board->mMainCounter;
        for(uint8_t i=0;i<60;++i){target.index=i;target.remaining=float(i)*.1f;context->sourceDelayedActions41.push_back(target);}
        return NativeSourceEatResult41::ActorsRetired;
    }
    float x=0,y=0;
    if(key.board->mCoins.mSize>=key.board->mCoins.mMaxSize||
        !HypnoBiteCellMoneyPoint41(key.board,plant->mPlantCol,plant->mRow,x,y))return NativeSourceEatResult41::SkipBite;
    // MoneyHypno: victim virtualMC BEFORE ownDie0, then allocated owner tail.
    if(NativeSource41ControlAllowed(zombie,FusionControlOperation41::SetMindControl))zombie->StartMindControlled();
    if(!(plant=HypnoBiteAllocatedPlant41(key)))return NativeSourceEatResult41::ActorsRetired;
    plant->Die();
    NativePlant41Facts facts;
    if(TryReadNativePlant41(key,facts)&&HypnoBiteCellMoneyPoint41(key.board,facts.column,facts.row,x,y))
        (void)EmitNativeMoneyItem(key.board,x,y,SourceHypnoBite41MoneyItem(key.kind));
    return NativeSourceEatResult41::ActorsRetired;
}
bool TryNativeSourceMoneyHypnoSkill41(Plant* plant)
{
    const auto* data=GetNativePlantData(plant);
    if(!data||!SourceMoneyHypno41Kind(data->kind)||!FusionUsesSource41Plant(data->kind)||plant->mDead||plant->mNetGhost||
        !HypnoBitePlaying41(plant->mBoard)||!NativeSourcePlantFlashSkillReady41(plant))return false;
    NativePlant41Key key;if(!TryBindNativePlant41(plant,key))return false;
    HypnoBiteWorld41 world(key.board);float x=0,y=0;std::vector<uint16_t> candidates;bool selectionFallback=false;
    if(!GetNativeSourcePlantNodePoint(plant,"Shadow",x,y)||!EnsureNativeNpc41Effect(key.board,11)||
        !LawnNet::NetSourceSound284Ready(key.app,66)||!HypnoBiteMoneyPool41(key.board,plant->mRow,x,candidates,selectionFallback))return false;
    const int row=plant->mRow,order=plant->mRenderOrder;
    (void)SpawnNativeNpc41Effect(key.board,11,x,y-.6f*float(GetNativeFusionPixelsY(key.board)),order,true);
    if(!world.Current())return true;
    NativeSourceZombieSpawnRequest request;
    request.kind=selectionFallback?4:candidates[size_t(RandRangeInt(0,int(candidates.size()-1)))];request.row=row;
    request.positioned=true;request.shadowX=x;request.friendly=true;request.withEffect=false;
    if(!SpawnNativeSourceZombie(key.board,request))return false; // Never replace an unsupported selected kind.
    if(!(plant=HypnoBiteAllocatedPlant41(key)))return true;
    (void)RecoverNativeSourcePlantTyped41(plant,plant->mPlantMaxHealth,0);
    if(!(plant=HypnoBiteAllocatedPlant41(key)))return true;
    LawnNet::NetPlaySourceSound284(key.app,66,.5f,1.f);
    if((plant=HypnoBiteAllocatedPlant41(key))) (void)SetNativeSourcePlantFlashCountDown41(plant,2.f);
    return true;
}
void UpdateNativeSourceDelayedActions41(Board* board)
{
    if(!HypnoBitePlaying41(board))return;
    HypnoBiteWorld41 world(board);auto* context=GetNativeContext(board);
    size_t index=context->sourceDelayedActions41.size();
    while(index)
    {
        if(!world.Current())return;
        context=GetNativeContext(board);--index;
        if(index>=context->sourceDelayedActions41.size())return;
        auto action=context->sourceDelayedActions41[index];
        if(action.kind==SourceDelayedAction41Kind::BlackHoleTorch313Move41)continue; // PlayerLoop/App frame lane, including pause.
        if(action.initialNativeTick==board->mMainCounter)continue;
        if(action.epoch!=world.epoch||!SourceDelayedAction41Valid(action)){context->sourceDelayedActions41.erase(context->sourceDelayedActions41.begin()+index);continue;}
        if(action.kind==SourceDelayedAction41Kind::PaintingTrack210_41){if(uint32_t(board->mMainCounter)-uint32_t(action.initialNativeTick)<2500u)continue;action.remaining=0;}
        else if(action.kind==SourceDelayedAction41Kind::UltimateGloomSpores910_41){if(uint32_t(board->mMainCounter)-uint32_t(action.initialNativeTick)<50u)continue;action.remaining=0;}
        else if(action.kind==SourceDelayedAction41Kind::ThreeSquash1047Extra41){
            if(uint32_t(board->mMainCounter)-uint32_t(action.initialNativeTick)<20u)continue;action.remaining=0;
        }else if(action.kind==SourceDelayedAction41Kind::GoldThreeTorch932Row41){
            if(uint32_t(board->mMainCounter)-uint32_t(action.initialNativeTick)<50u)continue;action.remaining=0;
        }else if(action.kind==SourceDelayedAction41Kind::CornFume991Spring41){
            if(uint32_t(board->mMainCounter)-uint32_t(action.initialNativeTick)<150u)continue;action.remaining=0;
        }else if(action.kind==SourceDelayedAction41Kind::FumeChomper1458Attack41){
            if(uint32_t(board->mMainCounter)-uint32_t(action.initialNativeTick)<10u)continue;action.remaining=0;
        }else if(action.kind==SourceDelayedAction41Kind::UmbrellaFumeScan41||action.kind==SourceDelayedAction41Kind::UmbrellaFumeHit41){
            if(uint64_t(uint32_t(board->mMainCounter)-uint32_t(action.initialNativeTick))*10u<uint64_t(action.ordinal))continue;
            action.remaining=0;
        }else if(action.kind==SourceDelayedAction41Kind::KelpMineInvoke1232_41){
            if(uint32_t(board->mMainCounter)-uint32_t(action.initialNativeTick)<(action.index?100u:1u))continue;
            action.remaining=0;
        }else if(action.kind==SourceDelayedAction41Kind::IceMineAsync41){
            if(uint32_t(board->mMainCounter)-uint32_t(action.initialNativeTick)<(action.index?15u:50u))continue;
            action.remaining=0;
        }else if(action.kind==SourceDelayedAction41Kind::HugeNutMultiplier997_41||action.kind==SourceDelayedAction41Kind::SunPuff209Efficiency41){
            if(uint32_t(board->mMainCounter)-uint32_t(action.initialNativeTick)<300u)continue;
            action.remaining=0; // Actual scaled UniTask.Delay3000ms, native100Hz projection.
        }else if(action.kind==SourceDelayedAction41Kind::MelonNutTempShield41){
            if(uint32_t(board->mMainCounter)-uint32_t(action.initialNativeTick)<(action.index?50u:1u))continue;
            action.remaining=0; // Actual yield-null, then WaitForSeconds(.5), on the existing native clock.
        }else if(action.kind==SourceDelayedAction41Kind::SniperGatling309Burst){
            if(uint32_t(board->mMainCounter)-uint32_t(action.initialNativeTick)<(action.index==9?10u:5u))continue;
            action.remaining=0; // Actual Delay50/100ms projected onto existing100Hz tick.
        }else if(action.kind==SourceDelayedAction41Kind::AllPeater1347Extra||action.kind==SourceDelayedAction41Kind::Shield43Intro){
            if(uint32_t(board->mMainCounter)-uint32_t(action.initialNativeTick)<(action.kind==SourceDelayedAction41Kind::Shield43Intro?150u:20u))continue;
            action.remaining=0; // Actual source Delay1500ms / Invoke(.2), native100Hz projection.
        }else if(action.kind==SourceDelayedAction41Kind::ThreeGatling1271Extra){
            if(uint32_t(board->mMainCounter)-uint32_t(action.initialNativeTick)<20)continue;
            action.remaining=0; // Native100Hz projection of actual Invoke(.2), no extra ticking clock.
        }else action.remaining-=.01f;
        if(action.remaining>0){context->sourceDelayedActions41[index]=action;continue;}
        // Remove before arbitrary factory callbacks, retaining no vector/data
        // reference across them. Newly appended clips stay beyond this index.
        context->sourceDelayedActions41.erase(context->sourceDelayedActions41.begin()+index);
        if(action.kind==SourceDelayedAction41Kind::PaintingTrack210_41)ResumeNativeSourcePaintingTrack210_41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::UltimateGatling927_41)ResumeNativeSourceUltimateGatling927_41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::UltimateGloomSpores910_41)ResumeNativeSourceUltimateGloom910_41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::HolyStar311Award41)ResumeNativeSourceHolyStar311Award41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::GoldThreeTorch932Row41)ResumeNativeSourceGoldTorch932Row41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::ThreeSquash1047Extra41)ResumeNativeSourceThreePeaterLeafExtra41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::CornFume991Spring41)ResumeNativeSourceMagma991_41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::FumeChomper1458Attack41)ResumeNativeSourceFumeChomper1458_41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::KelpMineInvoke1232_41)ResumeNativeSourceKelpMine1232_41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::UltimateChomper903Wave41)ResumeNativeSourceUltimateChomper41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::SunPuff209Efficiency41)ResumeNativeSourceSunPuff209_41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::IceMineAsync41)ResumeNativeSourceIceMine1401_41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::HugeNutMultiplier997_41)ResumeNativeSourceHugeNut997_41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::MelonNutTempShield41)ResumeNativeSourceMelonNutShield41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::PotatoMineRiseOver41)ResumeNativeSourcePotatoMineRise41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::UmbrellaFumeScan41||action.kind==SourceDelayedAction41Kind::UmbrellaFumeHit41||action.kind==SourceDelayedAction41Kind::UmbrellaDoomFlight41)ResumeNativeSourceCornUmbrella41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::AllPeater1347Extra||action.kind==SourceDelayedAction41Kind::Shield43Intro)ResumeNativeSourceDirectTail8_41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::SniperGatling309Burst)ResumeNativeSourceSniperGatling309_41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::TowerMineRiseOver41||action.kind==SourceDelayedAction41Kind::TowerMineDelayDie41)ResumeNativeSourceTowerMine41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::TowerProduceSun41)ResumeNativeSourceTowerSun41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::ThreeGatling1271Extra)ResumeNativeSourceThreeGatling1271_41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::BambooDragon979Summon)ResumeNativeSourceBambooDragon979_41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::CherryGatling901Burst)ResumeNativeSourceCherryUltimate901_41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::SniperCattailStream)ResumeNativeSourceSniperCattail41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::SPThreeIntro||action.kind==SourceDelayedAction41Kind::SPThreeDeathVolley)ResumeNativeSourceSPThree41(board,action);
        else if(action.kind==SourceDelayedAction41Kind::GloomKeepOne)ResumeNativeSourceGloomGatling41(board,action);
        else HypnoBiteRunDelayed41(world,action);
    }
}
