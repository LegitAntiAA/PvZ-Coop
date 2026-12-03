#pragma once
#include <cstdint>
class Plant;class Projectile;class Board;
namespace LawnFusion {
struct SourceAttackTimeline41;struct SourceAttackTimelinePose41;struct SourceDelayedAction41;struct FusionSourceGraph313Parameters;
bool IsNativeSourceUltimateGatling927_41(const Plant*);
bool CanInvokeNativeSourceUltimateGatling927_41(const Plant*);
bool InvokeNativeSourceUltimateGatling927_41(Plant*,bool animShoot,bool secondary,Projectile*&);
bool StartNativeSourceUltimateGatling927_41(Plant*);
void RemoveNativeSourceUltimateGatling927_41(Plant*);
void ResumeNativeSourceUltimateGatling927_41(Board*,const SourceDelayedAction41&);
bool ReadNativeSourceUltimateGatlingBase927_41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourceUltimateGatlingBase927_41(Plant*,const SourceAttackTimeline41&,uint32_t);
bool ReadNativeSourceUltimateGatlingParameters927_41(const Plant*,FusionSourceGraph313Parameters&);
bool GetNativeSourceUltimateGatlingPose927_41(const Plant*,bool base,SourceAttackTimelinePose41&);
}
