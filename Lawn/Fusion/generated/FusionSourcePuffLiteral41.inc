// Generated from exact whole source Shoot1 bodies; no cohort activation.
struct SourcePuffLiteral41 {uint16_t actor,payload,soundFirst,soundCount;float offsetX;};
constexpr SourcePuffLiteral41 kSourcePuffLiterals41[]={
{929,95,68,1,0.0f},
{1152,90,3,2,0.1f},
};
const SourcePuffLiteral41* FindSourcePuffLiteral41(uint16_t kind){for(const auto&r:kSourcePuffLiterals41)if(r.actor==kind)return &r;return nullptr;}
