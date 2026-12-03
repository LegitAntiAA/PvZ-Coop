#pragma once
#include "FusionSourceProjectileClass41Rules.h"
#include <cstdint>
#include <vector>
namespace LawnFusion {
struct SourceMagnetNut1279Ref41 {uint16_t id=0;uint32_t token=0;};
struct SourceMagnetNut1279Count41 {uint16_t kind=0;int64_t count=0;};
struct SourceMagnetNut1279State41 {bool ready=false;std::vector<SourceMagnetNut1279Ref41> bullets;std::vector<SourceMagnetNut1279Count41> counts;};
inline bool SourceMagnetNut1279Fresh41(const SourceMagnetNut1279State41&s){return !s.ready&&s.bullets.empty()&&s.counts.empty();}
inline bool SourceMagnetNut1279Valid41(const SourceMagnetNut1279State41&s){
 if(!s.ready||s.bullets.size()>65535||s.counts.size()>65535)return false;
 // Source uses List.Add, so a redirected/re-captured Bullet may occur twice.
 for(const auto&r:s.bullets)if(!r.id||!r.token)return false;
 for(size_t i=0;i<s.counts.size();++i){if(!SourceActualBulletClass41(s.counts[i].kind))return false;for(size_t j=0;j<i;++j)if(s.counts[j].kind==s.counts[i].kind)return false;}return true;
}
}
