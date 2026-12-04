#include "FusionLobberRules.h"
#include "FusionShooterTiming.h"
#include "FusionCannon268Rules.h"
#include "FusionSolar269Rules.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <cstring>
namespace LawnFusion
{
namespace
{
constexpr FusionLobberProfile source41Profiles[] = {
    {914,72,PROJECTILE_MELON,120,0,0},{914,252,PROJECTILE_MELON,120,0,0,true},
    {952,159,PROJECTILE_MELON,60,0,0},
    {952,160,PROJECTILE_KERNEL,20,0,0},{952,161,PROJECTILE_BUTTER,40,0,0,true},
    {952,162,PROJECTILE_CABBAGE,40,0,0},{952,163,PROJECTILE_MELON,80,0,0},
    {940,111,PROJECTILE_MELON,300,0,0,false},
    {1227,137,PROJECTILE_CABBAGE,0,0,0},
    {1496,264,PROJECTILE_MELON,60,0,0},
    {1499,266,PROJECTILE_CABBAGE,40,0,0},
    {1500,268,PROJECTILE_MELON,80,0,0},
    {1210,119,PROJECTILE_KERNEL,80,0,0,false},{1210,120,PROJECTILE_BUTTER,80,0,0,true},
    {1343,186,PROJECTILE_MELON,120,0,0,false},
    {1363,196,PROJECTILE_KERNEL,60,0,0,false},{1363,197,PROJECTILE_BUTTER,60,0,0,true},
    {1375,200,PROJECTILE_CABBAGE,40,0,0,false},
    {1378,203,PROJECTILE_CABBAGE,60,0,0,false},
    {1411,225,PROJECTILE_KERNEL,40,0,0,false},{1411,226,PROJECTILE_BUTTER,40,0,0,true},
    {1439,242,PROJECTILE_CABBAGE,40,0,0,false},
    {1491,260,PROJECTILE_CABBAGE,0,0,0,false},
    {957,176,PROJECTILE_WINTERMELON,300,0,0,false},
    {1286,158,PROJECTILE_MELON,120,0,0,false},
    {1398,211,PROJECTILE_CABBAGE,60,0,0,false},
    {1408,223,PROJECTILE_MELON,1800,0,0,false},
    {1196,103,PROJECTILE_MELON,120,0,0,false},
    {1203,112,PROJECTILE_KERNEL,20,0,0,false},{1203,113,PROJECTILE_BUTTER,40,0,0,true},
    {1434,54,PROJECTILE_KERNEL,20,0,0,false},{1434,55,PROJECTILE_BUTTER,40,0,0,true},
    {38,132,PROJECTILE_CABBAGE,20,0,0,false},{38,133,PROJECTILE_CABBAGE,20,0,0,true},
    {28,54,PROJECTILE_KERNEL,20,0,0,false},
    {28,55,PROJECTILE_BUTTER,40,0,0,true},
    {1376,201,PROJECTILE_KERNEL,20,0,0,false},
    {1376,202,PROJECTILE_BUTTER,40,0,0,true},
    {1209,117,PROJECTILE_KERNEL,60,0,0,false},
    {1209,118,PROJECTILE_BUTTER,80,0,0,true},
    {1211,121,PROJECTILE_KERNEL,80,0,0,false},
    {1211,122,PROJECTILE_BUTTER,100,0,0,true},
    {1280,156,PROJECTILE_MELON,80,0,0,false},
    {1281,157,PROJECTILE_CABBAGE,40,0,0,false},
    {1314,172,PROJECTILE_MELON,120,0,0,false},
    {1315,173,PROJECTILE_MELON,200,0,0,false},
    {1489,258,PROJECTILE_CABBAGE,80,0,0,false},
    {1490,259,PROJECTILE_CABBAGE,160,0,0,false},
    {26,52,PROJECTILE_CABBAGE,40,0,0},
    {32,59,PROJECTILE_MELON,80,0,0},
    {1111,53,PROJECTILE_CABBAGE,50,0,0},
    {1116,60,PROJECTILE_WINTERMELON,80,0,0},
    {1117,61,PROJECTILE_KERNEL,40,0,0},
    {1117,62,PROJECTILE_BUTTER,60,0,0,true},
    {1118,63,PROJECTILE_CABBAGE,40,0,0},
    {1119,64,PROJECTILE_MELON,100,0,0},
    {1121,66,PROJECTILE_MELON,140,0,0},
    {1121,67,PROJECTILE_MELON,160,0,0,true},
    {1149,86,PROJECTILE_MELON,120,0,0},
    {934,53,PROJECTILE_CABBAGE,300,0,0,false},
    {1113,56,PROJECTILE_KERNEL,40,0,0,false},
    {1113,57,PROJECTILE_BUTTER,60,0,0,true},
    {1124,70,PROJECTILE_MELON,80,0,0,false},
    {1134,74,PROJECTILE_CABBAGE,60,0,0,false},
    {1135,75,PROJECTILE_CABBAGE,80,0,0,false},
    {1138,76,PROJECTILE_KERNEL,40,0,0,false},
    {1138,78,PROJECTILE_BUTTER,60,0,0,true},
    {1139,77,PROJECTILE_KERNEL,60,0,0,false},
    {1139,79,PROJECTILE_BUTTER,80,0,0,true},
    {1141,81,PROJECTILE_MELON,100,0,0,false},
    {1142,82,PROJECTILE_MELON,120,0,0,false},

    {1316,174,PROJECTILE_MELON,80,0,0,false},
    {1399,219,PROJECTILE_CABBAGE,1800,0,0,false},
    {1400,220,PROJECTILE_KERNEL,30,0,0,false},
    {1400,221,PROJECTILE_BUTTER,50,0,0,true},
    {1433,59,PROJECTILE_MELON,80,0,0,false},
    {1126,71,PROJECTILE_MELON,140,0,0,false},
};
constexpr double source41LobberPuffEvent[]={static_cast<double>(.6166667f)};
constexpr double source41LobberCornEvent[]={static_cast<double>(.33333334f)};
constexpr double source41LobberCabbageEvent[]={static_cast<double>(.31666666f)};
constexpr double source41ReuseEvent26[]={static_cast<double>(0.31666666f)};
constexpr double source41ReuseEvent32[]={static_cast<double>(0.33333334f)};
constexpr double source41ReuseEvent1111[]={static_cast<double>(0.31666666f)};
constexpr double source41ReuseEvent1116[]={static_cast<double>(0.33333334f)};
constexpr double source41ReuseEvent1117[]={static_cast<double>(0.33333334f)};
constexpr double source41ReuseEvent1117_alt[]={static_cast<double>(0.33333334f)};
constexpr double source41ReuseEvent1118[]={static_cast<double>(0.31666666f)};
constexpr double source41ReuseEvent1119[]={static_cast<double>(0.33333334f)};
constexpr double source41ReuseEvent1121[]={static_cast<double>(0.33333334f)};
constexpr double source41ReuseEvent1121_alt[]={static_cast<double>(0.33333334f)};
constexpr double source41ReuseEvent1149[]={static_cast<double>(0.33333334f)};
constexpr double aloe38Event[]={double(1.0166667f)};
constexpr double sourceWideThrower934_0[]={double(0.33333334f),double(0.5f),double(0.6666667f),double(0.8333333f),double(1.0f)};
constexpr double sourceWideThrower1113_0[]={double(0.31666666f)};
constexpr double sourceWideThrower1113_1[]={double(0.31666666f)};
constexpr double sourceWideThrower1124_0[]={double(0.33333334f)};
constexpr double sourceWideThrower1134_0[]={double(0.31666666f)};
constexpr double sourceWideThrower1135_0[]={double(0.31666666f)};
constexpr double sourceWideThrower1138_0[]={double(0.33333334f)};
constexpr double sourceWideThrower1138_1[]={double(0.33333334f)};
constexpr double sourceWideThrower1139_0[]={double(0.33333334f)};
constexpr double sourceWideThrower1139_1[]={double(0.33333334f)};
constexpr double sourceWideThrower1141_0[]={double(0.33333334f)};
constexpr double sourceWideThrower1142_0[]={double(0.33333334f)};
constexpr double wide26_1316_0[]={double(0.33333334f)};
constexpr double wide26_1399_0[]={double(0.31666666f)};
constexpr double wide26_1400_0[]={double(0.33333334f)};
constexpr double wide26_1400_1[]={double(0.33333334f)};
constexpr double wide26_1433_0[]={double(0.25f)};
constexpr double wide26_super1126[]={double(.45f)};
constexpr double threeCorn1434_0[]={double(0.25f)};
constexpr double threeCorn1434_1[]={double(0.25f)};
constexpr double melonFume1196Event[]={double(0.41666666f)};
constexpr double cornPuff1203_0[]={double(0.6166667f)};
constexpr double cornPuff1203_1[]={double(0.6166667f)};
constexpr double doomMelon1408[]={double(0.33333334f)};
constexpr double fireCabbage1398[]={double(0.31666666f)};
constexpr FusionShooterTimingProfile source41Timing[]={
    {1286,3.f,source41ReuseEvent32,1.,double(1.f),true,158,"shoot","Shoot"},
    {1398,3,fireCabbage1398,1.0f,double(1.0f),true,211,"shoot","Shoot"},
    {1408,3,doomMelon1408,1.0f,double(1.0f),true,223,"shoot","Shoot"},
    {1196,3,melonFume1196Event,1.0f,double(1.0f),true,103,"shoot","Shoot"},
    {1203,3,cornPuff1203_0,1.0f,double(1.0f),true,112,"shoot","Shoot"},
    {1203,3,cornPuff1203_1,1.0f,double(1.0f),true,113,"shoot2","Shoot"},
    {1434,2.25f,threeCorn1434_0,1.0f,double(0.5f),true,54,"shoot","Shoot"},
    {1434,2.25f,threeCorn1434_1,1.0f,double(0.5f),true,55,"shoot2","Shoot"},
    {1126,5,wide26_super1126,1,double(1.1666666f),true,71,"shoot","Shoot"},
    {1316,3.0f,wide26_1316_0,1.0f,double(1.0f),true,174,"shoot","Shoot"},
    {1399,15.0f,wide26_1399_0,1.0f,double(1.0f),true,219,"shoot","Shoot"},
    {1400,3.0f,wide26_1400_0,1.0f,double(1.0f),true,220,"shoot","Shoot"},
    {1400,3.0f,wide26_1400_1,1.0f,double(1.0f),true,221,"shoot2","Shoot"},
    {1433,2.25f,wide26_1433_0,1.0f,double(0.5f),true,59,"shoot","Shoot"},
    {934,2.0f,sourceWideThrower934_0,1.3f,double(1.3333334f),true,53,"shoot","Shoot"},
    {1113,3.0f,sourceWideThrower1113_0,1.0f,double(1.0f),true,56,"shoot","Shoot"},
    {1113,3.0f,sourceWideThrower1113_1,1.0f,double(1.0f),false,57,"shoot2","Shoot"},
    {1124,3.0f,sourceWideThrower1124_0,1.0f,double(1.0f),true,70,"shoot","Shoot"},
    {1134,3.0f,sourceWideThrower1134_0,1.0f,double(1.0f),true,74,"shoot","Shoot"},
    {1135,3.0f,sourceWideThrower1135_0,1.0f,double(1.0f),true,75,"shoot","Shoot"},
    {1138,3.0f,sourceWideThrower1138_0,1.0f,double(1.0f),true,76,"shoot","Shoot"},
    {1138,3.0f,sourceWideThrower1138_1,1.0f,double(1.0f),true,78,"shoot2","Shoot"},
    {1139,3.0f,sourceWideThrower1139_0,1.0f,double(1.0f),true,77,"shoot","Shoot"},
    {1139,3.0f,sourceWideThrower1139_1,1.0f,double(1.0f),true,79,"shoot2","Shoot"},
    {1141,3.0f,sourceWideThrower1141_0,1.0f,double(1.0f),true,81,"shoot","Shoot"},
    {1142,3.0f,sourceWideThrower1142_0,1.0f,double(1.0f),true,82,"shoot","Shoot"},
    {38,3,aloe38Event,2,2,true,132,"shoot","ice1"},
    {28,3,source41LobberCornEvent,1,1,true,54,"shoot","Shoot"},
    {28,3,source41LobberCornEvent,1,1,true,55,"shoot2","Shoot"},
    {1376,3,source41LobberCornEvent,1,1,true,201,"shoot","Shoot"},
    {1376,3,source41LobberCornEvent,1,1,true,202,"shoot2","Shoot"},
    {1209,3,source41LobberCornEvent,1,1,true,117,"shoot","Shoot"},
    {1209,3,source41LobberCornEvent,1,1,true,118,"shoot2","Shoot"},
    {1211,3,source41LobberCornEvent,1,1,true,121,"shoot","Shoot"},
    {1211,3,source41LobberCornEvent,1,1,true,122,"shoot2","Shoot"},
    {1280,3,source41LobberPuffEvent,1,1,true,156,"shoot","Sprites/top/H/zidan1"},
    {1281,3,source41LobberPuffEvent,1,1,true,157,"shoot","Sprites/top/H/zidan1"},
    {1314,3,source41LobberCornEvent,1,1,true,172,"shoot","Shoot"},
    {1315,3,source41LobberCornEvent,1,1,true,173,"shoot","Shoot"},
    {1489,3,source41LobberCabbageEvent,1,1,true,258,"shoot","Shoot"},
    {1490,3,source41LobberCabbageEvent,1,1,true,259,"shoot","Shoot"},
    {26,3,source41ReuseEvent26,1,1,true,52,"shoot","Shoot"},
    {32,3,source41ReuseEvent32,1,1,true,59,"shoot","Shoot"},
    {1111,5,source41ReuseEvent1111,1,1,true,53,"shoot","Shoot"},
    {1116,3,source41ReuseEvent1116,1,1,true,60,"shoot","Shoot"},
    {1117,3,source41ReuseEvent1117,1,1,true,61,"shoot","Shoot"},
    {1117,3,source41ReuseEvent1117_alt,1,1,true,62,"shoot2","Shoot"},
    {1118,3,source41ReuseEvent1118,1,1,true,63,"shoot","Shoot"},
    {1119,3,source41ReuseEvent1119,1,1,true,64,"shoot","Shoot"},
    {1121,3,source41ReuseEvent1121,1,1,true,66,"shoot","Shoot"},
    {1121,3,source41ReuseEvent1121_alt,1,1,true,67,"shoot2","Shoot"},
    {1149,3,source41ReuseEvent1149,1,1,true,86,"shoot","Shoot"},
};
constexpr FusionLobberProfile profiles[] = {
    {26,52,PROJECTILE_CABBAGE,40,-.1617,1.2408},
    {32,59,PROJECTILE_MELON,80,.2013,1.6071},
    {1116,60,PROJECTILE_WINTERMELON,80,.2013,1.6071},
    {28,54,PROJECTILE_KERNEL,20,.2211,1.6401},
    {1113,56,PROJECTILE_KERNEL,50,-.1617,1.2408},
    {1121,66,PROJECTILE_MELON,100,.2013,1.6071},
    {1111,53,PROJECTILE_CABBAGE,50,-.1617,1.2408},
    {1124,70,PROJECTILE_MELON,100,.2013,1.4652},
    {28,55,PROJECTILE_BUTTER,40,.2211,1.6401,true},
    {1113,57,PROJECTILE_BUTTER,70,-.1617,1.2408,true},
    {1121,67,PROJECTILE_MELON,120,.2013,1.6071,true},
    {1134,74,PROJECTILE_CABBAGE,60,-.1617,1.2408},
    {1138,76,PROJECTILE_KERNEL,40,.2211,1.6401},
    {1138,78,PROJECTILE_BUTTER,60,.2211,1.6401,true},
    {1141,81,PROJECTILE_MELON,100,.2013,1.6071},
    {1117,61,PROJECTILE_KERNEL,20,.2211,1.6401},
    {1117,62,PROJECTILE_BUTTER,40,.2211,1.6401,true},
    {1118,63,PROJECTILE_CABBAGE,40,-.1617,1.2408},
    {1119,64,PROJECTILE_MELON,80,.2013,1.6071},
    {1149,86,PROJECTILE_MELON,160,.2013,1.6071},
    {1126,71,PROJECTILE_MELON,140,.3325,1.8075},
    {1135,75,PROJECTILE_CABBAGE,80,-.1617,1.2408},
    {934,75,PROJECTILE_CABBAGE,300,0,0}}; // Live source Shoot node, not resting offsets.
constexpr double cabbageEvent[]={static_cast<double>(.31666666f)};
constexpr double cornEvent[]={static_cast<double>(.33333334f)};
constexpr double superEvent[]={static_cast<double>(.45f)};
constexpr FusionShooterTimingProfile extendedTiming[]={
    {1117,3,cornEvent,1,1,true,61}, {1117,3,cornEvent,1,1,true,62,"shoot2"},
    {1118,3,cabbageEvent,1,1,true,63}, {1119,3,cornEvent,1,1,true,64},
    {1149,3,cornEvent,1,1,true,86},
    {1126,5,superEvent,1,static_cast<double>(1.1666666f),true,71},
    {1135,3,cabbageEvent,1,1,true,75}, {1135,3,cabbageEvent,1,1,true,75,"supershoot"}};
constexpr FusionLobberProjectileTraits source41Traits[]={
    {265,1,FusionLobberBounce::None,true,false,false,false,false,.64*2.5,.64*2.5,0,0},
    {267,1,FusionLobberBounce::None,true,false,false,false,false,.64*2.5,.64*2.5,0,0},
    {264,1,FusionLobberBounce::None,true,false,false,false,false,.36*2.5,.36*2.5,0,0},
    {266,1,FusionLobberBounce::None,false,false,false,false,false,.36*2.5,.36*2.5,0,0},
    {268,1,FusionLobberBounce::None,true,false,false,false,false,2.2239718,1.7006075,-.003484249,-.07547948},
    {158,1,FusionLobberBounce::None,true,false,false,false,false,2.2239718,1.7006075,-.003484249,-.07547948},
    // Existing Lobber geometry projects a uniform.4; these source roots are1.
    {132,1,FusionLobberBounce::None,false,false,false,false,true,.2580477*2.5,.249569*2.5,-.012531117*2.5,.0046491325*2.5},
    {133,1,FusionLobberBounce::None,false,false,false,false,true,.4067508*2.5,.3553408*2.5,-.011647761*2.5,.0046491474*2.5},
    {117,1,FusionLobberBounce::None,false,false,false,false,true,1.2586598,0.51232433,-0.012087107,-0.022978932},
    {118,1,FusionLobberBounce::None,false,false,true,false,true,2.0175073,1.3134866,-0.012087107,-0.07117817},
    {121,1,FusionLobberBounce::None,false,false,false,false,true,1.2586598,0.51232433,-0.012087107,-0.022978932},
    {122,1,FusionLobberBounce::None,false,false,true,false,true,2.0175073,1.3134866,-0.012087107,-0.07117817},
    {156,1,FusionLobberBounce::None,false,false,false,false,false,1.0,1.0,0.0,0.0},
    {157,3,FusionLobberBounce::None,false,false,false,false,true,1.0,1.0,0.0,0.0},
    {172,1,FusionLobberBounce::None,true,false,false,false,true,2.2239718,1.7006075,-0.003484249,-0.07547948},
    {173,1,FusionLobberBounce::None,true,false,false,false,true,2.2239718,1.7006075,-0.003484249,-0.07547948},
    {258,1,FusionLobberBounce::None,false,false,false,false,true,2.0175073,1.3134866,-0.012087107,-0.07117817},
    {259,1,FusionLobberBounce::None,false,false,false,false,true,2.0175073,1.3134866,-0.012087107,-0.07117817},
};
constexpr FusionLobberProjectileTraits traits[] = {
    {52,1,FusionLobberBounce::None,false,false,false,false,false,2.0175073,1.3134866,-.012087107,-.07117817},
    {59,1,FusionLobberBounce::None,true,false,false,false,false,2.2239718,1.7006075,-.003484249,-.07547948},
    {60,1,FusionLobberBounce::None,true,true,false,false,false,2.2239718,1.7006075,-.003484249,-.07547948},
    {53,0,FusionLobberBounce::SunCabbage,false,false,false,true,true,2.0175073,1.3134866,-.012087107,-.07117817},
    {54,1,FusionLobberBounce::None,false,false,false,false,true,1.2586598,.51232433,-.012087107,-.022978932},
    {55,1,FusionLobberBounce::None,false,false,true,false,true,2.0175073,1.3134866,-.012087107,-.07117817},
    {56,3,FusionLobberBounce::HalfFirstTwo,false,false,false,false,true,1.6900997,1.1213596,-.012087107,-.022978932},
    {57,3,FusionLobberBounce::HalfFirstTwo,false,false,true,false,true,1.6900997,1.1213596,-.012087107,-.022978932},
    {66,1,FusionLobberBounce::None,true,false,false,false,true,2.2239718,1.7006075,-.003484249,-.07547948},
    {67,1,FusionLobberBounce::None,true,false,true,false,true,2.2239718,1.7006075,-.003484249,-.07547948},
    {70,2,FusionLobberBounce::Half,true,false,false,false,true,2.2239718,1.7006075,-.003484249,-.07547948},
    {74,1,FusionLobberBounce::None,false,false,false,false,true,2.0175073,1.3134866,-.012087107,-.07117817},
    {76,1,FusionLobberBounce::None,false,false,false,false,true,1.2586598,.51232433,-.012087107,-.022978932},
    {78,1,FusionLobberBounce::None,false,false,true,false,true,2.0175073,1.3134866,-.012087107,-.07117817,38},
    {81,1,FusionLobberBounce::None,true,false,false,false,true,2.2239718,1.7006075,-.003484249,-.07547948},
    {61,1,FusionLobberBounce::None,false,false,false,false,true,1.2586598,.51232433,-.012087107,-.022978932},
    {62,1,FusionLobberBounce::None,false,false,true,false,true,2.0175073,1.3134866,-.012087107,-.07117817},
    {63,2,FusionLobberBounce::SunCabbage,false,false,false,false,true,2.0175073,1.3134866,-.012087107,-.07117817},
    {64,1,FusionLobberBounce::None,true,false,false,false,true,2.2239718,1.7006075,-.003484249,-.07547948},
    {86,1,FusionLobberBounce::None,true,false,false,false,true,2.2239718,1.7006075,-.003484249,-.07547948},
    {71,1,FusionLobberBounce::None,true,false,false,false,true,2.2239718,1.7006075,-.003484249,-.07547948},
    {75,1,FusionLobberBounce::None,false,false,false,false,true,2.0175073,1.3134866,-.012087107,-.07117817}};
bool Point(const FusionLobberPoint& p) { return std::isfinite(p.x) && std::isfinite(p.y); }
bool Rect(const FusionLobberRect& r)
{ return Point({r.x,r.y}) && std::isfinite(r.width) && std::isfinite(r.height) && r.width >= 0 && r.height >= 0 && Point({r.x+r.width,r.y+r.height}); }
}
bool FusionSource41LobberPlant(uint16_t kind)
{for(const auto& p:source41Profiles)if(p.kind==kind)return true;return false;}
bool FusionSource41LobberProjectile(uint16_t kind)
{for(const auto& p:source41Traits)if(p.kind==kind)return true;return false;}
const FusionLobberProfile* FindFusionSource41LobberProfile(uint16_t kind,bool alternate)
{for(const auto& p:source41Profiles)if(p.kind==kind&&p.alternate==alternate)return &p;return nullptr;}
const FusionLobberProfile* FindFusionSource41LobberProjectileProfile(uint16_t kind)
{static constexpr FusionLobberProfile heads[]={{1496,265,PROJECTILE_MELON,300,0,0},{1499,267,PROJECTILE_CABBAGE,200,0,0},
 // Actual standalone classes; no emitter/Plant is bound by this table.
 {0xffff,58,PROJECTILE_BASKETBALL,0,0,0},{0xffff,135,PROJECTILE_PEA,0,0,0},
    {0xffff,141,PROJECTILE_BUTTER,0,0,false},
 {0xffff,169,PROJECTILE_CABBAGE,0,0,0},{0xffff,170,PROJECTILE_CABBAGE,0,0,0},{0xffff,188,PROJECTILE_CABBAGE,0,0,0},
 {0xffff,212,PROJECTILE_CABBAGE,0,0,0},{0xffff,213,PROJECTILE_MELON,0,0,0},{0xffff,214,PROJECTILE_BUTTER,0,0,0},
 {0xffff,215,PROJECTILE_KERNEL,0,0,0},{0xffff,216,PROJECTILE_MELON,0,0,0},{0xffff,222,PROJECTILE_MELON,0,0,0}};for(const auto&p:heads)if(p.projectileKind==kind)return &p;for(const auto& p:source41Profiles)if(p.projectileKind==kind)return &p;return nullptr;}
const FusionShooterTimingProfile* FindFusionSource41LobberTiming(uint16_t kind,const char* state)
{if(state)for(const auto& p:source41Timing)if(p.kind==kind&&!std::strcmp(p.visualState,state))return &p;return nullptr;}
bool FusionSource41LobberMetadataValid(uint16_t kind,int damage,int sunOnHit,ProjectileType type)
{for(const auto& p:source41Profiles)if(p.projectileKind==kind)return damage==p.damage&&sunOnHit==0&&type==p.nativeType;return false;}
bool TryGetFusionSource41LobberDamage(uint16_t kind,int base,bool targetSmall,bool firstArmor,int firstArmorHealth,int& damage)
{
    if(!FusionSource41LobberProjectile(kind)||base<0||firstArmorHealth<0)return false;
    int64_t value=base;
    if((kind==156&&targetSmall)||((kind==172||kind==173)&&firstArmor))value*=2;
    if(kind==122)value+=firstArmorHealth;
    if(value>(std::numeric_limits<int>::max)())return false;
    damage=static_cast<int>(value);return true;
}
bool TryApplyFusionSource41LobberBounce(uint16_t kind,int priorHits,int firstArmorType,float& vx,float& vy)
{
    if((kind!=157&&kind!=259)||priorHits<0||!std::isfinite(vx)||!std::isfinite(vy))return false;
    if(vy<=0)return true; // Source worldY<0: native screenY>0.
    if(kind==259&&firstArmorType!=2&&firstArmorType!=3&&firstArmorType!=8&&firstArmorType!=10)return true;
    const float nextX=vx*(kind==157?.4f:.5f);
    const float nextY=vy*(kind==157&&priorHits>=3?-1.f:-.5f);
    if(!std::isfinite(nextX)||!std::isfinite(nextY))return false;
    vx=nextX;vy=nextY;return true;
}
bool TryGetFusionSource41LobberSplashDamage(int base,int colliderCount,bool enhanced,int& damage)
{
    if(base<0||colliderCount<=0)return false;
    const float value=enhanced?float(base)*.67f:
        (std::min)(float(base)*.33f,(std::max)(1.f,float((int64_t(base)*8)/colliderCount)));
    if(!std::isfinite(value)||double(value)>(std::numeric_limits<int>::max)())return false;
    damage=static_cast<int>(value);return true;
}
bool FusionSource41LobberGroundHit(float height,float downwardVelocity,double pixelsY)
{return std::isfinite(height)&&std::isfinite(downwardVelocity)&&std::isfinite(pixelsY)&&pixelsY>0&&height>float(-.5*pixelsY)&&downwardVelocity>0;}
float FusionSource41LobberInterval(uint16_t kind,uint16_t pot,float original,bool shootingMode)
{if(shootingMode||pot!=1112)return original;if(kind==1375||kind==1378)return 2.f;if(kind==1439)return 1.5f;if(kind==1491)return .67f;
 if(kind==1126)return 3.33f;if(kind==1399)return 10.f;if(kind==1398)return 2.f;
 if(kind==1111)return 3.3f;
 return kind==26||kind==1113||kind==1118||kind==1124||kind==1134||kind==1135||kind==1281||kind==1489||kind==1490?2.f:original;}
int FusionSource41LobberCornDenominator(uint16_t kind,uint16_t pot)
{return kind==28||kind==1376||kind==1113||kind==1117||kind==1121||kind==1126||kind==1138||kind==1139||kind==1209||kind==1211||kind==1400||kind==1434||kind==1203||kind==1210||kind==1363||kind==1411?(pot==1114?2:4):0;}
bool FusionSource41LobberMelonEnhanced(uint16_t kind,uint16_t pot)
{return pot==1125&&(kind==32||kind==1116||kind==1119||kind==1121||kind==1124||kind==1141||kind==1142||kind==1343||kind==1149||kind==1314||kind==1315||kind==1316||kind==1433||kind==1126||kind==1196||kind==1408||kind==957);}
const FusionShooterTimingProfile* FindFusionExtendedLobberTimingProfile(uint16_t kind,const char* state)
{if(kind==934)return FindFusionSolar269Timing(state);if(state)for(const auto& row:extendedTiming)if(row.kind==kind&&!std::strcmp(state,row.visualState))return &row;return nullptr;}
const FusionLobberProfile* FindFusionLobberProfile(uint16_t kind)
{ return FindFusionLobberProfile(kind,false); }
const FusionLobberProfile* FindFusionLobberProfile(uint16_t kind, bool alternate)
{ if(const auto* row=FindFusionCannon268LobberProfile(kind,alternate))return row;for (const auto& row : profiles) if (row.kind == kind && row.alternate == alternate) return &row; return nullptr; }
const FusionLobberProfile* FindFusionLobberProjectileProfile(uint16_t kind)
{ if(const auto* row=FindFusionCannon268ProjectileProfile(kind))return row;for (const auto& row : profiles) if (row.projectileKind == kind) return &row; return nullptr; }
const FusionLobberProjectileTraits* FindFusionLobberProjectileTraits(uint16_t kind)
{ for(const auto& row:source41Traits)if(row.kind==kind)return &row;if(const auto* row=FindFusionCannon268ProjectileTraits(kind))return row;for (const auto& row : traits) if (row.kind == kind) return &row; return nullptr; }
int FusionLobberCornDenominator(uint16_t kind)
{ return FindFusionLobberProfile(kind,true) ? 4 : 0; }
bool TryChooseFusionLobberAlternate(uint16_t kind, int draw, bool& alternate)
{
    const int denominator = FusionLobberCornDenominator(kind);
    if (!denominator || draw < 0 || draw >= denominator) return false;
    alternate = draw == 0; return true;
}
bool TryGetFusionLobberPierceLimit(uint16_t kind, int wallet, int& limit)
{
    const auto* row = FindFusionLobberProjectileTraits(kind);
    if (!row || wallet < 0) return false;
    limit = row->fixedPierceLimit ? row->fixedPierceLimit : (std::clamp)(wallet/200+1,2,6);
    return true;
}
bool TryApplyFusionLobberBounce(uint16_t kind, int hits, float& vx, float& vy)
{
    const auto* row = FindFusionLobberProjectileTraits(kind);
    if (!row || row->bounce == FusionLobberBounce::None || hits <= 0 || (kind != 63 && hits > (row->fixedPierceLimit ? row->fixedPierceLimit : 6)) ||
        !std::isfinite(vx) || !std::isfinite(vy)) return false;
    if (vy <= 0) return true; // Source Vy<0 is descending, opposite native screen-Y velocity.
    if (row->bounce == FusionLobberBounce::HalfFirstTwo && hits >= 3) return true;
    if (row->bounce == FusionLobberBounce::SunCabbage && hits >= 3) { vy = -vy; return true; }
    vy *= -.5f; vx *= row->bounce == FusionLobberBounce::SunCabbage ? .4f : .5f;
    return true;
}
bool FusionLobberProjectileMetadataValid(uint16_t kind, int damage, int sunOnHit, ProjectileType nativeType)
{
    const auto* profile = FindFusionLobberProjectileProfile(kind);
    const auto* behavior = FindFusionLobberProjectileTraits(kind);
    return profile && behavior && (damage == profile->damage || (kind==75 && (damage==160||damage==300)) || (kind==53&&damage==300)) && sunOnHit == (behavior->sunReward ? 5 : 0) && nativeType == profile->nativeType;
}
bool TryGetFusionLobberCycleTicks(uint16_t kind, float jitter, int& ticks, float liveInterval)
{
    const auto* timing = FindFusionShooterTimingProfile(kind);
    if (!FindFusionLobberProfile(kind) || !timing || !std::isfinite(jitter) || jitter < -.1f || jitter > .1f) return false;
    if (!std::isfinite(liveInterval) || liveInterval < 0) return false;
    const float seconds = (liveInterval > 0 ? liveInterval : timing->attackIntervalSeconds) + jitter; // Source float addition, then native strict<0 deadline.
    if (!std::isfinite(seconds) || seconds <= 0 || seconds*100.0 >= (std::numeric_limits<int>::max)()) return false;
    ticks = static_cast<int>(std::floor(static_cast<double>(seconds)*100.0))+1;
    return true;
}
bool TryMakeFusionLobberLaunch(const FusionLobberPoint& muzzle, const FusionLobberPoint& sample,
    const FusionLobberPoint& current, double elapsed, const FusionLobberRect* collider, FusionLobberLaunch& launch,double pixelsY,double flightSeconds)
{
    if (!Point(muzzle) || !Point(sample) || !Point(current) || !std::isfinite(elapsed) || elapsed <= 0 ||
        !std::isfinite(pixelsY)||pixelsY<=0||(collider && !Rect(*collider))) return false;
    return TryMakeFusionLobberVelocityLaunch(muzzle,current,{(current.x-sample.x)/elapsed,(current.y-sample.y)/elapsed},flightSeconds,collider,launch,pixelsY);
}
bool TryMakeFusionLobberVelocityLaunch(const FusionLobberPoint& muzzle,const FusionLobberPoint& current,
    const FusionLobberPoint& velocity,double time,const FusionLobberRect* collider,FusionLobberLaunch& launch,double pixelsY)
{
    if(!Point(muzzle)||!Point(current)||!Point(velocity)||!std::isfinite(time)||time<=0||!std::isfinite(pixelsY)||pixelsY<=0||(collider&&!Rect(*collider)))return false;
    const double predictedX = current.x + velocity.x*time;
    const double predictedY = current.y + velocity.y*time;
    const double gravity = kFusionLobberGravity*pixelsY;
    FusionLobberLaunch result;
    result.spawn = muzzle;
    result.velocityX = (predictedX-muzzle.x)/time*.01;
    result.velocityY = ((predictedY-muzzle.y)-.5*gravity*time*time)/time*.01;
    result.accelerationY = gravity*.0001;
    if (collider && std::abs(collider->x-muzzle.x) < kFusionLobberPixelsX)
        result.spawn = {collider->x,collider->y+.1*pixelsY};
    if (!Point(result.spawn) || !std::isfinite(result.velocityX) || !std::isfinite(result.velocityY) ||
        !std::isfinite(result.accelerationY) || std::abs(result.velocityX) > (std::numeric_limits<float>::max)() ||
        std::abs(result.velocityY) > (std::numeric_limits<float>::max)() ||
        result.spawn.x-20 < (std::numeric_limits<int>::min)() || result.spawn.x-20 > (std::numeric_limits<int>::max)() ||
        result.spawn.y-20 < (std::numeric_limits<int>::min)() || result.spawn.y-20 > (std::numeric_limits<int>::max)()) return false;
    launch = result;
    return true;
}
bool AdvanceFusionLobberMotion(float vx, float acceleration, float& x, float& z, float& vy)
{
    const float nx = x+vx, nz = z+vy+.5f*acceleration, nv = vy+acceleration;
    if (!std::isfinite(vx) || !std::isfinite(acceleration) || acceleration <= 0 ||
        !std::isfinite(nx) || !std::isfinite(nz) || !std::isfinite(nv)) return false;
    x = nx; z = nz; vy = nv;
    return true;
}
bool FusionLobberGroundHit(float height, float velocity,double pixelsY)
{ return std::isfinite(height) && std::isfinite(velocity)&&std::isfinite(pixelsY)&&pixelsY>0 && height > static_cast<float>(-.2*pixelsY) && velocity > 0; }
bool FusionLobberExpired(double x, int age, double minimum, double maximum)
{ return !std::isfinite(x) || !std::isfinite(minimum) || !std::isfinite(maximum) || minimum >= maximum || age < 0 || age > 2000 || x < minimum || x > maximum; }
bool FusionSource41ThrowerStatusAllowed(int status)
{
    if(status<0||status>48||status==44)return false;
    switch(status){case 3:case 9:case 10:case 12:case 13:case 16:case 20:case 21:case 23:case 24:return false;}
    return true;
}
bool FusionSource41ThrowerBossKind(uint16_t kind)
{switch(kind){case 44:case 46:return true;default:return false;}}
bool FusionLobberCanAcquire(int status, bool row, bool mind, bool dying, double px, double zx, double vision)
{
    if (status < 0 || status > 25 || !row || mind || dying || !std::isfinite(px) || !std::isfinite(zx) ||
        !std::isfinite(vision) || !(px < zx && zx < vision)) return false;
    switch (status) { case 3: case 9: case 10: case 12: case 13: case 16: case 20: case 21: case 22: case 23: case 24: return false; }
    return true;
}
bool FusionLobberSplashCanAffect(int status, int row, bool mind)
{
    if (status < 0 || status > 25 || row < -1 || row > 1 || mind) return false;
    switch (status) { case 3: case 9: case 10: case 12: case 13: case 20: case 21: case 22: case 23: case 24: return false; }
    return true;
}
bool TryMakeFusionLobberRect(uint16_t kind, double x, double y, FusionLobberRect& rect,double pixelsY)
{
    const auto* row = FindFusionLobberProjectileTraits(kind);
    if (!row || !Point({x,y})||!std::isfinite(pixelsY)||pixelsY<=0) return false;
    const double width = row->boxWidth*.4*kFusionLobberPixelsX;
    const double height = row->boxHeight*.4*pixelsY;
    FusionLobberRect candidate{x+row->boxOffsetX*.4*kFusionLobberPixelsX-width*.5,
        y-row->boxOffsetY*.4*pixelsY-height*.5,width,height};
    if (!Rect(candidate)) return false;
    rect = candidate; return true;
}
FusionLobberPoint FusionLobberSplashCenter(double x, double y,double pixelsY)
{ return {x,y+.5*pixelsY}; } // Native screen Y is opposite source world Y.
bool FusionLobberAreaTouchesRect(double x, double y, const FusionLobberRect& rect,double pixelsY)
{
    if (!Point({x,y}) || !Rect(rect)||!std::isfinite(pixelsY)||pixelsY<=0) return false;
    const double dx = (std::max)({rect.x-x,0.0,x-rect.x-rect.width})/kFusionLobberPixelsX;
    const double dy = (std::max)({rect.y-y,0.0,y-rect.y-rect.height})/pixelsY;
    return dx*dx+dy*dy <= 2.25+1e-12;
}
bool TryGetFusionLobberSplashDamage(int base, int count, int& damage, bool enhanced)
{
    if (base <= 0 || count <= 0) return false;
    if (enhanced)
    {
        const float scaled = static_cast<float>(base)*.6666667f;
        if (!std::isfinite(scaled) || static_cast<double>(scaled) > (std::numeric_limits<int>::max)()) return false;
        damage = static_cast<int>(scaled); return true;
    }
    const int cap = static_cast<int>(static_cast<float>(base)*.33333334f);
    damage = static_cast<int>((std::min)((std::max)(int64_t(1),static_cast<int64_t>(base)*8/count),static_cast<int64_t>(cap)));
    return true;
}
bool TryGetFusionLobberColdDamage(int base, bool frozen, int& damage)
{
    if (base <= 0 || (frozen && base > (std::numeric_limits<int>::max)()/4)) return false;
    damage = frozen ? base*4 : base; return true;
}
bool TryGetFusionPoisonLobberDamage(uint16_t kind,int base,int level,bool secondary,int& damage)
{
    if(kind<61||kind>64||base<=0||level<0||level>((std::numeric_limits<int>::max)()-base)/(secondary?5:20))return false;
    damage=base+level*(secondary?5:20);return true;
}

}
