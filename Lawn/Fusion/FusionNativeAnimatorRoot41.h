#pragma once
#include <cstdint>
class Zombie;class Board;class LawnApp;
namespace LawnFusion {
// HOST ONLY observation of the last real body Animator update. Not FNS state,
// not a replay clock, and never reconstructed from speed or root translation.
struct NativeAnimatorRoot41Mirror {
 float sourceDeltaX=0;uint32_t epoch=0;uint64_t lifetimeSerial=0;bool ready=false;int nativeTick=-1;
};
class NativeAnimatorRoot41Update {
public:
 explicit NativeAnimatorRoot41Update(Zombie*,bool bodyUpdate=true);
 ~NativeAnimatorRoot41Update();
 NativeAnimatorRoot41Update(const NativeAnimatorRoot41Update&)=delete;
 NativeAnimatorRoot41Update& operator=(const NativeAnimatorRoot41Update&)=delete;
 bool AddNativePixelsX(double); // Exact inverse of the existing horizontal board projection.
 bool AddSourceWorldX(double); // Sum already evaluated/blended authored segments.
 void Invalidate(){good=false;}
 bool Finish(); // Publish once, after this actual Animator update completed.
private:
 Zombie* Resolve()const;
 LawnApp* app=nullptr;Board* board=nullptr;uint64_t lifetime=0;
 int nativeTick=-1;uint32_t epoch=0,uid=0,token=0;uint16_t kind=0xffff;double sum=0;
 bool good=false,finished=false;
};
// Same allocated source object/full UID/epoch/context lifetime, host read only.
// A missing/unobserved/failed body update is false, never an invented zero.
bool NativeAnimatorRoot41TrackMatches(const Zombie*,const char* nativeTrack);
void PublishNativeAnimatorRootPixels41(Zombie*,double nativeDeltaX,bool authoredKnown);
bool QueryNativeSourceAnimatorRootX41(const Zombie*,float& sourceDeltaX);
}
