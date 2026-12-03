#ifndef LAWN_FUSION_NATIVE_PLACEMENT_H
#define LAWN_FUSION_NATIVE_PLACEMENT_H

#include <cstdint>
#include <cstddef>
#include "FusionCatalog.h"
#include "FusionFurnace41Rules.h"

class Board;
class Plant;
namespace LawnFusion
{
struct NativePlantData;
// Source4.1 PlantDataLoader.GetLayer725F00 -> immutable DataAsset.layer.
// These33 raw bindings do not admit actors, callbacks, cards or glove lifetimes.
inline bool FusionSourceFlyLayer41Kind(uint16_t kind)
{
    switch(kind)
    {
    case 35: case 211: case 235: case 241: case 912: case 939: case 962: case 1082:
    case 1204: case 1216: case 1223: case 1224: case 1225: case 1226: case 1234: case 1244:
    case 1255: case 1265: case 1273: case 1359: case 1360: case 1361: case 1374: case 1426:
    case 1471: case 1480: case 1481: case 1482: case 1483: case 1486: case 1492: case 5000:
    case 5004:
        return true;
    default:return false;
    }
}
inline bool FusionSourceFlyLayer41Active(uint16_t kind,bool source41)
{return source41&&FusionSourceFlyLayer41Kind(kind);}
inline bool IsFusionSource41FlyingKind(uint16_t kind)
{return FusionSourceFlyLayer41Active(kind,FusionUsesSource41Plant(kind));}
inline bool IsFusionSourceFlyingKind(uint16_t kind)
{return kind==241||kind==912||kind==1082||IsFusionSource41FlyingKind(kind);}
// Source Glove holds the live original in its old cell; it does not disable
// or destroy it. The finite10 actual Furnace profiles keep both real clocks.
// SuperFurnace1234/Ultimate5004 have no profile and remain unadmitted here.
inline bool FusionSourceFlyGlove41Kind(uint16_t kind,bool source41)
{return FusionSourceFlyLayer41Active(kind,source41)&&FindSourceFurnace41Profile(kind)!=nullptr;}
// Source EmptyLayerRule checks Fly only. Other occupied layers coexist.
inline bool FusionSourceFlyDirect41Allowed(bool sourceFly,bool moving,bool worldSpawn,
    bool normalCard,bool flyOccupied)
{return sourceFly&&!flyOccupied&&(moving||worldSpawn||normalCard);}
// Read-only classification; no client UID is interpreted as a host slot.
bool NativeSourceFlyCellInteraction41Allowed(const Plant* flying);

// CreatePlant.CheckBox444B10/PresentCheck44AB50 creates this transient actor
// alongside actual recipients; it does not occupy a persistent native layer.
inline bool IsFusionSourcePresentOverlayKind(uint16_t kind){return kind==256;}
// TypeMgr.IsPuff0x18040D650; CheckPuff0x180446D00 limits real
// same-cell Puff actors to three before trying a source recipe.
inline bool IsFusionSourcePuffKind(uint16_t kind)
{
    if((kind==1370||kind==1280||kind==990||kind==1384||kind==1301||kind==1459)&&FusionUsesSource41Plant(kind))return true; // Source PuffPlants category14.
    switch(kind)
    {
    case 6:case 908:case 929:case 1018:case 1019:case 1021:case 1022:case 1031:
    case 1035:case 1036:case 1044:case 1065:case 1152:case 1153:case 1170:case 1183:return true;
    default:return false;
    }
}

// Read-only shared host/client policy. A true/null target is a direct base
// placement; a true/non-null target is the deterministic supported recipe.
// Failure leaves target unchanged. Other native layers are never removed.
bool ResolveNativeFusionPlacementTarget(Board* board, int column, int row,
    uint16_t incomingKind, Plant*& target, bool worldSpawn=false);
// Same layer/recipe policy for an actual existing actor. Direct relocation
// preserves mapped hybrids and waives only the native card-upgrade prerequisite.
bool ResolveNativeFusionMoveTarget(Board* board, int column, int row,
    const Plant* moving, Plant*& target);

// Host-only shared world placement. Provenance contributes kind/packet/owner/
// random origin only; result ancestry, token and ability state are fresh.
// Native paid input requires the observed parent ID/full-generation token,
// or0/0 for direct placement. World callers may omit the optional token.
// requestingSlot=-1 is a world effect and rejects every glove reservation.
// Rejection preserves the old parent and never charges sun or packet recharge.
// movingSource is accepted only for that slot's canonical glove lease; a direct
// move returns the same actor, while a mix consumes both parents after binding.
Plant* TryPlaceNativeFusionPlant(Board* board, int column, int row,
    const NativePlantData& incomingProvenance, uint16_t expectedTargetId, int requestingSlot,
    uint32_t expectedTargetToken = 0, Plant* movingSource = nullptr);

// Source SetPlant(targetPlant=existing). Authority is an actual host world
// callback; it acquires no glove lease. Unavailable is distinct from a proven
// source null result, so callers must never turn it into Crashed/Die fallback.
enum class NativeSourceExistingPlacement41Result:uint8_t {Unavailable,Rejected,Ready,Placed};
// Default isFreeSet=false: CheckBox, then real CheckMix/null. The explicit
// true branch bypasses those checks while retaining source withEffect=true.
// Unavailable never means source null. Ready direct birth shares the genuine
// fresh UID/native initializer after its exact rules pass, without UI changes.
NativeSourceExistingPlacement41Result ProbeNativeSourceSetPlant41(Board*,int column,int row,uint16_t kind);
NativeSourceExistingPlacement41Result TryCreateNativeSourceSetPlant41(Board*,int column,int row,uint16_t kind,Plant*& result,bool isFreeSet=false);
NativeSourceExistingPlacement41Result ProbeNativeSourceExistingPlacement41(const Plant*,int column,int row);
NativeSourceExistingPlacement41Result SetNativeSourceExistingPlacement41(Plant*,int column,int row,Plant*& result);

// Actual CreatePlant.SetPlant(isFreeSet=true,target=null,withEffect=false).
// It bypasses CheckBox/CheckMix, allocates a fresh real Source actor, and can
// coexist with old actors in the same source cell. No normal card/mix policy.
bool CanCreateNativeSourceFreeSet41(Board*,uint16_t kind,std::size_t count=1);
Plant* TryCreateNativeSourceFreeSet41(Board*,int column,int row,uint16_t kind);

// Observe the current cell, then use the same placement policy with slot=-1.
// nullptr rejects only this attempt; a caller's surrounding cell loop continues.
Plant* TrySpawnNativeFusionPlant(Board* board, int column, int row,
    const NativePlantData& incomingProvenance);
}
#endif
