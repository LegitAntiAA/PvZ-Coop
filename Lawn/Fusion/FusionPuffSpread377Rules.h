#ifndef LAWN_FUSION_PUFF_SPREAD377_RULES_H
#define LAWN_FUSION_PUFF_SPREAD377_RULES_H

#include <array>
#include <cstddef>
#include <cstdint>

namespace LawnFusion
{
struct FusionPuffSpread377Offset { int column=0,row=0; };
struct FusionPuffSpread377Plan
{
    std::array<FusionPuffSpread377Offset,6> children{};
    std::size_t count=0;
};

// CreatePlant.SpreadPuff44E7D0/PuffToFume44AD80/PuffToScaredy44AFE0.
// These directional matrix entries dispatch a main incoming7/9 and ordinary
// SmallPuff6 attempts, not a replacement6. Failed neighbor attempts are skipped.
inline bool TryPlanFusionPuffSpread377(uint16_t existing,uint16_t incoming,
    std::size_t puffCount,FusionPuffSpread377Plan& result)
{
    if(existing!=6||(incoming!=7&&incoming!=9)||puffCount<1||puffCount>3)return false;
    FusionPuffSpread377Plan plan;
    if(incoming==7)
    {
        for(std::size_t distance=1;distance<=puffCount;++distance)
            for(std::size_t repeat=distance;repeat<=puffCount;++repeat)
                plan.children[plan.count++]={static_cast<int>(distance),0};
    }
    else
    {
        plan.children[plan.count++]={1,0};
        if(puffCount==3)plan.children[plan.count++]={1,0};
        for(std::size_t pair=1;pair<puffCount;++pair)
        {
            plan.children[plan.count++]={0,1};
            plan.children[plan.count++]={0,-1};
        }
    }
    result=plan;return true;
}
}
#endif
