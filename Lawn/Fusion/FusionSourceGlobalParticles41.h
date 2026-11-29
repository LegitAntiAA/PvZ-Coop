#pragma once
#include <cstdint>
namespace LawnFusion {
// Explicit admitted rows only. Wire codes fit the existing u16 reliable event;
// they are resolved before any vanilla particle-definition array is addressed.
struct NativeGlobalParticle41Binding {
    uint16_t sourceKind,resourceKind,wireEffect;
    const char* effect;
    const char* effectSha256;
    bool admitBySource=true; // false preserves an existing legacy source-kind route.
};
inline constexpr NativeGlobalParticle41Binding kNativeGlobalParticles41[]={
    {41,9041,0x6029,"source41/star6/41/effect.json","c943eb7714514de3f1f482b5c7f375d95fff1b394b69f05bac54a44473ce5b30",false},
    {45,9045,0x602d,"source41/star6/45/effect.json","e08137657c577c28fc5d19f590e6b360e558cf5d1479d9f797de16627597717c",false},
    {14,9015,0x600e,"source41/pooled14/effect.json","70bfcf458e6401e96842bec3df5d867938fa8134ffde607abe20dd14407fe6bc",false},
    {11,9011,0x600b,"source41/11/effect.json","33e0202fabac1ac47f802dac54ec494346d799be3331b4777e02c65a256b09de",false},
    {17,8917,0x6011,"source41/17/effect.json","d0b7cd347229836459e3748f7e3fe85a499df9d60dce8aa2d1cfb91bccbea7c7"},
    {54,9014,0x6036,"source41/54/effect.json","4bd12fba93e19fc333c75ca8a3bfdf24490c2379c1b0568e91e90c459b16b222",false},
    // CreateParticle static-array identity; not ResourcesManager enum-name lookup.
    {91,8991,0x605b,"source41/91/effect.json","4bd078c79a9ed7870dd5196f9f822ba4650f340a0bcf21f994a6e262e3f10748"},
    {92,8992,0x605c,"source41/92/effect.json","a3a53c1fd280138ea304a476835697352db903f9fa314e35326cbb18f840448f"},
    {93,8993,0x605d,"source41/93/effect.json","a3fb2666f6f93e6fa1156a0731d0a7a483229cd26dbb1f25dd21d9ff69647f3e"},
    {94,8994,0x605e,"source41/94/effect.json","98d3322d8b1578ff014f8d668f97b969d633aa6e6a7578d97d1e0366e8105e3a"},
};
inline constexpr const NativeGlobalParticle41Binding* FindNativeGlobalParticleSource41(uint16_t source)
{for(const auto& p:kNativeGlobalParticles41)if(p.admitBySource&&p.sourceKind==source)return &p;return nullptr;}
inline constexpr const NativeGlobalParticle41Binding* FindNativeGlobalParticleResource41(uint16_t resource)
{for(const auto& p:kNativeGlobalParticles41)if(p.resourceKind==resource)return &p;return nullptr;}
inline constexpr const NativeGlobalParticle41Binding* FindNativeGlobalParticleWire41(int effect)
{for(const auto& p:kNativeGlobalParticles41)if(p.wireEffect==effect)return &p;return nullptr;}
}
