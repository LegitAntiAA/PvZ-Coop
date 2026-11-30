#pragma once
#include <cstdint>
namespace LawnFusion {
inline bool SourceCannon41Kind(uint16_t k)
{return k==1120||k==1122||k==1123||k==1132;}
inline uint16_t SourceCannon41Payload(uint16_t k)
{return k==1120?65:k==1122?68:k==1123?69:k==1132?73:0xffff;}
inline bool SourceCannon41Projectile(uint16_t k)
{return k==65||k==68||k==69||k==73||k==184;}
}
