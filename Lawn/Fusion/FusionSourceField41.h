#pragma once
#include "../../ConstEnums.h"
#include <cstdint>
#include <string_view>
class Board;
namespace LawnFusion
{
// Root binds this to the actual immutable active campaign descriptor.
// No false-returning stub is part of this candidate.
bool QueryNativeSourceCampaignScene41(const Board*,uint16_t& scene);
struct NativeField41ParticleAnchor {int64_t component=0;float x=0,y=0;bool active=false;};
struct NativeField41ParticleProfile
{uint16_t resource,scene;int64_t component;const char* node;const char* effectSha;};
inline constexpr NativeField41ParticleProfile kNativeField41Particles[]={
{7500,18,198291844617409189LL,"Snow","68810da726fb3b27c08fb521d202efac591d700224a19eacb6409494d4589f78"},
{7501,18,198833703512093738LL,"Snow2","98d2a3776974b9629e3fae22524792ad4ef8ddb50a32e6ad19bf1df1d7ab14eb"},
{7502,20,198107629493147155LL,"Snow","6843dbb9a5bf95d89066194ebb626f2bfd188613aa6fba9a82c3021db38b314e"},
{7503,20,198726790013014859LL,"Snow2","e7a5b1b1867b8b097db44a9896bc183df524888bfdfe67cbc21b27bfb0d8c726"},
{7504,40,198217368724061974LL,"Snow","cb98892565072a592abc18a7e59db2aacfc1a111df1da045a8c16caf3d5c1710"},
{7505,40,198060945828524476LL,"Snow2","ea228b7fc7b72f93e4e359b51732cdee27a670793151d3673a4f4c25bb799cda"},
};
inline const char* NativeField41ModelHash(uint16_t scene)
{
    if(scene==21)return "9fad07884c97ff203a99d77fd67825775834bb8fb6878c71852602da2afc6f0b";
    if(scene==18)return "4e50b4b925746f2cd04a257ba29dc57a1022c37cf933e48b19fb1c6d60b6a46a";
    if(scene==20)return "9be237aa9150c8f0befdfbc6fe0b2ce37852cf404612bef5f06def8b6c04701b";
    if(scene==40)return "61f3b8372adbf12e94919787bfb8e05c1b8ebca94597b60a7b86eda995fbb686";
    return nullptr;
}
inline const NativeField41ParticleProfile* FindNativeField41Particle(uint16_t id)
{for(const auto& p:kNativeField41Particles)if(p.resource==id)return &p;return nullptr;}
inline bool NativeField41SourceIdentity(uint16_t scene,const char* prefab,int64_t component)
{
    for(const auto& p:kNativeField41Particles)if(p.scene==scene&&p.component==component)
    {
        const char* expected=scene==18?"Resources/background/prefab/Snow.prefab":scene==20?"Resources/background/prefab/Snow_6.prefab":"Resources/background/prefab/NightSnow.prefab";
        return std::string_view(prefab)==expected;
    }
    return false;
}
}
