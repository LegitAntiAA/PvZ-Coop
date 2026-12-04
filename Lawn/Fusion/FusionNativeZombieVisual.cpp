#include "FusionAssetIO.h"
#include "FusionNativeHeavyZombie313BBridge.h"
#include "FusionNativePoison.h"
#include "FusionQuickJackson367Rules.h"
#include "FusionRandomZombie360Rules.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionNativeWater268.h"
#include "FusionSourceNpc41Visual.h"
#include "FusionNativeFlag41.h"
#include "FusionCampaign342Rules.h"
#include "FusionSourceZombieClosure280.h"
#include "FusionPerf377.h"
#include "FusionAnimation.h"
#include "../../SexyAppFramework/MemoryImage.h"
#include "FusionNative.h"
#include "FusionNativeZombies.h"
#include "NativeSpecialZombie269.h"
#include "FusionNativeEmbeddedEffects269.h"
#include "FusionNativeDayZombie273.h"
#include "FusionNativeNightZombie281.h"
#include "FusionNativeJackbox300.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNativeWaterZombie313.h"
#include "FusionNativeWaterShoot343.h"
#include "FusionNativeSourceGraph313.h"
#include "FusionNativeHorse41.h"
#include "FusionNativeHeavyZombie313B.h"
#include "FusionNativeExtendedZombie313.h"
#include "FusionExtendedZombie347Rules.h"
#include "FusionNextZombie343Rules.h"
#include "FusionGroundShooter343Rules.h"
#include "FusionSnowZombie363Rules.h"
#include "FusionNativeProjection313.h"
#include "FusionNativeBoss361Bridge.h"

#include "../Board.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/Reanimator.h"
#include "../../SexyAppFramework/Graphics.h"
#include "../../third_party/nlohmann/json.hpp"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>
#include <Windows.h>
#include <wincrypt.h>
#include <bit>
#include <cstdlib>
#include <limits>

namespace LawnFusion
{
bool FusionUsesSource41Zombie(int id); // Source4.1 complete-family admission.
namespace
{
using Json = nlohmann::json;
constexpr float kPixelsPerSourceUnit = 60.0f;

class ColdStages377
{
public:
    ColdStages377(uint16_t kind,const char* scope):kind(kind),scope(scope),enabled(Perf377::Enabled())
    {if(enabled)started=last=std::chrono::steady_clock::now();}
    ~ColdStages377(){Mark("tail");}
    void Mark(const char* stage)
    {
        if(!enabled)return;
        const auto now=std::chrono::steady_clock::now();
        LawnNet::NetTrace("FUSION_PERF377_COLD kind=%u scope=%s stage=%s ms=%.3f totalMs=%.3f",kind,scope,stage,
            std::chrono::duration<double,std::milli>(now-last).count(),std::chrono::duration<double,std::milli>(now-started).count());
        last=now;
    }
private:
    uint16_t kind;const char* scope;bool enabled;
    std::chrono::steady_clock::time_point started{},last{};
};


const char* CohortPrefab316(uint16_t kind)
{
    switch(kind)
    {
    case 96:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/LostSnowMonster.prefab":nullptr;
    case 239:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/WaterJackboxJumpZombie.prefab":nullptr;
    case 75:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/HypnoJalapenoPickaxeZombie.prefab":nullptr;
    case 92:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/LostMachine.prefab":nullptr;
    case 93:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/LostMachineII.prefab":nullptr;
    case 94:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/LostMachineIII.prefab":nullptr;
    case 99:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/LostMachineIV.prefab":nullptr;
    case 76:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/DrownGargantuar.prefab":nullptr;
    case 233:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/ArmedGargantuar.prefab":nullptr;
    case 240:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/UltiWaterGargantuar.prefab":nullptr;
    case 241:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/UltimateGoldGargantuar.prefab":nullptr;
    case 226:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/LegionZombie.prefab":nullptr;
    case 243:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/UltimateLegionZombie.prefab":nullptr;
    case 246:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/LegionSniperZombie.prefab":nullptr;
    case 247:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/VoodooDollZombie.prefab":nullptr;
    case 255:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/BlackTrainZombie.prefab":nullptr;
    case 229:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/UltimateHorse.prefab":nullptr;
    case 230:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/UltimateHorse2.prefab":nullptr;
    case 231:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/HorseBoss.prefab":nullptr;
    case 228:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/UltimateSnowZombie.prefab":nullptr;
    case 244:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/UltimateSwordZombie.prefab":nullptr;
    case 73:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/EndoFlameZombie.prefab":nullptr;
    case 135:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/UltimateChomperZombie.prefab":nullptr;
    case 234:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/UltimateImpKing.prefab":nullptr;
    case 235:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/ImpKing.prefab":nullptr;
    case 260:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/FootballBoss.prefab":nullptr;
    case 261:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/JacksonDriverBoss.prefab":nullptr;
    case 105:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/RandomZombie.prefab":nullptr;
    case 110:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/RandomPlusZombie.prefab":nullptr;
    case 215:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/DiamondRandomZombie.prefab":nullptr;
    case 339:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/UltimateFootballDrownBoss.prefab":nullptr;
    case 53:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/LevatationZombie.prefab":nullptr;
    case 238:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/SnowMonsterRider.prefab":nullptr;
    case 249:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/UltimateDolphin.prefab":nullptr;
    case 71:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/BoatImp.prefab":nullptr;
    case 237:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/CherrySubmarine.prefab":nullptr;
    case 245:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/MachineLevatation.prefab":nullptr;
    case 236:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/SuperLevatation.prefab":nullptr;
    case 330:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/EternalZombie_a.prefab":nullptr;
    case 331:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/EternalZombie_b.prefab":nullptr;
    case 332:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/EternalZombie_c.prefab":nullptr;
    case 132:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/BedRockSnowZombie.prefab":nullptr;
    case 250:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/PortalBalloonZombie.prefab":nullptr;
    case 69:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/HorseZombie.prefab":nullptr;
    case 232:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/SummonedHorse.prefab":nullptr;
    case 70:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/SuperHorse.prefab":nullptr;
    case 251:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/BlackHorse.prefab":nullptr;
    case 252:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/SuperBlackHorse.prefab":nullptr;
    case 52:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/ProtalZombie.prefab":nullptr;
    case 54:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/TrainingDummy.prefab":nullptr;
    case 50:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/SnowShieldZombie.prefab":nullptr;
    case 61:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/FootballDolphin.prefab":nullptr;
    case 134:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/TallNutFootballDolphin.prefab":nullptr;
    case 67:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/MiniSandMonster.prefab":nullptr;
    case 68:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/ChickenImp.prefab":nullptr;
    case 133:return FusionUsesSource41Zombie(133)?"Resources/zombies/_prefab/SqualourZombie.prefab":nullptr;
    case 115:return "Resources/zombies/_prefab/SquashZombie.prefab";
    case 116:return "Resources/zombies/_prefab/JalaSquashZombie.prefab";
    case 117:return "Resources/zombies/_prefab/JalapenoZombie.prefab";
    case 201:return "Resources/zombies/_prefab/JacksonDriverZombie.prefab";
    case 209:return "Resources/zombies/_prefab/JackboxJumpZombie.prefab";
    case 222:return "Resources/zombies/_prefab/UltimateJacksonDriver.prefab";
    case 208:return "Resources/zombies/_prefab/QingZombie.prefab";
    case 44:return "Resources/zombies/_prefab/ZombieBoss.prefab";
    case 46:return "Resources/zombies/_prefab/ZombieBoss2.prefab";
    case 202:return "Resources/zombies/_prefab/FootballDrownZombie.prefab";
    case 204:return "Resources/zombies/_prefab/BlackFootballZombie.prefab";
    case 205:return "Resources/zombies/_prefab/KirovZombie.prefab";
    case 206:return "Resources/zombies/_prefab/BombThrowerZombie.prefab";
    case 210:return "Resources/zombies/_prefab/SuperMachineNutZombie.prefab";
    case 218:return "Resources/zombies/_prefab/UltimateFootballDrown.prefab";
    case 219:return "Resources/zombies/_prefab/UltimateMachineNutZombie.prefab";
    case 220:return "Resources/zombies/_prefab/UltimateFootballZombie.prefab";
    case 221:return "Resources/zombies/_prefab/MachineSpiderZombie.prefab";
    case 224:return "Resources/zombies/_prefab/UltimateJackboxZombie.prefab";
    case 113:return "Resources/zombies/_prefab/DolphinPeaZombie.prefab";
    case 214:return "Resources/zombies/_prefab/DolphinGatlingZombie.prefab";
    case 49:return "Resources/zombies/_prefab/SnowGunZombie.prefab";
    case 47:return "Resources/zombies/_prefab/SnowZombie.prefab";
    case 48:return "Resources/zombies/_prefab/NewYearZombie.prefab";
    case 114:return "Resources/zombies/_prefab/IronPeaDoorZombie.prefab";
    case 118:return "Resources/zombies/_prefab/GatlingFootballZombie.prefab";
    case 119:return "Resources/zombies/_prefab/IronBalloonZombie2.prefab";
    case 112:return "Resources/zombies/_prefab/CherryCatapultZombie.prefab";
    case 216:return "Resources/zombies/_prefab/DrownpultZombie.prefab";
    case 16:return "Resources/zombies/_prefab/DriverZombie.prefab";
    case 17:return "Resources/zombies/_prefab/SnorkleZombie.prefab";
    case 19:return "Resources/zombies/_prefab/DolphinriderZombie.prefab";
    case 20:return "Resources/zombies/_prefab/DrownZombie.prefab";
    case 51:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/SnowDrownZombie.prefab":nullptr;
    case 25:return "Resources/zombies/_prefab/BalloonZombie.prefab";
    case 26:return "Resources/zombies/_prefab/AirshipZombie.prefab";
    case 27:return "Resources/zombies/_prefab/SnowDolphinriderZombie.prefab";
    case 28:return "Resources/zombies/_prefab/MinerZombie.prefab";
    case 29:return "Resources/zombies/_prefab/IronBalloonZombie.prefab";
    case 31:return "Resources/zombies/_prefab/CatapultZombie.prefab";
    case 32:return "Resources/zombies/_prefab/PogoZombie.prefab";
    case 72:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/SuperLadderZombie.prefab":nullptr;
    case 33:return "Resources/zombies/_prefab/LadderZombie.prefab";
    case 34:return "Resources/zombies/_prefab/SuperPogoZombie.prefab";
    // Actual same Gargantuar controller/root parts; no fake humanoid arm/cone requirements.
    case 121:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/RandomGargantuar.prefab":nullptr;
    case 122:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/BlueGargantuar.prefab":nullptr;
    case 123:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/GreenGargantuar.prefab":nullptr;
    case 124:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/YellowGargantuar.prefab":nullptr;
    case 35:return "Resources/zombies/_prefab/Gargantuar.prefab";
    case 36:return "Resources/zombies/_prefab/RedGargantuar.prefab";
    case 37:return "Resources/zombies/_prefab/ImpZombie.prefab";
    case 38:return "Resources/zombies/_prefab/IronGargantuar.prefab";
    case 39:return "Resources/zombies/_prefab/RedIronGargantuar.prefab";
    case 40:return "Resources/zombies/_prefab/MachineNutZombie.prefab";
    case 89:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/ZombieLoonNut.prefab":nullptr;
    case 90:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/RedZombieLoonNut.prefab":nullptr;
    case 43:return "Resources/zombies/_prefab/SuperGargantuar.prefab";
    case 45:return "Resources/zombies/_prefab/BungiZombie.prefab";
    case 63:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/GoldBungiZombie.prefab":nullptr;
    case 203:return "Resources/zombies/_prefab/EliteCherryPaperZombie.prefab";
    case 212:return "Resources/zombies/_prefab/UltimateGargantuar.prefab";
    case 213:return "Resources/zombies/_prefab/ObsidianImpZombie.prefab";
    case 223:return "Resources/zombies/_prefab/UltimatePaperZombie.prefab";
    default:return nullptr;
    }
}

const char* CohortPackage316(uint16_t kind)
{
    switch(kind)
    {
    case 115:return "zombie363-115";
    case 116:return "zombie363-116";
    case 117:return "zombie363-117";
    case 201:return "zombie363-201";
    case 209:return "zombie363-209";
    case 222:return "zombie363-222";
    case 208:return "zombie360-208";
    case 44:return "zombie361-44";
    case 46:return "zombie361-46";
    case 202:return "zombie351-202";
    case 204:return "zombie351-204";
    case 205:return "zombie351-205";
    case 206:return "zombie351-206";
    case 210:return "zombie351-210";
    case 218:return "zombie351-218";
    case 219:return "zombie351-219";
    case 220:return "zombie351-220";
    case 221:return "zombie351-221";
    case 224:return "zombie351-224";
    case 113:return "zombie343-113";
    case 214:return "zombie343-214";
    case 49:return "zombie363-49";
    case 47:return "zombie363-47";
    case 48:return "zombie363-48";
    case 114:return "zombie343-114";
    case 118:return "zombie343-118";
    case 119:return "zombie343-119";
    case 112:return "zombie351-112";
    case 216:return "zombie351-216";
    case 16:return "zombie313-16";
    case 17:return "zombie313-17";
    case 19:return "zombie313-19";
    case 20:return "zombie313-20";
    case 25:return "zombie313-25";
    case 26:return "zombie313-26";
    case 27:return "zombie313-27";
    case 28:return "zombie313-28";
    case 29:return "zombie313-29";
    case 31:return "zombie313-31";
    case 32:return "zombie313-32";
    case 33:return "zombie313-33";
    case 34:return "zombie313-34";
    case 35:return "zombie313-35";
    case 36:return "zombie313-36";
    case 37:return "zombie313-37";
    case 38:return "zombie313-38";
    case 39:return "zombie313-39";
    case 40:return "zombie313-40";
    case 43:return "zombie313-43";
    case 45:return "zombie313-45";
    case 203:return "zombie313-203";
    case 212:return "zombie313-212";
    case 213:return "zombie313-213";
    case 223:return "zombie313-223";
    default:return nullptr;
    }
}

bool Npc41(uint16_t kind){return FindNativeNpc41Model(kind)&&FusionUsesSource41Zombie(kind);}

bool Npc41ParticlesDeferred(uint16_t kind)
{const auto* p=FindNativeNpc41Model(kind);return Npc41(kind)&&p->cosmeticParticlesDeferred;}
std::vector<int64_t> ZombieParticleComponents41(const Json& package)
{
    std::set<int64_t> ids;std::vector<int64_t> result;
    for(const auto& c:package.at("nonRenderingComponents"))if(c.at("typeId")==198||c.at("typeId")==199)
    {
        const auto id=c.at("fileId").get<int64_t>();
        const auto serialized=c.at("serializedComponent").get<std::string>();
        const char* type=c.at("typeId")==198?"ParticleSystem:":"ParticleSystemRenderer:";
        if(id<=0||!ids.insert(id).second||serialized.find(type)==std::string::npos)
            throw std::runtime_error("invalid source Zombie particle identity");
        result.push_back(id);
    }
    return result;
}

bool SnowKind41(uint16_t kind){return kind==55||kind==84||kind==85;}
const char* SnowPrefab41(uint16_t kind)
{return kind==55?"Resources/zombies/_prefab/SnowConeZombie.prefab":kind==84?"Resources/zombies/_prefab/SnowNormalZombie.prefab":kind==85?"Resources/zombies/_prefab/SnowBucketZombie.prefab":nullptr;}

const char* PackageName(uint16_t kind)
{
    if(Npc41(kind))return FindNativeNpc41Model(kind)->package;
    if(SnowKind41(kind))return !FusionUsesSource41Zombie(kind)?nullptr:kind==55?"zombie-source41-55":kind==84?"zombie-source41-84":"zombie-source41-85";
    if(const auto* name=CohortPackage316(kind))return name;
    if(kind==105)return "zombie360-105";
    if(kind==110)return "zombie360-110";
    if(kind==215)return "zombie360-215";
    if(kind==207)return "zombie343-207";
    if(kind==200)return "zombie351-200";
    if(kind==211)return "zombie351-211";
    if(kind==217)return "zombie351-217";
    if (kind == 0) return "zombie";
    if (kind == 2) return "zombie-cone";
    switch(kind){case 4:return "zombie-batch-4";case 8:return "zombie-batch-8";
    case 11:return "zombie-batch-11";case 12:return "zombie-batch-12";case 13:return "zombie-batch-13";
    case 41:return "zombie-batch-41";case 42:return "zombie-batch-42";}
    if(kind==111)return "zombie-batch-111-native22";
    if(kind==109)return "zombie-batch-109-native22";
    switch(kind){case 14:return "zombie270-14";case 15:return "zombie270-15";
    case 18:return "zombie270-18";case 104:return "zombie270-104";}
    switch(kind){case 3:return "zombie273-3";case 21:return "zombie273-21";case 22:return "zombie273-22";
    case 23:return "zombie273-23";case 100:return "zombie273-100";
    case 101:return "zombie313-101";case 102:return "zombie313-102";case 103:return "zombie313-103";case 106:return "zombie273-106";
    case 107:return "zombie273-107";case 108:return "zombie273-108";}
    switch(kind){case 5:return "zombie282-5";case 6:return "zombie282-6";
    case 7:return "zombie282-7";case 9:return "zombie282-9";case 10:return "zombie282-10";}
    if(kind==24)return "zombie307-24";
    if(kind==30)return "zombie307-30";
    return nullptr;
}

const char* BatchPrefab282(uint16_t kind)
{
    switch(kind)
    {
    case 105:return "Resources/zombies/_prefab/RandomZombie.prefab";
    case 110:return "Resources/zombies/_prefab/RandomPlusZombie.prefab";
    case 215:return "Resources/zombies/_prefab/DiamondRandomZombie.prefab";
    case 217:return "Resources/zombies/_prefab/SuperDancePolZombie.prefab";
    case 5:return "Resources/zombies/_prefab/PaperZombie.prefab";
    case 6:return "Resources/zombies/_prefab/DancePolevaulterZombie.prefab";
    case 7:return "Resources/zombies/_prefab/DancePolevaulter2Zombie.prefab";
    case 9:return "Resources/zombies/_prefab/FootballZombie.prefab";
    case 242:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/DoomPaper.prefab":nullptr;
    case 59:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/DolphinPaper.prefab":nullptr;
    case 64:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/SandJackson.prefab":nullptr;
    case 65:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/StoneDancer.prefab":nullptr;
    case 10:return "Resources/zombies/_prefab/JacksonZombie.prefab";
    case 207:return "Resources/zombies/_prefab/QuickJacksonZombie.prefab";
    default:return nullptr;
    }
}

const char* JackboxPrefab300(uint16_t kind)
{
    if(kind==24)return "Resources/zombies/_prefab/JackboxZombie.prefab";
    if(kind==30)return "Resources/zombies/_prefab/SuperJackboxZombie.prefab";
    return nullptr;
}

const char* DayPrefab273(uint16_t kind)
{
    switch(kind)
    {
    case 131:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/SnowGatlingPeaZombie.prefab":nullptr;
    case 130:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/GatlingPeaZombie.prefab":nullptr;
    case 78:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/WhiteFootball.prefab":nullptr;
    case 66:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/FlagFootball.prefab":nullptr;
    case 256:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/BlackFlagFootball.prefab":nullptr;
    case 257:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/SuperBlackFootball.prefab":nullptr;
    case 125:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/Zombie9527.prefab":nullptr;
    case 80:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/PortalPolevaulter.prefab":nullptr;
    case 77:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/SuperPolevaulter.prefab":nullptr;
    case 91:return FusionUsesSource41Zombie(kind)?"Resources/zombies/_prefab/PolFootballZombie.prefab":nullptr;
    case 217:return "Resources/zombies/_prefab/SuperDancePolZombie.prefab";
    case 3:return "Resources/zombies/_prefab/PolevaulterZombie.prefab";
    case 6:case 7:return BatchPrefab282(kind);
    case 21:return "Resources/zombies/_prefab/DollDiamondZombie.prefab";
    case 22:return "Resources/zombies/_prefab/DollGoldZombie.prefab";
    case 23:return "Resources/zombies/_prefab/DollSilverZombie.prefab";
    case 100:return "Resources/zombies/_prefab/PeaShooterZombie.prefab";
    case 101:return "Resources/zombies/_prefab/CherryShooterZombie.prefab";
    case 102:return "Resources/zombies/_prefab/SuperCherryZombie.prefab";
    case 103:return "Resources/zombies/_prefab/WallNutZombie.prefab";
    case 106:return "Resources/zombies/_prefab/BucketNutZombie.prefab";
    case 107:return "Resources/zombies/_prefab/CherryNutZombie.prefab";
    case 108:return "Resources/zombies/_prefab/IronPeaZombie.prefab";
    default:return nullptr;
    }
}

std::filesystem::path PackagePath(const char* name)
{
    std::wstring executable(32768,L'\0');
    const DWORD length = GetModuleFileNameW(nullptr,executable.data(),static_cast<DWORD>(executable.size()));
    if (!length || length >= executable.size()) throw std::runtime_error("cannot locate source Zombie assets");
    executable.resize(length);
    return std::filesystem::path(executable).parent_path()/L"fusion"/L"pilot"/name/L"animation.json";
}

struct ZombieModel
{
    FusionAnimation animation;
    std::unique_ptr<Sexy::MemoryImage> stormBall33941;
    int64_t rootBox313=0;
    bool miasmaRootAdmitted41=false,miasmaAnimatedBox41=false;
    float miasmaRootScale41=1;
    std::map<std::string,std::string,std::less<>> extras316;
    std::vector<std::string> unique316;
    std::map<std::string,std::string,std::less<>> child316,sprite316;
    std::map<std::string,std::vector<std::string>,std::less<>> children316;
    std::vector<std::string> spriteNodes316;
    std::set<std::string,std::less<>> nodePaths316;
    std::map<std::string,std::vector<std::string>,std::less<>> fields351;

    FusionAnimationDrawOptions options;
    float shadowX = 0, shadowY = 0;
    bool smallProjection41=false;
    std::vector<std::string> headPaths, handPaths, upperArmPaths;
    std::string damagedArm, conePath, damagedCone[2],shieldPath,damagedShield[2];
    std::string damagedPaper[2],damagedDriver[5];
    std::string dayArmorPath;
    std::vector<std::string> shieldHandPaths;
    std::vector<std::string> rootChildren;
    std::map<std::string,float> durations;
    std::map<std::string,std::string,std::less<>> stateAliases;
};

static void PrepareStormBall33941(LawnApp*,std::unique_ptr<Sexy::MemoryImage>&);
// Private QA executes only for explicit capture/check flags.
#include "FusionPerf377Geometry.inc"

struct MiasmaRootBinding41 {uint16_t kind;const char* modelSha256;std::array<float,10> currentRoot;float sourceScaleRatio;};
constexpr MiasmaRootBinding41 kMiasmaRootBindings41[]={
    {0,"c0f9af807e8748b758f2d07e2119ff48892d695455d2f0424a296d14989cf4d7",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {1,"14d876f40dd0ca7f22c9edb1fbc02eb27b01fee1e5d9bf90863465664bda6898",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {2,"3e2ddf7d54232c0d828255d6d2fd5640712b46bbe983f646d1c97a7a05078c16",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {3,"b66fc3368a3798c36f0c2bfd44ac02bd6e5b311751648254e4a2c89c90962890",{5.131f,0.01f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {4,"c069ad4c9a90008220a955ada4bfd0b81a95455c224ef3a1e7c6ac477a4afa07",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3f,0.3f,0.3f},1.0f},
    {5,"6cbbf98738ded9255d3d5db8b98fa2e1dbece2a2cf1c90827ded5b0edfbe9bd6",{-0.302f,-1.165f,0.0f,0.0f,0.0f,0.0f,1.0f,0.26f,0.26f,0.26f},1.0f},
    {6,"82b373b740255c680960e836ebd55e875979aced094d05bc4568fe146f0ea6e7",{2.934f,1.901f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {7,"e35cbe4c0db2cda2b185d50d66d7b26408a83c2e820263332d71493223960062",{5.131f,0.01f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {8,"ca6bd46f4bb9222501fef21580405cbda59e0f1574620c976a3c0aa8fbe678d9",{-0.27f,-2.45f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {9,"b5434c895647ba1d9f4f595a07898fa5f9292ffd8866a3a47045af1e80204329",{6.73f,0.71f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {10,"c38879569913323582141cb68994fc06f9358e6f1cd3e30eee05f0e0c44ebe4e",{1.436f,0.122f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {11,"12a490b9fdcadebc11356e3b56d12e935853020ce116440563dfc6a0476db71e",{2.988027f,-1.177417f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {12,"1897713517984f22a66df9670b829334dd18a7b615ec5851a1cc98d87ce53af5",{1.385f,-1.177417f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {13,"4f63dc36e18549352035897f2423dae53d2be1a8cfcb3de2646834f795d5c4cb",{5.43f,-1.177417f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {14,"ee6de30168abdc979d255742b6a25d54cd344b438901e5aad89150f6101af2bd",{7.32f,-1.68f,0.0f,0.0f,0.0f,0.0f,1.0f,0.9f,0.9f,0.9f},1.0f},
    {15,"2493f47e45c6be72cfbeb08838a7ef46cb25c9eb9402a6069407d68c7f61fa48",{-0.302f,-1.165f,0.0f,0.0f,0.0f,0.0f,1.0f,0.26f,0.26f,0.26f},1.0f},
    {16,"ab8a86b362a1050a3a76f1a81f292cae484623b92b9dd02be6e1f746421b1147",{1.727f,-1.88f,0.0f,0.0f,0.0f,0.0f,1.0f,0.25f,0.25f,0.25f},1.0f},
    {17,"1ea283e518973775c2cfd071078650d5583e37925d065c7b75dce08c58177112",{4.493f,-0.049f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {18,"4ad5958b39819704543654d2e21ac111e08e05bcefeb5c6f2d7f6df670f5bf0f",{1.727f,-1.88f,0.0f,0.0f,0.0f,0.0f,1.0f,0.25f,0.25f,0.25f},1.0f},
    {19,"6dd620769fd7097e07b275ede1db892c3d7cce57a563ff7be8b0902290bc63c4",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,1.35f,1.35f,1.35f},1.0f},
    {20,"6a8d8382c4225fd81239437a6cdae65b5e2fdde40b0ec6b9fc97a3bb5a1090e8",{5.131f,0.01f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {21,"7b049c0509dc3cb87437d86e233d7da1b9344d57d8d3aee91c43628e188bf22c",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {22,"55710549ab928b007c09e8c0eceb5a25c62a0c87e6fe9df1edef432a62712d35",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {23,"3d25a6dbe5d8ea9efcc2e2adf79443a0d7077e2dbb8842cf4020d6c1773ac10e",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {24,"ce86e38b7ab167354470d7c5ebd4e0c52a12afbd99540874bff308a7fc5915a5",{0.366f,-1.343f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {25,"b4e95e04db1c29484b1667c0bbe844155fae30646ff292599676c695a82aff4a",{2.242f,0.924f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {26,"ffb94947fdf0533fa1289e7a3ae419a0db7583929416e922592a0a4c192f7a3a",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.55f,0.55f,0.55f},1.0f},
    {27,"9e88238b993b2ec7ce173d9fa7708028606f7d72a9fae6a49e636ee8c69baf82",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,1.35f,1.35f,1.35f},1.0f},
    {28,"763ba0f3a71857e4e5efc3c2612c6535858a270e16d289a24f5f8415cfb059f1",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {29,"78062d0629747320eba4d18a7bf4f250754cdc415131b39ff42028a8bdde8b16",{2.242f,0.924f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {30,"da256f9dde4d19e07157770c47b4c52c7a6aedad063b0c8eec4044f99c5d1aa2",{0.366f,-1.343f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {31,"08d9de09f41937b25a350850de1718b1b2d3536f23497c8a2e8304a88275f712",{4.531f,-2.228f,0.0f,0.0f,0.0f,0.0f,1.0f,0.33f,0.33f,0.33f},1.0f},
    {32,"1df30c789b33990b1113cbef3d3628529da3ed77e1835cfccbe2a67ecf8dc259",{0.432f,-2.566f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {33,"4363ec9ec29a59f4d8f87fa22eb0f6c72dcc36901a9f46454d0ce385fed91d76",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.77019f,0.77019f,0.77019f},1.0f},
    {34,"322d0eed80ce5efca969ee4c9fa43ff0923b8093ac7537a8ed27799f9fc89c61",{0.432f,-2.566f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {35,"3a985db560e408c3f189a17482e9bf51892a6cd4a514c97c103c12721b51a5ac",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.38f,0.38f,0.38f},1.0f},
    {36,"c38e4434ee15d2c86b78b0a334e25c937c591a1febc143748ed8fe39f6eef680",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.38f,0.38f,0.38f},1.0f},
    {37,"0209da0db0303709edf44d01961754026bcc9da69ddae3d50bbca89d170934b5",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.38f,0.38f,0.38f},1.0f},
    {38,"965cfbc518bbba6700d5c8b9fdde8bfc6d8cbfee111a7ffbd5cde9415efd3148",{2.288f,-2.076f,0.0f,0.0f,0.0f,0.0f,1.0f,0.6f,0.6f,0.6f},1.0f},
    {39,"d6f41f0df2b3a74ebf18008c2abf2eedf5ba10bbe213f4d1c02edc160755c5d3",{2.288f,-2.076f,0.0f,0.0f,0.0f,0.0f,1.0f,0.6f,0.6f,0.6f},1.0f},
    {40,"4a65b0d786e363ef58812c48ced682a91660a2215b7dab1bb860b05a7d56a2e6",{0.14f,-0.48f,0.0f,0.0f,0.0f,0.0f,1.0f,0.25f,0.25f,0.25f},1.0f},
    {41,"8ec40eaf95a6d38bdfc1f5ecf3ff6954de6ea05041fe176a4c77e8677fbfb6ae",{-0.1f,-1.669f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3f,0.3f,0.3f},1.0f},
    {42,"a6dcee7bab03beb312c7d43473a7ee48d62bf8739be2fc1003a478450ac21148",{-0.1f,-1.669f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3f,0.3f,0.3f},1.0f},
    {43,"8ec1d5752254e51b8b40cd896c25590aeeb33380c54691277308fa5ea82513ca",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.5f,0.5f,0.5f},1.0f},
    {44,"8e8a968eeb084b40d88f4be25cdb3ba898ec2f65dcc0f2aee4921575503e0532",{-3.76f,-6.46f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3413376f,0.3413376f,0.3413376f},1.0f},
    {45,"a43211435d15302af2ea05414c051c7b89a956ae9a867897ae17b34ce1252334",{0.413f,-1.854f,0.0f,0.0f,0.0f,0.0f,1.0f,0.68f,0.68f,1.7435899f},1.0f},
    {46,"b8dffe2302fff1e22610e3dddd7b5b9748ebc3075c0fe2465f5cbb5556c460a3",{-3.76f,-6.46f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3413376f,0.3413376f,0.3413376f},1.0f},
    {47,"5c3e4b50927dbbc69eb5e91b5a6ba337c1c723072629f86a7031777624795bc7",{2.386f,-1.34f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {48,"78129d337c71bf6194a08a2b8b4ef807eb81062f0d98dcfaec152f9186eb9e87",{2.386f,-1.34f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {49,"19d3799af8f766a635516ed5cec8d7c61be8bbb03531486b22d152d6e22ea786",{5.31f,0.046f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {55,"900d0b954ca8380e4d8907d7a33da90af604d2f1555755ac625cf335c7621c09",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {84,"08d830774423ae7c9d4c9e399d5f1a2eb77e7705b2d6d0053b351a787785742a",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {85,"3826c4faf26d52aa0d312e902f752263cf206410798b15fcc3c2ea4fad9c3dc3",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {100,"c92b8f0e7777166efc71c306b0ecc1127f24d5ba25b221414262f696db5516be",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {101,"983eb3702d8a29967dda445661a6f45e0a426c4b66e2ac5d9e7f0b7d026edc9a",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {102,"2bb689c7afb3f6adc39f181e98ef6fe0bb5c7d00e3b1a8126dc39f15ef058dad",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {103,"e642bb4ec8d34948182c31edd267329254e2bc518cddd181820b53f9f8353156",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {104,"7c6f7e865eb6b65b18867ef5984aaa11ad642edc4eef16fc672a3c98afc1c061",{-0.302f,-1.165f,0.0f,0.0f,0.0f,0.0f,1.0f,0.26f,0.26f,0.26f},1.0f},
    {105,"c2294bfda7be4ad94e276bcd1ecc523da882ae337bcdce9508bcdc388f845859",{2.957f,-1.072f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {106,"08e5d5b85c18fefbe390063bdca0daf06639e0f706b583627e6d0a768e4f36d7",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {107,"fc12b1bd9f8ca3b456da6bdd387a85c3462825e6a7eb59de835bc7a68ca72bd9",{0.903f,-0.395f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {108,"ee68d3c29ed88cfb9bfafaa7357dcc49a83a2e382877d769988916906fd2db5e",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {109,"67ba3ec48a6b75bd297719f9d1d1119c315a363f16323e9a08c9771fdfaedc20",{2.28f,-1.87f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {110,"f9def0d9294bde0df4107cde95379a8bf4c59fecbe5a0249019013a6446d5625",{2.957f,-1.072f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {111,"2bc66a468c651c183e53710e358537a69597a8619e538f13e3455ac4fa0fb02c",{0.903f,-0.395f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {112,"6c184a6525b0e0c98f05a0614bea43c017d77cb92b66e94e728d5f81846b24b8",{4.411f,-1.343f,0.0f,0.0f,0.0f,0.0f,1.0f,0.33f,0.33f,0.33f},1.0f},
    {113,"c6e32b0f5ab57fd2a79acdd502b1ef81add3c67629310614827b662b2ee9be21",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,1.35f,1.35f,1.35f},1.0f},
    {114,"de7cd5028053c9e9e92ee3db982463e80db30a141b564bdc149fadf5aceff676",{1.243f,-2.545f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {115,"edf4efae82e8e244342aee3a7818d290487c87c38b2f26016120fcfc058f1864",{1.234f,-0.336f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {116,"54004bcdcddf5dd261cd5bdf054af7de11483a9506c07fd2c7453acad952c19f",{1.234f,-0.336f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {117,"00565d4b45d13e7d6e47a107f1b924ff5334641eb4de22417c8a68915a74d803",{1.234f,-0.336f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {118,"e04ec099231cfb4d1c7f830afaad18a856e1b31989bdce7c8c5057b4833f04ce",{6.73f,0.71f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {119,"0f747b77158b5f916179aa1e2ede7a27b1dbbca5090a9b0a439392c1f6c53b5a",{2.242f,0.924f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {200,"7f0cd6f2bc39d34a8910a6bafa1870c3f731e8d34df85374444d21ba7c097346",{-1.579f,1.639f,0.0f,0.0f,0.0f,0.0f,1.0f,0.8f,0.8f,0.8f},1.0f},
    {201,"66ee1ee65c0475d48f76705f55b0a7f9b82b2551aa8ad9ff46d7d91e661ede50",{4.89f,-1.24f,0.0f,0.0f,0.0f,0.0f,1.0f,0.25f,0.25f,0.25f},1.0f},
    {202,"3fc405ca7cf90f03ad3df77c81e972d942a0651700c5b7cc0e0da96c3736a744",{5.131f,0.01f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {203,"2554211c8a21540f340b81fa4c5844e92152f02ee0bb31dc1cee178435e8f3c4",{-0.302f,-1.165f,0.0f,0.0f,0.0f,0.0f,1.0f,0.26f,0.26f,0.26f},1.0f},
    {204,"daba6b4a22909450d7aa919ee04461304534e5d9712c56fa6555dac198e59489",{2.28f,-1.87f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {205,"c53db1478f7bf8b43532d5766a9809c42667fea10c9528a4b0e4b0834931a80d",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.55f,0.55f,0.55f},1.0f},
    {206,"221d8d6650e69067f54cc1e0cef0dc2f57772b5a93ca87cf12b416f93d245df5",{0.124f,0.39f,0.0f,0.0f,0.0f,0.0f,1.0f,0.55f,0.55f,0.55f},1.0f},
    {207,"4a1c1bff23a7d7dc63990f45cb17a380b083415b1d0c458ef836bf74f79f3938",{1.436f,0.122f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {208,"27c8456fc4ff7867b372d365f92dbf139dcc66e2cb31346e47542c3aecf7fce1",{1.274f,0.887f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31941f,0.31941f,0.31941f},1.0f},
    {209,"c8247f2a6b954d0c55b36572e942f61ee01e052eb3980eb8428f0b34daf0a087",{0.432f,-2.566f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {210,"d53b61f4f98b00dc1d6a43e94855232c7d5043f196019f0186b4114fcf2772c0",{0.14f,-0.48f,0.0f,0.0f,0.0f,0.0f,1.0f,0.25f,0.25f,0.25f},1.0f},
    {211,"ba490786433acc04baf1ceee7857b1fe7e087041a0e9728d331c6ac88e96d831",{-1.579f,1.639f,0.0f,0.0f,0.0f,0.0f,1.0f,0.7f,0.7f,0.7f},1.0f},
    {212,"22e90227a3a08c8ab1e711f31adcef64fb32f9828eaf38f4481fbf9b3f013239",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.5f,0.5f,0.5f},1.0f},
    {213,"b579bfaea72c42bc24b296d79ebc61922c12bbc550706be1e7f8a0378c72cf6c",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.37f,0.37f,0.37f},1.0f},
    {214,"6c02a4a6e1e45aa495cc4246dec537a0cf79089d3e70271e9a4148e732a067c3",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,1.35f,1.35f,1.35f},1.0f},
    {215,"3e7131c152d883abaac427b4512b42e805edc6a679b26e01323793736ff75330",{2.957f,-1.072f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {216,"59cb67e3466f57f74f5065a72d2478a8ec22e7b911e18c409fb7f6a517a13f9e",{-0.19f,-3.18f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3f,0.3f,1.0f},1.0f},
    {217,"ffc848650e8075f08df9cfe07afe8377d07196356354d0578c28f869faef29b2",{2.934f,1.901f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {218,"1e2564b2bf9cd3b020b24a26c3c43c3ced49b648c7d2388903f1be3cbe0b5db3",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.5f,0.5f,0.5f},1.0f},
    {219,"1f3f3ff5a44cdeca9865cd79c20b5f1e643b2ffb8554e9ed2cdf9bc22c9bdf47",{0.14f,-0.48f,0.0f,0.0f,0.0f,0.0f,1.0f,0.4f,0.4f,0.4f},1.0f},
    {220,"3abb8aa72bac1510cceaf1a153bcb0afb46be8baadf395eeb210562bd06dd773",{2.04f,0.61f,0.0f,0.0f,0.0f,0.0f,1.0f,1.5f,1.5f,1.5f},1.0f},
    {221,"2a6376053428da371961f828aa1b88e702a4dfaf0a59a7fe21584b1527b9cef1",{7.61f,-3.82f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3f,0.3f,0.3f},1.0f},
    {222,"229f99acf6dcf22cc5a75af26015d12d454b07aa5a72e575a693811e941fb3d3",{2.439f,-0.691f,0.0f,0.0f,0.0f,0.0f,1.0f,0.8f,0.8f,0.8f},1.0f},
    {223,"0abb6b81165dee1599eed9a972bd612b86846d3b9242322e69e7c017dcfa739e",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.2827066f,0.2827066f,0.2827066f},1.0f},
    {224,"bdf62d5e7f7d3605fd5d384e4f430bed73d228711eaa8388a37798d03f812809",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.4f,0.4f,0.4f},1.0f},
    {77,"0dbce191a53e95a080c3fe5270e6edf2f09ffefcb56c1380cb3977d8d251821f",{5.131f,0.01f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {91,"e63fef1f5505e2e6ccca022109aba28caf5bf95ba5ec328b91c1ee5944b5fc2a",{6.73f,0.71f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {79,"f30266911522c8b79e675b4ea0ce1a933ddbc0cb8d882de2acbcd6734145af2b",{6.73f,0.71f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {81,"93ac8c7588760e415cdaa9350332b8f2ae91397271837d477af49310170816c3",{-0.302f,-1.165f,0.0f,0.0f,0.0f,0.0f,1.0f,0.26f,0.26f,0.26f},1.0f},
    {82,"61ca1d994093d441f968ad00a440bbcd86f78a8f7371b213a7a3fe0abc0346bd",{-0.302f,-1.165f,0.0f,0.0f,0.0f,0.0f,1.0f,0.26f,0.26f,0.26f},1.0f},
    {87,"2e2a878e00f53fa8ca1afa311f001c8f88d6e32d28efbf7b7070f7df047f3e44",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {97,"43c25de10c28a84642d2b1a49f7b32e2b26ebeaa55e32c63ed70f1e4facf0d60",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3f,0.3f,0.3f},1.0f},
    {130,"ab11adcf130dbdf0120350f7a940fe87e64b48b8adda7657f45e1d3ead7d8e6a",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {133,"34553140ea799a2c5587bb00cd61cb15759648fda54a93876556f481ac2adfb6",{1.234f,-0.336f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {131,"810b12a038a680ca63a2ab692168a22403ffeb33fc386f1a16202675521ab682",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {303,"d40e2a0809f642b97c76ae9aae03e42602e189c54bf78738ed9cd23ad799c5bc",{6.73f,0.71f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {304,"6593a3a0d819cfe16f29cf849685bac11337dfbed86c4ec1108f29b0004330bd",{5.724592f,-1.9587507f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {227,"2357ec45ebce31980649bc4fd1b6cacbd22cb5f9f8237e574ea2ae7fc2eba617",{6.41375f,0.012499999f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {248,"383dbaf9ef2bc9eefbc11bf261e838b79703497c9a19654732bc9ac71a72a1c1",{6.41375f,0.012499999f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {305,"1671cb559310bb7ac35465e8ddc0909ae2de2435e7945e51bd4fa70c22b6f94f",{5.724592f,-1.9587507f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {306,"45d9aac7e78b90930a55120d3cc6d9fd431aedaf1b677e391b4000cbcaeec19b",{6.73f,0.71f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {122,"a8cb91727437737397ea95eaf6576b3e6b0b050d1288f045d628fb556182b150",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.38f,0.38f,0.38f},1.0f},
    {123,"a30a659508d60a859b23976e4ee25106f7e4538185ce0df51522159d0f7d5871",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.38f,0.38f,0.38f},1.0f},
    {124,"b9acc8c5bbfacf8468c6594e372b1795c06918154d335575fb6a57e4feae96ac",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.38f,0.38f,0.38f},1.0f},
    {58,"4996f23f7838c9a32faeba499f32d9805a312089eba43bbf8bbf5cb0d11f110c",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {225,"119284b3be9afbb455a243c070628157bf9a286c6424d08d93e182f14c00d0b1",{6.73f,0.71f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {318,"9ba6e24288a90769c1cce4daa3d531f27fa0c3ea4562e214b815e542b3d81ed0",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {51,"7573360ac7da48dc5c68e9fd4ab6fba3361ab64187958f3f1aa325f74d22cb2b",{5.131f,0.01f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {57,"22fa1036bf7dbb0b9d9ccb68f58d5515b5cea3f4c1d0f4ad3ff2a73f8fc784ad",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.4f,0.4f,0.4f},1.0f},
    {60,"e90fc0aa7b4e17d5bd4478a6104bf99a25f1c21d01f4f5a8c5538c714820a04e",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.23000002f,0.23000002f,0.23000002f},1.0f},
    {62,"22428df03f2ee6572f596360a037466093e791abc416870bea9f751391faa032",{-2.387f,2.438f,0.0f,0.0f,0.0f,0.0f,1.0f,0.29289f,0.29289f,0.29289f},1.0f},
    {64,"c28e5716a4e95ca1996f2d4b5942f766ddec5443b4d1d2781252b980234401aa",{6.7771616f,1.5942267f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {66,"043434ac1c55e16a0fcca74e781a750f3d6ce058cb5d2a9192bacc07595d368a",{6.73f,0.71f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {72,"f6d99fad0203bc228de241d569a00c82f7ae3a85481af9987d3d14e78a3ad39f",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.77019f,0.77019f,0.77019f},1.0f},
    {78,"7d7f93627e0b72556df9c4fcb2c63d0a4ebb00cc963ee666de4e442b26842908",{6.73f,0.71f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {80,"793b3fa5dc2cbbe627c8bad1ba74af50710f384394b79fec8571ea1a67bc8268",{5.131f,0.01f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {83,"a43ae0114b92eba423fc37ce0cd7d99c4948c9aad379b3c8253c83b6e73a8a98",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.65f,0.65f,0.65f},1.0f},
    {86,"efca1661fb31e0d8578e0200e1cf438da9d6462fad339d57bae6554cc5c5082d",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.8f,0.8f,0.8f},1.0f},
    {88,"065bf9147bfcfe3d7e9379cb9c97b9a4208a56f7fe54df2ef155ff15e399e3b2",{0.61f,-3.78f,0.0f,0.0f,0.0f,0.0f,1.0f,0.25f,0.25f,0.8333333f},1.0f},
    {95,"541d88461b2cfe8d4e3595a018332dc0f26cc659908ff16f108a92dfd83ab61e",{-0.034f,-0.119f,0.0f,0.0f,0.0f,0.0f,1.0f,0.4f,0.4f,0.4f},1.0f},
    {96,"6c128cb10a308336f07cbabeb970a30fa6f6e43f0411caee64e74a8a42402490",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.4f,0.4f,0.4f},1.0f},
    {98,"8056b109fe7b5826a7658b84f40afb4fe5118ae7fd968bcaf818c34dcb41f953",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.35f,0.35f,0.35f},1.0f},
    {127,"9747944c4c1b4f43120762010477861ed1d670b14dd8655b497cee18766cc70a",{0.903f,-0.395f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {239,"19f61bac6acc6e7763fbb095e05841104da9e4b254c263e160dd1b0cc1edbd7a",{0.432f,-2.566f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {242,"801c3fbea1d3e9adf07c91cb1c6363af47c5f2ca590f58e26b3fb76c94cf031e",{-0.302f,-1.165f,0.0f,0.0f,0.0f,0.0f,1.0f,0.26f,0.26f,0.26f},1.0f},
    {254,"74d310fce0b360a75b7ace8e69ed8ca5975b638d965b161ff13fb77e0bcbf7d7",{0.61f,-3.78f,0.0f,0.0f,0.0f,0.0f,1.0f,0.25f,0.25f,0.8333333f},1.0f},
    {256,"6fd8ae882085d81bbfe1f0dc7304282886e2edf38e626b09dd9022d3e30f599a",{6.73f,0.71f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {258,"c3f887d763aaee5b3b9ec96382ceb95e9261d119b6c31311f9a1ed69f4c35340",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.37f,0.37f,0.37f},1.0f},
    {259,"cb3d3f746456d00495bcb0b80fc575d8920ca9d88d566b570ae6b0667f4f2e83",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.5f,0.5f,0.5f},1.0f},
    {300,"c684ba4534c3d55a234a4aa0e3b94ffb766c969748c814ed705d03a204a48db2",{-0.302f,-1.165f,0.0f,0.0f,0.0f,0.0f,1.0f,0.26f,0.26f,0.26f},1.0f},
    {307,"fcc1abf2e027f99b025661e9b070eb7c3b8a198e9d9905672ea32123c0d3cb8d",{1.436f,0.122f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {308,"f721bfd3ddb69f4e1249d48ae177f04811471000845fb9c7220e2d9e19c8e070",{1.436f,0.122f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {309,"3edf3a15dad51056189f0eea438ea5453dc1ab797c8d6ccdca98c0fb49b4f6e8",{1.436f,0.122f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {311,"a3b95d85f9b17ed279656f979338900964ed30af5172c8b33ba72095a839ef17",{-1.579f,1.639f,0.0f,0.0f,0.0f,0.0f,1.0f,0.8f,0.8f,0.8f},1.0f},
    {313,"39c957650b167e8c998bc9c4538c5489917237818a1313bbe499b959f9fd1182",{-1.579f,1.639f,0.0f,0.0f,0.0f,0.0f,1.0f,0.8f,0.8f,0.8f},1.0f},
    {321,"370f06ac1d1a07d2adaa62cb789841dc6911492fbfcaa197f0de63c275752baf",{4.89f,-1.24f,0.0f,0.0f,0.0f,0.0f,1.0f,0.25f,0.25f,0.25f},1.0f},
    {322,"fbb9fa259c68377726c26c16f9b6a639b43bf7c489022a13cd14cd3f711bbe1a",{4.89f,-1.24f,0.0f,0.0f,0.0f,0.0f,1.0f,0.25f,0.25f,0.25f},1.0f},
    {323,"cdb8debe26cc8c9d932347288ae71d72112900728b040673f907c9ef4c11302a",{4.89f,-1.24f,0.0f,0.0f,0.0f,0.0f,1.0f,0.25f,0.25f,0.25f},1.0f},
    {327,"7d059ecdf1a46122bf3a50e351f6638b10d140ab97478c0958f5046ab9625cfb",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.55f,0.55f,0.55f},1.0f},
    {328,"18fe62cbef25a44fdb8ada4dda627cd3499ea3f757da68a692a6a49d2690e521",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.55f,0.55f,0.55f},1.0f},
    {329,"ccff9b380b497c747285519aec2d504a12bbf0f92f9b6fd762d861977afee214",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.55f,0.55f,0.55f},1.0f},
    {333,"a564696bf707cbd53666709e31de8933ebb12860a9c6b600565191c687e0fd39",{-0.19f,-3.18f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3f,0.3f,1.0f},1.0f},
    {334,"174aa19ee1634446b90a012e77a20f8ee2bd4255ab81c8ca14daeb17cb5b8214",{-0.19f,-3.18f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3f,0.3f,1.0f},1.0f},
    {335,"f7e63da227e6668b84a8a6f53a401c274b382677326befb0c761eb0306c807a0",{-0.19f,-3.18f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3f,0.3f,1.0f},1.0f},
    {336,"ecc52fd0759aaa6049a818f7c09cf6670c161925f4424696b6c7f2326f1deb7e",{0.61f,-3.78f,0.0f,0.0f,0.0f,0.0f,1.0f,0.25f,0.25f,0.8333333f},1.0f},
    {337,"8e75a6a60728b92825258e1b8a57419816cf8ae164d6d3248c6c05ef13b11d47",{0.61f,-3.78f,0.0f,0.0f,0.0f,0.0f,1.0f,0.25f,0.25f,0.8333333f},1.0f},
    {338,"8e641a6908d0bd8e69e8e1b7d2e733ec69d255f231e87beb3991552dcadef887",{0.61f,-3.78f,0.0f,0.0f,0.0f,0.0f,1.0f,0.25f,0.25f,0.8333333f},1.0f},
    {56,"1c93c82ad2c17d3b8608c803971d1ee99d950f60f562df9354bde82efd6e6777",{0.51f,-0.9f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3f,0.3f,0.3f},1.0f},
    {59,"24a72c4b012da0a6edd47f09fffe21545487bb6d7d12b75935b564fd47b5245a",{-0.302f,-1.165f,0.0f,0.0f,0.0f,0.0f,1.0f,0.26f,0.26f,0.26f},1.0f},
    {65,"7b9174dc8d7147d66f06f5501fbb6d628efddb5a1247cc048407a0fed2915b14",{4.440018f,0.85695755f,0.0f,0.0f,0.0f,0.0f,1.0f,0.35f,0.35f,0.35f},1.0f},
    {74,"fa03140f1b90b26d8a1c606c9da23e552dd65ab7943f776a6bab94c745aa910a",{1.234f,-0.336f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {120,"f9115e1d59d79c47cefa4cc9b4eee8666e9b2e1b0bca5e80e111720f95ded395",{-1.3092846f,-0.5798155f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {125,"164159f107ea95d586451c9cf68db76a761906c8b17c13590751da361d5e7056",{5.131f,0.01f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {126,"9488d96b1116765387b3b8f468431a669e8dae9ec86a9dc86b375b90a2f94d8e",{0.903f,-0.395f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {128,"5346a483babe899ee21cc1c6fd08988d583295aa64e054ad88e45f1b2b76a3e2",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {129,"d77789b82ef65bb73902d804c36ab2a8f7c2eb542fb12ed87442816334028fc0",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {253,"73889cab70ae992f8b2992fd73421b923d89db9a362c6ae9144819194d9fb39a",{0.366f,-1.343f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {257,"1a79f7bf76f392124943a2901bc08a117ed357b3c709e8bbf557bb53669af1ce",{2.28f,-1.87f,0.0f,0.0f,0.0f,0.0f,1.0f,1.3f,1.3f,1.3f},1.0f},
    {262,"23a22a8f080f8c60bb3ac18610e64b09767e9679483c36b23f4613d653801209",{5.131f,0.01f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {301,"1d71777f1108b760b6552441481ce49c5877c7af2a65c410e9278f52f92ae533",{-0.302f,-1.165f,0.0f,0.0f,0.0f,0.0f,1.0f,0.26f,0.26f,0.26f},1.0f},
    {302,"2795af13684e2fc0c9dea55428e02d1b8658af6b72260de4b1da9dafab97d460",{-0.302f,-1.165f,0.0f,0.0f,0.0f,0.0f,1.0f,0.26f,0.26f,0.26f},1.0f},
    {310,"92d82cb457365dfb39b0616b56ebe98a0c906b7e2e2a81c4f37c0a2efe4efea7",{-1.579f,1.639f,0.0f,0.0f,0.0f,0.0f,1.0f,0.8f,0.8f,0.8f},1.0f},
    {312,"6a1d560a1156708b39c780563b0e715a5e775d2b50e596ea9518d83b4584fa4b",{-1.579f,1.639f,0.0f,0.0f,0.0f,0.0f,1.0f,0.8f,0.8f,0.8f},1.0f},
    {314,"b1d70b39bce0860a1adf4757416c5d2c67e987e5f998d5516d109c1047620767",{-1.579f,1.639f,0.0f,0.0f,0.0f,0.0f,1.0f,0.8f,0.8f,0.8f},1.0f},
    {324,"b911a2902d2d5d2beb6c7124ec44b9bbdc9d2c3f584660bd97dfe4de6a7ece6c",{0.432f,-2.566f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {325,"8396d1a87936300d5dc118ba0f4296c7da0d6c813092ab1ed6dbd52484b2b665",{0.432f,-2.566f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {326,"543bf25045aadde41d55f21be2c4afcaa67a0d17c07707e752ad0fdc0c965b88",{0.432f,-2.566f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {315,"d2967465f4b97061527ad6d7772100c2ae17266de799cc250b4ccfb568de537e",{5.131f,0.01f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {316,"ebba1a2b0712325b0c92cc3590c5a2504773bd4028295ae1a3cf32d0158ccf26",{5.131f,0.01f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {317,"aed71ee407e70e9560e3b736e3ea2558eb40337ab0b123ffb2e8e1fa062309e3",{6.7375116f,-0.119158745f,0.0f,0.0f,0.0f,-0.0006022072f,0.9999998f,1.25f,1.25f,1.25f},1.0f},
    {89,"87cb5b8d31e17ccb96cc079914615e8e34ed750db3a5994b701cb0cea0c1bba5",{0.14f,-0.48f,0.0f,0.0f,0.0f,0.0f,1.0f,0.25f,0.25f,0.25f},1.0f},
    {90,"99c6ccdb14a9d396e42e202c98917db5dbfeaf57fe56bcf6f6b8af8380e2290a",{0.14f,-0.48f,0.0f,0.0f,0.0f,0.0f,1.0f,0.25f,0.25f,0.25f},1.0f},
    {121,"db029613b8960602ae049042383811a850abde9d859cea41857181c845da1ec1",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.38f,0.38f,0.38f},1.0f},
    {75,"d59f5d3ce9207a01c77b494f6a86322f7649035927ebb1e244237c460ed12a74",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {63,"d8d208b2d996b61e72d985c4f1ed1ef280cb27944bf94ecd577a824ca2b9ce27",{0.413f,-1.854f,0.0f,0.0f,0.0f,0.0f,1.0f,0.68f,0.68f,1.7435899f},1.0f},
    {67,"34709adef75c65fc8d5b9693220696b55185c2f83b48f2c4f20d2f9f5f70d153",{-2.387f,2.438f,0.0f,0.0f,0.0f,0.0f,1.0f,0.29289f,0.29289f,0.29289f},1.0f},
    {68,"c6ceeb64b5d3c5c94559b30faff15faf51ce93b12c4fd229b088e1b5609e73b0",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.2f,0.2f,0.6666666f},1.0f},
    {61,"b50f800f505bbe93bfc751782c571b508f7d0a6e1f28f2f872bbd038c1ba6639",{6.73f,0.71f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {134,"ff4f47bf63530fc9cf76d11083821384517d83f40ecf2f0a62338e94a4a20ba0",{6.73f,0.71f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {245,"3f81cc2bbbaad4410ac50d8362a4be1f50613146d6d31ea68d3ba5af4f890847",{0.074f,1.042f,0.0f,0.0f,0.0f,0.0f,1.0f,0.5f,0.5f,0.5f},1.0f},
    {236,"cdfcb7b6fd7f0b978e1e735ea0702b77cf51300d6bae428d2b958b7ea6c41380",{0.074f,1.042f,0.0f,0.0f,0.0f,0.0f,1.0f,0.5f,0.5f,0.5f},1.0f},
    {330,"2578513e2b8dbbd872c4aaa5c81e48af7362399fec8c7d6f20fa7ea2f5b016c7",{1.274f,0.887f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31941f,0.31941f,0.31941f},1.0f},
    {331,"38565124c7a8ab76e1913189866b7800524353248af5283a08d8c61d77d16464",{1.274f,0.887f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31941f,0.31941f,0.31941f},1.0f},
    {332,"13de7abfeee80c6a0a4344c4ceeba61a7863b4022714a0d08f82feca6f35eb7a",{1.274f,0.887f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31941f,0.31941f,0.31941f},1.0f},
    {132,"7d43661d8dee83bd71f27584035670deb324c46b193025189cc94a5d83674fc6",{2.386f,-1.34f,0.0f,0.0f,0.0f,0.0f,1.0f,1.2f,1.2f,1.2f},1.0f},
    {223,"0a9dfced4d3d43df3a72936c6256744a1b13df373f6e7e320db88536b541384a",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.2827066f,0.2827066f,0.2827066f},1.0f},
    {250,"26b01229c7a324b2968d91f976f1dc1fe388048657c6d2703d7009fbd592185e",{2.242f,0.924f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {69,"9211f74e1d018136382901de2df2bed9296ed56a2b4c4e120ba8899182e1d2dc",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3f,0.3f,1.0f},1.0f},
    {232,"86dade5785e8d40c10652e7619d4c50f8eb1c02afad714171b2611e6c4535765",{4.636141f,-1.9005827f,0.0f,0.0f,0.0f,0.0f,1.0f,0.36f,0.36f,0.36f},1.0f},
    {70,"707f4d80c1e5e54261ea12e73f01419a1941f9e2ad462a641644c33c3e6d3332",{4.636141f,-1.9005827f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3f,0.3f,0.3f},1.0f},
    {251,"9c03c93b590c26eab6302edd3f29bb7517ffb9cc8e5fa1c70fd5e4b3d76c1638",{4.636141f,-1.9005827f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3f,0.3f,0.3f},1.0f},
    {252,"cdd7c82b3b18203d327d6e6554a41cbff22fe59a3bdb0734322c41b54f27be0b",{4.636141f,-1.9005827f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3f,0.3f,0.3f},1.0f},
    {52,"d4dbd526b00fa3183b1ea6d63448172ef3ca2e978a9273a73cbc9321486f1df0",{5.83f,-9.18f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {54,"27c939d7aa1e87b42238b00e12ba2447277067276820b2ab6a0a1e1fe22b4b1b",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {50,"d90a5d1a1ba04ead8a070948115fea1fa96ec5a350f2b22b82394e07039b5e9d",{6.41375f,0.012499999f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {92,"ad34160463baa94d41dd7923060a441386f4e6016e732f7d659c95c7d6aac143",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3f,0.3f,0.3f},1.0f},
    {93,"6ba206a902787b430dcc8296b490e47053db9f27bf5eab85ee125c891acbb14e",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3f,0.3f,0.3f},1.0f},
    {94,"f08c6f9d8c0e6b1dceefcb14f689277e303851ac49437f6c75891bf3fce59147",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3f,0.3f,0.3f},1.0f},
    {99,"3be5412a33e3576de523af6444c1d6c42111d588762601fa112597ce61d439f4",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3f,0.3f,0.3f},1.0f},
    {76,"5b88dde0f09a3bd072216f14554cd31da035af47fb254a1704ea5f22f9c8b42a",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.38f,0.38f,0.38f},1.0f},
    {240,"26c4aaa898f9dda095c799bebc46eaceac3206eff781dff2fa04b51333aca4a9",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.38f,0.38f,0.38f},1.0f},
    {233,"d7e2e7f3678160bff79c6ca66228a3dfedac0e07b0ed1dd7de71d5f8eea04f74",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.38f,0.38f,0.38f},1.0f},
    {241,"0c23e736b255c4f8e5752a267cd8816dbe773a35fb10ea8a0c0d60fed77cfe2c",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.41f,0.41f,0.41f},1.0f},
    {71,"56c9b6ac70532617a58ba20ffa9b511c53daed1ce6e001ce716d9c3da19a820b",{5.76f,3.92f,0.0f,0.0f,0.0f,0.0f,1.0f,0.2f,0.2f,0.2f},1.0f},
    {237,"dd99a2e50364178f7620cbef690ac7372cbc1717f99d9442147c06480d09eb8d",{-1.579f,1.639f,0.0f,0.0f,0.0f,0.0f,1.0f,0.8f,0.8f,0.8f},1.0f},
    {249,"9a0222a5a3ee683c9ccc2c5d763ebd674772935f1c230423fc037d8afc4504fd",{4.64f,-0.6f,0.0f,0.0f,0.0f,0.0f,1.0f,0.5f,0.5f,0.5f},1.0f},
    {226,"acc08883c184c256e33e4ccd347e849f812aef1bf22bdcd30b0f379d5526a6f2",{6.41375f,0.012499999f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {243,"f62c37bf8315de4aaeb67416999affd6d15999acdc94ef6350b5abb8d64ae74f",{6.41375f,0.012499999f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {246,"b6e4ea41a1e24a3ffe321067a1ebdad2cb0c2fae63c41682a02eddb74a301304",{-0.04f,-0.064f,0.0f,0.0f,0.0f,0.0f,1.0f,0.7f,0.7f,0.7f},1.0f},
    {247,"7b64c8b251f587cfd5ea6bafe87a12bbc06b29ed01703336867175d21877f609",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.31f,0.31f,0.31f},1.0f},
    {255,"0b600e758ab926499d8d653b667dc854bd39baf0e1aa830af115a60a4d4d1dd6",{2.81f,-0.21f,0.0f,0.0f,0.0f,0.0f,1.0f,0.48f,0.48f,0.48f},1.0f},
    {319,"5cf9342d7a0bfd702c4fee531429fd606807b7b982db1614c85799090ba5d788",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {320,"d79ef5156fbf60796a876ec97931ab0e9e326c24f6e2162e760e435f1f7b54e6",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,1.25f,1.25f,1.25f},1.0f},
    {229,"744be27f5b34abf2f794a173b3d2b12ebfb6506ee7668cfb1fff1cbd37ca1d78",{4.636141f,-1.9005827f,0.0f,0.0f,0.0f,0.0f,1.0f,0.36f,0.36f,0.36f},1.0f},
    {230,"a781dc2467a52a86b633863bcfad04965c8a3b9a7bd9348c35dd5260f9767668",{6.73f,0.71f,0.0f,0.0f,0.0f,0.0f,1.0f,1.44f,1.44f,1.44f},1.0f},
    {231,"c4364a2bc1f575dbf5a50b73b058d7dacb3597181ce0b44770f323d574644726",{4.636141f,-1.9005827f,0.0f,0.0f,0.0f,0.0f,1.0f,0.36f,0.36f,0.36f},1.0f},
    {228,"9c7c3fea6ca948cf194091b785a3c21f7c630c2583ccfe875deb5c4dbd2eb944",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.5f,0.5f,0.5f},1.0f},
    {244,"58914d933c1e3f1f240eafd62ef687ae8b94368de65830b528996cffc706630e",{3.06f,-1.4f,0.0f,0.0f,0.0f,0.0f,1.0f,0.2f,0.2f,0.2f},1.0f},
    {73,"9a211df7daf917132eb21c0c538df30b8eefb204971c319d740253486fdfc3d0",{1.469f,0.609f,0.0f,0.0f,0.0f,0.0f,1.0f,0.24f,0.24f,0.24f},1.0f},
    {135,"c2cf4789c0e3e589689f984d88885a7ee25f80aafb0869c7aadd262e63dfe288",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.4f,0.4f,0.4f},1.0f},
    {234,"ca51dcb28683278acfca7feee26b6617ad07e58756e55d079776b7ed555bd18f",{4.915f,4.283f,0.0f,0.0f,0.0f,0.0f,1.0f,0.2f,0.2f,0.2f},1.0f},
    {235,"4923da491ac0c624f6511c6f813b6cc1e41f82db366e4e7c4e6786ce78dac664",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.38f,0.38f,0.38f},1.0f},
    {260,"13583a4d67389879527e5a1c0292a092685c7d0f2fc6bc5ae5ec5c4d1ca36116",{2.04f,0.61f,0.0f,0.0f,0.0f,0.0f,1.0f,1.5f,1.5f,1.5f},1.0f},
    {261,"1fdc056bc9fb4eaeb8edbee1b23e6aaab06be5e884de378bdddd1e919edaa39b",{2.439f,-0.691f,0.0f,0.0f,0.0f,0.0f,1.0f,0.8f,0.8f,0.8f},1.0f},
    {53,"a3f43eb45badf633b1ad89ee16fcfad092cb0e52ed1a323db85ed7e01e0f12e6",{0.074f,1.042f,0.0f,0.0f,0.0f,0.0f,1.0f,0.5f,0.5f,0.5f},1.0f},
    {339,"3e9286a9a1163f58a6a6549bf37f4c6b02900ff42e759941bc57b1bdffa1fb47",{0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0f,0.5f,0.5f,0.5f},1.0f},
    {238,"fb71ba4d05f941b197d376b32abfe9c54a4bf1d7b863940b1769a66908d6a4db",{1.51f,-13.61f,0.0f,0.0f,0.0f,0.0f,1.0f,0.3f,0.3f,1.0f},1.0f},
};
constexpr bool SourceNpcRootHashEqual41(const char* a,const char* b)
{while(*a&&*a==*b){++a;++b;}return *a==*b;}
constexpr bool SourceNpcRootPinsMatch41(std::span<const NativeNpc41Model> models,std::span<const MiasmaRootBinding41> bindings)
{
    for(const auto& model:models)
    {
        bool matched=false;
        for(const auto& binding:bindings)
            if(model.kind==binding.kind&&SourceNpcRootHashEqual41(model.modelSha,binding.modelSha256)){matched=true;break;}
        if(!matched)return false;
    }
    return true;
}
static_assert(SourceNpcRootPinsMatch41(kNativeNpc41Models,kMiasmaRootBindings41),
    "Source41 NPC visual model changed without matching independent root-collider proof");
void AdmitMiasmaRoot41(uint16_t kind,const std::filesystem::path& path,const Json& package,ZombieModel& model)
{
    const auto binding=std::find_if(std::begin(kMiasmaRootBindings41),std::end(kMiasmaRootBindings41),[&](const auto& b){return b.kind==kind;});
    if(binding==std::end(kMiasmaRootBindings41)||FindMiasmaRootShape41(kind).empty())return;
    const auto& root=package.at("nodes").at(package.at("root").get<size_t>());
    if(root.at("path")!=""||root.at("parent")!=-1)return;
    constexpr const char* components[]={"position","position","position","rotation","rotation","rotation","rotation","scale","scale","scale"};
    constexpr const char* axes[]={"x","y","z","x","y","z","w","x","y","z"};
    for(std::size_t index=0;index<10;++index)
        if(root.at(components[index]).at(axes[index]).get<float>()!=binding->currentRoot[index])return;
    FusionAssetInputStream file(path,std::ios::binary);const std::string bytes((std::istreambuf_iterator<char>(file)),{});
    if(!file||PoseGolden377::Sha256(bytes)!=binding->modelSha256)return;
    for(const auto& [name,clip]:package.at("clips").items())for(const auto& curve:clip.at("curves"))
    {
        if(binding->sourceScaleRatio!=1&&curve.at("path")==""&&curve.value("kind",std::string())=="scale")return;
        if(curve.at("path")==""&&curve.value("classID",0)==61)
        {
            // The admitted current17/221 collider curves have independently
            // compared equal to source4.1. No unproved enabled/shape property.
            const auto attribute=curve.at("attribute").get<std::string>();
            if((kind!=17&&kind!=221)||(attribute!="m_Offset.y"&&attribute!="m_Size.y"))return;
            model.miasmaAnimatedBox41=true;
        }
    }
    model.miasmaRootScale41=binding->sourceScaleRatio;
    if(model.miasmaAnimatedBox41&&!model.rootBox313)return;
    model.miasmaRootAdmitted41=true;
}

bool NativeSourceNpcBindingsDeferred41(uint16_t kind)
{const auto*p=FindNativeNpc41Model(kind);return Npc41(kind)&&p&&p->sourceBindingsDeferred;}

Json LevitationRenderPackage41(uint16_t kind,const Json& source)
{
    Json render=source;if(kind!=245&&kind!=236)return render;
    auto& curves=render.at("clips").at("shoot").at("curves");size_t removed=0;
    for(auto it=curves.begin();it!=curves.end();)
    {
        if(it->value("kind",std::string())=="float"&&it->value("path",std::string())=="Sprites/Laser"&&
           it->value("classID",0)==212&&it->value("attribute",std::string())=="m_SortingOrder")
        {it=curves.erase(it);++removed;}else ++it;
    }
    if(removed!=1)throw std::runtime_error("Levitation exact-SHA cosmetic sorting scope differs");
    return render;
}
void ValidateNpcPackage41(uint16_t kind,const std::filesystem::path& path,const Json& package)
{
    const auto* profile=FindNativeNpc41Model(kind);if(!profile)return;
    FusionAssetInputStream file(path,std::ios::binary);const std::string bytes((std::istreambuf_iterator<char>(file)),{});
    if(!Npc41(kind)||!file||PoseGolden377::Sha256(bytes)!=profile->modelSha||package.at("sourcePrefab")!=profile->prefab||
        package.value("sourceUnboundBindings",Json::array()).size()!=profile->unbound)
        throw std::runtime_error("source41 NPC complete source model differs");
    if(kind==332)
    {
        size_t trails=0;for(const auto& item:package.at("nonRenderingComponents"))if(item.at("typeId")==96)++trails;
        if(profile->unbound||!profile->cosmeticParticlesDeferred||trails!=1||package.at("nodes").size()!=29||package.at("sprites").size()!=22)
            throw std::runtime_error("Eternal332 exact source TrailRenderer cosmetic scope differs");
        return; // Own raw TrailRenderer96 retained; SpriteRenderer body and physics are sampled normally.
    }
    if(kind==236)
    {
        if(profile->unbound||!profile->sourceBindingsDeferred||!profile->cosmeticParticlesDeferred||package.at("nodes").size()!=30||package.at("sprites").size()!=23)
            throw std::runtime_error("SuperLevatation236 own source body differs");
        return; // Own model; exact fractional sorting cosmetic adapter and PS deferred.
    }
    if(kind==245)
    {
        if(profile->unbound!=19||!profile->sourceBindingsDeferred||package.at("nodes").size()!=8||package.at("sprites").size()!=6)
            throw std::runtime_error("MachineLevatation245 own source body differs");
        return; // Exact package retains shared-controller bindings absent from its own hierarchy.
    }
    if(kind==50)
    {
        // Own exact-SHA body. Its shared walk clip retains six constant
        // TRS/alpha0 curves for two absent Pole transforms. Neither target
        // is retargeted to this actor's actual Shield or gameplay collider.
        const std::set<std::string> expected={"Zombie_polevaulter_pole","Zombie_polevaulter_pole2"};
        if(!profile->sourceBindingsDeferred||profile->unbound||package.at("nodes").size()!=29||package.at("ignoredBindings").size()!=2)
            throw std::runtime_error("SnowShield50 retained cosmetic scope differs");
        for(const auto& path:package.at("ignoredBindings"))if(!expected.contains(path.get<std::string>()))
            throw std::runtime_error("SnowShield50 absent cosmetic target differs");
        for(const auto& node:package.at("nodes"))if(expected.contains(node.at("path").get<std::string>()))
            throw std::runtime_error("SnowShield50 retained target is no longer absent");
        return;
    }
    if(kind==63)
    {
        // Exact-SHA own GoldBungi body. Retain the source attack's all-zero
        // m_IsActive curve; its CRC32 target is absent from all34 prefab nodes.
        // This finite cosmetic binding remains unbound, never retargeted to45
        // or to a dynamic preview/captured plant. Gameplay and collider stay63.
        const auto& proof=package.at("sourceUnboundHierarchyProof");
        const auto& binding=package.at("sourceUnboundBindings").at(0);
        const auto& curve=package.at("clips").at("attack").at("curves").at(45);
        if(profile->unbound!=1||proof.at("transformCount")!=34||
           proof.at("sourcePrefabSha256")!="ed179a988d48ba506b9a2c9eac0e9a81689eba10bd1131564033ba1461e4c635"||
           proof.at("scripts").at(0).at("class")!="GoldBungiZombie"||binding.at("rawPathHash")!="0x7B674C5E"||
           binding.at("path")!="path_0x7B674C5E_sVrtqKN"||binding.at("clip")!="attack"||binding.at("curveIndex")!=45||
           curve.at("kind")!="float"||curve.at("attribute")!="m_IsActive"||curve.at("classID")!=1)
            throw std::runtime_error("GoldBungi63 retained cosmetic binding differs");
        for(const auto& node:proof.at("hierarchy"))if(node.at("hash")=="0x7B674C5E")
            throw std::runtime_error("GoldBungi63 retained target is no longer absent");
        for(const auto& key:curve.at("keys"))if(key.at("value").get<float>()!=0)
            throw std::runtime_error("GoldBungi63 retained inactive channel differs");
        return;
    }
    if(kind==89||kind==90)
    {
        // Source ZombieLoonNut.InitType is RET. Its six-node prefab contains
        // yuan1 only; the shared MachineNut controller's four absent Euler
        // bindings do not create yuan2/yuan3 or change the actual root collider.
        const auto& proof=package.at("sourceUnboundHierarchyProof");
        if(profile->unbound!=4||proof.at("transformCount")!=6||proof.at("scripts").at(0).at("class")!="ZombieLoonNut")
            throw std::runtime_error("Loon source hierarchy differs");
        std::set<std::pair<std::string,std::string>> missing;
        for(const auto& b:package.at("sourceUnboundBindings"))
        {const auto p=b.at("path").get<std::string>(),clip=b.at("clip").get<std::string>();
         if((p!="yuan2"&&p!="yuan3")||(clip!="idle"&&clip!="walk")||b.at("curveKind")!="euler")throw std::runtime_error("Loon absent controller target differs");missing.emplace(p,clip);}
        if(missing.size()!=4)throw std::runtime_error("Loon absent controller pair duplicated");
        return;
    }
    if(kind==260)
    {
        // Retain these six unresolved source hashes; do not retarget them to
        // another bone. The own model SHA is checked before this finite scope.
        const std::set<std::string> expected={"path_0x48D7FDE8_tvQRRwL","path_0x76877088_lvTqohH","path_0x847DFD76_mWUTpTN",
            "path_0xAF2FA95_rhVVkML","path_0xD0F07B3C_HwKtvOJ","path_0xE11861A1_LIVNmwL"};
        if(profile->unbound||!profile->sourceBindingsDeferred||!profile->cosmeticParticlesDeferred||
           package.at("nodes").size()!=99||package.at("sprites").size()!=54||package.at("ignoredBindings").size()!=expected.size())
            throw std::runtime_error("FootballBoss260 finite unresolved visual scope differs");
        for(const auto& path:package.at("ignoredBindings"))if(!expected.contains(path.get<std::string>()))
            throw std::runtime_error("FootballBoss260 unresolved source hash differs");
        return;
    }
    if(kind==231)
    {
        // Exact own SHA was checked above. This chargeBack SetActive binding
        // targets no source Transform, including after the audited startup.
        if(profile->unbound||!profile->sourceBindingsDeferred||package.at("nodes").size()!=96||package.at("sprites").size()!=86||
           package.at("ignoredBindings")!=Json::array({"path_0x8AF0465B_LisTuTL"}))
            throw std::runtime_error("HorseBoss231 finite absent binding differs");
        for(const auto& node:package.at("nodes"))if(node.at("path")=="path_0x8AF0465B_LisTuTL")
            throw std::runtime_error("HorseBoss231 retained target is no longer absent");
        return;
    }
    if(kind==75)
    {
        const auto& text=package.at("sourceCosmeticTextMesh41");
        const auto& mask=package.at("externalSpriteMasks313").at(0);
        if(text.at("schema")!=1||text.at("sourceKind")!=75||text.at("sourcePrefab")!=profile->prefab||
           text.at("gameObjectName")!="Progress"||text.at("textMeshProScript")!="Plugins/Unity.TextMeshPro.dll"||
           mask.at("sourceKind")!=75||mask.at("nodePath")!="Mask"||mask.at("builtinSprite").at("fileId")!=10905||
           package.at("nodes").size()!=44||package.at("sprites").size()!=31||package.at("ignoredBindings").size()!=3)
            throw std::runtime_error("Hypno Pickaxe75 finite visual adaptation differs");
        const std::set<std::string> expected={"Zombie_digger_head/Jalapeno_1/Jalapeno_body/Jalapeno_cheek",
            "Zombie_digger_head/Jalapeno_1/Jalapeno_body/Jalapeno_mouth","Zombie_digger_head/Jalapeno_1/Jalapeno_body/Jalapeno_stem"};
        for(const auto& path:package.at("ignoredBindings"))if(!expected.contains(path.get<std::string>()))
            throw std::runtime_error("Hypno Pickaxe75 absent child Animator target differs");
        return; // Complete exact-SHA body; Unity ignores these absent child targets.
    }
    if(FusionPickaxeUnderground41Kind(kind))
    {
        const auto& text=package.at("sourceCosmeticTextMesh41");
        const auto& mask=package.at("externalSpriteMasks313").at(0);
        if(text.at("schema")!=1||text.at("sourceKind")!=kind||text.at("sourcePrefab")!=profile->prefab||
           text.at("gameObjectName")!="Progress"||text.at("textMeshProScript")!="Plugins/Unity.TextMeshPro.dll"||
           mask.at("sourceKind")!=kind||mask.at("nodePath")!="Mask"||mask.at("builtinSprite").at("fileId")!=10905||
           package.at("nodes").size()!=(kind==319?34:35)||package.at("sprites").size()!=(kind==319?25:26)||
           !package.at("ignoredBindings").empty()||profile->unbound)
            throw std::runtime_error("Underground Pickaxe complete source body differs");
        return;
    }
    // Explicit exact-hash models preserve the source curves; Unity ignores absent paths.
    if(profile->sourceBindingsDeferred)return;
    if(FusionSourcePickaxe41Kind(kind))
    {
        const auto& text=package.at("sourceCosmeticTextMesh41");
        if(text.at("schema")!=1||text.at("sourceKind")!=kind||text.at("sourcePrefab")!=profile->prefab||text.at("gameObjectName")!="Progress"||
           text.at("textMeshProScript")!="Plugins/Unity.TextMeshPro.dll"||profile->unbound!=1)
            throw std::runtime_error("Pickaxe finite cosmetic TextMesh scope differs");
        for(const auto& b:package.at("sourceUnboundBindings"))
            if(b.at("path")!="Zombie_digger_dig0"||b.at("clip")!="walk")throw std::runtime_error("Pickaxe missing path differs");
        return;
    }
    if(profile->unbound&&FusionSourceTimedBlast41Kind(kind))
    {
        const auto& audit=package.at("sourceUnboundHierarchyProof").at("startupHierarchyAudit").at("audit");
        if(audit.at("schema")!=2||audit.at("sourceKind")!=kind||audit.at("sourcePrefab")!=profile->prefab)throw std::runtime_error("Timed blast finite missing path proof differs");
        for(const auto& b:package.at("sourceUnboundBindings"))
        {const auto p=b.at("path").get<std::string>();
         if(kind==120?(p!="Zombie_head/head/DoomShroom_head2"&&p!="Zombie_head/head/DoomShroom_head3"&&p!="Zombie_tie"):
           (p!="Zombie_body/FlagHand"&&p!="Zombie_hair"&&p!="Zombie_jaw"&&p!="Zombie_head/Jalapeno/Jalapeno_body/Jalapeno_cheek"&&p!="Zombie_head/Jalapeno/Jalapeno_body/Jalapeno_mouth"&&p!="Zombie_head/Jalapeno/Jalapeno_body/Jalapeno_stem"))throw std::runtime_error("Unreviewed timed blast missing path");}
        return;
    }
    if(profile->unbound&&FusionSourceIceZombie41Kind(kind))
    {
        const auto& proof=package.at("sourceUnboundHierarchyProof").at("startupHierarchyAudit").at("audit");
        if(profile->unbound!=12||proof.at("schema")!=2||proof.at("sourceKind")!=kind||proof.at("runtimeClass")!="IceZombie"||proof.at("sourcePrefab")!=profile->prefab)
            throw std::runtime_error("IceZombie retained absent jaw scope differs");
        for(const auto& b:package.at("sourceUnboundBindings"))if(b.at("path")!="Zombie_jaw")throw std::runtime_error("unreviewed IceZombie missing path");
        return;
    }
    if(profile->unbound&&(kind==304||kind==305))
    {
        const auto& proof=package.at("sourceUnboundHierarchyProof").at("startupHierarchyAudit").at("audit");
        if(profile->unbound!=3||proof.at("schema")!=2||proof.at("sourceKind")!=kind||proof.at("runtimeClass")!=(kind==304?"BlackFootballZombie_b":"BlackFootballZombie_c")||proof.at("sourcePrefab")!=profile->prefab)
            throw std::runtime_error("BlackFootball retained absent jaw scope differs");
        for(const auto& b:package.at("sourceUnboundBindings"))if(b.at("path")!="Zombie_jaw"||b.at("clip")!="die")
            throw std::runtime_error("unreviewed BlackFootball missing path");
        return;
    }
    if(profile->unbound&&kind==81)
    {
        const auto& proof=package.at("sourceUnboundHierarchyProof").at("startupHierarchyAudit").at("audit");
        if(proof.at("schema")!=2||proof.at("sourceKind")!=81||proof.at("runtimeClass")!="CoachPaper"||proof.at("sourcePrefab")!=profile->prefab)
            throw std::runtime_error("Coach retained missing-curve scope differs");
        for(const auto& b:package.at("sourceUnboundBindings"))
        {const auto path=b.at("path").get<std::string>();
         if(path!="Zombie_paper_leftarm_upper2"&&path!="Zombie_paper_paper2"&&path!="Zombie_paper_paper3")throw std::runtime_error("unreviewed Coach missing path");}
        return;
    }
    if(profile->unbound)
    {
        const auto& proof=package.at("sourceUnboundHierarchyProof").at("startupHierarchyAudit").at("audit");
        if(proof.at("schema")!=2||proof.at("sourceKind")!=kind||proof.at("sourcePrefab")!=profile->prefab||
            (FusionDayZombie273Doll(kind)?(profile->unbound!=353||proof.at("runtimeClass")!="DollZombie"):FusionDayZombie273NutArmor(kind)?(proof.at("runtimeClass")!=(kind==103?"WallNutZombie":kind==106?"BucketNutZ":"CherryNutZ")||proof.at("source41SnowStartup").at("sourceNut3").at("constructorTailBytes")!="33d2e9899c0200"):package.at("sourceUnboundBindings").at(0).at("path")!="Zombie_body/FlagHand"))
            throw std::runtime_error("source41 NPC shared startup proof differs");
    }
}

void ValidateSnowPackage41(uint16_t kind,const std::filesystem::path& path,const Json& package)
{
    if(!SnowKind41(kind))return;
    const char* expected=kind==55?"900d0b954ca8380e4d8907d7a33da90af604d2f1555755ac625cf335c7621c09":kind==84?"08d830774423ae7c9d4c9e399d5f1a2eb77e7705b2d6d0053b351a787785742a":"3826c4faf26d52aa0d312e902f752263cf206410798b15fcc3c2ea4fad9c3dc3";
    FusionAssetInputStream file(path,std::ios::binary);const std::string bytes((std::istreambuf_iterator<char>(file)),{});
    const auto& audit=package.at("sourceUnboundHierarchyProof").at("startupHierarchyAudit").at("audit");
    if(!FusionUsesSource41Zombie(kind)||!file||PoseGolden377::Sha256(bytes)!=expected||package.at("sourcePrefab")!=SnowPrefab41(kind)||
        audit.at("schema")!=2||audit.at("sourceKind")!=kind||audit.at("sourcePrefab")!=package.at("sourcePrefab")||
        audit.at("source41SnowStartup").at("profile")!="source41-Snow3-fixed-health-ui-and-data-only-classification"||
        package.at("sourceUnboundBindings").size()!=1||package.at("sourceUnboundBindings").at(0).at("path")!="Zombie_body/FlagHand")
        throw std::runtime_error("source41 Snow complete model/startup identity differs");
}

struct ZombiePreviewModel
{
    std::unique_ptr<Sexy::MemoryImage> stormBall33941;
    std::vector<std::string> spritePaths41;
    FusionAnimation animation;
    FusionAnimationDrawOptions options;
    std::array<float,4> bounds{};
    std::string state;
};

const char* PresentationState(const ZombieModel& model,const char* source)
{
    if(!source)return nullptr;
    const auto alias=model.stateAliases.find(source);
    if(alias!=model.stateAliases.end())return alias->second.c_str();
    return model.durations.contains(source)?source:nullptr;
}

void IndependentAnimators273(const Json& package,ZombieModel& model)
{
    if(!package.contains("sourceAnimators"))return;
    const auto& states=package.at("controller").at("states");const auto& layers=package.at("controller").at("layers");
    std::set<std::string> paths;for(const auto& node:package.at("nodes"))paths.insert(node.at("path").get<std::string>());
    std::set<int> usedLayers;int primary=0;
    for(const auto& animator:package.at("sourceAnimators"))
    {
        if(!paths.contains(animator.at("path").get<std::string>()))throw std::runtime_error("missing independent Animator root");
        const bool main=animator.at("primary").get<bool>();if(main)++primary;
        bool first=true;
        for(const auto& rawLayer:animator.at("layers"))
        {
            const int layer=rawLayer.get<int>();
            if(layer<0||layer>=int(layers.size())||!usedLayers.insert(layer).second)
                throw std::runtime_error("ambiguous independent Animator layer");
            const auto& sourceLayer=layers.at(layer);const bool effective=first||sourceLayer.at("defaultWeight").get<float>()>0;first=false;
            if(main||!animator.at("enabled").get<bool>()||!effective)continue;
            const int64_t id=sourceLayer.at("defaultState").get<int64_t>();if(!id)continue;
            const auto state=std::find_if(states.begin(),states.end(),[&](const Json& s){return s.at("id")==id;});
            if(state==states.end()||state->at("sourceAnimatorFileId")!=animator.at("fileId"))
                throw std::runtime_error("independent Animator default state identity differs");
            if(state->at("clip").is_null())continue;
            const auto& clip=package.at("clips").at(state->at("clip").get<std::string>());
            // Existing extraStates has a separate elapsed value/layer, but no
            // independent parameter/transition machine. Admit only an inert
            // source default, retaining every other source state for later use.
            for(const auto& curve:clip.at("curves"))if(paths.contains(curve.at("path").get<std::string>()))
                throw std::runtime_error("independent Animator default has effective bindings; clock contract required");
            if(!clip.at("events").empty())throw std::runtime_error("independent Animator default has unimplemented events");
            model.options.extraStates.push_back({state->at("name").get<std::string>(),0.0f,layer});
        }
    }
    if(primary!=1||usedLayers.size()!=layers.size())throw std::runtime_error("incomplete independent Animator layer ownership");
}

std::string ExtraSprite(const Json& package,const char* path)
{
    const std::string guid = package.at("extraSpriteGuids").at(path).get<std::string>();
    if (guid.empty() || !package.at("spriteVariants").contains(guid))
        throw std::runtime_error(std::string("missing source Zombie replacement sprite: ")+path);
    return guid;
}


void Fields351(uint16_t kind,ZombieModel& model)
{
    switch(kind)
    {
    case 76:
        model.fields351["changeSprites"]={"Zombie_gargantuar_body1/Zombie_gargantuar_body1_1","Zombie_gargantuar_head/Zombie_gargantuar_head_1","Zombie_gargantuar_outerarm_lower"};
        model.fields351["weapons"]={"Zombie_gargantuar_body1/Zombie_gargantuar_body1_1/Weapons/1_1","Zombie_gargantuar_body1/Zombie_gargantuar_body1_1/Weapons/2_1","Zombie_gargantuar_body1/Zombie_gargantuar_body1_1/Weapons/3_1","Zombie_gargantuar_body1/Zombie_gargantuar_body1_1/Weapons/4","Zombie_gargantuar_body1/Zombie_gargantuar_body1_1/Weapons/5","Zombie_gargantuar_body1/Zombie_gargantuar_body1_1/Weapons/6","Zombie_gargantuar_body1/Zombie_gargantuar_body1_1/Weapons/7"};
        break;
    case 233:
        model.fields351["armedBodyFirst"]={"Zombie_gargantuar_body1"};
        model.fields351["theFirstArmor"]={"Zombie_gargantuar_head/SuperGargantuar_helmet"};
        model.fields351["head"]={"Zombie_gargantuar_head"};
        model.fields351["helmet"]={"Zombie_gargantuar_head/SuperGargantuar_helmet"};
        break;
    case 240:
        model.fields351["changeSprites"]={"Zombie_gargantuar_body1/Zombie_gargantuar_body1_1","Zombie_gargantuar_head/head","Zombie_gargantuar_outerarm_lower"};
        model.fields351["weapons"]={"Zombie_gargantuar_body1/Zombie_gargantuar_body1_1/Weapons/1_1","Zombie_gargantuar_body1/Zombie_gargantuar_body1_1/Weapons/2_1","Zombie_gargantuar_body1/Zombie_gargantuar_body1_1/Weapons/3_1","Zombie_gargantuar_body1/Zombie_gargantuar_body1_1/Weapons/4","Zombie_gargantuar_body1/Zombie_gargantuar_body1_1/Weapons/5","Zombie_gargantuar_body1/Zombie_gargantuar_body1_1/Weapons/6","Zombie_gargantuar_body1/Zombie_gargantuar_body1_1/Weapons/7"};
        break;
    case 241:
        model.fields351["changeSprites"]={"Zombie_gargantuar_outerarm_lower","Zombie_gargantuar_outerleg_foot","Zombie_gargantuar_outerarm_upper/Zombie_gargantuar_outerarm_upper_1","Zombie_gargantuar_body1"};
        model.fields351["theFirstArmor"]={"Zombie_gargantuar_head/SuperGargantuar_helmet"};
        break;
    case 71:model.fields351["changeSprites"]={"body2_inwater/head"};break;
    case 237:model.fields351["changeSprites"]={"body/1_1"};break;
    case 249:model.fields351["angrySprites"]={"front/ms1L/Wbody1A/Wbody1B","front/front_b","front/head2A/head2B","front/tailA/tailB","front/tailA/body/Head/hatA/hatB","front/tailA/body/Head/GatlingPea_head","front/tailA/body/Head/GatlingPea_mouth/GatlingPea_mouth","front/tailA/body/Head/glasses/glasses","front/tailA/body/Head/GatlingPea_barrel_4/4","front/tailA/body/Head/GatlingPea_barrel_3/3","front/tailA/body/Head/GatlingPea_barrel_2/2","front/tailA/body/Head/GatlingPea_barrel_1/GatlingPea_barrel","front/tailA/body/Head/GatlingPea_mouth_overlay/GatlingPea_mouth_overlay","front/tailA/tail2B"};model.fields351["normalSprites"]={"front/ms1L/Wbody1A","front","front/head2A","front/tailA","front/tailA/body/Head/hatA","front/tailA/body/Head","front/tailA/body/Head/GatlingPea_mouth","front/tailA/body/Head/GatlingPea_barrel_1","front/tailA/body/Head/GatlingPea_barrel_2","front/tailA/body/Head/GatlingPea_barrel_3","front/tailA/body/Head/GatlingPea_barrel_4","front/tailA/body/Head/glasses","front/tailA/body/Head/GatlingPea_mouth_overlay","front/tailA/tail2A"};break;
    case 226:model.fields351["changeSprites"]={"Zombie_head"};model.fields351["theSecondArmor"]={"Zombie_innerarm_hand/shield"};model.fields351["legionLoseDoors"]={"LoseDoor"};break;
    case 243:model.fields351["changeSprites"]={"Zombie_head"};model.fields351["theSecondArmor"]={"Zombie_innerarm_hand/shield"};model.fields351["legionLoseDoors"]={"LoseDoor"};break;
    case 246:model.fields351["theFirstArmor"]={"head"};break;
    case 247:break;
    case 255:model.fields351["changeSprites"]={"Zombie_bobsled1"};model.fields351["pos"]={"GatlingBlackFootball","GatlingBlackFootball_1","GatlingBlackFootball_2","GatlingBlackFootball_3"};break;
    case 229:model.fields351["changeSprites"]={"Zombie/GatlingPea_head/t1","Zombie/GatlingPea_head/t2","Zombie/GatlingPea_head/GatlingPea_helmet","Zombie/Zombie_football_rightarm_hand/flagrod/flag","Horse/head/head3","Horse/head/head2","Horse/head/head"};break;
    case 230:model.fields351["theFirstArmor"]={"Zombie_football_head/HeadPos/GatlingPea_head/GatlingPea_helmet"};break;
    case 231:model.fields351["changeSprites"]={"Zombie/GatlingPea_head/t1","Zombie/GatlingPea_head/t2","Zombie/GatlingPea_head/GatlingPea_helmet","Zombie/Zombie_football_rightarm_hand/flagrod/Flag/flag","Horse/body/g","Horse/body/body/armed","Horse/head/head3","Horse/head/head2","Horse/head/head"};break;
    case 228:model.fields351["changeSprites"]={"hand2","handice2","hand1","handice1","Q","fur0","head","Fur3","hat2","body0","skirt","back"};model.fields351["shoots"]={"Weapons/Q_1","Weapons/Q_2","Weapons/Q_3","Weapons/Q_4"};break;
    case 244:model.fields351["changeSprites"]={"Sword/sword"};model.fields351["center1"]={"SwordCenter"};break;
    case 234:model.fields351["changeSprites"]={"Imp/Zombie_imp_head/h_1","Machine/e1","Machine/h","Machine/e","Machine/e_1","Machine/b","Machine/c"};break;
    case 260:model.fields351["changeSprites"]={"Zombie_football_head/head"};break;
    case 261:model.fields351["changeSprites"]={"cartop1","back","HAT","Zombie_zamboni_2_damage1_2","hand","3_2","Credits_speaker \u62f7\u8d1d_2","Credits_speaker_1","4_2"};break;
    case 105:model.fields351["theFirstArmor"]={"Zombie_head/headcone"};break;
    case 110:model.fields351["theFirstArmor"]={"Zombie_head/headcone"};break;
    case 215:model.fields351["theFirstArmor"]={"Zombie_head/headcone"};break;
    case 339:model.fields351["changeSprites"]={"Head","Zombie_polevaulter_body/Zombie_polevaulter_outerarm_upper/Zombie_polevaulter_outerarm_upper2"};break;
    case 53:model.fields351["changeSprites"]={"Sprites/top","Sprites/top","Sprites/back"};break;
    case 238:model.fields351["changeSprites"]={"tophair/G2","tophair/1","tophair/G1"};break;
    case 55:model.fields351["theFirstArmor"]={"Zombie_head/Ice"};break;
    case 85:model.fields351["theFirstArmor"]={"Zombie_head/Ice"};model.fields351["innerIce"]={"Zombie_head/Ice"};model.fields351["outterIce"]={"Zombie_head/Ice_upper"};break;
    case 44:
        model.fields351["ballPosition"]={"Zombie_boss_jaw"};
        model.fields351["spawnPosition"]={"Zombie_boss_outerarm_finger1_2"};
        model.fields351["eye"]={"Zombie_boss_eyeglow"};
        model.fields351["head"]={"Zombie_boss_head"};
        model.fields351["thumb"]={"Zombie_boss_outerarm_thumb2"};
        model.fields351["jaw"]={"Zombie_boss_jaw"};
        model.fields351["hand"]={"Zombie_boss_outerarm_hand"};
        model.fields351["foot_inner"]={"Zombie_boss_foot_1"};
        model.fields351["foot_outter"]={"Zombie_boss_foot"};
        model.fields351["eyes"]={"Zombie_boss_eyeglow"};
        model.fields351["animRV"]={"BossRv"};
        break;
    case 46:
        model.fields351["ballPosition"]={"Zombie_boss_jaw"};
        model.fields351["spawnPosition"]={"Zombie_boss_outerarm_finger1_2"};
        model.fields351["eye"]={"Zombie_boss_eyeglow"};
        model.fields351["head"]={"Zombie_boss_head"};
        model.fields351["thumb"]={"Zombie_boss_outerarm_thumb2"};
        model.fields351["jaw"]={"Zombie_boss_jaw"};
        model.fields351["hand"]={"Zombie_boss_outerarm_hand"};
        model.fields351["foot_inner"]={"Zombie_boss_foot_1"};
        model.fields351["foot_outter"]={"Zombie_boss_foot"};
        model.fields351["eyes"]={"Zombie_boss_eyeglow"};
        model.fields351["animRV"]={"BossRv"};
        break;


    case 92:case 93:case 94:case 99:
        model.fields351["iceInner"]={"head/Ice"};model.fields351["iceUpper"]={"head/Ice_upper"};
        if(kind==93)model.fields351["theSecondArmor"]={"shield"};
        if(kind==94){model.fields351["h1"]={"shieldhand/innter0"};model.fields351["h2"]={"shieldhand2/outter0"};}
        if(kind==99)model.fields351["red"]={"head/redhead"};break;
    case 223:model.fields351["changeSprites"]={"Head/Zombie_glasses","Head/GatlingPea_helmet"};model.fields351["theSecondArmor"]={"book1"};break;
    case 245:model.fields351["changeSprites"]={"Sprites/1"};break;
    case 236:model.fields351["changeSprites"]={"Sprites/top","Sprites/glass","Sprites/back"};model.fields351["shoot"]={"Sprites/Laser"};break;
    case 70:model.fields351["theSecondArmor"]={"Horse/head/Armor"};model.fields351["changeSprites"]={"Zombie/GatlingPea_head/s","Zombie/GatlingPea_head/GatlingPea_helmet"};break;
    case 251:model.fields351["theSecondArmor"]={"Horse/head/Armor"};break;
    case 252:model.fields351["theSecondArmor"]={"Horse/head/Armor"};break;
    case 250:model.fields351["theFirstArmor"]={"Zombie_balloon_head/head/UltimatePortalNut_body"};break;
    case 52:model.fields351["theSecondArmor"]={"Zombie_screendoor1"};break;
    case 50:model.fields351["theSecondArmor"]={"Shield"};break; // Actual prefab-local GameObject1634108722742392.
    case 61:model.fields351["theFirstArmor"]={"Zombie_football_head/Zombie_football_helmet"};break;
    case 134:model.fields351["theFirstArmor"]={"Zombie_football_head/head"};break;
    case 202:
        model.fields351["theFirstArmor"]={"Zombie_head/head1"};
        break;
    case 204:
        model.fields351["theFirstArmor"]={"Zombie_football_head"};
        break;
    case 218:
        model.fields351["theFirstArmor"]={"Naodai"};
        model.fields351["w"]={"з»„ 4 ж‹·иґќ"};
        break;
    case 220:
        model.fields351["theFirstArmor"]={"Zombie_football_head/head"};
        model.fields351["flags"]={"Zombie_football_upperbody/Zombie_football_upperbody/flag1/1_1","Zombie_football_upperbody/Zombie_football_upperbody/flag2/2_1","Zombie_football_upperbody/Zombie_football_upperbody/flag3/3_1"};
        break;
    case 221:
        model.fields351["changeSprites"]={"bodytop","body","bLS","Fei yi 1","Fei yi 2","Fei yi 3","K_2","zhong bu shen ti bone/Paoguanguge/eye0","sbjiyu","guanzi","front","head"};
        break;
    case 224:
        model.fields351["changeSprites"]={"ZombieHead","ZombieHead/hairfront","ZombieHead/hairmid","ZombieHead/hairmid/yellowball3-A","ZombieHead/hairmid/yellowball4-A","ZombieHead/hairmid/yellowball5-A","ZombieHead/hairmid/yellowball1","ZombieHead/hairmid/yellowball2-A","ZombieHead/leafbunch2_2/hairback1","ZombieHead/leafbunch2_2/hairback2","ZombieHead/leafbunch2_2/hairback3","ZombieHead/leafbunch2_2/hairback4","ZombieHead/eye-A","LeftArmLower","LeftArmLower/armleft1top","LeftArmUpper","body","body/color1","body/color2","body/color5","body/color6","body/color7","RightArm/RightArm/rightarm1top","RightArm/RightArm/hand1"};
        break;
    case 48:
        model.fields351["theFirstArmor"]={"Zombie_yeti_head/head1"};
        break;
    case 114:
        model.fields351["theFirstArmor"]={"Zombie_head/Bucket"};
        model.fields351["theSecondArmor"]={"Zombie_screendoor1"};
        model.fields351["doorHands"]={"Zombie_outerarm_screendoor","Zombie_innerarm_screendoor_hand","Zombie_innerarm_screendoor"};
        break;
    case 118:
        model.fields351["theFirstArmor"]={"Zombie_football_head/HeadPos/GatlingPea_head/GatlingPea_helmet"};
        break;
    case 214:
        model.fields351["head1"]={"Zombie_dolphinrider_head/Pos"};
        model.fields351["head2"]={"Zombie_dolphinrider_head/head2"};
        break;
    case 216:
        model.fields351["theFirstArmor"]={"Zombie_catapult_driver_head"};
        model.fields351["weapons"]={"1","2","3","4","5","6","7"};
        model.fields351["weapons2"]={"1_2","2_2","3_2","4_2","5_2","6_2","7_2","1_3","2_3","3_3","4_3","5_3","6_3","7_3"};
        model.fields351["damaged"]={"back2_1","Zombie_catapult_basket_overlay1_1","back2","Zombie_catapult_basket_overlay1","Zombie_catapult_siding"};
        break;
    }
    for(const auto& [field,nodes]:model.fields351)for(const auto& node:nodes)
        if(!model.nodePaths316.contains(node))throw std::runtime_error("source351 serialized field target missing: "+field+"/"+node);
    const auto armor=model.fields351.find("theFirstArmor");
    if(armor!=model.fields351.end())
    {if(armor->second.size()!=1)throw std::runtime_error("source351 first armor identity differs");model.conePath=armor->second.front();}
}

void SmallMetadata41(const Json& package,ZombieModel& model,uint16_t kind)
{
    // Native PS leases have static baked size/shape. Refuse before changing
    // health/facts until their real dynamic scaling-mode adapter is admitted.
    const auto* profile=FindNativeNpc41Model(kind);
    const int fleetPairs=kind==226||kind==243?3:kind==246?4:0;
    const bool fleetCosmetic=fleetPairs&&Npc41(kind)&&profile->cosmeticParticlesDeferred&&profile->unbound==0&&
        ((kind==226&&std::string(profile->modelSha)=="acc08883c184c256e33e4ccd347e849f812aef1bf22bdcd30b0f379d5526a6f2")||(kind==243&&std::string(profile->modelSha)=="f62c37bf8315de4aaeb67416999affd6d15999acdc94ef6350b5abb8d64ae74f")||(kind==246&&std::string(profile->modelSha)=="b6e4ea41a1e24a3ffe321067a1ebdad2cb0c2fae63c41682a02eddb74a301304"))&&
        package.at("ignoredBindings").empty()&&package.at("deferredComponents")==Json::array({198,199})&&
        std::count_if(package.at("nonRenderingComponents").begin(),package.at("nonRenderingComponents").end(),[](const Json&c){return c.at("typeId")==198;})==fleetPairs&&
        std::count_if(package.at("nonRenderingComponents").begin(),package.at("nonRenderingComponents").end(),[](const Json&c){return c.at("typeId")==199;})==fleetPairs;
    const bool gargCosmetic=(kind==233||kind==241)&&Npc41(kind)&&profile->cosmeticParticlesDeferred&&profile->unbound==0&&
        std::string(profile->modelSha)==(kind==233?"d7e2e7f3678160bff79c6ca66228a3dfedac0e07b0ed1dd7de71d5f8eea04f74":"0c23e736b255c4f8e5752a267cd8816dbe773a35fb10ea8a0c0d60fed77cfe2c")&&
        package.at("ignoredBindings").empty()&&package.at("deferredComponents")==Json::array({198,199})&&
        std::count_if(package.at("nonRenderingComponents").begin(),package.at("nonRenderingComponents").end(),[](const Json&c){return c.at("typeId")==198;})==1&&
        std::count_if(package.at("nonRenderingComponents").begin(),package.at("nonRenderingComponents").end(),[](const Json&c){return c.at("typeId")==199;})==1;
    const bool horseCosmetic=(kind==228||kind==229||kind==230||kind==231)&&Npc41(kind)&&profile->cosmeticParticlesDeferred&&profile->unbound==0&&
        std::string(profile->modelSha)==(kind==228?"9c7c3fea6ca948cf194091b785a3c21f7c630c2583ccfe875deb5c4dbd2eb944":kind==230?"a781dc2467a52a86b633863bcfad04965c8a3b9a7bd9348c35dd5260f9767668":kind==229?"744be27f5b34abf2f794a173b3d2b12ebfb6506ee7668cfb1fff1cbd37ca1d78":"c4364a2bc1f575dbf5a50b73b058d7dacb3597181ce0b44770f323d574644726")&&
        package.at("deferredComponents")==Json::array({198,199});
    for(const auto& c:package.at("nonRenderingComponents"))if(c.at("typeId")==198&&!gargCosmetic&&!fleetCosmetic&&!horseCosmetic)return;
    const auto shadow=package.at("anchors").at("shadow").at("path").get<std::string>();
    bool direct=false;
    for(const auto& node:package.at("nodes"))if(node.at("path")==shadow)direct=node.at("parent")==package.at("root");
    if(!direct)return;
    for(const auto& clip:package.at("clips"))for(const auto& curve:clip.at("curves"))
    {
        const auto path=curve.at("path").get<std::string>(),kind=curve.at("kind").get<std::string>();
        if((path.empty()&&(kind=="scale"||kind=="euler"||kind=="rotation"))||
            (path==shadow&&kind=="position"))return;
    }
    model.smallProjection41=true;
}
std::unique_ptr<ZombieModel> LoadCohort316(Board* board,uint16_t kind,const std::filesystem::path& path,const Json& package)
{
    ColdStages377 stages377(kind,"cohort");
    const auto* expectedPrefab=Npc41(kind)?FindNativeNpc41Model(kind)->prefab:CohortPrefab316(kind);
    if(package.at("sourcePrefab")!=expectedPrefab)throw std::runtime_error("source313 prefab identity differs");
    auto model=std::make_unique<ZombieModel>();
    const auto& shadow=package.at("anchors").at("shadow");
    if(!shadow.at("relativeToRuntimeRoot").get<bool>())throw std::runtime_error("source313 Shadow is not root relative");
    model->shadowX=shadow.at("x").get<float>();model->shadowY=shadow.at("y").get<float>();
    if(!std::isfinite(model->shadowX)||!std::isfinite(model->shadowY))throw std::runtime_error("source313 invalid Shadow");
    const auto shadowPath=shadow.at("path").get<std::string>();bool foundShadow=false;
    std::map<std::string,size_t,std::less<>> pathCounts;
    for(const auto& node:package.at("nodes"))++pathCounts[node.at("path").get<std::string>()];
    const auto indexedNode=[](size_t index){return "@node:"+std::to_string(index);};
    const auto nodeReference=[&](size_t index)
    {
        const auto nodePath=package.at("nodes").at(index).at("path").get<std::string>();
        return pathCounts.at(nodePath)==1?nodePath:indexedNode(index);
    };
    size_t sourceNodeIndex=0;
    for(const auto& node:package.at("nodes"))
    {
        const auto nodePath=node.at("path").get<std::string>();const auto tag=node.value("tag",std::string());
        model->nodePaths316.insert(nodePath);
        if(nodePath==shadowPath)foundShadow=true;
        if(node.at("parent")==0)model->rootChildren.push_back("@node:"+std::to_string(sourceNodeIndex));
        ++sourceNodeIndex;
        if(tag=="ZombieHead")model->headPaths.push_back(nodePath);
        if(tag=="ZombieHand")model->handPaths.push_back(nodePath);
        if(tag=="ZombieArmUpper")model->upperArmPaths.push_back(nodePath);
        const int parent=node.at("parent").get<int>();
        if(parent>=0)
        {
            const auto parentPath=package.at("nodes").at(parent).at("path").get<std::string>();
            const auto child=nodeReference(sourceNodeIndex-1);
            // Source GetChild(n) identifies an imported node, including genuine
            // siblings with equal names. Plain-path aliases remain unique only.
            model->child316.try_emplace(indexedNode(parent),child);
            model->children316[indexedNode(parent)].push_back(child);
            if(pathCounts.at(parentPath)==1)
            {model->child316.try_emplace(parentPath,child);model->children316[parentPath].push_back(child);}
        }
    }
    for(const auto& sprite:package.at("sprites"))
    {
        const auto index=sprite.at("node").get<size_t>();
        const auto node=package.at("nodes").at(index).at("path").get<std::string>();
        const auto guid=sprite.at("guid").is_null()?std::string():sprite.at("guid").get<std::string>();
        model->spriteNodes316.push_back(nodeReference(index));
        if(!model->sprite316.emplace(indexedNode(index),guid).second)
            throw std::runtime_error("source313 ambiguous node SpriteRenderer");
        if(pathCounts.at(node)==1)model->sprite316.emplace(node,guid);
    }
    if(!foundShadow)throw std::runtime_error("source313 missing Shadow");
    Fields351(kind,*model);
    if(kind==29)model->conePath="Zombie_balloon_head/ironNut1";
    if(kind==43||kind==212)model->conePath="Zombie_gargantuar_head/SuperGargantuar_helmet";
    model->options.hiddenNodePaths.push_back(shadowPath);
    for(auto it=package.at("extraSpriteGuids").begin();it!=package.at("extraSpriteGuids").end();++it)
        model->extras316.emplace(it.key(),ExtraSprite(package,it.key().c_str()));
    const auto requireExtra=[&](const char* asset)
    {if(!model->extras316.contains(asset))throw std::runtime_error(std::string("source313 missing genuine runtime replacement: ")+asset);};
    switch(kind)
    {
    case 201:requireExtra("Resources/Zombies/InTravel/JacksonDriver/damage1.asset");requireExtra("Resources/Zombies/InTravel/JacksonDriver/Zombie_zamboni_2_damage1.asset");requireExtra("Resources/Zombies/InTravel/JacksonDriver/damage2.asset");requireExtra("Resources/Zombies/InTravel/JacksonDriver/Zombie_zamboni_2_damage2.asset");requireExtra("Resources/zombies/image/reanim/Zombie_outerarm_upper2.asset");break;
    case 105:case 110:case 215:requireExtra("Resources/zombies/image/reanim/Zombie_outerarm_upper2.asset");break;
    case 133:case 115:case 116:case 117:requireExtra("Resources/zombies/image/reanim/Zombie_outerarm_upper2.asset");break;
    case 75:case 239:case 49:requireExtra("Resources/zombies/image/reanim/Zombie_outerarm_upper2.asset");break;
    case 114:
        requireExtra("Resources/Zombies/Image/reanim/Zombie_outerarm_upper2.asset");
        requireExtra("Resources/Zombies/Image/reanim/Zombie_bucket2.asset");requireExtra("Resources/Zombies/Image/reanim/Zombie_bucket3.asset");
        requireExtra("Resources/Zombies/Door/Zombie_screendoor2.asset");requireExtra("Resources/Zombies/Door/Zombie_screendoor3.asset");break;
    case 118:requireExtra("Resources/Zombies/Image/reanim/Zombie_outerarm_upper2.asset");break;
    case 119:requireExtra("Resources/Zombies/BalloonZombie/upperarm2.asset");break;
    case 202:requireExtra("Resources/zombies/zombie_drown/losearm.asset");
        requireExtra("Resources/zombies/zombie_football/tallnutfootballz/tnf2.asset");requireExtra("Resources/zombies/zombie_football/tallnutfootballz/tnf3.asset");break;
    case 204:requireExtra("Resources/zombies/intravel/blackfootball/head1.asset");requireExtra("Resources/zombies/intravel/blackfootball/head2.asset");break;
    case 16:requireExtra("Resources/zombies/zombie_driver/Zombie_zamboni_1_damage1.asset");
        requireExtra("Resources/zombies/zombie_driver/Zombie_zamboni_1_damage2.asset");requireExtra("Resources/zombies/zombie_driver/Zombie_zamboni_2_damage2.asset");break;
    case 17:requireExtra("Resources/zombies/zombie_snorkle/Zombie_snorkle_outerarm_upper2.asset");break;
    case 19:requireExtra("Resources/zombies/zombie_dolphinrider/Zombie_dolphinrider_outerarm_upper2.asset");break;
    case 20:requireExtra("Resources/zombies/zombie_drown/losearm.asset");break;
    case 113:case 214:case 27:requireExtra("Resources/zombies/zombie_dolphinrider/snowdolphinrider/arm.asset");break;
    case 25:case 29:requireExtra("Resources/zombies/balloonzombie/upperarm2.asset");
        if(kind==29){requireExtra("Resources/zombies/plantzombie/ironNut2.asset");requireExtra("Resources/zombies/plantzombie/ironNut3.asset");}break;
    case 43:case 212:requireExtra("Resources/zombies/jackbox/superjackboxzombie/SuperJackbox_cone2.asset");
        requireExtra("Resources/zombies/jackbox/superjackboxzombie/SuperJackbox_cone3.asset");break;
    case 28:requireExtra("Resources/zombies/zombie_digger/Zombie_digger_outerarm_upper2.asset");break;
    case 203:requireExtra("Resources/zombies/paperzombie/paper_bone1.asset");
        requireExtra("Resources/Zombies/PlantZombie/Paper/CherryPaper1.asset");requireExtra("Resources/Zombies/PlantZombie/Paper/CherryPaper2.asset");break;
    }
    // Read the actual root collider component identity; never infer a collider
    // from sprite bounds (the genuine Airship26 intentionally has none).
    for(const auto& box:package.at("colliders"))if(box.at("type")=="box"&&box.at("node")==0)
    {
        if(model->rootBox313)throw std::runtime_error("source313 ambiguous root BoxCollider2D");
        model->rootBox313=box.at("fileId").get<int64_t>();
    }
    if((kind==26||kind==205)!=(!model->rootBox313))throw std::runtime_error("source313 root BoxCollider2D identity missing");
    const auto particles=ZombieParticleComponents41(package);
    std::string error;
    stages377.Mark("source-validation");
    if(!particles.empty()&&!Npc41ParticlesDeferred(kind)&&!EnsureNativeEmbedded269ZombieModel(board,kind,path.string(),&error))throw std::runtime_error(error);
    stages377.Mark("embedded-preflight");
    if(!model->animation.LoadParsed(board->mApp,path.string(),(kind==245||kind==236)?LevitationRenderPackage41(kind,package):package,error,particles))throw std::runtime_error(error);
    stages377.Mark("animation-load");
    if(kind==339)PrepareStormBall33941(board->mApp,model->stormBall33941);
    const auto* graph=FindFusionSourceGraph313(kind);
    const auto& states=package.at("controller").at("states");
    const auto layerOf=[&](const Json& state)
    {
        int found=-1;const auto& layers=package.at("controller").at("layers");
        for(size_t i=0;i<layers.size();++i)for(const auto& id:layers.at(i).at("states"))if(id==state.at("id"))
        {if(found!=-1)throw std::runtime_error("source313 ambiguous state layer");found=int(i);}
        return found;
    };
    for(const auto& state:states)
    {
        const auto name=state.at("name").get<std::string>();
        if(layerOf(state)==0)
        {
            const float duration=state.at("clip").is_null()?0:model->animation.GetStateDurationSeconds(name.c_str(),1);
            if(!std::isfinite(duration)||duration<0)throw std::runtime_error("source313 invalid base state duration");
            if(!model->durations.emplace(name,duration).second)throw std::runtime_error("source313 ambiguous base state name");
        }
    }
    if(graph)
    {
        if(package.at("controller").at("layers").size()!=graph->layerCount)throw std::runtime_error("source313 graph/model layer count differs");
        for(uint8_t layer=0;layer<graph->layerCount;++layer)for(uint8_t n=0;n<graph->layers[layer].stateCount;++n)
        {
            if(package.at("controller").at("layers").at(layer).at("blendingMode").get<int>()!=int(graph->layers[layer].additive))
                throw std::runtime_error("source313 graph/model layer blend differs");
            const auto& expected=graph->states[graph->layers[layer].states[n]];const Json* found=nullptr;
            for(const auto& state:states)if(state.at("name")==expected.name&&layerOf(state)==layer)
            {if(found)throw std::runtime_error("source313 duplicate graph state");found=&state;}
            if(!found||found->at("clip").is_null()!=expected.nullMotion||
               std::abs(found->at("speed").get<float>()-expected.speed)>1e-6f||
               found->at("speedParameterActive").get<bool>()!=(expected.speedParameter!=0)||
               (expected.speedParameter&&found->at("speedParameter")!=(expected.speedParameter==1?"Speed":"jumpSpeed")))
                throw std::runtime_error("source313 graph/model state differs");
            if(!expected.nullMotion&&(std::abs(package.at("clips").at(found->at("clip").get<std::string>()).at("duration").get<float>()-expected.duration)>1e-5f||
               package.at("clips").at(found->at("clip").get<std::string>()).at("loop").get<bool>()!=expected.loop))
                throw std::runtime_error("source313 graph/model clip duration differs");
            float x=0,y=0;auto options=model->options;
            if(layer)options.extraStates.push_back({expected.name,0,layer});
            const auto& base=graph->states[graph->layers[0].defaultState];
            if(!model->animation.TryGetNodeOffset("",x,y,layer?base.name:expected.name,0,nullptr,-1,1,&options))
                throw std::runtime_error("source313 graph/model pose cannot sample");
        }
    }
    else if(!FusionWaterZombie313Kind(kind))throw std::runtime_error("source313 absent controller");
    else for(uint8_t phase=0;phase<=uint8_t(FusionWaterZombie313Phase::DrownDeath);++phase)
    {
        FusionWaterZombie313Clip expected;if(!TryGetFusionWaterZombie313Clip(kind,FusionWaterZombie313Phase(phase),expected))continue;
        const Json* found=nullptr;for(const auto& state:states)if(state.at("name")==expected.state&&layerOf(state)==0)
        {if(found)throw std::runtime_error("source313 ambiguous water state");found=&state;}
        if(!found||found->at("clip").is_null()||std::abs(found->at("speed").get<float>()-expected.multiplier)>1e-6f||
           found->at("speedParameterActive").get<bool>()!=expected.speedParameter||
           (expected.speedParameter&&found->at("speedParameter")!="Speed"))throw std::runtime_error("source313 water state differs");
        const auto& clip=package.at("clips").at(found->at("clip").get<std::string>());
        if(std::abs(clip.at("duration").get<float>()-expected.seconds)>1e-5f||clip.at("loop").get<bool>()!=expected.loop)
            throw std::runtime_error("source313 water clip differs");
    }
    AdmitMiasmaRoot41(kind,path,package,*model);
    SmallMetadata41(package,*model,kind);
    return model;
}

std::unique_ptr<ZombieModel> LoadModel(Board* board,uint16_t kind,const std::filesystem::path& path)
{
    ColdStages377 stages377(kind,"model");
    auto* app=board->mApp;
    FusionAssetInputStream input(path);
    if (!input) throw std::runtime_error("cannot open source Zombie package");
    const Json package = Json::parse(input);
    stages377.Mark("package-read-json");
    if (package.at("schema").get<int>() != 1 || (!package.at("ignoredBindings").empty()&&!NativeSourceNpcBindingsDeferred41(kind)) ||
        !package.at("omittedInactiveNodes").empty())
        throw std::runtime_error("incomplete source Zombie hierarchy/animation bindings");
    ValidateSnowPackage41(kind,path,package);
    ValidateNpcPackage41(kind,path,package);
    const bool core=Npc41(kind),snow=SnowKind41(kind);
    if(CohortPrefab316(kind))return LoadCohort316(board,kind,path,package);
    const bool day=DayPrefab273(kind)!=nullptr,jackbox=FusionJackbox300Kind(kind);
    const char* expectedPrefab=core?FindNativeNpc41Model(kind)->prefab:snow?SnowPrefab41(kind):kind==200?"Resources/zombies/_prefab/SuperSubmarineZombie.prefab":kind==211?"Resources/zombies/_prefab/LandSubmarineZombie.prefab":day?DayPrefab273(kind):jackbox?JackboxPrefab300(kind):BatchPrefab282(kind);
    if(expectedPrefab&&package.at("sourcePrefab").get<std::string>()!=expectedPrefab)
        throw std::runtime_error("source Zombie prefab identity differs");
    if(kind==111||kind==109)
    {
        const auto& missing=package.at(kind==111?"source111MissingTargetProof":"source109MissingTargetProof");
        const char* missingPath=kind==111?"Zombie_tie":"Zombie_jaw";
        std::vector<std::string> actualPaths;for(const auto& node:package.at("nodes"))actualPaths.push_back(node.at("path").get<std::string>());
        std::sort(actualPaths.begin(),actualPaths.end());
        Json retained=Json::array();for(auto clip=package.at("clips").begin();clip!=package.at("clips").end();++clip)
            for(const auto& curve:clip.value().at("curves"))if(curve.at("path")==missingPath)retained.push_back({{"clip",clip.key()},{"curve",curve}});
        // Compare binding records as sets because JSON object-key ordering is
        // not part of a Unity controller's semantics.
        auto expected=missing.at("bindingsRetained");const auto byDump=[](const Json& a,const Json& b){return a.dump()<b.dump();};
        std::sort(retained.begin(),retained.end(),byDump);std::sort(expected.begin(),expected.end(),byDump);
        const bool prefabHash=std::any_of(package.at("sources").begin(),package.at("sources").end(),[&](const Json& s)
            {return s.at("path")==package.at("sourcePrefab")&&s.at("sha256")==missing.at("prefabSha256");});
        if(package.at("sourcePrefab")!=(kind==111?"Resources/zombies/_prefab/TallIceNutZombie.prefab":"Resources/zombies/_prefab/TallNutFootballZombie.prefab")||
           missing.at("path")!=missingPath||missing.at("reason")!="absent-from-complete-flat-source-transform-tree"||
           actualPaths.size()!=(kind==111?18U:22U)||std::find(actualPaths.begin(),actualPaths.end(),missingPath)!=actualPaths.end()||
           missing.at("nodePaths")!=Json(actualPaths)||!missing.at("allOriginalCurveKeysRetained").get<bool>()||retained.empty()||retained!=expected||!prefabHash)
            throw std::runtime_error("source111 missing-target/dormant-particle proof differs");
        if(!Npc41ParticlesDeferred(kind))
        {
        const auto& dormant=package.at(kind==111?"source111DormantParticleProof":"source109DormantParticleProof");
        if(dormant.at("runtimeBound")!=(kind==111?"born-withEffect-false-and-intact-head-arm":"born-and-intact-head-arm")||!package.at("deferredComponents").empty())throw std::runtime_error("source111 dormant-particle bound differs");
        size_t systems=0,renderers=0;for(const auto& component:package.at("nonRenderingComponents"))
        {
            if(component.at("typeId")==199)++renderers;
            if(component.at("typeId")!=198)continue;++systems;
            const auto& proof=dormant.at("proofs").at(0);
            if(proof.at("componentFileId")!=component.at("fileId")||proof.at("serializedComponent")!=component.at("serializedComponent")||
               proof.at("nodePath")!="LoseArm"||proof.at("reason")!="inactive-until-source-arm-loss"||
               !std::any_of(package.at("nodes").begin(),package.at("nodes").end(),[](const Json& n){return n.at("path")=="LoseArm"&&!n.at("active").get<bool>();}))
                throw std::runtime_error("source111 dormant LoseArm proof differs");
        }
        for(const auto& clip:package.at("clips"))for(const auto& curve:clip.at("curves"))
            if(curve.at("path")=="LoseArm"&&curve.value("attribute",std::string())=="m_IsActive")
                throw std::runtime_error("source111 clip activates unsupported LoseArm particle");
        if(systems!=1||renderers!=1||dormant.at("proofs").size()!=1)
            throw std::runtime_error("source111 incomplete particle proof");
        }
    }
    auto model = std::make_unique<ZombieModel>();
    for(const auto& box:package.at("colliders"))if(box.at("type")=="box"&&box.at("node")==0)
    {if(model->rootBox313)throw std::runtime_error("ambiguous root source collider");model->rootBox313=box.at("fileId").get<int64_t>();}
    if(day)
    {
        if(FusionDayZombie273Doll(kind)&&(!package.contains("sourceAnimators")||package.at("sourceAnimators").size()!=2))
            throw std::runtime_error("source Doll requires both independent Animators");
        IndependentAnimators273(package,*model);
    }
    const auto& shadow = package.at("anchors").at("shadow");
    if (!shadow.at("relativeToRuntimeRoot").get<bool>())
        throw std::runtime_error("source Zombie Shadow must be root-relative");
    model->shadowX = shadow.at("x").get<float>();
    model->shadowY = shadow.at("y").get<float>();
    if (!std::isfinite(model->shadowX) || !std::isfinite(model->shadowY))
        throw std::runtime_error("invalid source Zombie Shadow anchor");
    const std::string shadowPath = shadow.at("path").get<std::string>();
    bool foundShadow = false;
    size_t sourceNodeIndex=0;
    for (const auto& node : package.at("nodes"))
    {
        const std::string nodePath = node.at("path").get<std::string>();
        const std::string tag = node.value("tag",std::string());
        if(node.at("parent")==0)model->rootChildren.push_back("@node:"+std::to_string(sourceNodeIndex));
        ++sourceNodeIndex;
        if (nodePath == shadowPath) foundShadow = true;
        if (tag == "ZombieHead") model->headPaths.push_back(nodePath);
        else if (tag == "ZombieHand") model->handPaths.push_back(nodePath);
        else if (tag == "ZombieArmUpper") model->upperArmPaths.push_back(nodePath);
        if ((kind == 2||kind==12||FusionRandomZombie360Kind(kind)) && nodePath == "Zombie_head/Cone") model->conePath = nodePath;
        if ((kind==4||kind==13)&&nodePath=="Zombie_head/Bucket") model->conePath=nodePath;
        if(kind==9&&nodePath=="Zombie_football_helmet")model->conePath=nodePath;
        if(kind==8&&nodePath=="Zombie_screendoor1")model->shieldPath=nodePath;
        if(kind==8&&(nodePath=="Zombie_outerarm_screendoor"||nodePath=="Zombie_innerarm_screendoor_hand"||nodePath=="Zombie_innerarm_screendoor"))model->shieldHandPaths.push_back(nodePath);
        if(day&&nodePath==(FusionDayZombie273Doll(kind)?"Zombie_head/Cone":"Zombie_head"))model->dayArmorPath=nodePath;
    }
    if(core&&kind==103)
    {
        const auto& nodes=package.at("nodes");
        for(const auto& node:nodes)
        {
            const auto name=node.at("path").get<std::string>();
            if(!model->nodePaths316.insert(name).second)throw std::runtime_error("ambiguous source41 WallNut node");
            const int parent=node.at("parent").get<int>();
            if(parent>=0)model->children316[nodes.at(parent).at("path").get<std::string>()].push_back(name);
        }
        if(model->children316["Zombie_head"]!=std::vector<std::string>{"Zombie_head/Zombie_head_1","Zombie_head/Zombie_head_2"})
            throw std::runtime_error("source41 WallNut exact crack-child binding differs");
        model->fields351["source41FirstArmor"]={"Zombie_head"};
    }
    if(snow)
    {
        for(const auto& node:package.at("nodes"))
        {
            const auto name=node.at("path").get<std::string>();
            if(!model->nodePaths316.insert(name).second)throw std::runtime_error("ambiguous source41 Snow node");
            const int parent=node.at("parent").get<int>();
            if(parent>=0)model->children316[package.at("nodes").at(parent).at("path").get<std::string>()].push_back(name);
        }
        // CompareTag recursion stops at a matched parent, including the
        // upper arm whose damaged child carries the same tag.
        const auto roots=[](std::vector<std::string>& paths)
        {const auto all=paths;paths.erase(std::remove_if(paths.begin(),paths.end(),[&](const std::string& child)
            {return std::any_of(all.begin(),all.end(),[&](const std::string& p){return child!=p&&child.starts_with(p+"/");});}),paths.end());};
        roots(model->headPaths);roots(model->handPaths);roots(model->upperArmPaths);Fields351(kind,*model);
        if(model->headPaths!=std::vector<std::string>{"Zombie_hair","Zombie_jaw","Zombie_head"}||
            model->handPaths!=std::vector<std::string>{"Zombie_outerarm_lower","Zombie_outerarm_hand"}||
            model->upperArmPaths!=std::vector<std::string>{"Zombie_outerarm_upper"}||
            model->children316.at("Zombie_outerarm_upper").front()!="Zombie_outerarm_upper/Zombie_outerarm_upper_1")
            throw std::runtime_error("source41 Snow recursive part ownership differs");
        if(kind!=84&&model->children316.at("Zombie_head/Ice")!=std::vector<std::string>{"Zombie_head/Ice/Ice2","Zombie_head/Ice/Ice3"})
            throw std::runtime_error("source41 Snow armor child order differs");
    }
    const bool money=kind==41||kind==42,vehicle=FusionSubmarine343Kind(kind)||kind==18||kind==60,helmet=kind==2||kind==4||kind==9||kind==12||kind==13||FusionRandomZombie360Kind(kind);
    if (shadowPath.empty() || !foundShadow || (!money&&!vehicle&&kind!=97&&kind!=98&&kind!=258&&(model->headPaths.empty() ||
        (!jackbox&&!FusionSourceElephant41Kind(kind)&&model->handPaths.empty()) || (kind!=109&&kind!=9&&kind!=79&&kind!=97&&kind!=78&&!FusionDayZombie273RollingFlag41(kind)&&!FusionSourceBlackFootball41Kind(kind)&&!FusionSourceElephant41Kind(kind)&&model->upperArmPaths.empty()))) || (helmet && model->conePath.empty())||
        (kind==8&&(model->shieldPath.empty()||model->shieldHandPaths.size()!=3)))
        throw std::runtime_error("missing source Zombie appearance tags/Shadow/Cone");
    if(jackbox)
    {
        // Jackbox.ChangeArmSpirte3686C0 replaces sprite58 on the actual lower
        // arm tag; this family has NO ZombieHand and changes NO Transform scale.
        if(model->headPaths!=std::vector<std::string>{"Zombie_jackbox_jaw","Zombie_jackbox_head"}||
           !model->handPaths.empty()||model->upperArmPaths!=std::vector<std::string>{"Zombie_jackbox_outerarm_lower"})
            throw std::runtime_error("Jackbox source part tags differ");
        for(const char* node:{"Zombie_jackbox_box","Zombie_jackbox_handle","LoseHead","LoseArm"})
            if(std::count_if(package.at("nodes").begin(),package.at("nodes").end(),[&](const Json& n){return n.at("path")==node;})!=1)
                throw std::runtime_error("missing/ambiguous Jackbox source node");
        if(kind==30)
        {
            model->conePath="Zombie_jackbox_head/SuperJackbox_cone";
            for(const auto& node:{model->conePath,std::string("LoseCone")})
                if(std::count_if(package.at("nodes").begin(),package.at("nodes").end(),[&](const Json& n){return n.at("path")==node;})!=1)
                    throw std::runtime_error("missing/ambiguous SuperJackbox armor node");
        }
    }
    // The real native shadow remains in Board's separate shadow render pass.
    model->options.hiddenNodePaths.push_back(shadowPath);
    // Football.ChangeArmSpirte is a no-op and has no ZombieArmUpper tag.
    if(!snow&&!money&&kind!=78&&!FusionDayZombie273RollingFlag41(kind)&&kind!=125&&kind!=98&&kind!=258&&kind!=80&&kind!=9&&kind!=79&&kind!=97&&!FusionSourceBlackFootball41Kind(kind)&&!FusionSourceIceZombie41Kind(kind)&&!FusionSourcePickaxe41Kind(kind)&&!FusionPickaxeUnderground41Kind(kind)&&!FusionSourceElephant41Kind(kind)&&kind!=131&&kind!=81&&kind!=82&&kind!=200&&kind!=211&&kind!=207)model->damagedArm = ExtraSprite(package,jackbox?
        "Resources/zombies/jackbox/Zombie_jackbox_outerarm_lower2.asset":FusionDayZombie273Pole(kind)?
        "Resources/zombies/zombie_polevaulter/Zombie_polevaulter_outerarm_upper2.asset":
        kind==5?"Resources/zombies/paperzombie/paper_bone.asset":
        kind==15&&Npc41(kind)?"Resources/zombies/paperzombie/paper_bone1.asset":
        FusionJacksonFamily367Kind(kind)?"Resources/zombies/zombie_jackson/Zombie_Jackson_outerarm_upper2.asset":
        "Resources/zombies/image/reanim/Zombie_outerarm_upper2.asset");
    if(kind==207){for(const char* path:{"Trail_1/Trail_1","Zombie_Jackson_outerarm_upper","Zombie_Jackson_outerarm_upper/Zombie_Jackson_outerarm_upper_1"})
        if(std::count_if(package.at("nodes").begin(),package.at("nodes").end(),[&](const Json& n){return n.at("path").get<std::string>()==path;})!=1)throw std::runtime_error("QuickJackson207 exact source override node missing/ambiguous");}
    if(FusionDayZombie273Doll(kind)||FusionDayZombie273NutArmor(kind))
    {
        if(model->dayArmorPath.empty())throw std::runtime_error("missing exact Day Zombie first-armor node");
        int armorSprites=0;
        for(const auto& sprite:package.at("sprites"))
            if(package.at("nodes").at(sprite.at("node").get<size_t>()).at("path")==model->dayArmorPath)++armorSprites;
        if(armorSprites!=1)throw std::runtime_error("Day Zombie first armor requires its exact SpriteRenderer");
        if(!(core&&kind==103))
        {
        const char* first=nullptr;const char* second=nullptr;
        switch(kind)
        {
        case 21:first="Resources/zombies/zombie/DiamondDoll2.asset";second="Resources/zombies/zombie/DiamondDoll3.asset";break;
        case 22:first="Resources/zombies/zombie/GoldDoll2.asset";second="Resources/zombies/zombie/GoldDoll3.asset";break;
        case 23:first="Resources/zombies/zombie/SilverDoll2.asset";second="Resources/zombies/zombie/SilverDoll3.asset";break;
        case 103:first="Resources/plants/WallNut/crackedA.asset";second="Resources/plants/WallNut/crackedB.asset";break;
        case 106:first="Resources/zombies/plantzombie/ironNut2.asset";second="Resources/zombies/plantzombie/ironNut3.asset";break;
        case 107:first="Resources/plants/_mixer/cherrynut/crack1.asset";second="Resources/plants/_mixer/cherrynut/crack2.asset";break;
        }
        model->damagedCone[0]=ExtraSprite(package,first);model->damagedCone[1]=ExtraSprite(package,second);
        }
    }
    if((kind==105||kind==110)&&!core)
    {
        model->damagedCone[0]=ExtraSprite(package,kind==105?"Resources/zombies/zombie/Zombie_cone2.asset":"Resources/zombies/zombie/Gold2.asset");
        model->damagedCone[1]=ExtraSprite(package,kind==105?"Resources/zombies/zombie/Zombie_cone3.asset":"Resources/zombies/zombie/Gold3.asset");
    }
    if(kind==30)
    {
        model->damagedCone[0]=ExtraSprite(package,"Resources/zombies/jackbox/superjackboxzombie/SuperJackbox_cone2.asset");
        model->damagedCone[1]=ExtraSprite(package,"Resources/zombies/jackbox/superjackboxzombie/SuperJackbox_cone3.asset");
    }
    if (kind == 2||kind==12)
    {
        model->damagedCone[0] = ExtraSprite(package,"Resources/zombies/image/reanim/Zombie_cone2.asset");
        model->damagedCone[1] = ExtraSprite(package,"Resources/zombies/image/reanim/Zombie_cone3.asset");
    }
    if(kind==4||kind==13)
    {model->damagedCone[0]=ExtraSprite(package,"Resources/zombies/image/reanim/Zombie_bucket2.asset");model->damagedCone[1]=ExtraSprite(package,"Resources/zombies/image/reanim/Zombie_bucket3.asset");}
    if(kind==111)
    {model->damagedCone[0]=ExtraSprite(package,"Resources/zombies/plantzombie/tallicenutz/TallIceCracked1.asset");model->damagedCone[1]=ExtraSprite(package,"Resources/zombies/plantzombie/tallicenutz/TallIceCracked2.asset");}
    if(kind==109)
    {model->damagedCone[0]=ExtraSprite(package,"Resources/zombies/zombie_football/tallnutfootballz/tnf2.asset");model->damagedCone[1]=ExtraSprite(package,"Resources/zombies/zombie_football/tallnutfootballz/tnf3.asset");}
    if(kind==9)
    {model->damagedCone[0]=ExtraSprite(package,Npc41(kind)?"Resources/zombies/zombie_football/football/Zombie_football_helmet2.asset":"Resources/zombies/zombie_football/Zombie_football_helmet2.asset");model->damagedCone[1]=ExtraSprite(package,Npc41(kind)?"Resources/zombies/zombie_football/football/Zombie_football_helmet3.asset":"Resources/zombies/zombie_football/Zombie_football_helmet3.asset");}
    if(kind==8)
    {model->damagedShield[0]=ExtraSprite(package,"Resources/zombies/door/Zombie_screendoor2.asset");model->damagedShield[1]=ExtraSprite(package,"Resources/zombies/door/Zombie_screendoor3.asset");}
    if(SpecialZombie269PaperKind(kind)&&!SourceGatlingPaper41Kind(kind)&&kind!=242&&kind!=59&&kind!=81&&kind!=82)
    {
        const char* first=kind==5?"Resources/zombies/paperzombie/paper2.asset":kind==15&&Npc41(kind)?"Resources/zombies/paperzombie/book2.asset":"Resources/Zombies/PlantZombie/Paper/CherryPaper1.asset";
        const char* second=kind==5?"Resources/zombies/paperzombie/paper3.asset":kind==15&&Npc41(kind)?"Resources/zombies/paperzombie/book3.asset":"Resources/Zombies/PlantZombie/Paper/CherryPaper2.asset";
        model->damagedPaper[0]=ExtraSprite(package,first);model->damagedPaper[1]=ExtraSprite(package,second);
    }
    if(kind==18)
    {
        const char* paths[]={"body_dmg1.asset","lower_dmg1.asset","body_dmg2.asset","lower_dmg2.asset","below_dmg.asset"};
        for(size_t n=0;n<5;++n)model->damagedDriver[n]=ExtraSprite(package,(std::string("Resources/Zombies/Zombie_Driver/SuperDriver/")+paths[n]).c_str());
    }
    std::string error;
    std::vector<int64_t> particleComponents;
    stages377.Mark("source-validation");
    if(core||snow||FindSpecialZombie269Profile(kind)||day||BatchPrefab282(kind)||jackbox)
    {
        particleComponents=ZombieParticleComponents41(package);
        if(!particleComponents.empty()&&!Npc41ParticlesDeferred(kind)&&!EnsureNativeEmbedded269ZombieModel(board,kind,path.string(),&error))throw std::runtime_error(error);
    }
    stages377.Mark("embedded-preflight");
    if (!model->animation.LoadParsed(app,path.string(),package,error,particleComponents)) throw std::runtime_error(error);
    stages377.Mark("animation-load");
    std::vector<const char*> required=money?std::vector<const char*>{"idle","walk"}:std::vector<const char*>{"idle","walk","walk2","attack","die"};
    if(Npc41(kind)&&kind==1)required={"idle","walk","walk_","attack","attack2","die","New State"};
    if(kind==111||kind==109||kind==9||kind==79||FusionSourceBlackFootball41Kind(kind)||FusionSourceIceZombie41Kind(kind))required={"idle","walk","attack","die"};
    if(FusionSourceRapidFootball41Kind(kind))required.push_back("shoot");
    if(FusionSourcePickaxe41Kind(kind))required={"idle","walk","attack","death"};
    if(FusionSourceElephant41Kind(kind)){required={"idle","walk","attack","die"};if(kind!=88)required.push_back("attack2");}
    if(kind==98)required={"idle","shoot","walk","die"};
    if(kind==258)required={"idle","attack","walk","die"};
    if(kind==60)required={};
    if(kind==97)required={"idle","walk","die"};
    if(FusionSubmarine343Kind(kind))required={"idle","walk"};
    if(kind==313)required={"idle","move","rise","sub","raised","water","shoot"};
    if(kind==18)required={"idle","die","shake"};
    if(SpecialZombie269PaperKind(kind))required={"idle","walk","walk2","attack","attack2","losePaper","die"};
    if(kind==104||kind==242||SourceGatlingPaper41Kind(kind))required.push_back("shoot");
    if(core&&FusionRandomZombie360Kind(kind))required.insert(required.end(),{"attack2","swim","attack_water","water","drowning"});
    if(kind==11||kind==12||kind==13)required.insert(required.end(),{"swim","attackinwater","drowning"});
    if(kind==8)required.insert(required.end(),{"walk_","walk1_","attack_"});
    if(kind==0||kind==2||kind==4||snow)required.push_back("attack2");
    if(day)
    {
        required=FusionDayZombie273Pole(kind)?std::vector<const char*>{"idle","walk","jump","walk2","attack","die"}:
            FusionDayZombie273Doll(kind)?std::vector<const char*>{"idle","walk","walk2","attack","attack2","die"}:
            std::vector<const char*>{"idle","walk","attack","die"};
        if(FusionDayZombie273Shooter(kind))required.push_back("shoot");
    }
    if(kind==125)required={"idle","walk2","attack","die"};
    if(kind==78)required={"idle","walk","attack","die"};
    if(FusionDayZombie273RollingFlag41(kind))required={"idle","walk","attack","roll","die"};
    if(jackbox)required={"idle","walk","eat","pop","death"};
    if(jackbox)
    {
        for(const auto phase:{FusionJackbox300Phase::Walk,FusionJackbox300Phase::Eat,FusionJackbox300Phase::Pop,FusionJackbox300Phase::Death})
        {
            FusionJackbox300Clip expected;if(!TryGetFusionJackbox300Clip(phase,expected))throw std::runtime_error("missing Jackbox source clip contract");
            const Json* found=nullptr;
            for(const auto& state:package.at("controller").at("states"))if(state.at("name")==expected.state)
            {if(found)throw std::runtime_error("ambiguous Jackbox source state");found=&state;}
            if(!found||found->at("clip")!=expected.state||!found->at("speedParameterActive").get<bool>()||
               found->at("speedParameter")!="Speed"||!std::isfinite(found->at("speed").get<float>())||
               std::abs(found->at("speed").get<float>()-expected.multiplier)>1e-6f||
               std::abs(package.at("clips").at(expected.state).at("duration").get<float>()-expected.seconds)>1e-6f)
                throw std::runtime_error("Jackbox source clip/speed differs");
        }
    }
    if(FusionJacksonFamily367Kind(kind))required={"idle","walk","point","walk1","armraise","eatfromwalk","eatfromraise","death"};
    if(FusionJacksonFamily367Kind(kind))
    {
        struct SourceState {const char* name;const char* clip;float speed;};
        const SourceState expected[]={{"idle","idle",1},{"walk","moonwalk",1.5f},{"point","point",.9f},
            {"walk1","walk",.8f},{"armraise","armraise",.9f},{"eatfromwalk","eat",2},
            {"eatfromraise","eat",2},{"death","death",1.6f}};
        for(const auto& state:expected)
        {
            const Json* found=nullptr;
            for(const auto& record:package.at("controller").at("states"))if(record.at("name").get<std::string>()==state.name)
            {if(found)throw std::runtime_error("ambiguous Jackson source state");found=&record;}
            if(!found||found->at("clip").get<std::string>()!=state.clip||
                !found->at("speedParameterActive").get<bool>()||found->at("speedParameter").get<std::string>()!="Speed"||
                !std::isfinite(found->at("speed").get<float>())||std::abs(found->at("speed").get<float>()-state.speed)>1e-6f)
                throw std::runtime_error("Jackson source state/clip/Speed differs");
        }
    }
    for (const char* state : required)
    {
        const float speed = model->animation.GetStateSpeed(state);
        const float duration = model->animation.GetStateDurationSeconds(state,1.0f);
        if (!std::isfinite(speed) || speed <= 0 || !std::isfinite(duration) || duration <= 0)
            throw std::runtime_error(std::string("missing/unsupported source Zombie state: ")+state);
        model->durations.emplace(state,duration);
    }
    if(BatchPrefab282(kind))
    {
        // Controllers expose state names while source APIs can return their
        // original clip names (Pole run/jump and Football eat). Bind both to
        // the same unique real state; never rename raw source clips or guess.
        const auto addAlias=[&](const std::string& alias,const std::string& state)
        {
            const auto [entry,inserted]=model->stateAliases.emplace(alias,state);
            if(!inserted&&entry->second!=state)throw std::runtime_error("ambiguous source Zombie state/clip alias");
        };
        for(const char* state:required)addAlias(state,state);
        for(const char* state:required)
        {
            const Json* found=nullptr;
            for(const auto& record:package.at("controller").at("states"))if(record.at("name").get<std::string>()==state)
            {if(found)throw std::runtime_error("ambiguous source Zombie controller state");found=&record;}
            if(!found||!found->at("clip").is_string())throw std::runtime_error("missing source Zombie controller clip");
            // Jackson walk/clipwalk and its two eat states intentionally
            // overlap names. Its canonical controller view never uses clip aliases.
            if(!FusionJacksonFamily367Kind(kind))addAlias(found->at("clip").get<std::string>(),state);
        }
        for(const auto& [state,duration]:model->durations)
            for(float phase:{0.f,.5f,1.f})for(const auto& node:package.at("nodes"))
            {
                const std::string nodePath=node.at("path").get<std::string>();float x=0,y=0;bool active=false;
                auto options=model->options;
                // Even a same-state transition validates exact WD1 metadata.
                // The genuine source idle and every phase must be statelessly sampleable.
                if(FusionJacksonFamily367Kind(kind))options.baseBlend=FusionAnimationDrawOptions::BaseBlend{state,phase*duration,.5f};
                if(!model->animation.TryGetNodeOffset(nodePath.c_str(),x,y,state.c_str(),phase*duration,nullptr,-1,1,&options)||
                    !std::isfinite(x)||!std::isfinite(y)||
                    !model->animation.TryGetNodeActivity(nodePath.c_str(),active,state.c_str(),phase*duration,nullptr,-1,1,&options))
                    throw std::runtime_error("source Zombie original node/state probe failed: "+state+"/"+nodePath);
            }
    }
    if(jackbox)
    {
        // All three source phase transitions are fixed .25s. Validate the same
        // WD1/common sampler used by Draw, Node and synchronous part callbacks.
        for(const char* from:{"walk","eat","pop","death"})for(const char* to:{"walk","eat","pop","death"})
            for(float weight:{0.f,.5f,1.f})for(const auto& node:package.at("nodes"))
            {
                const auto path=node.at("path").get<std::string>();float x=0,y=0;bool active=false;
                auto options=model->options;
                options.baseBlend=FusionAnimationDrawOptions::BaseBlend{from,.125f,weight};
                if(!model->animation.TryGetNodeOffset(path.c_str(),x,y,to,.125f,nullptr,-1,1,&options)||
                   !std::isfinite(x)||!std::isfinite(y)||
                   !model->animation.TryGetNodeActivity(path.c_str(),active,to,.125f,nullptr,-1,1,&options))
                    throw std::runtime_error("Jackbox source blended node probe failed");
            }
    }
    if(FusionJacksonFamily367Kind(kind))
    {
        struct TransitionProbe {const char* from;const char* to;float exit,duration;bool fixed;};
        std::vector<TransitionProbe> probes={{"walk","point",.5f,.25f,true},
            {"point","armraise",.8235294f,.25f,true},{"walk1","armraise",.925f,.25f,true},
            {"walk1","eatfromwalk",.5f,.25f,true},{"walk1","point",.9f,.1f,false},
            {"armraise","walk1",1,.02f,true},{"armraise","eatfromraise",.5f,.25f,true},
            {"eatfromwalk","walk1",.5f,.25f,true},{"eatfromraise","armraise",.5f,.25f,true}};
        // AnyState GoDie can start in each source phase, including idle/self.
        for(const char* state:required)probes.push_back({state,"death",.5f,.25f,true});
        for(const auto& probe:probes)
        {
            const float outgoing=model->durations.at(probe.from);
            const float half=.5f*probe.duration*(probe.fixed?1.f:outgoing);
            auto options=model->options;
            options.baseBlend=FusionAnimationDrawOptions::BaseBlend{probe.from,probe.exit*outgoing+half,.5f};
            for(const auto& node:package.at("nodes"))
            {
                const auto nodePath=node.at("path").get<std::string>();float x=0,y=0;bool active=false;
                if(!model->animation.TryGetNodeOffset(nodePath.c_str(),x,y,probe.to,half,nullptr,-1,1,&options)||
                    !std::isfinite(x)||!std::isfinite(y)||
                    !model->animation.TryGetNodeActivity(nodePath.c_str(),active,probe.to,half,nullptr,-1,1,&options))
                    throw std::runtime_error(std::string("Jackson source transition node probe failed: ")+probe.from+"/"+probe.to+"/"+nodePath);
            }
        }
    }
    AdmitMiasmaRoot41(kind,path,package,*model);
    SmallMetadata41(package,*model,kind);
    return model;
}

void ReplaceSprite(FusionAnimationDrawOptions& options,const std::string& path,const std::string& guid)
{
    FusionAnimationDrawOptions::SpriteReplacement replacement;
    replacement.nodePath = path;
    replacement.spriteGuid = guid;
    replacement.overrideScale = false;
    options.spriteReplacements.push_back(std::move(replacement));
}

void SpecialPose(const Zombie* zombie,const ZombieModel& model,FusionAnimationDrawOptions& options)
{
    const auto* data=GetNativeSourceZombieData(zombie);
    if(!data||(!FindSpecialZombie269Profile(data->kind)&&data->kind!=9))return;
    const char* addon=nullptr;float phase=0;
    if(SourceGatlingPaper41Kind(data->kind))
    {const bool angry=zombie->mZombiePhase==PHASE_NEWSPAPER_MAD;options.nodeActivityOverrides.push_back({"Zombie_head/head1",!angry});options.nodeActivityOverrides.push_back({"Zombie_head/head2",angry});}
    if(data->kind==242)
    {const bool angry=zombie->mZombiePhase==PHASE_NEWSPAPER_MAD;options.nodeActivityOverrides.push_back({"Zombie_head/GatlingPea_head",!angry});options.nodeActivityOverrides.push_back({"Zombie_head/GatlingPea_head_angry",angry});}
    if(GetNativeSpecialZombie269AddonPose(zombie,addon,phase))
    {
        const auto duration=model.durations.find(addon);
        if(duration!=model.durations.end())options.extraStates.push_back({addon,phase*duration->second,model.animation.GetStateLayer(addon)});
    }
    if(FusionSubmarine343Kind(data->kind)&&!FusionSubmarineA41Kind(data->kind))
    {
        uint8_t stage=0;
        if(model.rootChildren.size()>=6&&GetNativeSpecialZombie269BodyStage(zombie,stage))
            for(size_t n=0;n<6;++n)options.nodeActivityOverrides.push_back({model.rootChildren[n],n%3==stage});
    }
    if(SpecialZombie269PaperKind(data->kind))
    {
        if((data->kind==81||data->kind==82)&&FusionUsesSource41Zombie(data->kind))
        {
            if(!zombie->mHasHead)options.hiddenNodePaths.insert(options.hiddenNodePaths.end(),model.headPaths.begin(),model.headPaths.end());
            if(!zombie->mHasArm)
            {options.hiddenNodePaths.insert(options.hiddenNodePaths.end(),model.handPaths.begin(),model.handPaths.end());
             options.spriteEnabledOverrides.push_back({"Zombie_paper_leftarm_upper",false});
             options.nodeActivityOverrides.push_back({"Zombie_paper_leftarm_upper/Zombie_paper_leftarm_upper_1",true});}
            const auto stage=data->sourcePaperShieldStage41;
            options.spriteEnabledOverrides.push_back({"Zombie_paper_paper1",stage==0});
            options.nodeActivityOverrides.push_back({"Zombie_paper_paper1/Zombie_paper_paper1_1",stage==1});
            options.nodeActivityOverrides.push_back({"Zombie_paper_paper1/Zombie_paper_paper1_2",stage==2});
            if(zombie->mShieldType==SHIELDTYPE_NONE)options.hiddenNodePaths.push_back("Zombie_paper_paper1");
            if(data->kind==82)
            {const std::string armor="Zombie_head/Zombie_bucket1";const int first=data->firstArmorStage;
             if(!data->sourceFirstArmorPresent41)options.hiddenNodePaths.push_back(armor);
             else{options.spriteEnabledOverrides.push_back({armor,first==0});
                  options.nodeActivityOverrides.push_back({armor+"/Zombie_bucket1_1",first==1});
                  options.nodeActivityOverrides.push_back({armor+"/Zombie_bucket1_2",first==2});}}
            return;
        }
        options.nodeActivityOverrides.push_back({"LoseHead",!zombie->mHasHead});
        options.nodeActivityOverrides.push_back({"LoseArm",!zombie->mHasArm});
        if(data->kind!=59&&data->kind!=242&&!SourceGatlingPaper41Kind(data->kind)&&data->firstArmorStage>0&&data->firstArmorStage<=2)
            ReplaceSprite(options,"Zombie_paper_paper1",model.damagedPaper[data->firstArmorStage-1]);
        options.nodeActivityOverrides.push_back({"LosePaper",zombie->mShieldHealth<=0});
    }
    if(data->kind==9)
    {
        options.nodeActivityOverrides.push_back({"LoseHead",!zombie->mHasHead});
        options.nodeActivityOverrides.push_back({"LoseArm",!zombie->mHasArm});
        options.nodeActivityOverrides.push_back({"LoseCone",zombie->mHelmType==HELMTYPE_NONE||zombie->mHelmHealth<=0});
    }
    if(data->kind==18)
    {
        uint8_t stage=0;
        if(GetNativeSpecialZombie269BodyStage(zombie,stage)&&stage>0)
        {
            ReplaceSprite(options,"Zombie_zamboni_1",model.damagedDriver[(stage-1)*2]);
            ReplaceSprite(options,"Zombie_zamboni_2",model.damagedDriver[(stage-1)*2+1]);
            if(stage==2)
            {ReplaceSprite(options,"Zombie_zamboni_2/lower_front",model.damagedDriver[4]);ReplaceSprite(options,"Zombie_zamboni_2/lower_back",model.damagedDriver[4]);}
        }
        options.nodeActivityOverrides.push_back({"Zombie_zamboni_2/SmokePos",stage==2||zombie->mFlatTires});
    }
}

const NativeNightZombie281State* JacksonState292(const Zombie* zombie)
{
    const auto* context=GetNativeContext(zombie?zombie->mBoard:nullptr);
    const auto* data=GetNativeSourceZombieData(zombie);
    if(!context||!data||!FusionJacksonFamily367Kind(data->kind))return nullptr;
    const uint32_t uid=zombie->mBoard->mZombies.DataArrayGetID(const_cast<Zombie*>(zombie));
    const auto found=context->nightZombies281.find(uid);
    return uid&&found!=context->nightZombies281.end()?&found->second:nullptr;
}

bool JacksonPose292(const Zombie* zombie,const ZombieModel& model,FusionAnimationDrawOptions& options)
{
    const auto* data=GetNativeSourceZombieData(zombie);if(!data||!FusionJacksonFamily367Kind(data->kind))return true;
    const auto* state=JacksonState292(zombie);if(!state)return false;
    const char* outgoing=nullptr;float elapsed=0,weight=1;
    if(!GetNativeJackson281BlendPresentation(zombie,*state,outgoing,elapsed,weight))return false;
    if(outgoing)options.baseBlend=FusionAnimationDrawOptions::BaseBlend{outgoing,elapsed,weight};
    else options.baseBlend.reset();
    options.rootFlipX=NativeSourceFacingRight41(zombie);
    if(data->kind==207)options.nodeActivityOverrides.push_back({"Trail_1/Trail_1",true}); // Genuine Quick.Start SetActive1; emission is separate canonical state.
    // The reliable part callback owns the detached PS. These flags describe
    // only the current source subtree, never a cosmetic birth inferred by polling.
    options.nodeActivityOverrides.push_back({"LoseHead",!zombie->mHasHead});
    options.nodeActivityOverrides.push_back({"LoseArm",!zombie->mHasArm});
    if(!zombie->mHasHead)options.hiddenNodePaths.insert(options.hiddenNodePaths.end(),model.headPaths.begin(),model.headPaths.end());
    if(!zombie->mHasArm)
    {
        options.hiddenNodePaths.insert(options.hiddenNodePaths.end(),model.handPaths.begin(),model.handPaths.end());
        for(const auto& path:model.upperArmPaths)
        {
            // ZombieJackson.ChangeArmSpirte37DD30 replaces spritePrefab[26]
            // without changing the current source Transform/animation scale.
            if(data->kind==207||data->kind==64){if(path=="Zombie_Jackson_outerarm_upper"){
                options.spriteEnabledOverrides.push_back({path,false});
                options.nodeActivityOverrides.push_back({path+"/Zombie_Jackson_outerarm_upper_1",true});}}
            else ReplaceSprite(options,path,model.damagedArm);
        }
    }
    return true;
}

const NativeJackbox300State* JackboxState300(const Zombie* zombie)
{
    const auto* context=GetNativeContext(zombie?zombie->mBoard:nullptr);
    const auto* data=GetNativeSourceZombieData(zombie);
    if(!context||!data||!FusionJackbox300Kind(data->kind))return nullptr;
    const uint32_t uid=zombie->mBoard->mZombies.DataArrayGetID(const_cast<Zombie*>(zombie));
    const auto found=context->jackboxZombies300.find(uid);
    // Ghost lookup is keyed by the local full generation. The adopted source
    // instanceToken is opaque; it is never compared with or replaced by uid.
    return uid&&found!=context->jackboxZombies300.end()?&found->second:nullptr;
}

bool JackboxPose300(const Zombie* zombie,const ZombieModel& model,FusionAnimationDrawOptions& options)
{
    const auto* data=GetNativeSourceZombieData(zombie);if(!data||!FusionJackbox300Kind(data->kind))return true;
    const auto* controller=JackboxState300(zombie);if(!controller)return false;
    const char* outgoing=nullptr;float elapsed=0,weight=1;
    if(!GetNativeJackbox300Blend(zombie,*controller,outgoing,elapsed,weight))return false;
    if(outgoing)options.baseBlend=FusionAnimationDrawOptions::BaseBlend{outgoing,elapsed,weight};
    else options.baseBlend.reset();
    if(!controller->boxPresent)
    {
        options.nodeActivityOverrides.push_back({"Zombie_jackbox_box",false});
        options.nodeActivityOverrides.push_back({"Zombie_jackbox_handle",false});
    }
    // These describe source subtrees only; reliable host semantic callbacks
    // own detached PS birth. Neither Draw nor a baseline sample emits a PS.
    options.nodeActivityOverrides.push_back({"LoseHead",!zombie->mHasHead});
    options.nodeActivityOverrides.push_back({"LoseArm",!zombie->mHasArm});
    if(!zombie->mHasHead)options.hiddenNodePaths.insert(options.hiddenNodePaths.end(),model.headPaths.begin(),model.headPaths.end());
    if(!zombie->mHasArm)for(const auto& path:model.upperArmPaths)ReplaceSprite(options,path,model.damagedArm);
    if(data->kind==30)
    {
        if(data->firstArmorStage>2)return false;
        const bool lost=zombie->mHelmType==HELMTYPE_NONE||zombie->mHelmHealth<=0;
        options.nodeActivityOverrides.push_back({"LoseCone",lost});
        if(lost)options.hiddenNodePaths.push_back(model.conePath);
        else if(data->firstArmorStage)ReplaceSprite(options,model.conePath,model.damagedCone[data->firstArmorStage-1]);
    }
    return true;
}

bool SourcePose273(const Zombie* zombie,const char*& state,float& phase)
{
    const auto* data=GetNativeSourceZombieData(zombie);
    if(data&&FusionJackbox300Kind(data->kind))
    {
        const auto* controller=JackboxState300(zombie);
        return controller&&GetNativeJackbox300Presentation(zombie,*controller,state,phase);
    }
    if(data&&DayPrefab273(data->kind)&&!FusionDayZombie273Doll(data->kind))
        return GetNativeDayZombie273Presentation(zombie,state,phase);
    return GetNativeSourceZombiePresentation(zombie,state,phase);
}

bool SourceBodyPose276(const Zombie* zombie,const char*& state,float& phase,bool trace=true)
{
    const auto* data=GetNativeSourceZombieData(zombie);
    if(!data)return false;
    if(FusionJacksonFamily367Kind(data->kind))
    {
        const auto* controller=JacksonState292(zombie);
        return controller&&GetNativeJackson281Presentation(zombie,*controller,state,phase);
    }
    if(FusionJackbox300Kind(data->kind))
    {
        const auto* controller=JackboxState300(zombie);
        return controller&&GetNativeJackbox300Presentation(zombie,*controller,state,phase);
    }
    if(!Npc41(data->kind)&&!IsNativeDayZombie273(zombie)&&!SpecialZombie269PaperKind(data->kind)&&data->kind!=9&&!SnowKind41(data->kind))return false;
    auto* body=zombie->mApp->ReanimationTryToGet(zombie->mBodyReanimID);
    if(!body||!body->mDefinition||body->mFrameStart<0||body->mFrameCount<=0||
        !std::isfinite(body->mAnimTime)||body->mAnimTime<0||body->mAnimTime>1)return false;
    // Match the real carrier span, not IsDeadOrDying/mIsEating: health and
    // phase can already be the next snapshot while this body is still walking.
    const auto match=[&](const char* track,const char* source)
    {
        if(!body->TrackExists(track))return false;
        int first=0,count=0;body->GetFramesForLayer(track,first,count);
        if(first!=body->mFrameStart||count!=body->mFrameCount)return false;
        if(trace)LawnNet::NetTrace("Fusion Day limb276 birthpose kind=%u id=%u token=%u source=%s native=%s frame=%d/%d phase=%.9g bodyHP=%d",
            data->kind,zombie->mNetId,data->instanceToken,source,track,first,count,body->mAnimTime,zombie->mBodyHealth);
        state=source;phase=body->mAnimTime;return true;
    };
    if(SnowKind41(data->kind))return match("anim_walk","walk")||match("anim_walk2","walk2")||
        match("anim_eat","attack")||match("anim_eat2","attack2")||match("anim_death","die")||match("anim_idle","idle");
    if(FusionDayZombie273Pole(data->kind))
        return match("anim_run","walk")||match("anim_jump","jump")||match("anim_walk","walk2")||
            match("anim_eat","attack")||match("anim_death","die")||match("anim_idle","idle");
    if(SpecialZombie269PaperKind(data->kind))
        return match("anim_walk","walk")||match("anim_walk_nopaper","walk2")||match("anim_eat","attack")||
            match("anim_eat_nopaper","attack2")||match("anim_gasp","losePaper")||match("anim_death","die")||match("anim_idle","idle");
    if(data->kind==9||data->kind==79||FusionSourceIceZombie41Kind(data->kind))
        return match("anim_walk","walk")||match("anim_eat","attack")||match("anim_death","die")||match("anim_idle","idle");
    if(data->kind==97)return match("anim_walk","walk")||match("anim_death","die")||match("anim_idle","idle");
    if(FusionDayZombie273Doll(data->kind))
        return match("anim_walk","walk")||match("anim_walk2","walk2")||match("anim_eat","attack")||
            match("anim_eat2","attack2")||match("anim_death","die")||match("anim_idle","idle");
    if(FusionSourcePickaxe41Kind(data->kind))return match("anim_walk","walk")||match("anim_eat","attack")||match("anim_death","death")||match("anim_idle","idle");
    if(FusionSourceElephant41Kind(data->kind))return match("anim_walk","walk")||match("anim_eat","attack")||match("anim_eat2","attack2")||match("anim_death","die")||match("anim_idle","idle");
    if(Npc41(data->kind)&&data->kind==1)return match("anim_walk2","walk")||match("anim_walk","walk")||match("anim_eat","attack")||match("anim_eat2","attack2")||match("anim_death","die")||match("anim_idle","idle");
    if(Npc41(data->kind)&&!FusionDayZombie273NutArmor(data->kind))return match("anim_walk","walk")||match("anim_walk2","walk2")||
        match("anim_eat","attack")||match("anim_eat2","attack2")||match("anim_death","die")||match("anim_idle","idle");
    return match("anim_walk2","walk")||match("anim_eat","attack")||
        match("anim_death","die")||match("anim_idle","idle");
}

bool SnowPose41(const Zombie*,const ZombieModel&,FusionAnimationDrawOptions&);
bool FieldChildren351(const ZombieModel&,FusionAnimationDrawOptions&,const char*,int,bool);

bool DayPose273(const Zombie* zombie,const ZombieModel& model,FusionAnimationDrawOptions& options)
{
    const auto* data=GetNativeSourceZombieData(zombie);
    if(data&&(FusionSubmarineA41Kind(data->kind)||FusionSourceDriverA41Kind(data->kind)))return true; // No tagged Zombie limbs in this vehicle prefab.
    if(data&&data->kind==60)return true;
    if(data&&Npc41(data->kind)&&!FusionDayZombie273Doll(data->kind)&&!FusionDayZombie273NutArmor(data->kind))
    {
        if(data->kind==100||data->kind==130||data->kind==131||FusionSourceRapidFootball41Kind(data->kind))
        {
            const auto* day=GetNativeDayZombie273(zombie);if(!day||!NativeDayZombie273ControllerValid(data->kind,*day))return false;
            if(data->kind==100)
            {options.nodeActivityOverrides.push_back({"Zombie_head/HypnoHead",day->sourceHypnoPea41});
             options.nodeActivityOverrides.push_back({"Zombie_head/NormalHead",!day->sourceHypnoPea41});}
            // Reuse the canonical native head clock for the source core model
            // too. Its early return below used to bypass the existing Day path.
            const char* head=nullptr;float phase=0;const bool playing=GetNativeDayZombie273HeadPose(zombie,head,phase);
            if(day->shootEvent&&!playing)return false;
            if(playing)
            {if(!head)return false;const auto duration=model.durations.find(head);if(duration==model.durations.end())return false;
             options.extraStates.push_back({head,phase*duration->second,model.animation.GetStateLayer(head)});}
        }
        if(data->kind==81||data->kind==82)return true; // Their child-renderer overrides belong to SpecialPose below.
        if(FusionSourceElephant41Kind(data->kind))
        {const int stage=data->firstArmorStage;if(stage>2)return false;options.spriteEnabledOverrides.push_back({"head",stage==0});options.nodeActivityOverrides.push_back({"head/head1",stage==1});options.nodeActivityOverrides.push_back({"head/head2",stage==2});return true;}
        if(data->kind==98)
        {const int stage=data->firstArmorStage;if(stage>2)return false;options.spriteEnabledOverrides.push_back({"tail",stage==0});options.nodeActivityOverrides.push_back({"tail/tail_2",stage==1});options.nodeActivityOverrides.push_back({"tail/tail_3",stage==2});return true;}
        if(data->kind==97)return true; // Source Crab has no head/hand/arm-tagged children.
        if(FusionSourcePickaxe41Kind(data->kind)||FusionPickaxeUnderground41Kind(data->kind))
        {
            const int tool=data->kind==58?data->firstArmorStage/3:0,stage=data->firstArmorStage%3;
            if(data->kind==58)
            {
                const char* hats[]={"iron","gold","diamond"};
                const char* picks[]={"Zombie_digger_pickaxe_1","Zombie_digger_pickaxe_2","Zombie_digger_pickaxe_3"};
                for(int n=0;n<3;++n)
                {options.nodeActivityOverrides.push_back({std::string("Zombie_digger_hardhat/")+hats[n],n==tool});
                 options.nodeActivityOverrides.push_back({std::string("Zombie_digger_pickaxe/")+picks[n],n==tool});}
            }
            const std::string armor=data->kind>=318?"Zombie_digger_hardhat/helmet":tool==0?"Zombie_digger_hardhat/iron":tool==1?"Zombie_digger_hardhat/gold":"Zombie_digger_hardhat/diamond";
            const char* second=data->kind>=318?"Zombie_digger_hardhat2_1":tool==0?"Zombie_digger_hardhat2_2":tool==1?"Zombie_digger_hardhat2":"Zombie_digger_hardhat2_1";
            const char* third=data->kind>=318?"Zombie_digger_hardhat3_1":tool==0?"Zombie_digger_hardhat3_2":tool==1?"Zombie_digger_hardhat3":"Zombie_digger_hardhat3_1";
            if(!data->sourceFirstArmorPresent41)options.hiddenNodePaths.push_back(armor);
            else{options.spriteEnabledOverrides.push_back({armor,stage==0});options.nodeActivityOverrides.push_back({armor+"/"+second,stage==1});options.nodeActivityOverrides.push_back({armor+"/"+third,stage==2});}
        }
        if(FusionSourceIceZombie41Kind(data->kind))
        {
            const int stage=data->firstArmorStage;if(stage>2)return false;
            // Reference cleared by lethal FirstArmorTakeDamage; actual first
            // object survives. Keep its last stage until genuine head loss.
            options.spriteEnabledOverrides.push_back({"Zombie_head/1",stage==0});
            options.nodeActivityOverrides.push_back({"Zombie_head/1/2",stage==1});
            options.nodeActivityOverrides.push_back({"Zombie_head/1/3",stage==2});
        }
        if(FusionSourceBlackFootball41Kind(data->kind))
        {
            const std::string armor=FusionSourceRapidFootball41Kind(data->kind)?"Zombie_football_head/HeadPos/GatlingPea_head/GatlingPea_helmet":
                data->kind==303?"Zombie_football_helmet":"Zombie_football_head";
            if(!data->sourceFirstArmorPresent41&&data->kind!=225)options.hiddenNodePaths.push_back(armor);
            else
            {const int stage=data->firstArmorStage;if(stage>2)return false;
             options.spriteEnabledOverrides.push_back({armor,stage==0});
             options.nodeActivityOverrides.push_back({armor+(FusionSourceRapidFootball41Kind(data->kind)?"/GatlingPea_helmet 2":data->kind==303?"/Zombie_football_helmet_1":"/Zombie_football_head_1"),stage==1});
             options.nodeActivityOverrides.push_back({armor+(FusionSourceRapidFootball41Kind(data->kind)?"/GatlingPea_helmet 3":data->kind==303?"/Zombie_football_helmet_2":"/Zombie_football_head_2"),stage==2});}
        }
        if(data->kind==80)
        {
            const int stage=data->firstArmorStage;if(stage>2)return false;
            options.spriteEnabledOverrides.push_back({"Zombie_head",stage==0});
            options.nodeActivityOverrides.push_back({"Zombie_head/Wallnut_cracked1",stage==1});
            options.nodeActivityOverrides.push_back({"Zombie_head/Wallnut_cracked2",stage==2});
        }
        if(FusionDayZombie273RollingFlag41(data->kind)||data->kind==78)
        {
            const std::string armor=data->kind==66?"Zombie_football_helmet":"Zombie_football_head";
            if(!data->sourceFirstArmorPresent41&&data->kind!=257)options.hiddenNodePaths.push_back(armor);
            else{const int stage=data->firstArmorStage;if(stage>2)return false;options.spriteEnabledOverrides.push_back({armor,stage==0});
             options.nodeActivityOverrides.push_back({armor+(data->kind==66?"/Zombie_football_helmet_1":"/Zombie_football_head_1"),stage==1});
             options.nodeActivityOverrides.push_back({armor+(data->kind==66?"/Zombie_football_helmet_2":"/Zombie_football_head_2"),stage==2});}
        }
        if(data->kind==79||data->kind==87)
        {
            const std::string armor=data->kind==79?"Zombie_football_helmet":"Zombie_head/Cone_1";
            if(!data->sourceFirstArmorPresent41)options.hiddenNodePaths.push_back(armor);
            else
            {const int stage=data->firstArmorStage;if(stage>2)return false;
             options.spriteEnabledOverrides.push_back({armor,stage==0});
             options.nodeActivityOverrides.push_back({armor+(data->kind==79?"/Zombie_football_helmet_1":"/Cone_1"),stage==1});
             options.nodeActivityOverrides.push_back({armor+(data->kind==79?"/Zombie_football_helmet_2":"/Cone_2"),stage==2});}
        }
        if(FusionDayZombie273Pole(data->kind))
        {
            const auto* state=GetNativeDayZombie273(zombie);if(!state)return false;
            options.nodeActivityOverrides.push_back({"Shadow",state->shadowEnabled});
            if(data->kind==91&&!data->sourceFirstArmorPresent41)options.hiddenNodePaths.push_back("Zombie_football_helmet");
        }
        options.nodeActivityOverrides.push_back({"LoseHead",!zombie->mHasHead});
        options.nodeActivityOverrides.push_back({"LoseArm",!zombie->mHasArm});
        if(!zombie->mHasHead)options.hiddenNodePaths.insert(options.hiddenNodePaths.end(),model.headPaths.begin(),model.headPaths.end());
        if(!zombie->mHasArm)
        {
            options.hiddenNodePaths.insert(options.hiddenNodePaths.end(),model.handPaths.begin(),model.handPaths.end());
            // The arm sprite persists, while source Animator curves and Write
            // Defaults own its rendered scale. Do not replay the earlier script
            // scale write after sampling that pose. Football's override is RET.
            if(FusionSourcePickaxe41Kind(data->kind)||FusionPickaxeUnderground41Kind(data->kind))
            {options.spriteEnabledOverrides.push_back({"Zombie_digger_outerarm_upper",false});options.nodeActivityOverrides.push_back({"Zombie_digger_outerarm_upper/Zombie_digger_outerarm_upper_1",true});}
            else if(FusionSourceIceZombie41Kind(data->kind)||data->kind==80||data->kind==125)
            {options.spriteEnabledOverrides.push_back({"Zombie_polevaulter_outerarm_upper",false});options.nodeActivityOverrides.push_back({"Zombie_polevaulter_outerarm_upper/Zombie_polevaulter_outerarm_upper_1",true});}
            else if(data->kind==131)
            {options.spriteEnabledOverrides.push_back({"Zombie_outerarm_upper",false});options.nodeActivityOverrides.push_back({"Zombie_outerarm_upper/Zombie_outerarm_upper_1",true});}
            else if(data->kind!=78&&!FusionDayZombie273RollingFlag41(data->kind)&&data->kind!=258&&data->kind!=9&&data->kind!=79&&!FusionSourceBlackFootball41Kind(data->kind))for(const auto& path:model.upperArmPaths)
                options.spriteReplacements.push_back({path,model.damagedArm});
        }

        if(data->kind==1)
        {
            // Only this source additive layer is owned by the existing
            // canonical auxiliary Graph313 clock; base motion stays native.
            const char* incoming=nullptr,*outgoing=nullptr;float seconds=0,oldSeconds=0,weight=1;
            if(!GetNativeFlag41Presentation(zombie,incoming,seconds,outgoing,oldSeconds,weight)||
                !incoming||std::strcmp(incoming,"New State")||outgoing)return false;
            options.extraStates.push_back({incoming,seconds,1});
            if(data->firstArmorStage>1)return false;
            if(data->firstArmorStage)
            {options.spriteEnabledOverrides.push_back({"Zombie_body/FlagHand/Zombie_flaghand/Zombie_flag1",false});
             options.nodeActivityOverrides.push_back({"Zombie_body/FlagHand/Zombie_flaghand",true});}
            if(!zombie->mHasHead)options.nodeActivityOverrides.push_back({"Zombie_body/FlagHand",false});
        }
        if(data->kind==2||data->kind==4)
        {
            if(data->firstArmorStage>2)return false;
            const char* loss=data->kind==2?"LoseCone":"LoseBucket";
            options.nodeActivityOverrides.push_back({loss,!data->sourceFirstArmorPresent41});
            if(!data->sourceFirstArmorPresent41)options.hiddenNodePaths.push_back(model.conePath);
            else if(data->firstArmorStage)ReplaceSprite(options,model.conePath,model.damagedCone[data->firstArmorStage-1]);
        }
        return true;
    }
    if(data&&SnowKind41(data->kind))return SnowPose41(zombie,model,options);
    if(data&&FusionRandomZombie360Kind(data->kind))
    {
        if(data->firstArmorStage>2||(FusionUsesSource41Zombie(data->kind)&&data->firstArmorStage))return false;
        if(!zombie->mHasHead)options.hiddenNodePaths.insert(options.hiddenNodePaths.end(),model.headPaths.begin(),model.headPaths.end());
        if(!zombie->mHasArm)
        {
            options.hiddenNodePaths.insert(options.hiddenNodePaths.end(),model.handPaths.begin(),model.handPaths.end());
            for(const auto& path:model.upperArmPaths)ReplaceSprite(options,path,model.damagedArm);
        }
        options.nodeActivityOverrides.push_back({"LoseArm",!zombie->mHasArm});
        if(zombie->mHelmHealth<=0||zombie->mHelmType==HELMTYPE_NONE)options.hiddenNodePaths.push_back(model.conePath);
        else if(data->kind==215&&!FusionUsesSource41Zombie(215))
        {
            options.nodeActivityOverrides.push_back({"Zombie_head/Cone/Cone_1",data->firstArmorStage==1});
            options.nodeActivityOverrides.push_back({"Zombie_head/Cone/Cone_2",data->firstArmorStage==2});
            options.spriteEnabledOverrides.push_back({model.conePath,data->firstArmorStage==0});
        }
        else if(data->firstArmorStage)ReplaceSprite(options,model.conePath,model.damagedCone[data->firstArmorStage-1]);
        return true;
    }
    if(!data||!DayPrefab273(data->kind))return true;
    const auto* day=GetNativeDayZombie273(zombie);
    if(!day||!NativeDayZombie273ControllerValid(data->kind,*day))return false;
    if(FusionDayZombie273Pole(data->kind))options.nodeActivityOverrides.push_back({"Shadow",day->shadowEnabled});
    // These describe the current source subtree only. Day detached particles
    // are started by the actual loss callback, never inferred by the FX poll.
    options.nodeActivityOverrides.push_back({"LoseArm",!zombie->mHasArm});
    if(FusionDayZombie273Pole(data->kind))options.nodeActivityOverrides.push_back({"LoseHead",!zombie->mHasHead});
    const char* head=nullptr;float phase=0;
    const bool headPose=GetNativeDayZombie273HeadPose(zombie,head,phase);
    if(FusionDayZombie273Shooter(data->kind)&&day->shootEvent&&!headPose)return false;
    if(headPose)
    {
        if(!head)return false;
        const auto duration=model.durations.find(head);
        if(duration==model.durations.end())return false;
        options.extraStates.push_back({head,phase*duration->second,model.animation.GetStateLayer(head)});
    }
    if(!zombie->mHasHead)options.hiddenNodePaths.insert(options.hiddenNodePaths.end(),model.headPaths.begin(),model.headPaths.end());
    if(!zombie->mHasArm)
    {
        options.hiddenNodePaths.insert(options.hiddenNodePaths.end(),model.handPaths.begin(),model.handPaths.end());
        for(const auto& path:model.upperArmPaths)
        {
            ReplaceSprite(options,path,model.damagedArm);
            // Zombie.ChangeArmSpirte380B60 writes localScale(4,4,4).
            // Pole's36EDD0 override only changes its actual Pole sprite.
            if(!FusionDayZombie273Pole(data->kind)&&!FusionUsesSource41Zombie(data->kind))
            {
                auto& replacement=options.spriteReplacements.back();replacement.overrideScale=true;
                replacement.scaleX=replacement.scaleY=replacement.scaleZ=4.0f;
            }
        }
    }
    if(FusionDayZombie273Doll(data->kind))
    {
        if(zombie->mHelmHealth<=0)options.hiddenNodePaths.push_back(model.dayArmorPath);
        else if(day->armorStage)ReplaceSprite(options,model.dayArmorPath,model.damagedCone[day->armorStage-1]);
    }
    else if(Npc41(data->kind)&&data->kind==103)
    {
        if(day->armorStage>2||!FieldChildren351(model,options,"source41FirstArmor",day->armorStage,false))return false;
    }
    else if(FusionDayZombie273NutArmor(data->kind)&&day->armorStage)
        // WallNutZ clears the FirstArmor reference but retains its last head
        // sprite; helm depletion must not remove the actual Zombie_head node.
        ReplaceSprite(options,model.dayArmorPath,model.damagedCone[day->armorStage-1]);
    return true;
}
void ExtendedMutations316(uint16_t kind,const FusionExtendedZombie313View& state,FusionAnimationDrawOptions& options)
{
    switch(kind)
    {
    case 121:case 122:case 123:case 124:case 35:
        if(state.bodyStage==1)
        {
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_body1/Zombie_gargantuar_body1_2",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_body1/Zombie_gargantuar_body1_3",false});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_lower/Zombie_gargantuar_outerarm_lower2",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerleg_foot/Zombie_gargantuar_foot2",true});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_body1",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_outerarm_lower",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_outerleg_foot",false});
        }
        if(state.bodyStage==2)
        {
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_body1/Zombie_gargantuar_body1_2",false});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_body1/Zombie_gargantuar_body1_3",true});
            if(kind!=121)options.nodeActivityOverrides.push_back({"Zombie_gargantuar_head/Zombie_gargantuar_head2",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_lower/Zombie_gargantuar_outerarm_lower2",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerleg_foot/Zombie_gargantuar_foot2",true});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_body1",false});
            if(kind!=121)options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_head",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_outerarm_lower",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_outerleg_foot",false});
        }
        if(state.weapon==0)
        {
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_telephonepole/Zombie_gargantuar_zombie",true});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_telephonepole",false});
        }
        if(state.weapon==1)
        {
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_telephonepole/Zombie_gargantuar_duckxing",true});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_telephonepole",false});
        }
        if(state.carriedImpRemoved)
        {
            options.nodeActivityOverrides.push_back({"Zombie_imp_outerarm_lower",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_outerarm_upper",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_innerarm_lower",false});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_whiterope",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_jaw",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_head",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_body1",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_body2",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_outerleg_upper",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_outerleg_lower",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_outerleg_foot",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_innerleg_upper",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_innerleg_lower",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_innerleg_foot",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_innerarm_upper",false});
        }
        break;
    case 36:
        if(state.bodyStage==1)
        {
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_body1/Zombie_gargantuar_body1_2",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_body1/Zombie_gargantuar_body1_3",false});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_lower/Zombie_gargantuar_outerarm_lower2",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerleg_foot/Zombie_gargantuar_foot2",true});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_body1",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_outerarm_lower",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_outerleg_foot",false});
        }
        if(state.bodyStage==2)
        {
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_body1/Zombie_gargantuar_body1_2",false});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_body1/Zombie_gargantuar_body1_3",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_head/Zombie_gargantuar_head2",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_lower/Zombie_gargantuar_outerarm_lower2",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerleg_foot/Zombie_gargantuar_foot2",true});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_body1",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_head",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_outerarm_lower",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_outerleg_foot",false});
        }
        if(state.weapon==0)
        {
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_telephonepole/Zombie_gargantuar_zombie",true});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_telephonepole",false});
        }
        if(state.weapon==1)
        {
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_telephonepole/Zombie_gargantuar_duckxing",true});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_telephonepole",false});
        }
        if(state.carriedImpRemoved)
        {
            options.nodeActivityOverrides.push_back({"Zombie_imp_outerarm_lower",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_outerarm_upper",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_innerarm_lower",false});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_whiterope",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_jaw",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_head",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_body1",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_body2",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_outerleg_upper",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_outerleg_lower",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_outerleg_foot",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_innerleg_upper",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_innerleg_lower",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_innerleg_foot",false});
            options.nodeActivityOverrides.push_back({"Zombie_imp_innerarm_upper",false});
        }
        break;
    case 38:
        if(state.bodyStage>=1||state.uniqueType==0)
        {
            options.spriteEnabledOverrides.push_back({"Zombie_robotgargantuar_head(2)",false});
            options.spriteEnabledOverrides.push_back({"Zombie_robotgargantuar_body1",false});
            options.spriteEnabledOverrides.push_back({"Zombie_robotgargantuar_outerarm_lower",false});
            options.spriteEnabledOverrides.push_back({"Zombie_robotgargantuar_foot-1",false});
            options.spriteEnabledOverrides.push_back({"Zombie_robotgargantuar_head(2)/head_damage",true});
            options.spriteEnabledOverrides.push_back({"Zombie_robotgargantuar_body1/body_damage",true});
            options.spriteEnabledOverrides.push_back({"Zombie_robotgargantuar_outerarm_lower/arm_damage",true});
            options.spriteEnabledOverrides.push_back({"Zombie_robotgargantuar_foot-1/footdamage",true});
        }
        break;
    case 39:
        if(state.bodyStage>=1||state.uniqueType==0)
        {
            options.spriteEnabledOverrides.push_back({"Zombie_robotgargantuar_head(2)",false});
            options.spriteEnabledOverrides.push_back({"Zombie_robotgargantuar_body1",false});
            options.spriteEnabledOverrides.push_back({"Zombie_robotgargantuar_outerarm_lower",false});
            options.spriteEnabledOverrides.push_back({"Zombie_robotgargantuar_foot-1",false});
            options.spriteEnabledOverrides.push_back({"Zombie_robotgargantuar_head(2)/head_damage",true});
            options.spriteEnabledOverrides.push_back({"Zombie_robotgargantuar_body1/body_damage",true});
            options.spriteEnabledOverrides.push_back({"Zombie_robotgargantuar_outerarm_lower/arm_damage",true});
            options.spriteEnabledOverrides.push_back({"Zombie_robotgargantuar_foot-1/footshadow",true});
        }
        break;
    case 43:
        if(state.bodyStage==1)
        {
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_body1/Zombie_gargantuar_body1_2",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_body1/Zombie_gargantuar_body1_3",false});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_lower/Zombie_gargantuar_outerarm_lower_1",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_lower/Zombie_gargantuar_outerarm_lower_2",false});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerleg_foot/Zombie_gargantuar_foot2",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_upper/Zombie_gargantuar_outerarm_upper_1",false});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_upper/Zombie_gargantuar_outerarm_upper_2",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_upper/Zombie_gargantuar_outerarm_upper_3",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_body1",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_outerarm_lower",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_outerleg_foot",false});
        }
        if(state.bodyStage==2)
        {
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_body1/Zombie_gargantuar_body1_2",false});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_body1/Zombie_gargantuar_body1_3",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_head/Zombie_gargantuar_head2",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_lower/Zombie_gargantuar_outerarm_lower_1",false});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_lower/Zombie_gargantuar_outerarm_lower_2",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerleg_foot/Zombie_gargantuar_foot2",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_upper/Zombie_gargantuar_outerarm_upper_1",false});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_upper/Zombie_gargantuar_outerarm_upper_2",false});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_upper/Zombie_gargantuar_outerarm_upper_3",true});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_body1",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_head",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_outerarm_lower",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_outerleg_foot",false});
        }
        if(state.ballRemoved)
        {
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_body1/SuperGargantuar_ball1",false});
        }
        break;
    case 37:
        break;
    case 75:options.nodeActivityOverrides.push_back({"Zombie_digger_pickaxe",state.uniqueType==3});break;
    case 89:case 90:
        options.spriteEnabledOverrides.push_back({"yuan1/Wallnut_body",state.bodyStage==0});
        options.nodeActivityOverrides.push_back({"yuan1/Wallnut_body/Wallnut_cracked1_1",state.bodyStage==1});
        options.nodeActivityOverrides.push_back({"yuan1/Wallnut_body/Wallnut_cracked2_1",state.bodyStage==2});
        break;
    case 40:
        if(state.bodyStage==1)
        {
            options.nodeActivityOverrides.push_back({"yuan1",false});
            options.nodeActivityOverrides.push_back({"yuan2",true});
            options.nodeActivityOverrides.push_back({"yuan3",false});
        }
        if(state.bodyStage==2)
        {
            options.nodeActivityOverrides.push_back({"yuan1",false});
            options.nodeActivityOverrides.push_back({"yuan2",false});
            options.nodeActivityOverrides.push_back({"yuan3",true});
        }
        if(state.machineType==1)
        {
            options.nodeActivityOverrides.push_back({"yuan1/yuan1_2",true});
            options.nodeActivityOverrides.push_back({"yuan2/yuan2_2",true});
            options.nodeActivityOverrides.push_back({"yuan3/yuan3_2",true});
            options.spriteEnabledOverrides.push_back({"yuan1",false});
            options.spriteEnabledOverrides.push_back({"yuan2",false});
            options.spriteEnabledOverrides.push_back({"yuan3",false});
        }
        if(state.machineType==2)
        {
            options.nodeActivityOverrides.push_back({"yuan1/yuan1_1",true});
            options.nodeActivityOverrides.push_back({"yuan2/yuan2_1",true});
            options.nodeActivityOverrides.push_back({"yuan3/yuan3_1",true});
            options.spriteEnabledOverrides.push_back({"yuan1",false});
            options.spriteEnabledOverrides.push_back({"yuan2",false});
            options.spriteEnabledOverrides.push_back({"yuan3",false});
        }
        break;
    case 212:
        if(state.bodyStage==1)
        {
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_body1/Zombie_gargantuar_body1_2",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_body1/Zombie_gargantuar_body1_3",false});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_lower/Zombie_gargantuar_outerarm_lower_1",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_lower/Zombie_gargantuar_outerarm_lower_2",false});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerleg_foot/Zombie_gargantuar_foot2",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_upper/Zombie_gargantuar_outerarm_upper_1",false});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_upper/Zombie_gargantuar_outerarm_upper_2",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_upper/Zombie_gargantuar_outerarm_upper_3",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_body1",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_outerarm_lower",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_outerleg_foot",false});
        }
        if(state.bodyStage==2)
        {
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_body1/Zombie_gargantuar_body1_2",false});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_body1/Zombie_gargantuar_body1_3",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_head/Zombie_gargantuar_head2",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_lower/Zombie_gargantuar_outerarm_lower_1",false});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_lower/Zombie_gargantuar_outerarm_lower_2",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerleg_foot/Zombie_gargantuar_foot2",true});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_upper/Zombie_gargantuar_outerarm_upper_1",false});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_upper/Zombie_gargantuar_outerarm_upper_2",false});
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_outerarm_upper/Zombie_gargantuar_outerarm_upper_3",true});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_body1",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_head",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_outerarm_lower",false});
            options.spriteEnabledOverrides.push_back({"Zombie_gargantuar_outerleg_foot",false});
        }
        if(state.ballRemoved)
        {
            options.nodeActivityOverrides.push_back({"Zombie_gargantuar_body1/SuperGargantuar_ball1",false});
        }
        break;
    case 213:
        break;
    case 25:
        break;
    case 29:
        break;
    case 26:
        if(state.bodyStage==1)
        {
            options.nodeActivityOverrides.push_back({"11",false});
            options.nodeActivityOverrides.push_back({"21",true});
            options.nodeActivityOverrides.push_back({"31",false});
        }
        if(state.bodyStage==2)
        {
            options.nodeActivityOverrides.push_back({"11",false});
            options.nodeActivityOverrides.push_back({"21",false});
            options.nodeActivityOverrides.push_back({"31",true});
        }
        break;
    }
}


struct Pose316
{
    FusionAnimationDrawOptions options;const char* state=nullptr;float seconds=0;
    float rootX=0,rootY=0,pixels=0;bool visible=true,collider=true;
};
template<class Map>const typename Map::mapped_type* State316(const Zombie* z,const Map& map)
{
    const uint32_t uid=z->mBoard->mZombies.DataArrayGetID(const_cast<Zombie*>(z));
    const auto it=map.find(uid);return uid&&it!=map.end()?&it->second:nullptr;
}
Reanimation* GraphClock316(Zombie* z,uint8_t layer)
{
    const auto* graph=GetNativeSourceGraph313(z);if(!graph||layer>2)return nullptr;
    return z->mApp->ReanimationTryToGet(layer?ReanimationID(graph->auxiliaryUIDs[layer-1]):z->mBodyReanimID);
}
bool GraphPose316(const Zombie* z,Pose316& out)
{
    const auto* data=GetNativeSourceZombieData(z);const auto* graph=GetNativeSourceGraph313(z);
    const auto* source=data?FindFusionSourceGraph313(data->kind):nullptr;
    if(!source||!graph||!graph->initialized||graph->failed)return false;
    NativeSourceGraph313Hooks hooks;hooks.clock=GraphClock316;
    for(uint8_t layer=0;layer<source->layerCount;++layer)
    {
        if(data->kind==117&&layer==1)continue; // Genuine zero-weight/null/no-edge source layer.
        const auto& view=graph->layers[layer];const char* incoming=nullptr,*outgoing=nullptr;float seconds=0,oldSeconds=0,weight=1;
        if(!GetNativeSourceGraph313Presentation(const_cast<Zombie*>(z),*graph,layer,hooks,incoming,seconds,outgoing,oldSeconds,weight))return false;
        // Source non-loop motions hold their last sample even while their
        // real native callback clock exceeds the clip end. Legacy one-shot
        // action overlays keep their existing Apply() expiry semantics.
        const auto clampSample=[&](uint8_t index,float value)
        {
            const auto& state=source->states[index];
            return !state.nullMotion&&!state.loop?(std::min)(value,state.duration/state.speed):value;
        };
        seconds=clampSample(view.state,seconds);
        if(view.fadeDuration)oldSeconds=clampSample(view.outgoing,oldSeconds);
        // A null-motion state retains the real baseline. Its genuine state
        // name selects the sampler's no-op; no substitute clip or clock.
        if(!incoming)incoming=source->states[view.state].name;
        if(view.fadeDuration&&!outgoing)outgoing=source->states[view.outgoing].name;
        if(!layer)
        {out.state=incoming;out.seconds=seconds;if(outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{outgoing,oldSeconds,weight};}
        else
        {
            FusionAnimationDrawOptions::ExtraState extra{incoming,seconds,layer};
            if(outgoing)extra.baseBlend=FusionAnimationDrawOptions::BaseBlend{outgoing,oldSeconds,weight};
            out.options.extraStates.push_back(std::move(extra));
        }
    }
    return out.state!=nullptr;
}
bool Extra316(const ZombieModel& model,FusionAnimationDrawOptions& options,const std::string& node,const char* asset,float scale=0)
{
    const auto found=model.extras316.find(asset);if(found==model.extras316.end()||node.empty())return false;
    ReplaceSprite(options,node,found->second);
    if(scale){auto& r=options.spriteReplacements.back();r.overrideScale=true;r.scaleX=r.scaleY=r.scaleZ=scale;}
    return true;
}
bool BrokenChildren316(const ZombieModel& model,FusionAnimationDrawOptions& options,const std::string& parent,int stage)
{
    if(!stage)return true;
    const auto children=model.children316.find(parent);
    if(stage<1||stage>2||children==model.children316.end()||children->second.size()<2)return false;
    options.spriteEnabledOverrides.push_back({parent,false});
    options.nodeActivityOverrides.push_back({children->second[0],stage==1});
    options.nodeActivityOverrides.push_back({children->second[1],stage==2});return true;
}

bool FieldChildren351(const ZombieModel& m,FusionAnimationDrawOptions& o,const char* field,int stage,bool spriteChildren=false)
{
    const auto f=m.fields351.find(field);if(f==m.fields351.end())return false;
    for(const auto& parent:f->second)
    {
        const auto c=m.children316.find(parent);if(c==m.children316.end()||c->second.size()<2)return false;
        o.spriteEnabledOverrides.push_back({parent,stage==0});
        if(spriteChildren)
        {o.spriteEnabledOverrides.push_back({c->second[0],stage==1});o.spriteEnabledOverrides.push_back({c->second[1],stage==2});}
        else
        {o.nodeActivityOverrides.push_back({c->second[0],stage==1});o.nodeActivityOverrides.push_back({c->second[1],stage==2});}
    }
    return true;
}
bool SnowPose41(const Zombie* zombie,const ZombieModel& model,FusionAnimationDrawOptions& options)
{
    const auto* data=GetNativeSourceZombieData(zombie);if(!data||!SnowKind41(data->kind)||!FusionUsesSource41Zombie(data->kind))return false;
    uint8_t stage=0;bool outerHidden=false;
    if(!TryDecodeFusionSnowZombie41Appearance(data->kind,data->firstArmorStage,stage,outerHidden))return false;
    if(data->kind==84&&(zombie->mHelmType!=HELMTYPE_NONE||zombie->mHelmHealth>0))return false;
    options.nodeActivityOverrides.push_back({"LoseHead",!zombie->mHasHead});options.nodeActivityOverrides.push_back({"LoseArm",!zombie->mHasArm});
    if(!zombie->mHasHead)options.hiddenNodePaths.insert(options.hiddenNodePaths.end(),model.headPaths.begin(),model.headPaths.end());
    if(!zombie->mHasArm)
    {
        options.hiddenNodePaths.insert(options.hiddenNodePaths.end(),model.handPaths.begin(),model.handPaths.end());
        for(const auto& parent:model.upperArmPaths)
        {const auto child=model.children316.find(parent);if(child==model.children316.end()||child->second.empty())return false;
         options.spriteEnabledOverrides.push_back({parent,false});options.nodeActivityOverrides.push_back({child->second.front(),true});}
    }
    if(data->kind!=84)
    {
        if(zombie->mHelmType!=HELMTYPE_NONE&&zombie->mHelmType!=HELMTYPE_WALLNUT)return false;
        if(zombie->mHelmHealth<=0||zombie->mHelmType==HELMTYPE_NONE)options.hiddenNodePaths.push_back(model.conePath);
        else if(!FieldChildren351(model,options,"theFirstArmor",stage))return false;
    }
    if(data->kind==85)options.nodeActivityOverrides.push_back({"Zombie_head/Ice_upper",!outerHidden});
    return true;
}

#include "FusionNativeStorm339Visual41.inc"
bool VariantPose351(const Zombie* z,const ZombieModel& m,const FusionExtendedZombie313View& v,FusionAnimationDrawOptions& o,const char*state,float seconds)
{
    const auto* d=GetNativeSourceZombieData(z);if(!d)return false;const auto kind=d->kind;
    if(kind==339){if(!StormArmPose33941(m,o,state,seconds)||!FieldChildren351(m,o,"changeSprites",v.bodyStage))return false;o.nodeActivityOverrides.push_back({"Weapon",d->sourceStorm33941.weaponVisible});}
    if(kind==53){if(!FieldChildren351(m,o,"changeSprites",v.bodyStage))return false;if(!z->mHasHead)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.headPaths.begin(),m.headPaths.end());}
    if(kind==238){if(!FieldChildren351(m,o,"changeSprites",v.bodyStage))return false;if(!z->mHasHead)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.headPaths.begin(),m.headPaths.end());}
    if(FusionRandomZombie360Kind(kind))
    {
        if(d->firstArmorStage||v.firstArmorStage)return false;
        if(!z->mHasHead)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.headPaths.begin(),m.headPaths.end());
        if(!z->mHasArm){
            o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.handPaths.begin(),m.handPaths.end());
            for(const auto& arm:m.upperArmPaths)if(!Extra316(m,o,arm,"Resources/zombies/image/reanim/Zombie_outerarm_upper2.asset",4.f))return false;
        }
        if(!d->sourceFirstArmorPresent41)o.hiddenNodePaths.push_back(m.fields351.at("theFirstArmor").front());
    }
    if(FusionLostMachine41Kind(kind))
    {
        if(!z->mHasHead)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.headPaths.begin(),m.headPaths.end());
        if(!z->mHasArm)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.handPaths.begin(),m.handPaths.end());
        // Base upper-arm sprite replacement/SAF and renderer-only cloned ice
        // orphan identities are explicitly deferred cosmetics.94's override RET.
        const bool present=d->sourceFirstArmorPresent41&&z->mHasHead;
        const int third=z->mHelmMaxHealth/3;
        const bool stacked=z->mHelmMaxHealth==SourceLostMachineIceHealth41(z->mBodyMaxHealth,true);
        const bool outer=present&&stacked&&z->mHelmHealth>third;
        o.nodeActivityOverrides.push_back({"head/Ice",present});o.nodeActivityOverrides.push_back({"head/Ice_upper",outer});
        if(!FieldChildren351(m,o,"iceInner",outer?0:v.firstArmorStage)||!FieldChildren351(m,o,"iceUpper",v.firstArmorStage))return false;
        if(kind==93){if(!d->sourceSecondArmorPresent41)o.hiddenNodePaths.push_back("shield");
            if(!FieldChildren351(m,o,"theSecondArmor",v.secondArmorStage343))return false;}
        if(kind==94&&d->sourceLostBroken41){o.nodeActivityOverrides.push_back({"shieldhand/innter0",false});o.nodeActivityOverrides.push_back({"shieldhand2/outter0",false});}
        if(kind==99&&d->sourceLostBroken41)o.spriteEnabledOverrides.push_back({"head/redhead",false});
    }
    if(kind==226||kind==243||kind==255){
        if(!FieldChildren351(m,o,"changeSprites",v.bodyStage))return false;
        if(kind!=255){
            if(v.sourceStatus==1)o.hiddenNodePaths.push_back(m.fields351.at("changeSprites").front());
            if(d->sourceSecondArmorPresent41){if(!FieldChildren351(m,o,"theSecondArmor",v.secondArmorStage343))return false;}
            else o.hiddenNodePaths.push_back(m.fields351.at("theSecondArmor").front());
            for(const auto&path:m.fields351.at("legionLoseDoors"))o.nodeActivityOverrides.push_back({path,!d->sourceSecondArmorPresent41});
        }
    }
    if(kind==246){
        if(!z->mHasHead)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.headPaths.begin(),m.headPaths.end());
        if(!z->mHasArm)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.handPaths.begin(),m.handPaths.end());
        if(d->sourceFirstArmorPresent41&&z->mHasHead){if(!FieldChildren351(m,o,"theFirstArmor",v.firstArmorStage))return false;}
        else o.hiddenNodePaths.push_back(m.fields351.at("theFirstArmor").front());
    }
    if(kind==229||kind==231||kind==228||kind==244){if(!FieldChildren351(m,o,"changeSprites",v.bodyStage))return false;}
    if(kind==230){
        if(!z->mHasHead)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.headPaths.begin(),m.headPaths.end());
        if(!z->mHasArm)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.handPaths.begin(),m.handPaths.end());
        if(d->sourceFirstArmorPresent41&&z->mHasHead){if(!FieldChildren351(m,o,"theFirstArmor",v.firstArmorStage))return false;}
        else o.hiddenNodePaths.push_back(m.fields351.at("theFirstArmor").front());
    }
    if(kind==261&&d->sourceJacksonHeadFlip26141)o.nodeLocalRotations.push_back({"QuickJacksonZombie",{0.0f,1.0f,-0.0f,0.0f}});
    if(kind==135&&!z->mHasHead)o.hiddenNodePaths.push_back("Zombie_head");
    if((kind==260||kind==261)&&!FieldChildren351(m,o,"changeSprites",v.bodyStage))return false;
    if(kind==249){
        for(const auto*name:{"angrySprites","normalSprites"}){
            auto i=m.fields351.find(name);if(i==m.fields351.end())return false;
            const bool enabled=(v.sourceStatus==43)==(std::string_view(name)=="angrySprites");
            for(const auto&path:i->second)o.spriteEnabledOverrides.push_back({path,enabled});
        }
    }
    if(FusionBoatSub41Kind(kind)&&!FieldChildren351(m,o,"changeSprites",v.bodyStage))return false;
    if(FusionSourceGargFamily41Kind(kind))
    {
        if(kind==233){
            // SetEyeType assigns these two actual SpriteRenderer.sprite refs.
            static constexpr const char* heads[]={"23737db2ee8beee498f43c5e3e7649c5","9561dc1ef4b980a47ae5c19a374b41dc","d9e3b27fcaff28242b6d62c083834743","6f51867754a4e434b908151759e7f5e3"};
            static constexpr const char* helmets[]={"0763636b4904d9849b40335e7ebe4e81","171aefdeffe5c504c8266742b7457640","7026f6939062047448bd8e010e563d8c","fb81b8d0ded7d634b870663d7d5c0bd1"};
            if(d->sourceArmedEye23341>3)return false;
            o.spriteReplacements.push_back({m.fields351.at("head").front(),heads[d->sourceArmedEye23341],1,1,1,false});
            o.spriteReplacements.push_back({m.fields351.at("helmet").front(),helmets[d->sourceArmedEye23341],1,1,1,false});
            // The source SR overload stores lastCraskStatus after EACH item;
            // only the first body renderer changes when a new stage is reached.
            if(!FieldChildren351(m,o,"armedBodyFirst",v.bodyStage))return false;
        }else if(!FieldChildren351(m,o,"changeSprites",v.bodyStage))return false;
        if(kind==233||kind==241){
            if(!d->sourceFirstArmorPresent41)o.hiddenNodePaths.push_back(m.fields351.at("theFirstArmor").front());
            else if(!FieldChildren351(m,o,"theFirstArmor",v.firstArmorStage))return false;
        }
        if(kind==76||kind==240){const auto&weapons=m.fields351.at("weapons");
            if(weapons.size()!=7||d->sourceDrownGargWeapons41>7)return false;
            for(size_t n=0;n<weapons.size();++n)o.spriteEnabledOverrides.push_back({weapons[n],n<d->sourceDrownGargWeapons41});}
    }
    if(kind==132)
    {
        if(!z->mHasHead)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.headPaths.begin(),m.headPaths.end());
        if(!z->mHasArm)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.handPaths.begin(),m.handPaths.end());
        // Actual BedRockSnowZombie.ChangeArmSpirte RET: retain upper-arm renderer/child state.
    }
    if(kind==70||kind==251||kind==252)
    {
        if(kind==70&&!FieldChildren351(m,o,"changeSprites",v.bodyStage))return false;
        if(!FieldChildren351(m,o,"theSecondArmor",v.secondArmorStage343))return false;
        // Clearing the source armor reference does not destroy this actual
        // GameObject. Retain its own hit-clip activity and last crack stage.
    }
    if(kind==69&&!z->mHasHead)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.headPaths.begin(),m.headPaths.end());
    if(kind==250)
    {
        if(!z->mHasHead)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.headPaths.begin(),m.headPaths.end());
        if(!z->mHasArm){o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.handPaths.begin(),m.handPaths.end());
            for(const auto&arm:m.upperArmPaths){
                if(std::any_of(m.upperArmPaths.begin(),m.upperArmPaths.end(),[&](const auto&parent){return parent!=arm&&arm.starts_with(parent+"/");}))continue;
                const auto child=m.child316.find(arm);if(child==m.child316.end())return false;
                o.spriteEnabledOverrides.push_back({arm,false});o.nodeActivityOverrides.push_back({child->second,true});}}
        // Actual IronBalloon ground armor removal clears its reference/type
        // without destroying this real sprite. Keep its last own crack stage.
        if(!FieldChildren351(m,o,"theFirstArmor",v.firstArmorStage))return false;
    }
    if(kind==52)
    {
        if(!z->mHasHead)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.headPaths.begin(),m.headPaths.end());
        if(!z->mHasArm)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.handPaths.begin(),m.handPaths.end());
        if(!d->sourceSecondArmorPresent41){
            o.hiddenNodePaths.push_back(m.fields351.at("theSecondArmor").front());
            for(const char*arm:{"Zombie_outerarm_screendoor","Zombie_innerarm_screendoor_hand","Zombie_innerarm_screendoor"})o.hiddenNodePaths.push_back(arm);
        }
        // Own SecondArmorBroken RET. Base upper-arm sprite swap is an explicit cosmetic defer.
    }
    if(kind==54)
    {
        if(!z->mHasHead)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.headPaths.begin(),m.headPaths.end());
        if(!z->mHasArm)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.handPaths.begin(),m.handPaths.end());
        // Native head/hand projection; ordinary metrics-only hits never remove body parts.
    }
    if(FusionEternal41Kind(kind))
    {
        if(!z->mHasHead)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.headPaths.begin(),m.headPaths.end());
        if(!z->mHasArm){o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.handPaths.begin(),m.handPaths.end());
            for(const auto&arm:m.upperArmPaths){
                if(std::any_of(m.upperArmPaths.begin(),m.upperArmPaths.end(),[&](const auto&parent){return parent!=arm&&arm.starts_with(parent+"/");}))continue;
                const auto child=m.child316.find(arm);if(child==m.child316.end())return false;
                o.spriteEnabledOverrides.push_back({arm,false});o.nodeActivityOverrides.push_back({child->second,true});}}
    }
    if(kind==50)
    {
        if(!z->mHasHead)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.headPaths.begin(),m.headPaths.end());
        if(!z->mHasArm){o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.handPaths.begin(),m.handPaths.end());
            for(const auto&arm:m.upperArmPaths){
                if(std::any_of(m.upperArmPaths.begin(),m.upperArmPaths.end(),[&](const auto&parent){return parent!=arm&&arm.starts_with(parent+"/");}))continue;
                const auto child=m.child316.find(arm);if(child==m.child316.end())return false;
                o.spriteEnabledOverrides.push_back({arm,false});o.nodeActivityOverrides.push_back({child->second,true});}}
        if(d->sourceSecondArmorPresent41){if(!FieldChildren351(m,o,"theSecondArmor",v.secondArmorStage343))return false;}
        else o.hiddenNodePaths.push_back(m.fields351.at("theSecondArmor").front());
        if(m.nodePaths316.contains("LoseDoor"))o.nodeActivityOverrides.push_back({"LoseDoor",!d->sourceSecondArmorPresent41});
    }
    if(FusionPatrolDolphin41Kind(kind))
    {
        if(!z->mHasHead)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.headPaths.begin(),m.headPaths.end());
        if(!z->mHasArm)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.handPaths.begin(),m.handPaths.end());
        if(kind==61&&!NativeSource41ZombieHasFirstArmor(z))
            o.hiddenNodePaths.push_back(m.fields351.at("theFirstArmor").front());
        else if(!FieldChildren351(m,o,"theFirstArmor",v.firstArmorStage))return false;
    }
    if(kind==205||kind==210||kind==219)
    {
        const char* a=kind==205?"11":"yuan1";const char* b=kind==205?"21":"yuan2";const char* c=kind==205?"31":"yuan3";
        for(const auto* name:{a,b,c})if(!m.nodePaths316.contains(name))return false;
        if(v.bodyStage){o.nodeActivityOverrides.push_back({a,false});o.nodeActivityOverrides.push_back({b,v.bodyStage==1});o.nodeActivityOverrides.push_back({c,v.bodyStage==2});}
    }
    if(kind==221&&v.bodyStage&&!FieldChildren351(m,o,"changeSprites",v.bodyStage,true))return false;
    if(kind==236)o.nodeActivityOverrides.push_back({m.fields351.at("shoot").front(),v.isThrow});
    if(FusionLevitationActive41Kind(kind)&&!FieldChildren351(m,o,"changeSprites",v.bodyStage))return false;
    if(kind==224&&!FieldChildren351(m,o,"changeSprites",v.bodyStage))return false;
    if(kind==218)
    {
        const auto held=m.fields351.find("w");if(held==m.fields351.end()||held->second.size()!=1)return false;
        o.nodeActivityOverrides.push_back({held->second.front(),v.bombPresent});
    }
    if(kind==202||kind==204||kind==218||kind==220)
    {
        if(!z->mHasHead)o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.headPaths.begin(),m.headPaths.end());
        if(!z->mHasArm)
        {
            o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),m.handPaths.begin(),m.handPaths.end());
            // TallNut/UltimateFootball/Drown218 ChangeArmSpirte30F780 is empty.
            if(kind==202)for(const auto& arm:m.upperArmPaths)if(!Extra316(m,o,arm,"Resources/zombies/zombie_drown/losearm.asset",1.5f))return false;
        }
        if(kind==202||kind==204)
        {
            if(v.firstArmorStage&&!Extra316(m,o,m.conePath,kind==202?(v.firstArmorStage==1?
                "Resources/zombies/zombie_football/tallnutfootballz/tnf2.asset":"Resources/zombies/zombie_football/tallnutfootballz/tnf3.asset"):
                (v.firstArmorStage==1?"Resources/zombies/intravel/blackfootball/head1.asset":"Resources/zombies/intravel/blackfootball/head2.asset")))return false;
        }
        else if((kind==220||v.firstArmorStage)&&!FieldChildren351(m,o,"theFirstArmor",v.firstArmorStage))return false;
        if(kind==220)
        {
            const auto flags=m.fields351.find("flags");if(flags==m.fields351.end())return false;
            for(const auto& parent:flags->second)
            {
                const auto child=m.child316.find(parent);if(child==m.child316.end())return false;
                o.spriteEnabledOverrides.push_back({parent,v.firstArmorStage==0});o.nodeActivityOverrides.push_back({child->second,v.firstArmorStage!=0});
            }
        }
        // WallNutZ.FirstArmorTakeDamage356B70 clears the reference/HP/type
        // without destroying this GameObject. Keep its last damaged art.
        // Actual base head removal independently removes only tagged nodes.
    }
    return true;
}
bool CatapultPose351(const ZombieModel& m,uint16_t kind,const NativeHeavyZombie313BState& v,FusionAnimationDrawOptions& o)
{
    if(kind==112)
    {
        for(size_t n=3;n<=8;++n)
        {
            const unsigned threshold=n==3?24:n==4?23:n==5?22:n==6?21:20;
            if(v.ammo>threshold)continue;
            if(m.rootChildren.size()<=n)return false;const auto& parent=m.rootChildren[n];const auto c=m.child316.find(parent);if(c==m.child316.end())return false;
            o.spriteEnabledOverrides.push_back({parent,false});o.nodeActivityOverrides.push_back({c->second,true});
        }
        for(size_t n=3;n<=6;++n)if(v.ammo<=7-n)
        {if(m.rootChildren.size()<=n)return false;o.hiddenNodePaths.push_back(m.rootChildren[n]);}
    }
    if(FusionDrownCatapult343Kind(kind))
    {
        if(v.catapultFlags343&1)
        {
            const auto fields=m.fields351.find("damaged");if(fields==m.fields351.end())return false;
            for(const auto& parent:fields->second){const auto c=m.child316.find(parent);if(c==m.child316.end())return false;o.spriteEnabledOverrides.push_back({parent,false});o.nodeActivityOverrides.push_back({c->second,true});}
        }
        for(const auto& pair:{std::pair<const char*,uint8_t>{"weapons",uint8_t(2)},{"weapons2",uint8_t(4)}})if(v.catapultFlags343&pair.second)
        {const auto fields=m.fields351.find(pair.first);if(fields==m.fields351.end())return false;o.hiddenNodePaths.insert(o.hiddenNodePaths.end(),fields->second.begin(),fields->second.end());}
        if(v.armorStage&&!FieldChildren351(m,o,"theFirstArmor",v.armorStage))return false;
    }
    return true;
}

bool BossPose366(const Zombie* z,const ZombieModel& m,Pose316& pose)
{
 const auto* s=GetNativeBoss361State(z);if(!s||!s->initialized||s->failed||!FusionBoss361ViewValid(s->view))return false;
 const auto& v=s->view;pose.collider=v.colliderEnabled;pose.options.rootFlipX=NativeSourceFacingRight41(z);
 const auto child=[&](const char* field,size_t n,bool active)
 {
  const auto f=m.fields351.find(field);if(f==m.fields351.end()||f->second.size()!=1)return false;
  const auto c=m.children316.find(f->second.front());if(c==m.children316.end()||n>=c->second.size())return false;
  pose.options.nodeActivityOverrides.push_back({c->second[n],active});return true;
 };
 const auto renderer=[&](const char* field)
 {pose.options.spriteEnabledOverrides.push_back({m.fields351.at(field).front(),false});};
 const bool low=(v.bodyHistoryMask&2)!=0,mid=(v.bodyHistoryMask&1)!=0;
 if(v.bodyStage)
 {
  for(const char* f:{"thumb","jaw","hand"})
  {renderer(f);if(!child(f,0,v.bodyStage==1)||!child(f,1,v.bodyStage==2))return false;}
  if(v.kind==44)
  {
   renderer("head");if(!child("head",0,v.bodyStage==1)||!child("head",1,v.bodyStage==2))return false;
   if(mid){renderer("foot_inner");if(!child("foot_inner",0,true))return false;}
   if(low){renderer("foot_outter");if(!child("foot_outter",0,true)||!child("head",2,true)||!child("head",3,true))return false;}
  }
  else
  {
   if(!child("head",0,false)||!child("head",1,v.bodyStage==1)||!child("head",2,v.bodyStage==2))return false;
   if(mid&&!child("foot_inner",0,false))return false;
   if(mid&&!child("foot_inner",1,true))return false;
   if(low){renderer("foot_outter");if(!child("foot_outter",0,true)||!child("head",3,true)||!child("head",4,true))return false;}
  }
 }
 if(!child("eye",0,(v.eyeMask&1)!=0)||!child("eye",1,(v.eyeMask&2)!=0))return false;
 pose.options.nodeActivityOverrides.push_back({m.fields351.at("animRV").front(),v.rvVisible});
 if(v.rvAligned)pose.options.nodeWorldPositions.push_back({m.fields351.at("animRV").front(),v.rvOffsetX,v.rvOffsetY});
 // Source eyes start white and no source clip changes their color. ColoredEye
 // writes Color.Lerp(white,black,elapsed/.75), alpha remains one.
 if(v.dying){const float white=1-v.eyeBlackSeconds/.75f;pose.options.spriteColorOverrides.push_back({m.fields351.at("eye").front(),{white,white,white,1}});}
 return true;
}

bool NewPose316(const Zombie* z,const ZombieModel& model,Pose316& out)
{
    const auto* data=GetNativeSourceZombieData(z);const auto* context=GetNativeContext(z?z->mBoard:nullptr);
    if(!data||!context||!CohortPrefab316(data->kind)||!std::isfinite(z->mScaleZombie)||z->mScaleZombie<=0||z->mScaleZombie>8)return false;
    Pose316 pose;pose.options=model.options;pose.pixels=kPixelsPerSourceUnit*z->mScaleZombie;
    if(FusionSourceKirovA41Kind(data->kind)&&data->beforeDying)pose.collider=false;
    float sx=0,sy=0;if(!NativeSourceGroundAnchor313(z,sx,sy)||!std::isfinite(sx)||!std::isfinite(sy)||!std::isfinite(z->mAltitude))return false;
    const auto kind=data->kind;
    if(FusionWaterZombie313Kind(kind))
    {
        const auto* state=State316(z,context->waterZombies313);const char* incoming=nullptr,*outgoing=nullptr;float phase=0,time=0,weight=1;
        if(!state||!GetNativeWaterZombie313Presentation(z,*state,incoming,phase)||!GetNativeWaterZombie313Blend(z,*state,outgoing,time,weight))return false;
        const auto duration=model.durations.find(incoming);if(duration==model.durations.end())return false;
        pose.state=incoming;pose.seconds=phase*duration->second;pose.options.rootFlipX=state->facingRight;pose.collider=state->colliderEnabled;
        if(outgoing)pose.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{outgoing,time,weight};
        if(!FusionDrown313Kind(kind))
        {
            const char* aux=nullptr;float seconds=0,w=0;int layer=-1;
            if(!GetNativeWaterZombie313Auxiliary(z,*state,aux,seconds,w,layer))return false;
            pose.options.extraStates.push_back({aux,seconds,layer,w});
        }

        if(FusionWaterShooter343Kind(kind))
        {
            const char* shot=nullptr,*old=nullptr;float elapsed=0,oldElapsed=0,w=1;
            if(!GetNativeWaterShoot343Presentation(z,shot,elapsed,old,oldElapsed,w))return false;
            const auto* source=FindFusionSourceGraph313(kind);if(!source||source->layerCount!=3)return false;
            // The genuine null state is a no-op sampled from the same baseline.
            // Its state name is retained so additive null<->shoot fades share
            // the established two-pose sampler; no synthetic zero-length clip.
            if(!shot)shot=source->states[state->shoot343.state].name;
            if(state->shoot343.fadeDuration&&!old)old=source->states[state->shoot343.outgoing].name;
            FusionAnimationDrawOptions::ExtraState extra{shot,elapsed,2};
            if(old)extra.baseBlend=FusionAnimationDrawOptions::BaseBlend{old,oldElapsed,w};
            pose.options.extraStates.push_back(std::move(extra));
            if(kind==214)
            {pose.options.nodeActivityOverrides.push_back({model.fields351.at("head1").front(),state->gatlingReady343});
             pose.options.nodeActivityOverrides.push_back({model.fields351.at("head2").front(),!state->gatlingReady343});}
        }
        if(kind==16)
        {
            pose.options.nodeActivityOverrides.push_back({"Zombie_zamboni_2/SmokePos",state->driverStage==2});
            if(state->driverStage>=1&&!Extra316(model,pose.options,"Zombie_zamboni_1","Resources/zombies/zombie_driver/Zombie_zamboni_1_damage1.asset"))return false;
            if(state->driverStage>=2)
            {
                pose.options.spriteReplacements.clear();
                if(!Extra316(model,pose.options,"Zombie_zamboni_1","Resources/zombies/zombie_driver/Zombie_zamboni_1_damage2.asset")||
                   !Extra316(model,pose.options,"Zombie_zamboni_2","Resources/zombies/zombie_driver/Zombie_zamboni_2_damage2.asset"))return false;
            }
        }
        else
        {
            if(!z->mHasHead)pose.options.hiddenNodePaths.insert(pose.options.hiddenNodePaths.end(),model.headPaths.begin(),model.headPaths.end());
            const bool arm=!z->mHasArm&&(!FusionDolphin343Kind(kind)||(state->sourceStatus!=8&&state->sourceStatus!=9));
            if(arm)
            {
                pose.options.hiddenNodePaths.insert(pose.options.hiddenNodePaths.end(),model.handPaths.begin(),model.handPaths.end());
                if(kind==51)
                {
                    // SnowDrown.ChangeArmSpirte6B94D0 disables this Renderer
                    // and activates its actual child0; no external sprite.
                    // Source recursive tag collection stops at a tagged parent.
                    for(const auto& node:model.upperArmPaths)
                    {
                        if(std::any_of(model.upperArmPaths.begin(),model.upperArmPaths.end(),[&](const auto& parent)
                            {return parent!=node&&node.starts_with(parent+"/");}))continue;
                        const auto child=model.child316.find(node);if(child==model.child316.end())return false;
                        pose.options.spriteEnabledOverrides.push_back({node,false});
                        pose.options.nodeActivityOverrides.push_back({child->second,true});
                    }
                }
                else
                {
                    const char* asset=kind==17?"Resources/zombies/zombie_snorkle/Zombie_snorkle_outerarm_upper2.asset":kind==19?
                        "Resources/zombies/zombie_dolphinrider/Zombie_dolphinrider_outerarm_upper2.asset":kind==20?
                        "Resources/zombies/zombie_drown/losearm.asset":"Resources/zombies/zombie_dolphinrider/snowdolphinrider/arm.asset";
                    for(const auto& node:model.upperArmPaths)if(!Extra316(model,pose.options,node,asset,kind==20?1.5f:(kind==27||FusionWaterShooter343Kind(kind))?1.f:0.f))return false;
                }
            }
        }
    }
    else
    {
        if(!GraphPose316(z,pose))return false;
        if(FusionBoss361Kind(kind))
        {if(!BossPose366(z,model,pose))return false;}
        else if(const auto* state=State316(z,context->extendedZombies313))
        {
            pose.options.rootFlipX=state->rootFlip;pose.visible=state->visible;if(kind==57&&!state->visible)pose.collider=false;
            ExtendedMutations316(kind,*state,pose.options);
            if(FusionExtendedZombie347Kind(kind)&&!VariantPose351(z,model,*state,pose.options,pose.state,pose.seconds))return false;
            if(kind==37)
            {
                // The genuine one-source-frame yield then enables every
                // renderer except the retained bone child. No new clock.
                for(const auto& node:model.spriteNodes316)
                    pose.options.spriteEnabledOverrides.push_back({node,node!="Zombie_imp_outerarm_upper/bone"});
                if(!z->mHasHead)pose.options.hiddenNodePaths.insert(pose.options.hiddenNodePaths.end(),model.headPaths.begin(),model.headPaths.end());
                if(!z->mHasArm)
                {
                    pose.options.hiddenNodePaths.insert(pose.options.hiddenNodePaths.end(),model.handPaths.begin(),model.handPaths.end());
                    for(const auto& node:model.upperArmPaths)
                    {
                        pose.options.spriteEnabledOverrides.push_back({node,false});
                        const auto child=model.child316.find(node);if(child==model.child316.end())return false;
                        pose.options.spriteEnabledOverrides.push_back({child->second,true});
                    }
                }
            }
            else if(FusionSnowZombie363Kind(kind))
            {
                if(!z->mHasHead)pose.options.hiddenNodePaths.insert(pose.options.hiddenNodePaths.end(),model.headPaths.begin(),model.headPaths.end());
                if(!z->mHasArm)
                {
                    pose.options.hiddenNodePaths.insert(pose.options.hiddenNodePaths.end(),model.handPaths.begin(),model.handPaths.end());
                    for(const auto& arm:model.upperArmPaths)
                    {
                        const auto child=model.child316.find(arm);if(child==model.child316.end())return false;
                        pose.options.spriteEnabledOverrides.push_back({arm,false});pose.options.nodeActivityOverrides.push_back({child->second,true});
                    }
                }
            }
            else if(kind==208){
                if(!z->mHasHead)pose.options.hiddenNodePaths.insert(pose.options.hiddenNodePaths.end(),model.headPaths.begin(),model.headPaths.end());
                if(!z->mHasArm){pose.options.hiddenNodePaths.insert(pose.options.hiddenNodePaths.end(),model.handPaths.begin(),model.handPaths.end());
                    for(const auto& arm:model.upperArmPaths){pose.options.spriteEnabledOverrides.push_back({arm,false});pose.options.nodeActivityOverrides.push_back({arm+"/arm1_1",true});}}}
            else if(kind==75||kind==239||kind==133||kind==115||kind==116||kind==117||kind==49||kind==114||kind==118)
            {
                if(!z->mHasHead)pose.options.hiddenNodePaths.insert(pose.options.hiddenNodePaths.end(),model.headPaths.begin(),model.headPaths.end());
                if(!z->mHasArm)
                {
                    pose.options.hiddenNodePaths.insert(pose.options.hiddenNodePaths.end(),model.handPaths.begin(),model.handPaths.end());
                    for(const auto& arm:model.upperArmPaths)if(!Extra316(model,pose.options,arm,(kind==75||kind==239||kind==133||kind==115||kind==116||kind==117||kind==49)?"Resources/zombies/image/reanim/Zombie_outerarm_upper2.asset":"Resources/Zombies/Image/reanim/Zombie_outerarm_upper2.asset",4.f))return false;
                }
            }
            else if(kind==25||kind==29||kind==119||kind==213)
            {
                if(!z->mHasHead)pose.options.hiddenNodePaths.insert(pose.options.hiddenNodePaths.end(),model.headPaths.begin(),model.headPaths.end());
                if(!z->mHasArm)
                {
                    pose.options.hiddenNodePaths.insert(pose.options.hiddenNodePaths.end(),model.handPaths.begin(),model.handPaths.end());
                    for(const auto& node:model.upperArmPaths)
                        if(!Extra316(model,pose.options,node,kind==213?"Resources/zombies/image/reanim/Zombie_outerarm_upper2.asset":
                            kind==119?"Resources/Zombies/BalloonZombie/upperarm2.asset":"Resources/zombies/balloonzombie/upperarm2.asset",kind==213?4.f:0.f))return false;
                }
            }
            if(kind==201)
            {
                const auto stage=state->bodyStage;
                if(stage&&!Extra316(model,pose.options,"Zombie_zamboni_1",stage==1?"Resources/Zombies/InTravel/JacksonDriver/damage1.asset":"Resources/Zombies/InTravel/JacksonDriver/damage2.asset"))return false;
                if(stage&&!Extra316(model,pose.options,"Zombie_zamboni_2",stage==1?"Resources/Zombies/InTravel/JacksonDriver/Zombie_zamboni_2_damage1.asset":"Resources/Zombies/InTravel/JacksonDriver/Zombie_zamboni_2_damage2.asset"))return false;
                if(stage==2&&!Extra316(model,pose.options,"Zombie_zamboni_2/lower_front","Resources/zombies/image/reanim/Zombie_outerarm_upper2.asset"))return false;
                if(stage==2&&!Extra316(model,pose.options,"Zombie_zamboni_2/lower_back","Resources/zombies/image/reanim/Zombie_outerarm_upper2.asset"))return false;
                pose.options.nodeActivityOverrides.push_back({"Zombie_zamboni_2/SmokePos",stage==2});
            }
            if(kind==222)
            {
                pose.options.nodeLocalRotations.push_back({"QuickJacksonZombie",(uint32_t(data->sourceStatusLevel)&1U)?std::array<float,4>{0,1,0,0}:std::array<float,4>{0,0,0,1}});
                if(state->bodyStage){pose.options.spriteEnabledOverrides.push_back({"cartop1",false});pose.options.nodeActivityOverrides.push_back({"cartop1/cartop1_1",state->bodyStage==1});pose.options.nodeActivityOverrides.push_back({"cartop1/cartop1_2",state->bodyStage==2});}
                if(state->bodyStage){pose.options.spriteEnabledOverrides.push_back({"back",false});pose.options.nodeActivityOverrides.push_back({"back/back_1",state->bodyStage==1});pose.options.nodeActivityOverrides.push_back({"back/back_2",state->bodyStage==2});}
                if(state->bodyStage){pose.options.spriteEnabledOverrides.push_back({"HAT",false});pose.options.nodeActivityOverrides.push_back({"HAT/HAT_1",state->bodyStage==1});pose.options.nodeActivityOverrides.push_back({"HAT/HAT_2",state->bodyStage==2});}
                if(state->bodyStage){pose.options.spriteEnabledOverrides.push_back({"Zombie_zamboni_2_damage1_2",false});pose.options.nodeActivityOverrides.push_back({"Zombie_zamboni_2_damage1_2/Zombie_zamboni_2_damage1_3",state->bodyStage==1});pose.options.nodeActivityOverrides.push_back({"Zombie_zamboni_2_damage1_2/Zombie_zamboni_2_damage1_4",state->bodyStage==2});}
                if(state->bodyStage){pose.options.spriteEnabledOverrides.push_back({"hand",false});pose.options.nodeActivityOverrides.push_back({"hand/hand_1",state->bodyStage==1});pose.options.nodeActivityOverrides.push_back({"hand/hand_2",state->bodyStage==2});}
                if(state->bodyStage){pose.options.spriteEnabledOverrides.push_back({"3_2",false});pose.options.nodeActivityOverrides.push_back({"3_2/3_3",state->bodyStage==1});pose.options.nodeActivityOverrides.push_back({"3_2/3_4",state->bodyStage==2});}
                if(state->bodyStage){pose.options.spriteEnabledOverrides.push_back({"Credits_speaker \u0436\u2039\u00b7\u0438\u0491\u045c_2",false});pose.options.nodeActivityOverrides.push_back({"Credits_speaker \u0436\u2039\u00b7\u0438\u0491\u045c_2/Credits_speaker",state->bodyStage==1});pose.options.nodeActivityOverrides.push_back({"Credits_speaker \u0436\u2039\u00b7\u0438\u0491\u045c_2/Credits_speaker_1",state->bodyStage==2});}
                if(state->bodyStage){pose.options.spriteEnabledOverrides.push_back({"Credits_speaker_1",false});pose.options.nodeActivityOverrides.push_back({"Credits_speaker_1/Credits_speaker_2",state->bodyStage==1});pose.options.nodeActivityOverrides.push_back({"Credits_speaker_1/Credits_speaker_3",state->bodyStage==2});}
                if(state->bodyStage){pose.options.spriteEnabledOverrides.push_back({"4_2",false});pose.options.nodeActivityOverrides.push_back({"4_2/4_3",state->bodyStage==1});pose.options.nodeActivityOverrides.push_back({"4_2/4_4",state->bodyStage==2});}
                if(state->bodyStage>=1)pose.options.nodeActivityOverrides.push_back({"Credits_light_red_1",false});
                if(state->bodyStage==2)pose.options.nodeActivityOverrides.push_back({"Credits_light_red_2",false});
                if(state->bodyStage==2)pose.options.nodeActivityOverrides.push_back({"Credits_light_yellow",false});
                if(state->bodyStage==2)pose.options.nodeActivityOverrides.push_back({"Credits_speaker_overlay_1",false});
                if(state->bodyStage==2)pose.options.nodeActivityOverrides.push_back({"Credits_speaker_overlay \u0436\u2039\u00b7\u0438\u0491\u045c_1",false});
            }
            if((kind==133||kind==115||kind==116)&&state->squashLaunched363)pose.options.hiddenNodePaths.push_back("Zombie_head/SquashPrefab");
            if(kind==48)
            {
                if(!FieldChildren351(model,pose.options,"theFirstArmor",state->firstArmorStage))return false;
                if(z->mHelmType==HELMTYPE_NONE||z->mHelmHealth<=0)pose.options.hiddenNodePaths.push_back(model.conePath);
            }
            if(kind==114)
            {
                if(state->firstArmorStage&&!Extra316(model,pose.options,model.conePath,state->firstArmorStage==1?"Resources/Zombies/Image/reanim/Zombie_bucket2.asset":"Resources/Zombies/Image/reanim/Zombie_bucket3.asset"))return false;
                if(z->mHelmType==HELMTYPE_NONE||z->mHelmHealth<=0)pose.options.hiddenNodePaths.push_back(model.conePath);
                const auto& shield=model.fields351.at("theSecondArmor").front();
                if(state->secondArmorStage343&&!Extra316(model,pose.options,shield,state->secondArmorStage343==1?"Resources/Zombies/Door/Zombie_screendoor2.asset":"Resources/Zombies/Door/Zombie_screendoor3.asset"))return false;
                if(z->mShieldType==SHIELDTYPE_NONE||z->mShieldHealth<=0)
                {pose.options.hiddenNodePaths.push_back(shield);const auto& hands=model.fields351.at("doorHands");pose.options.hiddenNodePaths.insert(pose.options.hiddenNodePaths.end(),hands.begin(),hands.end());}
            }
            if(kind==118&&state->firstArmorStage&&!FieldChildren351(model,pose.options,"theFirstArmor",state->firstArmorStage))return false;
            if(kind==29&&state->firstArmorStage&&!Extra316(model,pose.options,model.conePath,state->firstArmorStage==1?
                "Resources/zombies/plantzombie/ironNut2.asset":"Resources/zombies/plantzombie/ironNut3.asset"))return false;
            if((kind==43||kind==212)&&state->firstArmorStage)
            {
                // Actual first-armor reference is loaded below from the
                // genuine prefab, independently of the custom body damage.
                if(!model.conePath.empty()&&!Extra316(model,pose.options,model.conePath,state->firstArmorStage==1?
                    "Resources/zombies/jackbox/superjackboxzombie/SuperJackbox_cone2.asset":
                    "Resources/zombies/jackbox/superjackboxzombie/SuperJackbox_cone3.asset"))return false;
            }
            // Base FirstArmorTakeDamage384BA0 destroys the actual helmet.
            // IronBalloon29 overrides it and retains the last sprite instead.
            if((kind==43||kind==212)&&(z->mHelmType==HELMTYPE_NONE||z->mHelmHealth<=0))
                pose.options.hiddenNodePaths.push_back(model.conePath);
        }
        else if(const auto* heavy=State316(z,context->heavyZombies313B))
        {
            // Same source-facing predicate as the heavy gameplay bridge.
            pose.options.rootFlipX=NativeSourceFacingRight41(z);
            if(kind==28&&!heavy->axePresent)pose.options.hiddenNodePaths.push_back("Zombie_digger_pickaxe");
            if(kind==32&&(heavy->lostJumper||heavy->status==0))for(const char* node:{"Zombie_pogo_stick2","Zombie_pogo_stick3"})pose.options.hiddenNodePaths.push_back(node);
            if(FusionLadder313BKind(kind)&&!heavy->ladderVisible)pose.options.hiddenNodePaths.push_back("Zombie_ladder_1");
            if(FusionCatapult343Kind(kind))
            {
                // Source3515B0 permanently switches its damaged renderers.
                // The canonical latch survives a later legitimate heal.
                if(!FusionDrownCatapult343Kind(kind)&&heavy->armorStage)for(size_t index:{size_t(1),size_t(2)})
                {
                    if(model.rootChildren.size()<=index)return false;
                    const auto& parent=model.rootChildren[index];const auto child=model.child316.find(parent);
                    if(child==model.child316.end())return false;
                    pose.options.spriteEnabledOverrides.push_back({parent,false});
                    pose.options.spriteEnabledOverrides.push_back({child->second,true});
                }
            }
            else
            {
                if(!z->mHasHead)pose.options.hiddenNodePaths.insert(pose.options.hiddenNodePaths.end(),model.headPaths.begin(),model.headPaths.end());
                if(!z->mHasArm)
                {
                    pose.options.hiddenNodePaths.insert(pose.options.hiddenNodePaths.end(),model.handPaths.begin(),model.handPaths.end());
                    if(kind==32||kind==34||kind==209)
                    {
                        for(const auto& parent:model.upperArmPaths)
                        {
                            const auto child=model.child316.find(parent);if(child==model.child316.end())return false;
                            const auto sprite=model.sprite316.find(child->second);if(sprite==model.sprite316.end())return false;
                            ReplaceSprite(pose.options,parent,sprite->second);
                        }
                        if(model.rootChildren.empty())return false;
                        const auto& parent=model.rootChildren.front();const auto child=model.child316.find(parent);
                        if(child==model.child316.end())return false;
                        pose.options.spriteEnabledOverrides.push_back({parent,false});
                        pose.options.spriteEnabledOverrides.push_back({child->second,true});
                    }
                    else if(FusionLadder313BKind(kind)||kind==223)
                        for(const auto& parent:model.upperArmPaths)
                        {
                            const auto child=model.child316.find(parent);if(child==model.child316.end())return false;
                            pose.options.spriteEnabledOverrides.push_back({parent,false});
                            pose.options.nodeActivityOverrides.push_back({child->second,true});
                        }
                    else if(kind==28||kind==203)
                        for(const auto& parent:model.upperArmPaths)
                            if(!Extra316(model,pose.options,parent,kind==28?
                                "Resources/zombies/zombie_digger/Zombie_digger_outerarm_upper2.asset":
                                "Resources/zombies/paperzombie/paper_bone1.asset"))return false;
                    // Bungi.ChangeArm30F780 is genuinely empty. Its upper-arm
                    // renderer must not receive an invented base replacement.
                }
            }
            if((kind==112||FusionDrownCatapult343Kind(kind))&&!CatapultPose351(model,kind,*heavy,pose.options))return false;
            if((kind==34||kind==209)&&!BrokenChildren316(model,pose.options,"Zombie_pogo_head",heavy->armorStage))return false;
            if(FusionLadder313BKind(kind))
            {
                if(heavy->ladderVisible&&!BrokenChildren316(model,pose.options,"Zombie_ladder_1",heavy->armorStage))return false;
            }
            if(kind==223&&FusionUsesSource41Zombie(223))
            {
                if(!FieldChildren351(model,pose.options,"changeSprites",heavy->gold.firstStage))return false;
                if(!data->sourceSecondArmorPresent41)pose.options.hiddenNodePaths.push_back("book1");
                else if(!FieldChildren351(model,pose.options,"theSecondArmor",heavy->gold.secondStage))return false;
                pose.options.nodeActivityOverrides.push_back({"LosePaper",heavy->gold.status!=4});
                // FirstArmorTakeDamage clears only its reference/type on lethal
                // damage. Its real helmet/glasses keep their last crack state.
            }
            else if(kind==223)
            {
                if(z->mHelmType==HELMTYPE_NONE||z->mHelmHealth<=0)pose.options.hiddenNodePaths.push_back("Head/GatlingPea_helmet");
                else if(heavy->gold.firstStage)
                    // Genuine UltimatePaper first-armor uses child0 for BOTH lower-third
                    // branches. Preserve that source oddity, not filename order.
                    if(!BrokenChildren316(model,pose.options,"Head/GatlingPea_helmet",1))return false;
                if(z->mShieldType==SHIELDTYPE_NONE||z->mShieldHealth<=0)pose.options.hiddenNodePaths.push_back("book1");
                else if(!BrokenChildren316(model,pose.options,"book1",heavy->gold.secondStage))return false;
            }
            if(kind==203)
            {
                if(z->mShieldHealth<=0||z->mShieldType==SHIELDTYPE_NONE)pose.options.hiddenNodePaths.push_back("Zombie_paper_paper1");
                else if(heavy->gold.secondStage&&!Extra316(model,pose.options,"Zombie_paper_paper1",heavy->gold.secondStage==1?
                    "Resources/Zombies/PlantZombie/Paper/CherryPaper1.asset":"Resources/Zombies/PlantZombie/Paper/CherryPaper2.asset"))return false;
            }
            if(FusionBungeeShared41Kind(kind))
            {
                const auto cord=model.sprite316.find("BungeeCord");if(cord==model.sprite316.end())return false;
                ReplaceSprite(pose.options,"BungeeCord",cord->second);
                auto& replacement=pose.options.spriteReplacements.back();replacement.overrideScale=true;
                replacement.scaleX=heavy->bungee.cordScaleX;replacement.scaleY=heavy->bungee.cordScaleY;replacement.scaleZ=heavy->bungee.cordScaleZ;
                pose.options.spriteEnabledOverrides.push_back({"BungeeCord",true});
                pose.options.nodeActivityOverrides.push_back({"BungeeTarget",heavy->bungee.markerVisible});
                pose.collider=heavy->bungee.status!=24;
            }
            // Native ground clipping is the explicitly approved Digger
            // presentation adaptation for unavailable built-in sprite10905.
            if(kind==28)
            {
                bool mask=false;
                if(!model.animation.TryGetNodeActivity("Mask",mask,pose.state,pose.seconds,nullptr,-1,1,&pose.options))return false;
                if(mask)pose.options.nativeMaskClipBottom=sy-z->mY;
            }
        }
        else return false;
    }
    if(kind==75||FusionPickaxeUnderground41Kind(kind))
    {
        bool mask=false;
        if(!model.animation.TryGetNodeActivity("Mask",mask,pose.state,pose.seconds,nullptr,-1,1,&pose.options))return false;
        if(mask)pose.options.nativeMaskClipBottom=sy-z->mY;
    }
    const bool baseParts=kind==75||kind==50||FusionPatrolDolphin41Kind(kind)||kind==133||kind==115||kind==116||kind==117||kind==209||kind==208||kind==49||FusionSnowZombie363Kind(kind)||kind==114||kind==118||kind==119||kind==17||kind==19||kind==20||kind==27||FusionWaterShooter343Kind(kind)||kind==25||kind==29||kind==37||kind==213||
        kind==28||kind==32||FusionLadder313BKind(kind)||kind==34||FusionBungeeShared41Kind(kind)||kind==203||kind==223||
        kind==202||kind==204||kind==218||kind==220;
    if(baseParts)
    {
        if(model.nodePaths316.contains("LoseHead"))pose.options.nodeActivityOverrides.push_back({"LoseHead",!z->mHasHead});
        if(model.nodePaths316.contains("LoseArm"))pose.options.nodeActivityOverrides.push_back({"LoseArm",!z->mHasArm});
    }
    if(kind==203&&model.nodePaths316.contains("LosePaper"))pose.options.nodeActivityOverrides.push_back({"LosePaper",z->mShieldHealth<=0});
    const int ordinaryAlpha=z->mZombieFade<0?255:int((std::clamp)(255LL*z->mZombieFade/10,0LL,255LL));
    const int alpha=NativeSourceHorseFadeAlpha41(z,ordinaryAlpha);
    if(kind==232||(kind==247&&FusionUsesSource41Zombie(247)))pose.options.colorMultiplierRGBA={255,255,255,alpha}; // Actual UpdateColor override RET; retain own source renderer colors.
    else if(z->mMindControlled)pose.options.colorMultiplierRGBA={128,64,192,alpha};
    else if(z->mChilledCounter>0||z->mIceTrapCounter>0)pose.options.colorMultiplierRGBA={75,75,255,alpha};
    else pose.options.colorMultiplierRGBA={255,255,255,alpha};
    pose.rootX=sx-(pose.options.rootFlipX?-model.shadowX:model.shadowX)*pose.pixels;
    pose.rootY=sy+model.shadowY*pose.pixels-z->mAltitude;
    if(kind==37)pose.options.nodeWorldPositions.push_back({"RealShadow",(sx-pose.rootX)/pose.pixels,(pose.rootY-sy)/pose.pixels});
    if(FusionBungeeShared41Kind(kind))
    {
        const auto* state=State316(z,context->heavyZombies313B);float px=0,py=0;
        if(!state||!NativeSourcePointToBoard313(z->mBoard,state->bungee.targetRow,sy,state->bungee.targetX,state->bungee.markerY,px,py))return false;
        pose.options.nodeWorldPositions.push_back({"BungeeTarget",(px-pose.rootX)/pose.pixels,(pose.rootY-py)/pose.pixels});
    }
    out=std::move(pose);return true;
}


bool SharedPose316(const Zombie* z,const ZombieModel& model,Pose316& out,bool allowFactoryRest=false)
{
    const auto* data=GetNativeSourceZombieData(z);if(!data)return false;
    if(allowFactoryRest&&!z->mNetGhost&&!z->mApp->NetIsClient()&&IsNativeSourceZombieInitializing313(z))
    {
        const auto* graph=GetNativeSourceGraph313(z);
        if(!graph||!graph->initialized)
        {
            float sx=0,sy=0;if(!NativeSourceGroundAnchor313(z,sx,sy))return false;
            Pose316 rest;rest.options=model.options;rest.options.restPoseOnly=true;rest.options.rootFlipX=NativeSourceFacingRight41(z);
            rest.pixels=kPixelsPerSourceUnit*z->mScaleZombie;
            if(!std::isfinite(rest.pixels)||rest.pixels<=0||!std::isfinite(z->mAltitude))return false;
            rest.rootX=sx-(rest.options.rootFlipX?-model.shadowX:model.shadowX)*rest.pixels;
            rest.rootY=sy+model.shadowY*rest.pixels-z->mAltitude;
            out=std::move(rest);return true;
        }
    }
    if(data->kind==60)
    {
        float sx=0,sy=0;if(!NativeSourceGroundAnchor313(z,sx,sy))return false;
        Pose316 pose;pose.options=model.options;pose.options.restPoseOnly=true;pose.pixels=kPixelsPerSourceUnit*z->mScaleZombie;
        pose.rootX=sx-model.shadowX*pose.pixels;pose.rootY=sy+model.shadowY*pose.pixels-z->mAltitude;
        pose.options.nodeRotations.push_back({"",data->projectileAngle60,true});out=std::move(pose);return true;
    }
    if(CohortPrefab316(data->kind))return NewPose316(z,model,out);
    if(!FusionJackbox300Kind(data->kind)&&data->kind!=101&&data->kind!=102&&data->kind!=103&&data->kind!=200&&data->kind!=211&&data->kind!=217)return false;
    const char* name=nullptr;float phase=0,sx=0,sy=0;
    if(!SourcePose273(z,name,phase)||!name||!const_cast<Zombie*>(z)->GetShadowCenter(sx,sy))return false;
    name=PresentationState(model,name);if(!name)return false;
    const auto duration=model.durations.find(name);if(duration==model.durations.end())return false;
    Pose316 pose;pose.state=name;pose.seconds=phase*duration->second;pose.options=model.options;
    SpecialPose(z,model,pose.options);if(!DayPose273(z,model,pose.options))return false;
    pose.options.rootFlipX=const_cast<Zombie*>(z)->IsWalkingBackwards();
    if(!JackboxPose300(z,model,pose.options))return false;
    const int alpha=z->mZombieFade<0?255:int((std::clamp)(255LL*z->mZombieFade/10,0LL,255LL));
    if(z->mMindControlled)pose.options.colorMultiplierRGBA={128,64,192,alpha};
    else if(z->mChilledCounter>0||z->mIceTrapCounter>0)pose.options.colorMultiplierRGBA={75,75,255,alpha};
    else pose.options.colorMultiplierRGBA={255,255,255,alpha};
    pose.pixels=kPixelsPerSourceUnit*z->mScaleZombie;
    pose.rootX=sx-(pose.options.rootFlipX?-model.shadowX:model.shadowX)*pose.pixels;
    pose.rootY=sy+model.shadowY*pose.pixels;
    if(!std::isfinite(pose.rootX)||!std::isfinite(pose.rootY)||!std::isfinite(pose.pixels)||pose.pixels<=0)return false;
    out=std::move(pose);return true;
}
bool SharedKind316(uint16_t kind)
{return kind==60||CohortPrefab316(kind)||FusionJackbox300Kind(kind)||kind==101||kind==102||kind==103||kind==200||kind==211||kind==217;}

}

struct NativeZombieVisuals::Impl
{
    LawnApp* app = nullptr;
    std::map<uint16_t,std::unique_ptr<ZombieModel>> models;
    std::map<uint16_t,std::unique_ptr<ZombiePreviewModel>> previews;
    int pinnedLevel = 0, pinnedDifficulty = 0;
    uint32_t pinnedCycle = 0;
    std::set<uint16_t> campaignPins, livePinRoots, livePins;
    std::set<uint16_t> boxFailures377;
};

NativeZombieVisuals::NativeZombieVisuals() : mImpl(std::make_unique<Impl>()) {}
NativeZombieVisuals::~NativeZombieVisuals() = default;

bool GetNativeZombiePreviewInputs377(uint16_t kind,std::vector<std::string>& paths,std::string& error)
{
    try
    {
        const char* name=PackageName(kind);
        if(!name)throw std::runtime_error("unsupported source Zombie preview inputs");
        const auto packagePath=PackagePath(name);
        FusionAssetInputStream input(packagePath);
        if(!input)throw std::runtime_error("cannot open source Zombie preview inputs");
        const Json package=Json::parse(input);
        std::set<std::string> inputs;
        const auto add=[&](const std::filesystem::path& source)
        {
            const auto actual=source.extension()==".png" ? ResolveFusionTexturePath(source) : ResolveFusionAssetPath(source);
            const auto file=std::filesystem::canonical(actual);
            if(!std::filesystem::is_regular_file(file))throw std::runtime_error("source Zombie preview input is not a regular file");
            const auto utf8=file.generic_u8string();
            inputs.emplace(utf8.begin(),utf8.end());
        };
        add(packagePath);
        // LoadParsed opens every variant, including damaged/hidden replacements.
        // Controller/skin/mask/source proofs are embedded JSON, not external files.
        for(const auto& variant:package.at("spriteVariants"))
            add(packagePath.parent_path()/variant.at("texture").get<std::string>());
        std::vector<std::string> result(inputs.begin(),inputs.end());
        paths.swap(result);error.clear();return true;
    }
    catch(const std::exception& exception){error=exception.what();return false;}
}

bool NativeZombieVisuals::EnsurePreview(LawnApp* app,uint16_t kind,std::string& error)
{
    try
    {
        const char* name=PackageName(kind);
        if(!app||!name||(mImpl->app&&mImpl->app!=app))throw std::runtime_error("unsupported source Zombie preview");
        if(mImpl->previews.contains(kind)){error.clear();return true;}
        const auto path=PackagePath(name);FusionAssetInputStream input(path);
        if(!input)throw std::runtime_error("cannot open source Zombie preview package");
        const Json package=Json::parse(input);
        if(package.at("schema")!=1||(!package.at("ignoredBindings").empty()&&!NativeSourceNpcBindingsDeferred41(kind))||!package.at("omittedInactiveNodes").empty())
            throw std::runtime_error("incomplete source Zombie preview package");
        ValidateSnowPackage41(kind,path,package);
        ValidateNpcPackage41(kind,path,package);
        const char* expected=Npc41(kind)?FindNativeNpc41Model(kind)->prefab:
            SnowKind41(kind)?SnowPrefab41(kind):CohortPrefab316(kind);
        if(!expected)expected=DayPrefab273(kind);
        if(!expected)expected=JackboxPrefab300(kind);
        if(!expected)expected=BatchPrefab282(kind);
        if(expected&&package.at("sourcePrefab")!=expected)throw std::runtime_error("source Zombie preview identity differs");
        auto model=std::make_unique<ZombiePreviewModel>();
        const auto& box=package.at("visualBounds");
        model->bounds={box.at("minX").get<float>(),box.at("maxX").get<float>(),box.at("minY").get<float>(),box.at("maxY").get<float>()};
        if(!std::all_of(model->bounds.begin(),model->bounds.end(),[](float value){return std::isfinite(value);})||
           model->bounds[0]>=model->bounds[1]||model->bounds[2]>=model->bounds[3])throw std::runtime_error("invalid source Zombie preview bounds");
        std::set<int64_t> componentIds;std::vector<int64_t> particles;
        for(const auto& component:package.at("nonRenderingComponents"))
            if(component.at("typeId")==198||component.at("typeId")==199)
            {
                const auto id=component.at("fileId").get<int64_t>();
                const auto serialized=component.at("serializedComponent").get<std::string>();
                const char* type=component.at("typeId")==198?"ParticleSystem:":"ParticleSystemRenderer:";
                if(id<=0||!componentIds.insert(id).second||serialized.find(type)==std::string::npos)
                    throw std::runtime_error("invalid source Zombie preview particle identity");
                particles.push_back(id);
            }
        // These exact serialized IDs are ignored by this presentation-only
        // sampler. Runtime Ensure retains its full native particle preflight.
        if(!model->animation.LoadParsed(app,path.string(),(kind==245||kind==236)?LevitationRenderPackage41(kind,package):package,error,particles))throw std::runtime_error(error);
        model->options.hiddenNodePaths.push_back(package.at("anchors").at("shadow").at("path").get<std::string>());
        for(const auto&sprite:package.at("sprites"))model->spritePaths41.push_back(package.at("nodes").at(sprite.at("node").get<int>()).at("path").get<std::string>());
        for(const auto& state:package.at("controller").at("states"))
            if(state.at("name")=="idle"){model->state="idle";break;}
        if(kind==339)PrepareStormBall33941(app,model->stormBall33941);
        if(model->state.empty())if(const auto* state=model->animation.GetDefaultStateName())model->state=state;
        float x=0,y=0;
        if(!model->animation.TryGetNodeOffset("",x,y,model->state.c_str(),0,nullptr,-1,1,&model->options))
            throw std::runtime_error("source Zombie preview pose unavailable");
        mImpl->previews.emplace(kind,std::move(model));mImpl->app=app;error.clear();return true;
    }
    catch(const std::exception& exception)
    {if(app)app->CleanSharedImages();error=exception.what();return false;}
}

bool NativeZombieVisuals::DrawPreview(Sexy::Graphics* graphics,uint16_t kind,const Sexy::Rect& bounds,float seconds) const
{
    if(!graphics||bounds.mWidth<=0||bounds.mHeight<=0||!std::isfinite(seconds)||seconds<0)return false;
    const auto found=mImpl->previews.find(kind);if(found==mImpl->previews.end())return false;
    const auto& model=*found->second;
    const float pixels=(std::min)(bounds.mWidth/(model.bounds[1]-model.bounds[0]),bounds.mHeight/(model.bounds[3]-model.bounds[2]));
    const float x=bounds.mX+bounds.mWidth*.5f-(model.bounds[0]+model.bounds[1])*.5f*pixels;
    const float y=bounds.mY+bounds.mHeight*.5f+(model.bounds[2]+model.bounds[3])*.5f*pixels;
    graphics->PushState();graphics->ClipRect(bounds);
    model.animation.DrawPose(graphics,x,y,pixels/100,model.state.c_str(),seconds,nullptr,-1,1,&model.options);
    graphics->PopState();return true;
}

bool NativeZombieVisuals::DrawGravePreview41(Sexy::Graphics*g,uint16_t kind,float x,float y,float px,float py,std::span<const FusionMask269View>masks,uint64_t scope)const
{
 if(!g||!scope||!std::isfinite(x+y+px+py))return false;const auto at=mImpl->previews.find(kind);if(at==mImpl->previews.end())return false;
 const auto&model=*at->second;auto options=model.options;options.useBoardBasis=true;options.boardBasis={px,0,0,-py};
 options.useWorldMaskScope=true;options.maskScope=scope;options.worldMasks=masks;options.spriteMaskInteraction41=1;
 for(const auto&path:model.spritePaths41)options.spriteSortingOverrides.push_back({path,0,0});
 // Source CreateZombiePreview explicitly Animator.Play("idle"), speed0.
 model.animation.DrawPose(g,x,y,1,model.state.c_str(),0,nullptr,-1,1,&options);return true;
}

bool NativeZombieVisuals::Ensure(LawnApp* app,uint16_t kind,std::string& error)
{
    Perf377::Scope perf377Ensure(Perf377::Counter::ZombieEnsure);
    std::string location;
    try
    {
        const char* name = PackageName(kind);
        if (!app || !name || (mImpl->app && mImpl->app != app))
            throw std::runtime_error("unsupported source Zombie resource request");
        if (mImpl->models.contains(kind)) { error.clear(); return true; }
        Perf377::Scope perf377Cold(Perf377::Counter::ZombieColdLoad);
        const auto path = PackagePath(name);
        location = path.string()+": ";
        // Allocate the map node and fully load/validate before publishing it.
        std::map<uint16_t,std::unique_ptr<ZombieModel>> pending;
        pending.emplace(kind,LoadModel(app->mBoard,kind,path));
        PoseGolden377::Run(app,kind,*pending.at(kind),path);
        mImpl->models.merge(pending);
        mImpl->app = app;
        error.clear();
        return true;
    }
    catch (const std::exception& exception)
    {
        // Candidate animation refs have already unwound; live models retain theirs.
        if (app) app->CleanSharedImages();
        error = location+exception.what();
        return false;
    }
}

void NativeZombieVisuals::ReleaseUnused(Board* board)
{
    Perf377::Scope perf377(Perf377::Counter::ZombieRelease);
    const auto* context = GetNativeContext(board);
    if (!context || board->mApp != mImpl->app) return;
    std::set<uint16_t> liveRoots;
    for (const auto& [uid,data] : context->sourceZombies)
        if (board->mZombies.DataArrayTryToGet(uid))
        {
            // Allocated native death tails and their factory children still need resources.
            liveRoots.insert(data.kind);
        }
    if (context->adventure.enabled)
    {
        // Resource admission prepared all source row variants before scheduler RNG.
        // Retain that exact current campaign demand until this Board is destroyed;
        // dropping it before a wave also drops collider/root geometry, not only art.
        const auto& run = context->adventure.run;
        if (mImpl->pinnedLevel != run.level || mImpl->pinnedCycle != run.cycle ||
            mImpl->pinnedDifficulty != context->adventure.coopDifficulty)
        {
            FusionCampaign342Plan plan;std::vector<uint16_t> closure;
            if (!BuildFusionCampaign342Plan(run.level,run.cycle,plan,nullptr,context->adventure.coopDifficulty) ||
                !BuildFusionSourceZombieClosure280(plan.possibleKinds,closure)) return;
            mImpl->campaignPins = std::set<uint16_t>(closure.begin(),closure.end());
            mImpl->pinnedLevel = run.level;mImpl->pinnedCycle = run.cycle;
            mImpl->pinnedDifficulty = context->adventure.coopDifficulty;
        }
    }
    else {mImpl->pinnedLevel = 0;mImpl->pinnedCycle = 0;mImpl->pinnedDifficulty = 0;mImpl->campaignPins.clear();}
    if (liveRoots != mImpl->livePinRoots)
    {
        const std::vector<uint16_t> roots(liveRoots.begin(),liveRoots.end());std::vector<uint16_t> closure;
        // Residency only: failed demand cannot authorize releasing admitted resources.
        if (!BuildFusionSourceZombieClosure280(roots,closure)) return;
        mImpl->livePins = std::set<uint16_t>(closure.begin(),closure.end());mImpl->livePinRoots = std::move(liveRoots);
    }
    bool changed = false;
    for(auto it=mImpl->models.begin();it!=mImpl->models.end();)
        if(!mImpl->campaignPins.contains(it->first)&&!mImpl->livePins.contains(it->first))
        {Perf377::Add(Perf377::Counter::ZombieEviction);it=mImpl->models.erase(it);changed=true;}else ++it;
    if (changed) mImpl->app->CleanSharedImages();
}

bool NativeZombieVisuals::Draw(Sexy::Graphics* graphics,Zombie* zombie) const
{
    const auto* data = GetNativeSourceZombieData(zombie);
    const bool cohort=data&&SharedKind316(data->kind);
    const bool canonical=data&&(cohort||Npc41(data->kind)||SnowKind41(data->kind)||FusionJacksonFamily367Kind(data->kind)||FusionJackbox300Kind(data->kind));
    // The native mower locator overlays the real body; it has no own artwork.
    if(canonical&&zombie->mZombiePhase==PHASE_ZOMBIE_MOWERED)return false;
    if (!graphics || !data || zombie->mApp != mImpl->app ||
        int(zombie->mZombieType)!=GetNativeSourceZombieCarrier(data->kind)) return canonical;
    const auto found = mImpl->models.find(data->kind);
    if (found == mImpl->models.end()) return canonical;
    if(cohort)
    {
        Pose316 pose;if(!SharedPose316(zombie,*found->second,pose))return true;
        if(data->kind==339)return DrawStorm33941(graphics,zombie,*found->second,pose);
        if(!pose.visible)return true;
        found->second->animation.DrawPose(graphics,pose.rootX-zombie->mX,pose.rootY-zombie->mY,pose.pixels/100,
            pose.state,pose.seconds,nullptr,-1,1,&pose.options);
        if(data->kind==63||data->kind==45)
        {
            const auto* carrier=GetNativeHeavyZombie313B(zombie);
            if(carrier&&carrier->bungee.setZombie&&!carrier->bungee.deliveryPlaced41)
            {
                const auto child=mImpl->models.find(carrier->deliveryKind);
                if(child==mImpl->models.end())return true;
                const auto& preview=*child->second;auto options=preview.options;options.rootFlipX=pose.options.rootFlipX;
                options.hiddenNodePaths.push_back("Shadow");float sx=0,sy=0;
                if(!GetNativeSourceZombie269NodePoint(zombie,"Shadow",sx,sy))return true;
                // CreateZombiePreview: actual child idle at t0, no AI/clock/collider;
                // its Shadow aligns to the carrier Shadow before parenting.
                const float pixels=kPixelsPerSourceUnit*zombie->mScaleZombie;
                const float x=sx-(options.rootFlipX?-preview.shadowX:preview.shadowX)*pixels;
                const float y=sy+preview.shadowY*pixels;
                preview.animation.DrawPose(graphics,x-zombie->mX,y-zombie->mY,pixels/100,"idle",0,nullptr,-1,1,&options);
            }
        }
        return true;
    }
    if((data->kind==111||data->kind==109)&&!Npc41ParticlesDeferred(data->kind)&&(!zombie->mHasArm||!zombie->mHasHead))
    {
        if(zombie->mZombieAge%100==0)LawnNet::NetTrace("Fusion source nutZombie visual bounded refusal id=%u kind=%u arm=%d head=%d reason=activeLoseArmParticleNotCompiled",zombie->mNetId,data->kind,zombie->mHasArm?1:0,zombie->mHasHead?1:0);
        return true; // Explicit unsupported active-FX state; never draw a Pail alias.
    }
    // This slice has source ground walk/attack/die poses. Native special terminal
    // effects, water/clipping and additive hit flashes keep their existing body.
    const bool swimming=data->kind==11||data->kind==12||data->kind==13||data->kind==14||FusionSubmarineA41Kind(data->kind);
    if ((!swimming&&zombie->mInPool) || (zombie->mZombieHeight != HEIGHT_ZOMBIE_NORMAL&&
        !(swimming&&zombie->mZombieHeight==HEIGHT_DRAGGED_UNDER)) ||
        (zombie->mZombiePhase != PHASE_ZOMBIE_NORMAL && zombie->mZombiePhase != PHASE_ZOMBIE_DYING&&
         !FindSpecialZombie269Profile(data->kind)) ||
        !std::isfinite(zombie->mScaleZombie) ||
        zombie->mScaleZombie <= 0 || zombie->mScaleZombie > 8) return canonical;
    ZombieDrawPosition nativePosition;
    zombie->GetDrawPos(nativePosition);
    // Source swim clips hide the legs and animate the actual duck/whitewater.
    // Applying the native body clip a second time would crop this source pose.
    if (!swimming&&nativePosition.mClipHeight > CLIP_HEIGHT_LIMIT) return canonical;
    const char* state = nullptr;
    float phase = 0, groundX = 0, groundY = 0;
    if (!SourcePose273(zombie,state,phase) || !state)
        return SnowKind41(data->kind)||DayPrefab273(data->kind)!=nullptr||BatchPrefab282(data->kind)!=nullptr||FusionJackbox300Kind(data->kind);
    if(!zombie->GetShadowCenter(groundX,groundY))return canonical;
    if(data->kind==8&&zombie->mShieldHealth<=0&&!zombie->IsDeadOrDying())
        state=zombie->mIsEating?"attack_":data->originSpeed>kFusionZombieWalk2Threshold?"walk1_":"walk_";
    const auto& model = *found->second;
    state=PresentationState(model,state);if(!state)return true;
    const auto duration = model.durations.find(state);
    if (duration == model.durations.end()) return canonical;
    FusionAnimationDrawOptions options = model.options;
    SpecialPose(zombie,model,options);
    if(!DayPose273(zombie,model,options))return true; // Unadmitted Day state never renders a native carrier alias.
    if (!Npc41(data->kind)&&!SnowKind41(data->kind)&&!DayPrefab273(data->kind)&&!FusionJacksonFamily367Kind(data->kind)&&!FusionJackbox300Kind(data->kind)&&!zombie->mHasHead)
        options.hiddenNodePaths.insert(options.hiddenNodePaths.end(),model.headPaths.begin(),model.headPaths.end());
    if (!Npc41(data->kind)&&!SnowKind41(data->kind)&&!DayPrefab273(data->kind)&&!FusionJacksonFamily367Kind(data->kind)&&!FusionJackbox300Kind(data->kind)&&!zombie->mHasArm)
    {
        options.hiddenNodePaths.insert(options.hiddenNodePaths.end(),model.handPaths.begin(),model.handPaths.end());
        for (const auto& path : model.upperArmPaths) ReplaceSprite(options,path,model.damagedArm);
    }
    if ((!Npc41(data->kind)||data->kind==12||data->kind==13)&&(data->kind == 2||data->kind==4||data->kind==12||data->kind==13))
    {
        const auto expected=data->kind==2||data->kind==12?HELMTYPE_TRAFFIC_CONE:HELMTYPE_BUCKET;
        if (zombie->mHelmType != HELMTYPE_NONE && zombie->mHelmType != expected) return false;
        if (zombie->mHelmHealth <= 0 || zombie->mHelmType == HELMTYPE_NONE)
            options.hiddenNodePaths.push_back(model.conePath);
        else
        {
            const int damage = zombie->GetHelmDamageIndex();
            if (damage < 0 || damage > 2) return false;
            if (damage) ReplaceSprite(options,model.conePath,model.damagedCone[damage-1]);
        }
    }
    if(data->kind==8)
    {
        if(zombie->mShieldHealth<=0||zombie->mShieldType==SHIELDTYPE_NONE)
        {options.hiddenNodePaths.push_back(model.shieldPath);options.hiddenNodePaths.insert(options.hiddenNodePaths.end(),model.shieldHandPaths.begin(),model.shieldHandPaths.end());}
        else
        {const int stage=zombie->mShieldHealth<zombie->mShieldMaxHealth/3?2:zombie->mShieldHealth<int(int64_t(zombie->mShieldMaxHealth)*2/3)?1:0;
        if(stage)ReplaceSprite(options,model.shieldPath,model.damagedShield[stage-1]);}
    }
    if(data->kind==111||data->kind==109)
    {
        if(data->firstArmorStage>2)return true;
        // Both source prefabs bind FirstArmor to their actual ZombieHead node.
        // Keep that node's local scale when swapping the damaged armor sprite.
        // Source lethal armor removal
        // leaves its last sprite visible, independently of armor HP/type.
        if(data->firstArmorStage)ReplaceSprite(options,model.headPaths.front(),model.damagedCone[data->firstArmorStage-1]);
    }
    if(data->kind==9)
    {
        if((zombie->mHelmType!=HELMTYPE_NONE&&zombie->mHelmType!=HELMTYPE_FOOTBALL)||data->firstArmorStage>2)return true;
        if(zombie->mHelmType==HELMTYPE_NONE||zombie->mHelmHealth<=0)options.hiddenNodePaths.push_back(model.conePath);
        else if(data->firstArmorStage)ReplaceSprite(options,model.conePath,model.damagedCone[data->firstArmorStage-1]);
    }
    const int alpha = zombie->mZombieFade < 0 ? 255 :
        static_cast<int>((std::clamp)(255LL*zombie->mZombieFade/10,0LL,255LL));
    if (zombie->mMindControlled) options.colorMultiplierRGBA = {128,64,192,alpha};
    else if (zombie->mChilledCounter > 0 || zombie->mIceTrapCounter > 0)
        options.colorMultiplierRGBA = {75,75,255,alpha};
    else options.colorMultiplierRGBA = {255,255,255,alpha};
    options.rootFlipX = zombie->IsWalkingBackwards();
    if(!JacksonPose292(zombie,model,options)||!JackboxPose300(zombie,model,options))return true;
    const float pixels = kPixelsPerSourceUnit*zombie->mScaleZombie;
    const float shadowX = options.rootFlipX ? -model.shadowX : model.shadowX;
    // BeginDraw already supplied entity/camera translation; source root scale is
    // in the package. Reflect the root and its ground anchor together, once.
    model.animation.DrawPose(graphics,groundX-zombie->mX-shadowX*pixels,
        groundY-zombie->mY+model.shadowY*pixels,pixels/100.0f,
        state,phase*duration->second,nullptr,-1.0f,1.0f,&options);
    return true;
}

bool NativeZombieVisuals::Node(const Zombie* zombie,const char* path,float& x,float& y,bool* active,bool actualBodyPose) const
{
    const auto* data=GetNativeSourceZombieData(zombie);
    if(!data||!path||zombie->mApp!=mImpl->app||!std::isfinite(zombie->mScaleZombie)||zombie->mScaleZombie<=0)return false;
    const auto found=mImpl->models.find(data->kind);if(found==mImpl->models.end())return false;
    const auto& model=*found->second;
    if(SharedKind316(data->kind))
    {
        Pose316 pose;if(!SharedPose316(zombie,model,pose,true))
        {
            const char* state=nullptr;float phase=0,sx=0,sy=0;
            const bool source=SourcePose273(zombie,state,phase),shadow=const_cast<Zombie*>(zombie)->GetShadowCenter(sx,sy);
            LawnNet::NetTrace("Fusion source node pose refused kind=%u id=%u path=%s source=%d state=%s phase=%.9g shadow=%d pool=%d height=%d",data->kind,zombie->mNetId,path,source?1:0,state?state:"null",phase,shadow?1:0,zombie->mInPool?1:0,int(zombie->mZombieHeight));
            return false;
        }float nx=0,ny=0;bool enabled=false;
        if(active)
        {
            FusionAnimationPoseQuery377 query;
            if(!model.animation.TryGetPoseQuery377(path,0,query,pose.state,pose.seconds,nullptr,-1,1,&pose.options))return false;
            nx=query.nodeTransform[4];ny=query.nodeTransform[5];enabled=query.nodeActive;
        }
        else if(!model.animation.TryGetNodeOffset(path,nx,ny,pose.state,pose.seconds,nullptr,-1,1,&pose.options))return false;
        const float px=pose.rootX+nx*pose.pixels,py=pose.rootY-ny*pose.pixels;
        if(!std::isfinite(px)||!std::isfinite(py))return false;x=px;y=py;if(active)*active=enabled;return true;
    }
    const char* state=nullptr;float phase=0,sx=0,sy=0;
    if(!(actualBodyPose?SourceBodyPose276(zombie,state,phase):SourcePose273(zombie,state,phase))||!state||
       !const_cast<Zombie*>(zombie)->GetShadowCenter(sx,sy))return false;
    state=PresentationState(model,state);if(!state)return false;
    const auto duration=model.durations.find(state);if(duration==model.durations.end())return false;
    auto options=model.options;SpecialPose(zombie,model,options);if(!DayPose273(zombie,model,options))return false;
    options.rootFlipX=const_cast<Zombie*>(zombie)->IsWalkingBackwards();
    if(!JacksonPose292(zombie,model,options)||!JackboxPose300(zombie,model,options))return false;
    float nx=0,ny=0;
    if(active)
    {
        FusionAnimationPoseQuery377 query;
        if(!model.animation.TryGetPoseQuery377(path,0,query,state,phase*duration->second,nullptr,-1,1,&options))return false;
        nx=query.nodeTransform[4];ny=query.nodeTransform[5];*active=query.nodeActive;
    }
    else if(!model.animation.TryGetNodeOffset(path,nx,ny,state,phase*duration->second,nullptr,-1,1,&options))return false;
    const float pixels=kPixelsPerSourceUnit*zombie->mScaleZombie;
    x=sx-(options.rootFlipX?-model.shadowX:model.shadowX)*pixels+nx*pixels;
    y=sy+model.shadowY*pixels-ny*pixels;
    return std::isfinite(x)&&std::isfinite(y);
}

bool NativeZombieVisuals::Box313(const Zombie* zombie,FusionAnimationBoxCollider303& result,float* rootX,float* rootY) const
{
    const auto* data=GetNativeSourceZombieData(zombie);if(!data)return false;
    const auto unavailable=[&](const char* reason)
    {
        if(Perf377::Enabled()&&mImpl->boxFailures377.insert(data->kind).second)
            LawnNet::NetTrace("FUSION_PERF377_BOX_UNAVAILABLE kind=%u reason=%s id=%u phase=%d models=%zu",
                data->kind,reason,zombie->mNetId,int(zombie->mZombiePhase),mImpl->models.size());
        return false;
    };
    if(zombie->mApp!=mImpl->app)return unavailable("application-mismatch");
    const auto found=mImpl->models.find(data->kind);
    if(found==mImpl->models.end())return unavailable("missing-model");
    if(!found->second->rootBox313)return unavailable("missing-root-collider");
    const auto& model=*found->second;
    if(bool(rootX)!=bool(rootY))return false;
    const bool root=rootX!=nullptr;float x=0,y=0;
    FusionAnimationPoseQuery377 query;
    FusionAnimationBoxCollider303 pending;
    if(SharedKind316(data->kind))
    {
        Pose316 pose;if(!SharedPose316(zombie,model,pose,true))return unavailable("shared-pose");
        if(!model.animation.TryGetPoseQuery377(root?"":nullptr,model.rootBox313,query,pose.state,pose.seconds,nullptr,-1,1,&pose.options))return unavailable("shared-collider-sample");
        pending=query.collider;
        if(root&&pending.enabled&&pending.nodeActive&&pose.collider){x=pose.rootX+query.nodeTransform[4]*pose.pixels;y=pose.rootY-query.nodeTransform[5]*pose.pixels;}
        pending.enabled=pending.enabled&&pose.collider;
    }
    else
    {
        const char* state=nullptr;float phase=0;
        if(!SourcePose273(zombie,state,phase)||!state)return unavailable("source-pose");
        state=PresentationState(model,state);if(!state)return unavailable("state-alias");
        const auto duration=model.durations.find(state);if(duration==model.durations.end())return unavailable("state-duration");
        auto options=model.options;SpecialPose(zombie,model,options);
        if(!DayPose273(zombie,model,options))return unavailable("day-pose");
        options.rootFlipX=const_cast<Zombie*>(zombie)->IsWalkingBackwards();
        if(!JacksonPose292(zombie,model,options))return unavailable("jackson-pose");
        if(!JackboxPose300(zombie,model,options))return unavailable("jackbox-pose");
        if(!model.animation.TryGetPoseQuery377(root?"":nullptr,model.rootBox313,query,state,phase*duration->second,nullptr,-1,1,&options))return unavailable("collider-sample");
        pending=query.collider;
        if(root&&pending.enabled&&pending.nodeActive)
        {
            float sx=0,sy=0;if(!const_cast<Zombie*>(zombie)->GetShadowCenter(sx,sy))return false;
            const float pixels=kPixelsPerSourceUnit*zombie->mScaleZombie;
            x=sx-(options.rootFlipX?-model.shadowX:model.shadowX)*pixels+query.nodeTransform[4]*pixels;
            y=sy+model.shadowY*pixels-query.nodeTransform[5]*pixels;
        }
    }
    if(root&&pending.enabled&&pending.nodeActive&&(!std::isfinite(zombie->mScaleZombie)||zombie->mScaleZombie<=0||!std::isfinite(x)||!std::isfinite(y)))return false;
    result=pending;if(root){*rootX=x;*rootY=y;}return true;
}
bool NativeZombieVisuals::MiasmaRootCollider41(const Zombie* zombie,std::array<MiasmaPoint41,8>& points,uint8_t& count,bool& active,bool sourceColOnly) const
{return MiasmaRootCore41(zombie,points,count,active,sourceColOnly,false);}
bool NativeZombieVisuals::MiasmaRootCore41(const Zombie* zombie,std::array<MiasmaPoint41,8>& points,uint8_t& count,bool& active,bool sourceColOnly,bool allocated) const
{
    points={};count=0;active=false;
    const auto* data=GetNativeSourceZombieData(zombie);
    if(!data||!zombie->mBoard||zombie->mApp!=mImpl->app||zombie->mApp->mBoard!=zombie->mBoard||(!allocated&&zombie->mDead)||int(zombie->mZombieType)!=GetNativeSourceZombieCarrier(data->kind))return false;
    const auto shape=FindMiasmaRootShape41(data->kind);const auto found=mImpl->models.find(data->kind);
    if(shape.size()<3||shape.size()>points.size()||found==mImpl->models.end()||!found->second->miasmaRootAdmitted41)return false;
    const auto& model=*found->second;Pose316 pose;
    if(SharedKind316(data->kind))
    {if(!SharedPose316(zombie,model,pose,true))return false;}
    else
    {
        const char* state=nullptr;float phase=0,sx=0,sy=0;
        if(!SourcePose273(zombie,state,phase)||!state||!const_cast<Zombie*>(zombie)->GetShadowCenter(sx,sy))return false;
        if(data->kind==8&&zombie->mShieldHealth<=0&&!const_cast<Zombie*>(zombie)->IsDeadOrDying())
            state=zombie->mIsEating?"attack_":data->originSpeed>kFusionZombieWalk2Threshold?"walk1_":"walk_";
        state=PresentationState(model,state);if(!state)return false;
        const auto duration=model.durations.find(state);if(duration==model.durations.end())return false;
        pose.state=state;pose.seconds=phase*duration->second;pose.options=model.options;
        SpecialPose(zombie,model,pose.options);if(!DayPose273(zombie,model,pose.options))return false;
        pose.options.rootFlipX=const_cast<Zombie*>(zombie)->IsWalkingBackwards();
        if(!JacksonPose292(zombie,model,pose.options)||!JackboxPose300(zombie,model,pose.options))return false;
        pose.pixels=kPixelsPerSourceUnit*zombie->mScaleZombie;
        pose.rootX=sx-(pose.options.rootFlipX?-model.shadowX:model.shadowX)*pose.pixels;
        pose.rootY=sy+model.shadowY*pose.pixels;
    }
    if(!std::isfinite(pose.pixels)||pose.pixels<=0||!std::isfinite(pose.rootX)||!std::isfinite(pose.rootY))return false;
    FusionAnimationPoseQuery377 query;
    if(!model.animation.TryGetPoseQuery377("",model.miasmaAnimatedBox41?model.rootBox313:0,query,pose.state,pose.seconds,nullptr,-1,1,&pose.options))return false;
    std::array<MiasmaPoint41,8> pending{};
    for(std::size_t i=0;i<shape.size();++i)
    {
        auto local=shape[i];
        if(model.miasmaAnimatedBox41)
        {
            if(shape.size()!=4)return false;
            local={query.collider.localOffset[0]+((i==0||i==3)?-.5f:.5f)*query.collider.localSize[0],
                   query.collider.localOffset[1]+(i<2?-.5f:.5f)*query.collider.localSize[1]};
        }
        const auto& m=query.nodeTransform;const float scale=model.miasmaRootScale41;
        // Four pinned4.1 root scales changed without any root-scale curves.
        // Adapt only collider linear basis; retain placed root/instance factors.
        // Editor root position is already overwritten by SamplePose (as Draw).
        pending[i]={pose.rootX+pose.pixels*(scale*(m[0]*local.x+m[2]*local.y)+m[4]),
                    pose.rootY-pose.pixels*(scale*(m[1]*local.x+m[3]*local.y)+m[5])};
        if(!std::isfinite(pending[i].x)||!std::isfinite(pending[i].y))return false;
    }
    points=pending;count=uint8_t(shape.size());
    active=data->sourceColliderEnabled41&&query.nodeActive&&pose.collider&&(sourceColOnly?!NativeSourceDeathIgnoresGarlic313(zombie):GetNativeFusionZombieStatus(zombie)!=1)&&
        (!model.miasmaAnimatedBox41||(query.collider.enabled&&query.collider.nodeActive));
    return true;
}
bool NativeZombieVisuals::Matrix313(const Zombie* zombie,const char* path,std::array<float,6>& result) const
{
    const auto* data=GetNativeSourceZombieData(zombie);if(!data||!path||zombie->mApp!=mImpl->app)return false;
    const auto found=mImpl->models.find(data->kind);if(found==mImpl->models.end())return false;
    const auto& model=*found->second;Pose316 pose;
    if(SharedKind316(data->kind))
    {if(!SharedPose316(zombie,model,pose,true))return false;}
    else
    {
        const char* state=nullptr;float phase=0,sx=0,sy=0;
        if(!SourcePose273(zombie,state,phase)||!state||!const_cast<Zombie*>(zombie)->GetShadowCenter(sx,sy))return false;
        if(data->kind==8&&zombie->mShieldHealth<=0&&!const_cast<Zombie*>(zombie)->IsDeadOrDying())
            state=zombie->mIsEating?"attack_":data->originSpeed>kFusionZombieWalk2Threshold?"walk1_":"walk_";
        state=PresentationState(model,state);if(!state)return false;
        const auto duration=model.durations.find(state);if(duration==model.durations.end())return false;
        pose.state=state;pose.seconds=phase*duration->second;pose.options=model.options;
        SpecialPose(zombie,model,pose.options);if(!DayPose273(zombie,model,pose.options))return false;
        pose.options.rootFlipX=const_cast<Zombie*>(zombie)->IsWalkingBackwards();
        if(!JacksonPose292(zombie,model,pose.options)||!JackboxPose300(zombie,model,pose.options))return false;
        pose.pixels=kPixelsPerSourceUnit*zombie->mScaleZombie;
        pose.rootX=sx-(pose.options.rootFlipX?-model.shadowX:model.shadowX)*pose.pixels;
        pose.rootY=sy+model.shadowY*pose.pixels;
    }
    std::array<float,6> value;
    if(!model.animation.TryGetNodeTransform(path,value,pose.state,pose.seconds,nullptr,-1,1,&pose.options))return false;
    const std::array<float,6> pending{pose.pixels*value[0],-pose.pixels*value[1],pose.pixels*value[2],-pose.pixels*value[3],
        pose.rootX+pose.pixels*value[4],pose.rootY-pose.pixels*value[5]};
    if(!std::all_of(pending.begin(),pending.end(),[](float f){return std::isfinite(f);}))return false;
    result=pending;return true;
}

bool NativeZombieVisuals::SupportsSmall41(uint16_t kind) const
{const auto i=mImpl->models.find(kind);return i!=mImpl->models.end()&&i->second->smallProjection41;}
bool CanProjectNativeSourceSmall41(Board* board,uint16_t kind)
{const auto* c=GetNativeContext(board);return c&&c->zombieVisuals&&c->zombieVisuals->SupportsSmall41(kind);}
bool NativeZombieVisuals::ProvesZeroAnimatorRoot41(const Zombie* zombie) const
{
    const auto* data=GetNativeSourceZombieData(zombie);
    if(!data||zombie->mApp!=mImpl->app||!FusionUsesSource41Zombie(data->kind))return false;
    const auto found=mImpl->models.find(data->kind);if(found==mImpl->models.end())return false;
    const auto& model=*found->second;
    if(model.animation.ProvesZeroAnimatorRootDelta41(nullptr))return true; // Actual applyRootMotion=false.
    if(SharedKind316(data->kind)){
        Pose316 pose;if(!SharedPose316(zombie,model,pose,true))return false;
        return model.animation.ProvesZeroAnimatorRootDelta41(pose.state,nullptr,-1,&pose.options);
    }
    const char* state=nullptr;float phase=0;
    if(!SourceBodyPose276(zombie,state,phase,false)||!state)return false;
    state=PresentationState(model,state);if(!state)return false;
    auto options=model.options;SpecialPose(zombie,model,options);
    if(!DayPose273(zombie,model,options)||!JacksonPose292(zombie,model,options)||!JackboxPose300(zombie,model,options))return false;
    return model.animation.ProvesZeroAnimatorRootDelta41(state,nullptr,-1,&options);
}
bool ProvesZeroNativeSourceAnimatorRoot41(const Zombie* zombie)
{
    if(!zombie||!zombie->mApp||zombie->mApp->NetIsClient()||zombie->mApp->mBoard!=zombie->mBoard)return false;
    const auto* context=GetNativeContext(zombie->mBoard);
    return context&&context->zombieVisuals&&context->zombieVisuals->ProvesZeroAnimatorRoot41(zombie);
}

bool NativeZombieVisuals::CanQueryRoot(uint16_t kind) const
{
    const auto found=mImpl->models.find(kind);
    if(found==mImpl->models.end())return false;
    const auto& model=*found->second;
    if(!std::isfinite(model.shadowX)||!std::isfinite(model.shadowY)||model.durations.empty())return false;
    // Load already selected the real required states for this source model.
    // Money, armored walkers and vehicles do not universally own walk2.
    for(const auto& [state,duration]:model.durations)
    {
        float x=0,y=0;
        if(!std::isfinite(duration)||duration<0||!model.animation.TryGetNodeOffset("",x,y,state.c_str(),0,nullptr,-1,1,&model.options)||
            !std::isfinite(x)||!std::isfinite(y))return false;
    }
    return true;
}

bool CanQueryNativeSourceZombieRoot273(Board* board,uint16_t kind)
{
    const auto* context=GetNativeContext(board);
    return context&&context->zombieVisuals&&context->zombieVisuals->CanQueryRoot(kind);
}

bool EnsureNativeSourceZombieVisuals(Board* board,uint16_t kind,std::string* error)
{
    auto* context = GetNativeContext(board);
    if (!context)
    { if (error) *error = "native Fusion Zombie context is unavailable"; return false; }
    std::string failure;
    if (context->zombieVisuals)
    {
        const bool ok = context->zombieVisuals->Ensure(board->mApp,kind,failure);
        if (error) *error = failure;
        return ok;
    }
    try
    {
        auto pending = std::make_unique<NativeZombieVisuals>();
        if (!pending->Ensure(board->mApp,kind,failure))
        { if (error) *error = failure; return false; }
        context->zombieVisuals = std::move(pending);
        if (error) error->clear();
        return true;
    }
    catch (const std::exception& exception)
    { if (error) *error = exception.what(); return false; }
}

bool DrawNativeSourceZombiePreview(Board* board,Sexy::Graphics* graphics,uint16_t kind,const Sexy::Rect& bounds,float seconds)
{
    auto* context=GetNativeContext(board);if(!context||!board->mApp)return false;
    if(!context->zombieVisuals)context->zombieVisuals=std::make_unique<NativeZombieVisuals>();
    std::string error;
    return context->zombieVisuals->EnsurePreview(board->mApp,kind,error)&&
        context->zombieVisuals->DrawPreview(graphics,kind,bounds,seconds);
}

void ReleaseUnusedNativeSourceZombieVisuals(Board* board)
{
    auto* context = GetNativeContext(board);
    if (context && context->zombieVisuals) context->zombieVisuals->ReleaseUnused(board);
}

bool DrawNativeSourceZombie(Sexy::Graphics* graphics,Zombie* zombie)
{
    auto* context = GetNativeContext(zombie ? zombie->mBoard : nullptr);
    const auto* data=GetNativeSourceZombieData(zombie);
    if(data&&(SharedKind316(data->kind)||SnowKind41(data->kind)||FusionJacksonFamily367Kind(data->kind))&&(!context||!context->zombieVisuals))return true;
    return context && context->zombieVisuals && context->zombieVisuals->Draw(graphics,zombie);
}
bool GetNativeSourceZombie269NodePoint(const Zombie* zombie,const char* path,float& x,float& y)
{
    auto* context=GetNativeContext(zombie?zombie->mBoard:nullptr);
    return context&&context->zombieVisuals&&context->zombieVisuals->Node(zombie,path,x,y);
}
bool GetNativeSourceZombie269NodeActivity(const Zombie* zombie,const char* path,bool& active)
{
    float x=0,y=0;auto* context=GetNativeContext(zombie?zombie->mBoard:nullptr);
    return context&&context->zombieVisuals&&context->zombieVisuals->Node(zombie,path,x,y,&active);
}
bool GetNativeSourceZombieLimbBirthPoint276(const Zombie* zombie,const char* path,float& x,float& y)
{
    auto* context=GetNativeContext(zombie?zombie->mBoard:nullptr);
    return context&&context->zombieVisuals&&context->zombieVisuals->Node(zombie,path,x,y,nullptr,true);
}
bool GetNativeSourceZombieBox313(const Zombie* zombie,FusionAnimationBoxCollider303& result)
{
    const auto* context=GetNativeContext(zombie?zombie->mBoard:nullptr);
    return context&&context->zombieVisuals&&context->zombieVisuals->Box313(zombie,result);
}
bool GetNativeSourceZombieBody313(const Zombie* zombie,FusionAnimationBoxCollider303& result,float& rootX,float& rootY)
{
    const auto* context=GetNativeContext(zombie?zombie->mBoard:nullptr);
    return context&&context->zombieVisuals&&context->zombieVisuals->Box313(zombie,result,&rootX,&rootY);
}
bool QueryNativeSourceRawRootCollider41(const Zombie*z,std::array<MiasmaPoint41,8>&points,uint8_t&count,bool&active)
{
 points={};count=0;active=false;if(!z||!z->mApp||z->mApp->mBoard!=z->mBoard||!z->mBoard||z->mBoard->mApp!=z->mApp)return false;
 auto*app=z->mApp;auto*b=z->mBoard;const auto*d=GetNativeSourceZombieData(z);const auto*c=GetNativeContext(b);
 const auto lifetime=GetNativeContextLifetimeSerial41(b);
 if(!d||!d->instanceToken||!FusionUsesSource41Zombie(d->kind)||!c||!c->zombieVisuals||!lifetime||!IsNativeFusionBoard(b))return false;
 const auto token=d->instanceToken,epoch=c->epoch,uid=b->mZombies.DataArrayGetID(const_cast<Zombie*>(z));if(!uid||b->mZombies.DataArrayTryToGet(uid)!=z)return false;
 const bool result=c->zombieVisuals->MiasmaRootCollider41(z,points,count,active,true);
 if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=lifetime){points={};count=0;active=false;return false;}
 c=GetNativeContext(b);auto*current=b->mZombies.DataArrayTryToGet(uid);const auto*data=GetNativeSourceZombieData(current);
 if(!c||c->epoch!=epoch||current!=z||!data||data->instanceToken!=token){points={};count=0;active=false;return false;}return result;
}
bool QueryNativeMiasmaRootCollider41(const Zombie* zombie,std::array<MiasmaPoint41,8>& points,uint8_t& count,bool& active)
{
    points={};count=0;active=false;
    const auto* context=zombie?GetNativeContext(zombie->mBoard):nullptr;
    const bool result=context&&context->zombieVisuals&&context->zombieVisuals->MiasmaRootCollider41(zombie,points,count,active,NativeSourceHorseRiderDefersBase41(zombie));
    if(result&&NativeWater268ZombieCaptured(zombie))active=false;return result;
}
bool QueryNativeSourceZombieShadowAllocated41(const NativePoisonRecipient41&key,float& x,float& y)
{
 auto*z=ResolveNativePoisonRecipient41(key);float px=0,py=0;
 if(!z||!FusionUsesSource41Zombie(key.kind)||!GetNativeSourceZombie269NodePoint(z,"Shadow",px,py)||
    ResolveNativePoisonRecipient41(key)!=z||!std::isfinite(px)||!std::isfinite(py))return false;
 x=px;y=py;return true;
}
bool QueryNativeSourceZombieColCenter41(const Zombie* zombie,float& x,float& y,bool& active)
{
    x=y=0;active=false;
    if(!zombie||!zombie->mApp||zombie->mApp->NetIsClient())return false;
    const auto* context=GetNativeContext(zombie->mBoard);
    std::array<MiasmaPoint41,8> points{};uint8_t count=0;
    if(!context||!context->zombieVisuals||!context->zombieVisuals->MiasmaRootCollider41(zombie,points,count,active,true)||!count)return false;
    float left=points[0].x,right=left,top=points[0].y,bottom=top;
    for(uint8_t i=1;i<count;++i){left=(std::min)(left,points[i].x);right=(std::max)(right,points[i].x);top=(std::min)(top,points[i].y);bottom=(std::max)(bottom,points[i].y);}
    x=(left+right)*.5f;y=(top+bottom)*.5f;return std::isfinite(x)&&std::isfinite(y);
}
namespace {
bool QuerySourceZombieBoundsPoint41(const Zombie* zombie,float& x,float& y,bool upper)
{
    x=y=0;
    if(!zombie||!zombie->mApp||!zombie->mBoard||zombie->mApp->NetIsClient()||zombie->mNetGhost||zombie->mApp->mBoard!=zombie->mBoard)return false;
    auto* board=zombie->mBoard;auto* app=zombie->mApp;const auto* context=GetNativeContext(board);const auto* source=GetNativeSourceZombieData(zombie);
    const uint64_t lifetime=GetNativeContextLifetimeSerial41(board);
    if(!context||!context->zombieVisuals||!source||!source->instanceToken||!lifetime||!FusionUsesSource41Zombie(source->kind))return false;
    const auto epoch=context->epoch,token=source->instanceToken,uid=board->mZombies.DataArrayGetID(const_cast<Zombie*>(zombie));
    if(!uid||board->mZombies.DataArrayTryToGet(uid)!=zombie)return false;
    const auto same=[&](){
        if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=lifetime)return false;
        const auto*c=GetNativeContext(board);auto*z=board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
        return c&&c->epoch==epoch&&z==zombie&&d&&d->instanceToken==token;
    };
    if(NativeSourceDeathIgnoresGarlic313(zombie)){
        // This is the existing real col-destruction state. Missing geometry,
        // pose failure and disabled col never select the null fallback.
        if(!GetNativeSourceZombie269NodePoint(zombie,"Shadow",x,y)||!same())return false;
        y-=.5f*float(GetNativeFusionPixelsY(board));return std::isfinite(x)&&std::isfinite(y);
    }
    std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool enabled=false;
    if(!context->zombieVisuals->MiasmaRootCore41(zombie,points,count,enabled,true,true)||!count||!same())return false;
    float left=points[0].x,right=left,top=points[0].y,bottom=top;
    for(uint8_t i=1;i<count;++i){left=(std::min)(left,points[i].x);right=(std::max)(right,points[i].x);top=(std::min)(top,points[i].y);bottom=(std::max)(bottom,points[i].y);}
    x=(left+right)*.5f;y=upper?top:(top+bottom)*.5f;return std::isfinite(x)&&std::isfinite(y);
}
}
bool QueryNativeSourceZombieColliderCenter41(const Zombie*z,float&x,float&y)
{return QuerySourceZombieBoundsPoint41(z,x,y,false);}
bool QueryNativeSourceZombieColliderPosition41(const Zombie*z,float&x,float&y)
{return QuerySourceZombieBoundsPoint41(z,x,y,true);}
bool GetNativeSourceZombieMatrix313(const Zombie* zombie,const char* path,std::array<float,6>& result)
{
    const auto* context=GetNativeContext(zombie?zombie->mBoard:nullptr);
    return context&&context->zombieVisuals&&context->zombieVisuals->Matrix313(zombie,path,result);
}

}
