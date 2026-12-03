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
 return s.height>=0; // SuperHurricane998 adds fixedDeltaTime to the real velocity; no source upper clamp.
}
enum class SourceLaunch41Disposition:uint8_t {Unsupported,Ignore,Ordinary,Gargantuar,Imp};
inline SourceLaunch41Disposition SourceLaunch41Policy(uint16_t kind)
{
 // Source 4.1 TypeConfiguration categories, actual Pogo/Bungi ancestry and
 // each root Rigidbody2D.m_BodyType=1; no native carrier/type inference.
 constexpr uint16_t ignore[]={14,16,18,31,32,34,43,44,45,46,63,112,200,201,209,212,216,218,219,220,221,222,223,224,228,229,230,231,234,235,237,243,244,249,259,260,261,310,311,312,313,314,321,322,323,333,334,335,339};
 for(auto k:ignore)if(kind==k)return SourceLaunch41Disposition::Ignore;
 constexpr uint16_t gargantuar[]={35,36,38,39,76,88,121,122,123,124,233,240,241,254,336,337,338};
 for(auto k:gargantuar)if(kind==k)return SourceLaunch41Disposition::Gargantuar;
 constexpr uint16_t ordinary[]={0,1,2,3,4,5,6,7,8,9,10,11,12,13,15,17,19,20,21,22,23,24,25,26,27,28,29,30,33,40,41,42,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,64,65,66,67,68,69,70,71,72,73,74,75,77,78,79,80,81,82,83,84,85,86,87,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,113,114,115,116,117,118,119,120,125,126,127,128,129,130,131,132,133,134,135,202,203,204,205,206,207,208,210,211,213,214,215,217,225,226,227,232,236,238,239,242,245,246,247,248,250,251,252,253,255,256,257,258,262,300,301,302,303,304,305,306,307,308,309,315,316,317,318,319,320,324,325,326,327,328,329,330,331,332};
 for(auto k:ordinary)if(kind==k)return SourceLaunch41Disposition::Ordinary;
 // Genuine Imp branch adds Blow, sets status16/originSpeed0 and zero velocity.
 if(kind==37)return SourceLaunch41Disposition::Imp;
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
