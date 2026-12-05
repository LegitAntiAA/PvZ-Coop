#pragma once
#include <charconv>
#include <cmath>
#include <cstdint>
#include <string_view>

namespace LawnFusion
{
// Serialized Sprite.m_RD flags, independent of the public enum's Any=15.
// The serialized packer additionally uses 4 for a quarter turn.
inline bool ReadFusionSpritePacking(std::string_view sprite,uint32_t& flags)
{
    constexpr std::string_view begin="\n  m_RD:",field="\n    settingsRaw:";
    const auto start=sprite.find(begin);
    if(start==std::string_view::npos)return false;
    const auto stop=sprite.find("\n  m_",start+begin.size());
    const auto render=sprite.substr(start,stop==std::string_view::npos?sprite.size()-start:stop-start);
    auto at=render.find(field);
    if(at==std::string_view::npos)return false;
    at+=field.size();while(at<render.size()&&(render[at]==' '||render[at]=='\t'))++at;
    auto end=render.find('\n',at);if(end==std::string_view::npos)end=render.size();
    while(end>at&&(render[end-1]==' '||render[end-1]=='\t'||render[end-1]=='\r'))--end;
    uint32_t value=0;const auto result=std::from_chars(render.data()+at,render.data()+end,value);
    if(result.ec!=std::errc{}||result.ptr!=render.data()+end)return false;
    const auto rotation=(value>>2)&15u;
    if((value&1u)&&rotation>4)return false;
    flags=value;return true;
}

// Input UV is the old unrotated uvTransform reconstruction, with top-down V.
// Reflection/rotation happens in texture pixels, so non-square atlases and
// quarter-turned non-square sprites retain their authored aspect ratio.
inline bool ApplyFusionSpritePackingUV(uint32_t flags,double textureWidth,double textureHeight,
    double rectX,double rectTop,double rectWidth,double rectHeight,double& u,double& v)
{
    if(!std::isfinite(u)||!std::isfinite(v))return false;
    if(!(flags&1u))return true;
    const auto rotation=(flags>>2)&15u;if(rotation>4)return false;
    if(!rotation)return true;
    if(!std::isfinite(textureWidth)||!std::isfinite(textureHeight)||textureWidth<=0||textureHeight<=0||
       !std::isfinite(rectX)||!std::isfinite(rectTop)||!std::isfinite(rectWidth)||!std::isfinite(rectHeight)||
       rectWidth<=0||rectHeight<=0)return false;
    const double centerU=(rectX+rectWidth*.5)/textureWidth;
    const double centerV=(rectTop+rectHeight*.5)/textureHeight;
    const double dx=(u-centerU)*textureWidth,dy=(v-centerV)*textureHeight;
    double x=dx,y=dy;
    switch(rotation)
    {
    case 1:x=-dx;break;
    case 2:y=-dy;break;
    case 3:x=-dx;y=-dy;break;
    case 4:x=-dy;y=dx;break;
    }
    const double nextU=centerU+x/textureWidth,nextV=centerV+y/textureHeight;
    if(!std::isfinite(nextU)||!std::isfinite(nextV))return false;
    u=nextU;v=nextV;return true;
}
}
