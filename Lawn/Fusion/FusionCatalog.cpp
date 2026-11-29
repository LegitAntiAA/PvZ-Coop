#include "FusionCatalog.h"

namespace LawnFusion
{
namespace
{
#include "../../assets/fusion/catalog/FusionCatalogData.inc"
#include "../../assets/fusion/catalog/FusionSource41CohortData.inc"

template <typename T, size_t N>
const T* FindById(const T (&entries)[N], int id)
{
    if (id < 0 || id >= kFusionNoPlant)
        return nullptr;
    size_t first = 0;
    size_t last = N;
    while (first < last)
    {
        const size_t middle = first + (last - first) / 2;
        if (entries[middle].id < id)
            first = middle + 1;
        else
            last = middle;
    }
    return first < N && entries[first].id == id ? &entries[first] : nullptr;
}
}

const FusionAlmanacEntry* FusionFindReferencePlantAlmanac231(int id) { return FindById(kFusionPlantAlmanac,id); }
const FusionAlmanacEntry* FusionFindPlantAlmanac(int id)
{
    if(const auto* entry=FindById(kFusionSource41FirstAlmanac,id))return entry;
    return FusionFindReferencePlantAlmanac231(id);
}
const FusionAlmanacEntry* FusionPlantAlmanacAt(size_t index) { return index < FusionPlantAlmanacCount() ? FusionFindPlantAlmanac(kFusionPlantAlmanac[index].id) : nullptr; }
size_t FusionPlantAlmanacCount() { return sizeof(kFusionPlantAlmanac) / sizeof(kFusionPlantAlmanac[0]); }
const FusionAlmanacEntry* FusionFindZombieAlmanac(int id) { return FindById(kFusionZombieAlmanac, id); }
const FusionAlmanacEntry* FusionZombieAlmanacAt(size_t index) { return index < FusionZombieAlmanacCount() ? &kFusionZombieAlmanac[index] : nullptr; }
size_t FusionZombieAlmanacCount() { return sizeof(kFusionZombieAlmanac) / sizeof(kFusionZombieAlmanac[0]); }

bool FusionUsesSource41Plant(int id) { return FindById(kFusionSource41FirstPlants,id)!=nullptr; }
const FusionPlantDefinition* FusionFindReferencePlant231(int id) { return FindById(kFusionPlants,id); }
const FusionPlantDefinition* FusionFindPlant(int id)
{
    if(const auto* entry=FindById(kFusionSource41FirstPlants,id))return entry;
    return FindById(kFusionPlants,id);
}
const FusionPlantDefinition* FusionPlantAt(size_t index) { return index < FusionPlantCount() ? FusionFindPlant(kFusionPlants[index].id) : nullptr; }
size_t FusionPlantCount() { return sizeof(kFusionPlants) / sizeof(kFusionPlants[0]); }
const FusionEntityName* FusionFindZombie(int id) { return FindById(kFusionZombies, id); }
const FusionEntityName* FusionZombieAt(size_t index) { return index < FusionZombieCount() ? &kFusionZombies[index] : nullptr; }
size_t FusionZombieCount() { return sizeof(kFusionZombies) / sizeof(kFusionZombies[0]); }
const FusionZombieStats* FusionFindZombieStats(int id) { return FindById(kFusionZombieStats, id); }
const FusionEntityName* FusionFindBullet(int id)
{
    if(const auto* entry=FindById(kFusionSource41FirstBullets,id))return entry;
    return FindById(kFusionBullets,id);
}
const FusionEntityName* FusionBulletAt(size_t index)
{
    constexpr size_t legacyCount=sizeof(kFusionBullets)/sizeof(kFusionBullets[0]);
    static_assert(kFusionSource41FirstBullets[0].id>102,"New bullet IDs must follow the legacy catalog");
    if(index<legacyCount)return &kFusionBullets[index];
    return index<FusionBulletCount()?&kFusionSource41FirstBullets[index-legacyCount]:nullptr;
}
size_t FusionBulletCount() { return sizeof(kFusionBullets)/sizeof(kFusionBullets[0])+sizeof(kFusionSource41FirstBullets)/sizeof(kFusionSource41FirstBullets[0]); }
}
