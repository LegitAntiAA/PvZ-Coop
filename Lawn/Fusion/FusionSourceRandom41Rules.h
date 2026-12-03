#pragma once
#include "FusionSourceRandomRoster41.h"
#include "FusionSourceHealthScale41Rules.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iterator>
#include <limits>
#include <string>
#include <vector>
namespace LawnFusion {
struct SourceRandom41Config {
 bool strongUltiZombieInRandom=false,leaderInRandom=false,levelZombieInRandom=false;
};
struct SourceRandom41Actor {
 uint32_t token=0;bool summoned=false,leader=false,buff=false;
};
inline constexpr uint16_t kSourceRandom41Leaders[]={212,218,219,220,221,222,223,224,228,229,230,234,243,244,249,259};
inline constexpr uint16_t kSourceRandom41Levels[]={300,301,302,303,304,305,306,307,308,309,310,311,312,313,314,315,316,317,318,319,320,321,322,323,324,325,326,327,328,329,330,331,332,333,334,335,336,337,338};
inline bool SourceRandom41Leader(uint16_t kind)
{return std::find(std::begin(kSourceRandom41Leaders),std::end(kSourceRandom41Leaders),kind)!=std::end(kSourceRandom41Leaders);}
inline bool SourceRandom41Level(uint16_t kind)
{return std::find(std::begin(kSourceRandom41Levels),std::end(kSourceRandom41Levels),kind)!=std::end(kSourceRandom41Levels);}
inline bool SourceRandom41Strong(uint16_t kind)
{return kind==241||kind==242||kind==245||kind==246||kind==252||kind==254||kind==257;}
// terrain -1 is the resource closure; 0/1 is the actual GetBoxType dry/water
// RemoveAll predicate. ResourcesManager inserts successful enum loads in order.
// closure=true includes both results of each actual per-Leader random decision.
template<class Draw> bool BuildSourceRandom41Pool(uint16_t parent,bool controlled,int terrain,
 const SourceRandom41Config& config,bool leader,bool closure,Draw&& draw,
 std::vector<uint16_t>& output,std::string* error=nullptr)
{
 if((parent!=105&&parent!=110&&parent!=215)||terrain< -1||terrain>1)
 {if(error)*error="Source4.1 Random parent/terrain is invalid";return false;}
 std::vector<uint16_t> next;
 for(const auto& f:kSourceRandomNpc41Facts)
 {
  bool accept=false;
  if(parent==215)
  {
   if(f.kind<200)continue;
   if(SourceRandom41Leader(f.kind))
   {
    if(controlled)continue;
    if(leader)accept=true;
    else if(config.leaderInRandom)
    {
     if(closure)accept=true;
     else {const int chosen=draw();if(chosen<0||chosen>=3){if(error)*error="Source4.1 Leader random draw is invalid";return false;}accept=chosen==0;}
    }
   }
   if(!accept)
   {
    if(f.flags&15)continue;
    if(controlled&&(f.flags&32))continue;
    if(!config.levelZombieInRandom&&SourceRandom41Level(f.kind))continue;
    if(!config.strongUltiZombieInRandom&&SourceRandom41Strong(f.kind))continue;
    accept=true;
   }
  }
  else
  {
   if((f.flags&31)||(controlled&&(f.flags&32)))continue;
   accept=true;
  }
  if(accept&&(terrain<0||bool(f.flags&64)==bool(terrain)))next.push_back(f.kind);
 }
 output.swap(next);if(error)error->clear();return true;
}
inline bool BuildSourceRandom41Closure(uint16_t parent,bool controlled,int terrain,
 const SourceRandom41Config& config,bool leader,std::vector<uint16_t>& output,std::string* error=nullptr)
{return BuildSourceRandom41Pool(parent,controlled,terrain,config,leader,true,[]{return 0;},output,error);}
// Both source callbacks multiply the six fields in F32 and truncate to source
// integers. Random105 uses Lawnf.SetZombieHealth; Diamond215 writes directly.
// Native keeps these source integers in its existing float-health projection.
inline bool TrySourceRandom41Scale(uint16_t parent,const SourceZombieHealthScale41& in,
 float factor,SourceZombieHealthScale41& out)
{
 if(parent==110){if(factor!=1)return false;out=in;return true;}
 if(parent!=105&&parent!=215)return false;
 SourceZombieHealthScale41 next;
 if(!TrySourceZombieHealthScale41(in,factor,next)||next.health<0||next.maximum<0||
    next.maximum>(std::numeric_limits<int>::max)()||next.health>(std::numeric_limits<int>::max)()||
    next.first<0||next.firstMaximum<0||next.second<0||next.secondMaximum<0)return false;
 out=next;return true;
}
}
