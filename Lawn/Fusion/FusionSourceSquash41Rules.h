#pragma once
#include "FusionBatchActionRules.h"
namespace LawnFusion {
inline const FusionBatchActionProfile* FindSourceSquash41Profile(uint16_t kind)
{
 static constexpr FusionBatchActionProfile source[]={{248,FusionBatchActionFamily::Squash,1800,false},{1494,FusionBatchActionFamily::Squash,1800,false},{1463,FusionBatchActionFamily::Squash,1800,false},{1502,FusionBatchActionFamily::Squash,2400,false},{1503,FusionBatchActionFamily::Squash,3600,false},{1390,FusionBatchActionFamily::Squash,1800,false},{1501,FusionBatchActionFamily::Squash,1800,false},{965,FusionBatchActionFamily::Squash,3600,false},{1366,FusionBatchActionFamily::Squash,1800,false},{1351,FusionBatchActionFamily::Squash,1800,false},{1441,FusionBatchActionFamily::Squash,900,false},{13,FusionBatchActionFamily::Squash,1800,false},{1057,FusionBatchActionFamily::Squash,1800,false},{1253,FusionBatchActionFamily::Squash,3240,false},{1229,FusionBatchActionFamily::Squash,1800,false},{1354,FusionBatchActionFamily::Squash,1800,false},{1392,FusionBatchActionFamily::Squash,1800,false},{1344,FusionBatchActionFamily::Squash,1800,false},{1054,FusionBatchActionFamily::Squash,1800,false},{1228,FusionBatchActionFamily::Squash,1800,false},{1345,FusionBatchActionFamily::Squash,1800,false}};
 for(const auto& p:source)if(p.kind==kind)return &p;return nullptr;
}
inline float SourceSquash41SearchRange(uint16_t kind){return kind==1390?4.f:(kind==965||kind==1054||kind==1344||kind==1345)?8.f:kind==1354?4.f:3.f;}
// Actual IceStatus888D80, independent of the primary Squash hit predicate.
inline bool SourceSquash41IceStatus(int status)
{
 if(status<0||status==44)return false;
 switch(status){case 3:case 7:case 9:case 10:case 12:case 13:case 16:case 20:case 21:case 23:case 24:return false;default:return true;}
}
// Source1392 serialized WaterPlants category.
inline bool SourceSquash41WaterKind(uint16_t kind){return kind==1392;}
// Actual ThrowLandStatus88A490; intentionally differs from Plant.CheckZombie.
inline bool SourceSquash41SearchStatus(int status)
{
 if(status<0||status==3||status==44)return false;
 if(status<9||status>24)return true;
 switch(status){case 11:case 14:case 15:case 17:case 18:case 19:case 22:return true;default:return false;}
}
// Actual Squash.AttackZombie: (Plant.CheckZombie OR Balloon7), same row.
inline bool SourceSquash41HitStatus(int status,bool controlled)
{
 if(status<0||controlled)return false;
 switch(status){case 3:case 9:case 10:case 12:case 16:case 20:case 21:case 22:case 23:case 24:case 44:return false;default:return true;}
}
}
