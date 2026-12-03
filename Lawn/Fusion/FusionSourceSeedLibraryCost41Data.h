#pragma once
#include <cstdint>
namespace LawnFusion {
struct SourceSeedLibraryLayout41 {uint16_t kind;uint8_t layout;};
// CoreEnums.ConvertTo<AdvantureCardLayout> by enum NAME, never raw PlantType value.
inline constexpr SourceSeedLibraryLayout41 sourceSeedLibraryLayout41[]={
{0,0},
{1,1},
{2,2},
{3,3},
{4,4},
{5,5},
{256,6},
{1027,7},
{254,8},
{6,9},
{7,10},
{8,11},
{9,12},
{10,13},
{11,14},
{250,15},
{1070,16},
{239,17},
{12,18},
{13,19},
{14,20},
{15,21},
{16,22},
{17,23},
{18,24},
{1060,25},
{253,26},
{19,27},
{20,28},
{21,29},
{22,30},
{23,31},
{24,32},
{25,33},
{1067,34},
{245,35},
{26,36},
{27,37},
{28,38},
{29,39},
{30,40},
{31,41},
{32,42},
{1120,43},
{244,44},
{35,45},
{36,46},
{33,47},
{37,48},
{38,49},
{39,50},
{40,51},
{1247,52},
{233,53},
{41,54},
{42,55},
{43,56},
{44,57},
{211,62},
};
inline bool SourceSeedLibrarySnowSurcharge41(uint16_t kind,bool snow,bool&refundable)
{
 refundable=false;for(const auto&entry:sourceSeedLibraryLayout41)if(entry.kind==kind){
  const int value=entry.layout;const bool snowBasic=value>=45&&value<=57;
  if(!snow)return snowBasic;
  refundable=!snowBasic&&(value+1)%9!=0&&(value+2)%9!=0;return refundable;
 }return false;
}
inline bool SourceSnowBoostCounter41Kind(uint16_t kind)
{switch(kind){case 37:case 947:case 1221:case 1222:case 1227:case 1259:case 1403:return true;default:return false;}}
inline bool SourcePlantwalkerSnowExcluded41(uint16_t kind)
{switch(kind){case 41:case 1465:case 1466:case 1468:case 1475:case 4000:case 4001:return true;default:return false;}}
}
