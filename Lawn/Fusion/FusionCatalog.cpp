#include "FusionCatalog.h"

namespace LawnFusion
{
namespace
{
#include "../../assets/fusion/catalog/FusionCatalogData.inc"
#include "../../assets/fusion/catalog/FusionSource41CohortData.inc"

template <typename T, size_t N>
constexpr bool SortedUniqueIds(const T (&entries)[N])
{
    for(size_t i=1;i<N;++i)if(entries[i-1].id>=entries[i].id)return false;
    return true;
}
static_assert(SortedUniqueIds(kFusionSource41FirstPlants));
static_assert(SortedUniqueIds(kFusionSource41FirstAlmanac));
static_assert(SortedUniqueIds(kFusionSource41FirstBullets));
static_assert(SortedUniqueIds(kFusionSource41FirstZombies));
static_assert(SortedUniqueIds(kFusionSource41FirstZombieStats));
static_assert(SortedUniqueIds(kFusionSource41FirstZombieAlmanac));

template <typename T, size_t N>
constexpr const T* FindById(const T (&entries)[N], int id)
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

// Built once on first use: reference tables are const, not constexpr.
// One immutable enumeration for both Count and At: keep the reference prefix,
// resolve its source overrides, then append each new source record exactly once.
template <typename T, size_t N, size_t M>
struct CatalogRegistry
{
    const T* entries[N + M]{};
    size_t count = 0;
    constexpr CatalogRegistry(const T (&reference)[N], const T (&source)[M])
    {
        for (const auto& entry : reference)
        {
            const auto* replacement = FindById(source, entry.id);
            entries[count++] = replacement ? replacement : &entry;
        }
        for (const auto& entry : source)
            if (!FindById(reference, entry.id)) entries[count++] = &entry;
    }
    constexpr const T* At(size_t index) const { return index < count ? entries[index] : nullptr; }
};
const auto& PlantRegistry()
{
    static const CatalogRegistry registry(kFusionPlants, kFusionSource41FirstPlants);
    return registry;
}
const auto& PlantBookRegistry()
{
    static const CatalogRegistry registry(kFusionPlantAlmanac, kFusionSource41FirstAlmanac);
    return registry;
}
const auto& ZombieRegistry()
{
    static const CatalogRegistry registry(kFusionZombies, kFusionSource41FirstZombies);
    return registry;
}
const auto& ZombieBookRegistry()
{
    static const CatalogRegistry registry(kFusionZombieAlmanac, kFusionSource41FirstZombieAlmanac);
    return registry;
}
const auto& BulletRegistry()
{
    static const CatalogRegistry registry(kFusionBullets, kFusionSource41FirstBullets);
    return registry;
}
}

const FusionAlmanacEntry* FusionFindReferencePlantAlmanac231(int id) { return FindById(kFusionPlantAlmanac,id); }
const FusionAlmanacEntry* FusionFindPlantAlmanac(int id)
{
    if(const auto* entry=FindById(kFusionSource41FirstAlmanac,id))return entry;
    return FusionFindReferencePlantAlmanac231(id);
}
size_t FusionReferencePlantAlmanacCount231() { return sizeof(kFusionPlantAlmanac) / sizeof(kFusionPlantAlmanac[0]); }
const FusionAlmanacEntry* FusionPlantAlmanacAt(size_t index) { return PlantBookRegistry().At(index); }
size_t FusionPlantAlmanacCount() { return PlantBookRegistry().count; }
const FusionAlmanacEntry* FusionFindReferenceZombieAlmanac231(int id) { return FindById(kFusionZombieAlmanac,id); }
const FusionAlmanacEntry* FusionFindZombieAlmanac(int id)
{
    if(const auto* entry=FindById(kFusionSource41FirstZombieAlmanac,id))return entry;
    return FusionFindReferenceZombieAlmanac231(id);
}
size_t FusionReferenceZombieAlmanacCount231() { return sizeof(kFusionZombieAlmanac)/sizeof(kFusionZombieAlmanac[0]); }
const FusionAlmanacEntry* FusionZombieAlmanacAt(size_t index) { return ZombieBookRegistry().At(index); }
size_t FusionZombieAlmanacCount() { return ZombieBookRegistry().count; }

bool FusionUsesSource41Plant(int id) { return FindById(kFusionSource41FirstPlants,id)!=nullptr; }
bool FusionUsesSource41Zombie(int id) { return FindById(kFusionSource41FirstZombies,id)!=nullptr; }
const FusionPlantDefinition* FusionFindReferencePlant231(int id) { return FindById(kFusionPlants,id); }
const FusionPlantDefinition* FusionFindPlant(int id)
{
    if(const auto* entry=FindById(kFusionSource41FirstPlants,id))return entry;
    return FindById(kFusionPlants,id);
}
const FusionPlantDefinition* FusionPlantAt(size_t index) { return PlantRegistry().At(index); }
size_t FusionPlantCount() { return PlantRegistry().count; }
const FusionEntityName* FusionFindZombie(int id)
{
    if(const auto* entry=FindById(kFusionSource41FirstZombies,id))return entry;
    return FindById(kFusionZombies,id);
}
const FusionEntityName* FusionZombieAt(size_t index) { return ZombieRegistry().At(index); }
size_t FusionZombieCount() { return ZombieRegistry().count; }
const FusionZombieStats* FusionFindZombieStats(int id)
{
    if(const auto* entry=FindById(kFusionSource41FirstZombieStats,id))return entry;
    return FindById(kFusionZombieStats,id);
}
const FusionEntityName* FusionFindBullet(int id)
{
    if(const auto* entry=FindById(kFusionSource41FirstBullets,id))return entry;
    return FindById(kFusionBullets,id);
}
const FusionEntityName* FusionBulletAt(size_t index) { return BulletRegistry().At(index); }
size_t FusionBulletCount() { return BulletRegistry().count; }
}
