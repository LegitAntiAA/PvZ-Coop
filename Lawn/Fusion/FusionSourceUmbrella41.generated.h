#pragma once
#include "FusionMiasmaRootShapes41.h"
#include <span>
#include <cmath>
#include <algorithm>
#include "FusionUmbrellaBatchRules.h"
namespace LawnFusion {
struct SourceUmbrella41RootBox {uint16_t kind;float x,y,width,height;};
inline constexpr SourceUmbrella41RootBox kSourceUmbrella41RootBoxes[]={
 {30,0.08757782f,1.7390428f,4.3279514f,4.4780846f},
 {30,0.5217143f,1.8141093f,2.1940577f,4.6282177f},
 {916,0.08757782f,1.7390428f,4.3279514f,4.4780846f},
 {916,0.5217143f,1.8141093f,2.1940577f,4.6282177f},
 {923,0.08757782f,2.5f,4.3279514f,6.0f},
 {923,0.5217143f,1.8141093f,2.1940577f,4.6282177f},
 {937,0.08757782f,1.7390428f,4.3279514f,4.4780846f},
 {937,0.5217143f,1.8141093f,2.1940577f,4.6282177f},
 {975,0.08757782f,1.7390428f,4.3279514f,4.4780846f},
 {975,0.5217143f,1.8141093f,2.1940577f,4.6282177f},
 {1115,0.08757782f,1.7390428f,4.3279514f,4.4780846f},
 {1115,-0.17515492f,1.8141093f,2.7515526f,4.6282177f},
 {1127,0.08757782f,1.7390428f,4.3279514f,4.4780846f},
 {1127,-0.17515492f,1.8141093f,2.7515526f,4.6282177f},
 {1128,0.08757782f,1.7390428f,4.3279514f,4.4780846f},
 {1128,0.5217143f,1.8141093f,2.1940577f,4.6282177f},
 {1131,0.08757782f,1.7390428f,4.3279514f,4.4780846f},
 {1131,0.5217143f,2.2070885f,2.1940577f,5.414176f},
 {1143,0.08757782f,1.7390428f,4.3279514f,4.4780846f},
 {1143,0.5217143f,1.8141093f,2.1940577f,4.6282177f},
 {1144,0.08757782f,1.7390428f,4.3279514f,4.4780846f},
 {1144,0.5217143f,1.8141093f,2.1940577f,4.6282177f},
 {1148,0.08757782f,1.7390428f,4.3279514f,4.4780846f},
 {1148,0.5217143f,1.8141093f,2.1940577f,4.6282177f},
 {1185,0.08757782f,1.7390428f,4.3279514f,4.4780846f},
 {1185,0.5217143f,1.8141093f,2.1940577f,4.6282177f},
 {1186,0.08757782f,1.7390428f,4.3279514f,4.4780846f},
 {1186,0.5217143f,1.8141093f,2.1940577f,4.6282177f},
 {1206,0.08757782f,1.7390428f,4.3279514f,4.4780846f},
 {1206,0.1551885f,1.8141093f,2.3551402f,4.6282177f},
 {1207,0.2593882f,1.9072683f,4.2652426f,3.838015f},
 {1207,0.67135847f,2.0293334f,2.3427167f,3.9600797f},
 {1453,-0.05593586f,2.196741f,4.2849407f,4.295108f},
 {1453,0.7885883f,2.9018958f,1.8839855f,5.563041f},
 {1455,0.08757782f,1.7390428f,4.3279514f,4.4780846f},
 {1455,0.5217143f,1.8141093f,2.1940577f,4.6282177f},
 {1495,0.08757782f,2.0f,4.3279514f,4.8f},
 {1495,0.5217143f,2.0f,2.1940577f,4.8f},
};
inline bool SourceUmbrella41Kind(uint16_t k) {for(auto b:kSourceUmbrella41RootBoxes)if(b.kind==k)return true;return false;}
// Corn5266E0 uses count2..4; Melon55B590 owns a distinct count2..5 branch.
inline int SourceUmbrella41SelfDamage(uint16_t kind,int count) {return count<=0?0:count==1?100:count<=(kind==1131?5:4)?150:250;}
inline int SourceUmbrella41ButterTicks(bool pot) {return pot?400:200;}
inline bool SourceUmbrella41Reinforcement(uint16_t kind,int before,int& after) {if(before<=0||(kind!=1128&&kind!=916))return false;const float n=float(before)*(kind==916?2.f:1.75f);if(!std::isfinite(n)||n>=2147483648.f)return false;after=int(n);return true;}
inline uint8_t SourceUmbrella41NutStage(int health,int maximum,uint8_t previous) {if(maximum<=0||previous>2)return previous;return health>int(int64_t(maximum)*2/3)?0:health<maximum/3?2:health>maximum/3&&health<int(int64_t(maximum)*2/3)?1:previous;}
inline bool SourceUmbrella41Damage(uint16_t kind,int stored,int& out) {if(!SourceUmbrella41MainKind(kind)||stored<0)return false;const int64_t n=kind==1131?80LL+stored:kind==1128||kind==30||kind==1186?0:40;if(n>2147483647)return false;out=int(n);return true;}
inline bool SourceUmbrella41PolygonsTouch(std::span<const MiasmaPoint41> a,std::span<const MiasmaPoint41> b) {
 if(a.size()<3||b.size()<3)return false;
 auto cross=[](MiasmaPoint41 a,MiasmaPoint41 b,MiasmaPoint41 c){return (double(b.x)-a.x)*(double(c.y)-a.y)-(double(b.y)-a.y)*(double(c.x)-a.x);};
 auto contains=[](std::span<const MiasmaPoint41> p,MiasmaPoint41 q){bool in=false;for(size_t i=0,j=p.size()-1;i<p.size();j=i++)if((p[i].y>q.y)!=(p[j].y>q.y)&&q.x<(double(p[j].x)-p[i].x)*(q.y-p[i].y)/(double(p[j].y)-p[i].y)+p[i].x)in=!in;return in;};
 for(auto p:a)if(!std::isfinite(p.x)||!std::isfinite(p.y))return false;for(auto p:b)if(!std::isfinite(p.x)||!std::isfinite(p.y))return false;
 for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j){auto p=a[i],q=a[(i+1)%a.size()],r=b[j],s=b[(j+1)%b.size()];
  if((std::max)(p.x,q.x)<(std::min)(r.x,s.x)||(std::max)(r.x,s.x)<(std::min)(p.x,q.x)||(std::max)(p.y,q.y)<(std::min)(r.y,s.y)||(std::max)(r.y,s.y)<(std::min)(p.y,q.y))continue;
  const double x=cross(p,q,r),y=cross(p,q,s),z=cross(r,s,p),w=cross(r,s,q);if(((x<=0&&y>=0)||(x>=0&&y<=0))&&((z<=0&&w>=0)||(z>=0&&w<=0)))return true;}
 return contains(a,b.front())||contains(b,a.front());}
struct SourceUmbrella41NutNode {const char* path;uint8_t stage;};
inline constexpr SourceUmbrella41NutNode kSourceUmbrella41NutNodes[]={
 {"leaves/Umbrellaleaf_leaf1/1",0},
 {"leaves/Umbrellaleaf_leaf1/1_1",1},
 {"leaves/Umbrellaleaf_leaf1/1_2",2},
 {"leaves/Umbrellaleaf_leaf2/2",0},
 {"leaves/Umbrellaleaf_leaf2/2_1",1},
 {"leaves/Umbrellaleaf_leaf2/2_2",2},
 {"leaves/Umbrellaleaf_leaf7/4",0},
 {"leaves/Umbrellaleaf_leaf7/4_1",1},
 {"leaves/Umbrellaleaf_leaf7/4_2",2},
 {"leaves/Umbrellaleaf_leaf3/3",0},
 {"leaves/Umbrellaleaf_leaf3/3_1",1},
 {"leaves/Umbrellaleaf_leaf3/3_2",2},
 {"leaves/Umbrellaleaf_leaf6/5",0},
 {"leaves/Umbrellaleaf_leaf6/5_1",1},
 {"leaves/Umbrellaleaf_leaf6/5_2",2},
 {"leaves/Umbrellaleaf_leaf4/6",0},
 {"leaves/Umbrellaleaf_leaf4/6_1",1},
 {"leaves/Umbrellaleaf_leaf4/6_2",2},
 {"leaves/Umbrellaleaf_leaf5/7",0},
 {"leaves/Umbrellaleaf_leaf5/7_1",1},
 {"leaves/Umbrellaleaf_leaf5/7_2",2},
};
}
