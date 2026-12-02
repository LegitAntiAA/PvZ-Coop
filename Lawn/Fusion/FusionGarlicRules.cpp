#include "FusionGarlicRules.h"
#include "FusionZombieControl41.h"
#include <algorithm>
#include <cmath>
#include <iterator>

namespace LawnFusion
{
namespace
{
bool RowsValid(int rows) { return rows >= 2 && rows <= 6; }
void ClearMove(GarlicActionState& state)
{
    state.phase = GarlicActionPhase::Idle; state.certainRow = false;
    state.waitTicks = 0; state.moveElapsedTicks = 0; state.moveDurationTicks=kFusionGarlicMoveTicks;
    state.originRow = -1; state.targetRow = -1; state.startY = 0; state.targetY = 0;
}
}
bool FusionSource41DriverKind(uint16_t kind)
{
    // Actual4.1 TypeConfiguration category13, independent of native carrier.
    constexpr uint16_t ids[]={14,16,18,31,112,200,201,216,222,223,237,310,311,312,313,314,321,322,323,333,334,335};
    for(auto id:ids)if(id==kind)return true;return false;
}
bool TryGetFusionGarlicNpcPolicy41(uint16_t kind,FusionGarlicNpcPolicy41& result)
{
    static constexpr FusionGarlicNpcPolicy41 source[] = {
    {0,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {2,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {3,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {4,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {5,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {6,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {7,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {8,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {9,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {10,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {11,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {12,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {13,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {14,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,true},
    {15,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {16,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,true},
    {17,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {18,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,true},
    {19,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {20,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {21,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {22,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {23,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {24,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {25,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {26,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {27,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {28,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {29,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {30,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {31,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,true},
    {32,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::NormalStatusOnly,false},
    {33,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {34,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::NormalStatusOnly,false},
    {35,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {36,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {37,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {38,FusionGarlicVirtual41::Empty,FusionGarlicVirtual41::Empty,FusionGarlicVirtual41::Base,false},
    {39,FusionGarlicVirtual41::Empty,FusionGarlicVirtual41::Empty,FusionGarlicVirtual41::Base,false},
    {40,FusionGarlicVirtual41::Empty,FusionGarlicVirtual41::Empty,FusionGarlicVirtual41::Base,false},
    {41,FusionGarlicVirtual41::Empty,FusionGarlicVirtual41::Empty,FusionGarlicVirtual41::Base,false},
    {42,FusionGarlicVirtual41::Empty,FusionGarlicVirtual41::Empty,FusionGarlicVirtual41::Base,false},
    {43,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {44,FusionGarlicVirtual41::Empty,FusionGarlicVirtual41::Empty,FusionGarlicVirtual41::Base,false},
    {45,FusionGarlicVirtual41::Empty,FusionGarlicVirtual41::Empty,FusionGarlicVirtual41::Base,false},
    {46,FusionGarlicVirtual41::Empty,FusionGarlicVirtual41::Empty,FusionGarlicVirtual41::Base,false},
    {47,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {48,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {49,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {55,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {84,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {85,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {100,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {101,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {102,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {103,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {104,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {105,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {106,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {107,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {108,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {109,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {110,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {111,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {112,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,true},
    {113,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {114,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {115,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {116,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {117,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {118,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {119,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {200,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,true},
    {201,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,true},
    {202,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {203,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {204,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {205,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {206,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {207,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {208,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {209,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::NormalStatusOnly,false},
    {210,FusionGarlicVirtual41::Empty,FusionGarlicVirtual41::Empty,FusionGarlicVirtual41::Base,false},
    {211,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {212,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {213,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {214,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {215,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {216,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,true},
    {217,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {218,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {219,FusionGarlicVirtual41::Empty,FusionGarlicVirtual41::Empty,FusionGarlicVirtual41::Base,false},
    {220,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {221,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    {222,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,true},
    {223,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,true},
    {224,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,FusionGarlicVirtual41::Base,false},
    };
    for(const auto& entry:source)if(entry.kind==kind)
    {
        auto next=entry;
        const auto eat=FusionZombieControlPolicy41(kind,FusionControlOperation41::EatGarlic);
        const auto garliced=FusionZombieControlPolicy41(kind,FusionControlOperation41::Garliced);
        const auto convert=[](FusionControlVirtual41 p){return p==FusionControlVirtual41::Base?FusionGarlicVirtual41::Base:
            p==FusionControlVirtual41::Empty?FusionGarlicVirtual41::Empty:FusionGarlicVirtual41::Unsupported;};
        next.eat66=convert(eat);next.garliced67=convert(garliced);result=next;return true;
    }
    // The full actual4.1 virtual table is metadata, not actor admission.
    // Preserve the established reference entries above; bind missing kinds by
    // real source slot66/67 and slot31 identities from the complete inventory.
    if(!FindFusionZombieControl41(kind))return false;
    const auto convert=[](FusionControlVirtual41 p){return p==FusionControlVirtual41::Base?FusionGarlicVirtual41::Base:
        p==FusionControlVirtual41::Empty?FusionGarlicVirtual41::Empty:FusionGarlicVirtual41::Unsupported;};
    auto row=FusionGarlicVirtual41::Base;
    if(kind==44||kind==46||kind==231||kind==244)row=FusionGarlicVirtual41::Empty; // Shared RET3ED8E0.
    if(kind==32||kind==34||kind==209||(kind>=324&&kind<=326))row=FusionGarlicVirtual41::NormalStatusOnly; //699C40.
    if(kind==246)row=FusionGarlicVirtual41::Unsupported; //6A3340 also clears real shooting/attributeCount; unadmitted.
    result={kind,convert(FusionZombieControlPolicy41(kind,FusionControlOperation41::EatGarlic)),
        convert(FusionZombieControlPolicy41(kind,FusionControlOperation41::Garliced)),row,FusionSource41DriverKind(kind)};
    return true;
}
bool FusionSource41EatGarlicAllowed(const FusionGarlicNpcPolicy41& policy,int status,
    bool beforeDying,bool changingRow,bool busy)
{
    return status>=0&&policy.eat66==FusionGarlicVirtual41::Base&&!policy.driver13&&!beforeDying&&
        !changingRow&&!busy&&status!=1&&status!=14;
}
bool FusionSource41GarlicedAllowed(const FusionGarlicNpcPolicy41& policy,int status,
    bool eating,bool changingRow)
{
    return status>=0&&policy.garliced67==FusionGarlicVirtual41::Base&&!policy.driver13&&!eating&&
        !changingRow&&status!=16&&status!=17;
}
bool FusionSource41GarlicChangeRowAllowed(const FusionGarlicNpcPolicy41& policy,int status)
{
    return status>=0&&(policy.changeRow31==FusionGarlicVirtual41::Base||
        (policy.changeRow31==FusionGarlicVirtual41::NormalStatusOnly&&status==0));
}
bool IsFusionGarlicKind(uint16_t kind) { return kind == 29 || kind == 1130 || kind == 1145 || kind == 1146; }
bool ValidateFusionGarlicAction(const GarlicActionState& s, int rows)
{
    if (!RowsValid(rows) || s.faceTicks > kFusionGarlicFaceTicks || !std::isfinite(s.startY) || !std::isfinite(s.targetY)) return false;
    if(s.policy==FusionGarlicPolicy::Source41)
    {
        if(s.moveDurationTicks!=kFusionGarlicMoveTicks||s.moveElapsedTicks)return false;
        const bool target=s.targetRow>=0;
        if(target)
        {if(s.originRow<0||s.originRow>=rows||s.targetRow>=rows||std::abs(int(s.targetRow)-int(s.originRow))>1)return false;}
        else if(s.originRow!=-1||s.targetRow!=-1||s.startY!=0||s.targetY!=0)return false;
        if(s.phase==GarlicActionPhase::Waiting)return s.waitTicks>0&&s.waitTicks<=kFusionGarlicWaitTicks;
        return !s.waitTicks&&!s.certainRow&&(target?s.phase==GarlicActionPhase::Moving:s.phase==GarlicActionPhase::Idle);
    }
    if(s.policy!=FusionGarlicPolicy::Reference231)return false;
    if (s.phase == GarlicActionPhase::Moving)
        return !s.waitTicks && s.moveDurationTicks>=1&&s.moveDurationTicks<=10000&&s.moveElapsedTicks < s.moveDurationTicks && s.originRow >= 0 &&
            s.originRow < rows && s.targetRow >= 0 && s.targetRow < rows && std::abs(int(s.targetRow)-s.originRow) == 1;
    if(s.moveDurationTicks!=kFusionGarlicMoveTicks)return false;
    if (s.originRow != -1 || s.targetRow != -1 || s.startY != 0 || s.targetY != 0 || s.moveElapsedTicks) return false;
    if (s.phase == GarlicActionPhase::Waiting) return s.waitTicks > 0 && s.waitTicks <= kFusionGarlicWaitTicks;
    return s.phase == GarlicActionPhase::Idle && !s.waitTicks && !s.certainRow;
}
bool FusionGarlicActionActive(const GarlicActionState& s) { return s.phase != GarlicActionPhase::Idle || s.faceTicks != 0; }
bool FusionGarlicStopsWalking(const GarlicActionState& s) { return s.policy==FusionGarlicPolicy::Source41?s.waitTicks!=0:s.phase == GarlicActionPhase::Waiting; }
bool FusionGarlicPreventsEating(const GarlicActionState& s)
{
    // Source garlicSpeed0 pauses attack events during Waiting even if the
    // original Garlic died and the native target changed to another plant.
    return s.policy==FusionGarlicPolicy::Source41?s.waitTicks!=0:s.phase == GarlicActionPhase::Waiting || s.phase == GarlicActionPhase::Moving;
}
bool TryGetFusionGarlicBitePlan(uint16_t kind, uint16_t potKind, GarlicBitePlan& plan)
{
    if (!IsFusionGarlicKind(kind)) return false;
    const bool certain = kind == 1130 || potKind == 1130; // The pot is its own under-slot recipient.
    plan = {certain ? 10 : 15,certain};
    return true;
}
bool TryBeginFusionGarlicAction(uint16_t kind, uint16_t potKind, int rows, GarlicActionState& s, int& damage)
{
    GarlicBitePlan plan;
    if (!ValidateFusionGarlicAction(s,rows) || !TryGetFusionGarlicBitePlan(kind,potKind,plan)) return false;
    auto next=s;
    if(next.policy==FusionGarlicPolicy::Source41&&!next.waitTicks){ClearMove(next);next.policy=FusionGarlicPolicy::Reference231;}
    if(next.phase!=GarlicActionPhase::Idle)return false;
    next.phase=GarlicActionPhase::Waiting;next.certainRow=plan.certainRow;next.waitTicks=kFusionGarlicWaitTicks;s=next;
    damage = plan.plantDamage; // Existing face-recovery schedule is independent of the next bite.
    return true;
}
bool TryBeginFusionGarlicTimedAction(int rows,uint16_t wait,bool certain,GarlicActionState& s)
{
    if (!ValidateFusionGarlicAction(s,rows) || !wait || wait>kFusionGarlicWaitTicks) return false;
    auto next=s;
    if(next.policy==FusionGarlicPolicy::Source41&&!next.waitTicks){ClearMove(next);next.policy=FusionGarlicPolicy::Reference231;}
    if(next.phase!=GarlicActionPhase::Idle)return false;
    next.phase=GarlicActionPhase::Waiting;next.waitTicks=wait;next.certainRow=certain;s=next;return true;
}
bool TryGetFusionSource41GarlicBitePlan(uint16_t kind,uint16_t potKind,bool reduced,
    GarlicBitePlan& plan,bool source41)
{
    constexpr uint16_t reviewed[] = {29,914,916,921,923,952,1117,1118,1119,1127,1130,1148,1172,1181,1278,1323,1328,1329,1355,1385,1386,1387,1388,1391,1461};
    if (!source41 || std::find(std::begin(reviewed),std::end(reviewed),kind)==std::end(reviewed)) return false;
    const bool certain=kind==1181||potKind==1130;
    plan={ (reduced?10:15)-(certain?5:0),certain };
    return true;
}
bool TryBeginFusionSource41GarlicAction(uint16_t kind,uint16_t potKind,bool reduced,
    int rows,GarlicActionState& state,int& damage,bool source41)
{
    GarlicBitePlan plan;
    if (!TryGetFusionSource41GarlicBitePlan(kind,potKind,reduced,plan,source41) ||
        !ValidateFusionGarlicAction(state,rows) || state.waitTicks ||
        (state.policy==FusionGarlicPolicy::Reference231&&state.phase!=GarlicActionPhase::Idle)) return false;
    auto next=state;next.policy=FusionGarlicPolicy::Source41;next.phase=GarlicActionPhase::Waiting;
    next.waitTicks=kFusionGarlicWaitTicks;next.certainRow=plan.certainRow;state=next;
    damage=plan.plantDamage;
    return true;
}
bool TryPlanFusionGarlicRow(int row, int rows, bool up, bool down, bool certain, GarlicRowPlan& plan)
{
    if (!RowsValid(rows) || row < 0 || row >= rows) return false;
    up = up && row > 0; down = down && row < rows-1;
    GarlicRowPlan next{row,row};
    if (up && down)
    {
        if (!certain) next = {row-1,row+1};
        else if (rows%2 && row == (rows-1)/2) next = {row+1,row-1};
        else next = {row < rows/2 ? row+1 : row-1,row < rows/2 ? row+1 : row-1};
    }
    else if (up) next = {row-1,row-1};
    else if (down) next = {row+1,row+1};
    plan = next;
    return true;
}
bool TryStartFusionGarlicRow(GarlicActionState& s, int rows, int from, int target, float startY, float targetY)
{
    if (!ValidateFusionGarlicAction(s,rows) || s.phase != GarlicActionPhase::Waiting || s.waitTicks != 1 ||
        from < 0 || from >= rows || target < 0 || target >= rows || std::abs(target-from) > 1 ||
        !std::isfinite(startY) || !std::isfinite(targetY)) return false;
    s.faceTicks = kFusionGarlicFaceTicks;
    if (from == target) ClearMove(s);
    else
    {
        s.phase = GarlicActionPhase::Moving; s.waitTicks = 0; s.moveElapsedTicks = 0;
        s.originRow = static_cast<int8_t>(from); s.targetRow = static_cast<int8_t>(target);
        s.startY = startY; s.targetY = targetY;
    }
    return true;
}
bool TryAdvanceFusionGarlicAction(GarlicActionState& s, int rows, bool paused, float speed, GarlicActionStep& step)
{
    if (!ValidateFusionGarlicAction(s,rows) || s.policy!=FusionGarlicPolicy::Reference231 || !std::isfinite(speed) || speed < 0) return false;
    GarlicActionStep next;
    if (!paused)
    {
        if (s.faceTicks && !--s.faceTicks) next.faceEnded = true;
        if (s.phase == GarlicActionPhase::Waiting)
        {
            if (s.waitTicks > 1) --s.waitTicks;
            else next.rowStartDue = true; // Caller selects/starts the row in this same host update.
        }
        else if (s.phase == GarlicActionPhase::Moving && speed != 0)
        {
            ++s.moveElapsedTicks; next.positionChanged = true; next.targetRow = s.targetRow;
            next.positionY = static_cast<float>(double(s.startY)+(double(s.targetY)-s.startY)*s.moveElapsedTicks/s.moveDurationTicks);
            if (s.moveElapsedTicks == s.moveDurationTicks)
            { next.rowFinished = true; next.positionY = s.targetY; ClearMove(s); }
        }
    }
    step = next;
    return true;
}
bool TryStartFusionSourceRowDuration313(GarlicActionState& s,int rows,int from,int target,float startY,float targetY,float seconds)
{
    if(!ValidateFusionGarlicAction(s,rows)||from<0||from>=rows||target<0||target>=rows||
       std::abs(target-from)>1||!std::isfinite(startY)||!std::isfinite(targetY)||!std::isfinite(seconds)||seconds<=0||seconds>100)return false;
    if(from==target)return true;
    auto next=s;
    if(next.policy==FusionGarlicPolicy::Source41&&!next.waitTicks){ClearMove(next);next.policy=FusionGarlicPolicy::Reference231;}
    if(next.phase!=GarlicActionPhase::Idle)return false;
    next.phase=GarlicActionPhase::Moving;next.certainRow=false;
    next.moveDurationTicks=uint16_t(std::ceil(double(seconds)*100));next.moveElapsedTicks=0;next.waitTicks=0;
    next.originRow=int8_t(from);next.targetRow=int8_t(target);next.startY=startY;next.targetY=targetY;s=next;return true;
}
bool TryAdvanceFusionSource41GarlicAction(GarlicActionState& s,int rows,bool paused,
    float currentY,float targetY,GarlicActionStep& step)
{
    if(!ValidateFusionGarlicAction(s,rows)||s.policy!=FusionGarlicPolicy::Source41||!std::isfinite(currentY)||!std::isfinite(targetY))return false;
    GarlicActionStep next;auto after=s;
    if(!paused)
    {
        if(after.faceTicks&&!--after.faceTicks)next.faceEnded=true;
        if(after.waitTicks>1)--after.waitTicks;else if(after.waitTicks)next.rowStartDue=true;
        if(after.targetRow>=0)
        {
            const float delta=.01f*(targetY-currentY);const float nextY=currentY+delta;
            if(!std::isfinite(delta)||!std::isfinite(nextY))return false;
            next.positionY=nextY;next.positionChanged=nextY!=currentY;next.targetRow=after.targetRow;
        }
    }
    s=after;step=next;return true;
}
bool TryCompleteFusionSource41GarlicWait(GarlicActionState& s,int rows,bool garliced,
    bool changeRow,int from,int target,float currentY,float targetY)
{
    if(!ValidateFusionGarlicAction(s,rows)||s.policy!=FusionGarlicPolicy::Source41||s.waitTicks!=1||
        from<0||from>=rows||target<0||target>=rows||std::abs(target-from)>1||!std::isfinite(currentY)||!std::isfinite(targetY))return false;
    auto next=s;next.waitTicks=0;next.certainRow=false;
    if(garliced)next.faceTicks=kFusionGarlicFaceTicks;
    if(garliced&&changeRow&&target!=from)
    {next.originRow=int8_t(from);next.targetRow=int8_t(target);next.startY=currentY;next.targetY=targetY;}
    next.phase=next.targetRow>=0?GarlicActionPhase::Moving:GarlicActionPhase::Idle;s=next;return true;
}
int FusionGarlicLogicalRow(const GarlicActionState& s, int row)
{ if(s.policy==FusionGarlicPolicy::Source41)return s.targetRow>=0?s.targetRow:row;
  return s.phase == GarlicActionPhase::Moving ? (std::max)(int(s.originRow),int(s.targetRow)) : row; }
int FusionGarlicSortingRow(const GarlicActionState& s, int row)
{ if(s.policy==FusionGarlicPolicy::Source41)return s.targetRow>=0?s.targetRow:row;
  return s.phase == GarlicActionPhase::Moving ? (std::min)(int(s.originRow),int(s.targetRow)) : row; }
}
