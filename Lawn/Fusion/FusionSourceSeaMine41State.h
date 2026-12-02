#pragma once
#include <cmath>
#include <cstdint>
namespace LawnFusion {
inline bool SourceSeaMine41Kind(uint16_t kind){return kind==1339||kind==1340;}
// Actual SeaMine.grow and Transform.localScale; the inherited PotatoMine
// flashInterval/flashTime are shared by both calls in PotatoUpdate.
struct SourceSeaMine41State {
 bool ready=false;int32_t grow=0;
 float rootScale=0,flashInterval=0,flashTime=0;
};
inline bool SourceSeaMine41Fresh(const SourceSeaMine41State&s)
{return !s.ready&&!s.grow&&!s.rootScale&&!s.flashInterval&&!s.flashTime;}
inline bool SourceSeaMine41StateValid(const SourceSeaMine41State&s)
{
 if(!s.ready)return SourceSeaMine41Fresh(s);
 const float limit=s.grow==0?.15f:s.grow==1?.20201f:.25201f;
 return s.grow>=0&&s.grow<=2&&std::isfinite(s.rootScale)&&s.rootScale>=.15f&&s.rootScale<=limit&&
  std::isfinite(s.flashInterval)&&s.flashInterval>=.2f&&s.flashInterval<=6.f&&
  std::isfinite(s.flashTime)&&s.flashTime>=0&&s.flashTime<=6.f;
}
inline bool SourceSeaMine41FieldsValid(uint16_t kind,bool source,const SourceSeaMine41State&s)
{return SourceSeaMine41Fresh(s)||(source&&SourceSeaMine41Kind(kind)&&SourceSeaMine41StateValid(s));}
}
