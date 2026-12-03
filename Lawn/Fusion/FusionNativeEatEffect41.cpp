#include "FusionNativeTemporalWallNut41.h"
#include "FusionNativeZombies.h"
#include "FusionNativeEatEffect41.h"
#include "FusionNativeHypnoBite41.h"
#include "FusionNativePlacement.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionEatEffect41Rules.h"
#include "FusionNative.h"
#include "FusionNativeAction266.h"
#include "FusionNativeButter.h"
#include "FusionNativeCold.h"
#include "FusionNativeGarlic.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativePoison.h"
#include "FusionNativePortal41.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativePlacement.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../../LawnApp.h"
#include "../Net/NetCommon.h"
#include <cstdlib>
#include <cstring>

namespace LawnFusion
{
namespace
{
// This profile deliberately excludes IZ/Eve, validation-only worlds, Travel,
// and external managed-plugin writers. The source positive Plant.garlic
// writer belongs to EveManager.OnGameStart, entered through the IZ UI.
// No nineteen-bit PlantTag is an alias for that separate bool.
bool OrdinaryCampaign(Board* board)
{
    if(!board||!board->mApp||board->mApp->mBoard!=board||
       !NativeSourcePlantDamage41WorldSupported(board))return false;
    const auto* c=GetNativeContext(board);
    return c&&c->lifetimeSerial&&c->adventure.enabled&&!c->adventureTeardown&&
        c->sourceCampaign41Enabled&&FusionCampaign41OrdinaryActorMode(c->sourceCampaign41Key.mode)&&
        FindFusionCampaign41(c->sourceCampaign41Key)!=nullptr;
}
struct Pair
{
    LawnApp* app=nullptr;
    Board* board=nullptr;
    Zombie* zombie=nullptr;
    Plant* plant=nullptr;
    uint64_t serial=0;
    uint32_t zombieUID=0,plantUID=0,zombieToken=0,plantToken=0;
    uint16_t zombieKind=0,plantKind=0;
    bool sourceGarlicDoomStore=false;
    bool sourceDoomStore=false; // Actual EatEffect708E73 Zombie.isDoom=true before MC/Die.
    bool Current()const
    {
        if(!app||app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||
           board->mZombies.DataArrayTryToGet(zombieUID)!=zombie||
           board->mPlants.DataArrayTryToGet(plantUID)!=plant)return false;
        const auto* z=GetNativeSourceZombieData(zombie);
        const auto* p=GetNativePlantData(plant);
        return z&&p&&z->kind==zombieKind&&z->instanceToken==zombieToken&&p->kind==plantKind&&p->instanceToken==plantToken&&
            !zombie->mDead&&!plant->mDead&&plant->mIsOnBoard;
    }
};
bool Capture(Zombie* z,Plant* p,Pair& out)
{
    if(!z||!p||z->mBoard!=p->mBoard||z->mApp!=p->mApp||!OrdinaryCampaign(z->mBoard)||
       z->mApp->NetIsClient()||z->mApp->mGameScene!=SCENE_PLAYING||z->mNetGhost||p->mNetGhost||
       z->mBoard->mPaused||z->mDead||p->mDead||!p->mIsOnBoard||z->mMindControlled||
       z->mBodyHealth<=0||p->mPlantHealth<=0||z->mRow!=p->mRow)return false;
    const auto* zd=GetNativeSourceZombieData(z);
    const auto* pd=GetNativePlantData(p);
    if(!zd||!pd||!FusionUsesSource41Zombie(zd->kind)||!FusionUsesSource41Plant(pd->kind)||
       !pd->sourceTagsReady41||!NativePlantSourceTags41Valid(*pd)||
       !pd->sourceDamage41.ready||!NativePlantSourceDamage41Valid(*pd))return false;
    Pair next;next.app=z->mApp;next.board=z->mBoard;next.zombie=z;next.plant=p;
    next.serial=GetNativeContextLifetimeSerial41(next.board);
    next.zombieUID=next.board->mZombies.DataArrayGetID(z);
    next.plantUID=next.board->mPlants.DataArrayGetID(p);
    next.zombieKind=zd->kind;next.zombieToken=zd->instanceToken;next.plantKind=pd->kind;next.plantToken=pd->instanceToken;
    if(!next.zombieUID||!next.plantUID||!next.serial||!next.Current())return false;
    out=next;return true;
}
bool KnownControl(const Pair& p,FusionControlOperation41 operation)
{return FusionZombieControlPolicy41(p.zombieKind,operation)!=FusionControlVirtual41::Held;}
bool GarlicReady(const Pair& p)
{
    GarlicBitePlan plan;FusionGarlicNpcPolicy41 npc;
    return TryGetFusionSource41GarlicBitePlan(p.plantKind,0,false,plan,true)&&
        TryGetFusionGarlicNpcPolicy41(p.zombieKind,npc)&&
        KnownControl(p,FusionControlOperation41::EatGarlic)&&KnownControl(p,FusionControlOperation41::Garliced);
}
bool Ready(const Pair& p,SourceEatReaction41 reaction)
{
    switch(reaction)
    {
    case SourceEatReaction41::NoEffect:return true;
    case SourceEatReaction41::ChronoNut1215:return CanNativeSourcePortalNutBite1215_41(p.zombie,p.plant);
    case SourceEatReaction41::Garlic:return GarlicReady(p);
    case SourceEatReaction41::Reflect50:
    case SourceEatReaction41::Reflect100:
        return CanApplyNativeSourceTypedDamage41(p.zombie,4,reaction==SourceEatReaction41::Reflect100?100:50,p.plantKind,false);
    case SourceEatReaction41::Fire20:
        return CanApplyNativeSourceTypedDamage41(p.zombie,4,20,p.plantKind,false)&&CanApplyNativeSource41Jala(p.zombie);
    case SourceEatReaction41::Butter2:
        if(!KnownControl(p,FusionControlOperation41::Buttered))return false;
        // A source virtual/status rejection is an intentional no-op. If it
        // accepts, the native butter body must also support this actual actor.
        return !NativeSource41ControlAllowed(p.zombie,FusionControlOperation41::Buttered)||
            (IsNativeFusionGroundZombie(p.zombie)&&!p.zombie->IsDeadOrDying());
    case SourceEatReaction41::PoisonGarlic:
    {
        FusionPoison41Inputs input;
        const auto* action=GetNativeZombieActionData(p.zombie);
        return GarlicReady(p)&&QueryNativePoison41Inputs(p.zombie,input)&&
            (!action||NativeZombieAction41FieldsValid(*action));
    }
    case SourceEatReaction41::MindControlDie:
    case SourceEatReaction41::MindControl:
        return KnownControl(p,FusionControlOperation41::SetMindControl);
    case SourceEatReaction41::Kelp5:return NativeSourceDamage41WorldSupported(p.board);
    }
    return false;
}
bool Prepare(Zombie* z,Plant* p,Pair& pair,SourceEatReaction41& reaction)
{
    // Actual fresh source roots have garlic=false. The accepted ordinary
    // campaign profile excludes its Eve writer; dynamic-garlic worlds stay
    // unbound rather than substituting a tag or inventing a network field.
    if(!Capture(z,p,pair))return false;
    if(pair.plantKind==1181){reaction=SourceEatReaction41::Garlic;return Ready(pair,reaction);}
    if(pair.plantKind==1355){
        reaction=SourceEatReaction41::Garlic;pair.sourceGarlicDoomStore=true;
        return Ready(pair,reaction)&&CanSetNativeSourceEmbered41(z)&&CanSetNativePoison41(z,10.f)&&GetOrCreateNativeZombieActionData(z)!=nullptr;
    }
    if(pair.plantKind==1045){
        // Keep the generated symbolic classifier held. This native binding
        // explicitly implements the independently inventoried bool store.
        reaction=SourceEatReaction41::MindControlDie;pair.sourceDoomStore=true;
        return Ready(pair,reaction)&&GetOrCreateNativeZombieActionData(z)!=nullptr;
    }
    return TryFindSourceEatReaction41(pair.plantKind,false,reaction)&&Ready(pair,reaction);
}
NativeSourceEatResult41 Garlic(const Pair& p,int& damage,bool poisonApplied)
{
    const auto result=BeginNativeSource41GarlicBite(p.zombie,p.plant,damage,false,poisonApplied);
    if(!p.Current())return NativeSourceEatResult41::ActorsRetired;
    if(result!=NativeGarlicBiteResult::Started)return NativeSourceEatResult41::SkipBite;
    p.zombie->UpdateAnimSpeed();
    return NativeSourceEatResult41::ContinueBite;
}
}
bool NativeSourceEatEffect41OwnsReaction(Zombie* z,Plant* p)
{if(const auto*d=GetNativePlantData(p);d&&d->kind==1157&&FusionUsesSource41Plant(1157))return true;if(NativeSourceHypnoBite41OwnsReaction(p))return true;Pair pair;SourceEatReaction41 reaction;return Prepare(z,p,pair,reaction);}
NativeSourceEatResult41 ApplyNativeSourceEatEffect41(Zombie* z,Plant* p,int& damage)
{
    if(const auto*d=GetNativePlantData(p);d&&d->kind==1157&&FusionUsesSource41Plant(1157)){
        Pair pair;NativePlant41Key key;
        if(!Capture(z,p,pair)||!TryBindNativePlant41(p,key)||!KnownControl(pair,FusionControlOperation41::SetMindControl)||
           !CanCreateNativeSourceFreeSet41(pair.board,25))return NativeSourceEatResult41::SkipBite;
        const int col=p->mPlantCol,row=p->mRow;
        const auto same=[&](){const auto*c=key.app->mBoard==key.board&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial?GetNativeContext(key.board):nullptr;return c&&c->epoch==key.epoch;};
        // Zombie.EatEffect708350 actual1157 branch: virtual MC, Die0,
        // then SetPlant25(isFreeSet=false,withEffect=true), even if MC rejects.
        z->StartMindControlled();if(!same())return NativeSourceEatResult41::ActorsRetired;
        if((p=ResolveNativeAttributePlant41(key)))p->Die(0);
        if(same()){Plant*replacement=nullptr;(void)TryCreateNativeSourceSetPlant41(pair.board,col,row,25,replacement);}
        return NativeSourceEatResult41::ActorsRetired;
    }
    const auto custom=ApplyNativeSourceHypnoBite41(z,p);
    if(custom!=NativeSourceEatResult41::Unbound)return custom;
    Pair pair;SourceEatReaction41 reaction;
    if(!Prepare(z,p,pair,reaction))return NativeSourceEatResult41::Unbound;
    switch(reaction)
    {
    case SourceEatReaction41::NoEffect:
        if(const auto* smoke=std::getenv("PVZ_COOP_SMOKE_FUSION_EAT41");smoke&&!std::strcmp(smoke,"1")&&(pair.plantKind==1024||pair.plantKind==1021))
            LawnNet::NetTrace("SMOKE_EAT41_APPLY role=host plant=%u token=%u biter=%u biterToken=%u reaction=NoEffect result=ContinueBite damage=%d mode=0 validation=0",p->mNetId,pair.plantToken,z->mNetId,pair.zombieToken,damage);
        return NativeSourceEatResult41::ContinueBite;
    case SourceEatReaction41::ChronoNut1215:
        if(!ApplyNativeSourcePortalNutBite1215_41(z,p))return NativeSourceEatResult41::SkipBite;
        return pair.Current()?NativeSourceEatResult41::ContinueBite:NativeSourceEatResult41::ActorsRetired;
    case SourceEatReaction41::Garlic:
    {
        const auto result=Garlic(pair,damage,false);
        if(!pair.sourceGarlicDoomStore||!pair.Current())return result;
        auto* action=GetOrCreateNativeZombieActionData(z);if(!action)return NativeSourceEatResult41::SkipBite;
        action->garlicDoom41=true; // Actual+14A, distinct from isDoom+149.
        if(!SetNativeSourceEmbered41(z,false))return NativeSourceEatResult41::SkipBite; // false is ordinary Ember, not removal.
        if(!pair.Current())return NativeSourceEatResult41::ActorsRetired;
        if(!SetNativePoison41(z,10.f))return NativeSourceEatResult41::SkipBite;
        return pair.Current()?result:NativeSourceEatResult41::ActorsRetired;
    }
    case SourceEatReaction41::Reflect50:
    case SourceEatReaction41::Reflect100:
    case SourceEatReaction41::Fire20:
        if(!ApplyNativeSourceTypedDamage41(z,4,reaction==SourceEatReaction41::Reflect100?100:reaction==SourceEatReaction41::Reflect50?50:20,pair.plantKind,false))
            return NativeSourceEatResult41::SkipBite; // Never fall back after committing an operation.
        if(!pair.Current())return NativeSourceEatResult41::ActorsRetired;
        if(reaction==SourceEatReaction41::Fire20)ApplyNativeAction266Jalaed(z,true);
        return pair.Current()?NativeSourceEatResult41::ContinueBite:NativeSourceEatResult41::ActorsRetired;
    case SourceEatReaction41::Butter2:
        if(NativeSource41ControlAllowed(z,FusionControlOperation41::Buttered))
            if(!ApplyNativeFusionButter(z,200,true))return NativeSourceEatResult41::SkipBite;
        return pair.Current()?NativeSourceEatResult41::ContinueBite:NativeSourceEatResult41::ActorsRetired;
    case SourceEatReaction41::PoisonGarlic:
        if(!SetNativePoison41(z,10.f))return NativeSourceEatResult41::SkipBite;
        if(!pair.Current())return NativeSourceEatResult41::ActorsRetired;
        return Garlic(pair,damage,true);
    case SourceEatReaction41::MindControlDie:
    case SourceEatReaction41::MindControl:
        if(pair.sourceDoomStore){auto* state=GetOrCreateNativeZombieActionData(z);if(!state)return NativeSourceEatResult41::SkipBite;state->doomOnDeath=true;}
        // Empty/suppressed source SetMindControl still consumes this bite.
        if(NativeSource41ControlAllowed(z,FusionControlOperation41::SetMindControl))z->StartMindControlled();
        if(!pair.Current())return NativeSourceEatResult41::ActorsRetired;
        if(reaction==SourceEatReaction41::MindControlDie)
        {
            const uint16_t plantId=p->mNetId,zombieId=z->mNetId;
            const bool friendly=z->mMindControlled;
            const int col=p->mPlantCol,row=p->mRow;const uint8_t owner=GetNativePlantData(p)->owner;
            p->Die(); // Actual source reason0.
            if(pair.plantKind==1394&&pair.app->mBoard==pair.board&&GetNativeContextLifetimeSerial41(pair.board)==pair.serial){NativePlantData request;request.kind=18;request.owner=owner;(void)TrySpawnNativeFusionPlant(pair.board,col,row,request);}
            if(const auto* smoke=std::getenv("PVZ_COOP_SMOKE_FUSION_EAT41");smoke&&!std::strcmp(smoke,"1")&&pair.plantKind==8&&
                pair.app->mBoard==pair.board&&GetNativeContextLifetimeSerial41(pair.board)==pair.serial)
                LawnNet::NetTrace("SMOKE_EAT41_APPLY role=host plant=%u token=%u biter=%u biterToken=%u reaction=MindControlDie result=ActorsRetired control=0 plantDieReason=0 MC=%d mode=0 validation=0",plantId,pair.plantToken,zombieId,pair.zombieToken,friendly?1:0);
        }
        return pair.Current()?NativeSourceEatResult41::SkipBite:NativeSourceEatResult41::ActorsRetired;
    case SourceEatReaction41::Kelp5:
        if(!SetNativeSourceKelped41(z,5.f,false))return NativeSourceEatResult41::SkipBite;
        return pair.Current()?NativeSourceEatResult41::ContinueBite:NativeSourceEatResult41::ActorsRetired;
    }
    return NativeSourceEatResult41::Unbound;
}
}
