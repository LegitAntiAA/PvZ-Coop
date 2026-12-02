#pragma once
#include "FusionPlantAttack41Rules.h"
#include <string>
class Plant;class Board;class Zombie;
namespace LawnFusion {
struct NativeSourceZombieData;
bool QueryNativeSourceCampaignPlantCount41(Board*,int&);
bool ApplyNativeSourceCampaignReinforce41(Plant*);
bool ApplyNativeSourceCampaignBoardStart41(Board*,std::string* error=nullptr);
bool ApplyNativeSourceCampaignGameStart41(Board*);
bool ApplyNativeSourceCampaignZombieData41(Board*,Zombie*,bool friendly,NativeSourceZombieData&);
bool CanApplyNativeSourceCampaignZombieData41(Board*,uint16_t kind,bool friendly);
}
