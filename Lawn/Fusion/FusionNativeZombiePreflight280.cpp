#include "FusionQuickJackson367Rules.h"
#include "FusionNextZombie343Rules.h"
#include "FusionNativeZombiePreflight280.h"
#include "FusionSourceZombieClosure280.h"
#include "FusionNative.h"
#include "FusionNativeAdventure273.h"
#include "FusionNativeZombies.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeDayZombie273Bridge.h"
#include "FusionNativeNightZombie291Bridge.h"
#include "FusionNativeJackbox309Bridge.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionNativeWaterZombie313Bridge.h"
#include "FusionNativeHeavyZombie313BBridge.h"
#include "FusionNativeExtendedZombie313Bridge.h"
#include "FusionNativeWire.h"
#include "../Net/NetPresentation.h"
#include "FusionNativeEffects269.h"
#include "FusionNativeEquipment.h"
#include "FusionNativeVisual.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionSourceZombieDeps269.h"
#include "FusionMoneyRules.h"
#include "FusionSummon269Rules.h"
#include "../Board.h"
#include "../Zombie.h"
#include "../../LawnApp.h"
#include "../../Resources.h"
#include "../../Sexy.TodLib/Reanimator.h"
#include <cstring>

namespace LawnFusion
{
namespace
{
bool Reject(uint16_t kind,const std::string& why,std::string* error)
{if(error)*error="Source NPC dependencyKind="+std::to_string(kind)+": "+why;return false;}
bool TrackReady(ReanimationType type,const char* name)
{
    ReanimatorEnsureDefinitionLoaded(type,false);
    if(!gReanimatorDefArray||unsigned(type)>=gReanimatorDefCount)return false;
    const auto& tracks=gReanimatorDefArray[int(type)].mTracks;
    if(!tracks.tracks||tracks.count<=0)return false;
    for(int i=0;i<tracks.count;++i)if(tracks.tracks[i].mName&&stricmp(tracks.tracks[i].mName,name)==0)return true;
    return false;
}
bool ShotReady(Board* board,uint16_t kind,bool controlled,std::string& error)
{
    NativeProjectileData data;
    if(kind==104)
    {
        FusionSourcePaper269Shot shot;
        if(!TryMakeFusionSourcePaper269Shot(kind,6,false,false,controlled?1:0,controlled,shot))return false;
        data.kind=shot.kind;data.damage=shot.damage;data.specialType=shot.way;data.isZombieBullet=shot.hostile;
        if(FusionUsesSource41Zombie(kind)){if(!PrepareNativeProjectileSource41(data,-1,shot.way==9?6:0))return false;
          data.specialType=0;data.sourceShootByZombie41=true;}
    }
    else
    {
        FusionDayZombie273Shot shot;
        if(!TryMakeFusionDayZombie273Shot(kind,0,false,false,controlled?1:0,controlled,shot))return false;
        data.kind=shot.kind;data.damage=shot.damage;data.specialType=shot.way;data.isZombieBullet=shot.hostile;
        if(FusionSourceRapidFootball41Kind(kind)&&!PrepareNativeProjectileSource41(data,268,shot.way==9?6:0))return false;
        if(FusionUsesSource41Zombie(kind)&&!FusionSourceRapidFootball41Kind(kind)){if(!PrepareNativeProjectileSource41(data,-1,shot.way==9?6:0))return false;data.sourceShootByZombie41=true;if(data.kind==1||data.kind==3)data.specialType=0;}
    }
    return NativeProjectileMetadataValid(data,PROJECTILE_PEA,data.sourceRevision41?NativeProjectileMetadataMotion(data):data.specialType==9?MOTION_BACKWARDS:MOTION_STRAIGHT)&&
        EnsureNativeProjectileVisuals(board,data.kind,&error);
}
}
bool EnsureNativeSourceZombieClosure280(Board* board,std::span<const uint16_t> roots,std::string* error)
{
    if(error)error->clear();
    if(!board||!board->mApp||board->mApp->mBoard!=board||!IsNativeFusionBoard(board)||!GetNativeContext(board)||GetNativeContext(board)->adventureTeardown)
    {if(error)*error="Source NPC resource preflight requires the current native Fusion Board.";return false;}
    std::vector<uint16_t> closure;if(!BuildFusionSourceZombieClosure280(roots,closure,error))return false;
    for(auto kind:closure)
    {
        std::string detail;
        if(!EnsureNativeSourceZombieVisuals(board,kind,&detail))return Reject(kind,detail,error);
        if(!CanQueryNativeSourceZombieRoot273(board,kind))return Reject(kind,"actual loaded model root/state pose is unavailable",error);
        if(FusionWaterZombie313Kind(kind)&&!EnsureNativeWaterZombie313Resources(board,kind,&detail))return Reject(kind,detail,error);
        if(NativeHeavyZombie313BKind(kind)&&!EnsureNativeHeavyZombie313BResources(board,kind,&detail))return Reject(kind,detail,error);
        if(FindFusionExtendedZombie313Profile(kind)&&!EnsureNativeExtendedZombie313Resources(board,kind,&detail))return Reject(kind,detail,error);
        const auto effect=[&](uint16_t fx)
        {return EnsureNativeSourceEffect269(board,fx,&detail);};
        if((FusionDayZombie273Doll(kind)||FusionDancePole343Kind(kind)||FusionJacksonFamily367Kind(kind))&&!effect(11))return Reject(kind,detail,error);
        if(FusionJackbox300Kind(kind))
        {
            if(kNativeFusionSnapshotVersion<28||!LawnNet::NetSourceJackbox309Ready(board->mApp)||!effect(42))
                return Reject(kind,"Jackbox FNS28/owner audio/explosion42 unavailable: "+detail,error);
            if(!board->mApp->NetIsClient()&&!CanSpawnNativeJackbox309(board,kind,&detail))return Reject(kind,detail,error);
        }
        if(FusionJacksonFamily367Kind(kind)&&kNativeFusionSnapshotVersion<27)return Reject(kind,"Jackson view requires FNS27",error);
        if(FusionJacksonFamily367Kind(kind)&&!LawnNet::NetSourceSound284Ready(board->mApp,69))return Reject(kind,"source Sound69 unavailable",error);
        if(FusionJacksonFamily367Kind(kind)&&!board->mApp->NetIsClient()&&!CanSpawnNativeJackson291(board,kind,&detail))return Reject(kind,detail,error);
        if(FusionDayZombie273Pole(kind)&&(Sexy::SOUND_GRASSSTEP<0||Sexy::SOUND_POLEVAULT<0||!effect(23)))return Reject(kind,"Pole sound/effect23 dependency unavailable: "+detail,error);
        if(kind==100&&!effect(0))return Reject(kind,detail,error);
        if(kind==131&&!effect(24))return Reject(kind,detail,error);
        if(kind==101&&!effect(10))return Reject(kind,detail,error);
        if(kind==102&&!effect(16))return Reject(kind,detail,error);
        if((kind==108||FusionSourceRapidFootball41Kind(kind))&&!effect(18))return Reject(kind,detail,error);
        if((FusionSubmarine343Kind(kind)||FusionSourceDriverA41Kind(kind)||kind==18)&&!effect(FusionSubmarineA41Kind(kind)?34:FusionSubmarine343Kind(kind)?35:36))return Reject(kind,detail,error);
        if((kind==106||kind==108)&&!CanCreateNativeEquipmentVisual(board,FusionEquipmentType::Bucket))
            return Reject(kind,"actual source Bucket item visual is unavailable",error);
        if(FusionDayZombie273Shooter(kind)||kind==104)
        {
            const auto body=GetZombieDefinition(static_cast<ZombieType>(GetNativeSourceZombieCarrier(kind))).mReanimationType;
            if(!TrackReady(body,"anim_head1")||!TrackReady(REANIM_PEASHOOTER,"anim_shooting"))
                return Reject(kind,"actual native head attachment/anim_shooting track is unavailable",error);
            if(!ShotReady(board,kind,false,detail)||!ShotReady(board,kind,true,detail))
                return Reject(kind,"actual hostile/friendly source projectile metadata/resource is unavailable: "+detail,error);
            if(kind==104&&!board->mApp->NetIsClient()&&GetNativeFusionRowCount(board)==5&&
                (board->mBackground==BACKGROUND_1_DAY||IsNativeSourceAdventureGrassWorld281(board)))
            {
                const uint16_t one[]={kind};
                if(!CanAllocateNativeSourceDayBatch274(board,one,&detail))return Reject(kind,detail,error);
            }
        }
        // Preserve the existing host controller/world/minimum allocation gate
        // before initial wave-plan RNG. Client resource probes do not simulate
        // the controller or claim host pool capacity.
        if((FindFusionDayZombie273Profile(kind)||kind==5||kind==9)&&!board->mApp->NetIsClient()&&!CanSpawnNativeGrassZombie284(board,kind,&detail))
            return Reject(kind,detail,error);
        if(kind==65&&FusionUsesSource41Zombie(65))
        {if(!EnsureNativeNpc41Effect(board,11,error))return false;}
        else if(IsFusionSummon269Money(kind))
        {
            int item=0,count=0,value=0;CoinType type;
            if(!TryGetFusionMoney269Reward(kind,item,count)||!TryGetFusionMoneyItem(uint16_t(item),type,value)||count<1)
                return Reject(kind,"actual native Money reward contract is unavailable",error);
        }
    }
    return true;
}
bool CanAllocateNativeSourceZombieBatch280(Board* board,std::span<const uint16_t> actualKinds,std::string* error)
{
    if(!EnsureNativeSourceZombieClosure280(board,actualKinds,error))return false;
    if(std::any_of(actualKinds.begin(),actualKinds.end(),[](uint16_t kind){return FindFusionSourceGraph313(kind)||FusionWaterZombie313Kind(kind)||FusionJackbox300Kind(kind);}))
    {
        FusionSourceDeathBudget319 peak;
        return IsNativeSourceWorld313(board)&&GetNativeSourceZombieBirthBudget319(board,actualKinds,peak,error)&&CanAllocateNativeSourceBudget319(board,peak,error);
    }
    if(board->mApp->NetIsClient()||board->mPaused||board->mApp->mGameScene!=SCENE_PLAYING||!IsNativeSourceWorld313(board))
    {if(error)*error="Source NPC batch requires the active host ordinary source world with valid native cell items.";return false;}
    std::vector<uint16_t> unique;if(!BuildFusionSourceZombieClosure280(actualKinds,unique,error))return false;
    for(auto kind:unique)
    {
        if(FindFusionZombieProfile(kind)->waterOnly)return Reject(kind,"water-only source NPC has no admitted ordinary Day row policy",error);
    }
    // Actual wave multiplicities, not the deduplicated dependency set. Includes
    //104's real2R/1A head. Future death callbacks retain their existing gates.
    return CanAllocateNativeSourceDayBatch274(board,actualKinds,error);
}
}
