#pragma once
#include <cmath>
#include <cstdint>
namespace LawnFusion {
// Actual Launch70D240 + LaunchEffect3F6A80/3F6760/3F6C20. Source gravity
// comes from the actual exported Physics2DSettings: (0,-9.81).
struct SourceLaunch41State {
 bool active=false;
 float height=0,velocity=0,baseAltitude=0;
};
inline bool SourceLaunch41StateValid(const SourceLaunch41State& s)
{
 if(!std::isfinite(s.height)||!std::isfinite(s.velocity)||!std::isfinite(s.baseAltitude))return false;
 if(!s.active)return s.height==0&&s.velocity==0&&s.baseAltitude==0;
 return s.height>=0&&s.height<=1&&s.velocity>=-4&&s.velocity<=3.5f;
}
enum class SourceLaunch41Disposition:uint8_t {Unsupported,Ignore,Ordinary,Gargantuar};
inline SourceLaunch41Disposition SourceLaunch41Policy(uint16_t kind)
{
 // Source IsDriverZombie, Boss0, PogoZombie and BungiZombie hierarchies.
 constexpr uint16_t immune[]={14,16,18,31,112,200,201,216,222,223,237,310,311,312,313,314,321,322,323,333,334,335,
 43,44,46,212,218,219,220,221,224,228,229,230,231,234,235,243,244,249,259,260,261,339,32,34,209,45,63};
 for(auto k:immune)if(kind==k)return SourceLaunch41Disposition::Ignore;
 // All current19 actual source prefabs have a simulated Kinematic Rigidbody.
 // Future bodies need their runtime Kinematic binding, not an inferred AI class.
 if(kind==38||kind==39)return SourceLaunch41Disposition::Gargantuar;
 constexpr uint16_t ordinary[]={0,1,2,4,9,21,22,23,41,42,48,55,84,85,103,106,107};
 for(auto k:ordinary)if(kind==k)return SourceLaunch41Disposition::Ordinary;
 // Imp37 uses the genuine separate Imp_fly16/Rigidbody-release branch, held.
 return SourceLaunch41Disposition::Unsupported;
}
inline bool TryBeginSourceLaunch41(SourceLaunch41Disposition policy,float altitude,SourceLaunch41State& out)
{
 if(!std::isfinite(altitude)||(policy!=SourceLaunch41Disposition::Ordinary&&policy!=SourceLaunch41Disposition::Gargantuar))return false;
 out={true,0,policy==SourceLaunch41Disposition::Gargantuar?1.5f:3.5f,altitude};return true;
}
inline bool TryStepSourceLaunch41(const SourceLaunch41State& before,float dt,SourceLaunch41State& out,bool& landed)
{
 if(!SourceLaunch41StateValid(before)||!before.active||!std::isfinite(dt)||dt<=0||dt>.05f)return false;
 auto next=before;next.velocity-=9.81f*dt;next.height+=next.velocity*dt;
 // OnUpdate removes only at the current floor (+.01), on the descending leg.
 landed=next.height<=.01f&&next.velocity<=0;
 if(landed)next={};
 if(!SourceLaunch41StateValid(next))return false;out=next;return true;
}
}
