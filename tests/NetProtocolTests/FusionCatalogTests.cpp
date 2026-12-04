#include "FusionCatalogTests.h"
#include "../../Lawn/Fusion/FusionCatalog.h"
#include "../../Lawn/Fusion/FusionRecipe.h"
#include "../../Lawn/Fusion/FusionBaseFixed41.generated.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <set>
#include <initializer_list>

namespace
{
FusionCatalogTestResult result;
void Check(bool condition, int line)
{
    ++result.mChecks;
    if (!condition) { ++result.mFailures; std::printf("    Fusion catalog check failed line=%d\n", line); }
}
#define CHECK(condition) Check(!!(condition), __LINE__)
// Source4.1 actual prefab/book IDs (root-source41-check), independently pinned
// in SOURCE_PROOF.json. Source stats-only246/247 and legacy utilities are not books.
bool SourcePlantId(int id)
{
    return (id >= 0 && id <= 44) || (id >= 210 && id <= 245) ||
        (id >= 248 && id <= 256) || (id >= 300 && id <= 313) ||
        (id >= 350 && id <= 368) || (id >= 900 && id <= 1503) || id == 3000 ||
        (id >= 3500 && id <= 3502) || (id >= 4000 && id <= 4001) ||
        (id >= 5000 && id <= 5008);
}
bool SourceZombieId(int id)
{
    return (id >= 0 && id <= 135) || (id >= 200 && id <= 262) || (id >= 300 && id <= 339);
}
const std::set<uint16_t> expectedBulletIds = {
    0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,20,21,22,
    23,24,25,26,27,28,29,30,32,33,34,35,36,37,38,39,40,41,42,43,44,45,
    46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,
    68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,89,90,
    91,92,93,94,95,96,97,98,99,100,101,102,104,105,106,107,108,109,110,111,112,116,
    117,118,119,120,121,122,123,126,127,129,130,131,132,133,135,137,140,141,143,144,145,146,
    147,152,153,154,155,156,158,159,160,161,162,163,164,166,168,169,170,171,172,173,175,176,
    177,178,179,180,181,182,184,186,187,188,189,190,193,194,195,196,197,198,199,200,201,202,
    203,204,205,206,207,208,209,210,212,213,214,215,216,220,222,224,225,226,227,228,229,232,
    234,235,236,237,238,239,240,242,243,246,247,249,250,251,252,253,254,255,256,257,258,259,
    260,261,262,263,264,265,266,267,268,
};

}

FusionCatalogTestResult RunFusionCatalogTests()
{
    using namespace LawnFusion;
    result = {};
    std::printf("[ RUN      ] Fusion.SourceCatalogAndDirectionalRecipes\n");
    CHECK(FusionPlantCount() == 747);
    CHECK(FusionZombieCount() == 239);
    CHECK(FusionBulletCount() == 229);
    CHECK(FusionPlantAlmanacCount() == 742);
    CHECK(FusionZombieAlmanacCount() == 238);
    CHECK(FusionReferenceZombieAlmanacCount231() == 88);
    std::set<uint16_t> plantAlmanacIds;
    size_t emptyPlantCost = 0;
    for (size_t i = 0; i < FusionPlantAlmanacCount(); ++i)
    {
        const auto* entry = FusionPlantAlmanacAt(i);
        CHECK(entry && FusionFindPlantAlmanac(entry->id) == entry);
        CHECK(i==0 || i==FusionReferencePlantAlmanacCount231() || FusionPlantAlmanacAt(i-1)->id<entry->id);
        CHECK(entry&&plantAlmanacIds.insert(entry->id).second);
        CHECK(entry && entry->nameUtf8 && *entry->nameUtf8);
        CHECK(entry && entry->infoUtf8 && *entry->infoUtf8 && entry->loreUtf8 && entry->costUtf8);
        CHECK(entry && entry->sourceFieldsSha256 && std::strlen(entry->sourceFieldsSha256) == 64);
        CHECK(entry && FusionFindPlant(entry->id) && FusionFindPlant(entry->id)->hasAlmanac);
        if (entry && !*entry->costUtf8) ++emptyPlantCost;
    }
    CHECK(emptyPlantCost == 60); // Actual4.1 optional field coverage.
    for(int id=0;id<=5009;++id)
    {
        const bool source=SourcePlantId(id);
        const bool legacyOnly=id==246||id==247||id==257||id==258||id==800;
        CHECK(FusionUsesSource41Plant(id)==source);
        CHECK((FusionFindPlantAlmanac(id)!=nullptr)==source);
        CHECK((FusionFindPlant(id)!=nullptr)==(source||legacyOnly));
    }
    // These already-admitted rows exposed the manual-append enumeration gap.
    for(int id:{233,943,945,948,956,958,986,998,1234,1279,1417,1487,5004})
        CHECK(plantAlmanacIds.count(static_cast<uint16_t>(id))==1);
    size_t emptyZombieLore = 0;
    std::set<uint16_t> visibleZombieIds;
    for (size_t i = 0; i < FusionZombieAlmanacCount(); ++i)
    {
        const auto* entry = FusionZombieAlmanacAt(i);
        CHECK(entry && visibleZombieIds.insert(entry->id).second);
        CHECK(entry && FusionFindZombieAlmanac(entry->id) == entry);
        CHECK(entry && entry->nameUtf8 && *entry->nameUtf8 && entry->infoUtf8 && *entry->infoUtf8);
        CHECK(entry && entry->loreUtf8 && entry->costUtf8 && !*entry->costUtf8);
        CHECK(entry && entry->sourceFieldsSha256 && std::strlen(entry->sourceFieldsSha256) == 64);
        CHECK(entry && FusionFindZombieStats(entry->id));
        if (entry && !*entry->loreUtf8) ++emptyZombieLore;
    }
    CHECK(emptyZombieLore == 0);
    for(size_t i=0;i<FusionZombieCount();++i)
        if(FusionUsesSource41Zombie(FusionZombieAt(i)->id))
            CHECK(visibleZombieIds.count(FusionZombieAt(i)->id)==(FusionZombieAt(i)->id==247?0U:1U));
    for (int id : {-1, 65535, 65536})
    {
        CHECK(!FusionFindPlantAlmanac(id));
        CHECK(!FusionFindZombieAlmanac(id));
    }
    CHECK(FusionFindZombieAlmanac(1));
    CHECK(FusionFindZombieAlmanac(41)&&FusionFindZombieAlmanac(42));
    CHECK(FusionFindZombieAlmanac(211));
    CHECK(!FusionFindZombieAlmanac(247)); // Voodoo Doll has stats/prefab, no source book.
    CHECK(!FusionPlantAlmanacAt(FusionPlantAlmanacCount()));
    CHECK(!FusionZombieAlmanacAt(FusionZombieAlmanacCount()));
    CHECK(!FusionPlantAlmanacAt(static_cast<size_t>(-1)));
    CHECK(!FusionZombieAlmanacAt(static_cast<size_t>(-1)));
    const auto* sourcePeaSun = FusionFindReferencePlantAlmanac231(1000);
    CHECK(sourcePeaSun && std::strcmp(sourcePeaSun->nameUtf8, "\350\261\214\350\261\206\345\220\221\346\227\245\350\221\265") == 0);
    CHECK(sourcePeaSun && std::strstr(sourcePeaSun->infoUtf8, "<color=red>100/5"));
    CHECK(sourcePeaSun && std::strstr(sourcePeaSun->infoUtf8, "\n<color=#3D1400>"));
    CHECK(sourcePeaSun && std::strncmp(sourcePeaSun->loreUtf8, "<color=#3D1400>", 15) == 0);
    CHECK(sourcePeaSun && !*sourcePeaSun->costUtf8);
    const auto* shulk = FusionFindPlantAlmanac(33);
    const auto* onion = FusionFindPlantAlmanac(34);
    CHECK(shulk && std::strcmp(shulk->nameUtf8, "Saw-me-not") == 0);
    CHECK(onion && std::strcmp(onion->nameUtf8, "Amp-nion") == 0);
    const auto* sourcePea = FusionFindReferencePlantAlmanac231(0);
    CHECK(sourcePea && std::strcmp(sourcePea->costUtf8,
        "\350\212\261\350\264\271\357\274\232<color=red>100</color>\012\345\206\267\345\215\264\346\227\266\351\227\264\357\274\232<color=red>7.5\347\247\222</color>") == 0);
    const auto* sourceZombie = FusionFindReferenceZombieAlmanac231(0);
    CHECK(sourceZombie && std::strstr(sourceZombie->infoUtf8, "<color=red>270</color>"));
    CHECK(sourcePea && std::strcmp(sourcePea->sourceFieldsSha256, "1097a357eebe5c59277f1096848071e1c862bf77928cc66272f057ac431e43bb") == 0);
    CHECK(shulk && std::strcmp(shulk->sourceFieldsSha256, "b946a4a4934d7e9c19982e132f364c9f05a3c46d0d0f2435b1c7c348ff49f76b") == 0);
    CHECK(onion && std::strcmp(onion->sourceFieldsSha256, "2c075c30cf9c1cbb045fdb0209c8cd596a5d59ebc5f1e03f22b115a63b1c643c") == 0);
    CHECK(sourcePeaSun && std::strcmp(sourcePeaSun->sourceFieldsSha256, "0197b9214100a309c547bc10289be049e43f81c68d40301c72628661a1f067fd") == 0);
    CHECK(sourceZombie && std::strcmp(sourceZombie->sourceFieldsSha256, "baba5f9d2c1947022174a796e46ebd29771148fc271bd675df7afa7e3fcffa8d") == 0);
    CHECK(FusionFindZombieAlmanac(224) && std::strcmp(FusionFindZombieAlmanac(224)->sourceFieldsSha256,
        "2e929aca5de2300cd1ff38f227c35aab736f324fe388286d5ec12d0c478a10bc") == 0);
    std::set<uint16_t> plantIds;
    for (size_t i = 0; i < FusionPlantCount(); ++i)
    {
        const auto* plant = FusionPlantAt(i);
        CHECK(plant && FusionFindPlant(plant->id) == plant);
        CHECK(plant && plant->enumName && *plant->enumName);
        CHECK(plant && (FusionFindPlantAlmanac(plant->id) != nullptr) == plant->hasAlmanac);
        CHECK(i==0 || i==286 || FusionPlantAt(i-1)->id<plant->id);
        CHECK((FusionFindReferencePlant231(plant->id)!=nullptr)==(i<286));
        CHECK(plant&&plantIds.insert(plant->id).second);
        if (plant->hasStats)
        {
            CHECK(std::isfinite(plant->attackIntervalSeconds));
            CHECK(std::isfinite(plant->productionIntervalSeconds));
            CHECK(std::isfinite(plant->rechargeSeconds));
        }
    }
    std::set<uint16_t> zombieIds;
    for (size_t i = 0; i < FusionZombieCount(); ++i)
    {
        const auto* zombie = FusionZombieAt(i);
        CHECK(zombie && FusionFindZombie(zombie->id) == zombie);
        if(i<94)CHECK(i == 0 || FusionZombieAt(i - 1)->id < zombie->id);
        else CHECK(i==94 || FusionZombieAt(i-1)->id<zombie->id);
        CHECK(zombie&&zombieIds.insert(zombie->id).second);
    }
    for(int id:{55,84,85,1})
    {
        CHECK(FusionUsesSource41Zombie(id));
        const auto* stats=FusionFindZombieStats(id);
        CHECK(stats&&stats->damage==50&&stats->maxHealth==270&&stats->secondArmorMaxHealth==0&&
            stats->firstArmorMaxHealth==(id==55?370:id==85?1100:0));
        CHECK(!FusionFindReferenceZombieAlmanac231(id));
    }
    for(int id:{0,1,2,4,9,38,39,41,42,55,84,85})CHECK(FusionUsesSource41Zombie(id));
    size_t sourceZombieCount=0;
    for(size_t i=0;i<FusionZombieCount();++i)sourceZombieCount+=FusionUsesSource41Zombie(FusionZombieAt(i)->id)?1:0;
    CHECK(sourceZombieCount==239);
    for(const auto& row:{FusionZombieStats{38,500,3000,0,0},FusionZombieStats{39,500,6000,0,0},
        FusionZombieStats{41,0,200,0,0},FusionZombieStats{42,0,300,0,0}})
    {
        const auto* source=FusionFindZombieStats(row.id);
        CHECK(source&&source->damage==row.damage&&source->maxHealth==row.maxHealth&&
            source->firstArmorMaxHealth==0&&source->secondArmorMaxHealth==0);
    }
    CHECK(FusionUsesSource41Zombie(130));
    for(int id=0;id<=340;++id)
    {
        CHECK(FusionUsesSource41Zombie(id)==SourceZombieId(id));
        CHECK((FusionFindZombieAlmanac(id)!=nullptr)==(SourceZombieId(id)&&id!=247));
    }
    std::set<uint16_t> bulletIds;
    for (size_t i = 0; i < FusionBulletCount(); ++i)
    {
        const auto* bullet = FusionBulletAt(i);
        CHECK(bullet && FusionFindBullet(bullet->id) == bullet);
        CHECK(i==0 || i==100 || FusionBulletAt(i-1)->id<bullet->id);
        CHECK(bullet&&bulletIds.insert(bullet->id).second);
    }
    CHECK(bulletIds==expectedBulletIds);
    for(int id=0;id<=269;++id)CHECK((FusionFindBullet(id)!=nullptr)==(expectedBulletIds.count(id)!=0));
    CHECK(!FusionPlantAt(FusionPlantCount()));
    CHECK(!FusionZombieAt(FusionZombieCount()));
    CHECK(!FusionBulletAt(FusionBulletCount()));
    CHECK(!FusionFindPlant(-1));
    CHECK(!FusionFindPlant(65535));
    CHECK(!FusionFindPlant(65536));
    const auto* pea = FusionFindPlant(0);
    CHECK(pea && pea->hasStats && pea->sunCost == 100 && pea->maxHealth == 300 && pea->damage == 20);
    CHECK(pea && pea->attackIntervalSeconds == 1.5f && pea->rechargeSeconds == 7.5f);
    const auto* peaSun = FusionFindPlant(1000);
    CHECK(peaSun && peaSun->id == 1000 && peaSun->hasStats && peaSun->sunCost == 150 && peaSun->damage == 30);
    CHECK(peaSun && peaSun->attackIntervalSeconds == 1.5f && peaSun->productionIntervalSeconds == 25.0f);
    CHECK(FusionFindReferencePlant231(1000)->damage==100&&FusionFindReferencePlant231(1000)->attackIntervalSeconds==5.0f);
    CHECK(FusionFindReferencePlant231(934)!=FusionFindPlant(934));
    CHECK(std::strcmp(FusionFindReferencePlant231(934)->enumName,"SolarCabbage")==0);
    CHECK(std::strcmp(FusionFindPlantAlmanac(0)->nameUtf8,"Peashooter")==0);
    CHECK(std::strcmp(FusionFindPlantAlmanac(0)->sourceFieldsSha256,"a5ff27409d9f0fa363115f8b27b51f209fe692300758cd79e2c33e5f7de7e4b1")==0);
    CHECK(std::strcmp(FusionFindPlantAlmanac(1000)->nameUtf8,"Solar-shooter")==0);
    CHECK(FusionFindPlantAlmanac(1000)!=FusionFindReferencePlantAlmanac231(1000));
    const int source41Ids[]={0,1,3,6,7,9,14,18,19,24,26,27,32,902,1000,1017,1018,1019,1020,1023,1024,1025,1026,1027,1028,1029,1032,1034,1035,1037,1038,1042,1046,1048,1052,1053,1055,1058,1073,1088,1089,1111,1112,1114,1116,1117,1118,1119,1121,1125,1130,1133,1149,1182,1187,1189,1200,1209,1211,1235,1263,1278,1280,1283,1284,1289,1311,1314,1315,1319,1322,1323,1328,1334,1385,1386,1387,1388,1412,1489,1490};
    size_t source41Count=0;
    for(size_t i=0;i<FusionPlantCount();++i)source41Count+=FusionUsesSource41Plant(FusionPlantAt(i)->id)?1:0;
    CHECK(source41Count==742);
    for(int id:source41Ids)CHECK(FusionUsesSource41Plant(id));
    for(int id:{1065,1158,1159,1160,1172})CHECK(FusionUsesSource41Plant(id));
    for(int id:{-1,246,247,65535,65536})CHECK(!FusionUsesSource41Plant(id));
    CHECK(std::strcmp(FusionFindPlant(934)->enumName,"UltimateCabbage")==0);
    for(int id:{1352,1444,1454})CHECK(FusionUsesSource41Plant(id));
    CHECK(FusionFindPlant(1017)->damage==40);
    CHECK(FusionFindPlant(1018)->attackIntervalSeconds==2.25f);
    CHECK(FusionFindPlant(1025)->damage==30);
    CHECK(FusionFindPlant(1026)->attackIntervalSeconds==1.5f);
    CHECK(FusionFindPlant(1058)->damage==40);
    CHECK(FusionFindBullet(105)&&std::strcmp(FusionFindBullet(105)->enumName,"Bullet_fireCherry")==0);
    CHECK(FusionFindBullet(108)&&std::strcmp(FusionFindBullet(108)->enumName,"Bullet_redIronPea")==0);
    CHECK(FusionFindBullet(109)&&std::strcmp(FusionFindBullet(109)->enumName,"Bullet_normalSun")==0);
    CHECK(FusionFindBullet(104)&&FusionFindBullet(106)&&FusionFindBullet(110));
    CHECK(FusionUsesSource41Plant(8)&&FusionUsesSource41Plant(1021));
    CHECK(FusionUsesSource41Plant(36));
    const uint16_t source102Ids[]={1425,35,1223,1224,1225,1226,1265,1480,1481,1482,1483};
    for(size_t i=0;i<std::size(source102Ids);++i)
    {
        CHECK(FusionUsesSource41Plant(source102Ids[i]));
    }
    CHECK(FindFusionRecipe(0,9)&&FindFusionRecipe(0,9)->result==1425);
    CHECK(FindFusionRecipe(9,0)&&FindFusionRecipe(9,0)->result==1425);
    for(uint16_t id:{8,28,36,1021,1376})
    {
        CHECK(SourceFixed41BloodEligible(id,FusionUsesSource41Plant(id)));
        CHECK(!SourceFixed41BloodEligible(id,false));
    }
    CHECK(SourceFixed41CertificateFor(33)==SourceFixed41Certificate::Shulkflower);
    CHECK(!SourceFixed41BloodEligible(65535,true));
    CHECK(FindFusionRecipe(6,3)&&FindFusionRecipe(6,3)->result==1021);
    CHECK(!FindFusionRecipe(3,6)||FindFusionRecipe(3,6)->result!=1021);

    CHECK(FusionUsesSource41Plant(28)&&FusionUsesSource41Plant(1376));
    CHECK(FusionFindBullet(55)&&FusionFindBullet(201)&&FusionFindBullet(202));
    CHECK(FusionFindPlant(1376)->maxHealth==300&&FusionFindPlant(1376)->damage==20&&FusionFindPlant(1376)->sunCost==175);
    CHECK(FindFusionRecipe(10,28)&&FindFusionRecipe(10,28)->result==1376);
    CHECK(FindFusionRecipe(28,10)&&FindFusionRecipe(28,10)->result==1376);
    CHECK(FusionFindPlant(1192) && FusionFindPlant(1192)->id == 1192);
    for (int unknownStats : {257, 258, 800})
        CHECK(FusionFindPlant(unknownStats) && !FusionFindPlant(unknownStats)->hasStats);

    CHECK(GetFusionRecipeCount() == 1076);
    uint64_t sourceRecipeDigest=14695981039346656037ULL;
    const auto* recipes = GetFusionRecipes();
    for (size_t i = 0; i < GetFusionRecipeCount(); ++i)
    {
        const auto& recipe = recipes[i];
        CHECK(FusionFindPlant(recipe.existing) && FusionFindPlant(recipe.used) && FusionFindPlant(recipe.result));
        CHECK(FindFusionRecipe(recipe.existing, recipe.used) == &recipe);
        // The native Puff-spread path consumes these two pairs before lookup.
        const uint16_t sourceResult=recipe.existing==6&&recipe.used==7?1396:
            recipe.existing==6&&recipe.used==9?1397:recipe.result;
        for(uint16_t word:{recipe.existing,recipe.used,sourceResult})
            for(unsigned shift:{0U,8U})sourceRecipeDigest=(sourceRecipeDigest^((word>>shift)&255U))*1099511628211ULL;
        if (i)
            CHECK(recipes[i - 1].existing < recipe.existing ||
                (recipes[i - 1].existing == recipe.existing && recipes[i - 1].used < recipe.used));
    }
    CHECK(sourceRecipeDigest==0xf5d7322cba9e990bULL);
    CHECK(FindFusionRecipe(6,7)&&FindFusionRecipe(6,7)->result==(FusionUsesSource41Plant(1396)?1396:6));
    CHECK(FindFusionRecipe(6,9)&&FindFusionRecipe(6,9)->result==(FusionUsesSource41Plant(1397)?1397:6));
    CHECK(FindFusionRecipe(5006,31)&&FindFusionRecipe(5006,31)->result==5007);
    CHECK(FusionReferencePlantAlmanacCount231()==281);
    const int appended[]={1319,1322,1412};
    for(size_t i=0;i<3;++i)
    {
        CHECK(!FusionFindReferencePlant231(appended[i]));
        CHECK(!FusionFindReferencePlantAlmanac231(appended[i]));
    }
    for(const auto& r:{FusionRecipe{0,16,1319},FusionRecipe{16,0,1319},FusionRecipe{1032,16,1322},
        FusionRecipe{16,1032,1322},FusionRecipe{0,23,1412},FusionRecipe{23,0,1412}})
        CHECK(FindFusionRecipe(r.existing,r.used)&&FindFusionRecipe(r.existing,r.used)->result==r.result);
    // Both directional parents are admitted now; these source1322 recipes
    // were intentionally deferred when1320/1321 were outside the catalog.
    for(const auto& r:{FusionRecipe{0,1321,1322},FusionRecipe{1030,1320,1322},
        FusionRecipe{1090,1319,1322},FusionRecipe{1319,1090,1322},FusionRecipe{1320,1030,1322}})
        CHECK(FindFusionRecipe(r.existing,r.used)&&FindFusionRecipe(r.existing,r.used)->result==r.result);
    for(uint16_t kind:{uint16_t(1001),uint16_t(1008),uint16_t(1030),uint16_t(1090),uint16_t(1106),uint16_t(1108),uint16_t(1320),uint16_t(1321)})
        CHECK(FusionUsesSource41Plant(kind));
    CHECK(FusionUsesSource41Plant(1431));
    CHECK(FusionFindPlant(1319)->damage==30&&FusionFindPlant(1319)->sunCost==225);
    CHECK(FusionFindPlant(1322)->damage==30&&FusionFindPlant(1322)->sunCost==525);
    CHECK(FusionFindPlant(1412)->damage==20&&FusionFindPlant(1412)->sunCost==225);
    for(const auto& r:{FusionRecipe{3,28,1263},FusionRecipe{28,3,1263},FusionRecipe{3,31,1284},FusionRecipe{31,3,1284}})
        CHECK(FindFusionRecipe(r.existing,r.used)&&FindFusionRecipe(r.existing,r.used)->result==r.result);
    CHECK(FusionUsesSource41Plant(1278)&&FusionUsesSource41Plant(1323));
    CHECK(FusionFindBullet(175)&&FusionFindBullet(227));
    CHECK(FusionFindBullet(153)&&FusionFindPlant(1320)&&FusionFindPlant(1321));
    const auto* basic = FindFusionRecipe(0, 1);
    CHECK(basic && basic->result == 1000);
    const auto* asymmetric = FindFusionRecipe(6, 0);
    CHECK(asymmetric && asymmetric->result == 1018);
    CHECK(!FindFusionRecipe(0, 6));
    CHECK(!FindFusionRecipe(kFusionNoPlant, 0));
    CHECK(!FindFusionRecipe(0, kFusionNoPlant));
    std::printf(result.mFailures ? "[  FAILED  ] Fusion.Catalog\n" : "[       OK ] Fusion.Catalog\n");
    return result;
}
