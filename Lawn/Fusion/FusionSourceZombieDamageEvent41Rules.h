#pragma once
#include "FusionPlantTags41.h"
namespace LawnFusion {
inline bool SourceZombieDamageEvent41Report(int report)
{
 // Actual TypeConfiguration category25 VirtualPlants, pinned 4.1 assets.
 return report>=0&&!(report>=261&&report<=275);
}
inline bool SourceZombieDamageEvent41IceReport(int report)
{
 if(!SourceZombieDamageEvent41Report(report))return false;
 // TypeMgr.IsIcePlant = GetSnowPlants.Contains || category22.Contains.
 for(const auto& row:Source41Generated::plantTags41)if(row.kind==report)
  return row.snow||(row.categoryMask&Source41Generated::Tag41_icePlant)!=0;
 return false;
}
}
