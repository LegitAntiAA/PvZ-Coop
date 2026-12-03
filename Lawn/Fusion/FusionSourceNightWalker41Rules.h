#pragma once
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
bool ReadNativeSourceNightWalker41Graph(const Plant*,FusionSourceGraph313Parameters&);
bool MoveNativeSourceNightWalker41Root(Plant*,const SourceAttackTimeline41&,const SourceAttackTimeline41&,float);
struct SourceNightWalker41RootKey {float time,value,inSlope,outSlope;};
namespace SourceNightWalker4000Graph41 {
inline constexpr FusionSourceGraph313Condition e1c0[]={{FusionSourceGraph313Param::Attacking,2,0.0f}};
inline constexpr FusionSourceGraph313Edge e1[]={{2,0.25f,0.0f,0.8888889f,false,true,true,e1c0,1}};
inline constexpr FusionSourceGraph313Condition e2c0[]={{FusionSourceGraph313Param::Attacking,1,0.0f}};
inline constexpr FusionSourceGraph313Edge e2[]={{1,0.25f,0.0f,0.925f,false,true,true,e2c0,1}};
inline constexpr FusionSourceGraph313Edge e3[]={{4,0.1f,0.0f,0.95f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Condition anyc0[]={{FusionSourceGraph313Param::Die,1,0.0f}};
inline constexpr FusionSourceGraph313Edge any[]={{3,0.25f,0.0f,0.75f,false,true,true,anyc0,1}};
inline constexpr FusionSourceGraph313Marker m1[]={{0.8f,FusionSourceGraph313Event::PlantAnimAttack41,0},{1.05f,FusionSourceGraph313Event::PlantAnimAttack41,0}};
inline constexpr FusionSourceGraph313Marker m4[]={{0.8333333f,FusionSourceGraph313Event::Destroy,0}};
inline constexpr FusionSourceGraph313State states[]={{"idle","idle",1.5f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"attack","attack",1.6f,1.0f,true,1,false,e1,1,m1,2,-1},{"walk","walk",3.3333333f,1.0f,true,1,false,e2,1,nullptr,0,-1},{"die","die",1.3333334f,0.6f,false,1,false,e3,1,nullptr,0,-1},{"quickmove","quickmove",0.8333333f,1.0f,true,0,false,nullptr,0,m4,1,-1}};
inline constexpr uint8_t indices[]={0,1,2,3,4};
inline constexpr FusionSourceGraph313Layer layers[]={{0,indices,5,any,1,false}};
inline constexpr FusionSourceGraph313 graph={4000,states,5,layers,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41(17),SourceAttackPhase41(18),SourceAttackPhase41(19),SourceAttackPhase41(20),SourceAttackPhase41(21)};
inline bool Fade(SourceAttackPhase41 from,SourceAttackPhase41 to,float seconds){return from==phases[0]&&to==phases[2]&&seconds==0.15000000000000002f;}
inline const SourcePlantGraph41Profile profile=[] {SourcePlantGraph41Profile p{&graph,phases,false,"idle",1,false,FusionSourceGraph313Param::Shoot2,ReadNativeSourceNightWalker41Graph,nullptr,nullptr,nullptr,MoveNativeSourceNightWalker41Root,Fade};p.primaryParameter=FusionSourceGraph313Param::Die;return p;}();
inline constexpr SourceNightWalker41RootKey r2[]={{0.0f,5.131f,0.0f,0.0f},{0.35f,5.0848f,-0.23107746f,-0.23107749f},{0.65f,4.9807997f,-0.3419996f,-0.34199956f},{1.0166667f,4.8568f,3.7498587e-08f,0.0f},{1.3f,4.9272f,-1.02942316e-07f,0.0f},{1.6833333f,4.8287997f,-0.2923634f,-0.29236338f},{2.0333333f,4.7128f,-0.33726257f,-0.33726266f},{2.3166666f,4.6152f,-0.28676912f,-0.2867691f},{2.6833334f,4.5264f,-0.28080007f,-0.28080007f},{2.9833333f,4.428f,1.4958331e-07f,-INFINITY},{3.3333333f,4.428f,0.0f,0.0f}};
inline constexpr SourceNightWalker41RootKey r4[]={{0.5833333f,5.131f,0.0f,0.0f},{0.8333333f,-8.992f,1.5258789e-05f,0.0f}};
}
namespace SourceNightWalker4001Graph41 {
inline constexpr FusionSourceGraph313Condition e1c0[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Attacking,2,0.0f}};
inline constexpr FusionSourceGraph313Edge e1[]={{2,0.15f,0.0f,0.75f,false,true,true,e1c0,2}};
inline constexpr FusionSourceGraph313Condition e2c0[]={{FusionSourceGraph313Param::Speed,3,0.0f},{FusionSourceGraph313Param::Attacking,1,0.0f}};
inline constexpr FusionSourceGraph313Edge e2[]={{1,0.15f,0.0f,0.75f,false,true,true,e2c0,2}};
inline constexpr FusionSourceGraph313Marker m1[]={{0.4f,FusionSourceGraph313Event::PlantAnimAttack41,0}};
inline constexpr FusionSourceGraph313State states[]={{"idle","idle",2.0f,1.0f,true,1,false,nullptr,0,nullptr,0,-1},{"shoot","shoot",1.0f,1.0f,true,1,false,e1,1,m1,1,-1},{"walk","walk",2.0f,1.0f,true,1,false,e2,1,nullptr,0,-1}};
inline constexpr uint8_t indices[]={0,1,2};
inline constexpr FusionSourceGraph313Layer layers[]={{0,indices,3,nullptr,0,false}};
inline constexpr FusionSourceGraph313 graph={4001,states,3,layers,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41(17),SourceAttackPhase41(18),SourceAttackPhase41(19)};
inline bool Fade(SourceAttackPhase41 from,SourceAttackPhase41 to,float seconds){return to==phases[2]&&(((from==phases[0]||from==phases[2])&&seconds==0.2f)||(from==phases[1]&&seconds==0.1f));}
inline const SourcePlantGraph41Profile profile=[] {SourcePlantGraph41Profile p{&graph,phases,false,"idle",1,false,FusionSourceGraph313Param::Shoot2,ReadNativeSourceNightWalker41Graph,nullptr,nullptr,nullptr,MoveNativeSourceNightWalker41Root,Fade};p.primaryParameter=FusionSourceGraph313Param::Die;return p;}();
inline constexpr SourceNightWalker41RootKey r2[]={{0.0f,0.0f,0.0f,-1.6666666f},{2.0f,-3.3333333f,-1.6666671f,0.0f}};
}
inline const SourcePlantGraph41Profile& SourceNightWalker41Profile(uint16_t kind){return kind==4001?SourceNightWalker4001Graph41::profile:SourceNightWalker4000Graph41::profile;}
inline bool SourceNightWalker41AttackValid(uint16_t kind,const SourcePlantAttack41State&s,uint32_t events){return s.policy==SourcePlantAttack41Policy::DamageOnly&&SourceShooterParent41Fresh(s.parent)&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceNightWalker41Profile(kind),s.timeline,events,false):events==0);}
inline double SourceNightWalker41CurveAt(const SourceNightWalker41RootKey*keys,unsigned count,uint32_t loops,float seconds){const auto&first=keys[0];const auto&last=keys[count-1];double value=first.value;if(seconds>=last.time)value=last.value;else for(unsigned i=1;i<count;++i)if(seconds<keys[i].time){const auto&a=keys[i-1];const auto&b=keys[i];if(seconds<=a.time)value=a.value;else if(!std::isfinite(a.outSlope)||!std::isfinite(b.inSlope))value=a.value;else{const double dt=b.time-a.time,t=(seconds-a.time)/dt,t2=t*t,t3=t2*t;value=(2*t3-3*t2+1)*a.value+(t3-2*t2+t)*dt*a.outSlope+(-2*t3+3*t2)*b.value+(t3-t2)*dt*b.inSlope;}break;}return double(loops)*(last.value-first.value)+value-first.value;}
inline double SourceNightWalker41RootAt(uint16_t kind,SourceAttackPhase41 phase,uint32_t loops,float seconds){if(kind==4000&&phase==SourceAttackPhase41(19))return SourceNightWalker41CurveAt(SourceNightWalker4000Graph41::r2,11,loops,seconds);if(kind==4000&&phase==SourceAttackPhase41(21))return SourceNightWalker41CurveAt(SourceNightWalker4000Graph41::r4,2,loops,seconds);if(kind==4001&&phase==SourceAttackPhase41(19))return SourceNightWalker41CurveAt(SourceNightWalker4001Graph41::r2,2,loops,seconds);return 0;}
}
