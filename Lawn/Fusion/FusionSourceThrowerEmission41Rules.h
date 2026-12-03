#pragma once
#include <cstdint>
namespace LawnFusion {
// Current admitted real Thrower inheritance + this8. Emission only: this
// table never supplies fake Animator timings to other actors' controllers.
struct SourceThrowerEmission41Profile {uint16_t kind,primary,secondary;float flight;const char*muzzle;bool melonPot;};
inline constexpr SourceThrowerEmission41Profile sourceThrowerEmission41Profiles[]={
 {1342,52,0,1.5f,"Cabbagepult_cabbage _2",false},
 {966,188,0,1.5f,"Cabbagepult_cabbage _2",false},
 {943,140,141,1.5f,"Tground",false},
 {914,72,0,1.5f,"Shoot",true},
 {952,159,0,1.5f,"main/basket/zidan",true},
 {940,111,0,1.5f,"Shoot",true},
 {1496,264,0,1.5f,"Body/PeaHead/Mouth/Shoot",true},
 {1499,266,0,1.5f,"Body/PeaHead/Mouth/Shoot",false},
 {26,52,0,1.5f,"Shoot",false},
 {28,54,55,1.5f,"Shoot",false},
 {32,59,0,1.5f,"Shoot",true},
 {38,132,133,1.5f,"ice1",false},
 {1111,53,0,1.5f,"Shoot",false},
 {1113,56,57,1.5f,"Shoot",false},
 {1116,60,0,1.5f,"Shoot",true},
 {1117,61,62,1.5f,"Shoot",false},
 {1118,63,0,1.5f,"Shoot",false},
 {1119,64,0,1.5f,"Shoot",true},
 {1121,66,67,1.5f,"Shoot",true},
 {1124,70,0,1.5f,"Shoot",true},
 {1126,71,0,1.5f,"Shoot",true},
 {1134,74,0,1.5f,"Shoot",false},
 {1135,75,0,1.5f,"Shoot",false},
 {1138,76,78,1.5f,"Shoot",false},
 {1139,77,79,1.5f,"Shoot",false},
 {1141,81,0,1.5f,"Shoot",true},
 {1142,82,0,1.5f,"Shoot",true},
 {1149,86,0,1.5f,"Shoot",true},
 {1196,103,0,1.5f,"Shoot",true},
 {1203,112,113,1.5f,"Shoot",false},
 {1209,117,118,1.5f,"Shoot",false},
 {1210,119,120,1.0f,"Cabbagepult_basket/Cornpult_kernal",false},
 {1211,121,122,1.5f,"Shoot",false},
 {1280,156,0,1.5f,"Sprites/top/H/zidan1",false},
 {1281,157,0,1.5f,"Sprites/top/H/zidan1",false},
 {1286,158,0,1.5f,"Shoot",false},
 {1314,172,0,1.5f,"Shoot",true},
 {1315,173,0,1.5f,"Shoot",true},
 {1316,174,0,1.5f,"Shoot",true},
 {1343,186,0,1.5f,"Cabbagepult_cabbage/Cabbagepult_cabbage_1",true},
 {1363,196,197,1.5f,"Cabbagepult_cabbage/Cabbagepult_cabbage_1",false},
 {1375,200,0,1.5f,"Shoot",false},
 {1376,201,202,1.5f,"Shoot",false},
 {1378,203,0,1.5f,"Shoot",false},
 {1398,211,0,1.5f,"Shoot",false},
 {1399,219,0,1.5f,"Shoot",false},
 {1400,220,221,1.5f,"Shoot",false},
 {1408,223,0,1.5f,"Shoot",true},
 {1411,225,226,1.5f,"Shoot",false},
 {1433,59,0,1.5f,"Shoot",true},
 {1434,54,55,1.5f,"Shoot",false},
 {1439,242,0,1.5f,"Shoot",false},
 {1489,258,0,1.5f,"Shoot",false},
 {1490,259,0,1.5f,"Shoot",false},
 {1491,260,0,1.5f,"Shoot",false},
};
inline const SourceThrowerEmission41Profile* FindSourceThrowerEmission41(uint16_t kind)
{for(const auto&p:sourceThrowerEmission41Profiles)if(p.kind==kind)return&p;return nullptr;}
inline bool SourceThrowerEmissionSputter41(uint16_t kind)
{if(!kind)return false;for(const auto&p:sourceThrowerEmission41Profiles)if(p.melonPot&&p.primary==kind)return true;return false;}
}
