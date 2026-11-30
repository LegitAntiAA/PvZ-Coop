#pragma once
#include "FusionSourceMine41Geometry.generated.h"
#include <vector>
#include <cmath>
#include <cstdint>
namespace LawnFusion {
struct SourceTorchFume41Pulse {float elapsed=0;uint8_t event=0;};
struct SourceTorchFume41State {bool trigger=false;uint8_t phase=0;float seconds=0;std::vector<SourceTorchFume41Pulse> pending;};
inline bool SourceTorchFume41StateValid(uint16_t kind,const SourceTorchFume41State&s){
    if(!std::isfinite(s.seconds)||s.phase>2||s.seconds<0||s.seconds>(s.phase==1?.85f:.35f)||s.pending.size()>65535)return false;
    if(kind!=1389)return !s.trigger&&!s.phase&&s.seconds==0&&s.pending.empty();
    if(!s.phase&&s.seconds!=0)return false;
    for(const auto&p:s.pending)if(!std::isfinite(p.elapsed)||p.elapsed<0||p.elapsed>.46f||p.event>2||p.elapsed+1.e-6f<float(p.event)*.15f)return false;
    return true;
}

inline bool SourceTorch41MainKind(uint16_t k){return k==1059||k==1282||k==1288||k==1391||k==1394||k==1389||k==1197||k==1178;}
struct SourceTorch41Box{uint16_t kind;float x,y,w,h;};
inline constexpr SourceTorch41Box kSourceTorch41Boxes[]={
    {1178,-0.037944794f,2.1502182f,4.0103054f,4.3897567f},
    {1178,0.5312302f,2.600934f,1.4553399f,4.734662f},
    {1197,-0.033859253f,1.9977412f,4.3860025f,3.9119606f},
    {1197,0.69413054f,2.268621f,2.1173797f,3.844242f},
    {1389,-0.05593586f,2.196741f,4.2849407f,4.295108f},
    {1389,0.7885883f,2.9018958f,1.8839855f,5.563041f},
    {1394,-0.037944794f,2.1502182f,4.0103054f,4.3897567f},
    {1394,0.5312302f,2.600934f,1.4553399f,4.734662f},
    {1391,-0.037944794f,2.1502182f,4.0103054f,4.3897567f},
    {1391,0.5312302f,2.600934f,1.4553399f,4.734662f},
    {1059,0.034404993f,2.4533086f,2.9404674f,4.5028734f},
    {1059,0.50920033f,2.6027756f,2.0184007f,4.5816135f},
    {1282,0.034404993f,2.4533086f,2.9404674f,4.5028734f},
    {1282,0.50920033f,2.6027756f,2.0184007f,4.5816135f},
    {1288,0.71132326f,2.2949948f,3.2265844f,4.5240726f},
    {1288,0.0f,1.2722903f,4.5750303f,2.2407467f},
};
}
