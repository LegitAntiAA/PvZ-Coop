#ifndef LAWN_FUSION_SOURCE_PLANT_DAMAGE_ALIAS41_H
#define LAWN_FUSION_SOURCE_PLANT_DAMAGE_ALIAS41_H
#include "FusionPlantAttack41Rules.h"
#include <memory>
class Plant;
namespace LawnFusion {
// Host-only managed Dictionary reference. Each DTO retains its owner's last
// attackDamage calculation; sharing never broadcasts a recomputation.
struct SourcePlantDamageDictionary41 {
 std::array<SourceAttackContribution41,66> entries{};uint8_t count=0;
 uint32_t epoch=0;uint64_t lifetimeSerial=0;
};
struct SourcePlantDamageAlias41 {
 uint32_t token=0;uint16_t netId=0,kind=0;
 std::shared_ptr<SourcePlantDamageDictionary41> dictionary;
};
bool ShareNativeSourcePlantDamageDictionary41(Plant* parent,Plant* child);
void RemoveNativeSourcePlantDamageDictionary41(Plant*);
// Actual readonly speed/health Dictionaries. Cached calculation fields stay
// canonical in sourceAttack41 and native HP; these entries are never aggregates.
struct SourcePlantModifierBook41 {
 uint32_t token=0,epoch=0;uint16_t netId=0,kind=0;uint64_t lifetimeSerial=0;
 std::vector<SourceAttackContribution41> speed,health;
};
struct SourcePlantModifierSnapshot41 {std::vector<SourceAttackContribution41> damage,speed,health;};
bool CaptureNativeSourcePlantModifierDictionaries41(Plant*,SourcePlantModifierSnapshot41&);
bool ReplayNativeSourcePlantModifierDictionaries41(Plant*,const SourcePlantModifierSnapshot41&);
bool ModifyNativeSourcePlantSpeed41(Plant*,uint8_t key,float value);
bool ModifyNativeSourcePlantHealth41(Plant*,uint8_t key,float value,bool add=false);
}
#endif
