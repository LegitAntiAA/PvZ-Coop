#pragma once
#include <cmath>
#include <cstdint>
namespace LawnFusion {
// Hamburger.Shoot1's complete pool, including the three actual FirePeas replacements.
inline bool SourceHamburger243Payload41(uint16_t kind)
{switch(kind){case 0:case 9:case 15:case 21:case 24:case 28:case 37:case 39:case 55:case 59:case 60:case 86:case 25:case 26:case 27:return true;default:return false;}}
inline bool SourceHamburger243FirePayload41(uint16_t kind){return kind>=25&&kind<=27;}
inline bool SourceHamburger243MelonPayload41(uint16_t kind){return kind==59||kind==60||kind==86;}
inline bool SourceHamburger243Stage41(int32_t stage){return stage>=0&&stage<=3;}
inline float SourceHamburger243Interval41(int32_t stage){return stage==0?3.f:stage==3?2.f:2.5f;}
inline int SourceHamburger243Bonus41(int32_t stage){return stage==0?0:stage==1?10:20;}
inline uint16_t SourceHamburger243Food41(int32_t stage){return stage==0?21:stage==1?32:stage==2?1116:65535;}
// Actual Plant.thePlantProduceCountDown and the pending Invoke(ProduceSun,.5).
// CreatePlant.SetPlant455A00 initializes the former with Random.Range(4f,7f).
struct SourceHamburger243_41State {float produceRemaining=0,producePending=-1;};
inline bool SourceHamburger243StateValid41(const SourceHamburger243_41State&s)
{return std::isfinite(s.produceRemaining)&&s.produceRemaining>=-.01f&&s.produceRemaining<=27.f&&
 std::isfinite(s.producePending)&&(s.producePending==-1.f||(s.producePending>=0&&s.producePending<=.5f));}
inline bool SourceHamburger243StateFresh41(const SourceHamburger243_41State&s)
{return s.produceRemaining==0&&s.producePending==-1.f;}
// Source generic BulletMovement filter{SameRowOnly,GroundFilter}; LifeOnly is
// absent here. Bullet.CheckZombie separately rejects current HP<=0.
inline bool SourceHamburger243Ground41(int status)
{switch(status){case 0:case 1:case 2:case 4:case 5:case 6:case 8:case 11:case 14:case 15:case 17:case 18:case 19:case 22:case 25:return true;default:return status>25&&status!=44;}}
}
