#pragma once
#include "FusionBatchActionRules.h"
#include <cmath>
namespace LawnFusion {
inline bool SourceCaltrop41Rock(uint16_t k){return k==906||k==1060||k==1074||k==1075||k==1487;}
inline bool SourceCaltrop41Main(uint16_t k){switch(k){case 906:case 970:case 1238:case 1064:case 17:case 1155:case 1060:case 1062:case 1063:case 1074:case 1075:case 1180:case 1415:case 1419:case 1438:return true;default:return false;}}
inline const FusionBatchActionProfile* FindSourceCaltrop41Profile(uint16_t k){static constexpr FusionBatchActionProfile profiles[]={{906,FusionBatchActionFamily::Caltrop,300,false},{970,FusionBatchActionFamily::Caltrop,40,false},{17,FusionBatchActionFamily::Caltrop,20,false},{1060,FusionBatchActionFamily::Caltrop,20,false},{1062,FusionBatchActionFamily::Caltrop,40,false},{1063,FusionBatchActionFamily::Caltrop,20,false},{1064,FusionBatchActionFamily::Caltrop,5,false},{1074,FusionBatchActionFamily::Caltrop,40,false},{1075,FusionBatchActionFamily::Caltrop,40,false},{1155,FusionBatchActionFamily::Caltrop,20,false},{1180,FusionBatchActionFamily::Caltrop,40,false},{1238,FusionBatchActionFamily::Caltrop,20,false},{1415,FusionBatchActionFamily::Caltrop,20,false},{1417,FusionBatchActionFamily::Caltrop,40,false},{1418,FusionBatchActionFamily::Caltrop,80,false},{1419,FusionBatchActionFamily::Caltrop,20,false},{1438,FusionBatchActionFamily::Caltrop,40,false},{1487,FusionBatchActionFamily::Caltrop,120,false}};for(const auto& p:profiles)if(p.kind==k)return &p;return nullptr;}
inline constexpr double event970[]={double(float(0.33333334))};
inline constexpr double event17[]={double(float(0.33333334))};
inline constexpr double event1060[]={double(float(0.33333334)),double(float(0.7))};
inline constexpr double event1062[]={double(float(0.33333334))};
inline constexpr double event1063[]={double(float(0.33333334))};
inline constexpr double event1064[]={double(float(0.5))};
inline constexpr double event1074[]={double(float(0.33333334)),double(float(0.7))};
inline constexpr double event1075[]={double(float(0.33333334)),double(float(0.7))};
inline constexpr double event1155[]={double(float(0.33333334))};
inline constexpr double event1180[]={double(float(0.33333334))};
inline constexpr double event1238[]={double(float(0.33333334))};
inline constexpr double event1415[]={double(float(0.33333334))};
inline constexpr double event1417[]={double(float(0.33333334))};
inline constexpr double event1418[]={double(float(0.41666666))};
inline constexpr double event1419[]={double(float(0.33333334))};
inline constexpr double event1438[]={double(float(0.56666666))};
inline constexpr double event1487[]={double(float(0.18333334))};
inline const FusionShooterTimingProfile* FindSourceCaltrop41Timing(uint16_t k){static const FusionShooterTimingProfile profiles[]={{906,1.0f,event1060,double(float(1.2)),double(float(0.9)),true,0xffff,"attack"},{970,1.5f,event970,1,double(float(0.6666667)),true,0xffff,"attack"},{17,1.0f,event17,1,double(float(0.6666667)),true,0xffff,"attack"},{1060,1.0f,event1060,double(float(1.2)),double(float(0.9)),true,0xffff,"attack"},{1062,1.0f,event1062,1,double(float(0.6666667)),true,0xffff,"attack"},{1063,1.5f,event1063,1,double(float(0.6666667)),true,0xffff,"attack"},{1064,1.5f,event1064,1,double(float(1.0)),true,0xffff,"attack"},{1074,1.0f,event1074,double(float(1.2)),double(float(0.9)),true,0xffff,"attack"},{1075,1.0f,event1075,double(float(1.2)),double(float(0.9)),true,0xffff,"attack"},{1155,1.0f,event1155,1,double(float(0.6666667)),true,0xffff,"attack"},{1180,1.0f,event1180,1,double(float(0.6666667)),true,0xffff,"attack"},{1238,1.0f,event1238,1,double(float(0.6666667)),true,0xffff,"attack"},{1415,1.0f,event1415,1,double(float(0.6666667)),true,0xffff,"attack"},{1417,1.0f,event1417,1,double(float(0.6666667)),true,0xffff,"attack"},{1418,1.5f,event1418,1,double(float(0.6666667)),true,0xffff,"attack"},{1419,1.0f,event1419,1,double(float(0.6666667)),true,0xffff,"attack"},{1438,1.5f,event1438,1,double(float(1.1666666)),true,0xffff,"attack"},{1487,1.0f,event1487,1,double(float(0.6666667)),true,0xffff,"shoot"}};for(const auto& p:profiles)if(p.kind==k)return &p;return nullptr;}
inline bool SourceCaltrop41Target(int s,bool controlled){if(s<0||controlled)return false;switch(s){case 1:case 3:case 7:case 9:case 10:case 12:case 16:case 20:case 21:case 22:case 23:case 24:case 44:return false;default:return true;}}
inline bool SourceCaltrop41FumeTarget(int s,bool controlled){if(s<0||controlled)return false;switch(s){case 3:case 7:case 9:case 10:case 12:case 13:case 16:case 20:case 21:case 23:case 24:case 44:return false;default:return true;}}
inline bool SourceCaltrop41Boss(uint16_t k){constexpr uint16_t kinds[]={43,44,46,212,218,219,220,221,222,223,224,228,229,230,231,234,235,243,244,249,259,260,261,339};for(auto n:kinds)if(n==k)return true;return false;}
inline bool SourceCaltrop41Driver(uint16_t k){constexpr uint16_t kinds[]={14,16,18,31,112,200,201,216,222,223,237,310,311,312,313,314,321,322,323,333,334,335};for(auto n:kinds)if(n==k)return true;return false;}
}
