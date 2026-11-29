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
}

FusionCatalogTestResult RunFusionCatalogTests()
{
    using namespace LawnFusion;
    result = {};
    std::printf("[ RUN      ] Fusion.SourceCatalogAndDirectionalRecipes\n");
    CHECK(FusionPlantCount() == 326);
    CHECK(FusionZombieCount() == 98);
    CHECK(FusionBulletCount() == 120);
    CHECK(FusionPlantAlmanacCount() == 321);
    CHECK(FusionZombieAlmanacCount() == 94);
    CHECK(FusionZombieAlmanacAt(92)->id==41&&FusionZombieAlmanacAt(93)->id==42);
    CHECK(FusionReferenceZombieAlmanacCount231() == 88);
    std::set<uint16_t> plantAlmanacIds;
    size_t emptyPlantCost = 0;
    for (size_t i = 0; i < FusionPlantAlmanacCount(); ++i)
    {
        const auto* entry = FusionPlantAlmanacAt(i);
        CHECK(entry && FusionFindPlantAlmanac(entry->id) == entry);
        CHECK(i>=FusionReferencePlantAlmanacCount231() || i==0 || FusionPlantAlmanacAt(i-1)->id<entry->id);
        CHECK(entry&&plantAlmanacIds.insert(entry->id).second);
        CHECK(entry && entry->nameUtf8 && *entry->nameUtf8);
        CHECK(entry && entry->infoUtf8 && *entry->infoUtf8 && entry->loreUtf8 && entry->costUtf8);
        CHECK(entry && entry->sourceFieldsSha256 && std::strlen(entry->sourceFieldsSha256) == 64);
        CHECK(entry && FusionFindPlant(entry->id) && FusionFindPlant(entry->id)->hasAlmanac);
        if (entry && !*entry->costUtf8) ++emptyPlantCost;
    }
    CHECK(emptyPlantCost == 178); // Six refreshed source books now include their cost text.
    // Exact sparse membership of the original table plus the source35/36 appends.
    for (int id = 0; id <= 1193; ++id)
    {
        const bool present = id <= 36 || (id >= 241 && id <= 245) ||
            (id >= 248 && id <= 256) || (id >= 900 && id <= 938) ||
            (id >= 1000 && id <= 1192);
        CHECK((FusionFindPlantAlmanac(id) != nullptr) == present);
    }
    const int zombieAlmanacIds[] = {
        0,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,
        30,31,32,33,34,35,36,37,38,39,40,43,45,47,48,49,100,101,102,103,104,105,106,107,
        108,109,110,111,112,113,114,115,116,117,118,200,201,202,203,204,205,206,207,208,
        209,210,212,213,214,215,216,217,218,219,220,221,222,223,224,55,84,85,1,41,42};
    CHECK(sizeof(zombieAlmanacIds) / sizeof(zombieAlmanacIds[0]) == FusionZombieAlmanacCount());
    size_t emptyZombieLore = 0;
    std::set<uint16_t> visibleZombieIds;
    for (size_t i = 0; i < FusionZombieAlmanacCount(); ++i)
    {
        const auto* entry = FusionZombieAlmanacAt(i);
        CHECK(entry && entry->id == zombieAlmanacIds[i]);
        CHECK(entry && visibleZombieIds.insert(entry->id).second);
        CHECK(entry && FusionFindZombieAlmanac(entry->id) == entry);
        CHECK(entry && entry->nameUtf8 && *entry->nameUtf8 && entry->infoUtf8 && *entry->infoUtf8);
        CHECK(entry && entry->loreUtf8 && entry->costUtf8 && !*entry->costUtf8);
        CHECK(entry && entry->sourceFieldsSha256 && std::strlen(entry->sourceFieldsSha256) == 64);
        CHECK(entry && FusionFindZombieStats(entry->id));
        if (entry && !*entry->loreUtf8) ++emptyZombieLore;
    }
    CHECK(emptyZombieLore == 1);
    for(size_t i=0;i<FusionZombieCount();++i)
        if(FusionUsesSource41Zombie(FusionZombieAt(i)->id))CHECK(visibleZombieIds.count(FusionZombieAt(i)->id)==1);
    for (int id : {-1, 65535, 65536})
    {
        CHECK(!FusionFindPlantAlmanac(id));
        CHECK(!FusionFindZombieAlmanac(id));
    }
    CHECK(FusionFindZombieAlmanac(1));
    CHECK(FusionFindZombieAlmanac(41)&&FusionFindZombieAlmanac(42));
    CHECK(!FusionFindZombieAlmanac(211));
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
    CHECK(shulk && std::strcmp(shulk->nameUtf8, "\351\222\242\345\217\266\350\215\211") == 0);
    CHECK(onion && std::strcmp(onion->nameUtf8, "\351\227\252\347\224\265\346\264\213\350\221\261") == 0);
    const auto* sourcePea = FusionFindReferencePlantAlmanac231(0);
    CHECK(sourcePea && std::strcmp(sourcePea->costUtf8,
        "\350\212\261\350\264\271\357\274\232<color=red>100</color>\012\345\206\267\345\215\264\346\227\266\351\227\264\357\274\232<color=red>7.5\347\247\222</color>") == 0);
    const auto* sourceZombie = FusionFindReferenceZombieAlmanac231(0);
    CHECK(sourceZombie && std::strstr(sourceZombie->infoUtf8, "<color=red>270</color>"));
    CHECK(sourcePea && std::strcmp(sourcePea->sourceFieldsSha256, "1097a357eebe5c59277f1096848071e1c862bf77928cc66272f057ac431e43bb") == 0);
    CHECK(shulk && std::strcmp(shulk->sourceFieldsSha256, "7cca83d62e326ce7cf0b01c88e98b8516420b877c67f957ce1ee667e565efeab") == 0);
    CHECK(onion && std::strcmp(onion->sourceFieldsSha256, "c8c3fec880c1d6672080eb31ba20763cf44cde4c729990386ad6cdee58286a21") == 0);
    CHECK(sourcePeaSun && std::strcmp(sourcePeaSun->sourceFieldsSha256, "0197b9214100a309c547bc10289be049e43f81c68d40301c72628661a1f067fd") == 0);
    CHECK(sourceZombie && std::strcmp(sourceZombie->sourceFieldsSha256, "baba5f9d2c1947022174a796e46ebd29771148fc271bd675df7afa7e3fcffa8d") == 0);
    CHECK(FusionFindZombieAlmanac(224) && std::strcmp(FusionFindZombieAlmanac(224)->sourceFieldsSha256,
        "298e08a366bc92966c4a3d81d1db91d2e00194dcff67b71a4fa9ae8d1cb055c4") == 0);
    std::set<uint16_t> plantIds;
    for (size_t i = 0; i < FusionPlantCount(); ++i)
    {
        const auto* plant = FusionPlantAt(i);
        CHECK(plant && FusionFindPlant(plant->id) == plant);
        CHECK(plant && plant->enumName && *plant->enumName);
        CHECK(plant && (FusionFindPlantAlmanac(plant->id) != nullptr) == plant->hasAlmanac);
        CHECK(i>=286 || i==0 || FusionPlantAt(i-1)->id<plant->id);
        CHECK(plant&&plantIds.insert(plant->id).second);
        if (plant->hasStats)
        {
            CHECK(std::isfinite(plant->attackIntervalSeconds));
            CHECK(std::isfinite(plant->productionIntervalSeconds));
            CHECK(std::isfinite(plant->rechargeSeconds));
        }
    }
    for (size_t i = 0; i < FusionZombieCount(); ++i)
    {
        const auto* zombie = FusionZombieAt(i);
        CHECK(zombie && FusionFindZombie(zombie->id) == zombie);
        if(i<94)CHECK(i == 0 || FusionZombieAt(i - 1)->id < zombie->id);
        else CHECK(zombie->id==(i==94?55:i==95?84:i==96?85:1));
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
    CHECK(sourceZombieCount==12);
    for(const auto& row:{FusionZombieStats{38,500,3000,0,0},FusionZombieStats{39,500,6000,0,0},
        FusionZombieStats{41,0,200,0,0},FusionZombieStats{42,0,300,0,0}})
    {
        const auto* source=FusionFindZombieStats(row.id);
        CHECK(source&&source->damage==row.damage&&source->maxHealth==row.maxHealth&&
            source->firstArmorMaxHealth==0&&source->secondArmorMaxHealth==0);
    }
    CHECK(!FusionUsesSource41Zombie(130));
    for (size_t i = 0; i < FusionBulletCount(); ++i)
    {
        const auto* bullet = FusionBulletAt(i);
        CHECK(bullet && FusionFindBullet(bullet->id) == bullet);
        CHECK(i >= 100 || i == 0 || FusionBulletAt(i - 1)->id < bullet->id);
    }
    constexpr uint16_t appendedBullets[]={105,108,109,175,227,177};
    for(size_t i=0;i<std::size(appendedBullets);++i)CHECK(FusionBulletAt(100+i)->id==appendedBullets[i]);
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
    CHECK(FusionFindReferencePlant231(934)==FusionFindPlant(934));
    CHECK(std::strcmp(FusionFindPlantAlmanac(0)->nameUtf8,"Peashooter")==0);
    CHECK(std::strcmp(FusionFindPlantAlmanac(0)->sourceFieldsSha256,"a5ff27409d9f0fa363115f8b27b51f209fe692300758cd79e2c33e5f7de7e4b1")==0);
    CHECK(std::strcmp(FusionFindPlantAlmanac(1000)->nameUtf8,"Solar-shooter")==0);
    CHECK(FusionFindPlantAlmanac(1000)!=FusionFindReferencePlantAlmanac231(1000));
    const int source41Ids[]={0,1,3,6,7,9,14,18,19,24,26,27,32,902,1000,1017,1018,1019,1020,1023,1024,1025,1026,1027,1028,1029,1032,1034,1035,1037,1038,1042,1046,1048,1052,1053,1055,1058,1073,1088,1089,1111,1112,1114,1116,1117,1118,1119,1121,1125,1130,1133,1149,1182,1187,1189,1200,1209,1211,1235,1263,1278,1280,1283,1284,1289,1311,1314,1315,1319,1322,1323,1328,1334,1385,1386,1387,1388,1412,1489,1490};
    size_t source41Count=0;
    for(size_t i=0;i<FusionPlantCount();++i)source41Count+=FusionUsesSource41Plant(FusionPlantAt(i)->id)?1:0;
    CHECK(source41Count==110);
    for(int id:source41Ids)CHECK(FusionUsesSource41Plant(id));
    for(int id:{1065,1158,1159,1160,1172})CHECK(FusionUsesSource41Plant(id));
    for(int id:{-1,22,934,1047,1062,1396,1397,65535,65536})CHECK(!FusionUsesSource41Plant(id));
    CHECK(std::strcmp(FusionFindPlant(934)->enumName,"SolarCabbage")==0);
    for(int id:{1352,1444,1454})CHECK(!FusionUsesSource41Plant(id));
    const uint16_t massAppended[]={1200,1235,1278,1283,1289,1311,1323,1334};
    for(size_t i=0;i<std::size(massAppended);++i){CHECK(FusionPlantAt(303+i)->id==massAppended[i]);CHECK(FusionPlantAlmanacAt(298+i)->id==massAppended[i]);}
    CHECK(FusionFindPlant(1017)->damage==40);
    CHECK(FusionFindPlant(1018)->attackIntervalSeconds==2.25f);
    CHECK(FusionFindPlant(1025)->damage==30);
    CHECK(FusionFindPlant(1026)->attackIntervalSeconds==1.5f);
    CHECK(FusionFindPlant(1058)->damage==40);
    CHECK(FusionFindBullet(105)&&std::strcmp(FusionFindBullet(105)->enumName,"Bullet_fireCherry")==0);
    CHECK(FusionFindBullet(108)&&std::strcmp(FusionFindBullet(108)->enumName,"Bullet_redIronPea")==0);
    CHECK(FusionFindBullet(109)&&std::strcmp(FusionFindBullet(109)->enumName,"Bullet_normalSun")==0);
    CHECK(!FusionFindBullet(104)&&!FusionFindBullet(106)&&!FusionFindBullet(110));
    CHECK(FusionUsesSource41Plant(8)&&FusionUsesSource41Plant(1021));
    CHECK(FusionUsesSource41Plant(36));
    CHECK(FusionPlantAt(312)->id==36&&FusionPlantAlmanacAt(307)->id==36);
    const uint16_t source102Ids[]={1425,35,1223,1224,1225,1226,1265,1480,1481,1482,1483};
    for(size_t i=0;i<std::size(source102Ids);++i)
    {
        CHECK(FusionUsesSource41Plant(source102Ids[i]));
        CHECK(FusionPlantAt(313+i)->id==source102Ids[i]&&FusionPlantAlmanacAt(308+i)->id==source102Ids[i]);
    }
    CHECK(FindFusionRecipe(0,9)&&FindFusionRecipe(0,9)->result==1425);
    CHECK(FindFusionRecipe(9,0)&&FindFusionRecipe(9,0)->result==1425);
    CHECK(FusionBulletAt(119)->id==127);
    for(uint16_t id:{8,28,36,1021,1376})
    {
        CHECK(SourceFixed41BloodEligible(id,FusionUsesSource41Plant(id)));
        CHECK(!SourceFixed41BloodEligible(id,false));
    }
    CHECK(SourceFixed41CertificateFor(33)==SourceFixed41Certificate::Held);
    CHECK(!SourceFixed41BloodEligible(65535,true));
    CHECK(FindFusionRecipe(6,3)&&FindFusionRecipe(6,3)->result==1021);
    CHECK(!FindFusionRecipe(3,6)||FindFusionRecipe(3,6)->result!=1021);

    CHECK(FusionUsesSource41Plant(28)&&FusionUsesSource41Plant(1376));
    CHECK(FusionPlantAt(311)->id==1376&&FusionPlantAlmanacAt(306)->id==1376);
    CHECK(FusionBulletAt(105)->id==177&&FusionBulletAt(117)->id==201&&FusionBulletAt(118)->id==202);
    CHECK(FusionFindBullet(55)&&FusionFindBullet(201)&&FusionFindBullet(202));
    CHECK(FusionFindPlant(1376)->maxHealth==300&&FusionFindPlant(1376)->damage==20&&FusionFindPlant(1376)->sunCost==175);
    CHECK(FindFusionRecipe(10,28)&&FindFusionRecipe(10,28)->result==1376);
    CHECK(FindFusionRecipe(28,10)&&FindFusionRecipe(28,10)->result==1376);
    CHECK(FusionFindPlant(1192) && FusionFindPlant(1192)->id == 1192);
    for (int unknownStats : {257, 258, 800})
        CHECK(FusionFindPlant(unknownStats) && !FusionFindPlant(unknownStats)->hasStats);

    CHECK(GetFusionRecipeCount() == 478);
    const auto* recipes = GetFusionRecipes();
    for (size_t i = 0; i < GetFusionRecipeCount(); ++i)
    {
        const auto& recipe = recipes[i];
        CHECK(FusionFindPlant(recipe.existing) && FusionFindPlant(recipe.used) && FusionFindPlant(recipe.result));
        CHECK(FindFusionRecipe(recipe.existing, recipe.used) == &recipe);
        if (i)
            CHECK(recipes[i - 1].existing < recipe.existing ||
                (recipes[i - 1].existing == recipe.existing && recipes[i - 1].used < recipe.used));
    }
    CHECK(FusionReferencePlantAlmanacCount231()==281);
    const int appended[]={1319,1322,1412};
    for(size_t i=0;i<3;++i)
    {
        CHECK(FusionPlantAt(286+i)->id==appended[i]);
        CHECK(FusionPlantAlmanacAt(281+i)->id==appended[i]);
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
    CHECK(FusionPlantAt(324)->id==1320&&FusionPlantAt(325)->id==1321);
    CHECK(FusionPlantAlmanacAt(319)->id==1320&&FusionPlantAlmanacAt(320)->id==1321);
    for(uint16_t kind:{uint16_t(1001),uint16_t(1008),uint16_t(1030),uint16_t(1090),uint16_t(1106),uint16_t(1108),uint16_t(1320),uint16_t(1321)})
        CHECK(FusionUsesSource41Plant(kind));
    CHECK(!FusionUsesSource41Plant(1431));
    CHECK(FusionFindPlant(1319)->damage==30&&FusionFindPlant(1319)->sunCost==225);
    CHECK(FusionFindPlant(1322)->damage==30&&FusionFindPlant(1322)->sunCost==525);
    CHECK(FusionFindPlant(1412)->damage==20&&FusionFindPlant(1412)->sunCost==225);
    CHECK(FusionPlantAt(289)->id==1263&&FusionPlantAt(290)->id==1284);
    CHECK(FusionPlantAlmanacAt(284)->id==1263&&FusionPlantAlmanacAt(285)->id==1284);
    for(const auto& r:{FusionRecipe{3,28,1263},FusionRecipe{28,3,1263},FusionRecipe{3,31,1284},FusionRecipe{31,3,1284}})
        CHECK(FindFusionRecipe(r.existing,r.used)&&FindFusionRecipe(r.existing,r.used)->result==r.result);
    CHECK(FusionUsesSource41Plant(1278)&&FusionUsesSource41Plant(1323));
    CHECK(FusionFindBullet(175)&&FusionFindBullet(227));
    CHECK(!FusionFindBullet(153)&&FusionFindPlant(1320)&&FusionFindPlant(1321));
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
