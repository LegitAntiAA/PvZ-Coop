#ifndef LAWN_FUSION_ACTION266_RULES_H
#define LAWN_FUSION_ACTION266_RULES_H
#include "FusionShooterTiming.h"
#include <cstdint>
namespace LawnFusion
{
bool IsFusionAction266Kind(uint16_t kind);
bool IsFusionAction266Gloom(uint16_t kind);
// Actual Plant.AttackLandZombie4CB3B0 jump-table; SearchUnique49 additionally
// rejects status1. No blanket head/flying/captured/beforeDying inference.
inline bool SourceGloomStatus41(int status,bool controlled,bool attackLand=false){
 if(controlled||(!attackLand&&status==1))return false;
 switch(status){case 3:case 7:case 9:case 10:case 12:case 16:case 20:case 21:case 22:case 23:case 24:case 44:return false;default:return true;}
}
bool IsFusionAction266Rock(uint16_t kind);
const FusionShooterTimingProfile* FindFusionAction266TimingProfile(uint16_t kind);
bool FusionAction266PlantStateValid(uint16_t kind,uint32_t shots,uint16_t rage,uint16_t bag,uint8_t mode);
float FusionAction266MaximumDuration(uint16_t kind,float speed);
bool FusionAction266GloomTouches(uint16_t kind,int rowDelta,double shadowX,double shadowY,
    double targetX,double targetY,double width,double height);
bool TryGetFusionAction266RockStage(int health,int maximum,uint8_t& stage);
bool TryGetFusionAction266LanternHeal(int sourceLightLevel,int& amount);
bool TryGetFusionAction266Ticks(double seconds,float speed,int& ticks);
// Exact current97 effective virtual57 SetJalaed, ordinary source41 profile.
bool TryGetFusionSource41JalaPolicy(uint16_t kind,bool& allowed);

}
#endif
