#pragma once
#include "FusionCampaign41Registry.h"
namespace LawnFusion {
struct FusionCampaign41Geometry {uint8_t background=0,rows=0,waterRows=0;};
inline bool TryFusionCampaign41Geometry(const FusionCampaign41Descriptor&d,FusionCampaign41Geometry&out)
{
 if(d.columns!=10)return false;FusionCampaign41Geometry g;
 switch(d.scene){
 case 0:g={0,5,0};break;case 1:g={1,5,0};break;
 case 2:g={2,6,12};break;case 3:g={3,6,12};break;case 4:g={4,5,0};break;
 case 18:g={0,5,0};break;case 20:g={0,6,0};break;case 40:g={1,5,0};break;
 case 21:g={2,6,51};break; // MapData_cs.SceneSettings8A1F10: water0/1/4/5, land2/3.
 default:return false;
 }
 if(g.rows!=d.rows)return false;out=g;return true;
}
}
