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
constexpr bool SourceZombieBookOnlyIdsValid()
{
    for(size_t i=0;i<sizeof(kFusionSource41BookOnlyZombieIds)/sizeof(kFusionSource41BookOnlyZombieIds[0]);++i)
    {
        const auto id=kFusionSource41BookOnlyZombieIds[i];bool book=false;
        for(const auto& r:kFusionSource41FirstZombieAlmanac)book|=r.id==id;
        if(!book)return false;
        for(const auto r:kFusionSource41AppendedZombieIds)if(r==id)return false;
        for(size_t j=0;j<i;++j)if(kFusionSource41BookOnlyZombieIds[j]==id)return false;
    }
    return true;
}
static_assert(SourceZombieBookOnlyIdsValid());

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
size_t FusionReferencePlantAlmanacCount231() { return sizeof(kFusionPlantAlmanac) / sizeof(kFusionPlantAlmanac[0]); }
const FusionAlmanacEntry* FusionPlantAlmanacAt(size_t index)
{
    const auto legacyCount=FusionReferencePlantAlmanacCount231();
    if(index<legacyCount)return FusionFindPlantAlmanac(kFusionPlantAlmanac[index].id);
    return index<FusionPlantAlmanacCount()?FusionFindPlantAlmanac(kFusionSource41AppendedPlantIds[index-legacyCount]):nullptr;
}
size_t FusionPlantAlmanacCount() { return FusionReferencePlantAlmanacCount231()+sizeof(kFusionSource41AppendedPlantIds)/sizeof(kFusionSource41AppendedPlantIds[0]); }
const FusionAlmanacEntry* FusionFindReferenceZombieAlmanac231(int id) { return FindById(kFusionZombieAlmanac,id); }
const FusionAlmanacEntry* FusionFindZombieAlmanac(int id)
{
    if(const auto* entry=FindById(kFusionSource41FirstZombieAlmanac,id))return entry;
    return FusionFindReferenceZombieAlmanac231(id);
}
size_t FusionReferenceZombieAlmanacCount231() { return sizeof(kFusionZombieAlmanac)/sizeof(kFusionZombieAlmanac[0]); }
const FusionAlmanacEntry* FusionZombieAlmanacAt(size_t index)
{
    const auto legacyCount=FusionReferenceZombieAlmanacCount231();
    if(index<legacyCount)return FusionFindZombieAlmanac(kFusionZombieAlmanac[index].id);
    const auto appendedCount=sizeof(kFusionSource41AppendedZombieIds)/sizeof(kFusionSource41AppendedZombieIds[0]);
    if(index<legacyCount+appendedCount)return FusionFindZombieAlmanac(kFusionSource41AppendedZombieIds[index-legacyCount]);
    return index<FusionZombieAlmanacCount()?FusionFindZombieAlmanac(kFusionSource41BookOnlyZombieIds[index-legacyCount-appendedCount]):nullptr;
}
size_t FusionZombieAlmanacCount() { return FusionReferenceZombieAlmanacCount231()+sizeof(kFusionSource41AppendedZombieIds)/sizeof(kFusionSource41AppendedZombieIds[0])+sizeof(kFusionSource41BookOnlyZombieIds)/sizeof(kFusionSource41BookOnlyZombieIds[0]); }

bool FusionUsesSource41Plant(int id) { return FindById(kFusionSource41FirstPlants,id)!=nullptr; }
bool FusionUsesSource41Zombie(int id) { return FindById(kFusionSource41FirstZombies,id)!=nullptr; }
const FusionPlantDefinition* FusionFindReferencePlant231(int id) { return FindById(kFusionPlants,id); }
const FusionPlantDefinition* FusionFindPlant(int id)
{
    if(const auto* entry=FindById(kFusionSource41FirstPlants,id))return entry;
    return FindById(kFusionPlants,id);
}
const FusionPlantDefinition* FusionPlantAt(size_t index)
{
    constexpr size_t legacyCount=sizeof(kFusionPlants)/sizeof(kFusionPlants[0]);
    if(index<legacyCount)return FusionFindPlant(kFusionPlants[index].id);
    return index<FusionPlantCount()?FusionFindPlant(kFusionSource41AppendedPlantIds[index-legacyCount]):nullptr;
}
size_t FusionPlantCount() { return sizeof(kFusionPlants)/sizeof(kFusionPlants[0])+sizeof(kFusionSource41AppendedPlantIds)/sizeof(kFusionSource41AppendedPlantIds[0]); }
const FusionEntityName* FusionFindZombie(int id)
{
    if(const auto* entry=FindById(kFusionSource41FirstZombies,id))return entry;
    return FindById(kFusionZombies,id);
}
const FusionEntityName* FusionZombieAt(size_t index)
{
    constexpr size_t legacyCount=sizeof(kFusionZombies)/sizeof(kFusionZombies[0]);
    if(index<legacyCount)return FusionFindZombie(kFusionZombies[index].id);
    return index<FusionZombieCount()?FusionFindZombie(kFusionSource41AppendedZombieIds[index-legacyCount]):nullptr;
}
size_t FusionZombieCount() { return sizeof(kFusionZombies)/sizeof(kFusionZombies[0])+sizeof(kFusionSource41AppendedZombieIds)/sizeof(kFusionSource41AppendedZombieIds[0]); }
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
const FusionEntityName* FusionBulletAt(size_t index)
{
    constexpr size_t legacyCount=sizeof(kFusionBullets)/sizeof(kFusionBullets[0]);
    static_assert(kFusionSource41AppendedBulletIds[0]>102,"New bullet IDs must follow the legacy catalog");
    if(index<legacyCount)return FusionFindBullet(kFusionBullets[index].id);
    return index<FusionBulletCount()?FusionFindBullet(kFusionSource41AppendedBulletIds[index-legacyCount]):nullptr;
}
size_t FusionBulletCount() { return sizeof(kFusionBullets)/sizeof(kFusionBullets[0])+sizeof(kFusionSource41AppendedBulletIds)/sizeof(kFusionSource41AppendedBulletIds[0]); }
}
