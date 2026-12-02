#pragma once
#include "FusionShooterTiming.h"
#include <cstdint>
namespace LawnFusion {
inline bool SourceWindLobber41Kind(uint16_t kind)
{return kind==1359||kind==1360||kind==1361;}
inline bool SourceWindLobber41Payload(int from,uint16_t kind)
{return (from==1359&&kind==52)||(from==1360&&(kind==54||kind==55))||(from==1361&&kind==59);}
inline constexpr double sourceWindLobber41Events[]={double(.25f)};
inline constexpr FusionShooterTimingProfile sourceWindLobber41Timings[]={
 {1359,3.f,sourceWindLobber41Events,1.,double(.5f),true,52,"shoot","Body/Cabbagepult_head"},
 {1360,3.f,sourceWindLobber41Events,1.,double(.5f),true,54,"shoot","Body/Cornpult_body"},
 {1361,3.f,sourceWindLobber41Events,1.,double(.5f),true,59,"shoot","Body/Melonpult_body "},
};
inline const FusionShooterTimingProfile* FindSourceWindLobber41Timing(uint16_t kind)
{for(const auto& p:sourceWindLobber41Timings)if(p.kind==kind)return &p;return nullptr;}
}
