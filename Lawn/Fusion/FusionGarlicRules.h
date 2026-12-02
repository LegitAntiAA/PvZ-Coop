#ifndef LAWN_FUSION_GARLIC_RULES_H
#define LAWN_FUSION_GARLIC_RULES_H
#include <cstdint>

namespace LawnFusion
{
enum class GarlicActionPhase : uint8_t { Idle, Waiting, Moving };
enum class FusionGarlicPolicy : uint8_t { Reference231, Source41 };
struct GarlicActionState
{
    GarlicActionPhase phase = GarlicActionPhase::Idle;
    bool certainRow = false;
    uint16_t waitTicks = 0, moveElapsedTicks = 0, faceTicks = 0;
    int8_t originRow = -1, targetRow = -1;
    float startY = 0.0f, targetY = 0.0f;
    uint16_t moveDurationTicks = 100; // Appended to preserve existing aggregate callers.
    FusionGarlicPolicy policy = FusionGarlicPolicy::Reference231;
};
struct GarlicBitePlan { int plantDamage = 0; bool certainRow = false; };
struct GarlicRowPlan { int randomZeroRow = -1, randomOneRow = -1; };
struct GarlicActionStep
{
    bool rowStartDue = false, positionChanged = false, rowFinished = false, faceEnded = false;
    float positionY = 0.0f;
    int targetRow = -1;
};
constexpr uint16_t kFusionGarlicWaitTicks = 100, kFusionGarlicMoveTicks = 100, kFusionGarlicFaceTicks = 150;
// Actual4.1 class/slot map for the admitted94 reference IDs plusSnow55/84/85.
// Slots66 and67 remain separate even where their current suppression sets match.
enum class FusionGarlicVirtual41 : uint8_t { Unsupported, Base, Empty, NormalStatusOnly };
struct FusionGarlicNpcPolicy41
{
    uint16_t kind=0xffff;
    FusionGarlicVirtual41 eat66=FusionGarlicVirtual41::Unsupported;
    FusionGarlicVirtual41 garliced67=FusionGarlicVirtual41::Unsupported;
    FusionGarlicVirtual41 changeRow31=FusionGarlicVirtual41::Unsupported;
    bool driver13=false;
};
bool FusionSource41DriverKind(uint16_t kind);
bool TryGetFusionGarlicNpcPolicy41(uint16_t kind,FusionGarlicNpcPolicy41& result);
bool FusionSource41EatGarlicAllowed(const FusionGarlicNpcPolicy41&,int status,
    bool beforeDying,bool changingRow,bool garlicBusy);
bool FusionSource41GarlicedAllowed(const FusionGarlicNpcPolicy41&,int status,
    bool eatingGarlic,bool changingRow);
bool FusionSource41GarlicChangeRowAllowed(const FusionGarlicNpcPolicy41&,int status);
bool IsFusionGarlicKind(uint16_t kind);
bool ValidateFusionGarlicAction(const GarlicActionState& state, int rows);
bool FusionGarlicActionActive(const GarlicActionState& state);
bool FusionGarlicStopsWalking(const GarlicActionState& state);
bool FusionGarlicPreventsEating(const GarlicActionState& state);
bool TryGetFusionGarlicBitePlan(uint16_t kind, uint16_t potKind, GarlicBitePlan& plan);
bool TryBeginFusionGarlicAction(uint16_t kind, uint16_t potKind, int rows, GarlicActionState& state, int& plantDamage);
bool TryBeginFusionGarlicTimedAction(int rows,uint16_t waitTicks,bool certainRow,GarlicActionState& state);
// Source4.1 EatEffect's reviewed Garlic shooter cohort only. Caller supplies
// source policy explicitly; false never admits a new Classic/reference kind.
bool TryGetFusionSource41GarlicBitePlan(uint16_t kind,uint16_t potKind,bool reducedByModifier,
    GarlicBitePlan& plan,bool source41=false);
bool TryBeginFusionSource41GarlicAction(uint16_t kind,uint16_t potKind,bool reducedByModifier,
    int rows,GarlicActionState& state,int& plantDamage,bool source41=false);
// Zero/one fields preserve the source RNG order. Equal rows consume no RNG.
bool TryPlanFusionGarlicRow(int row, int rows, bool upCompatible, bool downCompatible, bool certainRow, GarlicRowPlan& plan);
bool TryStartFusionGarlicRow(GarlicActionState& state, int rows, int originRow, int targetRow, float startY, float targetY);
// Only exact speed0 pauses movement; a nonzero slow does not rescale its1s.
bool TryAdvanceFusionGarlicAction(GarlicActionState& state, int rows, bool paused, float effectiveMovementSpeed, GarlicActionStep& step);
bool TryStartFusionSourceRowDuration313(GarlicActionState&,int rows,int from,int target,float startY,float targetY,float seconds);
// Source41 waits and persistent root-Y normalization are independent.
// currentY comes from the real Zombie, not a second position clock.
bool TryAdvanceFusionSource41GarlicAction(GarlicActionState&,int rows,bool paused,
    float currentY,float currentTargetY,GarlicActionStep&);
bool TryCompleteFusionSource41GarlicWait(GarlicActionState&,int rows,bool garlicedAllowed,
    bool changeRowAllowed,int from,int target,float currentY,float targetY);
int FusionGarlicLogicalRow(const GarlicActionState& state, int currentRow);
int FusionGarlicSortingRow(const GarlicActionState& state, int currentRow);
}
#endif
