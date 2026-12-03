#pragma once
#include "FusionSourceLittleSquash41Rules.h"
#include "FusionPlantDamage41Rules.h"
namespace LawnFusion {
inline bool SourceSquashPumpkin1202Report41(uint16_t kind)
{return SourceLittleSquashReport28_41(kind);}
inline uint8_t SourceSquashPumpkin1202Variant41(uint16_t kind)
{switch(kind){case 902:return 2;case 248:return 3;case 1343:return 4;case 965:return 5;case 1363:return 6;default:return 1;}}
inline int SourceSquashPumpkin1202Damage41(uint16_t kind,int raw,int level)
{
 if(kind==902)return 1800;if(kind==1059)return 225;
 if(kind==1343||kind==1363)return raw;
 // Source first multiplies the damage by .125, then by (level*.5+1).
 if(kind==965)return PlantDamageSourceInt32((float(level)*.5f+1.f)*(float(raw)*.125f));
 return raw/8;
}
}
