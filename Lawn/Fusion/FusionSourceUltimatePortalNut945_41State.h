#pragma once
#include <cmath>
#include <cstdint>
#include <vector>
namespace LawnFusion {
struct SourcePortalNut945Ref41 {uint16_t id=0;uint32_t token=0;};
struct SourcePortalNut945Record41 {int health=0,shield=0;};
struct SourcePortalNut945State41 {bool ready=false,holeVision=true,autoMode=false;int loseShield=0;float blackHoleCD=1,centerX=0,centerY=0;SourcePortalNut945Ref41 hole;std::vector<SourcePortalNut945Record41>records;};
inline bool SourcePortalNut945Fresh41(const SourcePortalNut945State41&s){return !s.ready&&s.holeVision&&!s.autoMode&&!s.loseShield&&s.blackHoleCD==1&&!s.centerX&&!s.centerY&&!s.hole.id&&!s.hole.token&&s.records.empty();}
inline bool SourcePortalNut945Valid41(const SourcePortalNut945State41&s){
 if(!s.ready||!std::isfinite(s.blackHoleCD)||s.blackHoleCD<0||s.blackHoleCD>16||!std::isfinite(s.centerX)||!std::isfinite(s.centerY)||bool(s.hole.id)!=bool(s.hole.token)||(!s.hole.id&&(s.centerX||s.centerY))||s.records.size()>151)return false;
 for(const auto&r:s.records)if(r.shield<0)return false;return true;
}
}
