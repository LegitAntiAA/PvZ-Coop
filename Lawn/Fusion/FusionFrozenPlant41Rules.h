#pragma once
#include <cstdint>
#include <cmath>
namespace LawnFusion {
// Source GridItem8 owns this finite state on one real native GridItem.
struct NativeFrozenPlant41State {
    uint16_t kind=65535;
    uint32_t birthOrder=0; // Actual frozenList insertion order, independent of pool-slot reuse.
    float health=2000,maxHealth=2000,flash=0;
    int32_t fireCount=0;
    uint8_t team=0,deathTeam=0;
    bool fired=false,set=false,saved=false,savedStarUp=false;
    int32_t savedHealth=0,savedShield=0,savedCount=0,savedStage=0;
    uint8_t owner=255,randomOrigin=0;
    uint16_t packet=0,firstParent=65535,secondParent=65535;
};
inline bool NativeFrozenPlant41StateValid(const NativeFrozenPlant41State& s) {
    return s.kind!=65535&&std::isfinite(s.health)&&std::isfinite(s.maxHealth)&&s.maxHealth>0&&s.health<=s.maxHealth&&
        std::isfinite(s.flash)&&s.flash>=0&&s.flash<=.2f&&s.fireCount>=0&&s.team<=1&&s.deathTeam<=1&&
        s.savedShield>=0&&(s.owner<4||s.owner==255)&&s.randomOrigin<=10&&(!s.randomOrigin||s.packet);
}
inline bool NativeFrozenPlant41Bamboo(uint16_t kind) {switch(kind){case 39:case 947:case 980:case 1258:case 1259:case 1260:case 1264:case 1402:return true;default:return false;}}
constexpr unsigned kNativeFrozenPlant41WireBytes=52;
template<class Buffer> void WriteNativeFrozenPlant41(Buffer& b,const NativeFrozenPlant41State& s) {
 b.WriteU16(s.kind);b.WriteU32(s.birthOrder);b.WriteF32(s.health);b.WriteF32(s.maxHealth);b.WriteU8(s.fired);b.WriteI32(s.fireCount);
 b.WriteU8(s.team);b.WriteU8(s.deathTeam);b.WriteU8(s.set);b.WriteF32(s.flash);b.WriteU8(s.saved);
 b.WriteI32(s.savedHealth);b.WriteI32(s.savedShield);b.WriteI32(s.savedCount);b.WriteI32(s.savedStage);b.WriteU8(s.savedStarUp);
 b.WriteU8(s.owner);b.WriteU16(s.packet);b.WriteU8(s.randomOrigin);b.WriteU16(s.firstParent);b.WriteU16(s.secondParent);
}
template<class Buffer> bool ReadNativeFrozenPlant41(Buffer& b,NativeFrozenPlant41State& s) {
 if(b.Remaining()<kNativeFrozenPlant41WireBytes)return false;
 s.kind=b.ReadU16Or();s.birthOrder=b.ReadU32Or();s.health=b.ReadF32Or();s.maxHealth=b.ReadF32Or();const auto fired=b.ReadU8Or();s.fired=fired!=0;s.fireCount=b.ReadI32Or();
 s.team=b.ReadU8Or();s.deathTeam=b.ReadU8Or();const auto set=b.ReadU8Or();s.set=set!=0;s.flash=b.ReadF32Or();const auto saved=b.ReadU8Or();s.saved=saved!=0;
 s.savedHealth=b.ReadI32Or();s.savedShield=b.ReadI32Or();s.savedCount=b.ReadI32Or();s.savedStage=b.ReadI32Or();const auto star=b.ReadU8Or();s.savedStarUp=star!=0;
 s.owner=b.ReadU8Or();s.packet=b.ReadU16Or();s.randomOrigin=b.ReadU8Or();s.firstParent=b.ReadU16Or();s.secondParent=b.ReadU16Or();
 return fired<=1&&set<=1&&saved<=1&&star<=1&&NativeFrozenPlant41StateValid(s);
}
}
