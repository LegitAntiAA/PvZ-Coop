#pragma once
#include <cstdint>
namespace LawnFusion {
inline bool SourceSquashDoomClass41(uint16_t kind){return kind>=235&&kind<=238;}
inline bool SourceSquashJumpClass41(uint16_t kind){return kind==28||SourceSquashDoomClass41(kind);}
inline bool SourceSquashDoomBig41(uint16_t kind){return kind==236||kind==238;}
inline bool SourceSquashDoomUltimate41(uint16_t kind){return kind==237||kind==238;}
inline uint16_t SourceSquashDoomInput41(uint16_t kind){return kind==235?23:kind==236?126:kind==237?194:kind==238?195:65535;}
inline uint16_t SourceSquashDoomOutput41(uint16_t kind){return kind==23?235:kind==126?236:kind==194?237:kind==195?238:0;}
}
