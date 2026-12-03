#pragma once
#include <cstdint>
namespace LawnFusion {
struct SourceStarSubmit41Profile {uint16_t level,kind;int32_t need;uint8_t result;uint16_t firstCount=0;};
// Exact AdvantureConfig.SubmitPlantConfig817F70 arguments from all72 authored
// CreateMission bodies. This table does not admit a level or a plant factory.
inline constexpr SourceStarSubmit41Profile kSourceStarSubmit41[]={
 {2,1033,5,2},{3,1017,3,2},{4,1003,5,2},{5,4,16,2},
 {13,1065,3,2},{15,1147,5,2},{16,9,10,2},{17,1106,3,2},{18,1236,5,2},
 {27,1347,3,2},{30,1064,3,2},{37,1067,4,2},{40,1082,4,2},{42,24,6,2},{51,1113,5,2},{65,1227,5,2,5},{66,1264,5,2,5}
};
inline const SourceStarSubmit41Profile* FindSourceStarSubmit41(uint16_t level)
{for(const auto&p:kSourceStarSubmit41)if(p.level==level)return &p;return nullptr;}
}
