#include "FusionSourcePeaPult41Rules.h"
#include "FusionWaterPlants267Rules.h"
#include "FusionSourceMelonScaredy1500_41Rules.h"
#include "FusionSourceUltimateMelon914_41Rules.h"
#include "FusionSourceBamboo41Rules.h"
#include "FusionSourceReactive41Rules.h"
#include "FusionSourceCaltrop41Rules.h"
#include "FusionNative.h"
#include "FusionSeaLantern267Rules.h"
#include "FusionBasePlantRules.h"
#include "FusionAttributeClock41Rules.h"
#include "FusionDefenderRules.h"
#include "FusionLobberRules.h"
#include "FusionBatchActionRules.h"
#include "FusionSourceUmbrella41.generated.h"
#include "FusionSourceSquash41Rules.h"

namespace LawnFusion
{
SeedType GetNativeSeedForPlant(FusionPlantId kind)
{
    if(kind==937&&FusionUsesSource41Plant(937))return SEED_UMBRELLA;
    if(SourceOrdinaryCurse3500Kind41(kind)&&FusionUsesSource41Plant(kind))return kind==3501?SEED_SUNFLOWER:kind==3502?SEED_PUMPKINSHELL:SEED_PEASHOOTER;
    if(kind==313&&FusionUsesSource41Plant(313))return SEED_TORCHWOOD;
    if(kind==217&&FusionUsesSource41Plant(217))return SEED_TALLNUT;
    if(kind==958&&FusionUsesSource41Plant(958))return SEED_CATTAIL;
    if(kind==223&&FusionUsesSource41Plant(223))return SEED_WALLNUT;
    if(kind==904&&FusionUsesSource41Plant(904))return SEED_FUMESHROOM;
    if(kind==910&&FusionUsesSource41Plant(910))return SEED_GLOOMSHROOM;
    if(kind==942&&FusionUsesSource41Plant(kind))return SEED_PEASHOOTER;
    if(SourceHypnoCattail993Kind41(kind)&&FusionUsesSource41Plant(kind))return SEED_PEASHOOTER;
    if(kind==227&&FusionUsesSource41Plant(227))return SEED_PEASHOOTER;
    if(SourcePresentGift41Kind(kind)&&FusionUsesSource41Plant(kind))return kind==229?SEED_BLOVER:SEED_PEASHOOTER;
    if(kind==220&&FusionUsesSource41Plant(220))return SEED_PEASHOOTER;
    if(kind==973&&FusionUsesSource41Plant(973))return SEED_PEASHOOTER;
    if(kind==1487&&FusionUsesSource41Plant(1487))return SEED_SPIKEROCK;
    if(kind==233&&FusionUsesSource41Plant(233))return SEED_CHERRYBOMB;
    if(kind==1370&&FusionUsesSource41Plant(1370))return SEED_PUFFSHROOM;
    if(kind==1495&&FusionUsesSource41Plant(1495))return SEED_UMBRELLA;
    if(kind==1409&&FusionUsesSource41Plant(kind))return SEED_CABBAGEPULT;
    if(SourceSolarLunar41Kind(kind)&&FusionUsesSource41Plant(kind))return SEED_CABBAGEPULT;
    if(SourceCabbageCannon41Kind(kind)&&FusionUsesSource41Plant(kind))return SEED_COBCANNON;
    if(kind==943&&FusionUsesSource41Plant(943))return SEED_KERNELPULT;
    if(kind==932&&FusionUsesSource41Plant(932))return SEED_TORCHWOOD;
    if(FusionUsesSource41Plant(kind)&&SourceWallNut41SpeedKind(kind))return SEED_WALLNUT;
    if(FusionUsesSource41Plant(kind)&&SourceGrave41Kind(kind))return SEED_PEASHOOTER;
    if(FusionUsesSource41Plant(kind)&&(kind==1007||kind==1364))return SEED_POTATOMINE;
    if(FusionUsesSource41Plant(kind)&&(SourceShooterTail5Kind41(kind)||kind==312||kind==979))return SEED_PEASHOOTER;
    if(FusionUsesSource41Plant(kind)&&SourceDirectShooterTail8Kind41(kind))return SEED_PEASHOOTER;
    if(FusionUsesSource41Plant(kind)&&SourceLanternPea41Kind(kind))return SEED_PEASHOOTER;
    if(FusionUsesSource41Plant(kind)&&FindSourceShooter33Profile41(kind))return SEED_PEASHOOTER;
    if(FusionUsesSource41Plant(kind)&&SourceGatling41Kind(kind))return kind==1407?SEED_PUMPKINSHELL:SEED_PEASHOOTER;
    if(FusionUsesSource41Plant(kind)&&SourceLichen41Kind(kind))return SEED_SPIKEWEED;
    if(FusionUsesSource41Plant(kind)&&(kind==40||kind==305||kind==364||kind==957||kind==981||kind==1277||kind==1384||kind==1212||kind==977||kind==990||kind==992||kind==995))return SEED_PEASHOOTER;
    if(FusionUsesSource41Plant(kind)&&(kind==1365||kind==1449||kind==1450))return SEED_HYPNOSHROOM;
    if(FusionUsesSource41Plant(kind)&&SourceCherryRunner41Kind(kind))return SEED_JALAPENO;
    if(kind==1286&&FusionUsesSource41Plant(kind))return SEED_MELONPULT;
    if(FusionUsesSource41Plant(kind)&&(kind==1359||kind==1360||kind==1361||kind==1356||kind==1488))return SEED_PEASHOOTER;
    if(kind==1292||kind==1331)return FusionUsesSource41Plant(kind)?SEED_PEASHOOTER:SEED_NONE;
    if(FusionUsesSource41Plant(kind)&&(kind==976||kind==311||kind==1457))return SEED_STARFRUIT;
    if(FusionUsesSource41Plant(kind)&&kind==310)return SEED_WALLNUT;
    if(FusionUsesSource41Plant(kind)&&kind==1324)return SEED_PUMPKINSHELL;
    if(FusionUsesSource41Plant(kind)&&SourceSeedEffect41Kind(kind))return SEED_PEASHOOTER;
    if(FusionUsesSource41Plant(kind)&&SourceBombExtra41Kind(kind))return SEED_PEASHOOTER;
    if(FusionUsesSource41Plant(kind)&&SourcePlainPlant41Kind(kind))return SEED_PEASHOOTER;
    if(FusionUsesSource41Plant(kind)&&kind==1374)return SEED_PEASHOOTER;
    if(FusionUsesSource41Plant(kind)&&SourceSpruce41Kind(kind))return SEED_PEASHOOTER;
    if(FusionUsesSource41Plant(kind)&&(kind==234||kind==1003||kind==1010||kind==1236||kind==1257||kind==1355))return SEED_WALLNUT;
    if(FusionUsesSource41Plant(kind)&&(kind==1444||kind==1164||kind==1352||kind==1190||SourcePumpkin41Kind(kind)))return SEED_PUMPKINSHELL;
    if(FusionUsesSource41Plant(kind)&&SourceShooterGroup41Kind(kind))return kind==1306?SEED_GATLINGPEA:kind==1330||kind==1485||kind==1497?SEED_THREEPEATER:SEED_FUMESHROOM;
    if(FusionUsesSource41Plant(kind)&&(kind==936||kind==978))return SEED_FLOWERPOT;
    if(kind==950&&FusionUsesSource41Plant(950))return SEED_LILYPAD;
    if(FusionUsesSource41Plant(kind)&&SourceProducer41Kind(kind))return SEED_SUNFLOWER;
    if((kind==1297||kind==1305)&&FusionUsesSource41Plant(kind))return SEED_SEASHROOM;
    if(kind==1249&&FusionUsesSource41Plant(kind))return SEED_POTATOMINE;
    if((kind==1313||kind==1255||kind==1310||kind==1285)&&FusionUsesSource41Plant(kind))return SEED_WALLNUT;
    if(kind==308&&FusionUsesSource41Plant(kind))return SEED_TALLNUT;
    if(kind==1266&&FusionUsesSource41Plant(kind))return SEED_WALLNUT;
    if(FusionUsesSource41Plant(kind)&&(kind==1396||kind==1397))return kind==1396?SEED_FUMESHROOM:SEED_SCAREDYSHROOM;
    if(FusionUsesSource41Plant(kind)&&SourceDerivedFume41Kind(kind))return SEED_FUMESHROOM;
    if(FusionUsesSource41Plant(kind)&&SourceLantern41Kind(kind))return kind==1195?SEED_FLOWERPOT:kind==1309?SEED_WALLNUT:SEED_PLANTERN;
    if((kind==938||kind==1333)&&FusionUsesSource41Plant(kind))return SEED_HYPNOSHROOM;
    if(FusionUsesSource41Plant(kind)&&FusionSource41BucketPlant(kind))return SEED_WALLNUT;
    if(FusionUsesSource41Plant(kind)){if(kind==1282||kind==1391)return SEED_TORCHWOOD;if(kind==1288)return SEED_PUMPKINSHELL;}
    if(kind==1461&&FusionUsesSource41Plant(1461))return SEED_STARFRUIT;
    if(FusionUsesSource41Plant(kind)&&kind>=1267&&kind<=1270)return SEED_PEASHOOTER;
    if((kind==1394||kind==1389||kind==1197||kind==1430||kind==1421||kind==1199)&&FusionUsesSource41Plant(kind))return SEED_TORCHWOOD;
    if(SourceLotus41Kind(kind)&&FusionUsesSource41Plant(kind))return SEED_MARIGOLD;
    if((kind==240||kind==303)&&FusionUsesSource41Plant(kind))return SEED_SUNFLOWER;
    if(FusionUsesSource41Plant(kind)&&SourceBamboo41Kind(kind))return SEED_WALLNUT;
    if(FusionUsesSource41Plant(kind)&&SourceBlover41Kind(kind))return SEED_BLOVER;
    if(FusionUsesSource41Plant(kind)&&SourceContactMine41Kind(kind))return SEED_POTATOMINE;
    if(kind==1173&&FusionUsesSource41Plant(kind))return SEED_JALAPENO;
    if(kind==1336&&FusionUsesSource41Plant(kind))return SEED_JALAPENO;
    if(kind==1427&&FusionUsesSource41Plant(kind))return SEED_CACTUS;
    if(kind==951&&FusionUsesSource41Plant(951))return SEED_CHOMPER;
    if(kind==941&&FusionUsesSource41Plant(941))return SEED_TANGLEKELP;
    if(FusionUsesSource41Plant(kind)&&SourceTangle41MainKind(kind))return SEED_TANGLEKELP;
    if(SourceThreePeaterLeaf41Kind(kind)&&FusionUsesSource41Plant(kind))return SEED_THREEPEATER;
    if(kind==1150&&FusionUsesSource41Plant(kind))return SEED_GOLD_MAGNET;
    if(kind==1307&&FusionUsesSource41Plant(kind))return SEED_STARFRUIT;
    if(kind==236&&FusionUsesSource41Plant(kind))return SEED_WALLNUT;
    if(kind==1372&&FusionUsesSource41Plant(kind))return SEED_FLOWERPOT;
    if(kind==1237&&FusionUsesSource41Plant(kind))return SEED_TANGLEKELP;
    if(kind==1377&&FusionUsesSource41Plant(kind))return SEED_TANGLEKELP;
    if(FusionUsesSource41Plant(kind)&&SourceDoomShooter41MainKind(kind))return kind==1440?SEED_THREEPEATER:SEED_PEASHOOTER;
    if(FusionUsesSource41Plant(kind)&&(kind==930||kind==972))return SEED_PEASHOOTER;
    if(FusionUsesSource41Plant(kind)&&SourceMine41Kind(kind))return SEED_POTATOMINE;
    if(FusionUsesSource41Plant(kind)&&SourceIceInstant41Kind(kind))return SEED_ICESHROOM;
    if(FusionUsesSource41Plant(kind)&&FindSourceCaltrop41Profile(kind))return SourceCaltrop41Rock(kind)?SEED_SPIKEROCK:SEED_SPIKEWEED;
    if(FusionUsesSource41Plant(kind)&&kind==1204)return SEED_UMBRELLA;
    if(FusionUsesSource41Plant(kind)&&SourceCornUmbrella41Kind(kind))return kind==1301?SEED_PEASHOOTER:SEED_UMBRELLA;
    if(FusionUsesSource41Plant(kind)&&SourceUmbrella41MainKind(kind))return SEED_UMBRELLA;
    if(FusionUsesSource41Plant(kind)&&FindSourceSquash41Profile(kind))return kind==1392?SEED_SEASHROOM:SEED_SQUASH;
    if(FusionUsesSource41Plant(kind)&&FusionSource41SmallPuffPlant(kind))
        return FusionSource41SmallPuffWaterPlant(kind)?SEED_SEASHROOM:SEED_PUFFSHROOM;
    if(FusionUsesSource41Plant(kind)&&SourceFreePeaTap41Kind(kind))return SEED_PEASHOOTER;
    if(FusionUsesSource41Plant(kind)&&(SourceSniper41Kind(kind)||kind==1208))return SEED_PEASHOOTER;
    if(kind==1425&&FusionUsesSource41Plant(kind))return SEED_PEASHOOTER;
    if(FusionUsesSource41Plant(kind)&&FindSourceFurnace41Profile(kind))return SEED_INSTANT_COFFEE;
    if(kind==36&&FusionUsesSource41Plant(kind))return SEED_PEASHOOTER;
    if(kind==1328&&FusionUsesSource41Plant(kind))return SEED_THREEPEATER;
    if(FusionUsesSource41Plant(kind)&&FusionSource41LobberPlant(kind))
    {
        const auto* profile=FindFusionSource41LobberProfile(kind);
        return profile->nativeType==PROJECTILE_KERNEL?SEED_KERNELPULT:
            profile->nativeType==PROJECTILE_MELON?SEED_MELONPULT:SEED_CABBAGEPULT;
    }
    if(FusionUsesSource41Plant(kind) && (kind==1319 || kind==1322 || kind==1412 || kind==1385 || kind==1386 || kind==1387 || kind==1388))return SEED_PEASHOOTER;

    switch(kind)
    {
    case 900:return SEED_HYPNOSHROOM;
    case 938:return SEED_NONE; // Actual boss dependencies remain gated.
    case 253:return SEED_SUNFLOWER;
    case 937:return SEED_UMBRELLA;
    case 300:case 909:return SEED_STARFRUIT;
    case 926:return SEED_CATTAIL;
    case 918:return SEED_PEASHOOTER;
    case 1056:return SEED_TANGLEKELP;
    case 243:return SEED_PEASHOOTER;
    case 248:return SEED_SQUASH;
    case 256:return SEED_IMITATER;
    case 241:return SEED_INSTANT_COFFEE;
    case 242:case 254:return SEED_PEASHOOTER;
    case 249:return SEED_STARFRUIT;
    case 34:return SEED_PLANTERN;
    case 1174:return SEED_CHOMPER;
    case 1151:return SEED_WALLNUT;
    case 244:case 250:return SEED_CHERRYBOMB;
    case 245:return SEED_IMITATER;
    case 1175:return SEED_SEASHROOM;
    case 251:if(FusionUsesSource41Plant(251))return SEED_WALLNUT;break;
    case 255:return SEED_WALLNUT;
    case 917:case 1041:return SEED_HYPNOSHROOM;
    case 928:return SEED_DOOMSHROOM;
    case 1147:case 905:return SEED_WALLNUT;
    case 944:if(FusionUsesSource41Plant(944))return SEED_MAGNETSHROOM;break;
    case 1150:case 1157:case 1166:return SEED_MAGNETSHROOM;
    case 1164:case 911:case 922:case 1110:case 1169:return SEED_PUMPKINSHELL;
    case 912:return SEED_BLOVER;
    case 1178:return SEED_TORCHWOOD;
    case 1082:case 1084:case 920:return SEED_BLOVER;
    case 961:if(FusionUsesSource41Plant(961))return SEED_BLOVER;break;
    case 998:if(FusionUsesSource41Plant(998))return SEED_BLOVER;break;
    case 1244:if(FusionUsesSource41Plant(1244))return SEED_BLOVER;break;
    case 1093:case 1094:case 1095:case 1104:return SEED_STARFRUIT;
    case 910:return SEED_GLOOMSHROOM;
    case 930:return SEED_SCAREDYSHROOM;
    case 1026:case 924:return SEED_PUFFSHROOM;
    case 934:return SEED_CABBAGEPULT;
    case 25:case 1100:case 1101:return SEED_MAGNETSHROOM;
    case 1102:return SEED_BLOVER;
    case 1092:case 1097:case 1098:case 1099:case 935:return SEED_PUMPKINSHELL;
    case 1154:return SEED_SUNFLOWER;
    case 15:case 1049:case 1050:case 1051:case 1066:case 1156:return SEED_TANGLEKELP;
    case 252:case 1067:case 1068:case 1069:return SEED_CATTAIL;
    case 1076:return SEED_CACTUS;
    case 1083:case 1085:return SEED_STARFRUIT;
    case 1337:if(FusionUsesSource41Plant(1337))return SEED_SPIKEWEED;break;
    case 218:if(FusionUsesSource41Plant(218))return SEED_TORCHWOOD;break;
    case 1417:if(FusionUsesSource41Plant(1417))return SEED_SPIKEWEED;break;
    case 1459:if(FusionUsesSource41Plant(1459))return SEED_PUFFSHROOM;break;
    case 1458:if(FusionUsesSource41Plant(1458))return SEED_CHOMPER;break;
    case 915:if(FusionUsesSource41Plant(915))return SEED_COBCANNON;break;
    case 953:if(FusionUsesSource41Plant(953))return SEED_COBCANNON;break;
    case 964:if(FusionUsesSource41Plant(964))return SEED_COBCANNON;break;
    case 1120:case 1122:case 1123:case 1132:case 915:return SEED_COBCANNON;
    case 1139:return SEED_KERNELPULT;
    case 1142:case 914:return SEED_MELONPULT;
    case 1013:case 903:case 921:return SEED_CHOMPER;
    case 33:case 1177:return SEED_PEASHOOTER;
    case 1129:case 1162:return SEED_WALLNUT;
    default:break;
    }
    if(FusionLily267PlantKind(kind)||(kind==1473&&FusionUsesSource41Plant(1473)))return SEED_LILYPAD;
    if (const auto* defender = FindFusionDefenderProfile(kind))
    {
        switch (defender->family)
        {
        case FusionDefenderFamily::WallNut: return SEED_WALLNUT;
        case FusionDefenderFamily::TallNut: return SEED_TALLNUT;
        case FusionDefenderFamily::Pot: return SEED_FLOWERPOT;
        case FusionDefenderFamily::Pumpkin: return SEED_PUMPKINSHELL;
        }
    }
    if (const auto* action = FindFusionBatchActionProfile(kind))
    {
        switch (action->family)
        {
        case FusionBatchActionFamily::Hypno: return SEED_HYPNOSHROOM;
        case FusionBatchActionFamily::Passive: return SEED_WALLNUT; // Neutral native body; source art/HP/tags own the actor.
        case FusionBatchActionFamily::Doom: return SEED_DOOMSHROOM;
        case FusionBatchActionFamily::Jalapeno: return SEED_JALAPENO;
        case FusionBatchActionFamily::Squash: return SEED_SQUASH;
        case FusionBatchActionFamily::Caltrop: return SEED_SPIKEWEED;
        case FusionBatchActionFamily::Threepeater: return SEED_THREEPEATER;
        case FusionBatchActionFamily::Scaredy:
        case FusionBatchActionFamily::AdaptiveFume: return SEED_SCAREDYSHROOM;
        }
    }
    switch (kind)
    {
    case 927:return SEED_PEASHOOTER;
    case 1007:return SEED_POTATOMINE;
    case 1172:case 1158:case 904:return SEED_FUMESHROOM;
    case 919:case 1047:return SEED_THREEPEATER;
    case 902:case 932:case 948:return SEED_TORCHWOOD;
    case 1103:return SEED_CACTUS;
    case 19:return SEED_SEASHROOM;
    case 1078:return SEED_SEASHROOM;
    case 1077:return SEED_SUNSHROOM;
    case 906:return SEED_SPIKEROCK;
    case 931:return SEED_WALLNUT;
    case 913:case 925:return SEED_TALLNUT;
    case 936:return SEED_FLOWERPOT;
    case 1181:case 1176:case 1086:return SEED_BLOVER;
    case 30:case 916:case 923:case 1148:case 1115:case 1127:case 1128:case 1131:case 1143:case 1144:case 1185:case 1186:return SEED_UMBRELLA;
    case 0:
    case 901:
    case 907:
    case 933:
    case 1005:
    case 1001:
    case 1004:
    case 1008:
    case 1017:
    case 1018:
    case 1019:
    case 1030:
    case 1032:
    case 1065:
    case 1090:
    case 1108:
    case 1153:
    case 908:
    case 1034:
    case 1035:
    case 1105:
    case 1106:
    case 1020:
    case 1152:
    case 1107:
    case 1109:
    case 1161:
    case 1165:
    case 1167:
    case 1168:
    case 1096:
    case 1183:
    case 1191:
    case 929:
    case 1000: return SEED_PEASHOOTER;
    case 1:
    case 1188:
    case 1187: return SEED_SUNFLOWER;
    case 1033: return SEED_TWINSUNFLOWER;
    case 2: return SEED_CHERRYBOMB;
    case 3:
    case 1003:
    case 1010:
    case 1162:
    case 1021:
    case 1006: return SEED_WALLNUT;
    case 4: return SEED_POTATOMINE;
    case 1009:
    case 1163: return SEED_POTATOMINE;
    case 1002: return SEED_CHERRYBOMB;
    case 5:
    case 1011:
    case 1015:
    case 1012:
    case 1014:
    case 1192:
    case 1241:case 1335:case 1456:case 1462:case 1486:
    case 1016: return SEED_CHOMPER;
    case 6:
    case 1170:
    case 1036:
    case 1044: return SEED_PUFFSHROOM;
    case 7:
    case 1159:
    case 1160:
    case 1023:
    case 1037:
    case 1043:
    case 1046: return SEED_FUMESHROOM;
    case 10: return SEED_ICESHROOM;
    case 18:
    case 1052:
    case 1053:
    case 1055:
    case 1059:
    case 1182: return SEED_TORCHWOOD;
    case 1061: return SEED_SPIKEWEED;
    case 20: return SEED_PLANTERN;
    case 22:
    case 1080: return SEED_BLOVER;
    case 1091: return SEED_PUMPKINSHELL;
    case 1173:
    case 1179: return SEED_JALAPENO;
    case 21:
    case 1079: return SEED_CACTUS;
    case 1081: return SEED_STARFRUIT;
    case 1031: return SEED_SUNSHROOM;
    case 1060:case 1074:case 1075:return SEED_SPIKEROCK;
    case 1070:case 1071:case 1072:return SEED_GLOOMSHROOM;
    case 23: return SEED_STARFRUIT;
    case 29: return SEED_GARLIC;
    case 26:
    case 1118:
    case 1135:
    case 1134:
    case 1111: return SEED_CABBAGEPULT;
    case 28:
    case 1117:
    case 1113:
    case 1138:
    case 1121: return SEED_KERNELPULT;
    case 32:
    case 1119:
    case 1126:
    case 1149:
    case 1141:
    case 1124: return SEED_MELONPULT;
    case 1116: return SEED_WINTERMELON;
    case 31:
    case 1140: return SEED_MARIGOLD;
    default:
    // Source receivers own all gameplay and art; this seed allocates the
    // existing native Plant/seed-bank carrier for each admitted family.
    if(FusionUsesSource41Plant(kind)){
        if(SourceTower41Kind(kind))return kind==353||kind==367?SEED_WALLNUT:SEED_PEASHOOTER;
        if(SourceSeaMine41Kind(kind))return SEED_POTATOMINE;
        if(SourceReactive41MainKind(kind)||SourceTumble41Kind(kind)||FindSourceSniperLeaves41Profile(kind)||
           FindSourceUltimateMelon914Profile41(kind)||FindSourcePeaPult41Profile(kind)||FindSourceMelonScaredy1500_41Profile(kind)||FindSourceCactus4_41Profile(kind)||FindSourceSeaMelee5_41Profile(kind)||FindSourceShooterGrowth3_41Profile(kind)||FindSourceShooterGraphLeaf41Profile(kind)||
           SourceGatlingLeaf41Kind(kind)||SourceSPThree41Kind(kind)||kind==1484||kind==1423||kind==1271||kind==1432||kind==1471)
            return SEED_PEASHOOTER;
    }
        return SEED_NONE;
    }
}

bool IsNativeBasePlantKind(FusionPlantId kind)
{
    if(kind==937&&FusionUsesSource41Plant(937))return true;
    if(kind==944&&FusionUsesSource41Plant(944))return true;
    if(kind==942&&FusionUsesSource41Plant(kind))return true;
    if(SourceHypnoCattail993Kind41(kind)&&FusionUsesSource41Plant(kind))return true;
    if(kind==227&&FusionUsesSource41Plant(227))return true;
    if(SourcePresentGift41Kind(kind)&&FusionUsesSource41Plant(kind))return true;
    if(kind==220&&FusionUsesSource41Plant(220))return true;
    if(SourceGiftUtility41Kind(kind)&&FusionUsesSource41Plant(kind))return true;
    if(FusionUsesSource41Plant(kind)&&SourceGrave41Kind(kind))return true; // Actual standalone source239/361 cards; genuine receiver already admitted.
    if(FusionUsesSource41Plant(kind)&&FusionSource41BucketPlant(kind))return true;
    if((kind==35||kind==1234||kind==5004)&&FusionUsesSource41Plant(kind))return true;
    return (kind==36&&FusionUsesSource41Plant(kind))||kind==250||kind==243||kind==248||kind==256||kind==241||kind==244||kind==245||kind<=15||kind==25 || kind == 33 || kind == 16 || kind == 17 || kind == 18 || kind == 19 || kind == 30 ||
        kind == 20 || kind == 21 || kind == 22 || kind == 23 || kind == 24 || kind == 26 || kind == 27 || kind == 28 || kind == 29 || kind == 31 || kind == 32;
}
}
