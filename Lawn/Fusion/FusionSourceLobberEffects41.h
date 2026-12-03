#pragma once
#include "../../ConstEnums.h"
#include <cstdint>
namespace LawnFusion {
// Finite source ParticleType and native resource cache identities are separate.
struct NativeLobberEffect41Binding {uint16_t sourceKind,resourceKind;int particleEffect;const char* effect;const char* effectSha256;bool reuseExisting;};
inline constexpr NativeLobberEffect41Binding kNativeLobberEffects41[]={
    {0,7300,PARTICLE_FUSION_SOURCE41_ORDINARY0,"source41/ordinary7/0/effect.json","295bca3ae123bf60f06f82d9f046c9f63341c60c377c423f09185872c59de034",true},
    {55,8955,PARTICLE_FUSION_SOURCE41_LOBBER55,"source41/lobber11/55/effect.json","4ca8c4553699dac534f6608c90d426d6ec6d75b7704e31c7755405e6d61d55a3",false},
    {56,8956,PARTICLE_FUSION_SOURCE41_LOBBER56,"source41/lobber11/56/effect.json","cf7acb19e84d8d5f19c2015953f0a7b3864df12e0f50cbb2555429580d654745",false},
    {57,57,PARTICLE_FUSION_SOURCE57,"source41/57/effect.json","1b05a5f7d0127f79940fe448c8df4dbef55a4cb4d40c7cfdce5b867fe354b91e",true},
    {58,8958,PARTICLE_FUSION_SOURCE41_LOBBER58,"source41/lobber11/58/effect.json","8dabe408ae3a237697fd58a4f3ac231f57c6710ef57bf4aab5a71ac8fa08576e",false},
    {60,8960,PARTICLE_FUSION_SOURCE41_LOBBER60,"source41/lobber11/60/effect.json","bfb38603ef74a7237af7ef5a3d6acf7c3a792cec696ab82b7124089b394bb473",false},
    {61,8961,PARTICLE_FUSION_SOURCE41_LOBBER61,"source41/lobber11/61/effect.json","5addd69dc149267e31ada6ecf84dd8907f75e6b4a70fbd023269fb1018d5ba2d",false},
    {74,8974,PARTICLE_FUSION_SOURCE41_LOBBER74,"source41/lobber11/74/effect.json","971fb0f9a1fc4c0268f0e40947786b9a8c891f99bb5be279c329f412462ca622",false},
    {84,8984,PARTICLE_FUSION_SOURCE41_LOBBER84,"source41/lobber11/84/effect.json","4472647034ae87b23e569f5bbbe9c18050344a2067747e79fa1e6391c9731cce",false},
};
inline constexpr const NativeLobberEffect41Binding* FindNativeLobberEffect41(uint16_t source)
{for(const auto& x:kNativeLobberEffects41)if(x.sourceKind==source)return &x;return nullptr;}
inline constexpr const NativeLobberEffect41Binding* FindNativeLobberEffectResource41(uint16_t resource)
{for(const auto& x:kNativeLobberEffects41)if(x.resourceKind==resource)return &x;return nullptr;}
inline constexpr bool TryGetNativeLobberEffectReceiver41(int effect,uint16_t& resource)
{for(const auto& x:kNativeLobberEffects41)if(x.particleEffect==effect){resource=x.resourceKind;return true;}return false;}
inline constexpr bool TryGetNativeLobberProjectileEffect41(uint16_t kind,uint16_t& source,bool& emitted)
{uint16_t id=0;switch(kind){case 267:case 266:case 52:id=0;break;case 53:id=84;break;case 265:case 264:case 268:case 59:id=55;break;case 60:id=56;break;
 case 61:source=0xffff;emitted=false;return true;case 62:case 63:id=57;break;case 64:id=58;break;
 case 66:id=60;break;case 67:id=61;break;case 86:id=74;break;default:return false;}source=id;emitted=true;return true;}
}
