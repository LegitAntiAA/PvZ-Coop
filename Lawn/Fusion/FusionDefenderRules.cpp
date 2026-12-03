#include "FusionDefenderRules.h"
#include "FusionExtras268Rules.h"
#include "FusionCatalog.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace LawnFusion
{
namespace
{
constexpr FusionDefenderProfile profiles[] = {
    {1460,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,25,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {5005,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,550,9000,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1474,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,150,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1442,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,275,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1404,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,125,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1405,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,625,3000,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1493,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,100,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1454,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,150,3000,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1091,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,225,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1299,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,8000,175,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1371,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,250,5000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1092,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,225,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1097,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,8000,275,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1098,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,275,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1099,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,275,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {935,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,8000,325,5000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {931,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,16000,450,5000,FusionDefenderBite::None,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
    {913,FusionDefenderFamily::TallNut,FusionDefenderLayer::Body,32000,350,9000,FusionDefenderBite::None,{"tnf1","tnf2","tnf3"},kDefenderPendingNone},
    {925,FusionDefenderFamily::TallNut,FusionDefenderLayer::Body,32000,350,9000,FusionDefenderBite::None,{"ObsidianPotatoNut_body","ObsidianPotatoNut_body2","ObsidianPotatoNut_body3"},kDefenderPendingNone},
    {978,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,350,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {936,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,9999,5000,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1029,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,8000,100,5000,FusionDefenderBite::None,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingEquipment},
    {1048,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,4000,150,3000,FusionDefenderBite::ReflectHalf,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
    {1189,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,4000,125,3000,FusionDefenderBite::Cold,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
    {1027,FusionDefenderFamily::TallNut,FusionDefenderLayer::Body,8000,125,5000,FusionDefenderBite::None,{"tnf1","tnf2","tnf3"},kDefenderPendingEquipment},
    {1028,FusionDefenderFamily::TallNut,FusionDefenderLayer::Body,16000,175,5000,FusionDefenderBite::None,{"tnf1","tnf2","tnf3"},kDefenderPendingEquipment},
    {1039,FusionDefenderFamily::TallNut,FusionDefenderLayer::Body,8000,200,5000,FusionDefenderBite::Cold,{"tnf1","tnf2","tnf3"},kDefenderPendingNone},
    {1073,FusionDefenderFamily::TallNut,FusionDefenderLayer::Body,8000,250,5000,FusionDefenderBite::Fire,{"tnf1","tnf2","tnf3"},kDefenderPendingNone},
    {27,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,25,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1112,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,100,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1114,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,100,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1125,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,100,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1130,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,50,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1136,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,0,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1137,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,9999,9000,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1184,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,25,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1145,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,600,75,750,FusionDefenderBite::None,{"Garlic_body1","Garlic_body2","Garlic_body3"},kDefenderPendingNone},
    {1146,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,900,125,1500,FusionDefenderBite::None,{"Garlic_body1","Garlic_body2","Garlic_body3"},kDefenderPendingNone},
    {1133,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,100,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingUmbrella},
    {24,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,125,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1091,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,225,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1087,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,150,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1190,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,150,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1088,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,225,3000,FusionDefenderBite::ReflectFull,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1089,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,250,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingStar},
    {1164,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,275,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingZombieCherry}
};
// Only this reviewed source4.1 cohort uses these profiles; legacy IDs retain
// their existing table, public iteration indices and damage behavior.
constexpr FusionDefenderProfile source41Profiles[] = {
    {1202,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,175,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1372,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,100,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {226,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,75,1500,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1205,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,200,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {967,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,350,9000,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1318,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,225,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1327,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,275,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1350,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,200,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1413,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,250,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1435,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,400,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1436,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,200,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1355,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,300,150,3000,FusionDefenderBite::None,{"Garlic_body1","Garlic_body2","Garlic_body3"},kDefenderPendingNone},
    {1380,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,75,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1243,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,175,3000,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1437,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,125,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1287,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,75,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {310,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,64000,750,9000,FusionDefenderBite::None,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
    {1324,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,175,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1129,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,4000,100,5000,FusionDefenderBite::None,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
    {234,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,32000,400,9000,FusionDefenderBite::None,{"ObsidianPotatoNut_body","ObsidianPotatoNut_body2","ObsidianPotatoNut_body3"},kDefenderPendingNone},
    {1190,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,150,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1257,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,4000,175,3000,FusionDefenderBite::None,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
    {1164,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,275,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1352,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,425,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1003,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,4000,200,5000,FusionDefenderBite::None,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
    {1010,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,4000,75,3000,FusionDefenderBite::None,{"PotatoMine_body","PotatoMine_body2","PotatoMine_body3"},kDefenderPendingNone},
    {1236,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,4000,175,5000,FusionDefenderBite::None,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
    {1444,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,125,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1285,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,8000,100,3000,FusionDefenderBite::None,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
    {1310,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,4000,75,3000,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1255,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,4000,150,3000,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1313,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,4000,75,3000,FusionDefenderBite::None,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
    {308,FusionDefenderFamily::TallNut,FusionDefenderLayer::Body,640000,900,9000,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1266,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,32000,325,5000,FusionDefenderBite::None,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
    {1195,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,25,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1309,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,4000,75,3000,FusionDefenderBite::None,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
    {1357,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,25,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1263,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,4000,150,3000,FusionDefenderBite::Butter,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
    {1284,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,6000,75,3000,FusionDefenderBite::None,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
    {3,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,4000,50,3000,FusionDefenderBite::None,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
    {24,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,125,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {27,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,25,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1027,FusionDefenderFamily::TallNut,FusionDefenderLayer::Body,8000,125,5000,FusionDefenderBite::None,{"tnf1","tnf2","tnf3"},kDefenderPendingNone},
    {1028,FusionDefenderFamily::TallNut,FusionDefenderLayer::Body,16000,175,5000,FusionDefenderBite::None,{"tnf1","tnf2","tnf3"},kDefenderPendingNone},
    {1029,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,8000,100,5000,FusionDefenderBite::None,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
    {1073,FusionDefenderFamily::TallNut,FusionDefenderLayer::Body,8000,250,5000,FusionDefenderBite::Fire,{"tnf1","tnf2","tnf3"},kDefenderPendingNone},
    {1088,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,250,3000,FusionDefenderBite::ReflectFull,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1089,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,250,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1112,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,100,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1114,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,100,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1125,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,100,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1130,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,50,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1133,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,100,750,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1189,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,4000,125,3000,FusionDefenderBite::Cold,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
    {1200,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,2000,150,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1235,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,4000,175,3000,FusionDefenderBite::Fire,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
    {1278,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,4000,100,3000,FusionDefenderBite::None,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
    {1283,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,4000,50,3000,FusionDefenderBite::None,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
    {1289,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,125,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1311,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,75,3000,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1323,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,175,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1334,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,125,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1352,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,425,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1444,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,125,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone},
    {1454,FusionDefenderFamily::Pot,FusionDefenderLayer::Under,300,150,3000,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
    {1048,FusionDefenderFamily::WallNut,FusionDefenderLayer::Body,4000,150,3000,FusionDefenderBite::ReflectHalf,{"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"},kDefenderPendingNone},
};

}
const FusionDefenderProfile* FindFusionDefenderProfile(uint16_t kind)
{
    static const FusionDefenderProfile sourcePumpkins[]={
        {1349,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,125,3000,FusionDefenderBite::None,{nullptr,nullptr,nullptr},kDefenderPendingNone},
        {1464,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,225,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone}};
    if(FusionUsesSource41Plant(kind))for(const auto& row:sourcePumpkins)if(row.kind==kind)return &row;
    static const FusionDefenderProfile torchPumpkin={1288,FusionDefenderFamily::Pumpkin,FusionDefenderLayer::Pumpkin,4000,300,3000,FusionDefenderBite::None,{"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"},kDefenderPendingNone};
    if(kind==1288&&FusionUsesSource41Plant(1288))return &torchPumpkin;
    // Keep the native policy and source-root child names; refresh numeric
    // fields from the same authoritative source catalog used by seed packets.
    static const auto sourceProfiles=[] {
        auto result=std::to_array(profiles);
        for(auto& row:result)if(FusionUsesSource41Plant(row.kind))
            if(const auto* definition=FusionFindPlant(row.kind);definition&&definition->hasStats)
            {
                row.maxHealth=definition->maxHealth;row.sunCost=definition->sunCost;
                row.rechargeTicks=static_cast<int>(std::ceil(double(definition->rechargeSeconds)*100.0));
            }
        return result;
    }();
    if(FusionUsesSource41Plant(kind))for(const auto& row:source41Profiles)if(row.kind==kind)return &row;
    for(size_t i=0;i<std::size(profiles);++i)if(profiles[i].kind==kind)
        return FusionUsesSource41Plant(kind)?&sourceProfiles[i]:&profiles[i];
    if(const auto* extra=FindFusionExtras268DefenderProfile(kind))return extra;
    return nullptr;
}
const FusionDefenderProfile* FusionDefenderProfileAt(std::size_t index)
{
    constexpr auto count=sizeof(profiles)/sizeof(profiles[0]);
    if(index<count)return FindFusionDefenderProfile(profiles[index].kind);
    if(index==count)return FindFusionExtras268DefenderProfile(1129);
    index-=count+1;
    for(const auto& row:source41Profiles)if(FusionUsesSource41Plant(row.kind))
    {bool existing=false;for(const auto& legacy:profiles)if(legacy.kind==row.kind)existing=true;
     if(!existing){if(!index)return &row;--index;}}
    return nullptr;
}
std::size_t FusionDefenderProfileCount()
{
    auto count=sizeof(profiles)/sizeof(profiles[0])+1;
    for(const auto& row:source41Profiles)if(FusionUsesSource41Plant(row.kind))
    {bool existing=false;for(const auto& legacy:profiles)if(legacy.kind==row.kind)existing=true;if(!existing)++count;}
    return count;
}
bool FusionDefenderHasDamageStages(uint16_t kind)
{ const auto* profile = FindFusionDefenderProfile(kind); return profile && profile->damageNodes[0]; }
bool TryGetFusionDefenderDamageStage(int health, int maximum, uint8_t previous, uint8_t& stage)
{
    if (maximum <= 0 || health > maximum || previous > 2) return false;
    const int low = maximum/3, high = static_cast<int>(static_cast<int64_t>(maximum)*2/3);
    uint8_t next = previous;
    if (health > high) next = 0;
    else if (health > low && health < high) next = 1;
    else if (health < low) next = 2;
    stage = next;
    return true;
}
bool TryGetFusionSource41CounterBite50(uint16_t kind,FusionDefenderBiteEffect& out)
{
    if(!FusionUsesSource41Plant(kind)||(kind!=1048&&kind!=1088&&kind!=1110))return false;
    FusionDefenderBiteEffect next;next.shieldlessDamage=50;out=next;return true;
}
bool TryGetFusionDefenderBiteEffect(uint16_t kind, int bite, FusionDefenderBiteEffect& effect)
{
    const auto* row = FindFusionDefenderProfile(kind);
    if (!row || bite <= 0) return false;
    FusionDefenderBiteEffect next;
    if(FusionUsesSource41Plant(kind)&&kind==1088)next.shieldlessDamage=50;
    else if (row->bite == FusionDefenderBite::ReflectHalf) next.shieldlessDamage = bite/2;
    else if (row->bite == FusionDefenderBite::ReflectFull) next.shieldlessDamage = bite;
    else if (row->bite == FusionDefenderBite::Cold) { next.chilledTicks = 1000; next.coldLevels = 10; }
    else if (row->bite == FusionDefenderBite::Fire) { next.shieldlessDamage = 20; next.warm = true; }
    if(row->bite==FusionDefenderBite::Butter)next.butteredTicks=200;
    effect = next;
    return true;
}
bool TryGetFusionDefenderButterTicks(uint16_t kind,int remainingTicks,int& appliedTicks)
{
    const auto* row=FindFusionDefenderProfile(kind);
    if(!row||row->bite!=FusionDefenderBite::Butter||remainingTicks<0)return false;
    appliedTicks=(std::max)(remainingTicks,200);return true;
}
bool FusionDefenderBlocksPotDamage(uint16_t kind, bool carrying, int type)
{
    const auto* row = FindFusionDefenderProfile(kind);
    // Only source-known mapped damage callers opt in; unknown native events do not.
    return row && row->layer == FusionDefenderLayer::Under && carrying &&
        (FusionUsesSource41Plant(kind)?type!=0:type>0&&type<=2);
}
int FusionDefenderElementRecovery(uint16_t kind, FusionDefenderElement element)
{
    if (element == FusionDefenderElement::Freeze && kind == 1039) return 1000;
    if (element == FusionDefenderElement::Fire && kind == 1073) return 3000;
    return 0;
}
bool TryGetFusionDefenderBucketEffect(uint16_t kind, int bucket, FusionDefenderBucketEffect& effect)
{
    if (bucket < 0 || bucket > 10) return false;
    FusionDefenderBucketEffect next;
    if (kind == 1027 && bucket == 1) next.replacementKind = 1028;
    else if (kind == 1028 || kind == 1029) next.recoverHealth = 500;
    else return false;
    effect = next;
    return true;
}
float FusionDefenderLobberInterval(uint16_t kind, uint16_t pot, float original)
{
    if (pot != 1112 || !std::isfinite(original) || original <= 0) return original;
    if(FusionUsesSource41Plant(pot))
    {
        switch(kind){
        case 26:case 952:case 1113:case 1118:case 1124:case 1134:case 1135:case 1281:case 1375:case 1378:case 1398:return 2.f;
        case 914:case 934:case 955:case 1439:return 1.5f;
        case 1111:case 1126:return 3.33f;
        case 1399:return 10.f;
        case 1491:return .67f;
        default:return original; //1499 unsupported own source context; not admitted.
        }
    }
    switch (kind)
    {
    case 26: case 1113: case 1118: case 1124: case 1134: case 1135: return 2.0f;
    case 1111: case 1126: return 3.33f;
    case 914: case 934: return 1.5f;
    default: return original;
    }
}
int FusionDefenderCornDenominator(uint16_t kind, uint16_t pot, int original)
{
    if (pot != 1114 || original <= 0) return original;
    if(FusionUsesSource41Plant(pot))return 2; // Source UniqueEffect writes the shared kernel-ratio field for every occupant.
    switch (kind)
    {
    case 28: case 914: case 1113: case 1117: case 1121: case 1126: case 1138: case 1139: return 2;
    default: return original;
    }
}
bool FusionDefenderMelonEnhanced(uint16_t kind, uint16_t pot)
{
    if (pot != 1125) return false;
    switch (kind)
    {
    case 32: case 914: case 1116: case 1119: case 1121: case 1124: case 1126: case 1149:
    case 1141: case 1142: return true; // MoneyMelon inherits the live MelonPotEffect call.
    default: return false;
    }
}
bool TryGetFusionSource41DefenderFeed(uint16_t kind,uint16_t incoming,int health,int maximum,int& recovered)
{
 if(kind!=1334||incoming!=19||!FusionUsesSource41Plant(kind)||health<=0||maximum<=0||health>maximum)return false;
 recovered=int((std::min)(int64_t(maximum),int64_t(health)+maximum/3));return true;
}

}
