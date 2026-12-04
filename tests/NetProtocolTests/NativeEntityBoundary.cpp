// Test target only: profiles retain real native callbacks as function pointers.
// Codec/rules tests may inspect those profiles, but cannot execute live-world
// callbacks. Crossing this boundary fails immediately; it never simulates success.
#include "../../Lawn/Fusion/FusionNative.h"
#include "../../Lawn/Fusion/FusionSourcePuffSquash1370_41Rules.h"
#include <cstdio>
#include <cstdlib>

namespace {
[[noreturn]] void FailNativeEntityBoundary(const char* symbol)
{
    std::fprintf(stderr,"FAIL native entity boundary: %s requires the game engine\n",symbol);
    std::fflush(stderr);
    std::abort();
}
}

bool __cdecl LawnFusion::ReadNativeSourceCannon915Side41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceCannon915Side41");
}

bool __cdecl LawnFusion::WriteNativeSourceCannon915Side41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSourceCannon915Side41");
}

bool __cdecl LawnFusion::ReadNativePaintingFace210_41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativePaintingFace210_41");
}

bool __cdecl LawnFusion::WriteNativePaintingFace210_41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativePaintingFace210_41");
}

bool __cdecl LawnFusion::ReadNativePaintingPen210_41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativePaintingPen210_41");
}

bool __cdecl LawnFusion::WriteNativePaintingPen210_41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativePaintingPen210_41");
}

bool __cdecl LawnFusion::ReadNativeSourceLaser937Side41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceLaser937Side41");
}

bool __cdecl LawnFusion::WriteNativeSourceLaser937Side41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSourceLaser937Side41");
}

bool __cdecl LawnFusion::ReadNativeSourceLaser937Parameters41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceLaser937Parameters41");
}

bool __cdecl LawnFusion::ReadNativeSourceSeaCactus1076Graph41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceSeaCactus1076Graph41");
}

bool __cdecl LawnFusion::ConsumeNativeSourceSeaCactus1076Graph41(class Plant *,struct LawnFusion::FusionSourceGraph313TriggerMask)
{
    FailNativeEntityBoundary("LawnFusion::ConsumeNativeSourceSeaCactus1076Graph41");
}

bool __cdecl LawnFusion::ReadNativeSourceIFV942SideInput2_41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceIFV942SideInput2_41");
}

bool __cdecl LawnFusion::ReadNativeSourceIFV942SideInput3_41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceIFV942SideInput3_41");
}

bool __cdecl LawnFusion::ConsumeNativeSourceIFV942Side2_41(class Plant *,struct LawnFusion::FusionSourceGraph313TriggerMask)
{
    FailNativeEntityBoundary("LawnFusion::ConsumeNativeSourceIFV942Side2_41");
}

bool __cdecl LawnFusion::ConsumeNativeSourceIFV942Side3_41(class Plant *,struct LawnFusion::FusionSourceGraph313TriggerMask)
{
    FailNativeEntityBoundary("LawnFusion::ConsumeNativeSourceIFV942Side3_41");
}

bool __cdecl LawnFusion::ReadNativeSourceIFV942Side2_41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceIFV942Side2_41");
}

bool __cdecl LawnFusion::WriteNativeSourceIFV942Side2_41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSourceIFV942Side2_41");
}

bool __cdecl LawnFusion::ReadNativeSourceIFV942Side3_41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceIFV942Side3_41");
}

bool __cdecl LawnFusion::WriteNativeSourceIFV942Side3_41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSourceIFV942Side3_41");
}

bool __cdecl LawnFusion::ReadNativeSourceKelpGrab41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceKelpGrab41");
}

bool __cdecl LawnFusion::WriteNativeSourceKelpGrab41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSourceKelpGrab41");
}

bool __cdecl LawnFusion::PuffSquash1370Graph41::Input(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::PuffSquash1370Graph41::Input");
}

bool __cdecl LawnFusion::ReadNativeSourceSquashRemainder41Input(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceSquashRemainder41Input");
}

bool __cdecl LawnFusion::ConsumeNativeSourceSquashRemainder41Input(class Plant *,struct LawnFusion::FusionSourceGraph313TriggerMask)
{
    FailNativeEntityBoundary("LawnFusion::ConsumeNativeSourceSquashRemainder41Input");
}

bool __cdecl LawnFusion::ReadNativeSourceFumeSquash1498Layer41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceFumeSquash1498Layer41");
}

bool __cdecl LawnFusion::WriteNativeSourceFumeSquash1498Layer41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSourceFumeSquash1498Layer41");
}

bool __cdecl LawnFusion::ReadNativeSourceMagnetNut5008Input41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceMagnetNut5008Input41");
}

bool __cdecl LawnFusion::ConsumeNativeSourceMagnetNut5008Input41(class Plant *,struct LawnFusion::FusionSourceGraph313TriggerMask)
{
    FailNativeEntityBoundary("LawnFusion::ConsumeNativeSourceMagnetNut5008Input41");
}

bool __cdecl LawnFusion::ReadNativeSourceSquashTail4Input41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceSquashTail4Input41");
}

bool __cdecl LawnFusion::ConsumeNativeSourceSquashTail4Input41(class Plant *,struct LawnFusion::FusionSourceGraph313TriggerMask)
{
    FailNativeEntityBoundary("LawnFusion::ConsumeNativeSourceSquashTail4Input41");
}

bool __cdecl LawnFusion::ReadNativeSourceThreeMine1240Body41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceThreeMine1240Body41");
}

bool __cdecl LawnFusion::WriteNativeSourceThreeMine1240Body41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSourceThreeMine1240Body41");
}

bool __cdecl LawnFusion::ReadNativeSourcePeaPult41Graph(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourcePeaPult41Graph");
}

bool __cdecl LawnFusion::ReadNativeSourceSpring940Parameters41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceSpring940Parameters41");
}

bool __cdecl LawnFusion::ConsumeNativeSourceSpring940Parameters41(class Plant *,struct LawnFusion::FusionSourceGraph313TriggerMask)
{
    FailNativeEntityBoundary("LawnFusion::ConsumeNativeSourceSpring940Parameters41");
}

bool __cdecl LawnFusion::ReadNativeSourceMelonScaredy1500Graph41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceMelonScaredy1500Graph41");
}

bool __cdecl LawnFusion::ConsumeNativeSourceMelonScaredy1500Graph41(class Plant *,struct LawnFusion::FusionSourceGraph313TriggerMask)
{
    FailNativeEntityBoundary("LawnFusion::ConsumeNativeSourceMelonScaredy1500Graph41");
}

bool __cdecl LawnFusion::ReadNativeSourceMine1364Flash41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceMine1364Flash41");
}

bool __cdecl LawnFusion::WriteNativeSourceMine1364Flash41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSourceMine1364Flash41");
}

bool __cdecl LawnFusion::ReadNativeSourceCactus4Graph41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceCactus4Graph41");
}

bool __cdecl LawnFusion::ConsumeNativeSourceCactus4Graph41(class Plant *,struct LawnFusion::FusionSourceGraph313TriggerMask)
{
    FailNativeEntityBoundary("LawnFusion::ConsumeNativeSourceCactus4Graph41");
}

bool __cdecl LawnFusion::ReadNativeSourcePeaMine1007SideInput41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourcePeaMine1007SideInput41");
}

bool __cdecl LawnFusion::ConsumeNativeSourcePeaMine1007Inputs41(class Plant *,struct LawnFusion::FusionSourceGraph313TriggerMask)
{
    FailNativeEntityBoundary("LawnFusion::ConsumeNativeSourcePeaMine1007Inputs41");
}

bool __cdecl LawnFusion::ReadNativeSourcePeaMine1007SideState41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourcePeaMine1007SideState41");
}

bool __cdecl LawnFusion::WriteNativeSourcePeaMine1007SideState41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSourcePeaMine1007SideState41");
}

bool __cdecl LawnFusion::ConsumeNativeSourceKelpMine1232Inputs41(class Plant *,struct LawnFusion::FusionSourceGraph313TriggerMask)
{
    FailNativeEntityBoundary("LawnFusion::ConsumeNativeSourceKelpMine1232Inputs41");
}

bool __cdecl LawnFusion::ReadNativeSourceNightWalker41Graph(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceNightWalker41Graph");
}

bool __cdecl LawnFusion::MoveNativeSourceNightWalker41Root(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,struct LawnFusion::SourceAttackTimeline41 const &,float)
{
    FailNativeEntityBoundary("LawnFusion::MoveNativeSourceNightWalker41Root");
}

bool __cdecl LawnFusion::ReadNativeSourcePlantwalker41Graph(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourcePlantwalker41Graph");
}

bool __cdecl LawnFusion::MoveNativeSourcePlantwalker41Root(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,struct LawnFusion::SourceAttackTimeline41 const &,float)
{
    FailNativeEntityBoundary("LawnFusion::MoveNativeSourcePlantwalker41Root");
}

bool __cdecl LawnFusion::ReadNativeSourcePuff1290Graph41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourcePuff1290Graph41");
}

bool __cdecl LawnFusion::ReadNativeSourceSniperSideInput41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceSniperSideInput41");
}

bool __cdecl LawnFusion::ReadNativeSourceSniperSideState41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceSniperSideState41");
}

bool __cdecl LawnFusion::WriteNativeSourceSniperSideState41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSourceSniperSideState41");
}

bool __cdecl LawnFusion::ReadNativeSourceTail8MainParameters41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceTail8MainParameters41");
}

bool __cdecl LawnFusion::ReadNativeSourceTail8SideParameters41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceTail8SideParameters41");
}

bool __cdecl LawnFusion::ConsumeNativeSourceTail8Parameters41(class Plant *,struct LawnFusion::FusionSourceGraph313TriggerMask)
{
    FailNativeEntityBoundary("LawnFusion::ConsumeNativeSourceTail8Parameters41");
}

bool __cdecl LawnFusion::ReadNativeSourceTail8SideState41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceTail8SideState41");
}

bool __cdecl LawnFusion::WriteNativeSourceTail8SideState41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSourceTail8SideState41");
}

bool __cdecl LawnFusion::ReadNativeSourceHamburger243Graph41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceHamburger243Graph41");
}

bool __cdecl LawnFusion::ReadNativeSourceJala312SideInput41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceJala312SideInput41");
}

bool __cdecl LawnFusion::ReadNativeSourceJala312SideState41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceJala312SideState41");
}

bool __cdecl LawnFusion::WriteNativeSourceJala312SideState41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSourceJala312SideState41");
}

bool __cdecl LawnFusion::ReadNativeSea960Shoot2State41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSea960Shoot2State41");
}

bool __cdecl LawnFusion::WriteNativeSea960Shoot2State41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSea960Shoot2State41");
}

bool __cdecl LawnFusion::ReadNativeSea960KnockState41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSea960KnockState41");
}

bool __cdecl LawnFusion::WriteNativeSea960KnockState41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSea960KnockState41");
}

bool __cdecl LawnFusion::ReadNativeSea960Shoot2Input41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSea960Shoot2Input41");
}

bool __cdecl LawnFusion::ReadNativeSea960KnockInput41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSea960KnockInput41");
}

bool __cdecl LawnFusion::ConsumeNativeSea960KnockInput41(class Plant *,struct LawnFusion::FusionSourceGraph313TriggerMask)
{
    FailNativeEntityBoundary("LawnFusion::ConsumeNativeSea960KnockInput41");
}

bool __cdecl LawnFusion::ReadNativeSourceThreeGatling1271Parameters41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceThreeGatling1271Parameters41");
}

bool __cdecl LawnFusion::ReadNativeSourceNutGatling1423Parameters41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceNutGatling1423Parameters41");
}

bool __cdecl LawnFusion::ConsumeNativeSourceNutGatling1423Parameters41(class Plant *,struct LawnFusion::FusionSourceGraph313TriggerMask)
{
    FailNativeEntityBoundary("LawnFusion::ConsumeNativeSourceNutGatling1423Parameters41");
}

bool __cdecl LawnFusion::ReadNativeSourceBloverGatling41Parameters(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceBloverGatling41Parameters");
}

bool __cdecl LawnFusion::ReadNativeSourcePeaMineGatling41Parameters(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourcePeaMineGatling41Parameters");
}

bool __cdecl LawnFusion::ReadNativeSourceCornUmbrellaSide41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceCornUmbrellaSide41");
}

bool __cdecl LawnFusion::WriteNativeSourceCornUmbrellaSide41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSourceCornUmbrellaSide41");
}

bool __cdecl LawnFusion::ReadNativeSourceTreasure1296Flash41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceTreasure1296Flash41");
}

bool __cdecl LawnFusion::WriteNativeSourceTreasure1296Flash41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSourceTreasure1296Flash41");
}

bool __cdecl LawnFusion::ReadNativeSourceWallNut41Parameters(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceWallNut41Parameters");
}

bool __cdecl LawnFusion::ReadNativeSourceWallNutWeapon41Parameters(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceWallNutWeapon41Parameters");
}

bool __cdecl LawnFusion::ReadNativeSourceTemporalWallNut41Parameters(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceTemporalWallNut41Parameters");
}

bool __cdecl LawnFusion::ReadNativeSourceElementWallNut41Parameters(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceElementWallNut41Parameters");
}

bool __cdecl LawnFusion::MoveNativeSourceSeaNut1293Root41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,struct LawnFusion::SourceAttackTimeline41 const &,float)
{
    FailNativeEntityBoundary("LawnFusion::MoveNativeSourceSeaNut1293Root41");
}

bool __cdecl LawnFusion::ReadNativeSourceUltimateGatlingParameters927_41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceUltimateGatlingParameters927_41");
}

bool __cdecl LawnFusion::ReadNativeSourceTower41Parameters(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceTower41Parameters");
}

bool __cdecl LawnFusion::ConsumeNativeSourceTower41Parameters(class Plant *,struct LawnFusion::FusionSourceGraph313TriggerMask)
{
    FailNativeEntityBoundary("LawnFusion::ConsumeNativeSourceTower41Parameters");
}

bool __cdecl LawnFusion::ReadNativeSourceTower368Base41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceTower368Base41");
}

bool __cdecl LawnFusion::WriteNativeSourceTower368Base41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSourceTower368Base41");
}

bool __cdecl LawnFusion::ReadNativeSourceTower368Shoot41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceTower368Shoot41");
}

bool __cdecl LawnFusion::WriteNativeSourceTower368Shoot41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSourceTower368Shoot41");
}

bool __cdecl LawnFusion::ReadNativeSourceTower368Parameters41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceTower368Parameters41");
}

bool __cdecl LawnFusion::ReadNativeSourceUltimateStar909Summon41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceUltimateStar909Summon41");
}

bool __cdecl LawnFusion::WriteNativeSourceUltimateStar909Summon41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSourceUltimateStar909Summon41");
}

bool __cdecl LawnFusion::ReadNativeSourceUltimateStar909Parameters41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceUltimateStar909Parameters41");
}

bool __cdecl LawnFusion::ReadNativeSourceHolyStar311Skill41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceHolyStar311Skill41");
}

bool __cdecl LawnFusion::WriteNativeSourceHolyStar311Skill41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSourceHolyStar311Skill41");
}

bool __cdecl LawnFusion::ReadNativeSourceHolyStar311Parameters41(class Plant const *,struct LawnFusion::FusionSourceGraph313Parameters &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceHolyStar311Parameters41");
}

bool __cdecl LawnFusion::ReadNativeSourceUltimateGatlingBase927_41(class Plant const *,struct LawnFusion::SourceAttackTimeline41 &,unsigned int &)
{
    FailNativeEntityBoundary("LawnFusion::ReadNativeSourceUltimateGatlingBase927_41");
}

bool __cdecl LawnFusion::WriteNativeSourceUltimateGatlingBase927_41(class Plant *,struct LawnFusion::SourceAttackTimeline41 const &,unsigned int)
{
    FailNativeEntityBoundary("LawnFusion::WriteNativeSourceUltimateGatlingBase927_41");
}
