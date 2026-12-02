#ifndef LAWN_FUSION_SEA_LANTERN267_RULES_H
#define LAWN_FUSION_SEA_LANTERN267_RULES_H
#include <cstdint>
#include "FusionAttributeClock41Rules.h"
namespace LawnFusion
{
constexpr int kFusionSeaLantern267GrowthTicks=3001;
inline bool SourceLantern41Kind(uint16_t k){return k==20||k==1078||k==1195||k==1309||k==1379||k==1338||k==1341||k==982||k==949;}
inline bool SourceLantern41ClockKind(uint16_t k){return k==1078||k==1309||k==1338||k==1341||k==949;}
inline bool SourceLantern41ClockValid(uint16_t k,const SourceAttributeClock41& c){
 if(!SourceLantern41ClockKind(k))return SourceAttributeClock41Valid(c)&&!c.ready;
 const float limit=k==1078?30.f:k==1309?15.f:k==1341||k==949?3.f:1.f;
 return c.ready&&SourceAttributeClock41Valid(c)&&c.remaining>=0&&c.remaining<=limit&&c.last>=0&&c.last<=limit&&c.maximum==-1&&!c.completionPending&&!c.revision;
}
bool FusionSeaLantern267StateValid(uint16_t kind,uint32_t count,uint16_t rage,uint16_t bag,
    uint8_t mode,int productionTicks,int pendingTicks);
int FusionSeaLantern267LightRadius(uint8_t mode);
}
#endif
