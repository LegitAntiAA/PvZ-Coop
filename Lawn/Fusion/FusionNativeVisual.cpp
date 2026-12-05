#include "FusionAssetIO.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionSourceMine41Geometry.generated.h"
#include "FusionNativeLaserUmbrella937_41.h"
#include "FusionNativeIFVIronPuff942_41.h"
#include "FusionNativePainting210_41.h"
#include "FusionSourceCannonBirthCollider41.h"
#include "FusionNativeVector219_41.h"
#include "FusionNativeDeathChomper956_41.h"
#include "FusionNativeUltimateGatling927_41.h"
#include "FusionNativeUltimateMagnet944_41.h"
#include "FusionNativeUltimateCattail958_41.h"
#include "FusionNativeDiamondImitater227_41.h"
#include "FusionNativeApple223_41.h"
#include "FusionNativeUltimateFume904_41.h"
#include "FusionNativeUltimateGloom910_41.h"
#include "FusionNativeIFVBlover961_41.h"
#include "FusionNativeSuperFurnace1234_41.h"
#include "FusionNativeBigChomper951_41.h"
#include "FusionNativePinkOnion973_41.h"
#include "FusionNativeKelpRemainder41.h"
#include "FusionNativeThornsAloes1409_41.h"
#include "FusionNativeSolarLunar41.h"
#include "FusionWaterPlants267Rules.h"
#include "FusionNativePuffSquash1370_41.h"
#include "FusionNativeSquashRemainder41.h"
#include "FusionSourceSquashRemainder41Art.h"
#include "FusionNativeGoldSquashShadow41.h"
#include "FusionNativeCabbageCaltrop1417_41.h"
#include "FusionNativePudding218_41.h"
#include "FusionNativeUltimateTorch41.h"
#include "FusionNativeUltimateStar909_41.h"
#include "FusionNativeHolyStar311_41.h"
#include "FusionNativeAbyssSword300_41.h"
#include "FusionNativePuffChomper1459_41.h"
#include "FusionNativeSquashTail4_41.h"
#include "FusionNativeKelpMine1232_41.h"
#include "FusionNativeFumeChomper1458_41.h"
#include "FusionNativeCaltropKelp1237_41.h"
#include "FusionNativeCaltropPot1372_41.h"
#include "FusionNativePrism34_41.h"
#include "FusionNativeGiftUtility41.h"
#include "FusionNativeGoldScaryPot220_41.h"
#include "FusionNativePresentGift41.h"
#include "FusionNativeBigSpike1487_41.h"
#include "FusionNativeFrozenPear236_41.h"
#include "FusionNativeSunStar1307_41.h"
#include "FusionNativeGoldMagnet1150_41.h"
#include "FusionNativeThreeSquash1047_41.h"
#include "FusionNativeThreeMine1240_41.h"
#include "FusionNativeUltimateCannon915_41.h"
#include "FusionNativeUltimateExplodeCannon953_41.h"
#include "FusionNativeUltimateChomper41.h"
#include "FusionNativeUltimateMelon964_41.h"
#include "FusionNativeIronStrike41.h"
#include "FusionNativeMagnetSquashNut5008_41.h"
#include "FusionSourceFrozenBulletVisual41.h"
#include "FusionNativeLittleSquash41.h"
#include "FusionNativeBloverUmbrella1204_41.h"
#include "FusionNativeLotusAloes1227_41.h"
#include "FusionNativePeaPult41.h"
#include "FusionNativeMelonScaredy1500_41.h"
#include "FusionNativeUltimateMelon914_41.h"
#include "FusionNativeUltimateCorn943_41.h"
#include "FusionNativeCabbageCannon41.h"
#include "FusionSourceUltimateMelon914_41Rules.h"
#include "FusionNativeElementWallNut41.h"
#include "FusionNativeTemporalWallNut41.h"
#include "FusionNativeWallNut41.h"
#include "FusionNativeWallNutWeapons41.h"
#include "FusionNativeCornUmbrella41.h"
#include "FusionNativePlantwalker41.h"
#include "FusionNativeTower41.h"
#include "FusionNativeLantern41.h"
#include "FusionSourcePumpkin41Rules.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeSpruce41.h"
#include "FusionNativeGeneratedLobber41.h"
#include "FusionNativeReactive41.h"
#include "FusionNativePumpinerChest41.h"
#include "FusionNativeVisualPlantPair41.h"
#include "FusionNativeTreasureMine1296_41.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeVisual.h"
#include "FusionSourceField41.h"
#include "FusionNativeAdventure273.h"
#include "FusionPerf377.h"
#include "FusionNativePlantDisable363.h"
#include "FusionNativeCapturedSourcePlant314.h"
#include "FusionNative.h"
#include "FusionNativePlacement.h"
#include "FusionNativeEffects269.h"
#include "FusionNativeZombiePreflight280.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionNativeCherryShooter.h"
#include "FusionNativeBasePlants.h"
#include "FusionBasePlantRules.h"
#include "FusionNativeLobber.h"
#include "FusionGeneratedKernel41Rules.h"
#include "FusionNativeCornFume41.h"
#include "FusionNativeSpring940_41.h"
#include "FusionGeneratedLobber41Rules.h"
#include "../Net/NetPresentation.h"
#include "FusionNativeDefender.h"
#include "FusionNativeBatchActions.h"
#include "FusionNativeRecipientShooters.h"
#include "FusionNativeShooterBatch.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionNativeAction266.h"
#include "FusionNativeEconomy.h"
#include "FusionNativeShooter267.h"
#include "FusionNativeAction267.h"
#include "FusionNativeUmbrellaBatch.h"
#include "FusionSourceUmbrella41.generated.h"
#include "FusionNativeSeaLantern267.h"
#include "FusionChomperRules.h"
#include "FusionNativeRollingProjectile.h"
#include "FusionRollingProjectileRules.h"
#include "FusionShooterTiming.h"
#include "FusionProducerRules.h"
#include "FusionNativeEquipment268.h"
#include "FusionNativeTools268.h"
#include "FusionNativeCannon268.h"
#include "FusionNativeWater268.h"
#include "FusionNativeChomper268.h"
#include "FusionNativeExtras268.h"
#include "FusionNativeStar269.h"
#include "FusionNativeBloverFamily3_41.h"
#include "FusionNativeBloverRemainder41.h"
#include "FusionSourceCabbageFume1369_41.h"
#include "FusionNativeDoom269.h"
#include "FusionNativeHypno269.h"
#include "FusionNativeSolar269.h"
#include "FusionNativeCompanions269.h"
#include "FusionNativeEmbeddedEffects269.h"
#include "FusionNativeWorldRemainder269.h"
#include "FusionNativeLastPlants269.h"
#include "FusionNativeSummonPlants269.h"
#include "FusionNativeMorePlants269.h"
#include "FusionNativeMorePlants269Backend.h"
#include "FusionNativeWorldActors269.h"
#include "FusionNativeLaserConnections269.h"
#include "FusionNativeRemainingPlants269.h"
#include "FusionChomper268Rules.h"
#include "FusionExtras268Rules.h"
#include "FusionAnimation.h"
#include "FusionNativeRigMesh41.h"
#include "FusionNativeHypnoCattail993_41.h"
#include "FusionNativeZombieVisual.h"
#include "FusionCampaign342Rules.h"
#include "FusionRecipe.h"
#include "../Board.h"
#include "../Cutscene.h"
#include "../Plant.h"
#include "../Projectile.h"
#include "../Coin.h"
#include "../GridItem.h"
#include "FusionNativeGraveItem41.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../Net/NetManager.h"
#include "../../LawnApp.h"
#include "../../Resources.h"
#include "../../GameConstants.h"
#include "../../SexyAppFramework/Graphics.h"
#include "../../SexyAppFramework/Point.h"
#include "../../SexyAppFramework/MemoryImage.h"
#include "../../SexyAppFramework/SharedImage.h"
#include "../../third_party/nlohmann/json.hpp"
#include <algorithm>
#include <cmath>
#include <chrono>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <limits>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <Windows.h>

namespace LawnFusion
{
namespace
{
constexpr uint16_t kPeaSunFlower = 1000;
constexpr uint16_t kCherryShooter = 1001;
constexpr uint16_t kNutShooter = 1004;
constexpr uint16_t kCherryNut = 1003, kPotatoNut = 1010, kCherryMine = 1162;
constexpr uint16_t kSunNut = 1006, kTwinFlower = 1033;
constexpr uint16_t kDoubleCherry = 1008;
constexpr uint16_t kDoubleShooter = 1030;
constexpr uint16_t kGatlingPea = 1032;
constexpr uint16_t kCherryGatling = 1017;
constexpr uint16_t kPeaPuff = 1018, kDoublePuff = 1019, kGatlingPuff = 1065;
constexpr uint16_t kSplitPea = 1090, kCherrySplit = 1108, kSplitPuff = 1153, kPuffNut = 1021;
constexpr uint16_t kSnowPea = 1034, kDoubleSnow = 1105, kSnowGatling = 1106, kIcePuff = 1035, kSnowGatlingPuff = 908;
constexpr float kNativePixelsPerWorldUnit = 60.0f;
constexpr int kPortraitSize = 160;
constexpr float kFieldLeft = 40.0f, kFieldRight = 760.0f, kFieldBottom = 580.0f;
constexpr float kFieldPixelsX = 72.0f/1.35f, kFieldPixelsY = 100.0f/1.67f;
using Json = nlohmann::json;

float FieldX(float sourceX) { return 76.0f+(sourceX+4.8f)*kFieldPixelsX; }
float FieldY(float sourceY) { return 130.0f-(sourceY-2.3f)*kFieldPixelsY; }
float FieldY277(const Board* board,float sourceY)
{return 130.0f-(sourceY-2.3f)*float(GetNativeFusionPixelsY(board));}
struct FieldSpec277 {BackgroundType background;uint16_t scene;const char* package;const char* plane;const char* clip;const char* prefix="bg";};
Sexy::Image* NativeFieldImage277(uint16_t scene)
{
    switch(scene){case 21:case 2:return Sexy::IMAGE_BACKGROUND3;case 18:case 20:return Sexy::IMAGE_BACKGROUND1;case 40:case 1:return Sexy::IMAGE_BACKGROUND2;
        case 3:return Sexy::IMAGE_BACKGROUND4;case 4:return Sexy::IMAGE_BACKGROUND5;default:return nullptr;}
}
const FieldSpec277* SourceFieldSpec277(const Board* board)
{
    static constexpr FieldSpec277 specs[]={{BACKGROUND_2_NIGHT,1,"background2","bg/bg","motion1"},
        {BACKGROUND_3_POOL,2,"background3","bg/bg","motion1"},{BACKGROUND_4_FOG,3,"background4","bg/bg","motion1"},
        {BACKGROUND_5_ROOF,4,"background5","bg/back/background","motion"}};
    static constexpr FieldSpec277 source41[]={
        {BACKGROUND_3_POOL,21,"background-source41-21","bg/bg","idle","bg"},
        {BACKGROUND_1_DAY,18,"background-source41-18","bg/bg","motion1","bg"},
        {BACKGROUND_1_DAY,20,"background-source41-20","bg/bg","motion1","bg"},
        {BACKGROUND_2_NIGHT,40,"background-source41-40","Background/ground","idle","Background"}};
    uint16_t scene=0;
    if(board&&QueryNativeSourceCampaignScene41(board,scene))
        for(const auto& spec:source41)if(spec.scene==scene)return &spec;
    if(board)for(const auto& spec:specs)if(board->mBackground==spec.background)return &spec;
    return nullptr;
}

uint8_t SourceFieldKey277(const Board* board)
{
    const auto* spec=SourceFieldSpec277(board);
    return spec&&NativeField41ModelHash(spec->scene)?uint8_t(spec->scene+16):uint8_t(board->mBackground);
}
struct SourceFieldFrame377
{
    float left=0,right=0,top=0,bottom=0,planeHeight=0;
};
SourceFieldFrame377 ReadSourceFieldFrame377(const Json& package,const char* planePath,const char* artPrefix="bg")
{
    const auto& nodes=package.at("nodes");
    struct Frame {float x=0,y=0,sx=1,sy=1;bool active=true;};
    const auto frame=[&](int index)
    {
        std::vector<int> chain;
        for(int n=index;n>=0;n=nodes.at(n).at("parent").get<int>())
        {
            if(chain.size()>=nodes.size())throw std::runtime_error("cyclic source field ancestry");
            chain.push_back(n);
        }
        Frame result;
        for(auto n=chain.rbegin();n!=chain.rend();++n)
        {
            const auto& node=nodes.at(*n);const auto& rotation=node.at("rotation");
            if(std::abs(rotation.at("x").get<float>())+std::abs(rotation.at("y").get<float>())+
                std::abs(rotation.at("z").get<float>())>1e-5f)
                throw std::runtime_error("source field camera requires axis-aligned authored nodes");
            result.x+=result.sx*node.at("position").at("x").get<float>();
            result.y+=result.sy*node.at("position").at("y").get<float>();
            result.sx*=node.at("scale").at("x").get<float>();
            result.sy*=node.at("scale").at("y").get<float>();
            result.active=result.active&&node.at("active").get<bool>();
        }
        if(!std::isfinite(result.x+result.y+result.sx+result.sy)||result.sx<=0||result.sy<=0)
            throw std::runtime_error("invalid source field camera transform");
        return result;
    };
    SourceFieldFrame377 result;
    result.left=result.top=(std::numeric_limits<float>::max)();
    result.right=result.bottom=-(std::numeric_limits<float>::max)();
    bool found=false;
    // These five admitted backgrounds have axis-aligned authored outer nodes.
    // Their phase-zero flame/fish animations are interior; the full composed
    // bg mesh envelope, including house/shadows, determines camera coverage.
    for(const auto& sprite:package.at("sprites"))
    {
        const int index=sprite.at("node").get<int>();
        const auto path=nodes.at(index).at("path").get<std::string>();
        if((path!=artPrefix&&!path.starts_with(std::string(artPrefix)+"/"))||!sprite.at("enabled").get<bool>())continue;
        const Frame world=frame(index);if(!world.active)continue;
        if(path==planePath)
        {
            if(result.planeHeight!=0)throw std::runtime_error("ambiguous source field opaque plane");
            const auto& variant=package.at("spriteVariants").at(sprite.at("guid").get<std::string>());
            const float ppu=variant.at("pixelsPerUnit").get<float>();
            if(!std::isfinite(ppu)||ppu<=0)throw std::runtime_error("invalid source field plane pixel density");
            result.planeHeight=variant.at("logicalSize").at("height").get<float>()*world.sy/ppu;
        }
        const float fx=sprite.value("flipX",false)?-1.f:1.f,fy=sprite.value("flipY",false)?-1.f:1.f;
        for(const auto& vertex:sprite.at("mesh").at("vertices"))
        {
            const float x=world.x+world.sx*fx*vertex.at("x").get<float>();
            const float y=world.y+world.sy*fy*vertex.at("y").get<float>();
            if(!std::isfinite(x+y))throw std::runtime_error("nonfinite source field vertex");
            result.left=(std::min)(result.left,x);result.right=(std::max)(result.right,x);
            result.top=(std::min)(result.top,y);result.bottom=(std::max)(result.bottom,y);found=true;
        }
    }
    if(!found||result.left>=result.right||result.top>=result.bottom||!std::isfinite(result.planeHeight)||result.planeHeight<=0)
        throw std::runtime_error("source field has no composed backdrop bounds");
    // Horizontal field/grid projection is shared by all native Fusion biomes.
    result.left=FieldX(result.left);result.right=FieldX(result.right);
    return result;
}

float SourceFieldFit377(const Board* board,float planeHeight)
{
    const float height=planeHeight*float(GetNativeFusionPixelsY(board));
    if(!std::isfinite(height)||height<=0)throw std::runtime_error("invalid source field opaque plane height");
    return (std::max)(1.f,board->mApp->mHeight/height);
}
float SourceFieldFitX377(float x,float fit)
{return kFieldLeft+(x-kFieldLeft)*fit;}
void FitSourceFieldPoint377(const Board* board,float fit,float oldBottom,float& x,float& y)
{
    const int wideY=board->mApp->mDDInterface?board->mApp->mDDInterface->mWideScreenOffsetY:0;
    x=SourceFieldFitX377(x,fit);y=board->mApp->mHeight-wideY+(y-oldBottom)*fit;
}
void FitSourceFieldMatrix377(const Board* board,float fit,float oldBottom,Sexy::SexyMatrix3& matrix)
{
    matrix.m00*=fit;matrix.m01*=fit;matrix.m10*=fit;matrix.m11*=fit;
    FitSourceFieldPoint377(board,fit,oldBottom,matrix.m02,matrix.m12);
}

bool SourceFieldSelected377(const Board* board)
{
    if(!board||!board->mApp||!IsNativeFusionBoard(board))return false;
    if(SourceFieldSpec277(board))return true;
    if(board->mBackground!=BACKGROUND_1_DAY)return false;
    if(board->mApp->mNetManager&&board->mApp->mNetManager->mConfig.mFusionClassicField)return false;
    return board->mApp->IsFusionSourceAdventure()||!board->mApp->IsFirstTimeAdventureMode()||board->mLevel>4;
}

std::filesystem::path PackageRoot()
{
    std::wstring executable(32768, L'\0');
    const DWORD length = GetModuleFileNameW(nullptr, executable.data(), static_cast<DWORD>(executable.size()));
    if (!length || length >= executable.size()) throw std::runtime_error("cannot locate native Fusion visual assets");
    executable.resize(length);
    return std::filesystem::path(executable).parent_path()/L"fusion"/L"pilot";
}

Json ReadPackage(const std::filesystem::path& path)
{
    FusionAssetInputStream input(path);
    if (!input) throw std::runtime_error("cannot open native Fusion visual package: "+path.string());
    return Json::parse(input);
}

void LoadAnimation(FusionAnimation& animation, LawnApp* app, const std::filesystem::path& path,std::span<const int64_t> particleProof={},const Json* parsed=nullptr)
{
    std::string error;
    const bool loaded=parsed?animation.LoadParsed(app,path.string(),*parsed,error,particleProof):
        animation.Load(app,path.string(),error,particleProof);
    if (!loaded) throw std::runtime_error(path.string()+": "+error);
}
uint16_t EmbeddedProjectileModelKey(uint16_t kind)
{return kind==9||kind==13||kind==15||kind==21||kind==22||kind==24||kind==30||kind==97||kind==139?uint16_t(3000+kind):0;}
int WorldAuxVisualKey(NativeWorldRemainder269Family family,uint8_t type)
{if(family==NativeWorldRemainder269Family::BigSword300_41)return type==0?87:-1;if(family==NativeWorldRemainder269Family::IFVWingman961_41)return type==0?86:-1;if(family==NativeWorldRemainder269Family::SolarLunar41)return type<=2?76+type:-1;if(family==NativeWorldRemainder269Family::CannonExplodeSplat41)return type==0?74:-1;if(family==NativeWorldRemainder269Family::GoldSquashShadow41)return type==0?73:-1;if(family==NativeWorldRemainder269Family::SubMelon41)return type==0?72:-1;if(family==NativeWorldRemainder269Family::LittleSquash41)return type==0?71:type<=6?78+type:-1;if(family==NativeWorldRemainder269Family::LoonNut41)return type<sourceLoonNut41Profiles.size()?59+type:-1;
 if(family==NativeWorldRemainder269Family::PotatoSeed41)return type==0?58:-1;
 if(family==NativeWorldRemainder269Family::FlyingDragon979_41)return type==0?57:-1;
 if(family==NativeWorldRemainder269Family::Tentacle960_41)return type<=3?53+type:-1;
 if(family==NativeWorldRemainder269Family::CattailLourFly41)return type==0?85:-1;
 if(family==NativeWorldRemainder269Family::LourFly)return type==0?0:-1;
 if(family==NativeWorldRemainder269Family::ConnectPortal41)return type==0?48:type==1?49:-1;
 if(family==NativeWorldRemainder269Family::LittleCabbageSquash41)return type==0?51:-1;
 if(family==NativeWorldRemainder269Family::PortalCornBlackHole41)return type==0?52:type==1?75:-1;
 if(family!=NativeWorldRemainder269Family::Meteorite)return -1;
 switch(type){case 0:return 10;case 1:return 11;case 2:return 12;case 5:return 47;case 6:return 50;default:return -1;}}
const char* WorldAuxPackage(int key,bool sourceMeteorite909=false)
{if(key==87)return "aux-source41-big-sword300";if(key==12&&sourceMeteorite909)return "aux-source41-ultimate-star-meteorite909";if(key==86)return "source-ifv961-wingman";if(key==85)return "aux-source41-cattail-lour-fly926";if(key>=79&&key<=84){static constexpr const char* names[]={"aux-source41-little-squash-1","aux-source41-little-squash-2","aux-source41-little-squash-3","aux-source41-little-squash-4","aux-source41-little-squash-5","aux-source41-little-squash-6"};return names[key-79];}if(key==76)return "aux-source41-solar";if(key==77)return "aux-source41-lunar";if(key==78)return "aux-source41-red-lunar";if(key==75)return "aux-source41-gold-black-hole141";if(key==74)return "aux-source41-cannon-explode-splat";if(key==73)return "plant-source41-1503";if(key==72)return "aux-source41-submelon";if(key==71)return "aux-source41-little-squash-butter";if(key>=59&&key<71)return sourceLoonNut41Profiles[size_t(key-59)].package;switch(key){case 58:return "aux-source41-potato-seed";case 57:return "aux-source41-flying-dragon979";case 53:return "aux-source41-tentacle-0";case 54:return "aux-source41-tentacle-1";case 55:return "aux-source41-tentacle-2";case 56:return "aux-source41-tentacle-3";case 0:return "world269-lourfly";case 10:return "world269-item-10";case 11:return "world269-item-11";
  case 12:return "world269-item-12";case 47:return "world269-item-47";case 48:return "aux-source41-connect-portal";case 49:return "aux-source41-portal-ball";case 50:return "aux-source41-doomstar6";case 51:return "aux-source41-little-cabbage-squash";case 52:return "aux-source41-portal-corn-black-hole";default:return nullptr;}}
const char* WorldAuxSource(int key)
{if(key==87)return "Resources/plants/starfruit/swordstar/abyssswordstar/Sword.prefab";if(key==86)return "Resources/plants/blover/ifvblover/wingman/IFVWingman_0.prefab";if(key==85)return "Resources/plants/cattailplant/cattaillour/CattailLour_fly.prefab";if(key>=79&&key<=84){static constexpr const char* names[]={"Resources/items/littlesquash/LittleSquash.prefab","Resources/items/littlesquash/LittleSquash_jala.prefab","Resources/items/littlesquash/LittleSquash_lour.prefab","Resources/items/littlesquash/LittleSquash_melon.prefab","Resources/items/littlesquash/LittleSquash_nuclear.prefab","Resources/items/littlesquash/LittleSquash_corn.prefab"};return names[key-79];}if(key==76)return "Resources/items/Solar.prefab";if(key==77)return "Resources/items/Lunar.prefab";if(key==78)return "Resources/items/RedLunar.prefab";if(key==75)return "Resources/particle/anim/blackhole/BlackHole_gold.prefab";if(key==74)return "Resources/plants/cobcannon/ultimateexplodecannon/PopCorn.prefab";if(key==73)return "Resources/Plants/Squash/GoldSquash/GoldSquashprefab.prefab";if(key==72)return "Resources/plants/cobcannon/ultimatemeloncannon/submelon/SubMelon.prefab";if(key==71)return "Resources/items/littlesquash/LittleSquash_butter.prefab";if(key>=59&&key<71)return sourceLoonNut41Profiles[size_t(key-59)].resource;switch(key){
 case 58:return "Resources/plants/doomshroom/potatodoom/Bullet_potato.prefab";
 case 57:return "Resources/plants/cherrybomb/cherryjalapeno/bamboodragon/flyingdragon/FlyingDragon.prefab";
 case 53:return "Resources/plants/seashroom/ultimateseashroom/tentacle/Tentacle.prefab";
 case 54:return "Resources/plants/seashroom/ultimateseashroom/tentacle/Tentacle_ice.prefab";
 case 55:return "Resources/plants/seashroom/ultimateseashroom/tentacle/Tentacle_hypno.prefab";
 case 56:return "Resources/plants/seashroom/ultimateseashroom/tentacle/Tentacle_doom.prefab";
 case 0:return "Resources/plants/cattailplant/cattaillour/CattailLour_fly.prefab";
 case 10:return "Resources/items/BigStar.prefab";case 11:return "Resources/items/BigSuperStar.prefab";
 case 12:return "Resources/items/BigUltimateStar.prefab";case 47:return "Resources/items/SolarStar.prefab";
 case 48:return "Resources/plants/doomshroom/ultimateicedoom/portal/Portal.prefab";
  case 49:return "Resources/plants/doomshroom/ultimateicedoom/portal/PortalBall.prefab";case 50:return "Resources/items/DoomStar.prefab";
  case 51:return "Resources/plants/melonpult/squashmelon/squashcabbage/littlesquash/LittleCabbageSquash.prefab";
  case 52:return "Resources/particle/anim/blackhole/BlackHole.prefab";default:return nullptr;}}
int CompanionVisualKey(FusionCompanion269Family family,bool smallVariant)
{
    if(family==FusionCompanion269Family::CherryLittleFly)return smallVariant?3:2;
    if(smallVariant)return -1;
    if(family==FusionCompanion269Family::LittleFly)return 0;
    return family==FusionCompanion269Family::UltimateLittleFly?1:-1;
}
const char* CompanionPackage(int key)
{
    constexpr const char* names[]={"companion-littlefly","companion-ultimate-littlefly","companion-cherry-littlefly","companion-cherry-torch-fly"};
    return key>=0&&key<4?names[key]:nullptr;
}
FusionAnimationDrawOptions CompanionOptions(const Projectile* p)
{
    FusionAnimationDrawOptions options;const float px=kFieldPixelsX,py=float(GetNativeFusionPixelsY(p->mBoard));
    const float c=std::cos(p->mRotation),s=std::sin(p->mRotation);
    options.useBoardBasis=true;options.boardBasis={px*c,-py*s,-px*s,-py*c};
    if(const auto* state=GetNativeCompanion269State(p))options.extraStates.push_back({"blowloop",state->ageTicks*.01f,1});
    return options;
}
struct PlantPackage { uint16_t kind; const char* name; const char* portrait; bool cosmeticParticlesDeferred=false; };
const PlantPackage plantPackages[] = {
PlantPackage{944,"plant-source41-944","portrait-source41-944",true},
PlantPackage{993,"plant-source41-993","portrait-source41-993"},
PlantPackage{994,"plant-source41-994","portrait-source41-994"},
PlantPackage{217,"plant-source41-217","portrait-source41-217"},
PlantPackage{221,"plant-source41-221","portrait-source41-221"},
PlantPackage{961,"plant-source41-961","portrait-source41-961"},
PlantPackage{1244,"plant-source41-1244","portrait-source41-1244"},
PlantPackage{300,"plant-source41-300","portrait-source41-300",true},
PlantPackage{311,"plant-source41-311","portrait-source41-311"},
PlantPackage{218,"plant-source41-218","portrait-source41-218"},
PlantPackage{1202,"plant-source41-1202","portrait-source41-1202",true},
PlantPackage{1417,"plant-source41-1417","portrait-source41-1417"},
PlantPackage{1337,"plant-source41-1337","portrait-source41-1337"},
PlantPackage{1459,"plant-source41-1459","portrait-source41-1459"},
PlantPackage{1458,"plant-source41-1458","portrait-source41-1458"},
PlantPackage{953,"plant-source41-953","portrait-source41-953"},
PlantPackage{915,"plant-source41-915","portrait-source41-915"},
PlantPackage{964,"plant-source41-964","portrait-source41-964",true},
PlantPackage{965,"plant-source41-965","portrait-source41-965"},
PlantPackage{1366,"plant-source41-1366","portrait-source41-1366"},
PlantPackage{3502,"plant-source41-3502","portrait-source41-3502"},
PlantPackage{3501,"plant-source41-3501","portrait-source41-3501"},
PlantPackage{3500,"plant-source41-3500","portrait-source41-3500"},
PlantPackage{1296,"plant-source41-1296","portrait-source41-1296"},
PlantPackage{227,"plant-source41-227","portrait-source41-227"},
PlantPackage{313,"plant-source41-313","portrait-source41-313"},
PlantPackage{210,"plant-source41-210","portrait-source41-210"},
PlantPackage{942,"plant-source41-942","portrait-source41-942"},
PlantPackage{945,"plant-source41-945","portrait-source41-945",true},
PlantPackage{1279,"plant-source41-1279","portrait-source41-1279",true},
PlantPackage{956,"plant-source41-956","portrait-source41-956",true},
PlantPackage{958,"plant-source41-958","portrait-source41-958",true},
PlantPackage{5002,"plant-source41-5002","portrait-source41-5002"},
PlantPackage{1410,"plant-source41-1410","portrait-source41-1410"},
PlantPackage{986,"plant-source41-986","portrait-source41-986"},
PlantPackage{223,"plant-source41-223","portrait-source41-223"},
PlantPackage{1240,"plant-source41-1240","portrait-source41-1240"},
PlantPackage{5004,"plant-source41-5004","portrait-source41-5004",true},
PlantPackage{1234,"plant-source41-1234","portrait-source41-1234",true},
PlantPackage{220,"plant-source41-220","portrait-source41-220"},
PlantPackage{256,"plant-source41-256","portrait-source41-256"},
PlantPackage{229,"plant-source41-229","portrait-source41-229"},
PlantPackage{1487,"plant-source41-1487","portrait-source41-1487"},
PlantPackage{233,"plant-source41-233","portrait-source41-233"},
PlantPackage{5003,"plant-source41-5003","portrait-source41-5003"},
PlantPackage{941,"plant-source41-941","portrait-source41-941"},
PlantPackage{950,"plant-source41-950","portrait-source41-950"},
PlantPackage{1409,"plant-source41-1409","portrait-source41-1409"},
PlantPackage{302,"plant-source41-302","portrait-source41-302"},
PlantPackage{955,"plant-source41-955","portrait-source41-955"},
PlantPackage{366,"plant-source41-366","portrait-source41-366"},
PlantPackage{1370,"plant-source41-1370","portrait-source41-1370"},
PlantPackage{1498,"plant-source41-1498","portrait-source41-1498"},
PlantPackage{1495,"plant-source41-1495","portrait-source41-1495"},
PlantPackage{1307,"plant-source41-1307","portrait-source41-1307"},
PlantPackage{962,"plant-source41-962","portrait-source41-962"},
PlantPackage{236,"plant-source41-236","portrait-source41-236"},
PlantPackage{5008,"plant-source41-5008","portrait-source41-5008"},
PlantPackage{1494,"plant-source41-1494","portrait-source41-1494"},
PlantPackage{1492,"plant-source41-1492","portrait-source41-1492"},
PlantPackage{1372,"plant-source41-1372","portrait-source41-1372"},
PlantPackage{1342,"plant-source41-1342","portrait-source41-1342"},
PlantPackage{966,"plant-source41-966","portrait-source41-966"},
PlantPackage{943,"plant-source41-943","portrait-source41-943"},
PlantPackage{932,"plant-source41-932","portrait-source41-932"},
PlantPackage{991,"plant-source41-991","portrait-source41-991"},
PlantPackage{940,"plant-source41-940","portrait-source41-940"},
PlantPackage{1503,"plant-source41-1503","portrait-source41-1503"},
PlantPackage{1502,"plant-source41-1502","portrait-source41-1502"},
PlantPackage{1346,"plant-source41-1346","portrait-source41-1346"},
PlantPackage{1463,"plant-source41-1463","portrait-source41-1463"},
PlantPackage{1237,"plant-source41-1237","portrait-source41-1237"},
PlantPackage{1232,"plant-source41-1232","portrait-source41-1232"},
PlantPackage{1460,"plant-source41-1460","portrait-source41-1460"},
PlantPackage{1303,"plant-source41-1303","portrait-source41-1303"},
PlantPackage{1198,"plant-source41-1198","portrait-source41-1198"},
PlantPackage{978,"plant-source41-978","portrait-source41-978"},
PlantPackage{988,"plant-source41-988","portrait-source41-988"},
PlantPackage{1227,"plant-source41-1227","portrait-source41-1227"},
PlantPackage{1204,"plant-source41-1204","portrait-source41-1204"},
PlantPackage{1293,"plant-source41-1293","portrait-source41-1293",true},
PlantPackage{997,"plant-source41-997","portrait-source41-997"},
PlantPackage{4000,"plant-source41-4000","portrait-source41-4000",true},
 PlantPackage{4001,"plant-source41-4001","portrait-source41-4001"},
PlantPackage{1496,"plant-source41-1496","portrait-source41-1496"},
 PlantPackage{1499,"plant-source41-1499","portrait-source41-1499"},
 PlantPackage{1500,"plant-source41-1500","portrait-source41-1500"},
PlantPackage{1401,"plant-source41-1401","portrait-source41-1401"},
PlantPackage{211,"plant-source41-211","portrait-source41-211"},
PlantPackage{1250,"plant-source41-1250","portrait-source41-1250",true},
PlantPackage{914,"plant-source41-914","portrait-source41-914"},
PlantPackage{952,"plant-source41-952","portrait-source41-952"},
PlantPackage{1215,"plant-source41-1215","portrait-source41-1215",true},
PlantPackage{983,"plant-source41-983","portrait-source41-983"},
PlantPackage{1262,"plant-source41-1262","portrait-source41-1262",true},
PlantPackage{1261,"plant-source41-1261","portrait-source41-1261",true},
PlantPackage{1256,"plant-source41-1256","portrait-source41-1256",true},
PlantPackage{1390,"plant-source41-1390","portrait-source41-1390"},
PlantPackage{1426,"plant-source41-1426","portrait-source41-1426"},
PlantPackage{1353,"plant-source41-1353","portrait-source41-1353"},
PlantPackage{969,"plant-source41-969","portrait-source41-969",true},
PlantPackage{968,"plant-source41-968","portrait-source41-968",true},
PlantPackage{963,"plant-source41-963","portrait-source41-963",true},
PlantPackage{307,"plant-source41-307","portrait-source41-307",true},
PlantPackage{1364,"plant-source41-1364","portrait-source41-1364"},
PlantPackage{1455,"plant-source41-1455","portrait-source41-1455"},
PlantPackage{1453,"plant-source41-1453","portrait-source41-1453"},
PlantPackage{1301,"plant-source41-1301","portrait-source41-1301"},
PlantPackage{1207,"plant-source41-1207","portrait-source41-1207"},
PlantPackage{975,"plant-source41-975","portrait-source41-975"},
PlantPackage{361,"plant-source41-361","portrait-source41-361",true},
PlantPackage{239,"plant-source41-239","portrait-source41-239",true},
PlantPackage{43,"plant-source41-43","portrait-source41-43"},
PlantPackage{1470,"plant-source41-1470","portrait-source41-1470"},
PlantPackage{1420,"plant-source41-1420","portrait-source41-1420",true},
PlantPackage{979,"plant-source41-979","portrait-source41-979",true},
PlantPackage{312,"plant-source41-312","portrait-source41-312"},
PlantPackage{984,"plant-source41-984","portrait-source41-984"},
PlantPackage{1383,"plant-source41-1383","portrait-source41-1383",true},
PlantPackage{1382,"plant-source41-1382","portrait-source41-1382",true},
PlantPackage{1381,"plant-source41-1381","portrait-source41-1381",true},
PlantPackage{1373,"plant-source41-1373","portrait-source41-1373"},
PlantPackage{1340,"plant-source41-1340","portrait-source41-1340"},
PlantPackage{1339,"plant-source41-1339","portrait-source41-1339"},
PlantPackage{946,"plant-source41-946","portrait-source41-946",true},
PlantPackage{949,"plant-source41-949","portrait-source41-949"},
PlantPackage{982,"plant-source41-982","portrait-source41-982"},
PlantPackage{368,"plant-source41-368","portrait-source41-368"},
PlantPackage{365,"plant-source41-365","portrait-source41-365"},
PlantPackage{357,"plant-source41-357","portrait-source41-357"},
PlantPackage{356,"plant-source41-356","portrait-source41-356"},
PlantPackage{354,"plant-source41-354","portrait-source41-354"},
PlantPackage{309,"plant-source41-309","portrait-source41-309"},
PlantPackage{1475,"plant-source41-1475","portrait-source41-1475"},
PlantPackage{1468,"plant-source41-1468","portrait-source41-1468"},
PlantPackage{1466,"plant-source41-1466","portrait-source41-1466"},
PlantPackage{1465,"plant-source41-1465","portrait-source41-1465"},
PlantPackage{41,"plant-source41-41","portrait-source41-41"},
PlantPackage{1290,"plant-source41-1290","portrait-source41-1290",true},
PlantPackage{1272,"plant-source41-1272","portrait-source41-1272"},
PlantPackage{367,"plant-source41-367","portrait-source41-367",true},
PlantPackage{353,"plant-source41-353","portrait-source41-353"},
PlantPackage{362,"plant-source41-362","portrait-source41-362"},
PlantPackage{360,"plant-source41-360","portrait-source41-360"},
PlantPackage{359,"plant-source41-359","portrait-source41-359"},
PlantPackage{358,"plant-source41-358","portrait-source41-358"},
PlantPackage{355,"plant-source41-355","portrait-source41-355"},
PlantPackage{352,"plant-source41-352","portrait-source41-352"},
PlantPackage{351,"plant-source41-351","portrait-source41-351"},
PlantPackage{350,"plant-source41-350","portrait-source41-350"},
PlantPackage{960,"plant-source41-960","portrait-source41-960"},
PlantPackage{228,"plant-source41-228","portrait-source41-228"},
PlantPackage{1469,"plant-source41-1469","portrait-source41-1469",true},
PlantPackage{1467,"plant-source41-1467","portrait-source41-1467",true},
PlantPackage{42,"plant-source41-42","portrait-source41-42",true},
PlantPackage{235,"plant-source41-235","portrait-source41-235"},
PlantPackage{1302,"plant-source41-1302","portrait-source41-1302"},
PlantPackage{939,"plant-source41-939","portrait-source41-939"},
PlantPackage{1416,"plant-source41-1416","portrait-source41-1416"},
PlantPackage{1218,"plant-source41-1218","portrait-source41-1218"},
PlantPackage{1423,"plant-source41-1423","portrait-source41-1423"},
PlantPackage{1271,"plant-source41-1271","portrait-source41-1271"},
PlantPackage{996,"plant-source41-996","portrait-source41-996"},
PlantPackage{1432,"plant-source41-1432","portrait-source41-1432"},
PlantPackage{1471,"plant-source41-1471","portrait-source41-1471"},
PlantPackage{1484,"plant-source41-1484","portrait-source41-1484"},
PlantPackage{306,"plant-source41-306","portrait-source41-306"},
PlantPackage{301,"plant-source41-301","portrait-source41-301"},
PlantPackage{226,"plant-source41-226","portrait-source41-226"},
PlantPackage{5000,"plant-source41-5000","portrait-source41-5000"},
PlantPackage{999,"plant-source41-999","portrait-source41-999"},
PlantPackage{1445,"plant-source41-1445","portrait-source41-1445"},
PlantPackage{989,"plant-source41-989","portrait-source41-989"},
PlantPackage{987,"plant-source41-987","portrait-source41-987"},
PlantPackage{237,"plant-source41-237","portrait-source41-237"},
PlantPackage{985,"plant-source41-985","portrait-source41-985"},
PlantPackage{1407,"plant-source41-1407","portrait-source41-1407"},
PlantPackage{5001,"plant-source41-5001","portrait-source41-5001"},
PlantPackage{3000,"plant-source41-3000","portrait-source41-3000"},
PlantPackage{1443,"plant-source41-1443","portrait-source41-1443"},
PlantPackage{1312,"plant-source41-1312","portrait-source41-1312"},
PlantPackage{1295,"plant-source41-1295","portrait-source41-1295"},
PlantPackage{1216,"plant-source41-1216","portrait-source41-1216"},
PlantPackage{1004,"plant-source41-1004","portrait-source41-1004"},
PlantPackage{1238,"plant-source41-1238","portrait-source41-1238"},
PlantPackage{970,"plant-source41-970","portrait-source41-970"},
PlantPackage{1205,"plant-source41-1205","portrait-source41-1205"},
PlantPackage{967,"plant-source41-967","portrait-source41-967"},
PlantPackage{1411,"plant-source41-1411","portrait-source41-1411"},
PlantPackage{1374,"plant-source41-1374","portrait-source41-1374"},
PlantPackage{1210,"plant-source41-1210","portrait-source41-1210"},
PlantPackage{1318,"plant-source41-1318","portrait-source41-1318"},
PlantPackage{1491,"plant-source41-1491","portrait-source41-1491"},
PlantPackage{1378,"plant-source41-1378","portrait-source41-1378"},
PlantPackage{1350,"plant-source41-1350","portrait-source41-1350"},
PlantPackage{1327,"plant-source41-1327","portrait-source41-1327"},
PlantPackage{1439,"plant-source41-1439","portrait-source41-1439"},
PlantPackage{1375,"plant-source41-1375","portrait-source41-1375"},
PlantPackage{1363,"plant-source41-1363","portrait-source41-1363"},
PlantPackage{1343,"plant-source41-1343","portrait-source41-1343"},
PlantPackage{1477,"plant-source41-1477","portrait-source41-1477"},
PlantPackage{1436,"plant-source41-1436","portrait-source41-1436"},
PlantPackage{1435,"plant-source41-1435","portrait-source41-1435"},
PlantPackage{1413,"plant-source41-1413","portrait-source41-1413"},
PlantPackage{1476,"plant-source41-1476","portrait-source41-1476"},
PlantPackage{981,"plant-source41-981","portrait-source41-981"},
PlantPackage{957,"plant-source41-957","portrait-source41-957"},
PlantPackage{1479,"plant-source41-1479","portrait-source41-1479"},
PlantPackage{44,"plant-source41-44","portrait-source41-44"},
PlantPackage{1464,"plant-source41-1464","portrait-source41-1464"},
PlantPackage{1349,"plant-source41-1349","portrait-source41-1349"},
PlantPackage{1208,"plant-source41-1208","portrait-source41-1208"},
PlantPackage{1277,"plant-source41-1277","portrait-source41-1277"},
PlantPackage{364,"plant-source41-364","portrait-source41-364"},
PlantPackage{1478,"plant-source41-1478","portrait-source41-1478"},
PlantPackage{305,"plant-source41-305","portrait-source41-305"},
PlantPackage{1355,"plant-source41-1355","portrait-source41-1355"},
PlantPackage{1384,"plant-source41-1384","portrait-source41-1384"},
PlantPackage{40,"plant-source41-40","portrait-source41-40"},
PlantPackage{1329,"plant-source41-1329","portrait-source41-1329"},
PlantPackage{990,"plant-source41-990","portrait-source41-990"},
PlantPackage{1448,"plant-source41-1448","portrait-source41-1448"},
PlantPackage{995,"plant-source41-995","portrait-source41-995"},
PlantPackage{1450,"plant-source41-1450","portrait-source41-1450"},
PlantPackage{1449,"plant-source41-1449","portrait-source41-1449"},
PlantPackage{1365,"plant-source41-1365","portrait-source41-1365"},
PlantPackage{992,"plant-source41-992","portrait-source41-992"},
PlantPackage{977,"plant-source41-977","portrait-source41-977"},
PlantPackage{1212,"plant-source41-1212","portrait-source41-1212"},
PlantPackage{1406,"plant-source41-1406","portrait-source41-1406"},
PlantPackage{1442,"plant-source41-1442","portrait-source41-1442"},
PlantPackage{1368,"plant-source41-1368","portrait-source41-1368"},
PlantPackage{1404,"plant-source41-1404","portrait-source41-1404"},
PlantPackage{5007,"plant-source41-5007","portrait-source41-5007"},
PlantPackage{5006,"plant-source41-5006","portrait-source41-5006"},
PlantPackage{5005,"plant-source41-5005","portrait-source41-5005"},
PlantPackage{1474,"plant-source41-1474","portrait-source41-1474"},
PlantPackage{222,"plant-source41-222","portrait-source41-222"},
PlantPackage{1493,"plant-source41-1493","portrait-source41-1493"},
PlantPackage{1473,"plant-source41-1473","portrait-source41-1473"},
PlantPackage{1405,"plant-source41-1405","portrait-source41-1405"},
PlantPackage{1286,"plant-source41-1286","portrait-source41-1286"},
PlantPackage{1317,"plant-source41-1317","portrait-source41-1317"},
PlantPackage{1214,"plant-source41-1214","portrait-source41-1214"},
PlantPackage{959,"plant-source41-959","portrait-source41-959"},
PlantPackage{1501,"plant-source41-1501","portrait-source41-1501"},
PlantPackage{1488,"plant-source41-1488","portrait-source41-1488"},
PlantPackage{1356,"plant-source41-1356","portrait-source41-1356"},
PlantPackage{1359,"plant-source41-1359","portrait-source41-1359"},
PlantPackage{1360,"plant-source41-1360","portrait-source41-1360"},
PlantPackage{1361,"plant-source41-1361","portrait-source41-1361"},

PlantPackage{1239,"plant-source41-1239","portrait-source41-1239"},
PlantPackage{1242,"plant-source41-1242","portrait-source41-1242"},

PlantPackage{1380,"plant-source41-1380","portrait-source41-1380"},
PlantPackage{1351,"plant-source41-1351","portrait-source41-1351"},
PlantPackage{1441,"plant-source41-1441","portrait-source41-1441"},

PlantPackage{1243,"plant-source41-1243","portrait-source41-1243"},
PlantPackage{1437,"plant-source41-1437","portrait-source41-1437"},
PlantPackage{1429,"plant-source41-1429","portrait-source41-1429"},
PlantPackage{1457,"plant-source41-1457","portrait-source41-1457"},
PlantPackage{1287,"plant-source41-1287","portrait-source41-1287"},
PlantPackage{1472,"plant-source41-1472","portrait-source41-1472",true},
PlantPackage{1298,"plant-source41-1298","portrait-source41-1298",true},
PlantPackage{1379,"plant-source41-1379","portrait-source41-1379"},
PlantPackage{1194,"plant-source41-1194","portrait-source41-1194"},
PlantPackage{304,"plant-source41-304","portrait-source41-304",true},
PlantPackage{1497,"plant-source41-1497","portrait-source41-1497"},
PlantPackage{1486,"plant-source41-1486","portrait-source41-1486"},
PlantPackage{1485,"plant-source41-1485","portrait-source41-1485"},
PlantPackage{1462,"plant-source41-1462","portrait-source41-1462"},
PlantPackage{1456,"plant-source41-1456","portrait-source41-1456"},
PlantPackage{1454,"plant-source41-1454","portrait-source41-1454"},
PlantPackage{1447,"plant-source41-1447","portrait-source41-1447"},
PlantPackage{1446,"plant-source41-1446","portrait-source41-1446"},
PlantPackage{1444,"plant-source41-1444","portrait-source41-1444",true},
PlantPackage{1434,"plant-source41-1434","portrait-source41-1434"},
PlantPackage{1433,"plant-source41-1433","portrait-source41-1433"},
PlantPackage{1428,"plant-source41-1428","portrait-source41-1428"},
PlantPackage{1422,"plant-source41-1422","portrait-source41-1422"},
PlantPackage{1421,"plant-source41-1421","portrait-source41-1421"},
PlantPackage{1408,"plant-source41-1408","portrait-source41-1408"},
PlantPackage{1403,"plant-source41-1403","portrait-source41-1403",true},
PlantPackage{1402,"plant-source41-1402","portrait-source41-1402"},
PlantPackage{1400,"plant-source41-1400","portrait-source41-1400"},
PlantPackage{1399,"plant-source41-1399","portrait-source41-1399"},
PlantPackage{1398,"plant-source41-1398","portrait-source41-1398"},
PlantPackage{1397,"plant-source41-1397","portrait-source41-1397"},
PlantPackage{1396,"plant-source41-1396","portrait-source41-1396"},
PlantPackage{1395,"plant-source41-1395","portrait-source41-1395"},
PlantPackage{1393,"plant-source41-1393","portrait-source41-1393"},
PlantPackage{1377,"plant-source41-1377","portrait-source41-1377"},
PlantPackage{1371,"plant-source41-1371","portrait-source41-1371",true},
PlantPackage{1362,"plant-source41-1362","portrait-source41-1362"},
PlantPackage{1358,"plant-source41-1358","portrait-source41-1358",true},
PlantPackage{1352,"plant-source41-1352","portrait-source41-1352",true},
PlantPackage{1348,"plant-source41-1348","portrait-source41-1348"},
PlantPackage{1341,"plant-source41-1341","portrait-source41-1341"},
PlantPackage{1338,"plant-source41-1338","portrait-source41-1338"},
PlantPackage{1335,"plant-source41-1335","portrait-source41-1335"},
PlantPackage{1333,"plant-source41-1333","portrait-source41-1333"},
PlantPackage{1332,"plant-source41-1332","portrait-source41-1332"},
PlantPackage{1330,"plant-source41-1330","portrait-source41-1330"},
PlantPackage{1326,"plant-source41-1326","portrait-source41-1326"},
PlantPackage{1325,"plant-source41-1325","portrait-source41-1325"},
PlantPackage{1324,"plant-source41-1324","portrait-source41-1324",true},
PlantPackage{1316,"plant-source41-1316","portrait-source41-1316"},
PlantPackage{1313,"plant-source41-1313","portrait-source41-1313"},
PlantPackage{1310,"plant-source41-1310","portrait-source41-1310"},
PlantPackage{1309,"plant-source41-1309","portrait-source41-1309"},
PlantPackage{1308,"plant-source41-1308","portrait-source41-1308"},
PlantPackage{1306,"plant-source41-1306","portrait-source41-1306"},
PlantPackage{1305,"plant-source41-1305","portrait-source41-1305"},
PlantPackage{1304,"plant-source41-1304","portrait-source41-1304"},
PlantPackage{1300,"plant-source41-1300","portrait-source41-1300"},
PlantPackage{1299,"plant-source41-1299","portrait-source41-1299",true},
PlantPackage{1297,"plant-source41-1297","portrait-source41-1297"},
PlantPackage{1291,"plant-source41-1291","portrait-source41-1291"},
PlantPackage{1285,"plant-source41-1285","portrait-source41-1285",true},
PlantPackage{1281,"plant-source41-1281","portrait-source41-1281"},
PlantPackage{1273,"plant-source41-1273","portrait-source41-1273"},
PlantPackage{1266,"plant-source41-1266","portrait-source41-1266",true},
PlantPackage{1260,"plant-source41-1260","portrait-source41-1260"},
PlantPackage{1257,"plant-source41-1257","portrait-source41-1257"},
PlantPackage{1255,"plant-source41-1255","portrait-source41-1255"},
PlantPackage{1254,"plant-source41-1254","portrait-source41-1254"},
PlantPackage{1252,"plant-source41-1252","portrait-source41-1252"},
PlantPackage{1251,"plant-source41-1251","portrait-source41-1251"},
PlantPackage{1249,"plant-source41-1249","portrait-source41-1249"},
PlantPackage{1248,"plant-source41-1248","portrait-source41-1248"},
PlantPackage{1247,"plant-source41-1247","portrait-source41-1247"},
PlantPackage{1246,"plant-source41-1246","portrait-source41-1246"},
PlantPackage{1245,"plant-source41-1245","portrait-source41-1245"},
PlantPackage{1241,"plant-source41-1241","portrait-source41-1241"},
PlantPackage{1236,"plant-source41-1236","portrait-source41-1236",true},
PlantPackage{1230,"plant-source41-1230","portrait-source41-1230"},
PlantPackage{1222,"plant-source41-1222","portrait-source41-1222",true},
PlantPackage{1221,"plant-source41-1221","portrait-source41-1221",true},
PlantPackage{1220,"plant-source41-1220","portrait-source41-1220"},
PlantPackage{219,"plant-source41-219","portrait-source41-219"},
PlantPackage{1219,"plant-source41-1219","portrait-source41-1219"},
PlantPackage{1217,"plant-source41-1217","portrait-source41-1217"},
PlantPackage{1213,"plant-source41-1213","portrait-source41-1213"},
PlantPackage{1203,"plant-source41-1203","portrait-source41-1203"},
PlantPackage{1199,"plant-source41-1199","portrait-source41-1199"},
PlantPackage{1196,"plant-source41-1196","portrait-source41-1196"},
PlantPackage{1195,"plant-source41-1195","portrait-source41-1195"},
PlantPackage{1193,"plant-source41-1193","portrait-source41-1193"},
PlantPackage{976,"plant-source41-976","portrait-source41-976"},
PlantPackage{974,"plant-source41-974","portrait-source41-974",true},
PlantPackage{954,"plant-source41-954","portrait-source41-954"},
PlantPackage{947,"plant-source41-947","portrait-source41-947"},
PlantPackage{310,"plant-source41-310","portrait-source41-310"},
PlantPackage{308,"plant-source41-308","portrait-source41-308"},
PlantPackage{303,"plant-source41-303","portrait-source41-303"},
PlantPackage{240,"plant-source41-240","portrait-source41-240"},
PlantPackage{238,"plant-source41-238","portrait-source41-238"},
PlantPackage{234,"plant-source41-234","portrait-source41-234",true},
PlantPackage{232,"plant-source41-232","portrait-source41-232",true},
PlantPackage{231,"plant-source41-231","portrait-source41-231",true},
PlantPackage{230,"plant-source41-230","portrait-source41-230"},
PlantPackage{212,"plant-source41-212","portrait-source41-212"},
PlantPackage{213,"plant-source41-213","portrait-source41-213"},
PlantPackage{214,"plant-source41-214","portrait-source41-214"},
PlantPackage{215,"plant-source41-215","portrait-source41-215"},
PlantPackage{216,"plant-source41-216","portrait-source41-216"},
PlantPackage{224,"plant-source41-224","portrait-source41-224"},
PlantPackage{225,"plant-source41-225","portrait-source41-225"},
PlantPackage{1430,"plant-source41-1430","portrait-source41-1430"},
PlantPackage{1197,"plant-source41-1197","portrait-source41-1197",false},
PlantPackage{1267,"plant-source41-1267","portrait-source41-1267",false},
PlantPackage{1268,"plant-source41-1268","portrait-source41-1268",false},
PlantPackage{1269,"plant-source41-1269","portrait-source41-1269",false},
PlantPackage{1270,"plant-source41-1270","portrait-source41-1270",false},
PlantPackage{1389,"plant-source41-1389","portrait-source41-1389",false},
PlantPackage{1391,"plant-source41-1391","portrait-source41-1391",false},
PlantPackage{1394,"plant-source41-1394","portrait-source41-1394",false},
PlantPackage{1282,"plant-source41-1282","portrait-source41-1282",true},
PlantPackage{1288,"plant-source41-1288","portrait-source41-1288",true},
PlantPackage{1461,"plant-source41-1461","portrait-source41-1461",false},
PlantPackage{2,"plant-source41-2","portrait-source41-2",false},
PlantPackage{1294,"plant-source41-1294","portrait-source41-1294",false},
PlantPackage{37,"plant-source41-37","portrait-source41-37",true},
PlantPackage{38,"plant-source41-38","portrait-source41-38",false},
PlantPackage{1201,"plant-source41-1201","portrait-source41-1201",false},
PlantPackage{1274,"plant-source41-1274","portrait-source41-1274",false},
PlantPackage{1345,"plant-source41-1345","portrait-source41-1345",false},
PlantPackage{1452,"plant-source41-1452","portrait-source41-1452",false},
PlantPackage{39,"plant-source41-39","portrait-source41-39",false},
PlantPackage{363,"plant-source41-363","portrait-source41-363",false},
PlantPackage{971,"plant-source41-971","portrait-source41-971",false},
PlantPackage{972,"plant-source41-972","portrait-source41-972",true},
PlantPackage{1233,"plant-source41-1233","portrait-source41-1233",false},
PlantPackage{980,"plant-source41-980","portrait-source41-980"},
PlantPackage{1258,"plant-source41-1258","portrait-source41-1258",false},
PlantPackage{1259,"plant-source41-1259","portrait-source41-1259",false},
PlantPackage{1264,"plant-source41-1264","portrait-source41-1264",false},
PlantPackage{1275,"plant-source41-1275","portrait-source41-1275",false},
PlantPackage{1276,"plant-source41-1276","portrait-source41-1276",false},
PlantPackage{1336,"plant-source41-1336","portrait-source41-1336",false},
PlantPackage{1357,"plant-source41-1357","portrait-source41-1357",false},
PlantPackage{1414,"plant-source41-1414","portrait-source41-1414",false},
PlantPackage{1415,"plant-source41-1415","portrait-source41-1415",false},
PlantPackage{1418,"plant-source41-1418","portrait-source41-1418",false},
PlantPackage{1427,"plant-source41-1427","portrait-source41-1427",false},
PlantPackage{1440,"plant-source41-1440","portrait-source41-1440",false},
PlantPackage{1206,"plant-source41-1206","portrait-source41-1206"},
PlantPackage{1011,"plant-source41-1011","portrait-source41-1011"},
PlantPackage{1016,"plant-source41-1016","portrait-source41-1016"},
PlantPackage{5,"plant-source41-5","portrait-source41-5"},
PlantPackage{1012,"plant-source41-1012","portrait-source41-1012"},
PlantPackage{1014,"plant-source41-1014","portrait-source41-1014"},
PlantPackage{1054,"plant-source41-1054","portrait-source41-1054"},
PlantPackage{1228,"plant-source41-1228","portrait-source41-1228"},
PlantPackage{1344,"plant-source41-1344","portrait-source41-1344"},
PlantPackage{1229,"plant-source41-1229","portrait-source41-1229"},
PlantPackage{1354,"plant-source41-1354","portrait-source41-1354"},
PlantPackage{1392,"plant-source41-1392","portrait-source41-1392"},
PlantPackage{13,"plant-source41-13","portrait-source41-13"},
PlantPackage{1057,"plant-source41-1057","portrait-source41-1057"},
PlantPackage{1253,"plant-source41-1253","portrait-source41-1253"},
PlantPackage{1376,"plant-source41-1376","portrait-source41-1376"},
PlantPackage{0,"plant-source41-0","portrait-source41-0"},
PlantPackage{6,"plant-source41-6","portrait-source41-6"},
PlantPackage{7,"plant-source41-7","portrait-source41-7"},
PlantPackage{18,"plant-source41-18","portrait-source41-18"},
PlantPackage{973,"plant-source41-973","portrait-source41-973"},
PlantPackage{34,"plant-source41-34","portrait-source41-34"},
PlantPackage{241,"plant-source41-241","portrait-source41-241"},
PlantPackage{243,"plant-source41-243","portrait-source41-243"},
PlantPackage{244,"plant-source41-244","portrait-source41-244"},
PlantPackage{245,"plant-source41-245","portrait-source41-245"},
PlantPackage{248,"plant-source41-248","portrait-source41-248"},
PlantPackage{249,"plant-source41-249","portrait-source41-249",true},
PlantPackage{250,"plant-source41-250","portrait-source41-250"},
PlantPackage{251,"plant-source41-251","portrait-source41-251"},
PlantPackage{253,"plant-source41-253","portrait-source41-253"},
PlantPackage{254,"plant-source41-254","portrait-source41-254"},
PlantPackage{255,"plant-source41-255","portrait-source41-255"},
PlantPackage{900,"plant-source41-900","portrait-source41-900"},
PlantPackage{905,"plant-source41-905","portrait-source41-905",true},
PlantPackage{909,"plant-source41-909","portrait-source41-909",true},
PlantPackage{911,"plant-source41-911","portrait-source41-911",true},
PlantPackage{912,"plant-source41-912","portrait-source41-912",false},
PlantPackage{917,"plant-source41-917","portrait-source41-917"},
PlantPackage{918,"plant-source41-918","portrait-source41-918"},
PlantPackage{922,"plant-source41-922","portrait-source41-922",true},
PlantPackage{926,"plant-source41-926","portrait-source41-926"},
PlantPackage{928,"plant-source41-928","portrait-source41-928"},
PlantPackage{937,"plant-source41-937","portrait-source41-937",true},
PlantPackage{938,"plant-source41-938","portrait-source41-938"},
PlantPackage{1041,"plant-source41-1041","portrait-source41-1041"},
PlantPackage{1110,"plant-source41-1110","portrait-source41-1110",true},
PlantPackage{1147,"plant-source41-1147","portrait-source41-1147",true},
PlantPackage{1150,"plant-source41-1150","portrait-source41-1150"},
PlantPackage{1151,"plant-source41-1151","portrait-source41-1151"},
PlantPackage{1369,"plant-source41-1369","portrait-source41-1369"},
PlantPackage{1157,"plant-source41-1157","portrait-source41-1157"},
PlantPackage{1166,"plant-source41-1166","portrait-source41-1166",false},
PlantPackage{1169,"plant-source41-1169","portrait-source41-1169",false},
PlantPackage{1178,"plant-source41-1178","portrait-source41-1178",true},
PlantPackage{1104,"plant-source41-1104","portrait-source41-1104",true},
PlantPackage{916,"plant-source41-916","portrait-source41-916"},
PlantPackage{923,"plant-source41-923","portrait-source41-923"},
PlantPackage{1148,"plant-source41-1148","portrait-source41-1148"},

PlantPackage{1026,"batch-1026","portrait-batch-1026"},
PlantPackage{924,"plant-source41-924","portrait-source41-924"},
PlantPackage{934,"plant-source41-934","portrait-source41-934"},

PlantPackage{1056,"plant-source41-1056","portrait-source41-1056",false},
PlantPackage{242,"plant-source41-242","portrait-source41-242"},
PlantPackage{1174,"plant-source41-1174","portrait-source41-1174"},
PlantPackage{951,"plant-source41-951","portrait-source41-951"},
PlantPackage{1175,"plant-source41-1175","portrait-source41-1175"},
PlantPackage{1347,"plant-source41-1347","portrait-source41-1347"},
PlantPackage{1082,"plant-source41-1082","portrait-source41-1082",false},
PlantPackage{1084,"plant-source41-1084","portrait-source41-1084"},
PlantPackage{1093,"plant-source41-1093","portrait-source41-1093"},
PlantPackage{1094,"plant-source41-1094","portrait-source41-1094"},
PlantPackage{1095,"plant-source41-1095","portrait-source41-1095"},
PlantPackage{920,"plant-source41-920","portrait-source41-920"},
PlantPackage{998,"plant-source41-998","portrait-source41-998",true},
PlantPackage{910,"plant-source41-910","portrait-source41-910"},
PlantPackage{930,"plant-source41-930","portrait-source41-930",true},

PlantPackage{1085,"plant-source41-1085","portrait-source41-1085"},
PlantPackage{25,"plant-source41-25","portrait-source41-25",false},
PlantPackage{1100,"batch-1100","portrait-source41-1100"},
PlantPackage{1101,"plant-source41-1101","portrait-source41-1101",false},
PlantPackage{1102,"plant-source41-1102","portrait-source41-1102",false},
PlantPackage{1092,"batch-1092","portrait-source41-1092"},
PlantPackage{1097,"batch-1097","portrait-source41-1097"},
PlantPackage{1098,"batch-1098","portrait-source41-1098"},
PlantPackage{1099,"batch-1099","portrait-source41-1099"},
PlantPackage{935,"plant-source41-935","portrait-source41-935"},
PlantPackage{1154,"plant-source41-1154","portrait-source41-1154"},
PlantPackage{15,"plant-source41-15","portrait-source41-15",false},
PlantPackage{1049,"plant-source41-1049","portrait-source41-1049",false},
PlantPackage{1050,"plant-source41-1050","portrait-source41-1050"},
PlantPackage{1051,"plant-source41-1051","portrait-source41-1051",false},
PlantPackage{1066,"plant-source41-1066","portrait-source41-1066",false},
PlantPackage{1156,"plant-source41-1156","portrait-source41-1156",false},
PlantPackage{252,"plant-source41-252","portrait-source41-252"},
PlantPackage{1067,"plant-source41-1067","portrait-source41-1067",false},
PlantPackage{1068,"plant-source41-1068","portrait-source41-1068",false},
PlantPackage{1069,"plant-source41-1069","portrait-source41-1069",false},
PlantPackage{1076,"plant-source41-1076","portrait-source41-1076"},
PlantPackage{1083,"plant-source41-1083","portrait-source41-1083"},
PlantPackage{1120,"plant-source41-1120","portrait-source41-1120"},
PlantPackage{1122,"plant-source41-1122","portrait-source41-1122"},
PlantPackage{1123,"plant-source41-1123","portrait-source41-1123"},
PlantPackage{1132,"plant-source41-1132","portrait-source41-1132"},
PlantPackage{1139,"plant-source41-1139","portrait-source41-1139",false},
PlantPackage{1142,"plant-source41-1142","portrait-source41-1142",false},
PlantPackage{1013,"plant-source41-1013","portrait-source41-1013",true},
PlantPackage{903,"plant-source41-903","portrait-source41-903",true},
PlantPackage{921,"plant-source41-921","portrait-source41-921",true},
PlantPackage{33,"plant-source41-33","portrait-source41-33"},
PlantPackage{1177,"plant-source41-1177","portrait-source41-1177"},
PlantPackage{1129,"plant-source41-1129","portrait-source41-1129"},

PlantPackage{20,"plant-source41-20","portrait-source41-20"},
PlantPackage{22,"plant-source41-22","portrait-source41-22"},
PlantPackage{929,"plant-source41-929","portrait-source41-929"},
PlantPackage{1020, "batch-1020", "portrait-batch-1020"},
PlantPackage{1023, "batch-1023", "portrait-batch-1023"},
PlantPackage{1036,"plant-source41-1036","portrait-source41-1036",false},
PlantPackage{1037, "batch-1037", "portrait-batch-1037"},
PlantPackage{1038, "batch-1038", "portrait-batch-1038"},
PlantPackage{1040,"plant-source41-1040","portrait-source41-1040",false},
PlantPackage{1042, "batch-1042", "portrait-batch-1042"},
PlantPackage{1043,"plant-source41-1043","portrait-source41-1043"},
PlantPackage{1451,"plant-source41-1451","portrait-source41-1451"},
PlantPackage{1044,"plant-source41-1044","portrait-source41-1044",false},
PlantPackage{1045,"plant-source41-1045","portrait-source41-1045",false},
PlantPackage{1046, "batch-1046", "portrait-batch-1046"},
PlantPackage{1052, "batch-1052", "portrait-batch-1052"},
PlantPackage{1053, "batch-1053", "portrait-batch-1053"},
PlantPackage{1055, "batch-1055", "portrait-batch-1055"},
PlantPackage{1059,"plant-source41-1059","portrait-source41-1059",true},
PlantPackage{1061,"plant-source41-1061","portrait-source41-1061"},
PlantPackage{1062,"plant-source41-1062","portrait-source41-1062"},
PlantPackage{1063,"plant-source41-1063","portrait-source41-1063"},
PlantPackage{1064,"plant-source41-1064","portrait-source41-1064"},
PlantPackage{1080,"plant-source41-1080","portrait-source41-1080"},
PlantPackage{1091,"plant-source41-1091","portrait-source41-1091",true},
PlantPackage{1096,"plant-source41-1096","portrait-source41-1096"},
PlantPackage{1107,"plant-source41-1107","portrait-source41-1107",false},
PlantPackage{1109,"plant-source41-1109","portrait-source41-1109"},
PlantPackage{1424,"plant-source41-1424","portrait-source41-1424"},
PlantPackage{1152,"plant-source41-1152","portrait-source41-1152",false},
PlantPackage{1161,"plant-source41-1161","portrait-source41-1161"},
PlantPackage{1165,"plant-source41-1165","portrait-source41-1165"},
PlantPackage{1167,"plant-source41-1167","portrait-source41-1167"},
PlantPackage{1168,"plant-source41-1168","portrait-source41-1168"},
PlantPackage{1292,"plant-source41-1292","portrait-source41-1292"},
PlantPackage{1331,"plant-source41-1331","portrait-source41-1331"},
PlantPackage{1171,"plant-source41-1171","portrait-source41-1171",false},
PlantPackage{1173,"plant-source41-1173","portrait-source41-1173"},
PlantPackage{1179,"plant-source41-1179","portrait-source41-1179"},
PlantPackage{1182, "batch-1182", "portrait-batch-1182"},
PlantPackage{1183,"plant-source41-1183","portrait-source41-1183"},
PlantPackage{1191,"plant-source41-1191","portrait-source41-1191"},
PlantPackage{1192,"plant-source41-1192","portrait-source41-1192"},
PlantPackage{1319, "plant-source41-1319", "portrait-source41-1319"},
PlantPackage{1322, "plant-source41-1322", "portrait-source41-1322"},
PlantPackage{1412, "plant-source41-1412", "portrait-source41-1412"},
PlantPackage{1263,"plant-source41-1263","portrait-source41-1263"},
PlantPackage{1284,"plant-source41-1284","portrait-source41-1284"},
PlantPackage{1328, "plant-source41-1328", "portrait-source41-1328"},
PlantPackage{1431,"plant-source41-1431","portrait-source41-1431",false},
PlantPackage{1385, "plant-source41-1385", "portrait-source41-1385"},
PlantPackage{1386, "plant-source41-1386", "portrait-source41-1386"},
PlantPackage{1387, "plant-source41-1387", "portrait-source41-1387"},
PlantPackage{1388, "plant-source41-1388", "portrait-source41-1388"},
PlantPackage{1209, "plant-source41-1209", "portrait-source41-1209"},
PlantPackage{1211, "plant-source41-1211", "portrait-source41-1211"},
PlantPackage{1280, "plant-source41-1280", "portrait-source41-1280"},
PlantPackage{1314, "plant-source41-1314", "portrait-source41-1314"},
PlantPackage{1315, "plant-source41-1315", "portrait-source41-1315"},
PlantPackage{1489, "plant-source41-1489", "portrait-source41-1489"},
PlantPackage{1490, "plant-source41-1490", "portrait-source41-1490"},
PlantPackage{kPeaSunFlower, "peasunflower", "portrait-peasunflower"},
            PlantPackage{kCherryShooter,"plant-source41-1001","portrait-source41-1001"},
            PlantPackage{kSunNut,"sunnut","portrait-source41-1006"},
            PlantPackage{kTwinFlower,"plant-source41-1033","portrait-source41-1033"},
            PlantPackage{1187,"plant-source41-1187","portrait-source41-1187"},
            PlantPackage{1180,"plant-source41-1180","portrait-source41-1180"},
            PlantPackage{kDoubleCherry,"plant-source41-1008","portrait-source41-1008"},
            PlantPackage{kDoubleShooter,"plant-source41-1030","portrait-source41-1030"},
            PlantPackage{kGatlingPea, "gatlingpea", "portrait-gatlingpea"},
            PlantPackage{kCherryGatling, "cherrygatling", "portrait-cherrygatling"},
            PlantPackage{kPeaPuff, "peapuff", "portrait-peapuff"},
            PlantPackage{kDoublePuff, "doublepuff", "portrait-doublepuff"},
            PlantPackage{kGatlingPuff,"plant-source41-1065","portrait-source41-1065"},
            PlantPackage{kSplitPea,"plant-source41-1090","portrait-source41-1090"},
            PlantPackage{kCherrySplit,"plant-source41-1108","portrait-source41-1108"},
            PlantPackage{kSplitPuff,"plant-source41-1153","portrait-source41-1153",false},
            PlantPackage{kPuffNut, "plant-source41-1021", "portrait-source41-1021"},
            PlantPackage{kSnowPea, "snowpeashooter", "portrait-snowpeashooter"},
            PlantPackage{kDoubleSnow,"plant-source41-1105","portrait-source41-1105",false},
            PlantPackage{kSnowGatling,"plant-source41-1106","portrait-source41-1106"},
            PlantPackage{kIcePuff, "icepuff", "portrait-icepuff"},
            PlantPackage{kSnowGatlingPuff, "plant-source41-908", "portrait-source41-908"},
            PlantPackage{kCherryNut,"plant-source41-1003","portrait-source41-1003",true},
            PlantPackage{kPotatoNut,"plant-source41-1010","portrait-source41-1010",true},
            PlantPackage{kCherryMine,"plant-source41-1162","portrait-source41-1162",false},
            PlantPackage{26,"plant-source41-26","portrait-source41-26"},
            PlantPackage{32,"plant-source41-32","portrait-source41-32"},
            PlantPackage{1116,"plant-source41-1116","portrait-source41-1116"},
            PlantPackage{28,"plant-source41-28","portrait-source41-28"},
            PlantPackage{36,"plant-source41-36","portrait-source41-36"},
PlantPackage{1320,"plant-source41-1320","portrait-source41-1320"},
PlantPackage{1321,"plant-source41-1321","portrait-source41-1321"},
PlantPackage{1425,"plant-source41-1425","portrait-source41-1425"},
PlantPackage{35,"plant-source41-35","portrait-source41-35"},
PlantPackage{1223,"plant-source41-1223","portrait-source41-1223"},
PlantPackage{1224,"plant-source41-1224","portrait-source41-1224"},
PlantPackage{1225,"plant-source41-1225","portrait-source41-1225"},
PlantPackage{1226,"plant-source41-1226","portrait-source41-1226"},
PlantPackage{1265,"plant-source41-1265","portrait-source41-1265"},
PlantPackage{1480,"plant-source41-1480","portrait-source41-1480"},
PlantPackage{1481,"plant-source41-1481","portrait-source41-1481"},
PlantPackage{1482,"plant-source41-1482","portrait-source41-1482"},
PlantPackage{1483,"plant-source41-1483","portrait-source41-1483"},
            PlantPackage{1111,"plant-source41-1111","portrait-source41-1111"},
            PlantPackage{1113,"plant-source41-1113","portrait-source41-1113",false},
            PlantPackage{1121,"plant-source41-1121","portrait-source41-1121"},
            PlantPackage{1124,"plant-source41-1124","portrait-source41-1124",false},
            PlantPackage{31,"plant-source41-31","portrait-source41-31"},
            PlantPackage{1140,"plant-source41-1140","portrait-source41-1140"},
            PlantPackage{1134,"plant-source41-1134","portrait-source41-1134",false},
            PlantPackage{1138,"plant-source41-1138","portrait-source41-1138",false},
            PlantPackage{1141,"plant-source41-1141","portrait-source41-1141",false},
            PlantPackage{1029,"plant-source41-1029","portrait-source41-1029"},
            PlantPackage{1048,"plant-source41-1048","portrait-source41-1048"},
            PlantPackage{1189,"plant-source41-1189","portrait-source41-1189"},
            PlantPackage{1027,"plant-source41-1027","portrait-source41-1027"},
            PlantPackage{1028,"plant-source41-1028","portrait-source41-1028"},
            PlantPackage{1039,"batch-1039","portrait-source41-1039"},
            PlantPackage{1073,"plant-source41-1073","portrait-source41-1073"},
            PlantPackage{27,"plant-source41-27","portrait-source41-27"},
            PlantPackage{1112,"plant-source41-1112","portrait-source41-1112"},
            PlantPackage{1114,"plant-source41-1114","portrait-source41-1114"},
            PlantPackage{1125,"plant-source41-1125","portrait-source41-1125"},
            PlantPackage{1130,"plant-source41-1130","portrait-source41-1130"},
            PlantPackage{1133,"plant-source41-1133","portrait-source41-1133"},
            PlantPackage{24,"plant-source41-24","portrait-source41-24"},
            PlantPackage{1088,"plant-source41-1088","portrait-source41-1088"},
            PlantPackage{1089,"plant-source41-1089","portrait-source41-1089"},
            PlantPackage{1164,"plant-source41-1164","portrait-source41-1164",true},
            PlantPackage{8,"plant-source41-8","portrait-source41-8"},
            PlantPackage{1022,"plant-source41-1022","portrait-source41-1022"},
            PlantPackage{11,"plant-source41-11","portrait-source41-11"},
            PlantPackage{16,"plant-source41-16","portrait-source41-16"},
            PlantPackage{17,"plant-source41-17","portrait-source41-17"},
            PlantPackage{1155,"plant-source41-1155","portrait-source41-1155"},
            PlantPackage{14,"batch-14","portrait-batch-14"},
            PlantPackage{1058,"batch-1058","portrait-batch-1058"},
            PlantPackage{9,"batch-9","portrait-batch-9"},
            PlantPackage{1024,"batch-1024","portrait-batch-1024"},
            PlantPackage{1025,"batch-1025","portrait-batch-1025"},
            PlantPackage{21,"plant-source41-21","portrait-source41-21"},
            PlantPackage{23,"plant-source41-23","portrait-source41-23"},
PlantPackage{1117,"plant-source41-1117","portrait-source41-1117"},
PlantPackage{1118,"plant-source41-1118","portrait-source41-1118"},
PlantPackage{1119,"plant-source41-1119","portrait-source41-1119"},
PlantPackage{1149,"plant-source41-1149","portrait-source41-1149"},
PlantPackage{1126,"plant-source41-1126","portrait-source41-1126"},
PlantPackage{1079,"plant-source41-1079","portrait-source41-1079",true},
PlantPackage{1081,"plant-source41-1081","portrait-source41-1081",true},
PlantPackage{1159,"plant-source41-1159","portrait-source41-1159"},
PlantPackage{1160,"plant-source41-1160","portrait-source41-1160"},
PlantPackage{1135,"plant-source41-1135","portrait-source41-1135",false},
PlantPackage{1005,"plant-source41-1005","portrait-source41-1005"},
PlantPackage{901,"plant-source41-901","portrait-source41-901"},
PlantPackage{907,"plant-source41-907","portrait-source41-907",false},
PlantPackage{933,"plant-source41-933","portrait-source41-933",true},
PlantPackage{1002,"plant-source41-1002","portrait-source41-1002"},
PlantPackage{1009,"plant-source41-1009","portrait-source41-1009"},
PlantPackage{1015,"plant-source41-1015","portrait-source41-1015"},
PlantPackage{1060,"plant-source41-1060","portrait-source41-1060"},
PlantPackage{1070,"plant-source41-1070","portrait-source41-1070",false},
PlantPackage{1071,"plant-source41-1071","portrait-source41-1071",false},
PlantPackage{1072,"plant-source41-1072","portrait-source41-1072",false},
PlantPackage{1074,"plant-source41-1074","portrait-source41-1074"},
PlantPackage{1075,"plant-source41-1075","portrait-source41-1075"},
PlantPackage{1087,"batch-1087","portrait-source41-1087"},
PlantPackage{1145,"plant-source41-1145","portrait-source41-1145",false},
PlantPackage{1146,"plant-source41-1146","portrait-source41-1146",false},
PlantPackage{1163,"plant-source41-1163","portrait-source41-1163",false},
PlantPackage{1170,"plant-source41-1170","portrait-source41-1170"},
PlantPackage{1190,"plant-source41-1190","portrait-source41-1190",true},
PlantPackage{1031,"plant-source41-1031","portrait-source41-1031"},
PlantPackage{1184,"plant-source41-1184","portrait-source41-1184"},
PlantPackage{1136,"plant-source41-1136","portrait-source41-1136"},
PlantPackage{1137,"plant-source41-1137","portrait-source41-1137"},
PlantPackage{1188,"plant-source41-1188","portrait-source41-1188"},
PlantPackage{1172,"plant-source41-1172","portrait-source41-1172"},
PlantPackage{1158,"plant-source41-1158","portrait-source41-1158"},
PlantPackage{1007,"plant-source41-1007","portrait-source41-1007"},
PlantPackage{919,"plant-source41-919","portrait-source41-919"},
PlantPackage{902,"batch-902","portrait-batch-902"},
PlantPackage{948,"plant-source41-948","portrait-source41-948"},
PlantPackage{1103,"plant-source41-1103","portrait-source41-1103"},
PlantPackage{927,"plant-source41-927","portrait-source41-927",true},
PlantPackage{904,"plant-source41-904","portrait-source41-904",true},
PlantPackage{1047,"plant-source41-1047","portrait-source41-1047"},
PlantPackage{931,"batch-931","portrait-source41-931"},
PlantPackage{906,"plant-source41-906","portrait-source41-906"},
PlantPackage{913,"batch-913","portrait-source41-913"},
PlantPackage{925,"batch-925","portrait-source41-925"},
PlantPackage{1181,"plant-source41-1181","portrait-source41-1181"},
PlantPackage{1176,"plant-source41-1176","portrait-source41-1176"},
PlantPackage{936,"plant-source41-936","portrait-source41-936"},
PlantPackage{1077,"plant-source41-1077","portrait-source41-1077"},
PlantPackage{30,"plant-source41-30","portrait-source41-30"},
PlantPackage{1115,"plant-source41-1115","portrait-source41-1115"},
PlantPackage{1127,"plant-source41-1127","portrait-source41-1127"},
PlantPackage{1128,"plant-source41-1128","portrait-source41-1128"},
PlantPackage{1131,"plant-source41-1131","portrait-source41-1131"},
PlantPackage{1143,"plant-source41-1143","portrait-source41-1143"},
PlantPackage{1144,"plant-source41-1144","portrait-source41-1144"},
PlantPackage{12,"plant-source41-12","portrait-source41-12",false},
PlantPackage{1185,"plant-source41-1185","portrait-source41-1185"},
PlantPackage{1186,"plant-source41-1186","portrait-source41-1186"},
PlantPackage{19,"batch-19","portrait-batch-19"},
PlantPackage{1086,"plant-source41-1086","portrait-source41-1086"},
PlantPackage{1078,"plant-source41-1078","portrait-source41-1078"},
            PlantPackage{29,"plant-source41-29","portrait-source41-29",false},
PlantPackage{1,"plant-source41-1","portrait-source41-1"},
PlantPackage{3,"plant-source41-3","portrait-source41-3"},
PlantPackage{1200,"plant-source41-1200","portrait-source41-1200"},
PlantPackage{1235,"plant-source41-1235","portrait-source41-1235"},
PlantPackage{1278,"plant-source41-1278","portrait-source41-1278"},
PlantPackage{1283,"plant-source41-1283","portrait-source41-1283"},
PlantPackage{1289,"plant-source41-1289","portrait-source41-1289"},
PlantPackage{1311,"plant-source41-1311","portrait-source41-1311"},
PlantPackage{1323,"plant-source41-1323","portrait-source41-1323"},
PlantPackage{4,"plant-source41-4","portrait-source41-4"},
PlantPackage{10,"plant-source41-10","portrait-source41-10"},
PlantPackage{1231,"plant-source41-1231","portrait-source41-1231"},
PlantPackage{1367,"plant-source41-1367","portrait-source41-1367"},
PlantPackage{1419,"plant-source41-1419","portrait-source41-1419"},
PlantPackage{1438,"plant-source41-1438","portrait-source41-1438"},
PlantPackage{1334,"plant-source41-1334","portrait-source41-1334"},
};
struct ProjectilePackage { uint16_t kind; const char* name; const char* state; float radiansPerSecond; bool cosmeticParticlesDeferred=false; };
const ProjectilePackage projectilePackages[] = {
ProjectilePackage{139,"projectile-source41-139","idle",0.0f},
ProjectilePackage{249,"projectile-source41-249","idle",0.0f},
ProjectilePackage{256,"projectile-source41-256","idle",0.0f},
ProjectilePackage{114,"projectile-source41-114","idle",0.0f},
ProjectilePackage{181,"projectile-source41-181","idle",0.0f},
ProjectilePackage{243,"projectile-source41-243","idle",0.0f,true},
ProjectilePackage{263,"projectile-source41-263","idle",0.0f},
ProjectilePackage{232,"projectile-source41-232","r",0.0f},
ProjectilePackage{199,"projectile-source41-199","idle",0.0f},
ProjectilePackage{166,"projectile-source41-166","idle",0.0f},
ProjectilePackage{84,"projectile-source41-84","idle",0.0f},
ProjectilePackage{85,"projectile-source41-85","idle",0.0f},
ProjectilePackage{187,"projectile-source41-187","idle",0.0f},
ProjectilePackage{116,"projectile-source41-116","idle",0.0f},
ProjectilePackage{247,"projectile-source41-247","idle",0.0f},
ProjectilePackage{224,"projectile-source41-224","idle",0.0f},
ProjectilePackage{184,"projectile-source41-184","Solar",0.0f},
ProjectilePackage{178,"projectile-source41-178","idle",0.0f},
ProjectilePackage{179,"projectile-source41-179","idle",0.0f},
ProjectilePackage{244,"projectile-source41-244","idle",0.0f},
ProjectilePackage{17,"projectile-source41-17","idle",0.0f,true},
ProjectilePackage{16,"projectile-source41-16","idle",0.0f,true},
ProjectilePackage{248,"projectile-source41-248","idle",0.0f},
ProjectilePackage{245,"projectile-source41-245","idle",0.0f},
ProjectilePackage{241,"projectile-source41-241","idle",0.0f},
ProjectilePackage{233,"projectile-source41-233","idle",0.0f},
ProjectilePackage{231,"projectile-source41-231","idle",0.0f},
ProjectilePackage{230,"projectile-source41-230","idle",0.0f},
ProjectilePackage{223,"projectile-source41-223","idle",0.0f},
ProjectilePackage{221,"projectile-source41-221","idle",0.0f},
ProjectilePackage{219,"projectile-source41-219","idle",0.0f},
ProjectilePackage{218,"projectile-source41-218","idle",0.0f},
ProjectilePackage{217,"projectile-source41-217","idle",0.0f},
ProjectilePackage{211,"projectile-source41-211","idle",0.0f},
ProjectilePackage{192,"projectile-source41-192","idle",0.0f},
ProjectilePackage{191,"projectile-source41-191","idle",0.0f},
ProjectilePackage{185,"projectile-source41-185","idle",0.0f},
ProjectilePackage{183,"projectile-source41-183","idle",0.0f},
ProjectilePackage{174,"projectile-source41-174","idle",0.0f},
ProjectilePackage{167,"projectile-source41-167","idle",0.0f},
ProjectilePackage{165,"projectile-source41-165","idle",0.0f},
ProjectilePackage{157,"projectile-source41-157","idle",0.0f},
ProjectilePackage{151,"projectile-source41-151","idle",0.0f},
ProjectilePackage{150,"projectile-source41-150","idle",0.0f},
ProjectilePackage{149,"projectile-source41-149","idle",0.0f},
ProjectilePackage{148,"projectile-source41-148","idle",0.0f},
ProjectilePackage{142,"projectile-source41-142","idle",0.0f},
ProjectilePackage{138,"projectile-source41-138","idle",0.0f},
ProjectilePackage{136,"projectile-source41-136","idle",0.0f},
ProjectilePackage{134,"projectile-source41-134","idle",0.0f},
ProjectilePackage{128,"projectile-source41-128","idle",0.0f},
ProjectilePackage{125,"projectile-source41-125","idle",0.0f},
ProjectilePackage{124,"projectile-source41-124","idle",0.0f},
ProjectilePackage{115,"projectile-source41-115","idle",0.0f},
ProjectilePackage{113,"projectile-source41-113","idle",0.0f},
ProjectilePackage{103,"projectile-source41-103","idle",0.0f},
ProjectilePackage{96,"projectile-source41-96","idle",0.0f},
ProjectilePackage{33,"projectile-source41-33","idle",0.0f},
ProjectilePackage{135,"projectile-source41-135","idle",0.0f},
ProjectilePackage{141,"projectile-source41-141","idle",0.0f},
ProjectilePackage{169,"projectile-source41-169","idle",0.0f},
ProjectilePackage{170,"projectile-source41-170","idle",0.0f},
ProjectilePackage{188,"projectile-source41-188","idle",0.0f},
ProjectilePackage{212,"projectile-source41-212","idle",0.0f},
ProjectilePackage{213,"projectile-source41-213","idle",0.0f},
ProjectilePackage{214,"projectile-source41-214","idle",0.0f},
ProjectilePackage{215,"projectile-source41-215","idle",0.0f},
ProjectilePackage{216,"projectile-source41-216","idle",0.0f},
ProjectilePackage{222,"projectile-source41-222","springMelon_idle_obsidian",0.0f},
ProjectilePackage{72,"projectile-source41-72","idle",0.0f},
ProjectilePackage{252,"projectile-source41-252","idle",0.0f},
ProjectilePackage{159,"projectile-source41-159","idle",0.0f},
ProjectilePackage{160,"projectile-source41-160","idle",0.0f},
ProjectilePackage{161,"projectile-source41-161","idle",0.0f},
ProjectilePackage{162,"projectile-source41-162","idle",0.0f},
ProjectilePackage{163,"projectile-source41-163","idle",0.0f},
ProjectilePackage{111,"projectile-source41-111","springMelon_idle",0.0f},
ProjectilePackage{146,"projectile-source41-146","idle",0.0f},
ProjectilePackage{209,"projectile-source41-209","idle",0.0f},
ProjectilePackage{137,"projectile-source41-137","idle",0.0f},
ProjectilePackage{106,"projectile-source41-106","idle",0.0f},
ProjectilePackage{198,"projectile-source41-198","idle",0.0f},
ProjectilePackage{152,"projectile-source41-152","idle",0.0f},
ProjectilePackage{262,"projectile-source41-262","idle",0.0f},
ProjectilePackage{261,"projectile-source41-261","idle",0.0f},
ProjectilePackage{164,"projectile-source41-164","idle",0.0f},
ProjectilePackage{240,"projectile-source41-240","idle",0.0f},
ProjectilePackage{50,"projectile-source41-50","idle",0.0f},
ProjectilePackage{182,"projectile-source41-182","idle",0.0f},
ProjectilePackage{131,"projectile-source41-131","idle",0.0f},
ProjectilePackage{130,"projectile-source41-130","idle",0.0f},
ProjectilePackage{229,"source-bullet41-229","idle",0.0f},
ProjectilePackage{143,"source-bullet41-143","idle",0.0f},
ProjectilePackage{228,"projectile-source41-228","idle",0.0f},
ProjectilePackage{180,"projectile-source41-180","idle",0.0f},
ProjectilePackage{257,"projectile-source41-257","idle",0.0f},
ProjectilePackage{207,"projectile-source41-207","idle",0.0f},
ProjectilePackage{210,"projectile-source41-210","idle",0.0f},
ProjectilePackage{208,"projectile-source41-208","idle",0.0f},
ProjectilePackage{129,"projectile-source41-129","idle",0.0f},
ProjectilePackage{204,"projectile-source41-204","idle",0.0f},
ProjectilePackage{171,"projectile-source41-171","idle",0.0f},
ProjectilePackage{226,"projectile-source41-226","idle",0.0f},
ProjectilePackage{140,"projectile-source41-140","idle",0.0f},
ProjectilePackage{225,"projectile-source41-225","idle",0.0f},
ProjectilePackage{120,"projectile-source41-120","idle",0.0f},
ProjectilePackage{260,"projectile-source41-260","idle",0.0f},
ProjectilePackage{203,"projectile-source41-203","idle",0.0f},
ProjectilePackage{242,"projectile-source41-242","idle",0.0f},
ProjectilePackage{200,"projectile-source41-200","idle",0.0f},
ProjectilePackage{197,"projectile-source41-197","idle",0.0f},
ProjectilePackage{196,"projectile-source41-196","idle",0.0f},
ProjectilePackage{186,"projectile-source41-186","idle",0.0f},
ProjectilePackage{176,"projectile-source41-176","idle",0.0f},
ProjectilePackage{253,"projectile-source41-253","idle",0.0f},
ProjectilePackage{158,"projectile-source41-158","idle",0.0f},
ProjectilePackage{193,"projectile-source41-193","idle",0.0f},
ProjectilePackage{168,"projectile-source41-168","idle",0.0f},
ProjectilePackage{110,"projectile-source41-110","idle",0.0f},
ProjectilePackage{104,"projectile-source41-104","idle",0.0f},
ProjectilePackage{206,"projectile-source41-206","idle",0.0f},
ProjectilePackage{154,"projectile-source41-154","idle",0.0f},
ProjectilePackage{153,"projectile-source41-153","idle",0.0f},
ProjectilePackage{246,"projectile-source41-246","idle",0.0f},
ProjectilePackage{155,"projectile-source41-155","idle",0.0f},
ProjectilePackage{133,"projectile-source41-133","idle",0.0f},
ProjectilePackage{132,"projectile-source41-132","idle",0.0f},
ProjectilePackage{126,"projectile-source41-126","idle",0.0f},
ProjectilePackage{123,"projectile-source41-123","idle",0.0f},
ProjectilePackage{234,"projectile-source41-234","idle",0.0f},
ProjectilePackage{195,"projectile-source41-195","idle",0.0f},
ProjectilePackage{194,"projectile-source41-194","idle",0.0f},
ProjectilePackage{220,"projectile-source41-220","idle",0.0f},
ProjectilePackage{202,"projectile-source41-202","idle",0.0f},
ProjectilePackage{127,"projectile-source41-127","idle",0.0f},
ProjectilePackage{201,"projectile-source41-201","idle",0.0f},
ProjectilePackage{0,"projectile-source41-0","idle",0.0f},
ProjectilePackage{9,"projectile-source41-9","idle",0.0f},
ProjectilePackage{105,"projectile-source41-105","FirePeaIdle",0.0f},
ProjectilePackage{107,"projectile-source41-107","FirePeaIdle",0.0f},
ProjectilePackage{144,"projectile-source41-144","idle",0.0f},
ProjectilePackage{145,"projectile-source41-145","idle",0.0f},
ProjectilePackage{147,"projectile-source41-147","idle",0.0f},
ProjectilePackage{189,"projectile-source41-189","idle",0.0f},
ProjectilePackage{190,"projectile-source41-190","idle",0.0f},
ProjectilePackage{205,"projectile-source41-205","idle",0.0f},
ProjectilePackage{239,"projectile-source41-239","idle",0.0f},
ProjectilePackage{235,"projectile-source41-235","idle",0.0f},
ProjectilePackage{236,"projectile-source41-236","idle",0.0f},
ProjectilePackage{237,"projectile-source41-237","idle",0.0f},
ProjectilePackage{238,"projectile-source41-238","idle",0.0f},
ProjectilePackage{250,"projectile-source41-250","idle",0.0f},
ProjectilePackage{251,"projectile-source41-251","idle",0.0f},
ProjectilePackage{254,"projectile-source41-254","idle",0.0f},
ProjectilePackage{255,"projectile-source41-255","idle",0.0f},
ProjectilePackage{108,"projectile-source41-108","idle",0.0f},
ProjectilePackage{109,"projectile-source41-109","Solar",0.0f},
ProjectilePackage{90,"projectile-source41-90","idle",0.0f},
ProjectilePackage{95,"projectile-source41-95","idle",0.0f},
ProjectilePackage{175,"projectile-source41-175","idle",0.0f},
ProjectilePackage{177,"projectile-source41-177","idle",0.0f},
ProjectilePackage{117,"projectile-source41-117","idle",0.0f},
ProjectilePackage{118,"projectile-source41-118","idle",0.0f},
ProjectilePackage{121,"projectile-source41-121","idle",0.0f},
ProjectilePackage{122,"projectile-source41-122","idle",0.0f},
ProjectilePackage{156,"projectile-source41-156","idle",0.0f},
ProjectilePackage{172,"projectile-source41-172","idle",0.0f},
ProjectilePackage{173,"projectile-source41-173","idle",0.0f},
ProjectilePackage{258,"projectile-source41-258","idle",0.0f},
ProjectilePackage{259,"projectile-source41-259","idle",0.0f},
ProjectilePackage{227,"projectile-source41-227","idle",0.0f},
ProjectilePackage{8,"projectile-source41-8","idle",0.0f},
ProjectilePackage{51,"projectile-source41-51","idle",0.0f},
ProjectilePackage{14,"projectile-source41-14","idle",0.0f},

ProjectilePackage{43,"projectile-source41-43","idle",0.0f},
ProjectilePackage{44,"projectile-source41-44","idle",0.0f},
ProjectilePackage{45,"projectile-source41-45","idle",0.0f},
ProjectilePackage{48,"projectile-source41-48","idle",0.0f},

ProjectilePackage{42,"projectile-source41-42","idle",0.0f},
ProjectilePackage{6,"projectile-source41-6","r",0.0f},
ProjectilePackage{20,"projectile-source41-20","idle",0.0f},
ProjectilePackage{29,"projectile-source41-29","idle",0.0f},
ProjectilePackage{32,"projectile-source41-32","idle",0.0f},
ProjectilePackage{34,"projectile-source41-34","idle",0.0f},
ProjectilePackage{35,"projectile-source41-35","idle",0.0f},
ProjectilePackage{41,"projectile-source41-41","idle",0.0f},
ProjectilePackage{65,"projectile-source41-65","idle",0.0f},
ProjectilePackage{68,"projectile-source41-68","idle",0.0f},
ProjectilePackage{69,"projectile-source41-69","idle",0.0f},
ProjectilePackage{73,"projectile-source41-73","idle",0.0f},
ProjectilePackage{77,"projectile-source41-77","idle",0.0f},
ProjectilePackage{79,"projectile-source41-79","idle",0.0f},
ProjectilePackage{80,"projectile-source41-80","idle",0.0f},
ProjectilePackage{82,"projectile-source41-82","idle",0.0f},
ProjectilePackage{83,"projectile-source41-83","idle",0.0f},
ProjectilePackage{89,"projectile-source41-89","idle",0.0f},
ProjectilePackage{94,"projectile-source41-94","idle",0.0f},
ProjectilePackage{91,"projectile-source41-91","idle",0.0f},
ProjectilePackage{49,"projectile-source41-49","idle",0.0f},
ProjectilePackage{30,"projectile-batch-30","FirePeaIdle",0.0f},

ProjectilePackage{3,"projectile-source41-3","idle",0.0f},
ProjectilePackage{4,"projectile-source41-4","r",0.0f},
ProjectilePackage{5,"projectile-source41-5","r",0.0f},
ProjectilePackage{23,"projectile-source41-23","idle",0.0f},
ProjectilePackage{38,"projectile-source41-38","idle",0.0f},
ProjectilePackage{40,"projectile-source41-40","idle",0.0f},
ProjectilePackage{61,"projectile-source41-61","idle",0.0f},
ProjectilePackage{62,"projectile-source41-62","idle",0.0f},
ProjectilePackage{63,"projectile-source41-63","idle",0.0f},
ProjectilePackage{64,"projectile-source41-64","idle",0.0f},
ProjectilePackage{71,"projectile-source41-71","idle",0.0f},
ProjectilePackage{75,"projectile-source41-75","idle",0.0f},
ProjectilePackage{86,"projectile-source41-86","idle",0.0f},
ProjectilePackage{264,"projectile-source41-264","idle",0.0f},
ProjectilePackage{265,"projectile-source41-265","idle",0.0f},
ProjectilePackage{267,"projectile-source41-267","idle",0.0f},
ProjectilePackage{266,"projectile-source41-266","idle",0.0f},
ProjectilePackage{268,"projectile-source41-268","idle",0.0f},
ProjectilePackage{100,"projectile-source41-100","idle",0.0f},
ProjectilePackage{7,"projectile-source41-7","idle",0.0f},
ProjectilePackage{36,"projectile-source41-36","idle",0.0f},
ProjectilePackage{47,"projectile-source41-47","idle",0.0f},
ProjectilePackage{101,"projectile-source41-101","idle",0.0f},
ProjectilePackage{58,"projectile-source41-58","idle",0.0f},
ProjectilePackage{59,"projectile-source41-59","idle",0.0f},
ProjectilePackage{87,"projectile-source41-87","FirePeaIdle",0.0f},
ProjectilePackage{88,"projectile-batch-88","FirePeaIdle",0.0f}, // Attached87 FX only; no native projectile authority.
ProjectilePackage{93,"projectile-source41-93","idle",0.0f},
ProjectilePackage{98,"projectile-source41-98","idle",0.0f},
ProjectilePackage{99,"projectile-source41-99","idle",0.0f},
ProjectilePackage{25,"projectile-source41-25","FirePeaIdle",0.0f},
ProjectilePackage{26,"projectile-source41-26","FirePeaIdle",0.0f},
ProjectilePackage{27,"projectile-source41-27","FirePeaIdle",0.0f},
ProjectilePackage{11, "projectile-source41-11", "idle", 0.0f},
ProjectilePackage{46,"projectile-source41-46","idle",0.0f},
ProjectilePackage{92,"projectile-source41-92","idle",0.0f},
ProjectilePackage{102,"projectile-source41-102","idle",0.0f},
ProjectilePackage{21,"projectile-source41-21","idle",0.0f,true},
ProjectilePackage{22, "projectile-source41-22", "idle", 0.0f},
ProjectilePackage{24,"projectile-source41-24","idle",0.0f},
ProjectilePackage{97,"projectile-source41-97","idle",0.0f},
ProjectilePackage{12,"projectile-source41-12","rotate",0.0f},
ProjectilePackage{28,"projectile-source41-28","idle",0.0f},
ProjectilePackage{1, "projectile-source41-1", "idle", 0.0f},
            ProjectilePackage{2,"projectile-source41-2","r",0.0f},
            ProjectilePackage{10,"projectile-source41-10","idle",0.0f},
            ProjectilePackage{15, "projectile-source41-15", "idle", 0.0f},
            ProjectilePackage{18,"projectile-source41-18","idle",0.0f},
            ProjectilePackage{53,"projectile-source41-53","idle",0.0f},
            ProjectilePackage{54, "projectile-source41-54", "idle", 0.0f},
            ProjectilePackage{55,"projectile-source41-55","idle",0.0f},
            ProjectilePackage{56,"projectile-source41-56","idle",0.0f},
            ProjectilePackage{57,"projectile-source41-57","idle",0.0f},
            ProjectilePackage{66,"projectile-source41-66","idle",0.0f},
            ProjectilePackage{67,"projectile-source41-67","idle",0.0f},
            ProjectilePackage{70,"projectile-source41-70","idle",0.0f},
            ProjectilePackage{74,"projectile-source41-74","idle",0.0f},
            ProjectilePackage{76,"projectile-source41-76","idle",0.0f},
            ProjectilePackage{78,"projectile-source41-78","idle",0.0f},
            ProjectilePackage{81,"projectile-source41-81","idle",0.0f},
            ProjectilePackage{13,"projectile-colorfulpuff","idle",0.0f},
            ProjectilePackage{37,"projectile-source41-37","idle",0.0f},
            ProjectilePackage{39,"projectile-source41-39","idle",0.0f},
            ProjectilePackage{52,"projectile-source41-52","idle",0.0f},
            ProjectilePackage{60,"projectile-source41-60","idle",0.0f},
            ProjectilePackage{112,"projectile-source41-112","idle",0.0f},
            ProjectilePackage{119,"projectile-source41-119","idle",0.0f}
};
const PlantPackage* PlantPackageFor(uint16_t kind)
{ for (const auto& package : plantPackages) if (package.kind == kind) return &package; return nullptr; }
const ProjectilePackage* ProjectilePackageFor(uint16_t kind)
{ for (const auto& package : projectilePackages) if (package.kind == kind) return &package; return nullptr; }
bool NativePlantArtwork(uint16_t kind)
{
    if(FusionUsesSource41Plant(kind))return false;
    switch (kind) { case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 10: case 18: return true; default: return false; }
}
float SourceUnderlayerCarrierHeight377(Plant* plant)
{
    if (!plant || !IsNativeFusionBoard(plant->mBoard) ||
        (plant->mSeedType != SEED_LILYPAD && plant->mSeedType != SEED_FLOWERPOT)) return 0.0f;
    // Imported underlayers already contain their body -> Shadow placement.
    // Remove the native artwork's rest-height padding, retaining native bobbing
    // and the unchanged gameplay shadow/cell coordinates.
    return PlantDrawHeightOffset(plant->mBoard,plant,plant->mSeedType,plant->mPlantCol,plant->mRow,true);
}
bool SourcePlantVisualGround377(Plant* plant,float& x,float& y)
{
    if(NativeSourcePuffChomper1459Ground41(plant,x,y))return true;
    if(NativeSourceSeaNut1293Ground41(plant,x,y))return true;
    if(NativeSourcePlantwalker41Ground(plant,x,y))return true;
    if (!plant->GetShadowCenter(x,y)) return false;
    y -= SourceUnderlayerCarrierHeight377(plant);
    if(const auto*d=GetNativePlantData(plant);d&&FusionUsesSource41Plant(d->kind)){
        if(plant->mSeedType!=SEED_FLOWERPOT&&plant->mSeedType!=SEED_LILYPAD&&!plant->mSquished)
            if(auto*pot=plant->mBoard->GetFlowerPotAt(plant->mPlantCol,plant->mRow);pot&&!pot->mSquished)y-=PlantFlowerPotHeightOffset(plant->mSeedType,1.f);
        y-=d->sourcePotRootLift41*float(GetNativeFusionPixelsY(plant->mBoard));
        if(SourceGrave41Kind(d->kind))y+=d->sourceGraveOffsetY41*float(GetNativeFusionPixelsY(plant->mBoard));
    }else if(NativeSource41PotRaisesPlant(plant))
    {y-=PlantFlowerPotHeightOffset(plant->mSeedType,1.f);y-=.1f*float(GetNativeFusionPixelsY(plant->mBoard));}
    return true;
}
struct NativePlantRestAnchor289 {uint16_t kind;float shadowX,shadowY;};
// Source-loader-verified runtime prefabs, exact serialized ROOT -> Shadow
// rest TRS, composed with the same root-position normalizer as animation.json
// anchors.shadow. Native artwork deliberately has no source sprite model.
constexpr NativePlantRestAnchor289 nativePlantRestAnchors289[]={
    {0,0.f,.184f},{1,.0768900132f,.198f},{2,-.033f,.1089f},
    {3,.006f,.105f},{4,.025f,.2625f},{5,-.08f,.16f},
    {6,.0045f,.0885f},{7,-.069f,.171f},{10,.018f,.15f},{18,-.0108f,.1512f}};
bool NativeProjectileArtwork(uint16_t kind)
{
    switch (kind) { case 0: case 8: case 9: case 52: case 59: case 60: return true; default: return false; }
}
struct VisualNeeds { std::set<uint16_t> plants, projectiles; };
void AddProjectileNeed(VisualNeeds& needs, uint16_t kind)
{
    if (!ProjectilePackageFor(kind) && !NativeProjectileArtwork(kind))
        throw std::runtime_error("unregistered native Fusion projectile visual kind="+std::to_string(kind));
    needs.projectiles.insert(kind);
    if (kind == 87) needs.projectiles.insert(88);
    if (kind == 72) for(uint16_t child:{61,62,63,64}) needs.projectiles.insert(child);
    if (kind == 0) for (uint16_t hot : {25,26,27}) needs.projectiles.insert(hot);
}
VisualNeeds CollectVisualNeeds(std::span<const uint16_t> plantKinds, std::span<const uint16_t> projectileKinds)
{
    VisualNeeds needs;
    std::vector<uint16_t> pending(plantKinds.begin(), plantKinds.end());
    for (size_t index = 0; index < pending.size(); ++index)
    {
        const auto kind = pending[index];
        if (!needs.plants.insert(kind).second) continue;
        if ((GetNativeSeedForPlant(kind) == SEED_NONE&&kind!=251) || (!PlantPackageFor(kind) && !NativePlantArtwork(kind)))
            throw std::runtime_error("unregistered native Fusion plant visual kind="+std::to_string(kind));
        // Only actual natural callbacks, never all outgoing fusion recipes.
        if (kind == 1024) pending.push_back(9);
        if(FusionUsesSource41Plant(kind)&&kind==981)pending.push_back(957);
         if(FusionUsesSource41Plant(kind)&&kind==935)pending.push_back(976);
         if(FusionUsesSource41Plant(kind)&&kind==967)pending.push_back(924);
        if (kind == 1162) pending.push_back(4);
        if (kind == 1000) AddProjectileNeed(needs,8);
        if(kind==943&&FusionUsesSource41Plant(943)){AddProjectileNeed(needs,140);AddProjectileNeed(needs,141);}
        if(kind==932&&FusionUsesSource41Plant(932)){AddProjectileNeed(needs,98);AddProjectileNeed(needs,99);}
        if(FusionUsesSource41Plant(kind)&&kind==1423){pending.push_back(255);AddProjectileNeed(needs,2);}
        if(FusionUsesSource41Plant(kind)&&kind==1271)AddProjectileNeed(needs,0);
        if(FusionUsesSource41Plant(kind)&&kind==1416){AddProjectileNeed(needs,101);AddProjectileNeed(needs,224);}
        if(FusionUsesSource41Plant(kind)&&kind==939){pending.push_back(901);AddProjectileNeed(needs,3);}
        if(FusionUsesSource41Plant(kind)&&kind==1302)AddProjectileNeed(needs,9);
        if(FusionUsesSource41Plant(kind)&&kind==312){AddProjectileNeed(needs,261);AddProjectileNeed(needs,262);}
        if(FusionUsesSource41Plant(kind)&&kind==979)AddProjectileNeed(needs,0);
        if(FusionUsesSource41Plant(kind)&&SourceDirectShooterTail8Kind41(kind))AddProjectileNeed(needs,kind==1175?9:0);
        if(FusionUsesSource41Plant(kind)&&kind==1007)AddProjectileNeed(needs,7);
        if(FusionUsesSource41Plant(kind)&&kind==1364)pending.push_back(4);
        if(FusionUsesSource41Plant(kind)&&kind==235){AddProjectileNeed(needs,130);AddProjectileNeed(needs,131);}
        if(FusionUsesSource41Plant(kind)&&kind==40){AddProjectileNeed(needs,101);AddProjectileNeed(needs,224);}
        if(FusionUsesSource41Plant(kind)&&(kind==364||kind==1277))AddProjectileNeed(needs,41);
        if(FusionUsesSource41Plant(kind)&&kind==1331)AddProjectileNeed(needs,179);
        if(FusionUsesSource41Plant(kind)&&kind==1435)AddProjectileNeed(needs,0);
        if(FusionUsesSource41Plant(kind))if(const auto*p=FindSourceThrower41(kind)){
            AddProjectileNeed(needs,p->primary);if(p->secondary)AddProjectileNeed(needs,p->secondary);
            AddProjectileNeed(needs,59);if(kind==1439)AddProjectileNeed(needs,52);
        }
        if(FusionUsesSource41Plant(kind)&&kind==1366)AddProjectileNeed(needs,0);
        if(FusionUsesSource41Plant(kind)){if(kind==1356){AddProjectileNeed(needs,193);AddProjectileNeed(needs,39);}if(kind==1488)AddProjectileNeed(needs,37);}
        if(FusionUsesSource41Plant(kind)){if(kind==929)AddProjectileNeed(needs,95);if(kind==1359)AddProjectileNeed(needs,52);if(kind==1360){AddProjectileNeed(needs,54);AddProjectileNeed(needs,55);}if(kind==1361)AddProjectileNeed(needs,59);}
        if(FusionUsesSource41Plant(kind))if(const auto* star=FindSourceStar41(kind))AddProjectileNeed(needs,star->projectile);
        if (FusionUsesSource41Plant(kind)&&kind==1412) AddProjectileNeed(needs,39);
        if(FusionUsesSource41Plant(kind)&&kind==311)AddProjectileNeed(needs,249);
        if(FusionUsesSource41Plant(kind)&&kind==909){AddProjectileNeed(needs,49);AddProjectileNeed(needs,199);}
        if(FusionUsesSource41Plant(kind)&&kind==948){for(uint16_t shot:{0,27,87,105,107,108,109,144,145,147,154,190,205,239,254,255})AddProjectileNeed(needs,shot);pending.push_back(1198);}
        if(FusionUsesSource41Plant(kind)&&kind==902)for(uint16_t shot:{235,236,237,238})AddProjectileNeed(needs,shot);
        if(FusionUsesSource41Plant(kind)&&(kind==1052||kind==902))
            for(uint16_t shot:{105,108,109})AddProjectileNeed(needs,shot);
        if (kind == 929 || kind == 1192 || kind == 1171) AddProjectileNeed(needs,92);
        if (kind == 1183) { AddProjectileNeed(needs,15); AddProjectileNeed(needs,97); }
        if (kind == 1064 || kind == 1173 || kind == 1179) AddProjectileNeed(needs,28);
        if (kind == 20 || kind == 22 || kind == 1055 || kind == 1059 || kind == 1061 || kind == 1080)
        { AddProjectileNeed(needs,0); AddProjectileNeed(needs,15); AddProjectileNeed(needs,97); }
        if (kind == 6) AddProjectileNeed(needs,9);
        if (kind == 252 || kind == 1067 || kind == 1068 || kind == 1069) pending.push_back(12);
        if (kind == 1013) for(uint16_t shot:{4,5,6}) AddProjectileNeed(needs,shot);
        if (kind == 903 || kind == 921) AddProjectileNeed(needs,89);
        if (kind == 1177) AddProjectileNeed(needs,94);
        if (kind == 1051) AddProjectileNeed(needs,29);
        if (kind == 1066) AddProjectileNeed(needs,32);
        if (kind == 252) AddProjectileNeed(needs,20);
        if (kind == 1067 || kind == 1076) AddProjectileNeed(needs,37);
        if (kind == 1068) AddProjectileNeed(needs,34);
        if (kind == 1069) AddProjectileNeed(needs,35);
        if (kind == 1076) AddProjectileNeed(needs,9);
        if (kind == 1083) AddProjectileNeed(needs,41);
        if (kind == 1085) AddProjectileNeed(needs,42);
        if(const auto* star=FindFusionStar269Profile(kind))
            if(star->projectile!=65535)AddProjectileNeed(needs,star->projectile);
        if(kind==1104)AddProjectileNeed(needs,39);
        if(kind==1026||kind==924)AddProjectileNeed(needs,14);
        if(kind==934){AddProjectileNeed(needs,75);AddProjectileNeed(needs,53);}
        if (const auto* cannon=FindFusionCannon268Profile(kind)) AddProjectileNeed(needs,cannon->projectileKind);
        if (kind == 914) for(uint16_t shot:{61,62,63,64}) AddProjectileNeed(needs,shot);
        if (kind == 1139) {AddProjectileNeed(needs,79);AddProjectileNeed(needs,80);}
        if (kind == 1142) AddProjectileNeed(needs,83);
        if (kind == 1342) AddProjectileNeed(needs,52);
        if (kind == 966) AddProjectileNeed(needs,188);
        if (kind == 915) AddProjectileNeed(needs,85);
        if (kind == 902)
        {
            for (uint16_t shot : {0,3,11,15,36,87,97}) AddProjectileNeed(needs,shot);
            pending.push_back(1054);
        }
        if (kind == 932) { AddProjectileNeed(needs,98); AddProjectileNeed(needs,99); }
        if (IsFusionUmbrellaBatchKind(kind)) { AddProjectileNeed(needs,58); AddProjectileNeed(needs,59); }
        if (const auto* profile = FindFusionShooterTimingProfile(kind))
            if (profile->projectileKind != 0xffff) AddProjectileNeed(needs,profile->projectileKind);
        for (bool alternate : {false,true})
        {
            const auto* lobber=FusionUsesSource41Plant(kind)?FindFusionSource41LobberProfile(kind,alternate):nullptr;
            if(!lobber)lobber=FindFusionLobberProfile(kind,alternate);
            if(lobber)AddProjectileNeed(needs,lobber->projectileKind);
            if (const auto* profile = FindFusionBatchTimingProfile(kind,alternate))
                if (profile->projectileKind != 0xffff) AddProjectileNeed(needs,profile->projectileKind);
        }
    }
    for (auto kind : projectileKinds) AddProjectileNeed(needs,kind);
    return needs;
}
void TraceVisualResidency(LawnApp* app, size_t plants, size_t projectiles, size_t portraits) noexcept
{
    try
    {
    const auto textures = FusionAnimation::GetTextureCacheStats(app);
    LawnNet::NetTrace("Fusion native source model cache plants=%zu projectiles=%zu portraits=%zu lazy=1",
        plants,projectiles,portraits);
    LawnNet::NetTrace("Fusion native source texture cache unique=%llu loaded=%llu reused=%llu liveRgbaBytes=%llu weakIndex=1",
        static_cast<unsigned long long>(textures.uniqueContents),static_cast<unsigned long long>(textures.loadedImages),
        static_cast<unsigned long long>(textures.reusedImages),static_cast<unsigned long long>(textures.retainedRgbaBytes));
    }
    catch (...) { /* Telemetry cannot veto an already validated resource commit. */ }
}

Plant* PumpkinBackOwner(Plant* pumpkin)
{
    if (!pumpkin || !pumpkin->mBoard) return nullptr;
    Plant* inside = pumpkin->IsOnBoard() ? pumpkin->mBoard->GetTopPlantAt(pumpkin->mPlantCol,pumpkin->mRow,
        PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION) : nullptr;
    if (inside && (inside->mRenderOrder > pumpkin->mRenderOrder || inside->mOnBungeeState == GETTING_GRABBED_BY_BUNGEE)) inside = nullptr;
    return inside ? inside : pumpkin;
}
}

struct NativeVisuals::Impl
{
    struct PlantVisual
    {
        FusionAnimation animation;
        std::unique_ptr<NativeSourceRigMesh41>rig993;
        std::map<std::string,std::string>rigBoneNodes993;
        float shadowX = 0, shadowY = 0;std::string sourceAxisPath41;
        FusionAnimationDrawOptions options;
        FusionAnimationDrawOptions damageOptions[3];
        FusionAnimationDrawOptions pumpkinBackOptions;
        bool pumpkin = false;
        std::vector<std::string> independentAnimators314;
        std::vector<std::string> capturedSpritePaths314;
        std::string baseState, actionState;
        std::vector<FusionAnimationDrawOptions::ExtraState> idleLayers, shotLayers, sourceDefaultLayers;
        std::map<uint16_t,std::string> bodySpriteVariants;
        std::vector<std::string> grabSpritePaths;
    };
    struct PlantPose
    {
        const char* baseState=nullptr;
        const char* actionState=nullptr;
        float baseSeconds=0,actionSeconds=-1;
        FusionAnimationDrawOptions options;
    };
    bool BuildPlantPose(Plant* plant,const PlantVisual& visual,PlantPose& out);
    bool BuildHypnoRigInput993_41(Plant*,const PlantVisual&,SourceRigInput41&);
    bool BuildFrozenHypnoRigInput993_41(const PlantVisual&,const FrozenSourcePose314&,SourceRigInput41&);
    struct ProjectileVisual
    {
        FusionAnimation animation;
        FusionAnimationDrawOptions options;
        const char* state = "idle";
        float radiansPerSecond = 0.0f;
        std::string variantNodePath;
        std::vector<std::string> variantSprites;
        std::string heatedSprite;
        int64_t sourceBox41=0;bool nonBoxCollider41=false;
    };
    LawnApp* app = nullptr;
    std::filesystem::path root;
    static std::unique_ptr<PlantVisual> LoadPlant(LawnApp* app, const std::filesystem::path& root, const PlantPackage& package);
    static std::unique_ptr<ProjectileVisual> LoadProjectile(LawnApp* app, const std::filesystem::path& root, const ProjectilePackage& package);
    static std::unique_ptr<Sexy::MemoryImage> BakePortrait(LawnApp* app, const std::filesystem::path& root, const PlantPackage& package);
    std::map<uint16_t, std::unique_ptr<Sexy::MemoryImage>> portraits;
    std::map<uint16_t, std::unique_ptr<PlantVisual>> plants;
    struct SourcePlantImage41 {FusionAnimation animation;std::string state,axisPath;float shadowX=0,shadowY=0;std::vector<std::string>spritePaths,previewHidden;std::vector<FusionAnimationDrawOptions::ExtraState>layers;};
    std::map<uint16_t,std::unique_ptr<SourcePlantImage41>>sourcePlantImages41;
    struct SourceHoloImageClock41 {uint32_t token=0,epoch=0;uint64_t lifetime=0;std::vector<uint64_t>startMs;};
    std::map<uint32_t,SourceHoloImageClock41>sourceHoloImageClock41; // LOCAL UnscaledTime presentation only.
    std::set<uint16_t>sourceImageErrors41;
    std::map<uint16_t,size_t> capturePins314;
    std::map<uint8_t,std::unique_ptr<FusionAnimation>> equipment;
    std::unique_ptr<FusionAnimation> fertilize269,sourceRedLine41;
    std::unique_ptr<FusionAnimation> sourceScaryGold22041,sourceScaryGoldHammer22041;
    std::array<std::unique_ptr<FusionAnimation>,10> sourceGraves41;
    std::map<int,std::unique_ptr<FusionAnimation>> companions;
    std::unique_ptr<FusionAnimation> laserBall269,sourceTimeBomb41,sourceCornerTip21941;
    std::unique_ptr<FusionAnimation> bigSpike1487; // Immutable pure child model; canonical instances live on their real parent.
    std::map<int,std::unique_ptr<FusionAnimation>> worldAux; // Asset cache only; no actor/clock domain.
    std::map<uint16_t, std::unique_ptr<ProjectileVisual>> projectiles;
    DWORD resourceThread = 0;
    bool prewarmPlanned = false, prewarmMemoryReported = false, prewarmThreadReported = false;
    std::set<uint16_t> prewarmBank, prewarmLive, prewarmPlants, prewarmProjectiles, prewarmReady, prewarmReported;
    std::vector<std::pair<uint16_t,VisualNeeds>> prewarmCandidates;
    // One complete object per non-playing frame: model, portrait, projectile, external Laser ball.
    std::vector<std::pair<uint8_t,uint16_t>> prewarmJobs;
    size_t prewarmNext = 0;
    int prewarmLastDraw = -1;
    bool PrewarmResourceReady(const std::pair<uint8_t,uint16_t>& job) const
    {
        switch (job.first)
        {
        case 0: return !PlantPackageFor(job.second) || plants.contains(job.second);
        case 1: return !PlantPackageFor(job.second) || portraits.contains(job.second);
        case 2: return !ProjectilePackageFor(job.second) || projectiles.contains(job.second);
        case 3: return bool(laserBall269);
        default: return false;
        }
    }
    struct AttachedClock { int firstAge=0,lastAge=0; };
    std::map<uint32_t,AttachedClock> attachedClocks; // Presentation only, keyed by full native generation.
    struct GrabAnchor { uint16_t target=0;uint32_t token=0;float x=0,y=0;int order=0;bool hasOrder=false; }; // Parent-local Board-pixel offset from the rendered source root.
    std::map<uint32_t,GrabAnchor> grabAnchors; // Presentation only, full native plant generation.
    struct FramePlant { PlantPose pose;float rootX=0,rootY=0;bool overlay=false,overlayQueued=false,laser=false,ifvHeart942=false;int order=0; };
    std::map<uint32_t,FramePlant> framePlants;
    std::vector<FusionAnimationMask> frameMasks;
    std::vector<FusionMask269View> frameMaskViews;
    Board* frameBoard=nullptr;
    Sexy::Image* frameDestination=nullptr;
    uint64_t frameSerial=0,frameScope=0; // Identity of one draw scope, never a simulation clock.
    bool Held(const Plant* plant) const
    {
        const auto* data=GetNativePlantData(plant);const auto* context=plant?GetNativeContext(plant->mBoard):nullptr;
        if(!data||!context)return false;
        if(FusionSourceFlyGlove41Kind(data->kind,FusionUsesSource41Plant(data->kind)))return false;
        for(const auto& hold:context->gloveHolds)if(hold.plantId==plant->mNetId&&hold.instanceToken==data->instanceToken)return true;
        return false;
    }
    Sexy::Image* nativeFieldSource = nullptr;
    std::unique_ptr<Sexy::MemoryImage> nativeField, fusionField;
    Sexy::SexyMatrix3 fusionFieldMatrix;
    std::string fieldError;
    bool fusionFieldFailed = false;
    struct FieldVisual277
    {
        std::unique_ptr<Sexy::MemoryImage> image;
        Sexy::SexyMatrix3 matrix;
        uint16_t scene=0;float waterX=0,waterY=0;
        std::vector<NativeField41ParticleAnchor> field41;
    };
    std::map<uint8_t,std::unique_ptr<FieldVisual277>> fieldBiomes;
    std::map<uint8_t,std::string> fieldFailures;
    std::map<uint8_t,SourceFieldFrame377> fieldFrames377;
    std::set<uint8_t> fieldFrameFailures377;
    int chooserLevel377=0,chooserDifficulty377=0;
    uint32_t chooserCycle377=0;
    uint32_t chooserClockLast377=0;
    float chooserSeconds377=0;
    std::array<uint32_t,2> chooserProofLast377{};
    std::array<uint8_t,2> chooserProofCount377{};
    std::vector<uint16_t> chooserKinds377;
    size_t chooserNext377=0;
    std::unique_ptr<NativeZombieVisuals> chooserModels377;
};

NativeVisuals::NativeVisuals() = default;
NativeVisuals::~NativeVisuals() = default;

std::unique_ptr<NativeVisuals::Impl::PlantVisual> NativeVisuals::Impl::LoadPlant(
    LawnApp* app, const std::filesystem::path& root, const PlantPackage& package)
{
    Perf377::Scope perf377(Perf377::Counter::PlantColdLoad);
    auto visual = std::make_unique<PlantVisual>();
    const auto plantPath = root/package.name/"animation.json";
    const Json plant = ReadPackage(plantPath);
    if(package.kind==956&&FusionUsesSource41Plant(956)){
        const auto&proof=plant.at("sourceNoTargetBindings956_41");
        if(proof.at("sourcePrefabSha256")!="77b115d33f8429c0309aef2ed0f202c5d3eb6d093d554b12bacac9aada6d0ef1"||
           proof.at("scriptGuid")!="b92f6642a535963ae734b80110bd49f0"||plant.at("nodes").size()!=28||plant.at("sprites").size()!=24||
           !plant.at("ignoredBindings").empty()||proof.at("bindings").size()!=1||proof.at("bindings").at(0).at("clip")!="idle")
            throw std::runtime_error("source956 missing-target binding proof differs");
        const auto&curves=proof.at("bindings").at(0).at("curves");
        if(curves.size()!=2||curves.at(0).at("path")!="stomach"||curves.at(0).at("kind")!="position"||
           curves.at(1).at("path")!="stomach"||curves.at(1).at("kind")!="float"||curves.at(1).at("attribute")!="m_IsActive"||curves.at(1).at("classID")!=1)
            throw std::runtime_error("source956 retained absent curves differ");
        for(const auto&node:plant.at("nodes"))if(node.at("path")=="stomach")throw std::runtime_error("source956 absent target exists");
        for(const auto&clip:plant.at("clips"))for(const auto&curve:clip.at("curves"))if(curve.at("path")=="stomach")throw std::runtime_error("source956 missing-target curve is executable");
    }
    if(FusionUsesSource41Plant(package.kind)&&(package.kind==903||package.kind==921))
    {
        // Own4.1 controllers retain curves for children absent from their
        // source prefabs. Startup does not create those Transform paths.
        const bool ultimate=package.kind==903;
        const Json absent=ultimate?Json::array({"Chomper_inside/inside_2","Chomper_tongue/tongue_2"}):
            Json::array({"path_0x27397F26_qNnIsRJ","path_0x48953804_lInjWuL","path_0xBE302E9C_UUmMPsJ","path_0xD19C69BE_UrMtrkJ"});
        if(plant.at("ignoredBindings")!=absent||plant.at("nodes").size()!=(ultimate?42:40)||
           plant.at("sprites").size()!=(ultimate?29:27)||plant.at("clips").size()!=(ultimate?3:2))
            throw std::runtime_error("source ultimate chomper retained orphan scope differs");
        for(const auto&node:plant.at("nodes"))for(const auto&path:absent)
            if(node.at("path")==path)throw std::runtime_error("source ultimate chomper orphan target exists");
    }
    if(FusionUsesSource41Plant(package.kind)&&(package.kind==357||package.kind==982))
    {
        // These own prefabs inherit two visual curves for one absent child.
        // Keep the source curves: Unity and ApplyClip ignore that missing path.
        const bool prism=package.kind==357;
        const std::string absent=prism?"body/I2":"UltimateLight";
        const std::string prefab=prism?"Resources/Plants/_TowerPlant/ElectricOnion/ElectricOnionprefab.prefab":
            "Resources/Plants/Plantern/ThreeGoldPlantern/GoldThreePlanternprefab.prefab";
        if(plant.at("sourcePrefab")!=prefab||plant.at("ignoredBindings")!=Json::array({absent})||
           !plant.at("deferredComponents").empty()||plant.at("nodes").size()!=(prism?11:21)||plant.at("sprites").size()!=(prism?10:13))
            throw std::runtime_error("source retained orphan visual scope differs");
        for(const auto&node:plant.at("nodes"))if(node.at("path")==absent)
            throw std::runtime_error("source orphan target is no longer absent");
        unsigned retained=0;
        for(const auto&clip:plant.at("clips"))for(const auto&curve:clip.at("curves"))if(curve.at("path")==absent){
            const auto type=curve.at("kind").get<std::string>();
            if(type!="scale"&&!(type=="float"&&((curve.at("classID")==212&&curve.at("attribute")=="m_Color.a")||
               (prism&&curve.at("classID")==1&&curve.at("attribute")=="m_IsActive"))))throw std::runtime_error("foreign orphan source curve");
            ++retained;
        }
        if(retained!=2)throw std::runtime_error("source orphan curve count differs");
    }
    if(FusionUsesSource41Plant(package.kind)&&(package.kind==1382||package.kind==1383))
    {
        // These two own prefabs reuse the LanternPea controller. Its original
        // Head/* curves have no Transform receivers; retain that source result.
        const bool split=package.kind==1382;
        const Json absent=Json::array({"Head/H1","Head/HEL1","Head/Head","Head/Plantern_leaf1_3",
            "Head/Plantern_leaf2_5","Head/Plantern_leaf5_4","Head/Shoot"});
        const std::string prefab=split?
            "Resources/Plants/PeaShooter/LanternPea/LanternSplit/LanternSplitprefab.prefab":
            "Resources/Plants/PeaShooter/LanternPea/LanternGatling/LanternGatlingprefab.prefab";
        if(plant.at("sourcePrefab")!=prefab||plant.at("ignoredBindings")!=absent||
           plant.at("nodes").size()!=(split?19:20)||plant.at("sprites").size()!=(split?15:16))
            throw std::runtime_error("source lantern retained orphan scope differs");
        for(const auto&node:plant.at("nodes"))for(const auto&path:absent)if(node.at("path")==path)
            throw std::runtime_error("source lantern orphan target is no longer absent");
        unsigned retained=0;
        for(const auto&clip:plant.at("clips").items())for(const auto&curve:clip.value().at("curves"))
            for(const auto&path:absent)if(curve.at("path")==path){
                const auto type=curve.at("kind").get<std::string>();
                if((clip.key()!="shoot"&&clip.key()!="shooting")||(type!="position"&&type!="scale"&&type!="euler"))
                    throw std::runtime_error("foreign source lantern orphan curve");
                ++retained;
            }
        if(retained!=42)throw std::runtime_error("source lantern orphan curve count differs");
    }
    if(package.kind==311){
        if(!FusionUsesSource41Plant(311)||std::string(package.name)!="plant-source41-311"||
           plant.at("sourcePrefab")!="Resources/Plants/Travel/UltimateStar/UltimateSmallStar/UltimateHolyStarprefab.prefab"||
           plant.at("nodes").size()!=66||plant.at("sprites").size()!=52||plant.at("clips").size()!=5||
           !plant.at("ignoredBindings").empty()||plant.at("deferredComponents")!=Json::array({96})||!plant.contains("sourceHolyStar311Trails96"))
            throw std::runtime_error("source HolyStar311 retained trail package differs");
    }
    std::vector<int64_t> particleProof;
    for(const auto& component:plant.value("nonRenderingComponents",Json::array()))
        if(component.at("typeId")==198||component.at("typeId")==199)particleProof.push_back(component.at("fileId").get<int64_t>());
    if(package.cosmeticParticlesDeferred)
    {
        if(!FusionUsesSource41Plant(package.kind)||std::string(package.name)!="plant-source41-"+std::to_string(package.kind)||particleProof.empty())
            throw std::runtime_error("invalid source cosmetic-particle policy");
        for(const auto& deferred:plant.at("deferredComponents"))
        {const int type=deferred.is_number_integer()?deferred.get<int>():deferred.at("typeId").get<int>();if(type!=198&&type!=199)throw std::runtime_error("noncosmetic deferred source plant component");}
    }
    if(!particleProof.empty()&&!package.cosmeticParticlesDeferred)
    {
        std::string error;
        if(!app||!EnsureNativeEmbedded269Model(app->mBoard,package.kind,plantPath.string(),&error))
            throw std::runtime_error("source particle binding/resource preflight rejected: "+error);
    }
    LoadAnimation(visual->animation, app, plantPath,particleProof,&plant);
    if(FusionUsesSource41Plant(package.kind)&&SourceHypnoCattail993Kind41(package.kind)){
        const auto&binding=plant.at("sourceRigMesh41");
        const auto expected=package.kind==993?"862894229224f818e149d9827ddaab6c4451a3d60111b51fd8b76fba5847d782":"d3e0852a5430f8f1d3829b72fe3c56f63bb16ee6d70a1ba1fff2eb6b3f2811ab";
        if(binding.at("schema")!="nativeSourceRigMesh41"||binding.at("kind")!=package.kind||binding.at("sourcePrefabSha256")!=expected||binding.at("sourceScale")!=.01||binding.at("tintBlack")!=false||binding.at("pmaVertexColors")!=true||binding.at("straightAlphaInput")!=true||binding.at("rigManifest")!="../../spine41/hypno-cattail993994/manifest.json"||plant.at("nodes").size()!=332||!plant.at("ignoredBindings").empty()||!plant.at("deferredComponents").empty())throw std::runtime_error("source993/994 rig binding differs");
        visual->rig993=std::make_unique<NativeSourceRigMesh41>();std::string error;
        if(!visual->rig993->Load(app,(plantPath.parent_path()/binding.at("rigManifest").get<std::string>()).string(),error))throw std::runtime_error(error);
        for(const auto&node:binding.at("boneNodes"))if(node.at("mode")!=0||!visual->rigBoneNodes993.emplace(node.at("path").get<std::string>(),node.at("bone").get<std::string>()).second)throw std::runtime_error("source993/994 bone binding differs");
        if(visual->rigBoneNodes993.size()!=327)throw std::runtime_error("source993/994 utility hierarchy incomplete");
    }
    for(const auto& animator:plant.value("sourceAnimators",Json::array()))
        if(!animator.value("primary",false)&&animator.value("enabled",false))visual->independentAnimators314.push_back(animator.at("path").get<std::string>());
    for(const auto& sprite:plant.at("sprites"))visual->capturedSpritePaths314.push_back(plant.at("nodes").at(sprite.at("node").get<int>()).at("path").get<std::string>());
    if(((package.kind==1104&&!FusionUsesSource41Plant(1104))||package.kind==1089)&&particleProof.empty())
    {
        const auto& bounded=plant.at("boundedDormantParticles");
        const auto& proofs=bounded.at("proofs");size_t systems=0;
        for(const auto& component:plant.at("nonRenderingComponents"))if(component.at("typeId")==198)
        {
            ++systems;const auto found=std::find_if(proofs.begin(),proofs.end(),[&](const Json& proof){return proof.at("componentFileId")==component.at("fileId");});
            if(found==proofs.end()||found->at("serializedComponent")!=component.at("serializedComponent"))throw std::runtime_error("unproved dormant source particle");
            const auto raw=component.at("serializedComponent").get<std::string>();
            if(package.kind==1104)
            {
                if(bounded.at("maximumLight")!=0||found->at("reason")!="emission-disabled-no-bursts-light0"||
                   raw.find("  EmissionModule:\n    serializedVersion: 4\n    enabled: 0\n")==std::string::npos||
                   raw.find("    m_BurstCount: 0")==std::string::npos||raw.find("  prewarm: 0")==std::string::npos)
                    throw std::runtime_error("source1104 ordinary-light0 particle proof differs");
            }
            else
            {
                const auto ancestor=found->at("inactiveAncestor").get<std::string>();
                if(bounded.at("maximumDamageStage")!=0||found->at("reason")!="damage-ancestor-inactive-stage0"||
                   (ancestor!="pumpkin_damage1"&&ancestor!="pumpkin_damage2")||
                   !std::any_of(plant.at("nodes").begin(),plant.at("nodes").end(),[&](const Json& n){return n.at("path").get<std::string>()==ancestor&&!n.at("active").get<bool>();}))
                    throw std::runtime_error("source1089 stage0 particle proof differs");
            }
        }
        if(systems!=proofs.size()||systems!=(package.kind==1104?1u:2u)||!plant.at("deferredComponents").empty())
            throw std::runtime_error("incomplete dormant particle proof");
    }
    const auto* profile = FindFusionShooterTimingProfile(package.kind);
    visual->baseState = visual->animation.GetDefaultStateName();
    visual->actionState = profile ? profile->visualState :
        (visual->animation.GetStateSpeed("shoot") > 0 ? "shoot" : visual->baseState);
    if (!visual->animation.IsStatic() && (visual->animation.GetStateSpeed(visual->baseState.c_str()) <= 0 ||
        visual->animation.GetStateSpeed(visual->actionState.c_str()) <= 0))
        throw std::runtime_error("native Fusion plant is missing its bound source visual state");
    // Every bound source state must survive loading; null-motion controller
    // states are intentional and are never substituted for actual clips.
    const bool strict267=IsFusionShooter267Kind(package.kind)||IsFusionAction267Kind(package.kind)||
        package.kind==1022||package.kind==1024||package.kind==1025||package.kind==1058||package.kind==1073||package.kind==1112||
        package.kind==1114||package.kind==1125||package.kind==1133||package.kind==1078;
    const bool strict268=FindFusionEquipmentProfile(package.kind)||IsNativeWater268ImplementedKind(package.kind)||
        FindFusionCannon268Profile(package.kind)||IsNativeChomper268Kind(package.kind)||IsFusionExtras268Kind(package.kind);
    const bool strict269=FindFusionStar269Profile(package.kind)||FindFusionDoom269Timing(package.kind)||package.kind==1056||package.kind==242||package.kind==1174||package.kind==1175;
    if(strict267||strict268||strict269||package.kind==1026||package.kind==924||package.kind==934)for (const auto& state : plant.at("controller").at("states"))
        if (!state.at("clip").is_null() && visual->animation.GetStateSpeed(state.at("name").get<std::string>().c_str()) <= 0)
            throw std::runtime_error("native Fusion plant is missing a declared source clip state");
    std::vector<const char*> required267;
    switch(package.kind)
    {
    case 927:required267=FusionUsesSource41Plant(927)?std::vector<const char*>{"Kaiji","idle","shoot","shoot_loop","Bigshoot","fire"}:std::vector<const char*>{"Kaiji","idle2","shoot","shoot_loop","fire"};break;
    case 904:required267={"idle","startshoot","shooting","endshoot"};break;
    case 1007:required267={"idle","rise","armed","mashed","shoot"};break;
    case 1077:required267={"idle","grow1","grow2","idle1","idle2"};break;
    case 1078:required267={"idle","grow","idle2"};break;
    case 1181:case 1176:case 1086:required267={"idle","blow","blowloop"};break;
    case 1128:case 1131:required267={"idle","block","block2"};break;
    case 1144:required267={"idle","block","super"};break;
    case 30:case 1115:case 1127:case 1143:case 1185:case 1186:required267={"idle","block"};break;
    case 906:required267={"idle","attack"};break;
    case 1103:required267={"idle","shoot1","rise","lower","shoot2","idle2"};break;
    default:break;
    }
    for(const char* state:required267)if(visual->animation.GetStateSpeed(state)<=0)
        throw std::runtime_error("native Fusion267 plant is missing a required source state");
    if(package.kind==927&&!FusionUsesSource41Plant(927)&&(visual->animation.GetStateSpeed("idle2",0)<=0||
        visual->animation.GetStateSpeed("shoot",1)<=0||visual->animation.GetStateSpeed("fire",2)<=0))
        throw std::runtime_error("native Fusion927 is missing its independent source layers");
    if (const auto* chomper=FusionUsesSource41Plant(package.kind)?FindSourceChomper41Profile(package.kind):FindFusionChomperProfile(package.kind))
        for (const char* state : {"idle", "bite", chomper->digestVisualState,chomper->swallowVisualState,chomper->shootingVisualState})
            if (state && visual->animation.GetStateSpeed(state) <= 0)
                throw std::runtime_error("native Fusion Chomper is missing a required source state");
    const auto* batch = FindFusionBatchActionProfile(package.kind);
    const bool three267=package.kind==919||package.kind==1047;
    if (batch || three267)
    {
        std::vector<const char*> required{"idle"};
        if (batch && (batch->family == FusionBatchActionFamily::Doom || batch->family == FusionBatchActionFamily::Jalapeno)) required.push_back("explode");
        else if (batch && batch->family == FusionBatchActionFamily::Squash) required.insert(required.end(),{"lookleft","lookright","jump","jumppop"});
        else if (batch && batch->family == FusionBatchActionFamily::Caltrop) required.push_back("attack");
        else if (batch && batch->family == FusionBatchActionFamily::Scaredy) required.insert(required.end(),{"scaredidle","shoot"});
        else if (batch && batch->family == FusionBatchActionFamily::AdaptiveFume) required.insert(required.end(),{"shoot","shoot1"});
        else if (three267 || batch->family == FusionBatchActionFamily::Threepeater) required.push_back("shoot");
        for (const char* name : required)
            if (visual->animation.GetStateSpeed(name) <= 0) throw std::runtime_error("native Fusion batch plant is missing a required source state");
        if (three267 || batch->family == FusionBatchActionFamily::Threepeater)
        {
            const auto& layers = plant.at("controller").at("layers");
            const auto& states = plant.at("controller").at("states");
            if (layers.size() != 4) throw std::runtime_error("native Fusion Threepeater needs three actual head layers");
            for (int layer = 1; layer < 4; ++layer)
            {
                const auto defaultId = layers[layer].at("defaultState").get<int64_t>();
                std::string idleName; int idleCount = 0, shootCount = 0;
                for (const auto& state : states)
                {
                    const auto id = state.at("id").get<int64_t>();
                    if (id == defaultId)
                    {
                        idleName = state.at("name").get<std::string>(); ++idleCount;
                        if (state.at("clip").is_null() || !plant.at("clips").at(state.at("clip").get<std::string>()).at("loop").get<bool>())
                            throw std::runtime_error("native Fusion Threepeater head default must be a bound looping source state");
                    }
                    if (state.at("name").get<std::string>() != "shoot") continue;
                    for (const auto& member : layers[layer].at("states")) if (member.get<int64_t>() == id) ++shootCount;
                }
                if (idleCount != 1 || shootCount != 1 || visual->animation.GetStateSpeed(idleName.c_str(),layer) <= 0 ||
                    visual->animation.GetStateSpeed("shoot",layer) <= 0)
                    throw std::runtime_error("native Fusion Threepeater has an ambiguous/missing head state");
                visual->idleLayers.push_back({idleName,0.0f,layer});
                if (layer > 1) visual->shotLayers.push_back({"shoot",0.0f,layer});
            }
        }
    }
    for(const auto& sprite:plant.at("sprites"))
    {
        const auto path=plant.at("nodes").at(sprite.at("node").get<int>()).at("path").get<std::string>();
        if(path.starts_with("Grab/grabs/"))visual->grabSpritePaths.push_back(path);
    }
    if(FindFusionStar269Profile(package.kind))
        for(size_t layer=1;layer<plant.at("controller").at("layers").size();++layer)
        {
            const auto& sourceLayer=plant.at("controller").at("layers")[layer];
            const auto defaultId=sourceLayer.at("defaultState").get<int64_t>();
            for(const auto& state:plant.at("controller").at("states"))
                if(state.at("id").get<int64_t>()==defaultId&&!state.at("clip").is_null())
                    visual->sourceDefaultLayers.push_back({state.at("name").get<std::string>(),0,int(layer)});
        }
    if(package.kind==924)
        for(const char* required:{"head/Magnetshroom_idle_electric1","head/Magnetshroom_idle_electric1/Magnetshroom_shock1","body/body ec1"})
            if(!std::any_of(plant.at("nodes").begin(),plant.at("nodes").end(),[&](const Json& n){return n.at("path").get<std::string>()==required;}))
                throw std::runtime_error("native Hypno924 is missing actual source charge node");
    if(package.kind==934&&!std::any_of(plant.at("nodes").begin(),plant.at("nodes").end(),[](const Json& n){return n.at("path").get<std::string>()=="back";}))
        throw std::runtime_error("native Solar934 is missing actual source back group");
    const auto& shadow = plant.at("anchors").at("shadow");
    if (!shadow.at("relativeToRuntimeRoot").get<bool>()) throw std::runtime_error("invalid native Fusion visual ground anchor");
    visual->shadowX = shadow.at("x").get<float>(); visual->shadowY = shadow.at("y").get<float>();
    visual->sourceAxisPath41=shadow.contains("path")&&shadow.at("path").is_string()?shadow.at("path").get<std::string>():std::string();
    if (!std::isfinite(visual->shadowX) || !std::isfinite(visual->shadowY)) throw std::runtime_error("nonfinite native Fusion ground anchor");
    // The real Plant supplies the normal native shadow, once.
    visual->options.hiddenNodePaths.push_back(shadow.at("path").get<std::string>());
    if(package.kind!=950&&FusionLily267PlantKind(package.kind)&&FusionUsesSource41Plant(package.kind))
        for(const auto& variant:{std::pair<uint16_t,const char*>{1,"Sun"},{3,"Wallnut"},{7,"Fume"},{11,"DoomShroom"},{13,"Squash"},{14,"Three"},{16,"Jalapeno"},{18,"TorchWood"}})
        {
            const auto path="Resources/Plants/LilyPad/Lily_"+std::string(variant.second)+".asset";
            const auto guid=plant.at("extraSpriteGuids").at(path).get<std::string>();
            if(!plant.at("spriteVariants").contains(guid))throw std::runtime_error("source Lily sprite missing");
            visual->bodySpriteVariants.emplace(variant.first,guid);
        }
    if(package.kind==12&&!FusionUsesSource41Plant(12))
        for(const auto& variant:{std::pair<uint16_t,const char*>{1,"Sun"},{13,"Squash"},{14,"Three"},{16,"Jalapeno"},{18,"TorchWood"}})
        {
            const auto path="Resources/plants/lilypad/Lily_"+std::string(variant.second)+".asset";
            const auto guid=plant.at("extraSpriteGuids").at(path).get<std::string>();
            if(!plant.at("spriteVariants").contains(guid))throw std::runtime_error("native Fusion Lily is missing a source body sprite");
            visual->bodySpriteVariants.emplace(variant.first,guid);
        }
    const auto* equipmentProfile=FindFusionEquipmentProfile(package.kind);
    const auto* defenderProfile=FindFusionDefenderProfile(package.kind);
    if ((defenderProfile && defenderProfile->family == FusionDefenderFamily::Pumpkin) ||
        (equipmentProfile && equipmentProfile->family == FusionEquipmentFamily::Pumpkin))
    {
        visual->pumpkin = true;
        visual->pumpkinBackOptions = visual->options;
        const int rootNode = plant.at("root").get<int>();
        bool backExists = false;
        for (const auto& sprite : plant.at("sprites"))
            if (sprite.at("node").get<int>() == rootNode) throw std::runtime_error("native Fusion pumpkin split requires child source renderers");
        for (const auto& node : plant.at("nodes"))
            if (node.at("parent").get<int>() == rootNode)
            {
                const auto path = node.at("path").get<std::string>();
                if (path == "pumpkin_back") backExists = true;
                else visual->pumpkinBackOptions.hiddenNodePaths.push_back(path);
            }
        if (!backExists) throw std::runtime_error("native Fusion pumpkin is missing its actual source back group");
        visual->options.hiddenNodePaths.push_back("pumpkin_back");
    }
    if (package.kind == kNutShooter || package.kind == kSunNut ||
        package.kind == kCherryNut || package.kind == kPotatoNut)
    {
        const char* groups[] = {"Wallnut_body", "Wallnut_cracked1", "Wallnut_cracked2"};
        if (package.kind == kPotatoNut)
        {
            groups[0] = "PotatoMine_body";
            groups[1] = "PotatoMine_body2";
            groups[2] = "PotatoMine_body3";
        }
        for (int stage = 0; stage < 3; ++stage)
        {
            visual->damageOptions[stage] = visual->options;
            for (int group = 0; group < 3; ++group)
                visual->damageOptions[stage].nodeActivityOverrides.push_back({groups[group], group == stage});
        }
    }
    if (package.kind == 1012)
    {
        for (int stage = 0; stage < 3; ++stage)
        {
            visual->damageOptions[stage] = visual->options;
            if (!stage) continue; // Source healthy sprites are the unchanged sampled pose.
            for (const auto& part : {std::pair<const char*,const char*>{"Wallnut_body","back"},
                std::pair<const char*,const char*>{"head","head"}})
            {
                const std::string path = "Resources/plants/_mixer/nutchomper/cracked" +
                    std::to_string(stage) + "_" + part.second + ".asset";
                const std::string guid = plant.at("extraSpriteGuids").at(path).get<std::string>();
                if (!plant.at("spriteVariants").contains(guid))
                    throw std::runtime_error("native Fusion Chomper is missing a damage sprite");
                visual->damageOptions[stage].spriteReplacements.push_back(
                    {part.first,guid,1.0f,1.0f,1.0f,false});
            }
        }
    }
    if (FindFusionStrongChomperProfile(package.kind)&&!(package.kind==951&&FusionUsesSource41Plant(951)))
        for(int stage=0;stage<3;++stage)
        {
            visual->damageOptions[stage]=visual->options;
            for(int sourceStage=0;sourceStage<3;++sourceStage)
                for(const char* part:{"Chomper_face_upper","Chomper_body"})
                {
                    const std::string path=std::string(part)+(sourceStage?std::to_string(sourceStage):"");
                    const bool exists=std::any_of(plant.at("nodes").begin(),plant.at("nodes").end(),[&](const Json& n){return n.at("path").get<std::string>()==path;});
                    if(!exists)throw std::runtime_error("native Fusion Strong Chomper is missing its source damage group");
                    visual->damageOptions[stage].nodeActivityOverrides.push_back({path,sourceStage==stage});
                }
        }
    if(package.kind==1129)
        for(uint8_t stage=0;stage<3;++stage)for(uint8_t form=0;form<3;++form)
        {
            const char* path=FusionMachine268FormNode(stage,form);
            if(!path||!std::any_of(plant.at("nodes").begin(),plant.at("nodes").end(),[&](const Json& n){return n.at("path").get<std::string>()==path;}))
                throw std::runtime_error("native Fusion Machine Nut is missing a source form node");
        }
    if (package.kind == 29)
        for (int stage = 0; stage < 3; ++stage)
        {
            visual->damageOptions[stage] = visual->options;
            for (int node = 0; node < 3; ++node)
            {
                const std::string group = "Garlic_body"+std::to_string(node+1);
                bool exists = false;
                for (const auto& sourceNode : plant.at("nodes")) if (sourceNode.at("path").get<std::string>() == group) exists = true;
                if (!exists) throw std::runtime_error("native Fusion Garlic is missing its source damage group");
                visual->damageOptions[stage].nodeActivityOverrides.push_back({group,node == stage});
            }
        }
    if (const auto* defender = FindFusionDefenderProfile(package.kind); defender && defender->damageNodes[0])
        for (int stage = 0; stage < 3; ++stage)
        {
            visual->damageOptions[stage] = visual->options;
            for (int node = 0; node < 3; ++node)
            {
                bool exists = false;
                for (const auto& sourceNode : plant.at("nodes")) if (sourceNode.at("path").get<std::string>() == defender->damageNodes[node]) exists = true;
                if (!exists) throw std::runtime_error("native Fusion defender is missing its source damage group");
                visual->damageOptions[stage].nodeActivityOverrides.push_back({defender->damageNodes[node],node == stage});
            }
        }

    return visual;
}
std::unique_ptr<NativeVisuals::Impl::ProjectileVisual> NativeVisuals::Impl::LoadProjectile(
    LawnApp* app, const std::filesystem::path& root, const ProjectilePackage& package)
{
    Perf377::Scope perf377(Perf377::Counter::ProjectileColdLoad);
    auto visual = std::make_unique<ProjectileVisual>();
    const auto path = root/package.name/"animation.json";
    const Json source = ReadPackage(path);
    std::vector<int64_t> particleProof;
    if(const auto modelKey=EmbeddedProjectileModelKey(package.kind))
    {std::string error;if(!EnsureNativeEmbedded269ProjectileModel(app->mBoard,modelKey,path.string(),&error))throw std::runtime_error(error);
     for(const auto& c:source.at("nonRenderingComponents"))if(c.at("typeId")==198||c.at("typeId")==199)particleProof.push_back(c.at("fileId").get<int64_t>());}
    if(package.cosmeticParticlesDeferred&&(package.kind==16||package.kind==17||package.kind==21||package.kind==24||package.kind==100))
    {
        const bool snow=package.kind==21;
        if(source.at("sourcePrefab")!=(package.kind==16?"Resources/bullet/prefabs/Bullet_snowPuffPea.prefab":package.kind==17?"Resources/bullet/prefabs/Bullet_iceSpark.prefab":snow?"Resources/bullet/prefabs/Bullet_snowPuff.prefab":package.kind==100?"Resources/bullet/prefabs/Bullet_ultimateCactus.prefab":"Resources/bullet/prefabs/Bullet_iceDoom.prefab")||
           !source.at("ignoredBindings").empty()||!source.at("omittedInactiveNodes").empty())
            throw std::runtime_error("invalid source16/17/21/24/100 cosmetic particle policy");
        // Preserve the existing genuine EmbeddedProjectileModelKey3021/3024
        // bridge; never double-register its own particle component proofs.
        if(particleProof.empty())for(const auto&c:source.at("nonRenderingComponents"))if(c.at("typeId")==198||c.at("typeId")==199)particleProof.push_back(c.at("fileId").get<int64_t>());
        const std::set<int64_t> expected=package.kind==16?std::set<int64_t>{198709867586078768LL,199044625135789424LL}:snow?std::set<int64_t>{198243736805655561LL,199061268324235159LL}:std::set<int64_t>{198061268324235159LL,199587765826080250LL};
        if(particleProof.size()!=2||std::set<int64_t>(particleProof.begin(),particleProof.end())!=expected)
            throw std::runtime_error("source16/17/21/24/100 cosmetic component identities differ");
        for(const auto&c:source.at("deferredComponents"))if(c!=198&&c!=199)throw std::runtime_error("noncosmetic source21/24/100 deferred component");
    }
    else if(package.cosmeticParticlesDeferred)
    {
        // Source243's retained child PS is cosmetic. Its gameplay/root collider
        // is owned by SourceStar; PS24 remains the actual native impact effect.
        if(package.kind!=243||!FusionUsesSource41Plant(1457)||std::string(package.name)!="projectile-source41-243"||
           source.at("sourcePrefab")!="Resources/bullet/prefabs/Bullet_star_ice.prefab"||
           !source.at("ignoredBindings").empty()||!source.at("omittedInactiveNodes").empty()||!particleProof.empty())
            throw std::runtime_error("invalid source243 cosmetic-particle policy");
        for(const auto& c:source.at("nonRenderingComponents"))if(c.at("typeId")==198||c.at("typeId")==199)
            particleProof.push_back(c.at("fileId").get<int64_t>());
        if(std::set<int64_t>(particleProof.begin(),particleProof.end())!=std::set<int64_t>{198709867586078768LL,199044625135789424LL}||particleProof.size()!=2)
            throw std::runtime_error("source243 cosmetic component identities differ");
        for(const auto& c:source.at("deferredComponents"))if(c!=198&&c!=199)throw std::runtime_error("noncosmetic source243 deferred component");
    }
    LoadAnimation(visual->animation, app, path,particleProof,&source);
    for(const auto&component:source.at("nonRenderingComponents")){const int type=component.at("typeId").get<int>();if(type==58||type==60||type==66||type==68||type==70)visual->nonBoxCollider41=true;}
    if(package.kind==114)
    {
        const auto&n=source.at("nodes").at(source.at("root").get<int>());const auto&boxes=source.at("colliders");
        if(source.at("sourcePrefab")!="Resources/bullet/prefabs/Bullet_portalPea.prefab"||!visual->animation.IsStatic()||
           source.at("nodes").size()!=3||source.at("sprites").size()!=2||!source.at("ignoredBindings").empty()||!source.at("deferredComponents").empty()||
           n.at("scale").at("x")!=.5||n.at("scale").at("y")!=.5||n.at("scale").at("z")!=.5||boxes.size()!=1||
           boxes[0].at("fileId")!=61703437598541787LL||!boxes[0].at("enabled").get<bool>()||!boxes[0].at("trigger").get<bool>()||
           std::abs(boxes[0].at("size").at("x").get<double>()-.7744342)>1e-8||std::abs(boxes[0].at("size").at("y").get<double>()-.79806614)>1e-8||
           std::abs(boxes[0].at("offset").at("x").get<double>()-.0030723214)>1e-9||std::abs(boxes[0].at("offset").at("y").get<double>()+.010540485)>1e-9)
            throw std::runtime_error("source114 exact static body/collider differs");
    }
    if(package.kind==127)
    {
        const auto& n=source.at("nodes").at(source.at("root").get<int>());
        const auto& boxes=source.at("colliders");
        if(source.at("sourcePrefab")!="Resources/bullet/prefabs/Bullet_spruce.prefab"||
           !visual->animation.IsStatic()||boxes.size()!=1||
           n.at("scale").at("x")!=1||n.at("scale").at("y")!=1||n.at("scale").at("z")!=1||
           n.at("rotation").at("x")!=0||n.at("rotation").at("y")!=0||n.at("rotation").at("z")!=0||n.at("rotation").at("w")!=1||
           boxes[0].at("fileId")!=61703437598541787LL||boxes[0].at("type")!="box"||boxes[0].at("node")!=source.at("root")||
           !boxes[0].at("enabled").get<bool>()||!boxes[0].at("trigger").get<bool>()||
           std::abs(boxes[0].at("size").at("x").get<double>()-.96707606)>1e-8||
           std::abs(boxes[0].at("size").at("y").get<double>()-.10142982)>1e-8||
           std::abs(boxes[0].at("offset").at("x").get<double>()-.0059798956)>1e-9||
           std::abs(boxes[0].at("offset").at("y").get<double>()-.011886999)>1e-9)
            throw std::runtime_error("source127 exact static root/collider differs");
    }
    if (package.kind == 90)
        visual->options.spriteReplacements.push_back({"",source.at("extraSpriteGuids").at("Resources/bullet/bulletspirtes/IronPeaBullet.asset").get<std::string>(),1.0f,1.0f,1.0f,false});
    visual->state = package.state;
    const bool source41Package=std::string(package.name).starts_with("projectile-source41-");
    if(source41Package&&!visual->animation.IsStatic())
    {
        const char* initial=visual->animation.GetDefaultStateName();
        if(!initial||!*initial)throw std::runtime_error("source41 projectile has no authored default state");
        visual->state=initial;
    }
    if(SourceUltimateMelon914Payload41(package.kind)||package.kind==135||package.kind==141||package.kind==222)visual->options.nodeWorldPositions.push_back({"",0,0}); // Real SetBullet overwrites prefab root position.
    if(package.kind==111||package.kind==222){if(!source41Package)visual->state=package.kind==222?"springMelon_idle_obsidian":"springMelon_idle";visual->options.nodeWorldPositions.push_back({"",0,0});} // SetBullet overwrites the prefab root world position.
    if(!visual->animation.IsStatic()&&visual->animation.GetStateSpeed(visual->state)<=0)
        throw std::runtime_error("native Fusion projectile is missing its required source state");
    if(package.kind==11)
    {
        visual->heatedSprite=source.at("extraSpriteGuids").at("Resources/bullet/bulletspirtes/fireironpea.asset").get<std::string>();
        if(!source.at("spriteVariants").contains(visual->heatedSprite))throw std::runtime_error("native Fusion heated11 is missing source Sprite39");
    }
    std::vector<const char*> requiredNodes;
    if(IsFusionCannon268Way14(package.kind)) requiredNodes={"Sprite","Shadow"};
    else if(package.kind==80)requiredNodes={"Sprite"};
    else if(package.kind==94)requiredNodes={"image"};
    else if(FusionStar269ProjectileClass(package.kind))requiredNodes={"ProjectileStar"};
    else if(package.kind==28||package.kind==32||package.kind==36)requiredNodes={"Image"};
    for(const char* required:requiredNodes)
        if(!std::any_of(source.at("nodes").begin(),source.at("nodes").end(),[&](const Json& n){return n.at("path").get<std::string>()==required;}))
            throw std::runtime_error("native Fusion projectile is missing a required source child");
    visual->radiansPerSecond = package.radiansPerSecond;
    if (package.radiansPerSecond != 0.0f && visual->animation.GetStateSpeed(visual->state) <= 0.0f)
        throw std::runtime_error("native Fusion rolling projectile is missing its rotation state");
    if (source.at("anchors").contains("shadow"))
        visual->options.hiddenNodePaths.push_back(source.at("anchors").at("shadow").at("path").get<std::string>());
    if(package.kind==91)
    {
        const auto& root=source.at("nodes").at(source.at("root").get<int>());
        const auto& colliders=source.at("colliders");
        if(source.at("sourcePrefab")!="Resources/bullet/prefabs/CactusBullet_lour.prefab"||!visual->animation.IsStatic()||
           root.at("scale").at("x")!=.5||root.at("scale").at("y")!=.5||colliders.size()!=1)
            throw std::runtime_error("source91 expanded prefab/scale differs");
        const auto& box=colliders.at(0);
        if(box.at("type")!="box"||box.at("node")!=source.at("root")||!box.at("enabled").get<bool>()||!box.at("trigger").get<bool>()||
           std::abs(box.at("offset").at("x").get<double>()+.32343602)>1e-8||
           std::abs(box.at("offset").at("y").get<double>()+.0125605315)>1e-9||
           std::abs(box.at("size").at("x").get<double>()-.80531013)>1e-8||
           std::abs(box.at("size").at("y").get<double>()-.30916628)>1e-8)
            throw std::runtime_error("source91 expanded collider differs");
    }
    if(package.kind==9)
    {
        const auto& root=source.at("nodes").at(source.at("root").get<int>());const auto& boxes=source.at("colliders");
        if(source.at("sourcePrefab")!="Resources/bullet/prefabs/Bullet_puff.prefab"||!visual->animation.IsStatic()||boxes.size()!=1||
           root.at("position").at("x")!=0||root.at("position").at("y")!=0||root.at("position").at("z")!=0||
           root.at("rotation").at("x")!=0||root.at("rotation").at("y")!=0||root.at("rotation").at("z")!=0||root.at("rotation").at("w")!=1||
           root.at("scale").at("x")!=1||root.at("scale").at("y")!=1||root.at("scale").at("z")!=1||
           std::abs(boxes[0].at("size").at("x").get<double>()-.32)>1e-8||std::abs(boxes[0].at("size").at("y").get<double>()-.43096197)>1e-8||
           boxes[0].at("offset").at("x")!=0||std::abs(boxes[0].at("offset").at("y").get<double>()+.08048099)>1e-8)
            throw std::runtime_error("source9 exact root BoxCollider2D/TRS differs");
    }
    if(package.kind==177)
    {
        const auto& n=source.at("nodes").at(source.at("root").get<int>());const auto& boxes=source.at("colliders");
        if(source.at("sourcePrefab")!="Resources/bullet/prefabs/Bullet_pea_garlic.prefab"||!visual->animation.IsStatic()||boxes.size()!=1||
           n.at("scale").at("x")!=1||n.at("scale").at("y")!=1||n.at("rotation").at("x")!=0||n.at("rotation").at("y")!=0||n.at("rotation").at("z")!=0||n.at("rotation").at("w")!=1||
           boxes[0].at("size").at("x")!=.4||boxes[0].at("size").at("y")!=.4||boxes[0].at("offset").at("x")!=0||boxes[0].at("offset").at("y")!=0)
            throw std::runtime_error("source177 exact static root collider/TRS differs");
    }
    if(const auto*circle=SourceBulletRootCircle41(package.kind)){
        const auto&n=source.at("nodes").at(source.at("root").get<int>());bool component=false,hash=false;
        for(const auto&file:source.at("sources"))if(file.at("path")==circle->prefab&&file.at("sha256")==circle->prefabSha)hash=true;
        for(const auto&c:source.at("nonRenderingComponents"))if(c.at("typeId")==58&&c.at("fileId")==circle->fileId){
            const auto raw=c.at("serializedComponent").get<std::string>();component=raw.find("m_Enabled: 1\n")!=std::string::npos&&raw.find("m_Offset: {x: 0, y: 0}\n")!=std::string::npos&&raw.find(circle->radiusLine)!=std::string::npos;
        }
        if(!hash||!component||source.at("sourcePrefab")!=circle->prefab||!visual->animation.IsStatic()||n.at("scale").at("x")!=1||n.at("scale").at("y")!=1||n.at("scale").at("z")!=1)
            throw std::runtime_error("source exact raw CircleCollider2D/root proof differs");
    }
    if(const auto* shape=FindGeneratedLobber41Shape(package.kind);shape&&!SourceBulletRootCircle41(package.kind))
    {
        const auto& root=source.at("nodes").at(source.at("root").get<int>());const auto& boxes=source.at("colliders");
        if(source.at("sourcePrefab")!=shape->prefab||(package.kind!=111&&package.kind!=222&&!visual->animation.IsStatic())||boxes.size()!=1||
           std::abs(root.at("position").at("x").get<double>()-shape->rootX)>1e-6||std::abs(root.at("position").at("y").get<double>()-shape->rootY)>1e-6||root.at("position").at("z")!=0||
           root.at("rotation").at("x")!=0||root.at("rotation").at("y")!=0||root.at("rotation").at("z")!=0||root.at("rotation").at("w")!=1||
           std::abs(root.at("scale").at("x").get<double>()-shape->scale)>1e-7||std::abs(root.at("scale").at("y").get<double>()-shape->scale)>1e-7||
           std::abs(boxes[0].at("offset").at("x").get<double>()-shape->offsetX)>1e-7||std::abs(boxes[0].at("offset").at("y").get<double>()-shape->offsetY)>1e-7||
           std::abs(boxes[0].at("size").at("x").get<double>()-shape->width)>1e-7||std::abs(boxes[0].at("size").at("y").get<double>()-shape->height)>1e-7||
           source.at("nodes").at(1).at("path")!=shape->rotatingNode)throw std::runtime_error("source4.1 Lobber exact root/box/rotating child differs");
    }
    if(const auto* kernel=FindGeneratedKernel41(package.kind))
    {
        const auto& root=source.at("nodes").at(source.at("root").get<int>());
        const auto& boxes=source.at("colliders");
        if(source.at("sourcePrefab")!=kernel->prefab||!visual->animation.IsStatic()||boxes.size()!=1||
           std::abs(root.at("position").at("x").get<double>()-kernel->rootX)>1e-7||std::abs(root.at("position").at("y").get<double>()-kernel->rootY)>1e-7||root.at("position").at("z")!=0||
           root.at("rotation").at("x")!=0||root.at("rotation").at("y")!=0||root.at("rotation").at("z")!=0||root.at("rotation").at("w")!=1||
           std::abs(root.at("scale").at("x").get<double>()-kernel->scale)>1e-7||std::abs(root.at("scale").at("y").get<double>()-kernel->scale)>1e-7||
           std::abs(boxes[0].at("offset").at("x").get<double>()-kernel->offsetX)>1e-8||std::abs(boxes[0].at("offset").at("y").get<double>()-kernel->offsetY)>1e-8)
            throw std::runtime_error("source4.1 Kernel static root/TRS differs");
        if(std::abs(boxes[0].at("size").at("x").get<double>()-kernel->width)>1e-7||std::abs(boxes[0].at("size").at("y").get<double>()-kernel->height)>1e-7||
           source.at("nodes").at(1).at("path")!="Sprite")throw std::runtime_error("source4.1 Kernel collider/rotating child differs");
    }
    if(!SourceBulletRootCircle41(package.kind)&&(package.kind==90||package.kind==95||package.kind==8||package.kind==9||package.kind==105||package.kind==108||package.kind==109||package.kind==177||FindGeneratedKernel41(package.kind)||FindGeneratedLobber41(package.kind)))
    {
        const auto& boxes=source.at("colliders");
        if(boxes.size()!=1||boxes[0].at("type")!="box"||boxes[0].at("node")!=source.at("root")||
            !boxes[0].at("enabled").get<bool>()||boxes[0].at("trigger").get<bool>()!=(package.kind!=141))
            throw std::runtime_error("source4.1 projectile requires its exact active root BoxCollider2D");
        visual->sourceBox41=boxes[0].at("fileId").get<int64_t>();
        FusionAnimationBoxCollider303 box;
        if(!visual->animation.TryGetBoxCollider303(visual->sourceBox41,box,visual->state,0,nullptr,-1,1,&visual->options)||
            !box.enabled||!box.trigger||!box.nodeActive)
            throw std::runtime_error("source4.1 projectile BoxCollider2D cannot be sampled");
    }
    if (package.kind == 13)
    {
        const auto rootNode = source.at("root").get<int>();
        int renderers = 0;
        for (const auto& sprite : source.at("sprites")) if (sprite.at("node").get<int>() == rootNode) ++renderers;
        if (renderers != 1) throw std::runtime_error("native Fusion colorful puff needs its exact root SpriteRenderer");
        visual->variantNodePath = source.at("nodes").at(rootNode).at("path").get<std::string>();
        for (int variant = 1; variant <= 7; ++variant)
        {
            const std::string sourcePath = "Resources/bullet/bulletspirtes/ColorfulPuff"+std::to_string(variant)+".asset";
            const auto guid = source.at("extraSpriteGuids").at(sourcePath).get<std::string>();
            if (!source.at("spriteVariants").contains(guid)) throw std::runtime_error("native Fusion colorful puff is missing its audited palette sprite");
            visual->variantSprites.push_back(guid);
        }
    }
    return visual;
}
std::unique_ptr<Sexy::MemoryImage> NativeVisuals::Impl::BakePortrait(
    LawnApp* app, const std::filesystem::path& root, const PlantPackage& package)
{
    Perf377::Scope perf377(Perf377::Counter::PortraitBake);
    app->CleanSharedImages();
    const auto path = root/package.portrait/"animation.json";
    const Json portrait = ReadPackage(path);
    const auto& bounds = portrait.at("visualBounds");
    const float minX = bounds.at("minX").get<float>(), maxX = bounds.at("maxX").get<float>();
    const float minY = bounds.at("minY").get<float>(), maxY = bounds.at("maxY").get<float>();
    if (!std::isfinite(minX) || !std::isfinite(maxX) || !std::isfinite(minY) || !std::isfinite(maxY) || minX >= maxX || minY >= maxY)
        throw std::runtime_error("invalid native Fusion portrait bounds");
    auto image = std::make_unique<Sexy::MemoryImage>(app);
    image->Create(kPortraitSize,kPortraitSize);
    image->Clear();
    {
        FusionAnimation animation;
        LoadAnimation(animation,app,path,{},&portrait);
        Sexy::Graphics preview(image.get());
        preview.SetLinearBlend(true);
        const float fit = (std::min)((kPortraitSize-4)/(maxX-minX),(kPortraitSize-4)/(maxY-minY));
        FusionAnimationDrawOptions options;
        const auto& sprites=portrait.at("sprites");
        if(animation.IsStatic()&&sprites.size()==1&&sprites[0].value("enabled",true)&&sprites[0].at("color").at("a")==0)
            options.spriteAlphaOverride41=1;
        animation.DrawPose(&preview,kPortraitSize*.5f-fit*(minX+maxX)*.5f,
            kPortraitSize*.5f+fit*(minY+maxY)*.5f,fit/100.0f,animation.GetDefaultStateName(),0,nullptr,-1,1,&options);
    }
    // The independent raster owns its pixels. Drop temporary source atlases
    // before another portrait is decoded; live runtime references stay protected.
    app->CleanSharedImages();
    return image;
}

bool NativeVisuals::Load(LawnApp* app, std::string& error)
{
    Perf377::Scope perf377(Perf377::Counter::VisualLoad);
    std::string stage;
    try
    {
        if (!app) throw std::runtime_error("native Fusion visual loading needs an initialized application");
        auto result = std::make_unique<Impl>();
        result->app = app;
        result->resourceThread = GetCurrentThreadId();
        result->root = PackageRoot();
        // Validate both complete registries before loading portraits. Otherwise
        // a duplicate reports the previous successful portrait's stale stage.
        std::set<uint16_t> kinds;
        for (const auto& package : plantPackages)
        {
            stage = "plant binding kind="+std::to_string(package.kind)+" package="+package.name+": ";
            if (!kinds.insert(package.kind).second) throw std::runtime_error("duplicate native Fusion plant visual binding");
        }
        kinds.clear();
        for (const auto& package : projectilePackages)
        {
            stage = "projectile binding kind="+std::to_string(package.kind)+" package="+package.name+": ";
            if (!kinds.insert(package.kind).second) throw std::runtime_error("duplicate native Fusion projectile visual binding");
        }
        for (const auto& package : plantPackages)
        {
            if (IsNativeBasePlantKind(package.kind) && GetNativeSeedForPlant(package.kind) != SEED_NONE)
            {
                stage = "portrait kind="+std::to_string(package.kind)+": ";
                result->portraits.emplace(package.kind,Impl::BakePortrait(app,result->root,package));
            }
        }
        mImpl = std::move(result);
        TraceVisualResidency(app,mImpl->plants.size(),mImpl->projectiles.size(),mImpl->portraits.size());
        if(Perf377::Enabled())LawnNet::NetTrace("FUSION_PERF377_LOAD portraits=%zu ms=%.3f",mImpl->portraits.size(),perf377.MillisecondsSoFar());
        error.clear();
        return true;
    }
    catch (const std::exception& exception)
    { if (app) app->CleanSharedImages(); error = stage+exception.what(); return false; }
}

bool NativeVisuals::EnsureSourceCornerTip21941(std::string& error){
 if(!mImpl){error="source CornerTip visual context unavailable";return false;}if(mImpl->sourceCornerTip21941){error.clear();return true;}
 try{const auto path=mImpl->root/"source-corner-tip219-41"/"animation.json";const auto source=ReadPackage(path);
  if(source.at("sourcePrefab")!="Resources/items/CobCannon_target.prefab"||source.at("nodes").size()!=1||source.at("sprites").size()!=1||!source.at("ignoredBindings").empty())throw std::runtime_error("source CornerTip item16 proof differs");
  auto model=std::make_unique<FusionAnimation>();LoadAnimation(*model,mImpl->app,path,{},&source);if(!model->IsStatic())throw std::runtime_error("source CornerTip unexpected Animator");mImpl->sourceCornerTip21941=std::move(model);error.clear();return true;
 }catch(const std::exception&ex){error=ex.what();return false;}
}
bool NativeVisuals::DrawSourceCornerTip21941(Sexy::Graphics*g)const{if(!mImpl||!mImpl->sourceCornerTip21941||!g)return false;mImpl->sourceCornerTip21941->DrawPose(g,0,0,float(kNativePixelsPerWorldUnit),nullptr,0,nullptr,-1,1);return true;}
bool NativeVisuals::EnsureSourceTimeBomb41(std::string& error) {
 if(!mImpl){error="source TimeBomb visual context unavailable";return false;}if(mImpl->sourceTimeBomb41){error.clear();return true;}
 try {
  const auto path=mImpl->root/"aux-source41-time-bomb"/"animation.json";const auto source=ReadPackage(path);
  if(source.at("sourcePrefab")!="Resources/items/timebomb/TimeBomb.prefab")throw std::runtime_error("source TimeBomb prefab differs");
  auto model=std::make_unique<FusionAnimation>();LoadAnimation(*model,mImpl->app,path,{},&source);
  if(model->IsStatic()||model->GetStateLayer("idle")!=0||model->GetStateLayer("charge")!=0||model->GetStateSpeed("idle",0)!=1||model->GetStateSpeed("charge",0)!=1||
   std::abs(model->GetStateDurationSeconds("idle",1)-1.f)>1e-5f||std::abs(model->GetStateDurationSeconds("charge",1)-.16666667f)>1e-5f)throw std::runtime_error("source TimeBomb controller differs");
  mImpl->sourceTimeBomb41=std::move(model);error.clear();return true;
 }catch(const std::exception&ex){error=ex.what();return false;}
}
bool NativeVisuals::DrawSourceTimeBomb41(Sexy::Graphics*g,Zombie*z) const {
 const auto*d=GetNativeSourceZombieData(z);if(!d||!d->sourceTimeBomb41.present)return false;if(!g||!mImpl||!mImpl->sourceTimeBomb41||z->mDead)return true;
 std::array<float,6> m;if(!GetNativeSourceTimeBombTransform41(z,m))return true;FusionAnimationDrawOptions options;options.useBoardBasis=true;options.boardBasis={m[0],m[1],m[2],m[3]};
 const auto&s=d->sourceTimeBomb41;const char*state="idle";float seconds=s.seconds;
 // Exact TimeBomb controller: charge self-restart through Any at fade0,
 // then idle at exit.75 with fixed fade.25; neither state has Speed.
 constexpr float exit=.16666667f*.75f;
 if(s.chargeSeconds>=0){if(s.chargeSeconds<exit){state="charge";seconds=s.chargeSeconds;}
  else{seconds=s.chargeSeconds-exit;if(seconds<.25f)options.baseBlend=FusionAnimationDrawOptions::BaseBlend{"charge",s.chargeSeconds,seconds/.25f};}}
 mImpl->sourceTimeBomb41->DrawPose(g,m[4]-z->mX,m[5]-z->mY,1,state,seconds,nullptr,-1,1,&options);return true;
}

bool NativeVisuals::EnsureEquipment(uint8_t factory,std::string& error,bool source41)
{
    if(!mImpl||factory>11){error="unsupported source equipment visual";return false;}
    const uint8_t key=uint8_t(factory+(source41?32:0));if(mImpl->equipment.contains(key)){error.clear();return true;}
    try
    {
        auto visual=std::make_unique<FusionAnimation>();
        LoadAnimation(*visual,mImpl->app,mImpl->root/((source41?"equipment-source41-bucket-":"equipment-bucket-")+std::to_string(factory))/"animation.json");
        mImpl->equipment.emplace(key,std::move(visual));error.clear();return true;
    }
    catch(const std::exception& ex){error=ex.what();return false;}
}

bool CanCreateNativeEquipmentVisual(Board* board,FusionEquipmentType factory,bool source41)
{
    auto* context=GetNativeContext(board);std::string error;
    return context&&context->visuals&&context->visuals->EnsureEquipment(static_cast<uint8_t>(factory),error,source41);
}

bool NativeVisuals::DrawEquipment(Sexy::Graphics* graphics,Coin* coin) const
{
    const auto* data=GetNativeEquipmentData(coin);
    if(!data)return false;
    if(!mImpl||!graphics||coin->mDead)return true;
    const auto found=mImpl->equipment.find(uint8_t(data->factoryType)+((data->phase==NativeEquipmentPhase::IronStrike41||data->sourceUltimate944_41.mode)?32:0));
    if(found==mImpl->equipment.end())return true;
    float x=coin->mPosX+20,y=coin->mPosY+20;
    if(data->phase==NativeEquipmentPhase::Cursor)
        GetNativeEquipmentCursorPosition(coin->mBoard,data->claimSlot,x,y);
    FusionAnimationDrawOptions options;
    const auto& b=data->attachmentBasis;
    const float k=kNativePixelsPerWorldUnit;
    options.useBoardBasis=true;
    options.boardBasis={k*b[0],-k*b[1],k*b[2],-k*b[3]};
    if(data->sourcePlantId&&!data->weapon)
    {
        Plant* source=nullptr;
        while(coin->mBoard->IteratePlants(source))
            if(!source->mDead&&source->mNetId==data->sourcePlantId)
                if(const auto* sd=GetNativePlantData(source);sd&&sd->instanceToken==data->sourcePlantToken)
                {
                    std::array<float,6> parent;
                    if(GetPlantNodeTransform(source,sd->kind==1102?"Blover_petal/Position":"",parent))
                        options.boardBasis={parent[0]*b[0]+parent[2]*b[1],parent[1]*b[0]+parent[3]*b[1],
                            parent[0]*b[2]+parent[2]*b[3],parent[1]*b[2]+parent[3]*b[3]};
                    break;
                }
    }
    if(data->weapon){options.boardBasis={k,0,0,-k};options.colorMultiplierRGBA={255,0,0,255};}
    options.colorMultiplierRGBA[3]=int(255*NativeSourceIronStrike41Alpha(coin));
    const auto& animation=*found->second;
    animation.DrawPose(graphics,x,y,k/100,animation.GetDefaultStateName(),coin->mCoinAge*.01f,nullptr,-1,1,&options);
    return true;
}

bool DrawNativeFusionEquipment(Sexy::Graphics* graphics,Coin* coin)
{
    const auto* context=coin?GetNativeContext(coin->mBoard):nullptr;
    return context&&context->visuals&&context->visuals->DrawEquipment(graphics,coin);
}
bool NativeVisuals::EnsureFertilize269(std::string& error)
{
    if(!mImpl){error="native visual cache unavailable";return false;}if(mImpl->fertilize269){error.clear();return true;}
    try
    {
        const auto path=mImpl->root/"item-fertilize269"/"animation.json";
        if(ReadPackage(path).at("sourcePrefab")!="Resources/items/fertilize/Ferilize.prefab")throw std::runtime_error("foreign Fertilize source prefab");
        auto animation=std::make_unique<FusionAnimation>();LoadAnimation(*animation,mImpl->app,path);
        for(const char* state:{"idle","static","use"})if(animation->GetStateLayer(state)<0)throw std::runtime_error("missing source Fertilize state");
        const auto& events=animation->GetEvents("use");
        if(std::none_of(events.begin(),events.end(),[](const auto& e){return e.functionName=="Upgrade"&&std::abs(e.clipTimeSeconds-double(.9166667f))<1e-5;}))throw std::runtime_error("missing source Fertilize Upgrade event");
        mImpl->fertilize269=std::move(animation);error.clear();return true;
    }catch(const std::exception& ex){error=ex.what();return false;}
}
bool EnsureNativeFertilize269Visuals(Board* board)
{auto* c=GetNativeContext(board);std::string error;return c&&c->visuals&&c->visuals->EnsureFertilize269(error);}
bool NativeVisuals::DrawFertilize269(Sexy::Graphics* g,Coin* coin) const
{
    const auto* data=GetNativeFertilize269Data(coin);if(!data)return false;
    if(!mImpl||!mImpl->fertilize269||coin->mDead)return true;
    float x=coin->mPosX+20,y=coin->mPosY+20;if(data->phase==NativeFertilize269Phase::Cursor)GetNativeEquipmentCursorPosition(coin->mBoard,data->heldSlot,x,y);
    const char* state=nullptr;float seconds=0;if(!GetNativeFertilize269VisualPose(coin,state,seconds))return true;
    FusionAnimationDrawOptions options;options.useBoardBasis=true;options.boardBasis={float(kFusionBasePixelsX),0,0,-float(GetNativeFusionPixelsY(coin->mBoard))};
    mImpl->fertilize269->DrawPose(g,x,y,kNativePixelsPerWorldUnit/100,state,seconds,nullptr,-1,1,&options);return true;
}
bool DrawNativeFertilize269(Sexy::Graphics* g,Coin* coin)
{const auto* c=coin?GetNativeContext(coin->mBoard):nullptr;return c&&c->visuals&&c->visuals->DrawFertilize269(g,coin);}

bool NativeVisuals::EnsureCompanion(FusionCompanion269Family family,bool smallVariant,std::string& error)
{
    const int key=CompanionVisualKey(family,smallVariant);
    if(!mImpl||key<0){error="unsupported source companion model variant";return false;}
    if(mImpl->companions.contains(key)){error.clear();return true;}
    try
    {
        auto animation=std::make_unique<FusionAnimation>();
        const auto path=mImpl->root/CompanionPackage(key)/"animation.json";
        constexpr const char* sourcePrefabs[]={"Resources/plants/pumpkin/superpumpkin/LittleFly.prefab",
            "Resources/plants/pumpkin/ultimatepumpkin/UltimateLittleFly.prefab",
            "Resources/plants/pumpkin/cherryultimatepumpkin/CherryFly.prefab",
            "Resources/plants/torchwood/cherrytorch/CherryFly.prefab"};
        if(ReadPackage(path).at("sourcePrefab").get<std::string>()!=sourcePrefabs[key])
            throw std::runtime_error("source companion prefab binding differs");
        LoadAnimation(*animation,mImpl->app,path);
        for(const char* state:{"idle","shoot","blowloop"})
            if(animation->GetStateLayer(state)<0)throw std::runtime_error(std::string("missing source companion state ")+state);
        const auto* timing=FindFusionCompanion269Animation(family);
        if(!timing||std::abs(animation->GetStateSpeed("shoot")-timing->stateSpeed)>1e-5||
            std::abs(animation->GetStateDurationSeconds("shoot",1)-timing->clipDurationSeconds/timing->stateSpeed)>1e-5)
            throw std::runtime_error("source companion shoot timing differs from source profile");
        const auto& events=animation->GetEvents("shoot");
        if(events.size()!=timing->eventClipSeconds.size())throw std::runtime_error("source companion event count differs");
        for(std::size_t i=0;i<events.size();++i)
            if(events[i].functionName!="AnimShoot"||std::abs(events[i].clipTimeSeconds-timing->eventClipSeconds[i])>1e-5)
                throw std::runtime_error("source companion AnimShoot timeline differs");
        float x=0,y=0;
        if(family!=FusionCompanion269Family::CherryLittleFly&&!animation->TryGetNodeOffset("Shoot",x,y,"idle",0))
            throw std::runtime_error("missing source companion Shoot node");
        mImpl->companions.emplace(key,std::move(animation));error.clear();return true;
    }
    catch(const std::exception& ex){error=ex.what();return false;}
}

bool NativeVisuals::DrawCompanion(Sexy::Graphics* graphics,Projectile* projectile) const
{
    const auto* state=GetNativeCompanion269State(projectile);if(!state)return false;
    if(!mImpl||!graphics||projectile->mDead)return true;
    const auto found=mImpl->companions.find(CompanionVisualKey(state->family,state->smallVariant));
    if(found==mImpl->companions.end())return true;
    const char* pose=nullptr;float seconds=0;if(!GetNativeCompanion269VisualPose(projectile,pose,seconds))return true;
    const auto options=CompanionOptions(projectile);
    // Native GameObject::BeginDraw already translated by mX/mY. Preserve the
    // fractional authoritative root and source scale/rotation in its hierarchy.
    found->second->DrawPose(graphics,projectile->mPosX+20-projectile->mX,
        projectile->mPosY+projectile->mPosZ+20-projectile->mY,1,pose,seconds,nullptr,-1,1,&options);
    return true;
}

bool NativeVisuals::GetCompanionNodePoint(const Projectile* projectile,const char* node,float& x,float& y) const
{
    const auto* state=GetNativeCompanion269State(projectile);if(!mImpl||!state||!node||projectile->mDead)return false;
    const auto found=mImpl->companions.find(CompanionVisualKey(state->family,state->smallVariant));
    if(found==mImpl->companions.end())return false;
    const char* pose=nullptr;float seconds=0;if(!GetNativeCompanion269VisualPose(projectile,pose,seconds))return false;
    const auto options=CompanionOptions(projectile);float sx=0,sy=0;
    if(!found->second->TryGetNodeOffset(node,sx,sy,pose,seconds,nullptr,-1,1,&options))return false;
    const auto& b=options.boardBasis;
    const float px=projectile->mPosX+20+b[0]*sx+b[2]*sy,py=projectile->mPosY+projectile->mPosZ+20+b[1]*sx+b[3]*sy;
    if(!std::isfinite(px)||!std::isfinite(py))return false;x=px;y=py;return true;
}

bool EnsureNativeCompanion269Visual(Board* board,FusionCompanion269Family family,bool smallVariant,std::string* error)
{
    auto* context=IsNativeFusionBoard(board)?GetNativeContext(board):nullptr;std::string failure;
    if(!context||!context->visuals){if(error)*error="native Fusion visual index is unavailable";return false;}
    const bool result=context->visuals->EnsureCompanion(family,smallVariant,failure);if(error)*error=failure;
    if(!result)LawnNet::NetTrace("Fusion companion visual admission rejected family=%u smallVariant=%d error=%s",unsigned(family),smallVariant?1:0,failure.c_str());return result;
}
bool DrawNativeCompanion269(Sexy::Graphics* graphics,Projectile* projectile)
{
    const auto* context=projectile&&IsNativeFusionBoard(projectile->mBoard)?GetNativeContext(projectile->mBoard):nullptr;
    return context&&context->visuals&&context->visuals->DrawCompanion(graphics,projectile);
}
bool GetNativeCompanion269NodePoint(const Projectile* projectile,const char* node,float& x,float& y)
{
    const auto* context=projectile&&IsNativeFusionBoard(projectile->mBoard)?GetNativeContext(projectile->mBoard):nullptr;
    return context&&context->visuals&&context->visuals->GetCompanionNodePoint(projectile,node,x,y);
}

namespace
{
bool Laser269Main(const Plant* p)
{
    const auto* d=GetNativePlantData(p);const auto* state=GetNativeWorld269PlantState(p);
    if(!p||p->mDead||!p->mIsOnBoard||!d||d->kind!=937||!state||!state->connected||!state->main)return false;
    const auto* context=GetNativeContext(p->mBoard);if(!context)return false;
    for(const auto& held:context->gloveHolds)
        if((held.plantId==p->mNetId&&held.instanceToken==d->instanceToken)||
           (held.plantId==state->connectedPlant.id&&held.instanceToken==state->connectedPlant.token))return false;
    float x=0,y=0;int row=0;return GetNativeLaserConnections269BallPoint(p,x,y,row);
}
void DrawLaser269Ribbon(Sexy::Graphics* g,const Board* b,float x,float y,float tx,float ty,float localX,float localY)
{
    const double px=kFusionBasePixelsX,py=GetNativeFusionPixelsY(b),dx=tx-x,dy=ty-y,len=std::hypot(dx/px,dy/py);
    if(len<=1e-6)return;const double nx=-(dy/py)/len*.1*px,ny=(dx/px)/len*.1*py;
    g->PushState();
    // Actual theLight.prefab: widthMultiplier.2, constant widthCurve1,
    // two serialized gradient RGBA keys. Native AA ribbon; URP/line PS debt.
    for(int i=0;i<16;++i)
    {const double t0=i/16.,t1=(i+1)/16.,t=(t0+t1)*.5;
     Sexy::Point points[4]={{int(x-localX+dx*t0+nx),int(y-localY+dy*t0+ny)},{int(x-localX+dx*t1+nx),int(y-localY+dy*t1+ny)},
       {int(x-localX+dx*t1-nx),int(y-localY+dy*t1-ny)},{int(x-localX+dx*t0-nx),int(y-localY+dy*t0-ny)}};
     g->SetColor(Sexy::Color(255,int(255*(.9701796+(.96862745-.9701796)*t)),int(255*(.6650944+(.6666667-.6650944)*t)),128));g->PolyFillAA(points,4,true);}
    g->PopState();
}
}
bool NativeVisuals::EnsureLaser269(std::string& error)
{
    if(!mImpl){error="native Fusion visual cache unavailable";return false;}
    if(mImpl->laserBall269){error.clear();return true;}
    try
    {
        const auto path=mImpl->root/(FusionUsesSource41Plant(937)?"world-source41-laser937-ball":"world269-laser-ball")/"animation.json";const auto source=ReadPackage(path);
        if(source.at("sourcePrefab")!="Resources/plants/umbrellaleaf/laserumbrella/LightBall.prefab")throw std::runtime_error("foreign Laser937 ball prefab");
        const auto& root=source.at("nodes").at(source.at("root").get<int>());
        if(root.at("scale").at("x")!=.5||root.at("scale").at("y")!=.5)throw std::runtime_error("source Laser937 ball scale differs");
        std::vector<int64_t> proof;for(const auto& c:source.at("nonRenderingComponents"))if(c.at("typeId")==198||c.at("typeId")==199)proof.push_back(c.at("fileId").get<int64_t>());
        if(proof.size()!=2||std::find(proof.begin(),proof.end(),198884547391421755LL)==proof.end()||std::find(proof.begin(),proof.end(),199099118695303065LL)==proof.end())throw std::runtime_error("source Laser937 ball particle pair differs");
        if(!FusionUsesSource41Plant(937)&&!EnsureNativeEmbedded269ProjectileModel(mImpl->app->mBoard,4937,path.string(),&error))return false; // Source retains exact current198/199 as explicit cosmetic debt; no old manifest pin.
        auto model=std::make_unique<FusionAnimation>();LoadAnimation(*model,mImpl->app,path,proof,&source);
        if(!model->IsStatic())throw std::runtime_error("source Laser937 ball unexpectedly has Animator");
        float x=0,y=0;if(!model->TryGetNodeOffset("fightball_1",x,y,nullptr,0))throw std::runtime_error("source Laser937 ball particle node missing");
        mImpl->laserBall269=std::move(model);error.clear();return true;
    }catch(const std::exception& ex){error=ex.what();return false;}
}
bool NativeVisuals::GetLaser269NodePoint(const Plant* p,const char* path,float& x,float& y) const
{
    if(!mImpl||!mImpl->laserBall269||!path||(!IsNativeSourceLaserUmbrella937_41(p)&&!Laser269Main(p)))return false;
    int row=0;if(!GetNativeLaserConnections269BallPoint(p,x,y,row))return false;
    FusionAnimationDrawOptions options;options.useBoardBasis=true;options.boardBasis={float(kFusionBasePixelsX),0,0,-float(GetNativeFusionPixelsY(p->mBoard))};
    float sx=0,sy=0;if(!mImpl->laserBall269->TryGetNodeOffset(path,sx,sy,nullptr,0,nullptr,-1,1,&options))return false;
    x+=options.boardBasis[0]*sx+options.boardBasis[2]*sy;y+=options.boardBasis[1]*sx+options.boardBasis[3]*sy;return std::isfinite(x)&&std::isfinite(y);
}
bool NativeVisuals::GetLaser269NodeActivity(const Plant* p,const char* path,bool& active) const
{if(!mImpl||!mImpl->laserBall269||!path){active=false;return false;}if(IsNativeSourceLaserUmbrella937_41(p)){float x=0,y=0;int row=0;if(!GetNativeSourceLaser937BallPoint41(p,x,y,row)){active=false;return false;}}else if(!Laser269Main(p)){active=false;return false;}return mImpl->laserBall269->TryGetNodeActivity(path,active,nullptr,0);}
bool NativeVisuals::DrawLaser937BallGO41(Sexy::Graphics*g,Board*b,SourceLaserBall937Key41 key)const
{
 if(!mImpl||!mImpl->laserBall269||!g||!b)return false;std::array<float,2>position;std::array<std::array<float,2>,2>ends;int row=0;
 if(!QueryNativeSourceLaserBall937Pose41(b,key,position,ends,row))return false;
 for(const auto&end:ends)DrawLaser269Ribbon(g,b,position[0],position[1],end[0],end[1],0,0);
 FusionAnimationDrawOptions options;options.useBoardBasis=true;options.boardBasis={float(kFusionBasePixelsX),0,0,-float(GetNativeFusionPixelsY(b))};
 mImpl->laserBall269->DrawPose(g,position[0],position[1],1,nullptr,0,nullptr,-1,1,&options);return true;
}
bool DrawNativeSourceLaserBall937_41(Sexy::Graphics*g,Board*b,SourceLaserBall937Key41 key)
{const auto*c=GetNativeContext(b);return c&&c->visuals&&c->visuals->DrawLaser937BallGO41(g,b,key);}
bool NativeVisuals::DrawLaser269(Sexy::Graphics* g,Plant* p,int sortingRow) const
{
    if(!mImpl||!g||!p)return false;const auto* d=GetNativePlantData(p);if(!d||d->kind!=937)return false;
    const auto* state=GetNativeWorld269PlantState(p);if(!state||mImpl->Held(p))return true;
    if(IsNativeSourceLaserUmbrella937_41(p)){
        for(unsigned i=0;i<8;++i){float x=0,y=0,tx=0,ty=0;int row=0;if(GetNativeSourceLaser937Segment41(p,i,x,y,tx,ty,row)&&(sortingRow<0||sortingRow==row))DrawLaser269Ribbon(g,p->mBoard,x,y,tx,ty,float(p->mX),float(p->mY));}return true;
    }
    if(state->connected&&!Laser269Main(p))return true;
    const bool ownSource=IsNativeSourceLaserUmbrella937_41(p);Plant*peer=nullptr;
    if(ownSource&&state->connected){while(p->mBoard->IteratePlants(peer)){const auto*other=GetNativePlantData(peer);if(peer&&!peer->mDead&&other&&peer->mNetId==state->connectedPlant.id&&other->instanceToken==state->connectedPlant.token)break;}}
    const bool drawShared=!ownSource||!peer||p->mRow<peer->mRow||(p->mRow==peer->mRow&&p->mNetId<peer->mNetId);
    if(state->connected&&drawShared)
    {
        float bx=0,by=0;int row=0;if(!mImpl->laserBall269||!GetNativeLaserConnections269BallPoint(p,bx,by,row))return true;
        if(sortingRow<0||sortingRow==row)
        {
            for(unsigned endpoint=0;endpoint<2;++endpoint)
            {Plant* member=p;if(endpoint){member=nullptr;while(p->mBoard->IteratePlants(member))if(!member->mDead&&member->mNetId==state->connectedPlant.id){const auto* md=GetNativePlantData(member);if(md&&md->instanceToken==state->connectedPlant.token)break;}}
             float x=0,y=0;if(member&&GetNativeSourcePlantNodePoint(member,"fightball",x,y))DrawLaser269Ribbon(g,p->mBoard,bx,by,x,y,float(p->mX),float(p->mY));}
            FusionAnimationDrawOptions options;options.useBoardBasis=true;options.boardBasis={float(kFusionBasePixelsX),0,0,-float(GetNativeFusionPixelsY(p->mBoard))};
            mImpl->laserBall269->DrawPose(g,bx-p->mX,by-p->mY,1,nullptr,0,nullptr,-1,1,&options);
        }
    }
    for(unsigned i=0;i<8;++i){float x=0,y=0,tx=0,ty=0;int row=0;if(GetNativeLaser269Segment(p,i,x,y,tx,ty,row)&&(sortingRow<0||sortingRow==row))DrawLaser269Ribbon(g,p->mBoard,x,y,tx,ty,float(p->mX),float(p->mY));}
    return true;
}
bool EnsureNativeLaser269Visuals(Board* b,std::string* error)
{auto* c=GetNativeContext(b);std::string failure;const bool ready=c&&c->visuals&&c->visuals->EnsureLaser269(failure);if(error)*error=failure;return ready;}
bool DrawNativeLaser269Visuals(Sexy::Graphics* g,Plant* p,int sortingRow)
{const auto* c=GetNativeContext(p?p->mBoard:nullptr);return c&&c->visuals&&c->visuals->DrawLaser269(g,p,sortingRow);}
bool GetNativeLaser269VisualRow(const Plant* p,unsigned component,int& row)
{
    const auto* d=GetNativePlantData(p);const auto* state=GetNativeWorld269PlantState(p);
    if(!p||p->mDead||!d||d->kind!=937||!state||component>8)return false;
    if(IsNativeSourceLaserUmbrella937_41(p)){if(component==0)return false;float x=0,y=0,tx=0,ty=0;return GetNativeSourceLaser937Segment41(p,component-1,x,y,tx,ty,row);}
    if(state->connected&&!Laser269Main(p))return false;
    const auto* context=GetNativeContext(p->mBoard);if(!context)return false;
    for(const auto& hold:context->gloveHolds)if(hold.plantId==p->mNetId&&hold.instanceToken==d->instanceToken)return false;
    float x=0,y=0,tx=0,ty=0;
    return component==0?GetNativeLaserConnections269BallPoint(p,x,y,row):GetNativeLaser269Segment(p,component-1,x,y,tx,ty,row);
}
bool GetNativeLaser269NodePoint(const Plant* p,const char* path,float& x,float& y)
{const auto* c=GetNativeContext(p?p->mBoard:nullptr);return c&&c->visuals&&c->visuals->GetLaser269NodePoint(p,path,x,y);}
uint16_t GetNativeEmbedded269DerivedPlantModelKey(const Plant* p){return Laser269Main(p)?4937:0;}
bool GetNativeSourceDerivedPlant269NodePoint(const Plant* p,const char* path,float& x,float& y){return GetNativeLaser269NodePoint(p,path,x,y);}
bool GetNativeSourceDerivedPlant269NodeActivity(const Plant* p,const char* path,bool& active)
{const auto* c=GetNativeContext(p?p->mBoard:nullptr);return c&&c->visuals&&c->visuals->GetLaser269NodeActivity(p,path,active);}

// Same resource cache/native Tod leases as embedded plant particles. This
// adapter verifies every actual198/199 component before allowing LoadAnimation.
#include "FusionSourceBigSpike1487Visual41.inc"
bool NativeVisuals::EnsureWorldRemainderAux(NativeWorldRemainder269Family family,uint8_t type,std::string& error)
{
 if(family==NativeWorldRemainder269Family::Corner219_41){error.clear();return mImpl&&type==0;}
 if(family==NativeWorldRemainder269Family::SquashResidue41){error.clear();return mImpl&&type==0;}
 const int key=WorldAuxVisualKey(family,type);if(!mImpl||key<0){error="unsupported source world AUX model";return false;}
 if(mImpl->worldAux.contains(key)){error.clear();return true;}
 try
 {
  const bool sourceMeteorite909=key==12&&FusionUsesSource41Plant(909)&&NativeSourceStar41WorldSupported(mImpl->app->mBoard);
  const auto path=mImpl->root/WorldAuxPackage(key,sourceMeteorite909)/"animation.json";const auto source=ReadPackage(path);
  if(source.at("sourcePrefab")!=WorldAuxSource(key))throw std::runtime_error("source world AUX prefab differs");
  std::vector<int64_t> proof;for(const auto& c:source.at("nonRenderingComponents"))
   if(c.at("typeId")==198||c.at("typeId")==199)proof.push_back(c.at("fileId").get<int64_t>());
   if((key==0||key==48||key==51||(key>=53&&key<=56))&&!proof.empty())throw std::runtime_error("unexpected source AUX particle component");
   if(key>=59&&key<71&&(!proof.empty()||source.at("nodes").size()!=3||source.at("sprites").size()!=2||!source.at("ignoredBindings").empty()||!source.at("applyRootMotion").get<bool>()))throw std::runtime_error("source LoonNut hierarchy differs");
   if(key==72&&(proof.size()!=2||source.at("nodes").size()!=2||source.at("sprites").size()!=1||!source.at("ignoredBindings").empty()||!source.at("applyRootMotion").get<bool>()))throw std::runtime_error("source SubMelon hierarchy differs");
   if(key>=76&&key<=78&&(source.at("nodes").size()!=(key==76?5u:3u)||source.at("sprites").size()!=1||!source.at("ignoredBindings").empty()||!source.at("clips").empty()))throw std::runtime_error("source Solar/Lunar hierarchy differs");
   if(key==87&&(!proof.empty()||source.at("nodes").size()!=3||source.at("sprites").size()!=2||!source.at("ignoredBindings").empty()||!source.at("clips").empty()||source.at("sources").at(0).at("sha256")!="ea80d1823c88e9378e1d84c1a73d57e92d94172a5e0f043bb2aabf79d5084133"))throw std::runtime_error("actual BigSword hierarchy differs");
   if(key==74&&(!proof.empty()||source.at("nodes").size()!=4||source.at("sprites").size()!=3||!source.at("ignoredBindings").empty()))throw std::runtime_error("source PopCorn hierarchy differs");
   if(key==73&&(!proof.empty()||source.at("nodes").size()!=6||source.at("sprites").size()!=5||!source.at("ignoredBindings").empty()||!source.at("applyRootMotion").get<bool>()))throw std::runtime_error("source GoldSquash clone hierarchy differs");
   if(key==71&&(!proof.empty()||source.at("nodes").size()!=5||source.at("sprites").size()!=2||!source.at("ignoredBindings").empty()||source.at("applyRootMotion").get<bool>()))throw std::runtime_error("source LittleSquash butter hierarchy differs");
   if(key>=79&&key<=84){static constexpr size_t nodes[]={7,7,5,5,10,5},sprites[]={5,5,2,2,6,2};
    if(!proof.empty()||source.at("nodes").size()!=nodes[key-79]||source.at("sprites").size()!=sprites[key-79]||!source.at("ignoredBindings").empty()||source.at("applyRootMotion").get<bool>())throw std::runtime_error("source own LittleSquash hierarchy differs");}
   if(key==58&&(!proof.empty()||source.at("nodes").size()!=1||source.at("sprites").size()!=1||!source.at("ignoredBindings").empty()))throw std::runtime_error("source PotatoSeed hierarchy differs");
   if(key==57&&(proof.size()!=2||source.at("nodes").size()!=6||source.at("sprites").size()!=4||!source.at("ignoredBindings").empty()))throw std::runtime_error("source FlyingDragon hierarchy differs");
   if(key==49&&proof.size()!=4)throw std::runtime_error("source PortalBall particle component count differs");
  if(key==50&&proof.size()!=2)throw std::runtime_error("source DoomStar particle component count differs");
   if((key==52||key==75)&&proof.size()!=2)throw std::runtime_error("source BlackHole particle component count differs");
   if(sourceMeteorite909){
    bool pinned=false;for(const auto&input:source.at("sources"))if(input.at("path")=="Resources/items/BigUltimateStar.prefab"&&input.at("sha256")=="d8a7fd54162503ba9b404c89e282de472bee80e40f6dccb25240d0b1b784110c")pinned=true;
    if(!pinned||proof.size()!=2||source.at("nodes").size()!=2||source.at("sprites").size()!=1||!source.at("clips").empty()||!source.at("ignoredBindings").empty()||
       std::set<int64_t>(proof.begin(),proof.end())!=std::set<int64_t>{198243736805655561LL,199061268324235159LL})throw std::runtime_error("source909 BigStar own41 scope differs");
   }
    if(!sourceMeteorite909&&key!=87&&key!=86&&key!=85&&(key<79||key>84)&&(key<59||key>=71)&&(key<76||key>78)&&key!=75&&key!=74&&key!=73&&key!=72&&key!=71&&key!=58&&key!=57&&key!=0&&key!=48&&key!=49&&key!=50&&key!=51&&key!=52&&(key<53||key>56))
  {
   if(proof.size()!=(key==47?4u:2u))throw std::runtime_error("source Meteorite particle component count differs");
   if(!EnsureNativeEmbedded269ProjectileModel(mImpl->app->mBoard,uint16_t(4000+key),path.string(),&error))return false;
  }
  auto model=std::make_unique<FusionAnimation>();LoadAnimation(*model,mImpl->app,path,proof,&source);
  if(key==48){if(model->IsStatic()||model->GetStateLayer("enter")<0||std::abs(model->GetStateDurationSeconds("enter",1)-.5f)>1e-5)throw std::runtime_error("source ConnectPortal enter state differs");}
   else if(key==51){
    const auto& controller=source.at("controller");const auto& layers=controller.at("layers");
    if(model->IsStatic()||model->GetStateLayer("idle")!=0||model->GetStateLayer("shoot")!=1||model->GetStateSpeed("idle",0)!=2.f||model->GetStateSpeed("shoot",1)!=1.f||
       std::abs(model->GetStateDurationSeconds("idle",1)*2.f-.16666667f)>1e-5f||std::abs(model->GetStateDurationSeconds("shoot",1)-2.1333334f)>1e-5f||
       layers.size()!=2||layers.at(1).at("blendingMode")!=1||layers.at(1).at("defaultWeight")!=1.f)throw std::runtime_error("source LittleCabbage controller differs");
    for(const auto& state:controller.at("states"))if(!state.at("speedParameterActive").get<bool>()||state.at("speedParameter")!="Speed")throw std::runtime_error("source LittleCabbage Speed parameter differs");
   }
   else if(key==52||key==75){
    const auto& layers=source.at("controller").at("layers");
    if(model->IsStatic()||model->GetStateLayer("larger")!=0||model->GetStateLayer("die")!=0||model->GetStateLayer("rotate")!=1||
       model->GetStateSpeed("larger",0)!=1.f||model->GetStateSpeed("die",0)!=1.f||model->GetStateSpeed("rotate",1)!=1.f||
       std::abs(model->GetStateDurationSeconds("larger",1)-2.f)>1e-5f||std::abs(model->GetStateDurationSeconds("die",1)-.5f)>1e-5f||
       std::abs(model->GetStateDurationSeconds("rotate",1)-1.f)>1e-5f||layers.size()!=2||layers.at(1).at("blendingMode")!=1||layers.at(1).at("defaultWeight")!=1.f)
       throw std::runtime_error("source BlackHole controller differs");
   }
    else if(key==86){if(model->IsStatic()||model->GetStateLayer("idle")!=0||model->GetStateLayer("shoot")!=0||model->GetStateLayer("shoot_loop")!=0||model->GetStateLayer("electric")!=1||model->GetStateDurationSeconds("shoot",1)!=.5833333f||model->GetStateDurationSeconds("shoot_loop",1)!=.16666667f||!proof.empty()||source.at("nodes").size()!=42||source.at("sprites").size()!=41||!source.at("ignoredBindings").empty())throw std::runtime_error("actual IFVWingman hierarchy/graph differs");}
    else if(key==57){
     if(model->IsStatic()||model->GetStateLayer("idle")!=0||model->GetStateLayer("shoot")!=0||model->GetStateLayer("fire")!=1||
        model->GetStateSpeed("idle",0)!=1.f||model->GetStateSpeed("shoot",0)!=1.f||model->GetStateSpeed("fire",1)!=1.f||
        std::abs(model->GetStateDurationSeconds("idle",1)-1.f)>1e-5f||model->GetStateDurationSeconds("shoot",1)!=0.f||
        std::abs(model->GetStateDurationSeconds("fire",1)-.21666667f)>1e-5f)throw std::runtime_error("source FlyingDragon controller differs");
    }
    else if(key>=53&&key<=56){if(model->IsStatic()||model->GetStateLayer("idle")!=0||model->GetStateLayer("grab")!=0||model->GetStateLayer("idle2")!=0)throw std::runtime_error("source Tentacle controller differs");}
    else if(key==73){if(model->IsStatic()||model->GetStateLayer("appear")!=0||model->GetStateLayer("super")!=0||model->GetStateLayer("jumppop")!=0||model->GetStateSpeed("jumppop",0)!=1.8f||std::abs(model->GetStateDurationSeconds("appear",1)-.6f)>1e-5f||model->GetStateDurationSeconds("super",1)!=.75f)throw std::runtime_error("source GoldSquash clone controller differs");}
    else if(key==72){if(model->IsStatic()||model->GetStateLayer("idle")!=0||model->GetStateDurationSeconds("idle",1)!=2.f)throw std::runtime_error("source SubMelon controller differs");}
    else if(key==71||(key>=79&&key<=84)){if(model->IsStatic()||model->GetStateLayer("idle")!=0||model->GetStateLayer("jump")!=0||model->GetStateLayer("jumppop")!=0||model->GetStateSpeed("jumppop",0)!=1.8f||model->GetStateDurationSeconds("idle",1)!=2.f)throw std::runtime_error("source LittleSquash butter controller differs");}
    else if(key>=59&&key<71){
     if(model->IsStatic()||model->GetStateLayer("walk")!=0||model->GetStateSpeed("walk",0)!=1.f||
        model->GetStateDurationSeconds("walk",1)!=1.f||source.at("controller").at("states").size()!=1||!model->GetEvents("walk").empty())throw std::runtime_error("source LoonNut walk controller differs");
    }
    else if(!model->IsStatic())throw std::runtime_error("source world AUX unexpectedly has an Animator");
  float x=0,y=0;if(key==0&&!model->TryGetNodeOffset("Pos",x,y,nullptr,0))throw std::runtime_error("LourFly sourcePos node missing");
  if(key==48)for(const char* node:{"In","Out"})if(!model->TryGetNodeOffset(node,x,y,"enter",0))throw std::runtime_error("ConnectPortal endpoint missing");
  if(key==49&&!model->TryGetNodeOffset("Sprite",x,y,nullptr,0))throw std::runtime_error("PortalBall Sprite node missing");
   if(key==51)for(const char* node:{"Center","Cabbagepult_cabbage/Cabbagepult_cabbage_1"})if(!model->TryGetNodeOffset(node,x,y,"idle",0))throw std::runtime_error("LittleCabbage source node missing");
  mImpl->worldAux.emplace(key,std::move(model));error.clear();return true;
 }catch(const std::exception& ex){error=ex.what();return false;}
}
namespace {
FusionAnimationDrawOptions Ifv961AuxOptions(const Projectile*p)
{
 auto options=CompanionOptions(p);options.extraStates.clear();options.nodeWorldPositions.push_back({"",0,0});
 options.nodeWorldPositions.push_back({"Shadow",-std::sin(p->mRotation),-std::cos(p->mRotation)});
 options.nodeRotations.push_back({"Shadow",-p->mRotation,true});
 constexpr int layers[]={8,16,25,33,41,49};if(p->mRow>=0&&p->mRow<6)options.sortingGroupOverrides.push_back({"",layers[p->mRow],0});
 options.extraStates.push_back({"electric",p->mProjectileAge*.01f,1,1.f});return options;
}
}
bool NativeVisuals::DrawWorldRemainderAux(Sexy::Graphics* g,Projectile* p) const
{
 const auto* state=GetNativeWorldRemainder269AuxState(p);if(!state)return false;
 if(state->family==NativeWorldRemainder269Family::Corner219_41)return true; // Actual empty GameObject+CircleCollider, no presentation body.
 if(state->family==NativeWorldRemainder269Family::BigSword300_41){
  if(!mImpl||!g||p->mDead)return true;const auto found=mImpl->worldAux.find(87);if(found==mImpl->worldAux.end())return true;auto options=CompanionOptions(p);options.extraStates.clear();
  options.nodeWorldPositions.push_back({"",0,0});options.nodeRotations.push_back({"",0,true});
  options.nodeActivityOverrides.push_back({"dirt",state->impacted});if(state->impacted)options.nodeRotations.push_back({"dirt",-p->mRotation,true});
  const float alpha=state->bigSword300_41.phase==2?2.f*state->bigSword300_41.remaining:1.f;options.spriteColorOverrides.push_back({"jian",{1,1,1,alpha}});
  constexpr int layers[]={8,16,25,33,41,49};options.sortingGroupOverrides.push_back({"",layers[p->mRow],0});
  found->second->DrawPose(g,p->mPosX+20-p->mX,p->mPosY+20-p->mY,1,nullptr,0,nullptr,-1,1,&options);return true;
 }
 if(state->family==NativeWorldRemainder269Family::IFVWingman961_41){
  if(!mImpl||!g||p->mDead)return true;const auto found=mImpl->worldAux.find(86);if(found==mImpl->worldAux.end())return true;SourceAttackTimelinePose41 phase;
  if(!GetNativeSourceIFVWingman961Pose41(p,phase))return true;auto options=Ifv961AuxOptions(p);
  if(phase.outgoing)options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
  found->second->DrawPose(g,p->mPosX+20-p->mX,p->mPosY+20-p->mY,1,phase.state,phase.seconds,nullptr,-1,state->ifvWingman961_41.speed,&options);return true;
 }
 if(state->family==NativeWorldRemainder269Family::CattailLourFly41){
  if(!mImpl||!g||p->mDead)return true;const auto found=mImpl->worldAux.find(85);if(found==mImpl->worldAux.end())return true;auto options=CompanionOptions(p);options.extraStates.clear();
  constexpr int layers[]={8,16,25,33,41,49};options.sortingGroupOverrides.push_back({"",layers[p->mRow],-1000});const auto&f=state->lourFly926_41;
  found->second->DrawPose(g,p->mPosX+20-p->mX+f.childX*float(kFusionBasePixelsX),p->mPosY+20-p->mY-f.childY*float(GetNativeFusionPixelsY(p->mBoard)),1,nullptr,0,nullptr,-1,1,&options);return true;
 }
 if(state->family==NativeWorldRemainder269Family::SolarLunar41){
  if(!mImpl||!g||p->mDead)return true;const auto found=mImpl->worldAux.find(76+state->type);if(found==mImpl->worldAux.end())return true;
  auto options=CompanionOptions(p);options.extraStates.clear();options.nodeWorldPositions.push_back({"",0,0});
  if(state->type==0){ // Exact ordinary GameConfig.disableSolarStarEffect=true fallback in Solar.Awake4D88B0.
   for(const char*node:{"sun1","sun2","sun2_1"})options.nodeActivityOverrides.push_back({node,false});
   options.nodeActivityOverrides.push_back({"SolarStar",true});
  }
  found->second->DrawPose(g,p->mPosX+20-p->mX,p->mPosY+20-p->mY,1,nullptr,0,nullptr,-1,1,&options);return true;
 }
 if(state->family==NativeWorldRemainder269Family::CannonExplodeSplat41){
  if(!mImpl||!g||p->mDead)return true;const auto found=mImpl->worldAux.find(74);if(found==mImpl->worldAux.end())return true;
  auto options=CompanionOptions(p);options.extraStates.clear();
  const char* nodes[]={"GameObject","GameObject_1","GameObject_2"};for(unsigned i=0;i<3;++i)options.nodeActivityOverrides.push_back({nodes[i],i==state->cannonExplodeSplat41.variant});
  found->second->DrawPose(g,p->mPosX+20-p->mX,p->mPosY+20-p->mY,1,nullptr,0,nullptr,-1,1,&options);return true;
 }
 if(state->family==NativeWorldRemainder269Family::UmbrellaSquashProjectile1495_41){const auto&v=state->umbrellaSquash1495_41;const float sx=std::hypot(v.basis[0],v.basis[1]),sy=(v.basis[0]*v.basis[3]-v.basis[1]*v.basis[2])/sx,alpha=v.motion.impact?std::clamp((1-v.motion.impactElapsed/.18f)/.35f,0.f,1.f):1.f;return DrawFrozenProjectileVisual41(g,v.frozen,p->mPosX+20-p->mX,p->mPosY+20-p->mY,sx,sy,alpha,std::atan2(v.basis[1],v.basis[0]));}
 if(state->family==NativeWorldRemainder269Family::MagnetSquashNutVisual5008_41){const auto&v=state->magnetNutVisual5008_41;return DrawFrozenProjectileVisual41(g,v.frozen,p->mPosX+20-p->mX,p->mPosY+20-p->mY,v.shape.x,v.shape.y,v.alpha);}
 if(state->family==NativeWorldRemainder269Family::SubMelon41){
  if(!mImpl||!g||p->mDead)return true;const auto found=mImpl->worldAux.find(72);if(found==mImpl->worldAux.end())return true;
  auto options=CompanionOptions(p);options.extraStates.clear();options.nodeRotations.push_back({"",0,true});
  found->second->DrawPose(g,p->mPosX+20-p->mX,p->mPosY+20-p->mY,1,"idle",p->mProjectileAge*.01f,nullptr,-1,1,&options);return true;
 }
 if(state->family==NativeWorldRemainder269Family::GoldSquashShadow41){
  if(!mImpl||!g||p->mDead)return true;const auto found=mImpl->worldAux.find(73);if(found==mImpl->worldAux.end())return true;
  SourceAttackTimelinePose41 phase;if(!GetNativeSourceGoldSquashShadow41Pose(p,phase))return true;auto options=CompanionOptions(p);options.extraStates.clear();
  constexpr int plantLayers[]={4,12,21,29,37,45},bulletLayers[]={8,16,25,33,41,49};
  options.sortingGroupOverrides.push_back({"",state->goldSquashShadow41.airLayer?bulletLayers[p->mRow]:plantLayers[p->mRow],state->goldSquashShadow41.orderOffset});
  if(phase.outgoing)options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
  found->second->DrawPose(g,p->mPosX+20-p->mX,p->mPosY+20-p->mY,1,phase.state,phase.seconds,nullptr,-1,1,&options);return true;
 }
 if(state->family==NativeWorldRemainder269Family::LittleSquash41){
  if(!mImpl||!g||p->mDead)return true;const auto found=mImpl->worldAux.find(WorldAuxVisualKey(state->family,state->type));if(found==mImpl->worldAux.end())return true;
  SourceAttackTimelinePose41 phase;if(!GetNativeSourceLittleSquash41Pose(p,phase))return true;auto options=CompanionOptions(p);options.extraStates.clear();
  constexpr int bulletLayers[]={8,16,25,33,41,49};options.sortingGroupOverrides.push_back({"",bulletLayers[p->mRow],0});
  options.nodeWorldPositions={{"Shadow",.006f,(p->mPosY+20-p->mShadowY)/float(GetNativeFusionPixelsY(p->mBoard))}};
  if(phase.outgoing)options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
  found->second->DrawPose(g,p->mPosX+20-p->mX,p->mPosY+20-p->mY,1,phase.state,phase.seconds,nullptr,-1,1,&options);return true;
 }
 if(state->family==NativeWorldRemainder269Family::LoonNut41){
  if(!mImpl||!g||p->mDead)return true;const auto found=mImpl->worldAux.find(WorldAuxVisualKey(state->family,state->type));if(found==mImpl->worldAux.end())return true;
  auto options=CompanionOptions(p);options.extraStates.clear();
  found->second->DrawPose(g,p->mPosX+20-p->mX,p->mPosY+p->mPosZ+20-p->mY,1,"walk",p->mProjectileAge*.01f,nullptr,-1,1,&options);return true;
 }
 if(state->family==NativeWorldRemainder269Family::PotatoSeed41){
  if(!mImpl||!g||p->mDead)return true;const auto found=mImpl->worldAux.find(58);if(found==mImpl->worldAux.end())return true;
  auto options=CompanionOptions(p);found->second->DrawPose(g,p->mPosX+20-p->mX,p->mPosY+20-p->mY,1,nullptr,0,nullptr,-1,1,&options);return true;
 }
 if(state->family==NativeWorldRemainder269Family::FlyingDragon979_41){
  if(!mImpl||!g||p->mDead)return true;const auto found=mImpl->worldAux.find(57);if(found==mImpl->worldAux.end())return true;
  const auto&dragon=state->flyingDragon979_41;auto options=CompanionOptions(p);const float age=p->mProjectileAge*.01f;
  options.extraStates={{"fire",age,1,1.f}};options.nodeRotations.push_back({"",p->mRotation,true});
  const bool shooting=dragon.shootAnchorAge>=0;const float elapsed=shooting?(p->mProjectileAge-dragon.shootAnchorAge)*.01f:age;
  // The actual198/199 emission is an explicit cosmetic tail. Never draw an
  // unrelated Projectile/Coin fallback over these own source sprites.
  found->second->DrawPose(g,p->mPosX+20-p->mX,p->mPosY+p->mPosZ+20-p->mY,1,shooting?"shoot":"idle",elapsed,nullptr,-1,1,&options);return true;
 }
 if(state->family==NativeWorldRemainder269Family::Tentacle960_41){
  if(!mImpl||!g||p->mDead)return true;const auto found=mImpl->worldAux.find(53+state->type);if(found==mImpl->worldAux.end())return true;
  auto options=CompanionOptions(p);options.nodeRotations.push_back({"",p->mRotation,true});
  const float age=p->mProjectileAge*.01f;float elapsed=age;const char*clip="idle";const int anchor=state->tentacle960_41.grabAnchorAge;
  if(anchor>=0){const float t=(p->mProjectileAge-anchor)*.01f;constexpr float exit=.5833333f*.75f;
   if(t<exit){clip="grab";elapsed=t;if(t<.25f)options.baseBlend=FusionAnimationDrawOptions::BaseBlend{"idle",age,t/.25f};}
   else{clip="idle2";elapsed=t-exit;if(elapsed<.25f)options.baseBlend=FusionAnimationDrawOptions::BaseBlend{"grab",t,elapsed/.25f};}}
  found->second->DrawPose(g,p->mPosX+20-p->mX,p->mPosY+p->mPosZ+20-p->mY,1,clip,elapsed,nullptr,-1,1,&options);return true;
 }
 // Source Radiation is a pure ParticleSystem, with no SpriteRenderer model.
 // Its native AUX/damage/lifetime remain real while exact PS rendering is deferred.
 if(state->family==NativeWorldRemainder269Family::Radiation41)return true;
 if(state->family==NativeWorldRemainder269Family::WinterCloud41)return true; // Actual pure PS198/199; gameplay remains a real AUX, no fallback sprite.
 if(state->family==NativeWorldRemainder269Family::SquashResidue41)return true; // Flattened own186 Sprite clone deferred; retain its real timed59 callback.
  if(state->family==NativeWorldRemainder269Family::PortalCornBlackHole41){
   if(!mImpl||!g||p->mDead)return true;const auto found=mImpl->worldAux.find(state->type==1?75:52);if(found==mImpl->worldAux.end())return true;
   auto options=CompanionOptions(p);const float age=state->type==1?state->goldBlackHole141_41.existTime:p->mProjectileAge*.01f;
   if(state->type==1)options.rootScaleMultiplier=state->goldBlackHole141_41.rootScale;
   options.extraStates={{"rotate",age,1,1.f}};
   const bool dying=state->type==1?state->goldBlackHole141_41.dying:p->mProjectileAge>kSourcePortalCornHole41DieAfterAge;const float elapsed=state->type==1&&dying?state->goldBlackHole141_41.dieSeconds:dying?(p->mProjectileAge-kSourcePortalCornHole41DieAfterAge)*.01f:age;
   if(dying&&elapsed<.25f)options.baseBlend=FusionAnimationDrawOptions::BaseBlend{"larger",age,elapsed/.25f};
   found->second->DrawPose(g,p->mPosX+20-p->mX,p->mPosY+p->mPosZ+20-p->mY,1,dying?"die":"larger",elapsed,nullptr,-1,1,&options);return true;
  }
  if(state->family==NativeWorldRemainder269Family::LittleCabbageSquash41){
   if(!mImpl||!g||p->mDead)return true;const auto found=mImpl->worldAux.find(51);if(found==mImpl->worldAux.end())return true;
   auto options=CompanionOptions(p);const float speed=state->littleCabbage41.speed,elapsed=p->mProjectileAge*.01f;
   options.extraStates={{"shoot",elapsed,1,1.f}};
   found->second->DrawPose(g,p->mPosX+20-p->mX,p->mPosY+p->mPosZ+20-p->mY,1,"idle",elapsed,nullptr,-1,speed,&options);return true;
  }
 if(state->family==NativeWorldRemainder269Family::ConnectPortal41){
  if(!mImpl||!g||p->mDead||state->impacted)return true;
  const auto portal=mImpl->worldAux.find(48),ball=mImpl->worldAux.find(49);if(portal==mImpl->worldAux.end()||ball==mImpl->worldAux.end())return true;
  const auto& cp=state->connectPortal41;const float center=(cp.inY+cp.outY)*.5f,half=(cp.inY-cp.outY)*.5f/float(GetNativeFusionPixelsY(p->mBoard));
  auto options=CompanionOptions(p);options.extraStates.clear();options.nodeRotations.push_back({"",1.5707963267948966f,true});
  options.nodeWorldPositions={{"In",0,-half},{"Out",0,half}};
  for(unsigned i=0;i<cp.portalCount;++i)portal->second->DrawPose(g,cp.nodes[i].x-p->mX,center-p->mY,1,"enter",state->ageTicks*.01f,nullptr,-1,1,&options);
  options.nodeWorldPositions.clear();options.nodeRotations.clear();
  for(const auto& item:cp.balls){options.nodeRotations={{"Sprite",item.angle,false}};ball->second->DrawPose(g,item.x-p->mX,item.y-p->mY,1,nullptr,0,nullptr,-1,1,&options);}
  return true;
 }
 if(!mImpl||!g||p->mDead)return true;const auto found=mImpl->worldAux.find(WorldAuxVisualKey(state->family,state->type));
 if(found==mImpl->worldAux.end())return true;auto options=CompanionOptions(p);options.extraStates.clear();
 found->second->DrawPose(g,p->mPosX+20-p->mX,p->mPosY+p->mPosZ+20-p->mY,1,nullptr,0,nullptr,-1,1,&options);return true;
}
bool NativeVisuals::GetWorldRemainderNodePoint(const Projectile* p,const char* node,float& x,float& y) const
{
 const auto* state=GetNativeWorldRemainder269AuxState(p);if(!mImpl||!state||!node||p->mDead)return false;
 const auto found=mImpl->worldAux.find(WorldAuxVisualKey(state->family,state->type));if(found==mImpl->worldAux.end())return false;
 if(state->family==NativeWorldRemainder269Family::IFVWingman961_41){
  SourceAttackTimelinePose41 phase;if(!GetNativeSourceIFVWingman961Pose41(p,phase))return false;auto options=Ifv961AuxOptions(p);if(phase.outgoing)options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
  float sx=0,sy=0;if(!found->second->TryGetNodeOffset(node,sx,sy,phase.state,phase.seconds,nullptr,-1,state->ifvWingman961_41.speed,&options))return false;
  const auto&b=options.boardBasis;x=p->mPosX+20+b[0]*sx+b[2]*sy;y=p->mPosY+20+b[1]*sx+b[3]*sy;return std::isfinite(x)&&std::isfinite(y);
 }
 auto options=CompanionOptions(p);options.extraStates.clear();float sx=0,sy=0;
 if(state->family==NativeWorldRemainder269Family::SubMelon41){
  options.nodeRotations.push_back({"",0,true});if(!found->second->TryGetNodeOffset(node,sx,sy,"idle",p->mProjectileAge*.01f,nullptr,-1,1,&options))return false;
  const auto&basis=options.boardBasis;x=p->mPosX+20+basis[0]*sx+basis[2]*sy;y=p->mPosY+20+basis[1]*sx+basis[3]*sy;return true;
 }
 if(state->family==NativeWorldRemainder269Family::GoldSquashShadow41){
  SourceAttackTimelinePose41 phase;if(!GetNativeSourceGoldSquashShadow41Pose(p,phase))return false;
  if(phase.outgoing)options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
  if(!found->second->TryGetNodeOffset(node,sx,sy,phase.state,phase.seconds,nullptr,-1,1,&options))return false;const auto&b=options.boardBasis;
  x=p->mPosX+20+b[0]*sx+b[2]*sy;y=p->mPosY+20+b[1]*sx+b[3]*sy;return true;
 }
 if(state->family==NativeWorldRemainder269Family::LittleSquash41){
  SourceAttackTimelinePose41 phase;if(!GetNativeSourceLittleSquash41Pose(p,phase))return false;
  options.nodeWorldPositions={{"Shadow",.006f,(p->mPosY+20-p->mShadowY)/float(GetNativeFusionPixelsY(p->mBoard))}};
  if(phase.outgoing)options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
  if(!found->second->TryGetNodeOffset(node,sx,sy,phase.state,phase.seconds,nullptr,-1,1,&options))return false;const auto&b=options.boardBasis;
  x=p->mPosX+20+b[0]*sx+b[2]*sy;y=p->mPosY+20+b[1]*sx+b[3]*sy;return true;
 }
 const bool loon=state->family==NativeWorldRemainder269Family::LoonNut41;
 if(!found->second->TryGetNodeOffset(node,sx,sy,loon?"walk":nullptr,loon?p->mProjectileAge*.01f:0.f,nullptr,-1,1,&options))return false;const auto& b=options.boardBasis;
 x=p->mPosX+20+b[0]*sx+b[2]*sy;y=p->mPosY+p->mPosZ+20+b[1]*sx+b[3]*sy;return std::isfinite(x)&&std::isfinite(y);
}
bool NativeVisuals::LoonNutRootBoxes41(const Projectile*p,std::vector<FusionAnimationBoxCollider303>&out)const
{
 const auto*s=GetNativeWorldRemainder269AuxState(p);if(!mImpl||!s||p->mDead||s->family!=NativeWorldRemainder269Family::LoonNut41)return false;
 const auto found=mImpl->worldAux.find(WorldAuxVisualKey(s->family,s->type));if(found==mImpl->worldAux.end())return false;
 auto options=CompanionOptions(p);options.extraStates.clear();const auto&basis=options.boardBasis;std::vector<FusionAnimationBoxCollider303> boxes;
 for(auto id:found->second->RootBoxColliderIds303()){
  FusionAnimationBoxCollider303 box;if(!found->second->TryGetBoxCollider303(id,box,"walk",p->mProjectileAge*.01f,nullptr,-1,1,&options))return false;
  for(auto&point:box.corners){const float x=point[0],y=point[1];point[0]=p->mPosX+20+basis[0]*x+basis[2]*y;point[1]=p->mPosY+p->mPosZ+20+basis[1]*x+basis[3]*y;}
  boxes.push_back(box);
 }out=std::move(boxes);return true;
}
bool QueryNativeSourceLoonNutRootBoxes41(const Projectile*p,std::vector<FusionAnimationBoxCollider303>&out)
{const auto*c=GetNativeContext(p?p->mBoard:nullptr);return c&&c->visuals&&c->visuals->LoonNutRootBoxes41(p,out);}
bool NativeVisuals::GetSourceLittleCabbage41NodePoint(const Projectile* p,const char* node,float clipSeconds,float& x,float& y) const
{
 const auto* state=GetNativeWorldRemainder269AuxState(p);
 if(!mImpl||!state||state->family!=NativeWorldRemainder269Family::LittleCabbageSquash41||!node||p->mDead||!std::isfinite(clipSeconds)||clipSeconds<0||!SourceLittleCabbage41Valid(state->littleCabbage41))return false;
 const auto found=mImpl->worldAux.find(51);if(found==mImpl->worldAux.end())return false;
 const float speed=state->littleCabbage41.speed,elapsed=clipSeconds/speed;auto options=CompanionOptions(p);options.extraStates={{"shoot",elapsed,1,1.f}};
 float sx=0,sy=0;if(!found->second->TryGetNodeOffset(node,sx,sy,"idle",elapsed,nullptr,-1,speed,&options))return false;const auto& b=options.boardBasis;
 x=p->mPosX+20+b[0]*sx+b[2]*sy;y=p->mPosY+p->mPosZ+20+b[1]*sx+b[3]*sy;return std::isfinite(x)&&std::isfinite(y);
}
bool NativeVisuals::GetWorldRemainderNodeActivity(const Projectile* p,const char* node,bool& active) const
{
 const auto* state=GetNativeWorldRemainder269AuxState(p);if(!mImpl||!state||!node||p->mDead)return false;
 const auto found=mImpl->worldAux.find(WorldAuxVisualKey(state->family,state->type));if(found==mImpl->worldAux.end())return false;
 return found->second->TryGetNodeActivity(node,active,nullptr,0);
}
bool EnsureNativeWorldRemainder269AuxVisual(Board* b,NativeWorldRemainder269Family family,uint8_t type,std::string* error)
{if(family==NativeWorldRemainder269Family::UmbrellaSquashProjectile1495_41||family==NativeWorldRemainder269Family::FireOcean41||family==NativeWorldRemainder269Family::MagnetSquashNutVisual5008_41)return type==0;auto* c=GetNativeContext(b);std::string failure;const bool okay=c&&c->visuals&&c->visuals->EnsureWorldRemainderAux(family,type,failure);
 if(!okay)LawnNet::NetTrace("Fusion World269 AUX resource unavailable family=%d type=%u error=%s",int(family),type,failure.c_str());
 if(error)*error=failure;return okay;}
bool DrawNativeWorldRemainder269Aux(Sexy::Graphics* g,Projectile* p)
{if(const auto*s=GetNativeWorldRemainder269AuxState(p);s&&s->family==NativeWorldRemainder269Family::FireOcean41)return true;const auto* c=GetNativeContext(p?p->mBoard:nullptr);return c&&c->visuals&&c->visuals->DrawWorldRemainderAux(g,p);}
bool GetNativeWorldRemainder269AuxNodePoint(const Projectile* p,const char* node,float& x,float& y)
{const auto* c=GetNativeContext(p?p->mBoard:nullptr);return c&&c->visuals&&c->visuals->GetWorldRemainderNodePoint(p,node,x,y);}
bool GetNativeSourceLittleCabbage41NodePoint(const Projectile* p,const char* node,float clipSeconds,float& x,float& y)
{const auto* c=GetNativeContext(p?p->mBoard:nullptr);return c&&c->visuals&&c->visuals->GetSourceLittleCabbage41NodePoint(p,node,clipSeconds,x,y);}
uint16_t GetNativeEmbedded269ProjectileModelKey(const Projectile* p)
{if(const auto* s=GetNativeWorldRemainder269AuxState(p)){if((s->family==NativeWorldRemainder269Family::Meteorite&&s->type==2&&s->sourceMeteoriteFromType41==909)||s->family==NativeWorldRemainder269Family::BigSword300_41||s->family==NativeWorldRemainder269Family::IFVWingman961_41||s->family==NativeWorldRemainder269Family::CattailLourFly41||s->family==NativeWorldRemainder269Family::SolarLunar41||s->family==NativeWorldRemainder269Family::UmbrellaSquashProjectile1495_41||s->family==NativeWorldRemainder269Family::MagnetSquashNutVisual5008_41||s->family==NativeWorldRemainder269Family::FireOcean41||s->family==NativeWorldRemainder269Family::GoldSquashShadow41)return 0;if(s->family==NativeWorldRemainder269Family::CannonExplodeSplat41||s->family==NativeWorldRemainder269Family::SubMelon41||s->family==NativeWorldRemainder269Family::LittleSquash41||s->family==NativeWorldRemainder269Family::LoonNut41||s->family==NativeWorldRemainder269Family::FlyingDragon979_41||s->family==NativeWorldRemainder269Family::Tentacle960_41||s->family==NativeWorldRemainder269Family::ConnectPortal41||s->family==NativeWorldRemainder269Family::SquashResidue41||s->family==NativeWorldRemainder269Family::LittleCabbageSquash41||s->family==NativeWorldRemainder269Family::PortalCornBlackHole41||(s->family==NativeWorldRemainder269Family::Meteorite&&s->type==6))return 0;const int key=WorldAuxVisualKey(s->family,s->type);return key>0?uint16_t(4000+key):0;}
 const auto* d=GetNativeProjectileData(p);return d?EmbeddedProjectileModelKey(d->kind):0;}
bool NativeVisuals::SnowBall363Box(const Projectile* p,FusionAnimationBoxCollider303& out) const
{
 const auto* d=GetNativeProjectileData(p);if(!mImpl||!p||p->mDead||!d||d->kind!=101)return false;
 const auto found=mImpl->projectiles.find(101);if(found==mImpl->projectiles.end())return false;
 const auto& v=*found->second;return v.animation.TryGetBoxCollider303(61703437598541787LL,out,v.state,0,nullptr,-1,1,&v.options);
}
bool GetNativeSnowBall363Box(const Projectile* p,FusionAnimationBoxCollider303& out)
{const auto* c=GetNativeContext(p?p->mBoard:nullptr);return c&&c->visuals&&c->visuals->SnowBall363Box(p,out);}
bool NativeVisuals::SourceProjectileBoxById41(const Projectile* p,int64_t id,FusionAnimationBoxCollider303& out) const
{
 const auto*d=GetNativeProjectileData(p);if(!mImpl||!p||p->mDead||!d||!d->sourceRevision41)return false;
 const auto found=mImpl->projectiles.find(d->kind);if(found==mImpl->projectiles.end())return false;
 const auto&v=*found->second;if(!id)return false;auto options=v.options;
 if(SourceSquashDoomClass41(d->kind))options.rootScaleMultiplier=d->sourceProjectileScale41/.061242823f;else if(IsNativeSourceUltimateTorchConverted41(p))options.rootScaleMultiplier=d->sourceProjectileScale41/SourceUltimateTorchPrefabScale41(d->kind);
 if(SourceUltimateMelon914Bullet41(d->kind))options.rootScaleMultiplier=d->sourceProjectileScale41/((d->kind==159||d->kind==216)?.3f:.4f);
 options.nodeRotations.push_back({FindGeneratedLobber41Shape(d->kind)?FindGeneratedLobber41Shape(d->kind)->rotatingNode:d->kind==256?"Sprite":"",NativeSourceHamburger243ProjectileTuple41(*d)&&(d->kind==55||SourceHamburger243MelonPayload41(d->kind))?0.f:p->mRotation,true});
 const bool okay=v.animation.TryGetBoxCollider303(id,out,v.state,p->mProjectileAge*.01f,nullptr,-1,1,&options);
 if(okay&&(d->kind==182||SourceSquashDoomClass41(d->kind)||(NativeSourceHamburger243ProjectileTuple41(*d)||NativeSourceProjectilePhysicalMode41(*d))&&d->kind==28)&&d->sourceMovingWay41==15)out.enabled=false;
 if(okay&&!NativeSourceProjectileColliderRuntimeEnabled41(p))out.enabled=false;return okay;
}bool NativeVisuals::SourceProjectileBox41(const Projectile*p,FusionAnimationBoxCollider303&out)const
{
 const auto*d=GetNativeProjectileData(p);if(!mImpl||!d)return false;const auto found=mImpl->projectiles.find(d->kind);if(found==mImpl->projectiles.end())return false;const auto&v=*found->second;const auto ids=v.animation.RootBoxColliderIds303();const auto id=v.sourceBox41?v.sourceBox41:ids.size()==1?ids[0]:0;return SourceProjectileBoxById41(p,id,out);
}
bool NativeVisuals::SourceProjectileUniformRootScale41(const Projectile*p,float&out)const
{
 const auto*d=GetNativeProjectileData(p);if(!mImpl||!p||p->mDead||!d||!d->sourceRevision41||!p->mApp||p->mApp->mBoard!=p->mBoard||
  !NativeSourceDamage41WorldSupported(p->mBoard)||p->mBoard->mProjectiles.DataArrayTryToGet(p->mBoard->mProjectiles.DataArrayGetID(const_cast<Projectile*>(p)))!=p)return false;
 const auto visualKind=d->kind==0&&d->fireState?uint16_t(24+d->fireState):d->kind;const auto found=mImpl->projectiles.find(visualKind);if(found==mImpl->projectiles.end())return false;
 const auto&v=*found->second;auto options=v.options;if(SourceSquashDoomClass41(d->kind))options.rootScaleMultiplier=d->sourceProjectileScale41/.061242823f;else if(IsNativeSourceUltimateTorchConverted41(p))options.rootScaleMultiplier=d->sourceProjectileScale41/SourceUltimateTorchPrefabScale41(d->kind);
 else if(d->kind==3&&d->lastTorchId&&d->lastTorchToken)options.rootScaleMultiplier=.8f;
 std::array<float,6>matrix;if(!v.animation.TryGetNodeTransform("",matrix,v.state,p->mProjectileAge*.01f,nullptr,-1,1,&options))return false;
 const float x=std::hypot(matrix[0],matrix[1]),y=std::hypot(matrix[2],matrix[3]);if(!std::isfinite(x)||!std::isfinite(y)||x<=0||y<=0||std::abs(x-y)>1.e-5f*(std::max)(x,y)||matrix[0]*matrix[3]-matrix[1]*matrix[2]<=0)return false;
 // All finite FirePeas input root clips have no root curves; their admitted
 // runtime root writers are scalar multipliers. No nonuniform basis is averaged.
 out=x;return true;
}
bool GetNativeSourceProjectileUniformRootScale41(const Projectile*p,float&out)
{const auto*c=GetNativeContext(p?p->mBoard:nullptr);return c&&c->visuals&&c->visuals->SourceProjectileUniformRootScale41(p,out);}
bool NativeVisuals::SourceProjectileCircle41(const Projectile*p,float x,float y,float radius,bool&hit)const
{
 const auto*d=GetNativeProjectileData(p);if(!mImpl||!p||p->mDead||!d||!d->sourceRevision41)return false;const auto found=mImpl->projectiles.find(d->kind);if(found==mImpl->projectiles.end())return false;
 if(!NativeSourceProjectileColliderRuntimeEnabled41(p)){hit=false;return true;}
 if(const auto*circle=SourceBulletRootCircle41(d->kind)){
  const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
  const float dx=(p->mPosX+20-x)/px,dy=(p->mPosY+p->mPosZ+20-y)/py;
  hit=std::hypot(dx,dy)<=radius+NativeSourceBulletRootCircleRadius41(*d);return true;
 }
 if(found->second->nonBoxCollider41)return false;
 const auto ids=found->second->animation.RootBoxColliderIds303();bool pending=false;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
 // The source GetComponent<Bullet> is on the collider's own GameObject. An
 // actual source root with no Collider2D cannot enter this overlap query.
 for(auto id:ids){FusionAnimationBoxCollider303 box;if(!SourceProjectileBoxById41(p,id,box))return false;if(!box.enabled||!box.nodeActive)continue;std::array<MiasmaPoint41,4>poly;
  for(unsigned i=0;i<4;++i)poly[i]={(p->mPosX+20+box.corners[i][0]*px-x)/px,(p->mPosY+p->mPosZ+20-box.corners[i][1]*py-y)/py};bool touches=false;if(!TryMiasmaCirclePolygon41(0,0,radius,poly,touches))return false;pending|=touches;
 }hit=pending;return true;
}

bool GetNativeSourceProjectileBox41(const Projectile* p,FusionAnimationBoxCollider303& out)
{const auto*c=GetNativeContext(p?p->mBoard:nullptr);return c&&c->visuals&&c->visuals->SourceProjectileBox41(p,out);}
bool NativeSourceProjectileColliderRuntimeEnabled41(const Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);return p&&!p->mDead&&d&&d->sourceRevision41&&!SourceCannonBirthDisablesCollider41(d->kind)&&
  (!GetNativeStar269ProjectileState(p)||NativeStar269ProjectileColliderEnabled(p))&&!(d->kind==267&&d->sourcePeaPultReceiver267_41.active);
}
bool NativeVisuals::SourceProjectileBoxOverlap41(const Projectile*q,const FusionAnimationBoxCollider303&target,bool&hit)const
{
 hit=false;const auto*d=GetNativeProjectileData(q);if(!mImpl||!q||q->mDead||!d||!d->sourceRevision41)return false;
 const auto found=mImpl->projectiles.find(d->kind);if(found==mImpl->projectiles.end())return false;
 if(!target.enabled||!target.nodeActive||!NativeSourceProjectileColliderRuntimeEnabled41(q))return true;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(q->mBoard)),x=q->mPosX+20,y=q->mPosY+q->mPosZ+20;
 std::array<MiasmaPoint41,4>guard;for(unsigned i=0;i<4;++i)guard[i]={target.corners[i][0],target.corners[i][1]};
 if(SourceBulletRootCircle41(d->kind)){
  const float radius=NativeSourceBulletRootCircleRadius41(*d);if(radius<=0||!std::isfinite(radius))return false;
  for(auto&v:guard)v={(v.x-x)/px,(v.y-y)/py};return TryMiasmaCirclePolygon41(0,0,radius,guard,hit);
 }
 if(found->second->nonBoxCollider41)return false;
 for(auto id:found->second->animation.RootBoxColliderIds303()){FusionAnimationBoxCollider303 box;if(!SourceProjectileBoxById41(q,id,box))return false;if(!box.enabled||!box.nodeActive)continue;
  std::array<MiasmaPoint41,4>shot;for(unsigned i=0;i<4;++i)shot[i]={x+box.corners[i][0]*px,y-box.corners[i][1]*py};hit|=SourceMine41PolygonsTouch(guard,shot);
 }return true;
}
bool QueryNativeSourceProjectileBoxOverlap41(const Projectile*q,const FusionAnimationBoxCollider303&box,bool&hit)
{hit=false;const auto*c=GetNativeContext(q?q->mBoard:nullptr);return c&&c->visuals&&c->visuals->SourceProjectileBoxOverlap41(q,box,hit);}
bool NativeVisuals::SourceProjectilePlantOverlap41(const Projectile*q,const Plant*p,bool&hit)const
{
 hit=false;if(!q||!p||q->mBoard!=p->mBoard||q->mDead||p->mDead)return false;
 std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(p,boxes))return false;
 for(const auto&box:boxes){bool touches=false;if(!SourceProjectileBoxOverlap41(q,box,touches))return false;hit|=touches;}return true;
}
bool QueryNativeSourceProjectilePlantOverlap41(const Projectile*q,const Plant*p,bool&hit)
{hit=false;const auto*c=GetNativeContext(q?q->mBoard:nullptr);return c&&c->visuals&&c->visuals->SourceProjectilePlantOverlap41(q,p,hit);}
bool NativeVisuals::GetSourceProjectileNodePoint(const Projectile* p,const char* node,float& x,float& y) const
{
 if(GetNativeWorldRemainder269AuxState(p))return GetWorldRemainderNodePoint(p,node,x,y);
 const auto* d=GetNativeProjectileData(p);if(!mImpl||!d||!EmbeddedProjectileModelKey(d->kind)||!node||p->mDead)return false;
 const auto found=mImpl->projectiles.find(d->kind);if(found==mImpl->projectiles.end())return false;
 const auto& visual=*found->second;auto options=visual.options;
 if(d->sourceRevision41&&SourceUltimateMelon914Bullet41(d->kind))options.rootScaleMultiplier=d->sourceProjectileScale41/((d->kind==159||d->kind==216)?.3f:.4f);
 options.useBoardBasis=true;options.boardBasis={kFieldPixelsX,0,0,-float(GetNativeFusionPixelsY(p->mBoard))};
 options.nodeRotations.push_back({FindGeneratedLobber41Shape(d->kind)?FindGeneratedLobber41Shape(d->kind)->rotatingNode:d->kind==256?"Sprite":"",NativeSourceHamburger243ProjectileTuple41(*d)&&(d->kind==55||SourceHamburger243MelonPayload41(d->kind))?0.f:p->mRotation,true});float sx=0,sy=0;
 if(!visual.animation.TryGetNodeOffset(node,sx,sy,visual.state,0,nullptr,-1,1,&options))return false;
 const auto& basis=options.boardBasis;x=p->mPosX+20+basis[0]*sx+basis[2]*sy;
 y=p->mPosY+p->mPosZ+20+basis[1]*sx+basis[3]*sy;return std::isfinite(x)&&std::isfinite(y);
}
bool NativeVisuals::GetSourceProjectileNodeActivity(const Projectile* p,const char* node,bool& active) const
{
 if(GetNativeWorldRemainder269AuxState(p))return GetWorldRemainderNodeActivity(p,node,active);
 const auto* d=GetNativeProjectileData(p);if(!mImpl||!d||!EmbeddedProjectileModelKey(d->kind)||!node||p->mDead)return false;
 const auto found=mImpl->projectiles.find(d->kind);if(found==mImpl->projectiles.end())return false;
 return found->second->animation.TryGetNodeActivity(node,active,found->second->state,0);
}
bool GetNativeSourceProjectile269NodePoint(const Projectile* p,const char* node,float& x,float& y)
{const auto* c=GetNativeContext(p?p->mBoard:nullptr);return c&&c->visuals&&c->visuals->GetSourceProjectileNodePoint(p,node,x,y);}
bool GetNativeSourceProjectile269NodeActivity(const Projectile* p,const char* node,bool& active)
{const auto* c=GetNativeContext(p?p->mBoard:nullptr);return c&&c->visuals&&c->visuals->GetSourceProjectileNodeActivity(p,node,active);}

namespace
{
bool Source91Box(const Projectile* p,float& x,float& y,float& ux,float& uy,float& vx,float& vy)
{
 const auto* d=GetNativeProjectileData(p);
 if(!p||!d||d->kind!=91||!IsNativeFusionBoard(p->mBoard)||p->mDead||!std::isfinite(p->mRotation))return false;
 // Expanded CactusBullet_lour root BoxCollider2D; Awake does not change scale .5.
 const float px=kFieldPixelsX,py=float(GetNativeFusionPixelsY(p->mBoard));
 const float c=std::cos(p->mRotation),s=std::sin(p->mRotation);
 constexpr float ox=-.32343602f*.5f,oy=-.0125605315f*.5f;
 constexpr float hw=.80531013f*.25f,hh=.30916628f*.25f;
 x=p->mPosX+20+(c*ox-s*oy)*px;y=p->mPosY+p->mPosZ+20-(s*ox+c*oy)*py;
 ux=c*hw*px;uy=-s*hw*py;vx=-s*hh*px;vy=-c*hh*py;
 return std::isfinite(x)&&std::isfinite(y);
}
}
bool GetNativeWorldRemainder269Source91Rect(const Projectile* p,Sexy::Rect& out)
{
 float x,y,ux,uy,vx,vy;if(!Source91Box(p,x,y,ux,uy,vx,vy))return false;
 const float hx=std::abs(ux)+std::abs(vx),hy=std::abs(uy)+std::abs(vy);
 const int left=int(std::floor(x-hx)),top=int(std::floor(y-hy));
 out=Sexy::Rect(left,top,int(std::ceil(x+hx))-left,int(std::ceil(y+hy))-top);return true;
}
bool NativeWorldRemainder269Source91Touches(const Projectile* p,const Sexy::Rect& rect)
{
 float x,y,ux,uy,vx,vy;if(rect.mWidth<=0||rect.mHeight<=0||!Source91Box(p,x,y,ux,uy,vx,vy))return false;
 const float tx=rect.mX+rect.mWidth*.5f,ty=rect.mY+rect.mHeight*.5f;
 // The anisotropic Board projection makes a parallelogram: test native axes
 // and normals of both projected source edges, rather than a stock SPIKE box.
 const std::array<std::array<float,2>,4> axes={{{1,0},{0,1},{-uy,ux},{-vy,vx}}};
 for(const auto& axis:axes)
 {
  const float ax=axis[0],ay=axis[1];
  const float sourceRadius=std::abs(ax*ux+ay*uy)+std::abs(ax*vx+ay*vy);
  const float targetRadius=std::abs(ax)*rect.mWidth*.5f+std::abs(ay)*rect.mHeight*.5f;
  if(std::abs(ax*(tx-x)+ay*(ty-y))>sourceRadius+targetRadius)return false;
 }
 return true;
}

bool NativeVisuals::Ensure(std::span<const uint16_t> plantKinds, std::span<const uint16_t> projectileKinds, std::string& error)
{
    Perf377::Scope perf377(Perf377::Counter::ModelEnsure);
    const auto started = std::chrono::steady_clock::now();
    std::string stage;
    try
    {
        if (!mImpl || !mImpl->app) throw std::runtime_error("native Fusion visual index is unavailable");
        const auto needs = CollectVisualNeeds(plantKinds,projectileKinds);
        if(std::find(needs.plants.begin(),needs.plants.end(),219)!=needs.plants.end()&&FusionUsesSource41Plant(219)){if(!EnsureSourceCornerTip21941(error)||!LawnNet::NetSourceSound284Ready(mImpl->app,26))throw std::runtime_error(error.empty()?"Source219 item16/audio unavailable":error);}
        Impl pending;
        for (auto kind : needs.plants)
            if (const auto* package = PlantPackageFor(kind))
            {
                if (!mImpl->plants.contains(kind))
                {
                    stage = "plant kind="+std::to_string(kind)+": ";
                    pending.plants.emplace(kind,Impl::LoadPlant(mImpl->app,mImpl->root,*package));
                }
                if (!mImpl->portraits.contains(kind))
                {
                    stage = "portrait kind="+std::to_string(kind)+": ";
                    pending.portraits.emplace(kind,Impl::BakePortrait(mImpl->app,mImpl->root,*package));
                }
            }
        for (auto kind : needs.projectiles)
            if (const auto* package = ProjectilePackageFor(kind))
                if (!mImpl->projectiles.contains(kind))
                {
                    stage = "projectile kind="+std::to_string(kind)+": ";
                    pending.projectiles.emplace(kind,Impl::LoadProjectile(mImpl->app,mImpl->root,*package));
                }
        if(needs.plants.contains(937))
        {stage="Laser937 external ball: ";if(!EnsureLaser269(error))throw std::runtime_error(error);}
        for(auto kind:needs.plants)if(FusionUsesSource41Plant(kind))
        {
            uint16_t effect=0;
            if(!TryGetFusionFumeEffect41(kind,effect)&&kind!=1025)continue;
            if(kind==1025)effect=19;
            stage="source4.1 Fume effect: ";
            if(!EnsureNativeSourceEffect269(mImpl->app->mBoard,effect,&error))throw std::runtime_error(error);
            for(uint16_t sound:{0,1,2,58})
                if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))
                    throw std::runtime_error("source4.1 Fume sound unavailable sourceSound="+std::to_string(sound));
        }
        for(auto kind:needs.plants)if(FusionUsesSource41Plant(kind)&&FusionStandardShooter41Kind(kind))
        {
            for(unsigned draw=0;draw<2;++draw)
            {
                uint16_t sound=0;
                if(!TryGetFusionStandardShooter41Sound(kind,draw,sound)||
                   !LawnNet::NetSourceSound284Ready(mImpl->app,sound))
                    throw std::runtime_error("source4.1 shooter sound unavailable kind="+std::to_string(kind));
            }
        }
        for(auto kind:needs.plants)if(FusionUsesSource41Plant(kind)&&
            (kind==1319||kind==1320||kind==1321||kind==1322||kind==1412))
        {
            stage="source4.1 impact effect: ";
            if(!EnsureNativeSourceEffect269(mImpl->app->mBoard,kind==1412?44:116,&error))throw std::runtime_error(error);
        }
        for(auto kind:needs.plants)if(FusionUsesSource41Plant(kind))if(const auto* star=FindSourceStar41(kind))
        {
            const uint16_t effect=star->projectile==243?24:star->projectile==46?18:star->projectile==45?46:star->projectile==44?9045:star->projectile==43?9041:44;
            stage="source4.1 Star effect/audio: ";
            if(!(effect==18||effect==46?EnsureNativeOrdinary7Effect41(mImpl->app->mBoard,effect,&error):EnsureNativeSourceEffect269(mImpl->app->mBoard,effect,&error)))throw std::runtime_error(error);
            for(uint16_t sound:{0,1,2,3,4,12,13,14,15,43})if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("source4.1 Star sound unavailable");
        }
        for(auto kind:needs.plants)if(FusionUsesSource41Plant(kind)&&SourceBlover41Kind(kind))if(!LawnNet::NetSourceSound284Ready(mImpl->app,87))throw std::runtime_error("Source41 Blover sound87 unavailable");
        for(auto kind:needs.plants)if(FusionUsesSource41Plant(kind)&&SourceSniper41Kind(kind)){if(!EnsureNativeOrdinary7Effect41(mImpl->app->mBoard,0,&error)||!LawnNet::NetSourceSound284Ready(mImpl->app,40)||!LawnNet::NetSourceSound284Ready(mImpl->app,49))throw std::runtime_error("Source41 Sniper effect/audio unavailable");}
        for(auto kind:needs.plants)if(kind==1500&&FusionUsesSource41Plant(kind)){
            if(!PrepareNativeGeneratedLobber41(mImpl->app->mBoard,268))throw std::runtime_error("Source1500 own268 unavailable");
            for(uint16_t sound:{3,4,104,105})if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("Source1500 sound unavailable");
        }
        for(auto kind:needs.plants)if(FusionUsesSource41Plant(kind)&&SourceCactus4Kind41(kind)){
            for(uint16_t payload:kind==933?std::initializer_list<uint16_t>{100}:kind==1191?std::initializer_list<uint16_t>{102}:kind==1079?std::initializer_list<uint16_t>{38,106}:kind==1103?std::initializer_list<uint16_t>{47}:std::initializer_list<uint16_t>{37})
                if(!EnsureNativeProjectileVisuals(mImpl->app->mBoard,payload))throw std::runtime_error("Source Cactus projectile resource unavailable");
            for(uint16_t sound:{0,1,2,3,4,12,13,14,15,70,80,83})if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("Source Cactus sound unavailable");
        }
        for(auto kind:needs.plants)if(FusionUsesSource41Plant(kind)&&kind==243){
            for(uint16_t payload:{0,9,15,21,24,28,37,39,55,59,60,86,25,26,27})
                if(!EnsureNativeProjectileVisuals(mImpl->app->mBoard,payload))throw std::runtime_error("source243 complete projectile closure unavailable");
            for(uint16_t sound:{0,1,2,3,4,12,13,14,15,59,60,61,70,100,104,105})
                if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("source243 sound unavailable");
        }
        for(auto kind:needs.plants)if(FusionUsesSource41Plant(kind)&&(SourceShooterTail5Kind41(kind)||kind==312||kind==979)){
            if(kind==979&&!EnsureNativeWorldRemainder269Assets(mImpl->app->mBoard,NativeWorldRemainder269Family::FlyingDragon979_41,0))throw std::runtime_error("source979 FlyingDragon resource unavailable");
            const std::initializer_list<uint16_t> sounds=SourceShield43Family41(kind)?std::initializer_list<uint16_t>{64}:kind==1420?std::initializer_list<uint16_t>{87}:
                kind==979?std::initializer_list<uint16_t>{0,1,2,3,4,40,42,61}:std::initializer_list<uint16_t>{3,4,40,59,60,156};
            for(uint16_t sound:sounds)if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("Source shooter tail resource unavailable");
        }
        for(auto kind:needs.plants)if(FusionUsesSource41Plant(kind)&&SourceDirectShooterTail8Kind41(kind)){
            for(uint16_t sound:kind==1175?std::initializer_list<uint16_t>{24,57}:std::initializer_list<uint16_t>{0,1,2,3,4,12,13,14,15})
                if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("Source1175/1347 sound unavailable");
        }
        for(auto kind:needs.plants)if(FusionUsesSource41Plant(kind)&&FindSourceSniperLeaves41Profile(kind)){
            stage="source4.1 Sniper leaves: ";
            if(kind==946){
                if(!EnsureNativePlantVisuals(mImpl->app->mBoard,949,&error)||!EnsureNativePlantVisuals(mImpl->app->mBoard,982,&error))throw std::runtime_error(error);
                for(uint16_t sound:{0,1,2,40,95,135})if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("Source946 resource unavailable");
            }
            if(kind==309){
                if(!EnsureNativeProjectileVisuals(mImpl->app->mBoard,240)||!EnsureNativePlantVisuals(mImpl->app->mBoard,255,&error))throw std::runtime_error(error);
                for(uint16_t sound:{3,4,40,49,53,54,55})if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("Source309 resource unavailable");
            }
            if(!LawnNet::NetSourceSound284Ready(mImpl->app,140)||!LawnNet::NetSourceSound284Ready(mImpl->app,40)||
               (kind==1272&&!EnsureNativeSourceNuclearDoom41(mImpl->app->mBoard,1)))throw std::runtime_error("Source41 Sniper leaves resource unavailable");
        }
        for(auto kind:needs.plants)if(FusionUsesSource41Plant(kind)&&kind==1487){if(!EnsureBigSpike1487(error))throw std::runtime_error(error);}
        for(auto kind:needs.plants)if(FusionUsesSource41Plant(kind)&&kind==1364){
            std::string seedError;
            if(!EnsureWorldRemainderAux(NativeWorldRemainder269Family::PotatoSeed41,0,seedError))throw std::runtime_error("Source PotatoSeed resource unavailable: "+seedError);
            for(uint16_t sound:{uint16_t(47),uint16_t(48)})if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("Source Potathisom sound unavailable");
        }
        for(auto kind:needs.plants)if(FusionUsesSource41Plant(kind)&&SourceGrave41Kind(kind))
            if(!LawnNet::NetSourceSound284Ready(mImpl->app,132))throw std::runtime_error("Source Gravebuster sound unavailable");
        for(auto kind:needs.plants)if(FusionUsesSource41Plant(kind)&&kind==1007)
            for(uint16_t sound:{uint16_t(3),uint16_t(4),uint16_t(47),uint16_t(48)})if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("Source PeaMine sound unavailable");
        for(auto kind:needs.plants)if(FusionUsesSource41Plant(kind)&&SourceSeaMine41Kind(kind))
            if(!LawnNet::NetSourceSound284Ready(mImpl->app,56))throw std::runtime_error("Source SeaMine growth sound unavailable");
        for(auto kind:needs.plants)if(FusionUsesSource41Plant(kind)&&SourceTumble41Kind(kind)){
            stage="source4.1 Tumble: ";
            for(uint16_t effect:{24,32,166})if(!EnsureNativeSourceEffect269(mImpl->app->mBoard,effect,&error))throw std::runtime_error(error);
            for(uint16_t sound:{0,1,2})if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("Source41 Tumble sound unavailable");
        }
        if(needs.plants.contains(4000)&&FusionUsesSource41Plant(4000))for(uint16_t sound:{129,130})if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("Source Legion sound unavailable");
        if((needs.plants.contains(1342)&&FusionUsesSource41Plant(1342))||(needs.plants.contains(966)&&FusionUsesSource41Plant(966)))
            if(!LawnNet::NetSourceSound284Ready(mImpl->app,145))throw std::runtime_error("Source CabbageCannon sound unavailable");
        if(needs.plants.contains(1409)&&FusionUsesSource41Plant(1409)){
            if(!EnsureProjectile(101,error)||!EnsureProjectile(224,error)||!LawnNet::NetSourceSound284Ready(mImpl->app,3)||!LawnNet::NetSourceSound284Ready(mImpl->app,4))throw std::runtime_error("Source ThornsAloes resources unavailable");
        }
        if(needs.plants.contains(926)&&FusionUsesSource41Plant(926)){
            if(!EnsureWorldRemainderAux(NativeWorldRemainder269Family::CattailLourFly41,0,error)||!EnsureNativeProjectileVisuals(mImpl->app->mBoard,91,&error))throw std::runtime_error(error);
        }
        if(needs.plants.contains(973)&&FusionUsesSource41Plant(973)){
            if(!LawnNet::NetSourceSound284Ready(mImpl->app,127)||!LawnNet::NetSourceSound284Ready(mImpl->app,128))throw std::runtime_error("Source973 prism sound unavailable");
        }
        if(needs.plants.contains(941)||needs.plants.contains(5003)||needs.plants.contains(1050)||needs.plants.contains(1066)){
            for(uint16_t sound:{uint16_t(3),uint16_t(4),uint16_t(24),uint16_t(62)})if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("Source Kelp sound unavailable");
            if((needs.plants.contains(941)||needs.plants.contains(5003))&&!EnsureNativeProjectileVisuals(mImpl->app->mBoard,115,&error))throw std::runtime_error(error);
            if(needs.plants.contains(5003)&&(!EnsureNativeSourceZombieVisuals(mImpl->app->mBoard,22,&error)||!EnsureNativeNpc41Effect(mImpl->app->mBoard,11,&error)))throw std::runtime_error("Source PresentKelp NPC22 binding unavailable");
        }
        if(needs.plants.contains(950)&&FusionUsesSource41Plant(950)){
            if(!EnsureNativePlantVisuals(mImpl->app->mBoard,936,&error))throw std::runtime_error("Source SolarPad card936 resource unavailable");
        }
        if(needs.plants.contains(934)||needs.plants.contains(955)||needs.plants.contains(302)){
            for(uint8_t type=0;type<3;++type)if(!EnsureNativeWorldRemainder269Assets(mImpl->app->mBoard,NativeWorldRemainder269Family::SolarLunar41,type))throw std::runtime_error("Source Solar/Lunar AUX unavailable");
            for(uint16_t sound:{uint16_t(3),uint16_t(4),uint16_t(66),uint16_t(95)})if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("Source Solar/Lunar audio unavailable");
        }
        if(needs.projectiles.contains(166)){
            if(!EnsureNativeWorldRemainder269Assets(mImpl->app->mBoard,NativeWorldRemainder269Family::CannonExplodeSplat41,0)||!EnsureNativeSourceEffect269(mImpl->app->mBoard,59,&error))throw std::runtime_error("Source166 PopCorn resource unavailable");
            for(uint16_t sound:{uint16_t(0),uint16_t(1),uint16_t(2),uint16_t(40),uint16_t(41),uint16_t(107),uint16_t(108)})if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("Source953 audio unavailable");
        }
        if(needs.projectiles.contains(177))
        {stage="source177 impact/Miasma: ";if(!EnsureNativeSourceEffect269(mImpl->app->mBoard,57,&error)||!EnsureNativeMiasma41Presentation(mImpl->app->mBoard))throw std::runtime_error(error.empty()?"source177 Miasma resource unavailable":error);}
        if(needs.plants.contains(1329)&&FusionUsesSource41Plant(1329))
        {stage="source1329 impact/Miasma2: ";if(!EnsureNativeSourceEffect269(mImpl->app->mBoard,57,&error)||!EnsureNativeMiasma41Presentation(mImpl->app->mBoard,true))throw std::runtime_error(error.empty()?"source1329 Miasma2 resource unavailable":error);}
        if(needs.plants.contains(40)&&FusionUsesSource41Plant(40))
        {stage="source40 snow burst: ";if(!EnsureNativeSourceEffect269(mImpl->app->mBoard,85,&error)||!LawnNet::NetSourceSound284Ready(mImpl->app,3)||!LawnNet::NetSourceSound284Ready(mImpl->app,4))throw std::runtime_error(error.empty()?"source40 effect/audio unavailable":error);}
        if(needs.plants.contains(1384)&&FusionUsesSource41Plant(1384)&&!LawnNet::NetSourceSound284Ready(mImpl->app,39))throw std::runtime_error("source1384 trigger sound unavailable");
        if(needs.plants.contains(1374)&&FusionUsesSource41Plant(1374)&&(!LawnNet::NetSourceSound284Ready(mImpl->app,74)||!LawnNet::NetSourceSound284Ready(mImpl->app,75)))throw std::runtime_error("source1374 landing sound unavailable");
        for(auto kind:needs.plants)if(FusionUsesSource41Plant(kind)&&SourceLichen41Kind(kind))
        {for(uint16_t sound:{0,1,2})if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("source Lichen sound unavailable");}
        if(needs.plants.contains(957)&&FusionUsesSource41Plant(957))
        {if(!EnsureNativeWorldRemainder269Assets(mImpl->app->mBoard,NativeWorldRemainder269Family::WinterCloud41,0))throw std::runtime_error("source957 cloud/rain resource unavailable");for(uint16_t sound:{0,1,2,3,4,104,105})if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("source957 projectile sound unavailable");}
        if(needs.plants.contains(960)&&FusionUsesSource41Plant(960)){
            for(uint8_t type=0;type<4;++type)if(!EnsureNativeWorldRemainder269Assets(mImpl->app->mBoard,NativeWorldRemainder269Family::Tentacle960_41,type))throw std::runtime_error("source960 Tentacle resources unavailable");
            if(!EnsureNativeProjectileVisuals(mImpl->app->mBoard,182)||!EnsureNativeSourceZombieVisuals(mImpl->app->mBoard,237)||!EnsureNativeSourceNuclearDoom41(mImpl->app->mBoard,1))throw std::runtime_error("source960 child resources unavailable");
            for(uint16_t sound:{24,57,62,75})if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("source960 sound unavailable");}
        if(needs.plants.contains(981)&&FusionUsesSource41Plant(981))
        {if(!EnsureNativeWorldRemainder269AuxVisual(mImpl->app->mBoard,NativeWorldRemainder269Family::ConnectPortal41,0)||!EnsureNativeWorldRemainder269AuxVisual(mImpl->app->mBoard,NativeWorldRemainder269Family::ConnectPortal41,1))throw std::runtime_error("source981 portal resource unavailable");for(uint16_t sound:{0,1,2,95})if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("source981 portal sound unavailable");}
        if(needs.plants.contains(1208)&&FusionUsesSource41Plant(1208))
        {for(uint16_t sound:{0,1,2,3,4,12,13,14,15})if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("source1208 portal shot sound unavailable");}
        if(needs.plants.contains(1355)&&FusionUsesSource41Plant(1355))
        {stage="source1355 death explosion: ";if(!EnsureNativeSourceEffect269(mImpl->app->mBoard,105,&error)||!LawnNet::NetSourceSound284Ready(mImpl->app,70))throw std::runtime_error(error.empty()?"source1355 effect/audio unavailable":error);}
        if((needs.plants.contains(1451)&&FusionUsesSource41Plant(1451))||(needs.plants.contains(1330)&&FusionUsesSource41Plant(1330))||(needs.plants.contains(1331)&&FusionUsesSource41Plant(1331)))
        {if(!EnsureSourceTimeBomb41(error)||!EnsureNativeSourceEffect269(mImpl->app->mBoard,127,&error)||!LawnNet::NetSourceSound284Ready(mImpl->app,40))throw std::runtime_error(error.empty()?"source TimeBomb resources unavailable":error);}
        if(needs.plants.contains(305)&&FusionUsesSource41Plant(305))
        {stage="source305 summon closure: ";const uint16_t choices[]={212,223,220};if(!EnsureNativeSourceZombieClosure280(mImpl->app->mBoard,choices,&error)||!LawnNet::NetSourceSound284Ready(mImpl->app,41))throw std::runtime_error(error.empty()?"source305 summon resource unavailable":error);}
        if(needs.plants.contains(300)&&FusionUsesSource41Plant(300)){stage="source BigSword300: ";if(!EnsureNativeWorldRemainder269AuxVisual(mImpl->app->mBoard,NativeWorldRemainder269Family::BigSword300_41,0,&error))throw std::runtime_error(error);}
        if(needs.plants.contains(909)&&FusionUsesSource41Plant(909)){stage="source UltimateStar909 meteorite: ";if(!EnsureNativeWorldRemainder269AuxVisual(mImpl->app->mBoard,NativeWorldRemainder269Family::Meteorite,2,&error))throw std::runtime_error(error);}
        for(auto kind:needs.plants)if(FusionUsesSource41Plant(kind)&&(kind==364||kind==1277))
        {stage="source DoomStar6: ";if(!EnsureNativeWorldRemainder269Assets(mImpl->app->mBoard,NativeWorldRemainder269Family::Meteorite,6)||!EnsureNativeNpc41Effect(mImpl->app->mBoard,11,&error)||!LawnNet::NetSourceSound284Ready(mImpl->app,95)||!LawnNet::NetSourceSound284Ready(mImpl->app,41))throw std::runtime_error(error.empty()?"source DoomStar6 resources unavailable":error);}
        if(needs.plants.contains(1478)&&FusionUsesSource41Plant(1478))
        {for(uint16_t sound:{0,1,2,12,13,14,15,40})if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("source1478 spike sound unavailable");}
        for(auto kind:needs.plants)if(FusionUsesSource41Plant(kind))
        {
            uint16_t source=0;
            if(TryGetNativeOrdinary7PlantEffect41(kind,source))
            {
                stage="source4.1 Ordinary7 plant effect: ";
                if(!EnsureNativeOrdinary7PlantEffects41(mImpl->app->mBoard,kind,&error))throw std::runtime_error(error);
            }
        }
        for(auto kind:needs.projectiles)
        {
            uint16_t source=0;bool emitted=false;
            if(kind==0){
                stage="source pea impact effect/audio: ";
                if(!EnsureNativeSourceEffect269(mImpl->app->mBoard,0,&error))throw std::runtime_error(error);
                for(uint16_t sound:{0,1,2,12,13,14,15})if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("source pea impact sound unavailable");
            }
            if((kind==98||kind==99)&&FusionUsesSource41Plant(932))
                for(uint16_t sound:{0,1,2,12,13,14,15})if(!LawnNet::NetSourceSound284Ready(mImpl->app,sound))throw std::runtime_error("Source coin impact sound unavailable");
            if(kind==9)
            {stage="source9 impact effect/audio: ";if(!PrepareNativeSourcePuff41Resources(mImpl->app->mBoard))throw std::runtime_error("source9 exact impact dependencies unavailable");}
            if(FindGeneratedLobber41(kind))
            {
                stage="source4.1 generated Lobber effect/audio: ";
                if(!EnsureNativeGeneratedLobber41Effects(mImpl->app->mBoard,kind)||
                   !PrepareGeneratedLobber41Sounds(kind,[&](uint16_t id){
                       if(LawnNet::NetSourceSound284Ready(mImpl->app,id))return true;
                       error="source4.1 Lobber sound unavailable kind="+std::to_string(kind)+" sourceSound="+std::to_string(id);
                       return false;}))
                    throw std::runtime_error(error.empty()?"source4.1 Lobber sound unavailable":error);
            }
            if(TryGetNativeOrdinary7ProjectileEffect41(kind,source,emitted))
            {
                stage="source4.1 Ordinary7 projectile effect: ";
                if(!EnsureNativeOrdinary7ProjectileEffects41(mImpl->app->mBoard,kind,&error))throw std::runtime_error(error);
            }
        }
        const bool changed = !pending.plants.empty() || !pending.projectiles.empty() || !pending.portraits.empty();
        // All objects and map nodes are allocated and validated before these
        // integer-key merges. No partial dependency bundle is published on error.
        mImpl->plants.merge(pending.plants);
        mImpl->projectiles.merge(pending.projectiles);
        mImpl->portraits.merge(pending.portraits);
        if (changed) TraceVisualResidency(mImpl->app,mImpl->plants.size(),mImpl->projectiles.size(),mImpl->portraits.size());
        try
        {
            for (auto kind : plantKinds)
                if (changed || (mImpl->prewarmReady.contains(kind) && mImpl->prewarmReported.insert(kind).second))
                    LawnNet::NetTrace("Fusion native visual admission kind=%u prepared=%d cold=%d ms=%.3f",kind,
                        mImpl->prewarmReady.contains(kind)?1:0,changed?1:0,
                        std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-started).count());
        }
        catch (...) { /* Diagnostics cannot veto the validated resource commit. */ }
        error.clear();
        return true;
    }
    catch (const std::exception& exception)
    { if (mImpl && mImpl->app) mImpl->app->CleanSharedImages(); error = stage+exception.what(); return false; }
}
bool NativeVisuals::EnsurePlant(uint16_t kind, std::string& error)
{ return Ensure(std::span<const uint16_t>(&kind,1),{},error); }
bool NativeVisuals::EnsureProjectile(uint16_t kind, std::string& error)
{ return Ensure({},std::span<const uint16_t>(&kind,1),error); }
bool NativeVisuals::EnsurePortrait(uint16_t kind, std::string& error)
{
    try
    {
        if (!mImpl || !mImpl->app) throw std::runtime_error("native Fusion visual index is unavailable");
        const auto* package = PlantPackageFor(kind);
        if (!package)
        {
            if (!NativePlantArtwork(kind) || GetNativeSeedForPlant(kind) == SEED_NONE)
                throw std::runtime_error("unregistered native Fusion portrait kind="+std::to_string(kind));
        }
        else if (!mImpl->portraits.contains(kind))
            mImpl->portraits.emplace(kind,Impl::BakePortrait(mImpl->app,mImpl->root,*package));
        error.clear();return true;
    }
    catch (const std::exception& exception)
    { if (mImpl && mImpl->app) mImpl->app->CleanSharedImages(); error = exception.what(); return false; }
}
void NativeVisuals::UpdatePrewarm(Board* board)
{
    if (!mImpl || !board || board->mApp != mImpl->app) return;
    const auto* context = GetNativeContext(board);
    if (!context) return;
    // The texture weak-index lock does not authorize worker-thread app/image operations.
    if (GetCurrentThreadId() != mImpl->resourceThread)
    {
        if (!mImpl->prewarmThreadReported)
            LawnNet::NetTrace("Fusion native visual prewarm skipped: resource thread differs");
        mImpl->prewarmThreadReported = true;
        return;
    }
    // Network/simulation catch-up may call this several times before the next draw.
    if (mImpl->prewarmLastDraw == board->mApp->mDrawCount) return;
    mImpl->prewarmLastDraw = board->mApp->mDrawCount;
    PrepareSourcePlantImages41(board); // Actual referenced images, independent of speculative prewarm jobs.
    try
    {
        std::set<uint16_t> bank,live;
        const auto addBank = [&](uint16_t kind)
        { if (kind != kFusionNoPlant && GetNativeSeedForPlant(kind) != SEED_NONE) bank.insert(kind); };
        for (const auto& packet : context->selection.State().packets)
            if (!packet.mysteryPending) addBank(packet.kind);
        for (const auto& item : context->packets) addBank(item.second.kind);
        for (const auto& item : context->plants)
            if (auto* plant = board->mPlants.DataArrayTryToGet(item.first))
                if (!plant->mDead && plant->IsOnBoard()) live.insert(item.second.kind);
        if (!mImpl->prewarmPlanned || bank != mImpl->prewarmBank || live != mImpl->prewarmLive)
        {
            mImpl->prewarmPlanned = true;
            mImpl->prewarmBank = bank; mImpl->prewarmLive = live;
            mImpl->prewarmPlants.clear(); mImpl->prewarmProjectiles.clear();
            mImpl->prewarmCandidates.clear(); mImpl->prewarmJobs.clear();
            mImpl->prewarmReady.clear(); mImpl->prewarmNext = 0; mImpl->prewarmMemoryReported = false;
            std::vector<uint16_t> candidates(bank.begin(),bank.end());
            std::set<uint16_t> added = bank;
            size_t results = 0;
            // Direction matters. Only selected donors are available; do not expand a catalog-wide closure.
            for (const auto* existingKinds : {&live,&bank})
                for (size_t i = 0; i < GetFusionRecipeCount() && results < 24; ++i)
                {
                    const auto& recipe = GetFusionRecipes()[i];
                    if (!existingKinds->contains(recipe.existing) || !bank.contains(recipe.used) ||
                        GetNativeSeedForPlant(recipe.result) == SEED_NONE || !added.insert(recipe.result).second) continue;
                    candidates.push_back(recipe.result); ++results;
                }
            std::set<std::pair<uint8_t,uint16_t>> jobs;
            const auto addJob = [&](uint8_t type,uint16_t kind)
            { if (jobs.emplace(type,kind).second) mImpl->prewarmJobs.emplace_back(type,kind); };
            for (auto kind : candidates)
            {
                try
                {
                    auto needs = CollectVisualNeeds(std::span<const uint16_t>(&kind,1),{});
                    mImpl->prewarmPlants.insert(needs.plants.begin(),needs.plants.end());
                    mImpl->prewarmProjectiles.insert(needs.projectiles.begin(),needs.projectiles.end());
                    for (auto child : needs.plants) addJob(0,child);
                    for (auto shot : needs.projectiles) addJob(2,shot);
                    for (auto child : needs.plants) addJob(1,child);
                    if (needs.plants.contains(937)) addJob(3,937);
                    mImpl->prewarmCandidates.emplace_back(kind,std::move(needs));
                }
                catch (const std::exception& exception)
                { LawnNet::NetTrace("Fusion native visual prewarm candidate kind=%u skipped error=%s",kind,exception.what()); }
            }
            LawnNet::NetTrace("Fusion native visual prewarm plan selected=%zu live=%zu candidates=%zu jobs=%zu recipeLimit=24",
                bank.size(),live.size(),mImpl->prewarmCandidates.size(),mImpl->prewarmJobs.size());
        }
        // Never introduce a speculative disk/decode stall during active combat.
        const bool mayLoad = board->mApp->mGameScene == SCENE_LEVEL_INTRO ||
            context->selection.State().phase == FusionBankPhase::Intro || board->mPaused;
        while (mImpl->prewarmNext < mImpl->prewarmJobs.size())
        {
            const auto job = mImpl->prewarmJobs[mImpl->prewarmNext];
            if (mImpl->PrewarmResourceReady(job)) { ++mImpl->prewarmNext; continue; }
            if (!mayLoad) break;
            const auto resident = FusionAnimation::GetTextureCacheStats(mImpl->app).retainedRgbaBytes;
            if (resident >= 192ULL*1024*1024)
            {
                if (!mImpl->prewarmMemoryReported)
                    LawnNet::NetTrace("Fusion native visual prewarm deferred residentRgbaBytes=%llu limit=201326592",
                        static_cast<unsigned long long>(resident));
                mImpl->prewarmMemoryReported = true;
                break;
            }
            ++mImpl->prewarmNext;
            const auto started = std::chrono::steady_clock::now();
            std::string failure;
            try
            {
                switch (job.first)
                {
                case 0: mImpl->plants.emplace(job.second,Impl::LoadPlant(mImpl->app,mImpl->root,*PlantPackageFor(job.second))); break;
                case 1: mImpl->portraits.emplace(job.second,Impl::BakePortrait(mImpl->app,mImpl->root,*PlantPackageFor(job.second))); break;
                case 2: mImpl->projectiles.emplace(job.second,Impl::LoadProjectile(mImpl->app,mImpl->root,*ProjectilePackageFor(job.second))); break;
                case 3: if (!EnsureLaser269(failure)) throw std::runtime_error(failure); break;
                }
            }
            catch (const std::exception& exception)
            {
                failure = exception.what();
                mImpl->app->CleanSharedImages();
            }
            LawnNet::NetTrace("Fusion native visual prewarm resource type=%u kind=%u ok=%d ms=%.3f error=%s",job.first,job.second,
                failure.empty()?1:0,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-started).count(),failure.c_str());
            break; // A whole validated resource is indivisible; no second object in this frame.
        }
        for (const auto& candidate : mImpl->prewarmCandidates)
        {
            if (mImpl->prewarmReady.contains(candidate.first)) continue;
            bool ready = true;
            for (auto kind : candidate.second.plants)
                ready = ready && mImpl->PrewarmResourceReady({0,kind}) && mImpl->PrewarmResourceReady({1,kind});
            for (auto kind : candidate.second.projectiles) ready = ready && mImpl->PrewarmResourceReady({2,kind});
            if (candidate.second.plants.contains(937)) ready = ready && bool(mImpl->laserBall269);
            if (!ready) continue;
            mImpl->prewarmReady.insert(candidate.first);
            LawnNet::NetTrace("Fusion native visual prewarm ready kind=%u plantModels=%zu projectileModels=%zu",
                candidate.first,candidate.second.plants.size(),candidate.second.projectiles.size());
        }
    }
    catch (const std::exception& exception)
    { LawnNet::NetTrace("Fusion native visual prewarm deferred error=%s",exception.what()); }
}

void NativeVisuals::ReleaseUnused(Board* board)
{
    if (!mImpl || !board) return;
    const auto* context = GetNativeContext(board);
    if (!context) return;
    try
    {
        std::vector<uint16_t> plants,projectiles;
        for (const auto& item : context->plants)
            if (board->mPlants.DataArrayTryToGet(item.first)) plants.push_back(item.second.kind);
        for (const auto& item : context->projectiles)
            if (board->mProjectiles.DataArrayTryToGet(item.first)) projectiles.push_back(item.second.kind);
        for(const auto& item:context->rollingPlants269)if(board->mPlants.DataArrayTryToGet(item.first))plants.push_back(item.second.factoryKind);
        for(const auto& item:context->droppedCards269)if(board->mCoins.DataArrayTryToGet(item.first))plants.push_back(item.second.kind);
        // Selected cards can become cursor previews without another world
        // allocation. Keep the same bank demand that admission preloads.
        for (const auto& item : context->packets)
            if (item.second.kind != kFusionNoPlant) plants.push_back(item.second.kind);
        for(const auto&[uid,s]:context->worldRemainder269Aux)if(board->mProjectiles.DataArrayTryToGet(uid)){const auto*frozen=s.family==NativeWorldRemainder269Family::MagnetSquashNutVisual5008_41?&s.magnetNutVisual5008_41.frozen:s.family==NativeWorldRemainder269Family::UmbrellaSquashProjectile1495_41?&s.umbrellaSquash1495_41.frozen:nullptr;if(frozen)for(const auto&l:frozen->layers)projectiles.push_back(l.modelKind);}
        auto needs = CollectVisualNeeds(plants,projectiles);
        needs.plants.insert(mImpl->prewarmPlants.begin(),mImpl->prewarmPlants.end());
        needs.projectiles.insert(mImpl->prewarmProjectiles.begin(),mImpl->prewarmProjectiles.end());
        std::set<uint16_t> portraits = needs.plants;
        for (const auto& package : plantPackages) if (IsNativeBasePlantKind(package.kind)) portraits.insert(package.kind);
        for (const auto& item : context->packets)
            if (item.second.kind != kFusionNoPlant) portraits.insert(item.second.kind);
        bool changed = false;
        for (auto it = mImpl->plants.begin(); it != mImpl->plants.end();)
            if (!needs.plants.contains(it->first)&&!mImpl->capturePins314.contains(it->first)) { it = mImpl->plants.erase(it); changed = true; } else ++it;
        for (auto it = mImpl->projectiles.begin(); it != mImpl->projectiles.end();)
            if (!needs.projectiles.contains(it->first)) { it = mImpl->projectiles.erase(it); changed = true; } else ++it;
        for (auto it = mImpl->portraits.begin(); it != mImpl->portraits.end();)
            if (!portraits.contains(it->first)) { it = mImpl->portraits.erase(it); changed = true; } else ++it;
        for(auto it=mImpl->attachedClocks.begin();it!=mImpl->attachedClocks.end();)
            if(!board->mProjectiles.DataArrayTryToGet(it->first))it=mImpl->attachedClocks.erase(it);else ++it;
        for(auto it=mImpl->grabAnchors.begin();it!=mImpl->grabAnchors.end();)
            if(!board->mPlants.DataArrayTryToGet(it->first))it=mImpl->grabAnchors.erase(it);else ++it;
        if (changed)
        {
            mImpl->app->CleanSharedImages();
            TraceVisualResidency(mImpl->app,mImpl->plants.size(),mImpl->projectiles.size(),mImpl->portraits.size());
        }
    }
    catch (const std::exception& exception)
    { LawnNet::NetTrace("Fusion native visual release retained resources error=%s",exception.what()); }
}

bool NativeVisuals::Impl::BuildPlantPose(Plant* plant,const PlantVisual& visual,PlantPose& out)
{
    const auto* data=GetNativePlantData(plant);
    if(!data||!std::isfinite(data->idleSeconds)||!std::isfinite(data->shootSeconds))return false;
    const auto* options = &visual.options;
    if (data->kind == kNutShooter) options = &visual.damageOptions[FusionNutShooterDamageStage(plant->mPlantHealth)];
    else if (data->kind == kSunNut || data->kind == kCherryNut || data->kind == kPotatoNut)
        options = &visual.damageOptions[FusionSunNutStage(plant->mPlantHealth)];
    else if ((data->kind == 1012 || (FindFusionStrongChomperProfile(data->kind)&&!(data->kind==951&&FusionUsesSource41Plant(951)))) && data->damageStage <= 2)
        options = &visual.damageOptions[data->damageStage];
    else if ((FusionDefenderHasDamageStages(data->kind) || data->kind == 29) && data->damageStage <= 2)
        options = &visual.damageOptions[data->damageStage];
    const char* baseState = visual.baseState.c_str();
    const char* actionState = visual.actionState.c_str();
    float baseSeconds = data->idleSeconds, actionSeconds = data->shootSeconds;
    if (const auto* profile = GetNativeLobberTimingProfile(plant)) actionState = profile->visualState;
    if (GetNativeChomperVisualPose(plant,baseState,baseSeconds))
    {
        actionState = nullptr;
        actionSeconds = -1.0f;
    }
    GetNativeShooterBatchBaseVisualPose(plant,baseState,baseSeconds);
    if(GetNativeEconomyVisualPose(plant,baseState,baseSeconds))
    {actionState=nullptr;actionSeconds=-1.0f;}
    const char* batchState = nullptr; float batchSeconds = 0.0f;
    if (GetNativeSourceSpruce41Pose(plant,batchState,batchSeconds) ||
        GetNativeReactive41VisualPose(plant,batchState,batchSeconds) ||
        GetNativeSeaLantern267VisualPose(plant,batchState,batchSeconds) ||
        GetNativeUmbrellaBatchVisualPose(plant,batchState,batchSeconds) ||
        GetNativeAction267VisualPose(plant,batchState,batchSeconds) ||
        GetNativeAction266VisualPose(plant,batchState,batchSeconds) ||
        GetNativeShooterBatchVisualPose(plant,batchState,batchSeconds) ||
        GetNativeFireActionVisualPose(plant,batchState,batchSeconds) ||
        GetNativeBatchVisualPose(plant,batchState,batchSeconds) || GetNativeRecipientVisualPose(plant,batchState,batchSeconds))
    {
        if (visual.baseState == batchState)
        {
            baseState = batchState; baseSeconds = batchSeconds;
            actionState = nullptr; actionSeconds = -1.0f;
        }
        else { actionState = batchState; actionSeconds = batchSeconds; }
    }
    if(GetNativeLastPlants269VisualPose(plant,batchState,batchSeconds)||GetNativeMorePlants269VisualPose(plant,batchState,batchSeconds)||GetNativeMore269SquashVisualPose(plant,batchState,batchSeconds)||GetNativeRemainingLeaves269VisualPose(plant,batchState,batchSeconds)||GetNativeRemaining269VisualPose(plant,batchState,batchSeconds)||GetNativeRollingActor269VisualPose(plant,batchState,batchSeconds)||
        GetNativeSummonPlants269VisualPose(plant,batchState,batchSeconds)||GetNativeWorld269VisualPose(plant,batchState,batchSeconds)||
        GetNativeEquipmentPlantVisualPose(plant,batchState,batchSeconds)||
        GetNativeWater268VisualPose(plant,batchState,batchSeconds)||
        GetNativeCannon268VisualPose(plant,batchState,batchSeconds)||
        GetNativeChomper268VisualPose(plant,batchState,batchSeconds)||
        GetNativeDoom269VisualPose(plant,batchState,batchSeconds))
    {baseState=batchState;baseSeconds=batchSeconds;actionState=nullptr;actionSeconds=-1;}
    // Ghosts adopt the source pose clock, not the unsent carrier countdown.
    if(data->kind==1077&&data->batchMode&&data->shootSeconds>=0)
    {baseState=data->batchMode==1?"grow1":"grow2";baseSeconds=data->shootSeconds;actionState=nullptr;actionSeconds=-1;}
    if(data->kind==1007&&actionState&&std::string(actionState)=="shoot")
        baseState=plant->mState==STATE_NOTREADY?"idle":plant->mState==STATE_POTATO_RISING?"rise":"armed";
    if(data->kind==927&&!FusionUsesSource41Plant(927))
    {
        baseState=data->batchMode==0?"Kaiji":"idle2";
        baseSeconds=data->batchMode==0?data->shootSeconds:data->idleSeconds;
        if(data->batchMode>=2)
        {
            actionState=data->batchMode==3?"shoot_loop":"shoot";
            actionSeconds=data->shootSeconds; // attackSpeed below applies the source tier exactly once.
        }
        else {actionState=nullptr;actionSeconds=-1;}
    }
    FusionAnimationDrawOptions layeredOptions;
    FusionAnimationDrawOptions batchOptions;
    if(data->kind==1302&&FusionUsesSource41Plant(1302)){
        batchOptions=*options;batchOptions.nodeActivityOverrides.push_back({"SeaShroom_body_2",data->batchMode==1});options=&batchOptions;
    }
    if(data->kind==1218&&FusionUsesSource41Plant(1218))
    {
        batchOptions=*options;
        batchOptions.spriteEnabledOverrides.push_back({"SunFlower_head/flower/flower_2",data->sourceAttributeCount41<=0});
        batchOptions.nodeActivityOverrides.push_back({"SunFlower_head/flower/flower_2/iceleaf",data->sourceAttributeCount41>0});
        options=&batchOptions;
    }
    if(data->kind==1470&&FusionUsesSource41Plant(1470))
    {
        batchOptions=*options;
        batchOptions.spriteEnabledOverrides.push_back({"head",data->sourceAttributeCount41<=0});
        batchOptions.spriteEnabledOverrides.push_back({"head/head_1",data->sourceAttributeCount41>0});
        options=&batchOptions;
    }
    if(data->kind==1469&&FusionUsesSource41Plant(1469))
    {
        batchOptions=*options;
        batchOptions.spriteEnabledOverrides.push_back({"head/head_2",data->sourceAttributeCount41<=0});
        batchOptions.spriteEnabledOverrides.push_back({"head/head_1",data->sourceAttributeCount41>0});
        options=&batchOptions;
    }
    if(data->kind==981&&FusionUsesSource41Plant(981))
    {
        batchOptions=*options;
        constexpr const char* bodies[][3]={
            {"head","head/head2","head/head3"},{"body","body/body","body/body3"},
            {"PortalOut/UltimateIceDoom/head_1","PortalOut/UltimateIceDoom/head_1/head2","PortalOut/UltimateIceDoom/head_1/head3"},
            {"PortalOut/UltimateIceDoom/body_1","PortalOut/UltimateIceDoom/body_1/body","PortalOut/UltimateIceDoom/body_1/body3"},
            {"H2","H2/H2_1","H2/H2_2"},{"H1","H1/H1_1","H1/H1_2"},
            {"PortalOut/UltimateIceDoom/H2_1","PortalOut/UltimateIceDoom/H2_1/H2_2","PortalOut/UltimateIceDoom/H2_1/H2_3"},
            {"PortalOut/UltimateIceDoom/H1_1","PortalOut/UltimateIceDoom/H1_1/H1_2","PortalOut/UltimateIceDoom/H1_1/H1_3"}};
        // Actual UpdateSprite calls ChangeSprite(value3/2/1,full3) on
        // precisely these eight GameObjects: renderer + its two children.
        for(const auto& body:bodies){batchOptions.spriteEnabledOverrides.push_back({body[0],data->sourceAttributeCount41==0});
            batchOptions.nodeActivityOverrides.push_back({body[1],data->sourceAttributeCount41==1});
            batchOptions.nodeActivityOverrides.push_back({body[2],data->sourceAttributeCount41==2});}
        if(data->batchMode==5){float rootX=0,rootY=0;if(SourcePlantVisualGround377(plant,rootX,rootY)){
            rootX+=plant->mShakeOffsetX-visual.shadowX*kNativePixelsPerWorldUnit;rootY+=plant->mShakeOffsetY+visual.shadowY*kNativePixelsPerWorldUnit;
            const float targetX=float(plant->mBoard->GetCellCenterX(0,0)+(int(data->batchBagCount)-1)*plant->mBoard->GetCellPitchX());
            const float targetY=float(plant->mBoard->GetPosYBasedOnRow(targetX,data->batchRageTicks)+50-.3*GetNativeFusionPixelsY(plant->mBoard));
            // Native grid adaptation of SetTarget's world PortalOut position.
            // Its precise post-glove local Transform is a deferred visual tail.
            batchOptions.nodeWorldPositions.push_back({"PortalOut",(targetX-rootX)/kNativePixelsPerWorldUnit,-(targetY-rootY)/kNativePixelsPerWorldUnit});
        }}
        options=&batchOptions;
    }
    if(IsNativeRemainingLeaves269Plant(plant))
    {
        const int layer=visual.animation.GetStateLayer(baseState);
        if(layer>0)
        {batchOptions=*options;batchOptions.extraStates.push_back({baseState,baseSeconds,layer});options=&batchOptions;
         baseState=visual.baseState.c_str();baseSeconds=data->idleSeconds;actionState=nullptr;actionSeconds=-1;}
    }
    if(IsFusionAction266Rock(data->kind)||data->kind==906)
    {
        batchOptions=*options;
        batchOptions.nodeActivityOverrides.push_back({"SpikeRock_body/Spikerock_bigspike3",data->damageStage<1});
        batchOptions.nodeActivityOverrides.push_back({"SpikeRock_body/Spikerock_bigspike2",data->damageStage<2});
        options=&batchOptions;
    }
    if(data->kind==1170&&data->batchMode==1)
    {
        batchOptions=*options;
        batchOptions.nodeActivityOverrides.push_back({"PuffShroom_head/PuffShroom_head_2",false});
        options=&batchOptions;
    }
    if (data->kind == 1171)
    {
        batchOptions = *options;
        const bool prepared = data->batchMode == 1;
        batchOptions.nodeActivityOverrides.push_back({"ScaredyShroom_head/light1",prepared});
        batchOptions.nodeActivityOverrides.push_back({"ScaredyShroom_head/light2",!prepared});
        options = &batchOptions;
    }
    if (data->kind == 1161)
    {
        float velocity = 0, rate = 1;
        if (!TryGetFusionGatlingMilestone(data->batchShotCount,velocity,rate)) return false;
        batchOptions = *options;
        batchOptions.attackSpeed = rate;
        batchOptions.extraStates.push_back({"leaves",data->idleSeconds,2});
        options = &batchOptions;
    }
    if(data->kind==927&&!FusionUsesSource41Plant(927))
    {
        batchOptions=*options;
        batchOptions.attackSpeed=data->batchBagCount==0?1.f:data->batchBagCount==1?1.5f:2.f;
        batchOptions.extraStates.push_back({"fire",data->idleSeconds,2});
        options=&batchOptions;
    }
    if(FusionLily267PlantKind(data->kind)&&!visual.bodySpriteVariants.empty()&&plant->mBoard)
    {
        PlantsOnLawn layers{};plant->mBoard->GetPlantsOnLawn(plant->mPlantCol,plant->mRow,&layers);
        const auto* body=layers.mNormalPlant;const auto* bodyData=GetNativePlantData(body);
        const uint16_t lilyKind=FusionUsesSource41Plant(data->kind)?data->batchBagCount:(body&&bodyData&&!body->mDead&&body->mIsOnBoard&&body->mPlantHealth>0?bodyData->kind:65535);
        if(const auto variant=visual.bodySpriteVariants.find(lilyKind);variant!=visual.bodySpriteVariants.end())
            {batchOptions=*options;batchOptions.spriteReplacements.push_back({"LilyBody",variant->second,1,1,1,false});options=&batchOptions;}
    }
    if (!visual.idleLayers.empty())
    {
        layeredOptions = *options;
        const bool shooting = actionState && actionSeconds >= 0 && std::string(actionState) == "shoot";
        for (const auto& layer : shooting ? visual.shotLayers : visual.idleLayers)
        {
            auto extra = layer;
            if (shooting) extra.elapsedSeconds = actionSeconds;
            else
            {
                // These actual source head defaults loop. Keep the existing
                // additive action-tail semantics untouched for every old caller.
                const float duration = visual.animation.GetStateDurationSeconds(layer.stateName.c_str(),data->animationSpeed);
                extra.elapsedSeconds = duration > 0 ? std::fmod(baseSeconds,duration) : 0.0f;
            }
            layeredOptions.extraStates.push_back(std::move(extra));
        }
        options = &layeredOptions;
    }
    if(IsNativeWater268ImplementedKind(data->kind)||data->kind==915||data->kind==1177||data->kind==1122||IsNativeSourceCherryRunner41(plant)||(data->kind==992&&FusionUsesSource41Plant(992)))
    {
        batchOptions=*options;
        const char* state=nullptr;float seconds=0;
        const auto loopSeconds=[&](const char* name)
        {
            const float duration=visual.animation.GetStateDurationSeconds(name,data->animationSpeed);
            return duration>0?std::fmod(data->idleSeconds,duration):0.f;
        };
        if(GetNativeWater268GrabVisualPose(plant,state,seconds))batchOptions.extraStates.push_back({state,seconds,1});
        if(GetNativeWater268ShootingVisualPose(plant,state,seconds))batchOptions.extraStates.push_back({state,seconds,2});
        if(data->kind==1066)batchOptions.extraStates.push_back({"water",loopSeconds("water"),3});
        if(data->kind==252)batchOptions.extraStates.push_back({"water",loopSeconds("water"),1});
        if(data->kind==1069||data->kind==1122)batchOptions.extraStates.push_back({"fire",loopSeconds("fire"),1});
        if(IsNativeSourceCherryRunner41(plant)){baseState="idle";baseSeconds=data->idleSeconds;actionState=nullptr;actionSeconds=-1;batchOptions.extraStates.push_back({"fire",loopSeconds("fire"),1,1.f});}
        if(data->kind==992&&FusionUsesSource41Plant(992)){baseState="idle";baseSeconds=data->idleSeconds;actionState=nullptr;actionSeconds=-1;if(data->batchMode)batchOptions.extraStates.push_back({"attack",data->shootSeconds,1,1.f});}
        if(data->kind==1177)batchOptions.extraStates.push_back({"leaves",loopSeconds("leaves"),2});
        if(GetNativeCannon268SubVisualPose(plant,state,seconds))batchOptions.extraStates.push_back({state,seconds,1});
        if(GetNativeShulk268HeadVisualPose(plant,state,seconds))
            batchOptions.extraStates.push_back({state,std::string(state)=="head1"?loopSeconds(state):seconds,1});
        options=&batchOptions;
    }
    if(data->kind==1206&&FusionUsesSource41Plant(1206))
    {batchOptions=*options;for(auto node:kSourceUmbrella41NutNodes)batchOptions.nodeActivityOverrides.push_back({node.path,node.stage==data->damageStage});options=&batchOptions;}
    if(data->kind==243)
    {batchOptions=*options;for(const char* node:{"hamburger_0011_1/R1","hamburger_0011_1/R2","hamburger_0011_1/R3"}){bool active=false;if(GetNativeHamburger269NodeActive(plant,node,active))batchOptions.nodeActivityOverrides.push_back({node,active});}options=&batchOptions;}
    if(data->kind==1175&&!FusionUsesSource41Plant(1175))
    {batchOptions=*options;for(unsigned layer:{1u,2u}){const char* state=nullptr;float seconds=0;if(GetNativeRemaining269VisualLayer(plant,layer,state,seconds))batchOptions.extraStates.push_back({state,seconds,int(layer)});}options=&batchOptions;}
    if(IsNativeStar269Plant(plant)||IsNativeSolar269(plant)||IsNativeSummonPlants269(plant)||IsNativeWorld269Plant(plant))
    {
        batchOptions=*options;
        const char* state=nullptr;float seconds=0;
        if(GetNativeStar269VisualPose(plant,state,seconds)||GetNativeSolar269VisualPose(plant,state,seconds)||
            GetNativeSummonPlants269VisualPose(plant,state,seconds)||GetNativeWorld269VisualPose(plant,state,seconds))
        {
            const int layer=visual.animation.GetStateLayer(state);
            if(layer<0)return false;
            baseState=layer==0?state:visual.baseState.c_str();baseSeconds=layer==0?seconds:data->idleSeconds;
            actionState=nullptr;actionSeconds=-1;
            if(layer>0)batchOptions.extraStates.push_back({state,seconds,layer});
        }
        for(const auto& sourceDefault:visual.sourceDefaultLayers)
            if(!std::any_of(batchOptions.extraStates.begin(),batchOptions.extraStates.end(),[&](const auto& extra){return extra.layer==sourceDefault.layer;}))
                batchOptions.extraStates.push_back({sourceDefault.stateName,data->idleSeconds,sourceDefault.layer});
        if(IsNativeSolar269(plant))batchOptions.sortingGroupOverrides.push_back({"back",0,GetNativeSolar269BackOrder(plant)});
        options=&batchOptions;
    }
    const char* worldAdditive=nullptr;float worldAdditiveSeconds=0;
    if(GetNativeWorldRemainder269VisualPose(plant,batchState,batchSeconds,worldAdditive,worldAdditiveSeconds))
    {baseState=batchState;baseSeconds=batchSeconds;actionState=nullptr;actionSeconds=-1;}
    if(GetNativeWorldRemainder269SummonPose(plant,worldAdditive,worldAdditiveSeconds))
    {batchOptions=*options;batchOptions.extraStates.push_back({worldAdditive,worldAdditiveSeconds,1});options=&batchOptions;}
    if(data->kind==1175&&!FusionUsesSource41Plant(1175))
    {float x=0,y=0,rootX=0,rootY=0;if(GetNativeSeaShroom269GrabAnchor(plant,x,y)&&SourcePlantVisualGround377(plant,rootX,rootY))
     {batchOptions=*options;rootX+=plant->mShakeOffsetX-visual.shadowX*kNativePixelsPerWorldUnit;rootY+=plant->mShakeOffsetY+visual.shadowY*kNativePixelsPerWorldUnit;
      batchOptions.nodeWorldPositions.push_back({"Grab",(x-rootX)/kNativePixelsPerWorldUnit,-(y-rootY)/kNativePixelsPerWorldUnit});options=&batchOptions;}}
    std::array<NativeHypno269Layer,3> hypnoLayers{};int hypnoCount=0;
    if(GetNativeHypno269VisualLayers(plant,hypnoLayers,hypnoCount))
    {
        if(hypnoCount<0||hypnoCount>int(hypnoLayers.size()))return false;
        batchOptions=*options;
        baseState=visual.baseState.c_str();baseSeconds=data->idleSeconds;actionState=nullptr;actionSeconds=-1;
        for(int i=0;i<hypnoCount;++i)
            batchOptions.extraStates.push_back({hypnoLayers[i].state,hypnoLayers[i].seconds,hypnoLayers[i].layer});
        bool first=false,second=false;
        if(GetNativeHypno269ChargeNodes(plant,first,second))
        {
            batchOptions.nodeActivityOverrides.push_back({"head/Magnetshroom_idle_electric1",first});
            batchOptions.nodeActivityOverrides.push_back({"body/body ec1",second});
        }
        options=&batchOptions;
    }
    if(data->kind==1129)
    {
        batchOptions=*options;
        for(uint8_t stage=0;stage<3;++stage)for(uint8_t form=0;form<3;++form)
            batchOptions.nodeActivityOverrides.push_back({FusionMachine268FormNode(stage,form),stage==data->damageStage&&form==data->batchMode});
        options=&batchOptions;
    }
    const auto generation=plant->mBoard->mPlants.DataArrayGetID(plant);
    const char* grabState=nullptr;float grabSeconds=0;
    if(GetNativeWater268GrabVisualPose(plant,grabState,grabSeconds))
    {
        batchOptions=*options;
        float x=0,y=0;
        const auto previous=grabAnchors.find(generation);
        const bool sameTarget=previous!=grabAnchors.end() &&
            (!data->waterTargetId || (previous->second.target==data->waterTargetId&&previous->second.token==data->waterTargetToken));
        if(!sameTarget && GetNativeWater268GrabAnchor(plant,x,y))
        {
            // Grab's parent is placed once. Only child0 descends thereafter.
            if(data->batchMode==2)y-=float((50-data->pendingProductionTicks)*.01*GetNativeFusionPixelsY(plant->mBoard));
            float rootX=0,rootY=0;
            if(SourcePlantVisualGround377(plant,rootX,rootY))
            {
                rootX+=plant->mShakeOffsetX-visual.shadowX*kNativePixelsPerWorldUnit;
                rootY+=plant->mShakeOffsetY+visual.shadowY*kNativePixelsPerWorldUnit;
                GrabAnchor saved{data->waterTargetId,data->waterTargetToken,x-rootX,y-rootY};
                if(auto* target=plant->mBoard->ZombieTryToGet(plant->mTargetZombieID);target&&!target->mDead&&target->mNetId==data->waterTargetId)
                {
                    const auto* context=GetNativeContext(plant->mBoard);
                    const auto localGeneration=uint32_t(plant->mBoard->ZombieGetID(target));
                    const auto token=context->zombieInstanceTokens.find(localGeneration);
                    const uint32_t sourceToken=plant->mApp->NetIsClient()?(token==context->zombieInstanceTokens.end()?0:token->second):localGeneration;
                    if(sourceToken==data->waterTargetToken&&target->mRenderOrder>(std::numeric_limits<int>::min)()&&target->mRenderOrder<(std::numeric_limits<int>::max)()){saved.order=target->mRenderOrder;saved.hasOrder=true;}
                }
                grabAnchors[generation]=saved;
            }
        }
        const auto anchor=grabAnchors.find(generation);
        if(anchor!=grabAnchors.end())
        {
            if(anchor->second.hasOrder)
            {
                for(const auto& path:visual.grabSpritePaths)
                    batchOptions.spriteSortingOverrides.push_back({path,0,anchor->second.order+1});
                batchOptions.maskSortingOverrides.push_back({"Grab/Sprite Mask",0,anchor->second.order-1,0,anchor->second.order+1});
            }
            // Keep Grab under the real source parent when a glove moves it.
            // Only the independent hand child adds its sink displacement.
            batchOptions.nodeWorldPositions.push_back({"Grab",anchor->second.x/kNativePixelsPerWorldUnit,-anchor->second.y/kNativePixelsPerWorldUnit});
            if(data->batchMode==2)
            {
                float handX=0,handY=0;
                if(visual.animation.TryGetNodeOffset("Grab/grabs",handX,handY,baseState,baseSeconds,actionState,actionSeconds,data->animationSpeed,&batchOptions))
                    batchOptions.nodeWorldPositions.push_back({"Grab/grabs",handX,handY-float((50-data->pendingProductionTicks)*.01*GetNativeFusionPixelsY(plant->mBoard)/kNativePixelsPerWorldUnit)});
            }
        }
        else
            // A late join after target loss carries no original source anchor.
            // Keep this unsupported pose hidden rather than attach it to the plant.
            batchOptions.hiddenNodePaths.push_back("Grab");
        options=&batchOptions;
    }
    else grabAnchors.erase(generation);
    out={baseState,actionState,baseSeconds,actionSeconds,*options};
    if(FusionUsesSource41Plant(data->kind)&&data->kind==219){const auto&s=data->sourceVector219_41;const auto&t=data->sourceAttack41.timeline;out.baseState="idle";out.actionState=nullptr;out.baseSeconds=t.ready?t.seconds/data->animationSpeed:0;out.actionSeconds=-1;out.options.baseBlend.reset();
     if(s.startPhase)out.options.nodeLocalScales.push_back({"body",{(s.facing==0||s.facing==3)?-2.f:2.f,2.f,2.f}});if(s.startPhase)out.options.nodeRotations.push_back({"body",s.facing>=2?1.5707963267948966f:0.f,true});out.options.spriteColorOverrides.push_back({"body",s.green?std::array<float,4>{0,1,0,1}:std::array<float,4>{1,1,1,1}});
    }
    if(FusionUsesSource41Plant(data->kind)&&data->kind==957){
        const auto&s=data->sourceWinterMelon95741;
        const auto state=[](SourceWinterMelon957Phase phase){switch(phase){
            case SourceWinterMelon957Phase::Preshoot:return "shoot";
            case SourceWinterMelon957Phase::Shooting:return "shooting";
            case SourceWinterMelon957Phase::Summon:return "summon";
            default:return "idle";}};
        if(s.ready){out.baseState=state(s.phase);out.baseSeconds=s.seconds/data->animationSpeed;}
        else{out.baseState="idle";out.baseSeconds=0;}
        out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(s.ready&&s.blending)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{
            state(s.outgoing),s.outgoingSeconds/data->animationSpeed,s.fadeElapsed/s.fadeDuration};
        const int stage=data->batchBagCount;
        out.options.nodeActivityOverrides.push_back({"WinterMelon/2",stage==36||stage==37});
        out.options.nodeActivityOverrides.push_back({"WinterMelon_melon/3_1",stage==37});
        out.options.nodeActivityOverrides.push_back({"WinterMelon_melon/3_2",stage==37});
    }
    if(IsNativeSourceHypnoCattail993_41(plant)){
        out.baseState=visual.baseState.c_str();out.baseSeconds=0;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
    }
    if(data->sourceAttack41.policy==SourcePlantAttack41Policy::Thrower){
        SourceAttackTimelinePose41 phase;float potSpeed=1,fireSeconds=0;
        if(!GetNativeSourceThrower8_41Pose(plant,phase,potSpeed,fireSeconds))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;
        out.options.potShootSpeed=potSpeed;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        if(data->kind==1375||data->kind==1439)out.options.extraStates.push_back({"fire",fireSeconds,1,1.f});
        if(data->kind==1363)out.options.nodeActivityOverrides.push_back({"Cabbagepult_cabbage/Cabbagepult_cabbage_2",data->batchBagCount!=0});
    }
    if(data->sourceAttack41.timeline.ready&&data->kind!=937&&data->kind!=942&&!IsNativeSourceAbyssSword300_41(plant)&&!IsNativeSourceDeathChomper956_41(plant)&&!IsNativeSourceUltimateGatling927_41(plant)&&!IsNativeSourceUltimateCattail958_41(plant)&&!IsNativeSourceApple223_41(plant)&&!IsNativeSourceUltimateFume904_41(plant)&&!IsNativeSourceUltimateGloom910_41(plant)&&!IsNativeSourceHolyStar311_41(plant)&&!IsNativeSourceUltimateStar909_41(plant)&&data->kind!=944&&data->kind!=961&&!IsNativeSourceSuperFurnace1234_41(plant)&&!IsNativeSourceBloverFamily3_41(plant)&&data->kind!=973&&!IsNativeSourceBigSpike1487_41(plant)&&!IsNativeSourceGiftUtility41(plant)&&!IsNativeSourceGoldScaryPot220_41(plant)&&!IsNativeSourceDiamondImitater227_41(plant)&&!IsNativeSourcePresentGift41(plant)&&data->kind!=34&&!IsNativeSourcePuffSquash1370_41(plant)&&!IsNativeSourceSquashRemainder41(plant)&&data->kind!=5008&&data->kind!=218&&data->kind!=1417&&data->kind!=1459&&data->kind!=1369&&data->kind!=1150&&data->kind!=1307&&data->kind!=236&&data->kind!=962&&data->kind!=1047&&data->kind!=943&&data->kind!=1372&&data->kind!=5003&&!IsNativeSourceKelpCore41(plant)&&data->kind!=1409&&!SourceSolarLunar41Kind(data->kind)&&!SourceCabbageCannon41Kind(data->kind)&&!SourceUltimateMelon914Kind41(data->kind)&&data->kind!=1237&&data->kind!=1458&&data->kind!=953&&data->kind!=915&&data->kind!=964&&data->kind!=1157&&!IsNativeSourceElementWallNut41(plant)&&!IsNativeSourceWallNut41(plant)&&!IsNativeSourceWallNutWeapon41(plant)&&data->kind!=4000&&data->kind!=4001&&data->kind!=1401&&data->kind!=983&&!IsNativeSourceTemporalWallNut41(plant)&&data->kind!=1353&&data->kind!=1170&&data->kind!=1043&&data->kind!=250&&data->kind!=211&&data->kind!=1227&&data->kind!=1364&&!SourceGrave41Kind(data->kind)&&data->kind!=1007&&!IsNativeSourceSquashTail4_41(plant)&&data->kind!=1232&&!IsNativeSourceBloverUmbrella1204_41(plant)&&!IsNativeSourceCornUmbrella41(plant)&&!IsNativeSourceLanternPea41(plant)&&!IsNativeSourceTower41(plant)&&data->kind!=228&&data->kind!=1064&&data->kind!=1318&&data->kind!=1374&&!FindSourceShooter33Profile41(data->kind)&&data->kind!=1500&&!SourcePeaPult41Kind(data->kind)&&!SourceCactus4Kind41(data->kind)&&!SourceShooterGrowth3_41Kind(data->kind)&&!FindSourceSeaMelee5_41Profile(data->kind)&&!FindSourceSniperLeaves41Profile(data->kind)&&!SourceDirectShooterTail8Kind41(data->kind)&&data->kind!=243&&!SourceShooterTail5Kind41(data->kind)&&data->kind!=312&&data->kind!=979&&!SourceTumble41Kind(data->kind)&&data->sourceAttack41.policy!=SourcePlantAttack41Policy::Thrower&&!SourceGatling41Kind(data->kind)&&!SourceGatlingLeaf41Kind(data->kind)&&!SourceSPThree41Kind(data->kind)&&!FindSourceShooterGraphLeaf41Profile(data->kind)&&data->kind!=1423&&data->kind!=1271&&data->kind!=1432&&data->kind!=1471&&data->kind!=1484&&!SourcePumpkinAttack41Kind(data->kind))
    {
        SourceAttackTimelinePose41 phase;
        if(!QueryNativeSourceAttackTimeline41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;
        out.options.shootSpeed=1; // Cursor already integrated actual last-written ShootSpeed.
        out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourcePainting210_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 base,face,pen;if(!GetNativeSourcePaintingPose210_41(plant,base,face,pen))return false;
        out.baseState=base.state;out.baseSeconds=base.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        const auto layer=[&](const SourceAttackTimelinePose41&p,int index){if(!p.state)return;FusionAnimationDrawOptions::ExtraState x{p.state,p.seconds,index,1};if(p.outgoing)x.baseBlend=FusionAnimationDrawOptions::BaseBlend{p.outgoing,p.outgoingSeconds,p.incomingWeight};out.options.extraStates.push_back(std::move(x));};layer(face,1);layer(pen,2);
    }
    if(IsNativeSourceBigSpike1487_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceBigSpike1487Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourceDiamondImitater227_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceDiamondImitater227Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourcePresentGift41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourcePresentGiftPose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourceGoldScaryPot220_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceGoldScaryPotPose220_41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourceGiftUtility41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceGiftUtilityPose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourceUltimateMagnet944_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceUltimateMagnet944Pose41(plant,phase))return false;out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        out.options.extraStates.push_back({"electric",data->idleSeconds,1,1});
    }
    if(IsNativeSourceLaserUmbrella937_41(plant)&&data->sourceLaserUmbrella937_41.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceLaser937Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        out.options.extraStates.erase(std::remove_if(out.options.extraStates.begin(),out.options.extraStates.end(),[](const auto&extra){return extra.layer==1;}),out.options.extraStates.end());
        if(!GetNativeSourceLaser937Pose41(plant,phase,true))return false;
        if(phase.state||phase.outgoing){FusionAnimationDrawOptions::ExtraState state{phase.state?phase.state:phase.outgoing,phase.state?phase.seconds:phase.outgoingSeconds,1,1};
            if(!phase.state)state.weight*=1-phase.incomingWeight;else if(!phase.outgoing)state.weight*=phase.incomingWeight;else state.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};out.options.extraStates.push_back(std::move(state));}
    }
    if(IsNativeSourceIFVIronPuff942_41(plant)&&data->sourceIFVIronPuff942_41.ready){
        out.baseState="idle";out.baseSeconds=data->animationSpeed>0?data->idleSeconds/data->animationSpeed:0;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        for(unsigned layer=0;layer<3;++layer){SourceAttackTimelinePose41 phase;if(!GetNativeSourceIFVIronPuff942Pose41(plant,layer,phase))return false;
            if(!phase.state&&!phase.outgoing)continue;FusionAnimationDrawOptions::ExtraState state{phase.state?phase.state:phase.outgoing,phase.state?phase.seconds:phase.outgoingSeconds,int(layer+1),1};
            if(!phase.state)state.weight*=1-phase.incomingWeight;else if(!phase.outgoing)state.weight*=phase.incomingWeight;else state.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};out.options.extraStates.push_back(std::move(state));}
        out.options.extraStates.push_back({"electric",out.baseSeconds,4,1});
        const auto&s=data->sourceIFVIronPuff942_41;out.options.nodeRotations.push_back({"Puff3/Pult",s.pultRadians,true});
        out.options.nodeActivityOverrides.push_back({"heart",s.heartActive});
        if(s.heartActive)out.options.spriteSortingOverrides.push_back({"heart",0,s.heartOrder});
        if(s.heartActive){std::array<float,6>root;if(!visual.animation.TryGetNodeTransform("",root,out.baseState,out.baseSeconds,out.actionState,out.actionSeconds,data->animationSpeed,&out.options))return false;
            out.options.nodeWorldPositions.push_back({"heart",root[0]*s.heartX+root[2]*s.heartY+root[4],root[1]*s.heartX+root[3]*s.heartY+root[5]});}
    }
    if(IsNativeSourceIFVBlover961_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceIFVBlover961Pose41(plant,phase))return false;out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        out.options.extraStates.push_back({"electric",data->idleSeconds/data->animationSpeed,1,1.f});
    }
    if(IsNativeSourceSuperFurnace1234_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceSuperFurnace1234Pose41(plant,phase))return false;
        out.baseState="idle";out.baseSeconds=data->idleSeconds/data->animationSpeed;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(data->kind==5004){out.baseState=phase.state;out.baseSeconds=phase.seconds;const int n=data->sourceUltimateFurnace5004_41.essence;out.options.nodeActivityOverrides.push_back({"ice1",n>=1});out.options.nodeActivityOverrides.push_back({"ice2",n>=2});out.options.nodeActivityOverrides.push_back({"ice3",n>=3});}
        else if(phase.state||phase.outgoing){FusionAnimationDrawOptions::ExtraState state{phase.state?phase.state:phase.outgoing,phase.state?phase.seconds:phase.outgoingSeconds,1,1};
            if(!phase.state)state.weight*=1-phase.incomingWeight;else if(!phase.outgoing)state.weight*=phase.incomingWeight;else state.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};out.options.extraStates.push_back(std::move(state));}
    }
    if(IsNativeSourcePinkOnion973_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourcePinkOnion973Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        if(std::none_of(out.options.extraStates.begin(),out.options.extraStates.end(),[](const auto& layer){return layer.layer==1;}))out.options.extraStates.push_back({"electric",data->idleSeconds/data->animationSpeed,1,1.f});
        if(const auto*state=GetNativeWorld269PlantState(plant))out.options.nodeActivityOverrides.push_back({"body/electric",state->main});
    }
    if(IsNativeSourcePrism34_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourcePrism34Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        if(std::none_of(out.options.extraStates.begin(),out.options.extraStates.end(),[](const auto& layer){return layer.layer==1;}))out.options.extraStates.push_back({"electric",data->idleSeconds,1,1.f});
    }
    if(IsNativeSourceGoldMagnet1150_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceGoldMagnet1150Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourceSunStar1307_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceSunStar1307Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourceFrozenPear236_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceFrozenPear236Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        const bool damaged=plant->mPlantHealth<plant->mPlantMaxHealth/2;
        out.options.spriteEnabledOverrides.push_back({"body",!damaged});out.options.nodeActivityOverrides.push_back({"body/damage",damaged});
    }
    if(data->kind==1296&&FusionUsesSource41Plant(1296)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 main,flash;if(!GetNativeSourceTreasureMine1296Pose41(plant,main,flash))return false;
        out.baseState=main.state;out.baseSeconds=main.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();if(main.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{main.outgoing,main.outgoingSeconds,main.incomingWeight};
        if(flash.state||flash.outgoing){FusionAnimationDrawOptions::ExtraState layer{flash.state?flash.state:flash.outgoing,flash.state?flash.seconds:flash.outgoingSeconds,1,1};if(!flash.state)layer.weight*=1-flash.incomingWeight;else if(!flash.outgoing)layer.weight*=flash.incomingWeight;else layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{flash.outgoing,flash.outgoingSeconds,flash.incomingWeight};out.options.extraStates.push_back(std::move(layer));}
    }
    if(FusionUsesSource41Plant(data->kind)&&SourcePumpinerChest41Kind(data->kind)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 pose;if(!GetNativeSourcePumpinerChestPose41(plant,pose))return false;out.baseState=pose.state;out.baseSeconds=pose.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
    }
    if(IsNativeSourceKelpCore41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 main,grab;if(!GetNativeSourceKelpCorePose41(plant,main,grab))return false;
        out.baseState=data->kind==1050?main.state:"idle";out.baseSeconds=data->kind==1050?main.seconds:data->idleSeconds/data->animationSpeed;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(data->kind==1050&&main.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{main.outgoing,main.outgoingSeconds,main.incomingWeight};
        const auto layer=[&](const SourceAttackTimelinePose41&pose,int index){if(!pose.state&&!pose.outgoing)return;FusionAnimationDrawOptions::ExtraState state{pose.state?pose.state:pose.outgoing,pose.state?pose.seconds:pose.outgoingSeconds,index,1};
            if(!pose.state)state.weight*=1-pose.incomingWeight;else if(!pose.outgoing)state.weight*=pose.incomingWeight;else state.baseBlend=FusionAnimationDrawOptions::BaseBlend{pose.outgoing,pose.outgoingSeconds,pose.incomingWeight};out.options.extraStates.push_back(std::move(state));};
        layer(grab,1);if(data->kind!=1050){layer(main,2);out.options.extraStates.push_back({"water",data->idleSeconds/data->animationSpeed,3,1});}
        // Actual Tanglekelp.Awake disables only this SpriteMask component.
        out.options.hiddenNodePaths.push_back("Grab/Sprite Mask");
        float gx=0,gy=0,rx=0,ry=0;if(GetNativeSourceKelpGrabAnchor41(plant,gx,gy)&&SourcePlantVisualGround377(plant,rx,ry)){
            rx+=plant->mShakeOffsetX-visual.shadowX*kNativePixelsPerWorldUnit;ry+=plant->mShakeOffsetY+visual.shadowY*kNativePixelsPerWorldUnit;
            out.options.nodeWorldPositions.push_back({"Grab/grabs",(gx-rx)/kNativePixelsPerWorldUnit,-(gy-ry)/kNativePixelsPerWorldUnit});
        }
    }
    if(IsNativeSourceThreePeaterLeaf41(plant)&&data->kind==1240&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 body,head;if(!GetNativeSourceThreeMine1240BodyPose41(plant,body)||!GetNativeSourceThreePeaterLeafPose41(plant,head))return false;
        out.baseState=body.state;out.baseSeconds=body.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(body.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{body.outgoing,body.outgoingSeconds,body.incomingWeight};
        if(head.state||head.outgoing){FusionAnimationDrawOptions::ExtraState layer{head.state?head.state:head.outgoing,head.state?head.seconds:head.outgoingSeconds,1,1};
            if(!head.state)layer.weight*=1-head.incomingWeight;else if(!head.outgoing)layer.weight*=head.incomingWeight;else layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{head.outgoing,head.outgoingSeconds,head.incomingWeight};out.options.extraStates.push_back(std::move(layer));}
    }
    if(IsNativeSourceThreePeaterLeaf41(plant)&&data->kind==5003&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceThreePeaterLeafPose41(plant,phase))return false;
        out.baseState="idle";out.baseSeconds=data->idleSeconds/data->animationSpeed;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.state||phase.outgoing){FusionAnimationDrawOptions::ExtraState state{phase.state?phase.state:phase.outgoing,phase.state?phase.seconds:phase.outgoingSeconds,1,1};
            if(!phase.state)state.weight*=1-phase.incomingWeight;else if(!phase.outgoing)state.weight*=phase.incomingWeight;else state.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};out.options.extraStates.push_back(std::move(state));}
    }
    if(IsNativeSourceThreePeaterLeaf41(plant)&&data->kind==962&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceThreePeaterLeafPose41(plant,phase))return false;
        out.baseState="idle";out.baseSeconds=data->idleSeconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.state){FusionAnimationDrawOptions::ExtraState layer{phase.state,phase.seconds,1,phase.incomingWeight};
            if(phase.outgoing){layer.weight=1;layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};}
            out.options.extraStates.push_back(layer);
        }else if(phase.outgoing)out.options.extraStates.push_back({phase.outgoing,phase.outgoingSeconds,1,1.f-phase.incomingWeight});
    }
    if(IsNativeSourceThreePeaterLeaf41(plant)&&data->kind==1047&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceThreePeaterLeafPose41(plant,phase))return false;
        out.baseState="idle";out.baseSeconds=SourceThreeSquash1047Graph41::profile.baseIdleSpeed*data->idleSeconds/data->animationSpeed;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        for(int layer=1;layer<=3;++layer){const auto name=[&](const char*state){return !state?nullptr:!std::strcmp(state,"shoot2")?(layer==1?"shoot1":layer==2?"shoot2":"shoot3"):(layer==1?"head1":layer==2?"head2":"head3");};
            FusionAnimationDrawOptions::ExtraState extra{name(phase.state),phase.seconds,layer,1.f};if(phase.outgoing)extra.baseBlend=FusionAnimationDrawOptions::BaseBlend{name(phase.outgoing),phase.outgoingSeconds,phase.incomingWeight};out.options.extraStates.push_back(std::move(extra));}
    }
    if(IsNativeSourceCaltropPot1372_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceCaltropPot1372Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourceCaltropKelp1237_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceCaltropKelp1237Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        // The grab layer starts empty and has no writer in CaltropKelp_water.
        out.options.extraStates.push_back({"water",data->idleSeconds/data->animationSpeed,1,1.f});
    }
    if(data->kind==1337&&FusionUsesSource41Plant(1337)){
        // Own controller attack trigger/AnimAttack has no writer on CornCaltrop:Plant.
        out.baseState="idle";out.baseSeconds=data->idleSeconds;out.actionState=nullptr;out.actionSeconds=-1;
    }
    if(IsNativeSourceApple223_41(plant)&&data->sourceAttack41.timeline.ready){SourceAttackTimelinePose41 phase;if(!GetNativeSourceApple223Pose41(plant,phase))return false;out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();out.options.nodeActivityOverrides.push_back({"Shield",true});out.options.spriteColorOverrides.push_back({"Shield",{1,1,1,float(data->sourceAttributeCount41)/4000.f}});}
    if(IsNativeSourceDeathChomper956_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceDeathChomperPose956_41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        out.options.extraStates.push_back({"fire",data->idleSeconds/data->animationSpeed,1,1.f});
    }
    if(IsNativeSourceUltimateGatling927_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 base,shot;if(!GetNativeSourceUltimateGatlingPose927_41(plant,true,base)||!GetNativeSourceUltimateGatlingPose927_41(plant,false,shot))return false;
        out.baseState=base.state;out.baseSeconds=base.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();if(base.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{base.outgoing,base.outgoingSeconds,base.incomingWeight};
        out.options.attackSpeed=data->sourceAttack41.shootSpeedWritten?data->sourceAttack41.shootSpeed:1.f;
        if(shot.state){FusionAnimationDrawOptions::ExtraState layer{shot.state,shot.seconds,1,1.f};if(shot.outgoing)layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{shot.outgoing,shot.outgoingSeconds,shot.incomingWeight};out.options.extraStates.push_back(std::move(layer));}
        else if(shot.outgoing)out.options.extraStates.push_back({shot.outgoing,shot.outgoingSeconds,1,1.f-shot.incomingWeight});
        out.options.extraStates.push_back({"fire",data->idleSeconds/data->animationSpeed,2,1.f});
    }
    if(IsNativeSourceUltimateCattail958_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceUltimateCattail958Pose41(plant,phase))return false;
        out.baseState="idle";out.baseSeconds=data->idleSeconds/data->animationSpeed;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.state){FusionAnimationDrawOptions::ExtraState layer{phase.state,phase.seconds,1,1.f};if(phase.outgoing)layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};out.options.extraStates.push_back(std::move(layer));}
        else if(phase.outgoing)out.options.extraStates.push_back({phase.outgoing,phase.outgoingSeconds,1,1.f-phase.incomingWeight});
    }
    if(IsNativeSourceUltimateFume904_41(plant)&&data->sourceAttack41.timeline.ready){SourceAttackTimelinePose41 phase;if(!GetNativeSourceUltimateFume904Pose41(plant,phase))return false;out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};}
    if(IsNativeSourceUltimateGloom910_41(plant)&&data->sourceAttack41.timeline.ready){SourceAttackTimelinePose41 phase;if(!GetNativeSourceUltimateGloom910Pose41(plant,phase))return false;out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};}
    if(IsNativeSourceHolyStar311_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 shot,skill;if(!GetNativeSourceHolyStar311Pose41(plant,false,shot)||!GetNativeSourceHolyStar311Pose41(plant,true,skill))return false;
        out.baseState=data->idleSeconds<2.f?"enter":"idle";out.baseSeconds=data->idleSeconds<2.f?data->idleSeconds:data->idleSeconds-2.f;
        out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(shot.state)out.options.extraStates.push_back({shot.state,shot.seconds,1,1.f});
        if(skill.state)out.options.extraStates.push_back({skill.state,skill.seconds,2,1.f});
        out.options.extraStates.push_back({"eletric",data->idleSeconds,3,1.f});
    }
    if(IsNativeSourceAbyssSword300_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceAbyssSword300Pose41(plant,phase))return false;
        out.baseState="idle";out.baseSeconds=data->idleSeconds/data->animationSpeed;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.state){FusionAnimationDrawOptions::ExtraState layer{phase.state,phase.seconds,1,1.f};if(phase.outgoing)layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};out.options.extraStates.push_back(std::move(layer));}
        else if(phase.outgoing)out.options.extraStates.push_back({phase.outgoing,phase.outgoingSeconds,1,1.f-phase.incomingWeight});
    }
    if(IsNativeSourceUltimateStar909_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase,summon;if(!GetNativeSourceUltimateStar909Pose41(plant,phase)||!GetNativeSourceUltimateStar909Pose41(plant,summon,true))return false;
        out.baseState="idle";out.baseSeconds=data->idleSeconds/data->animationSpeed;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.state)out.options.extraStates.push_back({phase.state,phase.seconds,2,1.f});
        if(summon.state){FusionAnimationDrawOptions::ExtraState layer{summon.state,summon.seconds,1,1.f};if(summon.outgoing)layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{summon.outgoing,summon.outgoingSeconds,summon.incomingWeight};out.options.extraStates.push_back(std::move(layer));}
        else if(summon.outgoing)out.options.extraStates.push_back({summon.outgoing,summon.outgoingSeconds,1,1.f-summon.incomingWeight});
    }
    if(IsNativeSourceUltimateTorch41(plant)){out.baseState="idle";out.baseSeconds=data->idleSeconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();if(data->kind==948)out.options.extraStates.push_back({"fire",data->idleSeconds,1,1.f});}
    if(IsNativeSourcePudding218_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourcePudding218Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourceCabbageCaltrop1417_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceCabbageCaltrop1417Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourcePuffChomper1459_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourcePuffChomper1459Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;
    }
    if(IsNativeSourceFumeChomper1458_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceFumeChomper1458Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourceUltimateExplodeCannon953_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceUltimateExplodeCannon953Pose41(plant,phase))return false;
        out.options.baseBlend.reset();out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourceUltimateCannon915_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceUltimateCannon915Pose41(plant,phase))return false;
        out.options.baseBlend.reset();out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        SourceAttackTimelinePose41 side;if(!GetNativeSourceUltimateCannon915Pose41(plant,side,true))return false;
        if(side.state||side.outgoing){FusionAnimationDrawOptions::ExtraState layer{side.state?side.state:side.outgoing,side.state?side.seconds:side.outgoingSeconds,1,1.f};
            if(!side.state)layer.weight*=1.f-side.incomingWeight;else if(!side.outgoing)layer.weight*=side.incomingWeight;else if(side.outgoing)layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{side.outgoing,side.outgoingSeconds,side.incomingWeight};
            out.options.extraStates.push_back(std::move(layer));}
    }
    if(IsNativeSourceUltimateMelon964_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceUltimateMelon964Pose41(plant,phase))return false;
        out.options.baseBlend.reset();out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourceBloverFamily3_41(plant)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceBloverFamily3Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        if(data->kind==920)out.options.extraStates.push_back({"electric",data->idleSeconds,1,1.f});
    }
    if(IsNativeSourceCherryBlover1244_41(plant)){
        out.baseState=SourceCherryBlover1244Graph41().states[0].nativeTrack;out.baseSeconds=data->idleSeconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        std::array<float,6>parent;if(!visual.animation.TryGetNodeTransform("",parent,out.baseState,out.baseSeconds,nullptr,-1,1,&out.options))return false;
        const auto&s=data->sourceCherryBlover1244_41;
        out.options.nodeWorldPositions.push_back({"Head",parent[0]*s.headLocalX+parent[2]*s.headLocalY+parent[4],parent[1]*s.headLocalX+parent[3]*s.headLocalY+parent[5]});
    }
    if(IsNativeSourceBloverUmbrella1204_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceBloverUmbrella1204Pose41(plant,phase))return false;
        out.options.baseBlend.reset();out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(SourceGrave41Kind(data->kind)&&FusionUsesSource41Plant(data->kind)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceGravePose41(plant,phase))return false;
        out.options.baseBlend.reset();out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        out.options.nodeActivityOverrides.push_back({"GraveSplat",data->shootSeconds>=0});
    }
    if(data->kind==1364&&FusionUsesSource41Plant(1364)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourcePotathisomPose41(plant,phase,false))return false;
        out.options.baseBlend.reset();out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        if(!GetNativeSourcePotathisomPose41(plant,phase,true))return false;
        if(phase.state||phase.outgoing){FusionAnimationDrawOptions::ExtraState layer{phase.state?phase.state:phase.outgoing,phase.state?phase.seconds:phase.outgoingSeconds,1,1.f};
            if(phase.state&&phase.outgoing)layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};out.options.extraStates.push_back(std::move(layer));}
    }
    if(data->kind==1232&&FusionUsesSource41Plant(1232)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceKelpMine1232Pose41(plant,phase))return false;
        out.options.baseBlend.reset();out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        const auto&s=data->sourceKelpMine1232_41;
        if(s.flashPlayed)out.options.extraStates.push_back({"flash",0,1,1.f});
        if(s.grabbing){out.options.extraStates.push_back({"grab",s.grabSeconds,2,(std::min)(1.f,s.grabSeconds/.25f)});
            std::array<float,6>parent;
            if(!visual.animation.TryGetNodeTransform("",parent,out.baseState,out.baseSeconds,out.actionState,out.actionSeconds,data->animationSpeed,&out.options))return false;
            out.options.nodeWorldPositions.push_back({"Grab",parent[0]*s.grabX+parent[2]*s.grabY+parent[4],parent[1]*s.grabX+parent[3]*s.grabY+parent[5]});
            // Exact TagManager bullet0..5 ranks, shared by the existing source renderer.
            constexpr int bulletLayer[]={8,16,25,33,41,49};
            out.options.sortingGroupOverrides.push_back({"Grab",bulletLayer[s.grabRow],0});
        }
    }
    if(IsNativeSourceSquashTail4_41(plant)&&data->sourceSquashTail4_41.ready&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceSquashTail4Pose41(plant,phase))return false;
        out.options.baseBlend.reset();out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        if(data->sourceSquashTail4_41.jumping){float rx=0,ry=0;if(!SourcePlantVisualGround377(plant,rx,ry))return false;
            rx+=plant->mShakeOffsetX-visual.shadowX*kNativePixelsPerWorldUnit;ry+=plant->mShakeOffsetY+visual.shadowY*kNativePixelsPerWorldUnit;
            const auto&s=data->sourceSquashTail4_41;
            out.options.nodeWorldPositions.push_back({"",(s.rootX-rx)/kNativePixelsPerWorldUnit,-(s.rootY-ry)/kNativePixelsPerWorldUnit});
            constexpr int bulletLayer[]={8,16,25,33,41,49};
            out.options.sortingGroupOverrides.push_back({"",bulletLayer[plant->mRow],0});
        }
    }
    if(data->kind==1007&&FusionUsesSource41Plant(1007)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourcePeaMine1007Pose41(plant,phase,false))return false;
        out.options.baseBlend.reset();out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        if(!GetNativeSourcePeaMine1007Pose41(plant,phase,true))return false;
        if(phase.state||phase.outgoing){FusionAnimationDrawOptions::ExtraState layer{phase.state?phase.state:phase.outgoing,phase.state?phase.seconds:phase.outgoingSeconds,1,1.f};
            if(phase.outgoing&&phase.state)layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
            else if(data->sourcePeaMine1007_41.secondary.blending)layer.weight*=phase.state?phase.incomingWeight:1.f-phase.incomingWeight;
            out.options.extraStates.push_back(std::move(layer));}
    }
    if(data->sourceAttack41.timeline.ready&&data->kind==1401&&FusionUsesSource41Plant(1401)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceIceMine1401Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
    }
    if(data->sourceAttack41.timeline.ready&&data->kind==983&&FusionUsesSource41Plant(983)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceDeathMine983Pose41(plant,phase,false))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(!GetNativeSourceDeathMine983Pose41(plant,phase,true))return false;
        if(phase.state)out.options.extraStates.push_back({phase.state,phase.seconds,1,1.f});
        out.options.extraStates.push_back({"fire",data->idleSeconds/data->animationSpeed,2,1.f});
    }
    if(data->sourceAttack41.timeline.ready&&data->kind==1353&&FusionUsesSource41Plant(1353)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourcePotatoSquashBody1353Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        out.options.extraStates.push_back({"flash",data->idleSeconds/data->animationSpeed,1,.97f});
    }
    if(data->sourceAttack41.timeline.ready&&IsNativeSourcePotatoPuff1170_41(plant)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourcePotatoPuff1170Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(data->sourceAttack41.timeline.ready&&data->kind==940&&FusionUsesSource41Plant(940)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceSpring940Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        out.options.extraStates.push_back({"fire",data->idleSeconds/data->animationSpeed,1,1.f});
    }
    if(data->sourceAttack41.timeline.ready&&SourceCornFume41Kind(data->kind)&&FusionUsesSource41Plant(data->kind)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceCornFume41Pose(plant,phase))return false;
        if(data->kind==991)out.options.extraStates.push_back({"back",data->idleSeconds/data->animationSpeed,1,1.f});
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(data->sourceAttack41.timeline.ready&&data->kind==1043&&FusionUsesSource41Plant(1043)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceDoomFume1043Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(data->sourceAttack41.timeline.ready&&data->kind==1227&&FusionUsesSource41Plant(1227)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceLotusAloes1227Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(data->kind==1460&&FusionUsesSource41Plant(1460))out.options.nodeActivityOverrides.push_back({"Pot_top/Pot_top_1",NativeSourceSeaPot1460Moist41(plant)});
    if(data->sourceAttack41.timeline.ready&&data->kind==211&&FusionUsesSource41Plant(211)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceCoffee211Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
    }
    if(data->sourceAttack41.timeline.ready&&data->kind==250&&FusionUsesSource41Plant(250)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourcePresentZombie250Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
    }
    if(data->sourceAttack41.timeline.ready&&IsNativeSourceHamburger243Plant41(plant)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceHamburger243Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(data->sourceAttack41.timeline.ready&&FusionUsesSource41Plant(data->kind)&&(SourceShooterTail5Kind41(data->kind)||data->kind==312||data->kind==979)){
        SourceAttackTimelinePose41 phase;
        const bool valid=SourceShooterTail5Kind41(data->kind)?GetNativeSourceShooterTail5Pose41(plant,phase):data->kind==312?GetNativeSourceJalaGatling312Pose41(plant,phase,false):GetNativeSourceBambooDragon979Pose41(plant,phase);
        if(!valid)return false;out.options.baseBlend.reset();out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        if(data->kind==979)out.options.extraStates.push_back({"fire",data->idleSeconds/data->animationSpeed,1,1.f});
        if(data->kind==312){
            if(!GetNativeSourceJalaGatling312Pose41(plant,phase,true))return false;
            FusionAnimationDrawOptions::ExtraState shot{phase.state,phase.seconds,1,1.f};
            if(phase.outgoing)shot.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
            out.options.extraStates.push_back(std::move(shot));
            const float age=data->idleSeconds;
            out.options.extraStates.push_back({age<2.8f?"enter-wait":"xuing",age<2.8f?age:age-2.8f,2,1.f});
            out.options.extraStates.push_back({"xuing2",age,3,1.f});
            // Actual Start6420D0 and Shoot1641A50 write this renderer alpha;
            // Charge alone changes count, preserving the last written color.
            out.options.spriteColorOverrides.push_back({"xy/xy_1",{1,1,1,data->sourceJalaGatling312_41.backAlpha}});
        }
    }
    if(data->sourceAttack41.timeline.ready&&SourceDirectShooterTail8Kind41(data->kind)&&FusionUsesSource41Plant(data->kind)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceDirectTail8Pose41(plant,phase,false))return false;
        out.options.baseBlend.reset();out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        const float rate=data->animationSpeed,loop=rate>0?data->idleSeconds/rate:0;
        out.options.extraStates.push_back({data->kind==1175?"water":"fly",loop,data->kind==1175?1:2,1.f});
        if(!GetNativeSourceDirectTail8Pose41(plant,phase,true))return false;
        if(phase.state||phase.outgoing){FusionAnimationDrawOptions::ExtraState layer{phase.state?phase.state:phase.outgoing,phase.state?phase.seconds:phase.outgoingSeconds,data->kind==1175?2:1,1.f};
            if(!phase.state)layer.weight*=1.f-phase.incomingWeight;
            else if(phase.outgoing)layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
            else if(data->sourceDirectShooterTail8_41.secondary.blending)layer.weight*=phase.incomingWeight;
            out.options.extraStates.push_back(std::move(layer));}
    }
    if(data->sourceAttack41.timeline.ready&&FindSourceSniperLeaves41Profile(data->kind)&&FusionUsesSource41Plant(data->kind)){
        SourceAttackTimelinePose41 phase;const char*base=nullptr;float baseSeconds=0;bool additive=false;
        if(!GetNativeSourceSniperLeaves41Pose(plant,phase,base,baseSeconds,additive))return false;
        out.options.baseBlend.reset();out.actionState=nullptr;out.actionSeconds=-1;
        if(additive){
            out.baseState=base;out.baseSeconds=baseSeconds;
            if(phase.state||phase.outgoing){FusionAnimationDrawOptions::ExtraState layer{phase.state?phase.state:phase.outgoing,phase.state?phase.seconds:phase.outgoingSeconds,1,1.f};
                if(!phase.state)layer.weight*=1.f-phase.incomingWeight;
                else if(phase.outgoing)layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
                else if(data->sourceAttack41.timeline.blending)layer.weight*=phase.incomingWeight;
                out.options.extraStates.push_back(std::move(layer));}
        }else{out.baseState=phase.state;out.baseSeconds=phase.seconds;
            if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};}
    }
    if(FusionUsesSource41Plant(data->kind)&&(SourceTumble41Kind(data->kind)||data->kind==4000||data->kind==4001)&&data->sourcePlantwalker41.ready){
        const char*state=nullptr,*previous=nullptr;float seconds=0,outSeconds=0,weight=1;
        if(!GetNativeSourcePlantwalker41Pose(plant,state,seconds,previous,outSeconds,weight))return false;
        out.baseState=state;out.baseSeconds=seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        out.options.rootFlipX=(data->kind==4000||data->kind==4001)?data->sourcePlantwalker41.towards==1:data->sourcePlantwalker41.towards==0;out.options.rollSpeed=data->sourcePlantwalker41.rollSpeed;
        if(previous)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{previous,outSeconds,weight};
        if(data->kind==4001){out.options.spriteEnabledOverrides.push_back({"tail",data->damageStage==0});
            out.options.nodeActivityOverrides.push_back({"tail/tail_2",data->damageStage==1});out.options.nodeActivityOverrides.push_back({"tail/tail_3",data->damageStage==2});}
        if(data->kind==1468&&data->sourcePlantwalker41.iceFrozen)out.options.spriteReplacements.push_back({"body","511bb45c54978054f8f166637ddb1772",1,1,1,false});
    }
    if(FusionUsesSource41Plant(data->kind)&&SourceSeaMine41Kind(data->kind)&&data->sourceSeaMine41.ready){
        out.options.rootScaleMultiplier=data->sourceSeaMine41.rootScale/.15f;
        const bool flash=data->shootSeconds>=0;
        out.options.nodeActivityOverrides.push_back({"Body/PotatoMine_light",!flash});
        out.options.nodeActivityOverrides.push_back({"Body/PotatoMine_light_1",flash});
    }
    if(FusionUsesSource41Plant(data->kind)&&(data->kind==309||data->kind==946)&&data->sourceAttack41.timeline.ready){
        if(data->kind==946){
            const float rate=data->animationSpeed;
            out.options.extraStates.push_back({"fire",rate>0?data->idleSeconds/rate:0,1,1.f});
            out.options.nodeRotations.push_back({"HeadPos",data->sourceSniperLeaves41.angle946*float(3.14159265358979323846/180),false});
        }
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceSniperLeaves41SecondaryPose(plant,phase))return false;
        if(phase.state||phase.outgoing){FusionAnimationDrawOptions::ExtraState layer{phase.state?phase.state:phase.outgoing,phase.state?phase.seconds:phase.outgoingSeconds,1,1.f};
            if(!phase.state)layer.weight*=1.f-phase.incomingWeight;
            else if(phase.outgoing)layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
            else if(data->sourceSniperLeaves41.secondary.blending)layer.weight*=phase.incomingWeight;
            if(data->kind==946)layer.layer=2;
            out.options.extraStates.push_back(std::move(layer));}
    }
    if(IsNativeSourceTower41(plant)){
        SourceAttackTimelinePose41 phase;bool additive=false;if(!GetNativeSourceTower41Pose(plant,phase,additive))return false;
        out.options.baseBlend.reset();out.actionState=nullptr;out.actionSeconds=-1;out.options.attackSpeed=data->sourceTower41.attackSpeed;
        out.options.rootFlipX=data->sourceTower41.towards==0;
        if(data->kind==368){SourceAttackTimelinePose41 shot;if(!GetNativeSourceTower368ShootPose41(plant,shot))return false;
            if(shot.state||shot.outgoing){FusionAnimationDrawOptions::ExtraState layer{shot.state?shot.state:shot.outgoing,shot.state?shot.seconds:shot.outgoingSeconds,1,1.f};
                if(!shot.state)layer.weight*=1.f-shot.incomingWeight;
                else if(shot.outgoing)layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{shot.outgoing,shot.outgoingSeconds,shot.incomingWeight};
                else if(data->batchBagCount&16)layer.weight*=shot.incomingWeight;
                out.options.extraStates.push_back(std::move(layer));}}
        if(data->kind==357)out.options.extraStates.push_back({"electric",data->idleSeconds/data->animationSpeed,1,1.f});
        if(data->kind==353||data->kind==367){
            out.options.nodeActivityOverrides.push_back({"Wallnut_body",data->damageStage==0});
            out.options.nodeActivityOverrides.push_back({"Wallnut_cracked1",data->damageStage==1});
            out.options.nodeActivityOverrides.push_back({"Wallnut_cracked2",data->damageStage==2});
        }
        if(additive){
            const auto*profile=FindSourceTower41GraphProfile(data->kind);out.baseState=profile->baseIdle;out.baseSeconds=data->idleSeconds/data->animationSpeed;
            if(phase.state||phase.outgoing){FusionAnimationDrawOptions::ExtraState layer{phase.state?phase.state:phase.outgoing,phase.state?phase.seconds:phase.outgoingSeconds,1,1.f};
                if(!phase.state)layer.weight*=1.f-phase.incomingWeight;
                else if(phase.outgoing)layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
                else if(data->sourceAttack41.timeline.blending)layer.weight*=phase.incomingWeight;
                out.options.extraStates.push_back(std::move(layer));}
        }else{out.baseState=phase.state;out.baseSeconds=phase.seconds;
            if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};}
    }
    if(data->kind==1002&&FusionUsesSource41Plant(1002))out.options.extraStates.push_back({"shake",data->idleSeconds/data->animationSpeed,1,1.f});
    if(data->kind==228&&data->sourceAttack41.timeline.ready&&FusionUsesSource41Plant(228)){
        const auto&t=data->sourceAttack41.timeline;const auto&g=SourceNecroflame228Profile41();
        if(!SourceNecroflame228AttackValid41(data->sourceAttack41,data->batchShotCount))return false;
        const auto i=SourcePlantGraph41Index(g,t.phase);out.baseState=g.graph->states[i].nativeTrack;out.baseSeconds=t.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(t.blending){const auto j=SourcePlantGraph41Index(g,t.outgoing);out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{g.graph->states[j].nativeTrack,t.outgoingSeconds,t.fadeElapsed/t.fadeDuration};}
    }
    if(data->sourceAttack41.timeline.ready&&FindSourceSeaMelee5_41Profile(data->kind)&&FusionUsesSource41Plant(data->kind)){
        SourceAttackTimelinePose41 phase;bool additive=false;float weight=1;
        if(!GetNativeSourceSeaMelee5Pose41(plant,0,phase,additive,weight))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(data->kind==960&&data->sourceSea960_41.ready&&FusionUsesSource41Plant(960)){
        for(unsigned layer=1;layer<=2;++layer){SourceAttackTimelinePose41 phase;bool additive=false;float weight=1;
            if(!GetNativeSourceSeaMelee5Pose41(plant,layer,phase,additive,weight))return false;
            if(phase.state||phase.outgoing){FusionAnimationDrawOptions::ExtraState extra{phase.state?phase.state:phase.outgoing,phase.state?phase.seconds:phase.outgoingSeconds,int(layer),weight};
                if(!phase.state)extra.weight*=1.f-phase.incomingWeight;else if(phase.outgoing)extra.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
                out.options.extraStates.push_back(std::move(extra));}}
        const auto&s=data->sourceSea960_41;constexpr const char*heads[]={"head/head_normal","head/head_ice","head/head_hypno","head/head_doom"};
        for(unsigned i=0;i<4;++i)out.options.nodeActivityOverrides.push_back({heads[i],s.status==i});
        if(s.stemWritten)out.options.nodeWorldPositions.push_back({"ssss2_1",s.stemLocalX,s.stemLocalY});
    }
    if(IsNativeSourceWallNutWeapon41(plant)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceWallNutWeaponPose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        if(data->kind==1256){
            constexpr const char*parents[]={"Wallnut_body","A1","CactusNut_stem"};
            constexpr const char*middle[]={"Wallnut_body/Wallnut_cracked1","A1/B1","CactusNut_stem/CactusNut_stem_1"};
            constexpr const char*low[]={"Wallnut_body/Wallnut_cracked2","A1/C1","CactusNut_stem/CactusNut_stem_2"};
            for(unsigned i=0;i<3;++i){out.options.spriteEnabledOverrides.push_back({parents[i],data->damageStage==0});
                out.options.nodeActivityOverrides.push_back({middle[i],data->damageStage==1});out.options.nodeActivityOverrides.push_back({low[i],data->damageStage==2});}
        }else{
            constexpr const char*paths[]={"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"};
            for(unsigned i=0;i<3;++i)out.options.nodeActivityOverrides.push_back({paths[i],data->damageStage==i});
        }
    }
    if(IsNativeSourceElementWallNut41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceElementWallNutPose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        if(data->kind==997)out.options.extraStates.push_back({"color",data->idleSeconds/data->animationSpeed,1,1.f});
        else {const float r=data->sourceSeaNut1293_41.scaleRatio;out.options.rootScaleMultiplier=r;
            out.options.nodeWorldPositions.push_back({"",visual.shadowX*(1.f-r),visual.shadowY*(1.f-r)});}
    }
    if(IsNativeSourceTemporalWallNut41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceTemporalWallNutPose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        constexpr const char*paths[]={"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"};
        for(unsigned i=0;i<3;++i)out.options.nodeActivityOverrides.push_back({paths[i],data->damageStage==i});
        out.options.boxCollidersDisabled41=!NativeSourceSquashNut1250CollidersEnabled41(plant);
    }
    if(IsNativeSourcePuffSquash1370_41(plant)&&data->sourcePuffSquash1370_41.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourcePuffSquash1370Pose41(plant,phase))return false;out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};const auto&s=data->sourcePuffSquash1370_41;
        out.options.boxColliderEnabled41.push_back({61243736805655561LL,s.colliderEnabled});out.options.nodeActivityOverrides.push_back({"Shadow_1",s.colliderEnabled});
        float gx=0,gy=0;if(!SourcePlantVisualGround377(plant,gx,gy))return false;const float x=plant->mBoard->GetCellCenterX(0,0)+(s.root.x+4.8f)*float(kFusionBasePixelsX),y=plant->mBoard->GridToPixelY(0,0)+50+(2.3f-s.root.y)*float(GetNativeFusionPixelsY(plant->mBoard));out.options.nodeWorldPositions.push_back({"",(x-gx)/kNativePixelsPerWorldUnit+visual.shadowX,-(y-gy)/kNativePixelsPerWorldUnit+visual.shadowY});
        if(!s.colliderEnabled){constexpr int layers[]={3,2,1,4,0,5};out.options.sortingGroupOverrides.push_back({"",layers[plant->mRow],0});}
    }
    if(IsNativeSourceSquashRemainder41(plant)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceSquashRemainderPose41(plant,phase))return false;out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        if(data->kind==1495){const auto&s=data->sourceUmbrellaSquash1495_41;out.options.boxCollidersDisabled41=s.jumping;
            if(s.jumping){float x=0,y=0,gx=0,gy=0;if(!SourcePlantVisualGround377(plant,gx,gy))return false;x=plant->mBoard->GetCellCenterX(0,0)+(s.root.x+4.8f)*float(kFusionBasePixelsX);y=plant->mBoard->GridToPixelY(0,0)+50+(2.3f-s.root.y)*float(GetNativeFusionPixelsY(plant->mBoard));out.options.nodeWorldPositions.push_back({"",(x-gx)/kNativePixelsPerWorldUnit+visual.shadowX,-(y-gy)/kNativePixelsPerWorldUnit+visual.shadowY});out.options.hiddenNodePaths.push_back("Shadow");constexpr int layers[]={3,2,1,4,0,5};out.options.sortingGroupOverrides.push_back({"",layers[s.row],0});}
            if(s.blockCount){const unsigned variant=s.blockCount==1?0:1;for(unsigned leaf=0;leaf<7;++leaf){const auto path="leaves/Umbrellaleaf_leaf"+std::to_string(leaf+1);out.options.spriteReplacements.push_back({path,SourceUmbrellaLeaves1495_41[variant][leaf],1,1,1,false});if(s.blockCount>=3)out.options.spriteColorOverrides.push_back({path,{.7f,.74f,.25f,1}});}out.options.spriteReplacements.push_back({"Umbrellaleaf_body/Squash_stem",SourceUmbrellaStem1495_41[variant],1,1,1,false});if(s.blockCount>=3)out.options.spriteColorOverrides.push_back({"Umbrellaleaf_body/Squash_stem",{.7f,.74f,.25f,1}});}
            if(s.reparented){std::array<float,6>b;if(!visual.animation.TryGetNodeTransform("Umbrellaleaf_body",b,out.baseState,out.baseSeconds,out.actionState,out.actionSeconds,data->animationSpeed,&out.options))return false;const auto&a=s.crownLocal;out.options.nodeWorldTransforms41.push_back({"leaves",{b[0]*a[0]+b[2]*a[1],b[1]*a[0]+b[3]*a[1],b[0]*a[2]+b[2]*a[3],b[1]*a[2]+b[3]*a[3],b[0]*a[4]+b[2]*a[5]+b[4],b[1]*a[4]+b[3]*a[5]+b[5]}});}
        }else{const auto&s=data->sourceFumeSquash1498_41;const auto&t=s.layer;if(t.phase==SourceAttackPhase41(18))out.options.extraStates.push_back({"smallSquash",t.seconds/data->animationSpeed,1,1.f});for(unsigned child=0;child<2;++child){const char*root=child?"RightSquash":"LeftSquash";const char*body=child?"RightSquash/Squash_body":"LeftSquash/Squash_body";out.options.nodeActivityOverrides.push_back({root,s.visible});if(!s.phase)continue;
                if(s.phase==4){out.options.nodeLocalScales.push_back({body,{1.15f,.3f,1}});out.options.nodeLocalRotations.push_back({body,{0,0,0,1}});}
                std::array<float,6>bodyMatrix,rootMatrix;if(!visual.animation.TryGetNodeTransform(body,bodyMatrix,out.baseState,out.baseSeconds,out.actionState,out.actionSeconds,data->animationSpeed,&out.options)||!visual.animation.TryGetNodeTransform(root,rootMatrix,out.baseState,out.baseSeconds,out.actionState,out.actionSeconds,data->animationSpeed,&out.options))return false;
                float bottom=(std::numeric_limits<float>::max)();for(auto v:SourceFumeSquash1498BodyVertices41)bottom=(std::min)(bottom,bodyMatrix[1]*v[0]+bodyMatrix[3]*v[1]+bodyMatrix[5]);float gx=0,gy=0;if(!SourcePlantVisualGround377(plant,gx,gy))return false;const auto pos=s.position[child];const float x=plant->mBoard->GetCellCenterX(0,0)+(pos.x+4.8f)*float(kFusionBasePixelsX),y=plant->mBoard->GridToPixelY(0,0)+50+(2.3f-pos.y)*float(GetNativeFusionPixelsY(plant->mBoard));out.options.nodeWorldPositions.push_back({root,(x-gx)/kNativePixelsPerWorldUnit+visual.shadowX,-(y-gy)/kNativePixelsPerWorldUnit+visual.shadowY+rootMatrix[5]-bottom});constexpr int layers[]={3,2,1,4,0,5};out.options.sortingGroupOverrides.push_back({root,layers[s.row],0});
            }}
    }
    if(IsNativeSourceMagnetNut5008_41(plant)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceMagnetNut5008Pose41(plant,phase))return false;out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        out.options.boxCollidersDisabled41=!data->sourceMagnetNut5008_41.collidersEnabled;out.options.extraStates.push_back({"electric",data->idleSeconds/data->animationSpeed,1,1.f});
        out.options.spriteEnabledOverrides.push_back({"Wallnut_body/Wallnut_body_1",data->damageStage==0});out.options.nodeActivityOverrides.push_back({"Wallnut_body/Wallnut_body_1/Wallnut_body_2",data->damageStage==1});out.options.nodeActivityOverrides.push_back({"Wallnut_body/Wallnut_body_1/Wallnut_body_3",data->damageStage==2});
    }
    if(IsNativeSourceWallNut41(plant)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceWallNut41Pose(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        if(!(data->kind==307&&data->batchMode==25)){
            constexpr const char*paths[]={"Wallnut_body","Wallnut_cracked1","Wallnut_cracked2"};
            for(unsigned i=0;i<3;++i)out.options.nodeActivityOverrides.push_back({paths[i],data->damageStage==i});
        }
        if(data->kind==945)out.options.nodeActivityOverrides.push_back({"1",data->sourcePortalNut945_41.holeVision});
        if(SourceWallNut41JalaKind(data->kind))out.options.extraStates.push_back({"fire",data->idleSeconds/data->animationSpeed,1,1.f});
    }
    if(data->kind==251&&FusionUsesSource41Plant(251)){
        const auto*s=GetNativeRollingActor269State(plant);if(!s||!NativeRollingActor269StateValid(*s))return false;
        const float ratio=s->sourceScale251_41/.3f;out.options.rootScaleMultiplier=ratio;
        out.options.nodeWorldPositions.push_back({"",0.f,-.528f*(1.f-ratio)}); // AdjustPositionY keeps the real Shadow on its cell.
    }
    if(IsNativeSourceThreeSpike41(plant)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceThreeSpikePose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourceCornUmbrella41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceCornUmbrellaPose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        if(SourceCornUmbrella41SecondLayerKind(data->kind)){
            SourceAttackTimelinePose41 side;if(!GetNativeSourceCornUmbrellaPose41(plant,side,true))return false;
            if(side.state||side.outgoing){FusionAnimationDrawOptions::ExtraState layer{side.state?side.state:side.outgoing,side.state?side.seconds:side.outgoingSeconds,1,1.f};
                if(!side.state)layer.weight*=1.f-side.incomingWeight;else if(side.outgoing)layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{side.outgoing,side.outgoingSeconds,side.incomingWeight};
                out.options.extraStates.push_back(std::move(layer));}
        }
    }
    if(IsNativeSourceLanternPea41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceLanternPea41Pose(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourceShooterGraphLeaf41Plant(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;bool additive=false;float weight=1;
        if(!GetNativeSourceShooterGraphLeaf41Pose(plant,phase,additive,weight))return false;
        out.options.baseBlend.reset();out.actionState=nullptr;out.actionSeconds=-1;
        if(additive){
            const bool shooting=data->kind==301&&data->sourceAttack41.timeline.shootQueued;
            out.baseState=shooting?"idle2":"idle";out.baseSeconds=shooting?data->idleSeconds:data->idleSeconds/data->animationSpeed;
            if(phase.state||phase.outgoing){FusionAnimationDrawOptions::ExtraState layer{phase.state?phase.state:phase.outgoing,phase.state?phase.seconds:phase.outgoingSeconds,1,weight};
                if(!phase.state)layer.weight*=1.f-phase.incomingWeight;
                else if(phase.outgoing)layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
                else if(data->sourceAttack41.timeline.blending)layer.weight*=phase.incomingWeight;
                out.options.extraStates.push_back(std::move(layer));}
        }else{
            out.baseState=phase.state;out.baseSeconds=phase.seconds;
            if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        }
    }
    if(data->kind==1369&&FusionUsesSource41Plant(1369)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceCabbageFume1369Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(data->kind==1157&&FusionUsesSource41Plant(1157)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceHypnoMagnet1157Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(data->kind==1303&&FusionUsesSource41Plant(1303)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceDoomSea1303Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(data->kind==1198&&FusionUsesSource41Plant(1198)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceJalaStar1198Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourceBigChomper951_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceBigChomper951Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(data->kind==980&&FusionUsesSource41Plant(980)){
        out.baseState="idle";out.baseSeconds=data->idleSeconds;out.actionState=nullptr;out.actionSeconds=-1;
        const auto stage=SourceBamboo41Crack(plant->mPlantHealth,plant->mPlantMaxHealth);
        out.options.spriteEnabledOverrides.push_back({"body",stage==0});
        out.options.nodeActivityOverrides.push_back({"body/body2",stage==1});
        out.options.nodeActivityOverrides.push_back({"body/body3",stage==2});
    }
    if(IsNativeSourceUltimateChomper41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceUltimateChomper41Pose(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourcePeaPult41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourcePeaPult41Pose(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        out.options.nodeActivityOverrides.push_back({"Body/PeaHead",!data->sourcePeaPult41.headThrown});
    }
    if(IsNativeSourceThornsAloes1409_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceThornsAloes1409Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourceSolarLunar41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 shot;if(!GetNativeSourceSolarLunarPose41(plant,shot))return false;
        out.baseState="idle";out.baseSeconds=data->idleSeconds/data->animationSpeed;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        out.options.sortingGroupOverrides.push_back({"back",0,data->batchBagCount==14?30:1});
        if(shot.state||shot.outgoing){FusionAnimationDrawOptions::ExtraState layer{shot.state?shot.state:shot.outgoing,shot.state?shot.seconds:shot.outgoingSeconds,1,1.f};
            if(!shot.state)layer.weight*=1.f-shot.incomingWeight;else if(!shot.outgoing)layer.weight*=shot.incomingWeight;else layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{shot.outgoing,shot.outgoingSeconds,shot.incomingWeight};
            out.options.extraStates.push_back(std::move(layer));}
    }
    if(IsNativeSourceCabbageCannon41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 shot;if(!GetNativeSourceCabbageCannonPose41(plant,shot))return false;
        out.baseState="idle";out.baseSeconds=data->idleSeconds/data->animationSpeed;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        out.options.extraStates.push_back({"cloud",data->idleSeconds/data->animationSpeed,1,1.f});
        if(shot.state||shot.outgoing){FusionAnimationDrawOptions::ExtraState layer{shot.state?shot.state:shot.outgoing,shot.state?shot.seconds:shot.outgoingSeconds,2,1.f};
            if(!shot.state)layer.weight*=1.f-shot.incomingWeight;else if(!shot.outgoing)layer.weight*=shot.incomingWeight;else layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{shot.outgoing,shot.outgoingSeconds,shot.incomingWeight};
            out.options.extraStates.push_back(std::move(layer));}
    }
    if(IsNativeSourceUltimateCorn943_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceUltimateCorn943Pose41(plant,phase))return false;
        out.baseState="idle";out.baseSeconds=data->idleSeconds/data->animationSpeed;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.state){FusionAnimationDrawOptions::ExtraState layer{phase.state,phase.seconds,1,phase.incomingWeight};
            if(phase.outgoing){layer.weight=1;layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};}
            out.options.extraStates.push_back(layer);
        }else if(phase.outgoing)out.options.extraStates.push_back({phase.outgoing,phase.outgoingSeconds,1,1.f-phase.incomingWeight});
    }
    if(IsNativeSourceUltimateMelon914_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceUltimateMelon914Pose41(plant,phase))return false;
        out.options.baseBlend.reset();
        if(data->kind==914){out.baseState="idle";out.baseSeconds=data->idleSeconds/data->animationSpeed;out.actionState=phase.state;out.actionSeconds=phase.state?phase.seconds:-1;}
        else {out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;
            if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};}
    }
    if(IsNativeSourceMelonScaredy1500_41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceMelonScaredy1500Pose41(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        out.options.shootSpeed=data->sourceAttack41.shootSpeedWritten?data->sourceAttack41.shootSpeed:1.f;
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourceCactus4_41Plant(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceCactus4_41Pose(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        // LanternShine is a real ParticleSystem emission module. Its pure PS
        // renderer is deferred; the captured active bit never draws another FX.
    }
    if(IsNativeSourceShooterGrowth3_41Plant(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;bool additive=false;float weight=1;
        if(!GetNativeSourceShooterGrowth3_41Pose(plant,phase,additive,weight))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        if(data->kind==252)out.options.extraStates.push_back({"water",data->idleSeconds/data->animationSpeed,1,1.f});
        if(data->kind==996){const float ratio=SourceFireSea996RootScale41(data->sourceThisCount996_41)/.25f;
            out.options.rootScaleMultiplier=ratio;out.options.nodeWorldPositions.push_back({"",.01f*(1.f-ratio),.22f*(1.f-ratio)});}
    }
    if(IsNativeSourceShooter33Plant41(plant)&&data->sourceAttack41.timeline.ready){
        SourceAttackTimelinePose41 phase;bool additive=false;float weight=1;
        if(!GetNativeSourceShooter33Pose41(plant,phase,additive,weight))return false;
        out.options.baseBlend.reset();out.actionState=nullptr;out.actionSeconds=-1;
        out.options.shootSpeed=data->sourceAttack41.shootSpeedWritten?data->sourceAttack41.shootSpeed:1.f;
        if(additive){
            out.baseState=data->kind==1295?(data->damageStage==0?"idle":data->damageStage==1?"idle2":"idle3"):"idle";
            out.baseSeconds=data->idleSeconds/data->animationSpeed;
            if(phase.state||phase.outgoing){FusionAnimationDrawOptions::ExtraState layer{phase.state?phase.state:phase.outgoing,phase.state?phase.seconds:phase.outgoingSeconds,1,weight};
                if(!phase.state)layer.weight*=1.f-phase.incomingWeight;
                else if(phase.outgoing)layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
                else if(data->sourceAttack41.timeline.blending)layer.weight*=phase.incomingWeight;
                out.options.extraStates.push_back(std::move(layer));}
        }else{
            out.baseState=phase.state;out.baseSeconds=phase.seconds;
            if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
        }
        if(data->kind==1443||data->kind==5001){const auto*c=GetNativeContext(plant->mBoard);
            out.options.nodeActivityOverrides.push_back({"еј±з©¶Sign",c&&c->sourceMagicSnowUpgrade41});
            out.options.nodeActivityOverrides.push_back({"ејєз©¶sign",false});}
    }
    if(IsNativeSourceGatlingLeaf41(plant)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceGatlingLeaf41Pose(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourceSPThree41(plant)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceSPThree41Pose(plant,phase))return false;
        out.baseState="idle";out.baseSeconds=data->idleSeconds/data->animationSpeed;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.state||phase.outgoing){FusionAnimationDrawOptions::ExtraState layer{phase.state?phase.state:phase.outgoing,phase.state?phase.seconds:phase.outgoingSeconds,1,1.f};
            if(!phase.state)layer.weight*=1.f-phase.incomingWeight;
            else if(phase.outgoing)layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
            else if(data->sourceAttack41.timeline.blending)layer.weight*=phase.incomingWeight;
            out.options.extraStates.push_back(std::move(layer));}
    }
    if(IsNativeSourceGloomGatling41(plant)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceGloomGatling41Pose(plant,phase))return false;
        out.baseState=phase.state;out.baseSeconds=phase.seconds;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.outgoing)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
    }
    if(IsNativeSourceNutGatling1423_41(plant)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceNutGatling1423Pose41(plant,phase))return false;
        out.baseState="idle";out.baseSeconds=data->idleSeconds/data->animationSpeed;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.state)out.options.extraStates.push_back({phase.state,phase.seconds,1,1.f});
        out.options.spriteEnabledOverrides.push_back({"Wallnut_body1",data->damageStage==0});
        out.options.nodeActivityOverrides.push_back({"Wallnut_body1/Wallnut_body2",data->damageStage==1});
        out.options.nodeActivityOverrides.push_back({"Wallnut_body1/Wallnut_body3",data->damageStage==2});
    }
    if(IsNativeSourceThreeGatling1271_41(plant)){
        out.baseState="idle";out.baseSeconds=data->idleSeconds/data->animationSpeed;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        for(int layer=1;layer<=3;++layer){SourceAttackTimelinePose41 phase;if(!GetNativeSourceThreeGatling1271Pose41(plant,layer,phase))return false;
            FusionAnimationDrawOptions::ExtraState state{phase.state,phase.seconds,layer,1.f};
            if(phase.outgoing)state.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
            out.options.extraStates.push_back(std::move(state));}
    }
    if(IsNativeSourcePeaMineGatling41(plant)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourcePeaMineGatling41Pose(plant,phase))return false;
        out.baseState="idle";out.baseSeconds=data->idleSeconds/data->animationSpeed;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.state)out.options.extraStates.push_back({phase.state,phase.seconds,1,1.f});
    }
    if(IsNativeSourceBloverGatling41(plant)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceBloverGatling41Pose(plant,phase))return false;
        out.baseState="idle";out.baseSeconds=data->idleSeconds/data->animationSpeed;out.actionState=nullptr;out.actionSeconds=-1;out.options.baseBlend.reset();
        if(phase.state)out.options.extraStates.push_back({phase.state,phase.seconds,1,1.f});
    }
    if(IsNativeSourceGatling41(plant)){
        SourceAttackTimelinePose41 phase;if(!GetNativeSourceGatling41Pose(plant,phase))return false;
        out.baseState="idle";out.baseSeconds=data->idleSeconds/data->animationSpeed;out.actionState=nullptr;out.actionSeconds=-1;
        out.options.baseBlend.reset();if(phase.state){
            FusionAnimationDrawOptions::ExtraState layer{phase.state,phase.seconds,1,1.f};
            if(phase.outgoing)layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{phase.outgoing,phase.outgoingSeconds,phase.incomingWeight};
            out.options.extraStates.push_back(std::move(layer));}
        if(data->kind==1407){const char* bodies[]={"pumpkin_damage0","pumpkin_damage1","pumpkin_damage2"};
            for(unsigned stage=0;stage<3;++stage)out.options.nodeActivityOverrides.push_back({bodies[stage],stage==data->damageStage});}
    }
    if(FusionUsesSource41Plant(data->kind)&&data->kind==1349){
        const auto stage=SourcePumpkinCrack41(plant->mPlantHealth,plant->mPlantMaxHealth);
        out.options.nodeActivityOverrides.push_back({"B2",stage==0});
        out.options.nodeActivityOverrides.push_back({"pumpkin_back/C1",stage<=1});
    }
    if(FusionUsesSource41Plant(data->kind)&&SourcePumpkinAttack41Kind(data->kind)){
        const auto&t=data->sourceAttack41.timeline;
        const auto state=[&](SourceAttackPhase41 phase){return phase==kSourcePumpkinAction41?(data->kind==1327?"chomp":"shoot"):"idle";};
        const auto rate=[&](SourceAttackPhase41 phase){return data->kind==1327&&phase==kSourcePumpkinAction41?1.f:data->animationSpeed;};
        out.baseState=state(t.phase);out.baseSeconds=t.seconds/rate(t.phase);out.actionState=nullptr;out.actionSeconds=-1;out.options.shootSpeed=1;out.options.baseBlend.reset();
        if(t.blending)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{state(t.outgoing),t.outgoingSeconds/rate(t.outgoing),t.fadeElapsed/.25f};
        if(data->kind==1327)for(unsigned i=0;i<3;++i){const char*paths[]={"pumpkin_back/Chomper_stomach1","pumpkin_back/Chomper_stomach2","pumpkin_back/Chomper_stomach3"};
            out.options.nodeActivityOverrides.push_back({paths[i],SourcePumpkinStomachActive41(data->batchMode,data->sourceAttributeCount41,i)});}
    }
    if(FusionUsesSource41Plant(data->kind)&&data->kind==1374){
        const auto&t=data->sourceAttack41.timeline;
        const auto name=[](SourceAttackPhase41 p){return p==SourceAttackPhase41::DroneShoot?"shoot":"idle";};
        const auto rate=[&](SourceAttackPhase41 p){return p==SourceAttackPhase41::DroneShoot?1.f:data->animationSpeed;};
        out.baseState=name(t.phase);out.baseSeconds=t.seconds/rate(t.phase);out.actionState=nullptr;out.actionSeconds=-1;
        if(t.blending)out.options.baseBlend=FusionAnimationDrawOptions::BaseBlend{name(t.outgoing),t.outgoingSeconds/rate(t.outgoing),t.fadeElapsed/.25f};
    }
    if(FusionUsesSource41Plant(data->kind)&&data->kind==1318){
        const auto&t=data->sourceAttack41.timeline;out.baseState="idle";out.baseSeconds=data->idleSeconds;out.actionState=nullptr;out.actionSeconds=-1;
        if(t.phase==kSourcePeaPumpkinShoot41){
            FusionAnimationDrawOptions::ExtraState layer{"shoot",t.seconds/(2.f*data->animationSpeed),1};
            if(t.blending)layer.baseBlend=FusionAnimationDrawOptions::BaseBlend{t.outgoing==kSourcePeaPumpkinShoot41?"shoot":"New State",t.outgoingSeconds/(2.f*data->animationSpeed),t.fadeElapsed/.03813559f};
            out.options.extraStates.push_back(std::move(layer));
        }
    }
    if(FusionUsesSource41Plant(data->kind)&&SourceHypnoPumpkin41Kind(data->kind)){
        out.baseState="idle";out.baseSeconds=data->idleSeconds;out.actionState=nullptr;out.actionSeconds=-1;
        if(data->kind==967){
            out.options.extraStates.push_back({"electric",data->idleSeconds,1});
            // Actual c1 field is GameObject1724804207875695 (B1), not the node named c1.
            out.options.nodeActivityOverrides.push_back({"pumpkin_damage0/B1",data->batchMode==5});
            out.options.nodeActivityOverrides.push_back({"pumpkin_back/c1",false}); // Actual c2; status6 is outside this world.
        }else{
            out.options.nodeActivityOverrides.push_back({"pumpkin_back/1_1",data->damageStage==0});
            out.options.nodeActivityOverrides.push_back({"pumpkin_back/2_1",data->damageStage<=1});
            out.options.nodeActivityOverrides.push_back({"pumpkin_back/3_1",true});
        }
    }
    if(FusionUsesSource41Plant(data->kind)&&data->kind==935){
        out.baseState="idle";out.baseSeconds=data->idleSeconds;out.actionState=nullptr;out.actionSeconds=-1;
        // Both actual layers use Speed; the same source clock drives their loops.
        out.options.extraStates.push_back({"electric",data->idleSeconds,1});
    }
    if(FusionUsesSource41Plant(data->kind)&&SourceSniper41Kind(data->kind)){
        const auto&s=data->sourceSniper41;const char* aim=data->kind==1478?"AC":"Accurate_Heart";out.options.nodeActivityOverrides.push_back({aim,s.ready&&s.crosshair});
        float x=0,y=0;if(s.ready&&s.crosshair&&SourcePlantVisualGround377(plant,x,y)){
            out.options.nodeWorldPositions.push_back({aim,(s.crosshairX-x+visual.shadowX*kNativePixelsPerWorldUnit)/kNativePixelsPerWorldUnit,-(s.crosshairY-y-visual.shadowY*kNativePixelsPerWorldUnit)/kNativePixelsPerWorldUnit});
            if(data->kind!=1478)out.options.nodeRotations.push_back({aim,s.angleDegrees*float(3.14159265358979323846/180),false});
            out.options.sortingGroupOverrides.push_back({aim,0,s.crosshairOrder});
        }}
    if(FusionUsesSource41Plant(data->kind)&&data->kind==1208){
        const auto&s=data->sourcePortalPea41;out.baseState="idle";out.baseSeconds=data->idleSeconds;out.actionState=nullptr;out.actionSeconds=-1;
        if(s.ready&&s.shooting){
            FusionAnimationDrawOptions::ExtraState shot{"shoot",s.seconds/(2.f*data->animationSpeed),1};
            if(s.fadeRemaining>0)shot.baseBlend=FusionAnimationDrawOptions::BaseBlend{s.outgoingShooting?"shoot":"Nothing",s.outgoingSeconds/(2.f*data->animationSpeed),1.f-s.fadeRemaining/.25f};
            out.options.extraStates.push_back(std::move(shot));
        }
    }
    if(FusionUsesSource41Plant(data->kind)&&SourceLichen41Kind(data->kind)){
        const auto&s=data->sourceLichen41;out.baseState="idle";out.baseSeconds=data->idleSeconds/data->animationSpeed;out.actionState=nullptr;out.actionSeconds=-1;
        if(s.ready&&s.shooting)out.options.extraStates.push_back({"shoot",s.seconds/data->animationSpeed,1});
        if(data->kind==1479&&data->sourceAttributeCount41>0){
            const char* paths[]={"body1","body1/blink1","body1/blink2","Weapon/spike"};
            const char* sprites[]={"6d13f27773a8cf447b7aaf43fa276d31","96fcd6bc6b1d550468cd2784f52a2a40","53a17384c25f74f4b8f1060ec0758696","e528a3dd9eb8cf1458f52b902817e841"};
            for(unsigned i=0;i<4;++i)out.options.spriteReplacements.push_back({paths[i],sprites[i],1,1,1,false});
        }
    }
    if(FusionUsesSource41Plant(data->kind)&&data->kind==1199){
        out.baseState=data->batchMode==18?"idle":"idle_dark";out.baseSeconds=data->idleSeconds;out.actionState=nullptr;out.actionSeconds=-1;
        if(data->productionTicks>0){const int full=int(std::ceil(.8333333/data->animationSpeed*100));out.options.extraStates.push_back({"charge",float(full-data->productionTicks)*.01f,1});}
    }
    if(FusionUsesSource41Plant(data->kind)&&data->kind==1431){
        const auto&s=data->sourceAttack41;for(unsigned i=0;i<s.damageCount;++i)if(s.damageEntries[i].key==54)
            out.options.rootScaleMultiplier=1.f+s.damageEntries[i].value*.04f;
    }
    if(FusionUsesSource41Plant(data->kind)&&data->kind==1357)out.options.nodeActivityOverrides.push_back({"Pot_bottom/eye",data->sourceScaredyPot41.recipients.empty()});
    if(FusionUsesSource41Plant(data->kind)&&data->kind==5005)out.options.sortingGroupOverrides.push_back({"head",0,30000});
    if(FusionUsesSource41Plant(data->kind)&&FusionSource41BucketPlant(data->kind))
    {
        // Actual BucketPlant.ReplaceSprite -> ChangeSprite8847D0: disable
        // only Body's renderer so its two damage children remain drawable.
        const float hp=float(plant->mPlantHealth),maximum=float(plant->mPlantMaxHealth);
        const uint8_t stage=hp>(maximum+maximum)/3.f?0:hp>maximum/3.f?1:2;
        out.options.spriteEnabledOverrides.push_back({"Body",stage==0});
        out.options.nodeActivityOverrides.push_back({"Body/Body_1",stage==1});
        out.options.nodeActivityOverrides.push_back({"Body/Body_2",stage==2});
    }
    if(FusionUsesSource41Plant(data->kind)&&(data->kind==1413||data->kind==1436)){
        const auto stage=data->kind==1413?data->batchMode:SourcePumpkinCrack41(plant->mPlantHealth,plant->mPlantMaxHealth);
        const char* back=data->kind==1413?"pumpkin_back":"pumpkin_back/Pumpkin_back";
        out.options.spriteEnabledOverrides.push_back({back,stage==0});
        out.options.nodeActivityOverrides.push_back({data->kind==1413?"pumpkin_back/pumpkin_back_1":"pumpkin_back/Pumpkin_back/Pumpkin_back2",stage==1});
        out.options.nodeActivityOverrides.push_back({data->kind==1413?"pumpkin_back/pumpkin_back_2":"pumpkin_back/Pumpkin_back/Pumpkin_back3",stage==2});
        if(data->kind==1413){out.baseState="idle";out.baseSeconds=data->idleSeconds;out.actionState=nullptr;out.actionSeconds=-1;
            out.options.nodeActivityOverrides.push_back({"pumpkin_back/1_1",data->batchMode!=2});
            out.options.extraStates.push_back({"fire",data->shootSeconds,1});}
    }
    if(NativePlantDisabled363(plant))for(int i=0;i<3;++i)out.options.colorMultiplierRGBA[i]=out.options.colorMultiplierRGBA[i]*128/255;
    return true;
}

bool NativeVisuals::PlantBoxById41(const Plant* source,int64_t fileId,FusionAnimationBoxCollider303& out) const
{
 if(!mImpl||!source||source->mDead||!fileId||!NativeSourcePlantColliderEnabled(source))return false;
 auto*p=const_cast<Plant*>(source);const auto*d=GetNativePlantData(p);if(!d)return false;
 const auto found=mImpl->plants.find(d->kind);if(found==mImpl->plants.end())return false;const auto&v=*found->second;
 Impl::PlantPose pose;if(!mImpl->BuildPlantPose(p,v,pose))return false;float gx=0,gy=0;if(!SourcePlantVisualGround377(p,gx,gy))return false;
 FusionAnimationBoxCollider303 box;if(!v.animation.TryGetBoxCollider303(fileId,box,pose.baseState,pose.baseSeconds,pose.actionState,pose.actionSeconds,d->animationSpeed,&pose.options))return false;
 for(auto&corner:box.corners){corner[0]=gx+p->mShakeOffsetX+(corner[0]-v.shadowX)*kNativePixelsPerWorldUnit;corner[1]=gy+p->mShakeOffsetY-(corner[1]-v.shadowY)*kNativePixelsPerWorldUnit;}
 out=box;return true;
}
bool GetNativeSourcePlantBoxById41(const Plant*p,int64_t fileId,FusionAnimationBoxCollider303& out)
{const auto*c=GetNativeContext(p?p->mBoard:nullptr);return c&&c->visuals&&c->visuals->PlantBoxById41(p,fileId,out);}
bool NativeVisuals::PlantRootBoxes41(const Plant* source,std::vector<FusionAnimationBoxCollider303>& out) const
{
 if(!mImpl||!source||source->mDead||!NativeSourcePlantColliderEnabled(source))return false;
 auto*p=const_cast<Plant*>(source);const auto*d=GetNativePlantData(p);if(!d)return false;
 const auto found=mImpl->plants.find(d->kind);if(found==mImpl->plants.end())return false;
 const auto&v=*found->second;Impl::PlantPose pose;if(!mImpl->BuildPlantPose(p,v,pose))return false;
 float gx=0,gy=0;if(!SourcePlantVisualGround377(p,gx,gy))return false;
 std::vector<FusionAnimationBoxCollider303> result;
 for(auto id:v.animation.RootBoxColliderIds303()){
    FusionAnimationBoxCollider303 box;if(!v.animation.TryGetBoxCollider303(id,box,pose.baseState,pose.baseSeconds,pose.actionState,pose.actionSeconds,d->animationSpeed,&pose.options))return false;
    if(!box.enabled||!box.nodeActive)continue;
    for(auto&corner:box.corners){corner[0]=gx+p->mShakeOffsetX+(corner[0]-v.shadowX)*kNativePixelsPerWorldUnit;
        corner[1]=gy+p->mShakeOffsetY-(corner[1]-v.shadowY)*kNativePixelsPerWorldUnit;}
    result.push_back(box);
 }
 out=std::move(result);return true;
}
bool GetNativeSourcePlantRootBoxes41(const Plant*p,std::vector<FusionAnimationBoxCollider303>& out)
{const auto*c=GetNativeContext(p?p->mBoard:nullptr);return c&&c->visuals&&c->visuals->PlantRootBoxes41(p,out);}
bool NativeVisuals::GetPlantNodeTransform(const Plant* source,const char* path,std::array<float,6>& out) const
{
    if(!mImpl||!source||!path)return false;
    auto* plant=const_cast<Plant*>(source);
    const auto* data=GetNativePlantData(plant);
    if(!data)return false;
    const auto found=mImpl->plants.find(data->kind);
    if(found==mImpl->plants.end())return false;
    const auto& visual=*found->second;
    if(visual.rig993){const auto bone=visual.rigBoneNodes993.find(path);if(bone!=visual.rigBoneNodes993.end()){
        SourceRigInput41 input;std::array<double,6>matrix;std::string error;
        if(!mImpl->BuildHypnoRigInput993_41(plant,visual,input)||!visual.rig993->BoneTransform(bone->second.c_str(),input,data->sourceHypnoCattailRig993_41,matrix,error))return false;
        const double k=kNativePixelsPerWorldUnit;out={float(matrix[0]*k/.01),float(-matrix[1]*k/.01),float(matrix[2]*k/.01),float(-matrix[3]*k/.01),float(matrix[4]*k),float(-matrix[5]*k)};return true;
    }}
    Impl::PlantPose pose;
    if(!mImpl->BuildPlantPose(plant,visual,pose))return false;
    std::array<float,6> sourceTransform;
    float gx=0,gy=0;
    if(!SourcePlantVisualGround377(plant,gx,gy)||!visual.animation.TryGetNodeTransform(path,sourceTransform,
        pose.baseState,pose.baseSeconds,pose.actionState,pose.actionSeconds,data->animationSpeed,&pose.options))return false;
    const float k=kNativePixelsPerWorldUnit;
    out={sourceTransform[0]*k,-sourceTransform[1]*k,sourceTransform[2]*k,-sourceTransform[3]*k,
        gx+plant->mShakeOffsetX+(sourceTransform[4]-visual.shadowX)*k,
        gy+plant->mShakeOffsetY-(sourceTransform[5]-visual.shadowY)*k};
    return std::all_of(out.begin(),out.end(),[](float v){return std::isfinite(v);});
}

bool NativeVisuals::GetPlantNodePoint(const Plant* plant,const char* path,float& x,float& y) const
{
    if(!mImpl||!plant||!path)return false;
    if(!path[0])if(const auto* data=GetNativePlantData(plant);data&&NativePlantArtwork(data->kind))
    {
        if(plant->mSeedType!=GetNativeSeedForPlant(data->kind))return false;
        const NativePlantRestAnchor289* found=nullptr;
        for(const auto& anchor:nativePlantRestAnchors289)if(anchor.kind==data->kind){found=&anchor;break;}
        if(!found)return false;
        float gx=0,gy=0;if(!const_cast<Plant*>(plant)->GetShadowCenter(gx,gy))return false;
        // Source ROOT is0,0 after placement; shadow rest is relative to that
        // root. This is the current model projection with sourceTransform=0.
        const float px=gx+plant->mShakeOffsetX-found->shadowX*kNativePixelsPerWorldUnit;
        const float py=gy+plant->mShakeOffsetY+found->shadowY*kNativePixelsPerWorldUnit;
        if(!std::isfinite(px)||!std::isfinite(py))return false;
        x=px;y=py;return true;
    }
    std::array<float,6> transform;
    if(!GetPlantNodeTransform(plant,path,transform))return false;
    x=transform[4];y=transform[5];return true;
}

bool NativeVisuals::GetPlantNodeActivity(const Plant* source,const char* path,bool& active) const
{
    if(!mImpl||!source||!path)return false;auto* plant=const_cast<Plant*>(source);const auto* data=GetNativePlantData(plant);if(!data)return false;
    const auto found=mImpl->plants.find(data->kind);if(found==mImpl->plants.end())return false;Impl::PlantPose pose;
    if(!mImpl->BuildPlantPose(plant,*found->second,pose))return false;
    return found->second->animation.TryGetNodeActivity(path,active,pose.baseState,pose.baseSeconds,pose.actionState,pose.actionSeconds,data->animationSpeed,&pose.options);
}

bool GetNativeSourcePlantNodeTransform(const Plant* plant,const char* path,std::array<float,6>& out)
{
    const auto* context=plant?GetNativeContext(plant->mBoard):nullptr;
    return context&&context->visuals&&context->visuals->GetPlantNodeTransform(plant,path,out);
}
float GetNativeSourcePixelsPerWorldUnit(){return kNativePixelsPerWorldUnit;}

bool GetNativeSourcePlantNodePoint(const Plant* plant,const char* path,float& x,float& y)
{
    const auto* context=plant?GetNativeContext(plant->mBoard):nullptr;
    return context&&context->visuals&&context->visuals->GetPlantNodePoint(plant,path,x,y);
}
bool GetNativeSourcePlantNodeActivity(const Plant* plant,const char* path,bool& active)
{
    const auto* context=plant?GetNativeContext(plant->mBoard):nullptr;
    return context&&context->visuals&&context->visuals->GetPlantNodeActivity(plant,path,active);
}

void NativeVisuals::EndWorldFrame(Board* board)
{
    if(!mImpl||mImpl->frameBoard!=board)return;
    mImpl->frameMaskViews.clear();mImpl->frameMasks.clear();mImpl->framePlants.clear();
    mImpl->frameBoard=nullptr;mImpl->frameDestination=nullptr;mImpl->frameScope=0;
}

bool NativeVisuals::BeginWorldFrame(Sexy::Graphics* graphics,Board* board)
{
    if(!mImpl)return false;
    // Always retire the preceding scope, including an interrupted Board draw.
    mImpl->frameMaskViews.clear();mImpl->frameMasks.clear();mImpl->framePlants.clear();
    mImpl->frameBoard=nullptr;mImpl->frameDestination=nullptr;mImpl->frameScope=0;
    if(!graphics||!board||!IsNativeFusionBoard(board))return false;
    if(const auto*c=GetNativeContext(board);c&&std::any_of(c->sourceLaserBalls937_41.objects.begin(),c->sourceLaserBalls937_41.objects.end(),[](const auto&object){return object.alive;})){
        std::string error;if(!EnsureLaser269(error)){LawnNet::NetTrace("Source937 BallGO visual unavailable: %s",error.c_str());return false;}}
    if(++mImpl->frameSerial==0)++mImpl->frameSerial;
    const uint64_t scope=mImpl->frameSerial;
    Plant* plant=nullptr;
    while(board->IteratePlants(plant))
    {
        if(plant->mDead||!plant->mVisible||plant->mPlantHealth<=0||!plant->IsOnBoard()||mImpl->Held(plant)||
           plant->mOnBungeeState!=PlantOnBungeeState::NOT_ON_BUNGEE)continue;
        const auto* data=GetNativePlantData(plant);if(!data)continue;
        const auto found=mImpl->plants.find(data->kind);if(found==mImpl->plants.end())continue;
        const auto& visual=*found->second;Impl::FramePlant entry;
        if(!SourcePlantVisualGround377(plant,entry.rootX,entry.rootY)||!mImpl->BuildPlantPose(plant,visual,entry.pose))continue;
        entry.rootX+=plant->mShakeOffsetX-visual.shadowX*kNativePixelsPerWorldUnit;
        entry.rootY+=plant->mShakeOffsetY+visual.shadowY*kNativePixelsPerWorldUnit;
        entry.pose.options.maskScope=scope;
        if(visual.animation.HasMasks()&&!visual.animation.CollectMasks(graphics,entry.rootX,entry.rootY,kNativePixelsPerWorldUnit/100.f,
            entry.pose.baseState,entry.pose.baseSeconds,entry.pose.actionState,entry.pose.actionSeconds,data->animationSpeed,&entry.pose.options,mImpl->frameMasks))
        {
            mImpl->frameMasks.clear();mImpl->framePlants.clear();return false;
        }
        const auto generation=uint32_t(board->mPlants.DataArrayGetID(plant));
        const auto anchor=mImpl->grabAnchors.find(generation);const char* state=nullptr;float seconds=0;
        entry.overlay=!visual.grabSpritePaths.empty()&&anchor!=mImpl->grabAnchors.end()&&anchor->second.hasOrder&&
            GetNativeWater268GrabVisualPose(plant,state,seconds);
        if(entry.overlay)entry.order=anchor->second.order+1;
        if(IsNativeSourceIFVIronPuff942_41(plant)&&data->sourceIFVIronPuff942_41.heartActive){entry.overlay=entry.ifvHeart942=true;entry.order=data->sourceIFVIronPuff942_41.heartOrder;}
        if(data->kind==937)
        {
            const auto* laser=GetNativeWorld269PlantState(plant);int row=plant->mRow;float x=0,y=0;
            const bool connected=laser&&laser->connected;
            entry.laser=laser&&(IsNativeSourceLaserUmbrella937_41(plant)?GetNativePlantData(plant)->sourceLaserUmbrella937_41.activeChannels!=0:(!connected||Laser269Main(plant)));
            if(entry.laser)
            {if(connected)GetNativeLaserConnections269BallPoint(plant,x,y,row);
             for(unsigned i=0;i<8;++i){float tx=0,ty=0;int targetRow=0;if(GetNativeLaser269Segment(plant,i,x,y,tx,ty,targetRow))row=(std::max)(row,targetRow);}
             entry.overlay=true;entry.order=Board::MakeRenderOrder(IsNativeSourceLaserUmbrella937_41(plant)?RENDER_LAYER_PLANT:RENDER_LAYER_PARTICLE,row,0);}
        }
        mImpl->framePlants.emplace(generation,std::move(entry));
    }
    if(auto* captures=GetNativeCapturedPlants314(board))if(!captures->CollectMasks(graphics,mImpl->frameMasks))return false;
    for(const auto& mask:mImpl->frameMasks)mImpl->frameMaskViews.push_back(mask.View());
    mImpl->frameBoard=board;mImpl->frameDestination=graphics->mDestImage;mImpl->frameScope=scope;
    return true;
}

bool NativeVisuals::PlantOverlayOrder(Plant* plant,int& order) const
{
    if(!mImpl||!plant||mImpl->frameBoard!=plant->mBoard||mImpl->Held(plant))return false;
    // Real magnets retain their existing native item pass unchanged.
    if(plant->mSeedType==SEED_MAGNETSHROOM||plant->mSeedType==SEED_GOLD_MAGNET)return false;
    const auto found=mImpl->framePlants.find(uint32_t(plant->mBoard->mPlants.DataArrayGetID(plant)));
    if(found==mImpl->framePlants.end()||!found->second.overlay)return false;
    order=found->second.order;return true;
}

void NativeVisuals::ConfirmPlantOverlayQueued(Plant* plant)
{
    int order=0;if(!PlantOverlayOrder(plant,order))return;
    mImpl->framePlants.at(uint32_t(plant->mBoard->mPlants.DataArrayGetID(plant))).overlayQueued=true;
}

bool NativeVisuals::DrawPlantOverlay(Sexy::Graphics* graphics,Plant* plant) const
{
    int order=0;if(!graphics||!PlantOverlayOrder(plant,order)||graphics->mDestImage!=mImpl->frameDestination)return false;
    const auto generation=uint32_t(plant->mBoard->mPlants.DataArrayGetID(plant));const auto& entry=mImpl->framePlants.at(generation);
    if(!entry.overlayQueued)return false;
    if(entry.laser)return DrawLaser269(graphics,plant);
    const auto* data=GetNativePlantData(plant);if(!data)return true;
    const auto visual=mImpl->plants.find(data->kind);if(visual==mImpl->plants.end())return true;
    auto options=entry.pose.options;options.useWorldMaskScope=true;options.maskScope=mImpl->frameScope;
    options.worldMasks=mImpl->frameMaskViews;options.spritePathPrefix=entry.ifvHeart942?"heart":"Grab";
    visual->second->animation.DrawPose(graphics,entry.rootX-plant->mX,entry.rootY-plant->mY,kNativePixelsPerWorldUnit/100.f,
        entry.pose.baseState,entry.pose.baseSeconds,entry.pose.actionState,entry.pose.actionSeconds,data->animationSpeed,&options);
    return true;
}

bool BeginNativeFusionWorldFrame(Sexy::Graphics* graphics,Board* board)
{
    auto* context=GetNativeContext(board);return context&&context->visuals&&context->visuals->BeginWorldFrame(graphics,board);
}
void EndNativeFusionWorldFrame(Board* board)
{
    auto* context=GetNativeContext(board);if(context&&context->visuals)context->visuals->EndWorldFrame(board);
}
bool GetNativeFusionPlantOverlayOrder(Plant* plant,int& order)
{
    auto* context=plant?GetNativeContext(plant->mBoard):nullptr;
    return context&&context->visuals&&context->visuals->PlantOverlayOrder(plant,order);
}
void ConfirmNativeFusionPlantOverlayQueued(Plant* plant)
{
    auto* context=plant?GetNativeContext(plant->mBoard):nullptr;
    if(context&&context->visuals)context->visuals->ConfirmPlantOverlayQueued(plant);
}
bool DrawNativeFusionPlantOverlay(Sexy::Graphics* graphics,Plant* plant)
{
    auto* context=plant?GetNativeContext(plant->mBoard):nullptr;
    return context&&context->visuals&&context->visuals->DrawPlantOverlay(graphics,plant);
}

bool NativePlantVisualStateSupported(const Plant* plant,std::string* error)
{
    const auto* data=GetNativePlantData(plant);bool okay=true;const char* why="";
    if(data&&data->kind==1104&&!FusionUsesSource41Plant(1104)&&GetNativeFireLightLevel(plant)!=0)
    {okay=false;why="source1104 visual admission is ordinary-light0 only; light/Meteorite particle branches pending";}
    if(data&&data->kind==1089&&!FusionUsesSource41Plant(data->kind)&&data->damageStage!=0)
    {okay=false;why="source1089 visual admission is damage-stage0 only; active damage-dust branches pending";}
    if(error)*error=why;return okay;
}

bool NativeVisuals::DrawPlant(Sexy::Graphics* graphics, Plant* plant) const
{
    if (!mImpl || !graphics || !plant) return false;
    const NativePlantData* data = GetNativePlantData(plant);
    if (!data) return false;
    std::string stateError;
    if(!NativePlantVisualStateSupported(plant,&stateError))
    {LawnNet::NetTrace("Fusion native visual state refused kind=%u id=%u error=%s",data->kind,plant->mNetId,stateError.c_str());return true;}
    const auto found = mImpl->plants.find(IsNativeRollingActor269(plant)?GetNativeRollingActor269ArtworkKind(plant):data->kind);
    if (found == mImpl->plants.end()) return false;
    const auto& visual = *found->second;
    if (!std::isfinite(data->idleSeconds) || !std::isfinite(data->shootSeconds)) return true;
    // Plant::Draw is called between the real entity's BeginDraw/EndDraw. Keep
    // these coordinates local; do not add Board/camera/entity translation again.
    float groundX = 0.0f, groundY = 0.0f;
    Sexy::Graphics sourceCrushedGraphics(*graphics);
    if(data->crushFlags366&2){groundX=data->crushShadowX366;groundY=data->crushShadowY366-SourceUnderlayerCarrierHeight377(plant);
        sourceCrushedGraphics.SetScale(1.f,.3f,groundX-plant->mX,groundY-plant->mY);graphics=&sourceCrushedGraphics;}
    else {if (!SourcePlantVisualGround377(plant,groundX,groundY)) return false;plant->DrawShadow(graphics);}
    if (plant->IsOnBoard())
        if (auto* pumpkin = plant->mBoard->GetPumpkinAt(plant->mPlantCol,plant->mRow); pumpkin && PumpkinBackOwner(pumpkin) == plant)
        {
            Sexy::Graphics back(*graphics);
            back.mTransX += pumpkin->mX-plant->mX;
            back.mTransY += pumpkin->mY-plant->mY;
            DrawPumpkinBack(&back,pumpkin);
        }
    if (!plant->IsOnBoard() && visual.pumpkin) DrawPumpkinBack(graphics,plant);
    // Native Plant::Draw adds shake to the body after drawing the shadow.
    groundX += plant->mShakeOffsetX-plant->mX;
    groundY += plant->mShakeOffsetY-plant->mY;
    Impl::PlantPose pose;
    const auto frame=mImpl->framePlants.find(uint32_t(plant->mBoard->mPlants.DataArrayGetID(plant)));
    const bool inWorld=mImpl->frameBoard==plant->mBoard&&mImpl->frameDestination==graphics->mDestImage&&
        plant->IsOnBoard()&&!mImpl->Held(plant)&&frame!=mImpl->framePlants.end();
    if(inWorld)
    {
        pose=frame->second.pose;pose.options.useWorldMaskScope=true;pose.options.maskScope=mImpl->frameScope;
        pose.options.worldMasks=mImpl->frameMaskViews;
        if(frame->second.overlayQueued&&!frame->second.laser)pose.options.hiddenNodePaths.push_back(frame->second.ifvHeart942?"heart":"Grab");
    }
    else if(!mImpl->BuildPlantPose(plant,visual,pose))return true;
    if(data->crushFlags366&2)pose.options.hiddenNodePaths.push_back("Shadow");
    if(data->kind==937&&(!inWorld||!frame->second.overlayQueued))DrawLaser269(graphics,plant);
    // SetAbstractPlant disables actual SpriteRenderer components. GameObjects,
    // colliders, controllers, source shadows and all gameplay remain alive.
    if(data->sourceAbstract210_41.applied)for(const auto&path:visual.capturedSpritePaths314)pose.options.spriteEnabledOverrides.push_back({path,false});
    visual.animation.DrawPose(graphics,
        groundX-visual.shadowX*kNativePixelsPerWorldUnit,
        groundY+visual.shadowY*kNativePixelsPerWorldUnit,
        kNativePixelsPerWorldUnit/100.0f, pose.baseState, pose.baseSeconds,
        pose.actionState, pose.actionSeconds, data->animationSpeed, &pose.options);
    if(IsNativeSourceLaserUmbrella937_41(plant)&&FONT_DWARVENTODCRAFT18){
        const auto*w=GetNativeWorld269PlantState(plant);if(w){Sexy::Graphics label(*graphics);label.SetFont(FONT_DWARVENTODCRAFT18);label.SetColor(Sexy::Color(220,245,255));
            label.DrawString(Sexy::StrFormat(_S("%d/%d"),data->sourceAttributeCount41,w->maximumEnergy),int(groundX)-plant->mX-20,int(groundY)-plant->mY+20);}}
    if(visual.rig993){
        SourceRigInput41 input;NativeRigFrame41 rigFrame;std::string error;
        if(mImpl->BuildHypnoRigInput993_41(plant,visual,input)&&visual.rig993->Evaluate(input,data->sourceHypnoCattailRig993_41,rigFrame,error)){
            Sexy::Graphics rigGraphics(*graphics);const auto&rgba=pose.options.colorMultiplierRGBA;const auto old=graphics->mColorizeImages?graphics->mColor:Sexy::Color::White;
            rigGraphics.SetColorizeImages(true);rigGraphics.SetColor(Sexy::Color(old.mRed*rgba[0]/255,old.mGreen*rgba[1]/255,old.mBlue*rgba[2]/255,old.mAlpha*rgba[3]/255));
            (void)visual.rig993->Draw(&rigGraphics,rigFrame,{kNativePixelsPerWorldUnit,0,0,-kNativePixelsPerWorldUnit,-double(plant->mX),-double(plant->mY)},1,error);
        }
        if(!error.empty())LawnNet::NetTrace("Source993/994 rig draw refused kind=%u error=%s",data->kind,error.c_str());
    }
    DrawSourceVisualPlantPairImages41(graphics,plant);
    (void)DrawNativeSourceAbstractPlant210_41(plant,graphics);
    return true;
}

bool NativeVisuals::DrawPumpkinBack(Sexy::Graphics* graphics, Plant* pumpkin) const
{
    if (!mImpl || !graphics || !pumpkin) return false;
    const auto* data = GetNativePlantData(pumpkin);
    if(data&&data->sourceAbstract210_41.applied)return true;
    const auto found = data ? mImpl->plants.find(data->kind) : mImpl->plants.end();
    if (found == mImpl->plants.end() || !found->second->pumpkin) return false;
    const auto& visual = *found->second;
    if (!std::isfinite(data->idleSeconds) || !std::isfinite(data->animationSpeed)) return true;
    float x = 0, y = 0;
    if (!SourcePlantVisualGround377(pumpkin,x,y)) return false;
    x += pumpkin->mShakeOffsetX-pumpkin->mX;
    y += pumpkin->mShakeOffsetY-pumpkin->mY;
    Impl::PlantPose pose;
    if(!mImpl->BuildPlantPose(pumpkin,visual,pose))return true;
    auto options=std::move(pose.options);
    options.hiddenNodePaths.erase(std::remove(options.hiddenNodePaths.begin(),options.hiddenNodePaths.end(),"pumpkin_back"),options.hiddenNodePaths.end());
    options.hiddenNodePaths.insert(options.hiddenNodePaths.end(),visual.pumpkinBackOptions.hiddenNodePaths.begin(),visual.pumpkinBackOptions.hiddenNodePaths.end());
    visual.animation.DrawPose(graphics,x-visual.shadowX*kNativePixelsPerWorldUnit,
        y+visual.shadowY*kNativePixelsPerWorldUnit,kNativePixelsPerWorldUnit/100.0f,
        pose.baseState,pose.baseSeconds,pose.actionState,pose.actionSeconds,data->animationSpeed,&options);
    return true;
}

float NativeVisuals::SourceProjectileAnimationDuration41(uint16_t kind) const
{
    if(!mImpl||(kind!=105&&kind!=109&&kind!=110))return 0;
    const auto found=mImpl->projectiles.find(kind);
    return found==mImpl->projectiles.end()?0:found->second->animation.GetStateDurationSeconds(found->second->state);
}
bool NativeVisuals::SourceProjectileRect41(const Projectile* p,Sexy::Rect& out) const
{
    const auto* data=GetNativeProjectileData(p);
    if(!mImpl||!p||p->mDead||!data||(data->kind!=90&&data->kind!=95&&data->kind!=8&&data->kind!=9&&data->kind!=105&&data->kind!=108&&data->kind!=109&&data->kind!=177&&!FindGeneratedKernel41(data->kind)&&!FindGeneratedLobber41(data->kind)))return false;
    if(data->kind==8&&!IsNativeSource41Projectile(p))return false;
    if(data->kind==9&&!IsNativeSourcePuff41Projectile(p))return false;
    if((FindGeneratedKernel41(data->kind)||FindGeneratedLobber41(data->kind))&&!data->sourceRevision41)return false;
    const auto found=mImpl->projectiles.find(data->kind);
    if(found==mImpl->projectiles.end())return false;
    const auto& visual=*found->second;
    const float elapsed=data->kind==8?p->mProjectileAge*.01f:
        p->mRotation*SourceProjectileAnimationDuration41(data->kind)/float(2*3.14159265358979323846);
    auto queryOptions=visual.options;
    if(data->sourceRevision41&&SourceUltimateMelon914Bullet41(data->kind))queryOptions.rootScaleMultiplier=data->sourceProjectileScale41/((data->kind==159||data->kind==216)?.3f:.4f);
    if(data->sourceRevision41&&data->kind==176){queryOptions.rootScaleMultiplier=data->sourceProjectileScale41/.4f;queryOptions.nodeActivityOverrides.push_back({"Sprite/Bullet_BlackHole_gold",false});}
    FusionAnimationBoxCollider303 box;
    if(!visual.animation.TryGetBoxCollider303(visual.sourceBox41,box,visual.state,elapsed,nullptr,-1,1,&queryOptions)||
        !box.enabled||!box.nodeActive)return false;
    // This source box already composes prefab TRS. The native phase rotation
    // belongs to Animator timing and must never rotate the physics root.
    const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
    const float cx=p->mPosX+20,cy=p->mPosY+p->mPosZ+20;
    const int left=int(std::floor(cx+box.aabb[0]*px)),top=int(std::floor(cy-box.aabb[3]*py));
    out=Sexy::Rect(left,top,int(std::ceil(cx+box.aabb[2]*px))-left,int(std::ceil(cy-box.aabb[1]*py))-top);
    return out.mWidth>0&&out.mHeight>0;
}
bool GetNativeSource41ProjectileRect(const Projectile* p,Sexy::Rect& out)
{
    const auto*d=GetNativeProjectileData(p);
    if(p&&d&&d->sourceRevision41&&(d->kind==265||d->kind==267)){
        const float radius=.32f*(std::max)(d->sourcePultSprite41.x,d->sourcePultSprite41.y);const float py=float(GetNativeFusionPixelsY(p->mBoard));
        const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;const int left=int(std::floor(x-radius*kFusionBasePixelsX)),top=int(std::floor(y-radius*py));
        out=Sexy::Rect(left,top,int(std::ceil(x+radius*kFusionBasePixelsX))-left,int(std::ceil(y+radius*py))-top);return true;
    }
    const auto* context=GetNativeContext(p?p->mBoard:nullptr);
    return context&&context->visuals&&context->visuals->SourceProjectileRect41(p,out);
}
namespace {
SourceFrozenBulletLayer41 OwnProjectileLayer41(uint16_t model,const char*state,float seconds,const FusionAnimationDrawOptions&o,float x,float y,float pixels)
{
 SourceFrozenBulletLayer41 l;l.modelKind=model;l.pose.baseState=state?state:"";l.pose.baseSeconds=seconds;l.pose.options=OwnCapturedSourceOptions314(o);l.placement={pixels,0,0,-pixels,x,y};
 if(o.useBoardBasis)for(size_t i=0;i<4;++i)l.placement[i]=o.boardBasis[i];l.localScales=o.nodeLocalScales;l.localRotations=o.nodeLocalRotations;l.spriteColors=o.spriteColorOverrides;
 l.brightness=o.brightnessGain;l.shootSpeed=o.shootSpeed;l.potShootSpeed=o.potShootSpeed;l.rollSpeed=o.rollSpeed;l.maskInteraction=o.spriteMaskInteraction41;return l;
}
FusionAnimationDrawOptions ProjectileLayerOptions41(const SourceFrozenBulletLayer41&l)
{auto o=DrawCapturedSourceOptions314(l.pose.options);o.nodeLocalScales=l.localScales;o.nodeLocalRotations=l.localRotations;o.spriteColorOverrides=l.spriteColors;o.brightnessGain=l.brightness;o.shootSpeed=l.shootSpeed;o.potShootSpeed=l.potShootSpeed;o.rollSpeed=l.rollSpeed;o.spriteMaskInteraction41=l.maskInteraction;return o;}
}
bool NativeVisuals::BuildProjectilePose41(Projectile* projectile,SourceFrozenBulletVisual41&out,float&centerX,float&centerY) const
{
    out={};if (!mImpl || !projectile) return false;
    if(GetNativeWorldRemainder269AuxState(projectile))return false;
    const auto* data = GetNativeProjectileData(projectile);
    if (!data) return false;
    const bool typedStar=GetNativeStar269ProjectileState(projectile)!=nullptr;
    const bool hotPea=data->kind==0 && data->fireState>0 && data->fireState<=3;
    const auto found = mImpl->projectiles.find(hotPea?uint16_t(24+data->fireState):data->kind);
    if (found == mImpl->projectiles.end()) return false;
    const auto& visual = *found->second;
    centerX=centerY=0;
    const auto* lobber = FindFusionLobberProjectileTraits(data->kind);
    const bool planar=((data->kind==58||data->kind==59)&&data->specialType==13)||(data->kind==101&&data->specialType==17);
    const bool squashImage=data->kind==28||data->kind==32||data->kind==36;
    if(IsNativeStar269Projectile(projectile))GetNativeStar269ProjectileCenter(projectile,centerX,centerY);
    else if(data->kind==91||planar||squashImage||IsNativeWater268Projectile(projectile)||IsNativeChomper268Projectile(projectile)||IsNativeCannon268Kernel(projectile))
    {centerX=projectile->mPosX+20;centerY=projectile->mPosY+20;}
    else if(IsNativeCannon268Projectile(projectile)) GetNativeCannon268ProjectileCenter(projectile,centerX,centerY);
    else if (!(IsNativeShooterBatchProjectile(projectile) ? GetNativeShooterBatchProjectileCenter(projectile,centerX,centerY) :
        IsNativeFireActionProjectile(projectile) ? GetNativeFireActionProjectileCenter(projectile,centerX,centerY) :
        lobber ? GetNativeLobberProjectileCenter(projectile, centerX, centerY) :
        data->kind == 2 || data->kind == 4 || data->kind == 5 || data->kind == 6 ? GetNativeRollingProjectileCenter(projectile, centerX, centerY) :
        IsNativeBatchProjectile(projectile) ? GetNativeBatchProjectileCenter(projectile,centerX,centerY) :
        IsNativeRecipientProjectile(projectile) ? GetNativeRecipientProjectileCenter(projectile,centerX,centerY) :
        GetNativeTimedPeaProjectileCenter(projectile, centerX, centerY)))
    {
        // Loaded source bodies share the native center even when their gameplay
        // family has no specialized center query (ordinary Sun/Puff, for example).
        if(!NativeProjectileMetadataValid(*data,projectile->mProjectileType,projectile->mMotionType))return true;
        centerX=projectile->mPosX+20;
        centerY=projectile->mPosY+projectile->mPosZ+20;
        if(!std::isfinite(centerX)||!std::isfinite(centerY))return true;
    }
    if (hotPea)
    {
        auto options=visual.options; options.rootFlipX=data->specialType==1;
        out.layers.push_back(OwnProjectileLayer41(uint16_t(24+data->fireState),visual.state,projectile->mProjectileAge*.01f,options,centerX,centerY,kNativePixelsPerWorldUnit*(data->effectVariant==1?.75f:1.f)));
        return true;
    }
    const bool converted=IsNativeSourceUltimateTorchConverted41(projectile);
    const bool source41Clock=!converted&&(data->kind==105||data->kind==109||data->kind==110);
    const float elapsed = (converted||NativeSourceHamburger243ProjectileTuple41(*data)||(data->sourceRevision41&&data->kind==165))?projectile->mProjectileAge*.01f:source41Clock?projectile->mRotation*SourceProjectileAnimationDuration41(data->kind)/float(2*3.14159265358979323846):
        data->kind==8?(data->specialType==16?0.f:projectile->mProjectileAge*.01f):data->kind == 12 || data->kind == 4 || data->kind == 5 || data->kind == 6 || data->kind == 20 || data->kind == 35 || data->kind == 87 ? projectile->mProjectileAge*.01f : visual.radiansPerSecond == 0.0f ? 0.0f : projectile->mRotation/visual.radiansPerSecond;
    auto options = visual.options;
    if(SourceSquashDoomClass41(data->kind))options.rootScaleMultiplier=data->sourceProjectileScale41/.061242823f;
    if(converted){options.rootScaleMultiplier=data->sourceProjectileScale41/SourceUltimateTorchPrefabScale41(data->kind);options.nodeRotations.push_back({"",projectile->mRotation,true});}
    if(data->sourceRevision41&&SourceUltimateMelon914Bullet41(data->kind))options.rootScaleMultiplier=data->sourceProjectileScale41/((data->kind==159||data->kind==216)?.3f:.4f);
    if(data->sourceRevision41&&data->kind==176){options.rootScaleMultiplier=data->sourceProjectileScale41/.4f;options.nodeActivityOverrides.push_back({"Sprite/Bullet_BlackHole_gold",false});}
    if(data->kind==127)
    {options.useBoardBasis=true;options.boardBasis={kFieldPixelsX,0,0,-float(GetNativeFusionPixelsY(projectile->mBoard))};}
    if(data->sourceRevision41&&data->kind==3&&data->lastTorchId&&data->lastTorchToken)options.rootScaleMultiplier=.8f; // SetCherry copies source1/105 localScale.2 over source3 default.25.
    if(data->kind==105)
    {
        options.extraStates.push_back({"Center::FirePeaIdle",elapsed,1});
        const float angle=std::atan2(-(projectile->mVelY+projectile->mVelZ)/float(GetNativeFusionPixelsY(projectile->mBoard)),projectile->mVelX/float(kFusionBasePixelsX));
        options.nodeRotations.push_back({"Center",angle,true});
    }
    if(data->kind==91)
    {centerY+=projectile->mPosZ;options.useBoardBasis=true;options.boardBasis={kFieldPixelsX,0,0,-float(GetNativeFusionPixelsY(projectile->mBoard))};
     options.nodeRotations.push_back({"",projectile->mRotation,true});}
    if(data->kind==11&&data->effectVariant==1)
        options.spriteReplacements.push_back({"",visual.heatedSprite,1,1,1,false});
    if(data->sourceRevision41&&data->kind==50&&data->sourceFromType41==-1)
        options.nodeRotations.push_back({"Center",data->sourceMovingWay41==6?float(3.14159265358979323846):0.f,true});
    if(NativeSourceHamburger243ProjectileTuple41(*data)&&SourceHamburger243FirePayload41(data->kind)){
        const float angle=std::atan2(-(projectile->mVelY+projectile->mVelZ)/float(GetNativeFusionPixelsY(projectile->mBoard)),projectile->mVelX/float(kFusionBasePixelsX));
        options.nodeRotations.push_back({"Center",angle,true});
    }
    if(data->sourceRevision41&&data->kind==152){options.nodeRotations.push_back({"GameObject",projectile->mRotationSpeed,false});options.nodeRotations.push_back({"GameObject_1",projectile->mRotationSpeed,false});}
    if(data->kind==51)options.nodeRotations.push_back({"",projectile->mRotation,true});
    if(data->kind==8&&data->specialType==16){options.nodeRotations.push_back({"",projectile->mRotation,true});for(const char* node:{"Sun1","Sun2","Sun3"})options.nodeRotations.push_back({node,projectile->mRotationSpeed,false});}
    if(data->kind==38&&!data->effectVariant)options.colorMultiplierRGBA={69,26,0,255}; // Source(.27,.1,0,1).
    if(data->sourceRevision41&&(data->kind==265||data->kind==267))options.nodeLocalScales.push_back({"",{data->sourcePultSprite41.x,data->sourcePultSprite41.y,1.f}});
    if(data->sourceRevision41&&data->kind==268){options.nodeLocalScales.push_back({"Sprite",{data->sourcePultSprite41.x,data->sourcePultSprite41.y,1.f}});options.nodeRotations.push_back({"Sprite",data->sourcePultSprite41.angle+projectile->mRotation,true});}
    else if(data->sourceRevision41&&data->kind==111)options.nodeRotations.push_back({"Sprites",projectile->mRotation,true});
    else if(data->sourceRevision41&&FindGeneratedLobber41Shape(data->kind))options.nodeRotations.push_back({FindGeneratedLobber41Shape(data->kind)->rotatingNode,projectile->mRotation});
    else if ((lobber && lobber->sourceRotation)||FindGeneratedKernel41(data->kind)) options.nodeRotations.push_back({"Sprite", projectile->mRotation});
    if(IsNativeCannon268Projectile(projectile)&&!(data->sourceRevision41&&data->sourceMovingWay41==8))
    {
        options.nodeRotations.push_back({"Sprite",projectile->mRotation,true});
        if(projectile->mRotation==kFusionCannon268DownRotation)
        {
            options.hiddenNodePaths.erase(std::remove(options.hiddenNodePaths.begin(),options.hiddenNodePaths.end(),"Shadow"),options.hiddenNodePaths.end());
            options.nodeActivityOverrides.push_back({"Shadow",true});
        }
    }
    if(data->sourceRevision41&&data->sourceFromType41==312&&(data->kind==261||data->kind==262))options.nodeRotations.push_back({"",projectile->mRotation,true});
    if(data->sourceRevision41&&data->kind==37&&data->sourceFromType41==1076)
        options.nodeRotations.push_back({"",projectile->mRotation,true});
    if(data->kind==256)options.nodeRotations.push_back({"Sprite",projectile->mRotation,true});
    if(data->kind==80) options.nodeRotations.push_back({"Sprite",projectile->mRotation,true});
    if(data->kind==94)
    {
        options.nodeRotations.push_back({"",projectile->mRotation,true});
        options.nodeRotations.push_back({"image",projectile->mRotationSpeed,true});
    }
    if(!typedStar&&(data->kind==41||data->kind==42))
        options.nodeRotations.push_back({"ProjectileStar",projectile->mRotationSpeed,true});
    if(!typedStar&&IsNativeWater268Projectile(projectile)&&data->kind!=29&&data->kind!=32)
        options.nodeRotations.push_back({"",projectile->mRotation,true});
    if(squashImage)
    {
        float x=0,y=0;
        if(visual.animation.TryGetNodeOffset("Image",x,y,visual.state,elapsed,nullptr,-1,1,&options))
            options.nodeWorldPositions.push_back({"Image",x,y-projectile->mPosZ/kNativePixelsPerWorldUnit});
    }
    if(typedStar)
    {
        options.nodeRotations.push_back({"",projectile->mRotation,true});
        options.nodeRotations.push_back({data->kind==190?"card4":data->kind==189?"GameObject":"ProjectileStar",projectile->mRotationSpeed,true});
        if(data->sourceRevision41&&data->kind==189){options.nodeActivityOverrides.push_back({"GameObject/card1",data->effectVariant==0});options.nodeActivityOverrides.push_back({"GameObject/card2",data->effectVariant==1});}
    }
    else if (data->kind == 39 || data->kind == 40 || data->kind == 46)
    {
        const float rootAngle = std::atan2(-projectile->mVelY/kFieldPixelsY,projectile->mVelX/kFieldPixelsX);
        options.nodeRotations.push_back({"",rootAngle});
        options.nodeRotations.push_back({"ProjectileStar",projectile->mRotation});
    }
    if (data->kind == 102) options.nodeRotations.push_back({"",-projectile->mRotation});
    if (!visual.variantSprites.empty())
    {
        if (data->effectVariant >= visual.variantSprites.size()) return true;
        options.spriteReplacements.push_back({visual.variantNodePath,visual.variantSprites[data->effectVariant],1.0f,1.0f,1.0f,false});
    }
    out.layers.push_back(OwnProjectileLayer41(data->kind,visual.state,elapsed,options,centerX,centerY,kNativePixelsPerWorldUnit*(data->kind==97?1.7f/1.5062028f:1.f)));
    const auto generation=projectile->mBoard->mProjectiles.DataArrayGetID(projectile);
    if(data->kind==87&&data->fireState==1)
    {
        const auto effect=mImpl->projectiles.find(88);
        if(effect!=mImpl->projectiles.end())
        {
            const int age=projectile->mProjectileAge;
            auto clock=mImpl->attachedClocks.try_emplace(generation,Impl::AttachedClock{age,age}).first;
            if(age<clock->second.lastAge)clock->second.firstAge=age;
            clock->second.lastAge=age;
            // First observed conversion is a presentation epoch. The native
            // projectile clock freezes with pause; late-join source phase is not serialized.
            const float seconds=(age-clock->second.firstAge)*.01f;
            out.layers.push_back(OwnProjectileLayer41(88,effect->second->state,seconds,effect->second->options,centerX,centerY,kNativePixelsPerWorldUnit));
        }
    }
    else mImpl->attachedClocks.erase(generation);
    return true;
}

bool NativeVisuals::DrawProjectile(Sexy::Graphics*g,Projectile*p)const
{
 if(!mImpl||!g||!p)return false;if(GetNativeWorldRemainder269AuxState(p))return DrawWorldRemainderAux(g,p);
 SourceFrozenBulletVisual41 pose;float x=0,y=0;if(!BuildProjectilePose41(p,pose,x,y))return false;
 for(const auto&l:pose.layers){const auto found=mImpl->projectiles.find(l.modelKind);if(found==mImpl->projectiles.end())return false;auto o=ProjectileLayerOptions41(l);o.useBoardBasis=true;o.boardBasis={l.placement[0],l.placement[1],l.placement[2],l.placement[3]};
  found->second->animation.DrawPose(g,l.placement[4]-p->mX,l.placement[5]-p->mY,1,l.pose.baseState.c_str(),l.pose.baseSeconds,nullptr,-1,1,&o);}
 return true;
}
bool NativeVisuals::CaptureProjectileVisual41(Projectile*p,SourceFrozenBulletVisual41&out,float&rootX,float&rootY)const
{
 SourceFrozenBulletVisual41 pose;float x=0,y=0;if(!BuildProjectilePose41(p,pose,x,y)||pose.layers.empty())return false;
 const auto&first=pose.layers.front();const auto found=mImpl->projectiles.find(first.modelKind);if(found==mImpl->projectiles.end())return false;auto o=ProjectileLayerOptions41(first);std::array<float,6>root;
 if(!found->second->animation.TryGetNodeTransform("",root,first.pose.baseState.c_str(),first.pose.baseSeconds,nullptr,-1,1,&o))return false;
 const auto&a=first.placement;rootX=a[4]+a[0]*root[4]+a[2]*root[5];rootY=a[5]+a[1]*root[4]+a[3]*root[5];
 pose.rootBasis={a[0]*root[0]+a[2]*root[1],a[1]*root[0]+a[3]*root[1],a[0]*root[2]+a[2]*root[3],a[1]*root[2]+a[3]*root[3]};
 for(auto&l:pose.layers){l.placement[4]-=rootX;l.placement[5]-=rootY;l.pose.options.hiddenNodePaths.push_back("Shadow");}
 if(!SourceFrozenBulletVisual41Valid(pose))return false;out=std::move(pose);return true;
}
bool NativeVisuals::DrawFrozenProjectileVisual41(Sexy::Graphics*g,const SourceFrozenBulletVisual41&pose,float x,float y,float sx,float sy,float alpha,float radians)const
{
 if(!mImpl||!g||!SourceFrozenBulletVisual41Valid(pose))return false;const auto&r=pose.rootBasis;const float det=r[0]*r[3]-r[1]*r[2];
 // Conjugating the local scale about the retained root preserves its original
 // current rotation/TRS, instead of rebuilding a frozen GO at prefab idle.
 const float c=std::cos(radians),v=std::sin(radians),a=r[0]*c*sx+r[2]*v*sx,b=r[1]*c*sx+r[3]*v*sx,d=-r[0]*v*sy+r[2]*c*sy,f=-r[1]*v*sy+r[3]*c*sy;const std::array<float,4>e{(a*r[3]-d*r[1])/det,(b*r[3]-f*r[1])/det,(-a*r[2]+d*r[0])/det,(-b*r[2]+f*r[0])/det};
 for(const auto&l:pose.layers){const auto found=mImpl->projectiles.find(l.modelKind);if(found==mImpl->projectiles.end())return false;auto o=ProjectileLayerOptions41(l);const auto&a=l.placement;o.useBoardBasis=true;o.boardBasis={e[0]*a[0]+e[2]*a[1],e[1]*a[0]+e[3]*a[1],e[0]*a[2]+e[2]*a[3],e[1]*a[2]+e[3]*a[3]};
  o.colorMultiplierRGBA[3]=int(float(o.colorMultiplierRGBA[3])*alpha);found->second->animation.DrawPose(g,x+e[0]*a[4]+e[2]*a[5],y+e[1]*a[4]+e[3]*a[5],1,l.pose.baseState.c_str(),l.pose.baseSeconds,nullptr,-1,1,&o);}
 return true;
}

bool NativeVisuals::DrawPortrait(Sexy::Graphics* graphics, uint16_t kind, const Sexy::Rect& bounds, int grayness, bool preserveTint) const
{
    if (!mImpl || !graphics || bounds.mWidth <= 0 || bounds.mHeight <= 0) return false;
    const auto found = mImpl->portraits.find(kind);
    if (found == mImpl->portraits.end()) return false;
    const int gray = std::clamp(grayness, 0, 255);
    const auto tint = preserveTint && graphics->mColorizeImages ? graphics->mColor : Sexy::Color::White;
    graphics->PushState();
    graphics->ClipRect(bounds);
    graphics->SetColorizeImages(true);
    graphics->SetColor(Sexy::Color(tint.mRed*gray/255, tint.mGreen*gray/255, tint.mBlue*gray/255, tint.mAlpha));
    const int side = (std::min)(bounds.mWidth, bounds.mHeight);
    const Sexy::Rect fitted(bounds.mX+(bounds.mWidth-side)/2, bounds.mY+(bounds.mHeight-side)/2, side, side);
    graphics->DrawImage(found->second.get(), fitted, Sexy::Rect(0, 0, kPortraitSize, kPortraitSize));
    graphics->PopState();
    return true;
}

void NativeVisuals::ReconcileField(Board* board)
{
    if(!mImpl||!board||!board->mApp||board->mApp!=mImpl->app||board->mApp->mBoard!=board)return;
    const auto* spec=SourceFieldSpec277(board);
    if(!spec||!NativeField41ModelHash(spec->scene))ReconcileNativeField41Particles(board,0,{},0);
    if(!spec)
    {ReconcileNativeField41Particles(board,0,{},0);ReconcileNativeField277Particle(board,0,false,0,0,0);return;}
    const uint8_t key=SourceFieldKey277(board);
    if(mImpl->fieldFailures.contains(key))
    {ReconcileNativeField41Particles(board,0,{},0);ReconcileNativeField277Particle(board,0,false,0,0,0);return;}
    auto found=mImpl->fieldBiomes.find(key);
    // Native resources finish loading after NativeContext construction. This
    // is a pending state, not a permanent source-resource failure.
    if(found==mImpl->fieldBiomes.end()&&!NativeFieldImage277(spec->scene))
    {ReconcileNativeField41Particles(board,0,{},0);ReconcileNativeField277Particle(board,0,false,0,0,0);return;}
    if(found==mImpl->fieldBiomes.end())
    {
    try
    {
        const auto path=PackageRoot()/spec->package/"animation.json";
        const Json package=ReadPackage(path);std::vector<int64_t> proof;std::string error;
        if(!EnsureNativeField277Resources(board,spec->scene,path.string(),proof,error))throw std::runtime_error(error);
        FusionAnimation background;LoadAnimation(background,board->mApp,path,proof,&package);
        const auto& nodes=package.at("nodes");const auto& root=nodes.at(package.at("root").get<int>()).at("position");
        const float rootX=root.at("x").get<float>(),rootY=root.at("y").get<float>();
        const auto& bounds=package.at("visualBounds");
        const float left=std::floor(bounds.at("minX").get<float>()*100.f),right=std::ceil(bounds.at("maxX").get<float>()*100.f);
        const float top=std::ceil(bounds.at("maxY").get<float>()*100.f),bottom=std::floor(bounds.at("minY").get<float>()*100.f);
        if(!std::isfinite(left+right+top+bottom+rootX+rootY)||left>=right||bottom>=top||right-left>4096||top-bottom>4096)
            throw std::runtime_error("invalid source biome field bounds");
        const Json* plane=nullptr;int planeNode=-1,planeCount=0;size_t sprites=0;
        for(const auto& sprite:package.at("sprites"))
        {
            const int index=sprite.at("node").get<int>();const auto nodePath=nodes.at(index).at("path").get<std::string>();
            if(nodePath.starts_with(std::string(spec->prefix)+"/"))
            {
                ++sprites;
                if(sprite.value("maskInteraction",0)!=0)throw std::runtime_error("source backdrop requires a live gameplay mask");
            }
            if(nodePath==spec->plane)
            {plane=&package.at("spriteVariants").at(sprite.at("guid").get<std::string>());planeNode=index;++planeCount;}
        }
        if(planeCount!=1||!plane)throw std::runtime_error("missing exact source biome plane");
        std::vector<int> ancestry;for(int n=planeNode;n>=0;n=nodes.at(n).at("parent").get<int>())ancestry.push_back(n);
        float planeX=0,planeY=0,scaleX=1,scaleY=1;
        for(auto n=ancestry.rbegin();n!=ancestry.rend();++n)
        {
            const auto& node=nodes.at(*n);const auto& rotation=node.at("rotation");
            if(std::abs(rotation.at("x").get<float>())+std::abs(rotation.at("y").get<float>())+std::abs(rotation.at("z").get<float>())>1e-5f)
                throw std::runtime_error("rotated source biome plane is not admitted");
            planeX+=scaleX*node.at("position").at("x").get<float>();planeY+=scaleY*node.at("position").at("y").get<float>();
            scaleX*=node.at("scale").at("x").get<float>();scaleY*=node.at("scale").at("y").get<float>();
        }
        const float ppu=plane->at("pixelsPerUnit").get<float>();
        const float width=plane->at("logicalSize").at("width").get<float>()*scaleX/ppu,height=plane->at("logicalSize").at("height").get<float>()*scaleY/ppu;
        const float planeLeft=planeX-plane->at("pivot").at("x").get<float>()*width;
        const float planeBottom=planeY-plane->at("pivot").at("y").get<float>()*height;
        const int rows=GetNativeFusionRowCount(board),pitch=rows==6||spec->scene==4?85:100;
        const float lawnBottom=float(board->GridToPixelY(0,rows-1)+pitch);
        const float gap=lawnBottom-FieldY277(board,planeBottom);
        if(ppu<=0||width<=0||height<=0||!std::isfinite(gap)||std::abs(gap)>100||
            FieldX(planeLeft)>kFieldLeft||FieldX(planeLeft+width)<kFieldRight)
            throw std::runtime_error("source biome field does not cover native10-column geometry");
        auto visual=std::make_unique<Impl::FieldVisual277>();visual->scene=spec->scene;
        visual->image=std::make_unique<Sexy::MemoryImage>(board->mApp);visual->image->Create(int(right-left),int(top-bottom));visual->image->Clear();
        Sexy::Graphics canvas(visual->image.get());canvas.SetLinearBlend(true);
        FusionAnimationDrawOptions options;options.spritePathPrefix=spec->prefix;
        background.DrawPose(&canvas,-left,top,1,spec->clip,0,nullptr,-1,1,&options);
        visual->matrix.LoadIdentity();visual->matrix.m00=kFieldPixelsX/100;visual->matrix.m11=float(GetNativeFusionPixelsY(board))/100;
        visual->matrix.m02=FieldX(rootX+(left+right)*.005f);visual->matrix.m12=FieldY277(board,rootY+(top+bottom)*.005f)+gap;
        if(spec->scene==2||spec->scene==3)
        {
            float x=0,y=0;bool active=false;const char* node="bg/bg/water/Particle System";
            if(!background.TryGetNodeOffset(node,x,y,spec->clip,0,nullptr,-1,1,&options)||
                !background.TryGetNodeActivity(node,active,spec->clip,0,nullptr,-1,1,&options)||!active)
                throw std::runtime_error("source biome water node is unavailable");
            visual->waterX=FieldX(rootX+x);visual->waterY=FieldY277(board,rootY+y)+gap;
        }
        if(NativeField41ModelHash(spec->scene))for(const auto& particle:kNativeField41Particles)if(particle.scene==spec->scene)
        {
            float x=0,y=0;bool active=false;
            if(!background.TryGetNodeOffset(particle.node,x,y,spec->clip,0,nullptr,-1,1,&options)||
                !background.TryGetNodeActivity(particle.node,active,spec->clip,0,nullptr,-1,1,&options))
                throw std::runtime_error("source41 field actual particle node unavailable");
            visual->field41.push_back({particle.component,FieldX(rootX+x),FieldY277(board,rootY+y)+gap,active});
        }
        const float fit=SourceFieldFit377(board,height);
        FitSourceFieldMatrix377(board,fit,lawnBottom,visual->matrix);
        if(spec->scene==2||spec->scene==3)FitSourceFieldPoint377(board,fit,lawnBottom,visual->waterX,visual->waterY);
        for(auto& anchor:visual->field41)FitSourceFieldPoint377(board,fit,lawnBottom,anchor.x,anchor.y);
        found=mImpl->fieldBiomes.emplace(key,std::move(visual)).first;
        LawnNet::NetTrace("Fusion field277 art ready background=%d package=%s sprites=%zu cells=10x%d nativeLawnBottom=%.3f baseShiftY=%.3f uniformFit=%.6f sourceViewportBottom=%d phase=0 sourceOnly=1",int(board->mBackground),spec->package,sprites,rows,lawnBottom,gap,fit,board->mApp->mHeight-(board->mApp->mDDInterface?board->mApp->mDDInterface->mWideScreenOffsetY:0));
    }
    catch(const std::exception& e)
    {
        mImpl->fieldFailures.emplace(key,e.what());ReconcileNativeField277Particle(board,0,false,0,0,0);
        LawnNet::NetTrace("Fusion field277 art refused background=%d error=%s nativeFallback=1",int(board->mBackground),e.what());return;
    }
    }
    if(found!=mImpl->fieldBiomes.end())
    {
        const auto& v=*found->second;
        ReconcileNativeField277Particle(board,v.scene,v.scene==2||v.scene==3,v.waterX,v.waterY,Board::MakeRenderOrder(RENDER_LAYER_UI_BOTTOM,0,1));
        if(NativeField41ModelHash(v.scene))ReconcileNativeField41Particles(board,v.scene,v.field41,Board::MakeRenderOrder(RENDER_LAYER_UI_BOTTOM,0,1));
    }
}
bool NativeVisuals::FieldCameraRange377(Board* board,int& minimum,int& maximum)
{
    if(!mImpl||!board||board->mApp!=mImpl->app||!SourceFieldSelected377(board))return false;
    // Fail closed at the normal, unpanned lawn while source metadata is invalid.
    // This query runs from the first native Board::Move, before any field draw.
    minimum=maximum=0;
    const uint8_t key=SourceFieldKey277(board);
    if(mImpl->fieldFrameFailures377.contains(key))return true;
    try
    {
        auto found=mImpl->fieldFrames377.find(key);const bool first=found==mImpl->fieldFrames377.end();
        if(found==mImpl->fieldFrames377.end())
        {
            const auto* spec=SourceFieldSpec277(board);
            found=mImpl->fieldFrames377.emplace(key,ReadSourceFieldFrame377(
                ReadPackage(PackageRoot()/(spec?spec->package:"background1")/"animation.json"),spec?spec->plane:"bg/bg",spec?spec->prefix:"bg")).first;
        }
        const auto& frame=found->second;const float fit=SourceFieldFit377(board,frame.planeHeight);
        const float left=SourceFieldFitX377(frame.left,fit),right=SourceFieldFitX377(frame.right,fit);
        const int wide=board->mApp->mDDInterface?board->mApp->mDDInterface->mWideScreenOffsetX:0;
        minimum=int(std::ceil(board->mApp->mWidth-wide-right));
        maximum=int(std::floor(-wide-left));
        if(minimum>0||maximum<0||minimum>maximum)
            throw std::runtime_error("source backdrop cannot cover this native viewport without scaling");
        if(first)LawnNet::NetTrace("Fusion source field camera ready background=%u boundsX=%.3f,%.3f viewport=%d wide=%d localRange=%d,%d canonicalRange=%d,%d uniformFit=%.6f sourceOnly=1",
            unsigned(key),left,right,board->mApp->mWidth,wide,minimum,maximum,BOARD_WIDTH-BOARD_IMAGE_WIDTH_OFFSET,BOARD_OFFSET,fit);
    }
    catch(const std::exception& e)
    {
        minimum=maximum=0;mImpl->fieldFrameFailures377.insert(key);
        LawnNet::NetTrace("Fusion source field camera refused background=%u error=%s unpanned=1",unsigned(key),e.what());
    }
    return true;
}

bool NativeVisuals::QueryField(const Board* board,NativeFieldView277& out) const
{
    out={};if(!mImpl||!board||!board->mApp||board->mApp!=mImpl->app)return false;
    out.background=uint8_t(board->mBackground);
    if(SourceFieldSpec277(board))
    {
        out.sourceSelected=true;const auto found=mImpl->fieldBiomes.find(SourceFieldKey277(board));
        out.artReady=found!=mImpl->fieldBiomes.end()&&found->second->image;
        QueryNativeField277Particle(board,out.waterResource,out.waterSystemId,out.waterX,out.waterY);return true;
    }
    if(board->mBackground!=BACKGROUND_1_DAY)return false;
    out.sourceSelected=!(board->mApp->mNetManager&&board->mApp->mNetManager->mConfig.mFusionClassicField);
    out.artReady=out.sourceSelected?bool(mImpl->fusionField):bool(mImpl->nativeField);return true;
}
void NativeVisuals::UpdateChooserPreview(Board* board)
{
    if(!mImpl||!board||board->mApp!=mImpl->app)return;
    auto* app=board->mApp;
    if(!app->IsFusionSourceAdventure()||app->mGameScene!=SCENE_LEVEL_INTRO||!app->mSeedChooserScreen)
    {
        mImpl->chooserModels377.reset();mImpl->chooserKinds377.clear();mImpl->chooserCycle377=0;
        mImpl->chooserClockLast377=0;mImpl->chooserSeconds377=0;
        mImpl->chooserProofLast377={};mImpl->chooserProofCount377={};
        return;
    }
    const uint32_t now=GetTickCount();
    if(mImpl->chooserClockLast377&&!app->GetDialogCount())
        mImpl->chooserSeconds377+=(std::min)(now-mImpl->chooserClockLast377,uint32_t(100))*.001f;
    mImpl->chooserClockLast377=now;
    if(app->GetDialogCount())return;
    const auto& session=app->mSourceAdventure;
    if(!session.run.level||!session.run.cycle)return;
    if(mImpl->chooserLevel377!=session.run.level||mImpl->chooserCycle377!=session.run.cycle||
        mImpl->chooserDifficulty377!=session.coopDifficulty)
    {
        mImpl->chooserLevel377=session.run.level;mImpl->chooserCycle377=session.run.cycle;
        mImpl->chooserDifficulty377=session.coopDifficulty;mImpl->chooserNext377=0;
        mImpl->chooserKinds377.clear();mImpl->chooserModels377=std::make_unique<NativeZombieVisuals>();
        FusionCampaign342Plan plan;std::string error;
        if(BuildFusionCampaign342Plan(session.run.level,session.run.cycle,plan,&error,session.coopDifficulty))
            mImpl->chooserKinds377=std::move(plan.possibleKinds);
        else LawnNet::NetTrace("Fusion chooser377 roster unavailable level=%u error=%s",session.run.level,error.c_str());
    }
    if(mImpl->chooserNext377<mImpl->chooserKinds377.size())
    {
        const uint16_t kind=mImpl->chooserKinds377[mImpl->chooserNext377++];std::string error;
        if(!mImpl->chooserModels377->EnsurePreview(app,kind,error))
            LawnNet::NetTrace("Fusion chooser377 model unavailable kind=%u error=%s",kind,error.c_str());
    }
}

void NativeVisuals::DrawChooserPreview(Sexy::Graphics* graphics,Board* board) const
{
    if(!graphics||!mImpl||!board||board->mApp!=mImpl->app||!mImpl->chooserModels377||
        board->mApp->mGameScene!=SCENE_LEVEL_INTRO||!board->mApp->mSeedChooserScreen||mImpl->chooserKinds377.empty())return;
    const int count=static_cast<int>(mImpl->chooserKinds377.size());
    const int columns=std::clamp((count+4)/5,1,5),rows=(count+columns-1)/columns;
    const bool source=SourceFieldSelected377(board);
    int yardLeft=0,yardWidth=240;
    if(source)
    {
        const auto found=mImpl->fieldFrames377.find(SourceFieldKey277(board));
        if(found==mImpl->fieldFrames377.end())return;
        const float fit=SourceFieldFit377(board,found->second.planeHeight);
        yardLeft=int(std::ceil(SourceFieldFitX377(kFieldRight,fit)))+12;
        yardWidth=int(std::floor(SourceFieldFitX377(found->second.right,fit)))-12-yardLeft;
        if(yardWidth<=columns*8)return;
    }
    const int cellWidth=yardWidth/columns,cellHeight=450/rows;
    const int width=(std::min)(140,cellWidth+16);
    const int height=(std::min)(160,cellHeight+20);
    if(width<=0||height<=0)return;
    const bool roof=board->StageHasRoof();
    // Cutscene time is milliseconds and stops when the chooser opens. This
    // local presentation clock keeps previews at normal speed in both phases.
    const float seconds=mImpl->chooserSeconds377;
    if(board->mApp->IsFusionValidationFixture())
    {
        const unsigned phase=board->mCutScene&&board->mCutScene->mSeedChoosing?1:0;
        const uint32_t now=GetTickCount();
        if(mImpl->chooserProofCount377[phase]<2&&(!mImpl->chooserProofLast377[phase]||now-mImpl->chooserProofLast377[phase]>=500))
        {
            mImpl->chooserProofLast377[phase]=now;++mImpl->chooserProofCount377[phase];
            LawnNet::NetTrace("SMOKE_CHOOSER_CLOCK phase=%s ms=%u seconds=%.6f cutsceneMs=%d models=%d preview=%dx%d",phase?"choosing":"pan",now,seconds,board->mCutScene?board->mCutScene->mCutsceneTime:0,count,width,height);
        }
    }
    for(int index=0;index<count;++index)
    {
        const int column=index%columns,row=index/columns;
        const int x=source?yardLeft+column*cellWidth+(cellWidth-width)/2:
            (roof?STREET_ZOMBIE_ROOF_START_X:STREET_ZOMBIE_START_X)+column*cellWidth;
        const int y=source?STREET_ZOMBIE_START_Y+row*cellHeight+(cellHeight-height)/2:
            STREET_ZOMBIE_START_Y+row*cellHeight+(column%2?30:0)-(roof?row*2-column*7+STREET_ZOMBIE_ROOF_OFFSET:0);
        mImpl->chooserModels377->DrawPreview(graphics,mImpl->chooserKinds377[index],Sexy::Rect(x,y,width,height),seconds);
    }
}

bool NativeVisuals::DrawField(Sexy::Graphics* graphics, Board* board, bool useClassicArt)
{
    const auto drawSourceLine41=[&](){
        FusionCampaign41Settings settings;
        if(!mImpl||!graphics||!board||!QueryNativeSourceCampaignSettings41(board,settings)||!settings.redLineVisible)return;
        try{
            if(!mImpl->sourceRedLine41){
                const auto path=PackageRoot()/"source-red-line41"/"animation.json";const auto source=ReadPackage(path);
                if(source.at("sourcePrefab")!="Resources/background/mapitem/RedLine.prefab"||!source.at("static").get<bool>()||
                   source.at("nodes").size()!=1||source.at("sprites").size()!=1||!source.at("ignoredBindings").empty()||!source.at("deferredComponents").empty())throw std::runtime_error("actual source RedLine hierarchy differs");
                auto model=std::make_unique<FusionAnimation>();LoadAnimation(*model,mImpl->app,path,{},&source);mImpl->sourceRedLine41=std::move(model);
            }
            const int column=settings.redLineColumn;
            if(column<1||column>=board->GetColumnCount())return;
            // SetRedLine481070 averages actual adjacent source column centers,
            // sets rootY=-.5 and renderer order=-199. Root localScale stays1.8.
            const float x=.5f*(board->GetCellCenterX(column-1,0)+board->GetCellCenterX(column,0));
            const float y=float(board->GridToPixelY(0,0)+50)+2.8f*float(GetNativeFusionPixelsY(board));
            FusionAnimationDrawOptions options;options.useBoardBasis=true;
            options.boardBasis={kFieldPixelsX,0,0,-float(GetNativeFusionPixelsY(board))};options.spriteSortingOverrides.push_back({"",0,-199});
            mImpl->sourceRedLine41->DrawPose(graphics,x,y,1,nullptr,0,nullptr,-1,1,&options);
        }catch(const std::exception&ex){if(mImpl->fieldError!=ex.what()){mImpl->fieldError=ex.what();LawnNet::NetTrace("Fusion source RedLine unavailable error=%s",ex.what());}}
    };
    if(mImpl&&graphics&&board&&SourceFieldSpec277(board))
    {
        const auto found=mImpl->fieldBiomes.find(SourceFieldKey277(board));
        if(found==mImpl->fieldBiomes.end()||!found->second->image)return false;
        graphics->DrawImageMatrix(found->second->image.get(),found->second->matrix);drawSourceLine41();return true;
    }
    if (!mImpl || !graphics || !board || !board->mApp || board->mBackground != BACKGROUND_1_DAY || !Sexy::IMAGE_BACKGROUND1) return false;
    if (!useClassicArt && mImpl->fusionFieldFailed) return false;
    try
    {
        // Background resources are loaded after NativeContext initialization.
        // Build only when the real, fully loaded native image is available.
        if (!mImpl->nativeField || mImpl->nativeFieldSource != Sexy::IMAGE_BACKGROUND1)
        {
            auto* original = Sexy::IMAGE_BACKGROUND1;
            if (original->GetWidth() != 1880 || original->GetHeight() != 720)
                throw std::runtime_error("native Fusion day field requires the loaded1880x720 native background");
            auto image = std::make_unique<Sexy::MemoryImage>(board->mApp);
            image->Create(original->GetWidth(), original->GetHeight());
            image->Clear();
            Sexy::Graphics canvas(image.get());
            canvas.DrawImage(original, 0, 0);
            const auto path = PackageRoot().parent_path()/"fields"/"classic-day-10";
            Sexy::SharedImageRef lawn = board->mApp->GetSharedImage(Sexy::StringToSexyString(path.string()));
            auto* grass = static_cast<Sexy::Image*>(lawn);
            if (!grass || grass->GetWidth() <= 0 || grass->GetHeight() <= 0 ||
                std::abs(static_cast<float>(grass->GetWidth())/grass->GetHeight()-1.6f) > 0.01f)
                throw std::runtime_error("native Fusion day field needs its generated10x5 lawn texture");
            // One continuous ten-column texture preserves its painted joins.
            // The existing house, border and street stay in the native image.
            canvas.SetLinearBlend(true);
            canvas.DrawImage(grass, Sexy::Rect(500, 140, 720, 500),
                Sexy::Rect(0, 0, grass->GetWidth(), grass->GetHeight()));
            mImpl->nativeField = std::move(image);
            mImpl->nativeFieldSource = original;
            LawnNet::NetTrace("Fusion native field art cached skin=native source=1880x720 lawn=500,140,720,500 cells=10x5 pitch=72,100 continuousTexture=1");
        }
        if (!useClassicArt && !mImpl->fusionField)
        {
            const auto path = PackageRoot()/"background1"/"animation.json";
            const Json package = ReadPackage(path);
            FusionAnimation background;
            LoadAnimation(background, board->mApp, path,{},&package);
            const auto& nodes = package.at("nodes");
            const auto& root = nodes.at(package.at("root").get<int>()).at("position");
            const float rootX = root.at("x").get<float>(), rootY = root.at("y").get<float>();
            const auto& bounds = package.at("visualBounds");
            const float left = std::floor(bounds.at("minX").get<float>()*100.0f);
            const float right = std::ceil(bounds.at("maxX").get<float>()*100.0f);
            const float top = std::ceil(bounds.at("maxY").get<float>()*100.0f);
            const float bottom = std::floor(bounds.at("minY").get<float>()*100.0f);
            if (!std::isfinite(left+right+top+bottom+rootX+rootY) || left >= right || bottom >= top || right-left > 4096 || top-bottom > 4096)
                throw std::runtime_error("invalid Fusion background source bounds");
            auto image = std::make_unique<Sexy::MemoryImage>(board->mApp);
            image->Create(static_cast<int>(right-left), static_cast<int>(top-bottom));
            image->Clear();
            Sexy::Graphics canvas(image.get());
            canvas.SetLinearBlend(true);

            // Read the original plane's metadata only. Sprite/mesh composition
            // is still performed by the existing FusionAnimation below.
            const Json* plane = nullptr;
            int planeNode = -1;
            for (const auto& sprite : package.at("sprites"))
            {
                const auto& variant = package.at("spriteVariants").at(sprite.at("guid").get<std::string>());
                if (variant.at("sourceSprite").get<std::string>() == "Resources/background/sprites/bg.asset")
                { plane = &variant; planeNode = sprite.at("node").get<int>(); break; }
            }
            if (!plane) throw std::runtime_error("Fusion background has no verified grass plane");
            std::vector<int> ancestry;
            for (int node = planeNode; node >= 0; node = nodes.at(node).at("parent").get<int>()) ancestry.push_back(node);
            float planeX = 0, planeY = 0, scaleX = 1, scaleY = 1;
            for (auto node = ancestry.rbegin(); node != ancestry.rend(); ++node)
            {
                const auto& item = nodes.at(*node);
                const auto& rotation = item.at("rotation");
                if (std::abs(rotation.at("x").get<float>()) > 0.00001f || std::abs(rotation.at("y").get<float>()) > 0.00001f ||
                    std::abs(rotation.at("z").get<float>()) > 0.00001f)
                    throw std::runtime_error("rotated Fusion grass plane needs a new bounds mapping");
                planeX += scaleX*item.at("position").at("x").get<float>();
                planeY += scaleY*item.at("position").at("y").get<float>();
                scaleX *= item.at("scale").at("x").get<float>(); scaleY *= item.at("scale").at("y").get<float>();
            }
            const float ppu = plane->at("pixelsPerUnit").get<float>();
            const float planeWidth = plane->at("logicalSize").at("width").get<float>()*scaleX/ppu;
            const float planeHeight = plane->at("logicalSize").at("height").get<float>()*scaleY/ppu;
            const float planeLeft = planeX-plane->at("pivot").at("x").get<float>()*planeWidth;
            const float planeBottom = planeY-plane->at("pivot").at("y").get<float>()*planeHeight;
            const float gap = kFieldBottom-FieldY(planeBottom);
            if (ppu <= 0 || planeWidth <= 0 || planeHeight <= 0 || !std::isfinite(gap) || std::abs(gap) > 100 ||
                FieldX(planeLeft) > kFieldLeft || FieldX(planeLeft+planeWidth) < kFieldRight)
                throw std::runtime_error("unsupported Fusion grass plane extent");
            background.Draw(&canvas, -left, top, 1.0f, 0.0f);
            mImpl->fusionFieldMatrix.LoadIdentity();
            mImpl->fusionFieldMatrix.m00 = kFieldPixelsX/100.0f;
            mImpl->fusionFieldMatrix.m11 = kFieldPixelsY/100.0f;
            mImpl->fusionFieldMatrix.m02 = FieldX(rootX+(left+right)*0.005f);
            // Keep the native grid basis, then frame the complete source
            // composition to the viewport without moving input/game cells.
            mImpl->fusionFieldMatrix.m12 = FieldY(rootY+(top+bottom)*0.005f)+gap;
            FitSourceFieldMatrix377(board,SourceFieldFit377(board,planeHeight),kFieldBottom,mImpl->fusionFieldMatrix);
            mImpl->fusionField = std::move(image);
            LawnNet::NetTrace("Fusion native field art cached skin=fusion layers=%zu nativeLawnBottom=580 baseShiftY=%.3f uniformFit=%.6f sourceViewportBottom=%d cosmeticPhase=0",
                package.at("sprites").size(),gap,SourceFieldFit377(board,planeHeight),board->mApp->mHeight-(board->mApp->mDDInterface?board->mApp->mDDInterface->mWideScreenOffsetY:0));
        }
        if (useClassicArt) graphics->DrawImageF(mImpl->nativeField.get(), -BOARD_OFFSET+WIDESCREEN_OFFSETX, WIDESCREEN_OFFSETY);
        else graphics->DrawImageMatrix(mImpl->fusionField.get(), mImpl->fusionFieldMatrix);
        mImpl->fieldError.clear();drawSourceLine41();
        return true;
    }
    catch (const std::exception& exception)
    {
        if (!useClassicArt) mImpl->fusionFieldFailed = true;
        if (mImpl->fieldError != exception.what())
            LawnNet::NetTrace("Fusion native field art unavailable skin=%s error=%s", useClassicArt ? "native" : "fusion", exception.what());
        mImpl->fieldError = exception.what();
        return false;
    }
}

bool InitializeNativeVisuals(Board* board, std::string* error)
{
    NativeContext* context = GetNativeContext(board);
    if (!context || !board || !board->mApp)
    { if (error) *error = "native Fusion board context is unavailable"; return false; }
    auto visuals = std::make_unique<NativeVisuals>();
    std::string loadError;
    if (!visuals->Load(board->mApp, loadError))
    { if (error) *error = loadError; return false; }
    context->visuals = std::move(visuals);
    if (error) error->clear();
    return true;
}

bool EnsureNativeVisuals(Board* board, std::span<const uint16_t> plants, std::span<const uint16_t> projectiles, std::string* error)
{
    auto* context = GetNativeContext(board);
    if (!context || !context->visuals)
    { if (error) *error = "native Fusion visual index is unavailable"; return false; }
    std::string failure;
    const bool ok = context->visuals->Ensure(plants,projectiles,failure);
    if (error) *error = failure;
    if (!ok) LawnNet::NetTrace("Fusion native resource admission rejected error=%s",failure.c_str());
    return ok;
}
bool EnsureNativePlantVisuals(Board* board, uint16_t kind, std::string* error)
{ return EnsureNativeVisuals(board,std::span<const uint16_t>(&kind,1),{},error); }
bool EnsureNativeProjectileVisuals(Board* board, uint16_t kind, std::string* error)
{ return EnsureNativeVisuals(board,{},std::span<const uint16_t>(&kind,1),error); }
bool InitializeNativeSource41ProjectileAnimation(Projectile* projectile,uint16_t kind)
{
    if(IsNativeSourceUltimateTorchConverted41(projectile))return true;
    if(kind!=105&&kind!=109&&kind!=110)return true;
    const auto* context=GetNativeContext(projectile?projectile->mBoard:nullptr);
    const float duration=context&&context->visuals?context->visuals->SourceProjectileAnimationDuration41(kind):0;
    if(!std::isfinite(duration)||duration<.01f||duration>20.f)return false;
    // This payload has no native angular motion. The existing serialized
    // rotation pair carries its new Animator's phase independently of the
    // incoming projectile's copied lifetime; ghost angle interpolation applies.
    projectile->mRotation=0;
    projectile->mRotationSpeed=float(2*3.14159265358979323846)*.01f/duration;
    return true;
}
bool EnsureNativePortraitVisuals(Board* board, uint16_t kind, std::string* error)
{
    auto* context = GetNativeContext(board);
    if (!context || !context->visuals)
    { if (error) *error = "native Fusion visual index is unavailable"; return false; }
    std::string failure;
    const bool ok = context->visuals->EnsurePortrait(kind,failure);
    if (error) *error = failure;
    if (!ok) LawnNet::NetTrace("Fusion native resource admission rejected error=%s",failure.c_str());
    return ok;
}
void UpdateNativeVisualPrewarm(Board* board)
{ auto* context = GetNativeContext(board); if (context && context->visuals) context->visuals->UpdatePrewarm(board); }
void ReleaseUnusedNativeVisuals(Board* board)
{ auto* context = GetNativeContext(board); if (context && context->visuals) context->visuals->ReleaseUnused(board); }

bool DrawNativeFusionPlant(Sexy::Graphics* graphics, Plant* plant)
{
    NativeContext* context = plant ? GetNativeContext(plant->mBoard) : nullptr;
    const bool drawn=context && context->visuals && context->visuals->DrawPlant(graphics, plant);
    if(drawn&&IsNativeSourceGoldScaryPot220_41(plant)&&graphics&&FONT_DWARVENTODCRAFT18){
        float x=0,y=0;if(GetNativeSourcePlantNodePoint(plant,"",x,y)){
            Sexy::Graphics label(*graphics);label.SetFont(FONT_DWARVENTODCRAFT18);label.SetColor(Sexy::Color(255,230,110));
            label.DrawString(Sexy::StrFormat(_S("%d"),GetNativePlantData(plant)->sourceAttributeCount41),int(x)-plant->mX-4,int(y)-plant->mY-24);
        }
    }
    return drawn;
}
bool DrawNativeFusionPumpkinBack(Sexy::Graphics* graphics, Plant* pumpkin)
{
    NativeContext* context = pumpkin ? GetNativeContext(pumpkin->mBoard) : nullptr;
    return context && context->visuals && context->visuals->DrawPumpkinBack(graphics,pumpkin);
}

bool DrawNativeFusionProjectile(Sexy::Graphics* graphics, Projectile* projectile)
{
    NativeContext* context = projectile ? GetNativeContext(projectile->mBoard) : nullptr;
    return context && context->visuals && context->visuals->DrawProjectile(graphics, projectile);
}

bool DrawNativeFusionPortrait(Sexy::Graphics* graphics, uint16_t kind, const Sexy::Rect& bounds, int grayness, bool preserveTint)
{
    NativeContext* context = gLawnApp ? GetNativeContext(gLawnApp->mBoard) : nullptr;
    return context && context->visuals && context->visuals->DrawPortrait(graphics, kind, bounds, grayness, preserveTint);
}

int ProjectNativeFusionFieldCamera377(Board* board,int canonicalX)
{
    auto* context=GetNativeContext(board);int minimum=0,maximum=0;
    if(!context||!context->visuals||!context->visuals->FieldCameraRange377(board,minimum,maximum))return canonicalX;
    // Preserve native cutscene timing and canonical wire camera bytes. Only
    // this peer's existing Widget::Move receives the source-safe projection.
    const float projected=canonicalX>=0?canonicalX*float(maximum)/BOARD_OFFSET:
        canonicalX*float(-minimum)/(BOARD_IMAGE_WIDTH_OFFSET-BOARD_WIDTH);
    return std::clamp(int(std::lround(projected)),minimum,maximum);
}

bool DrawNativeFusionField(Sexy::Graphics* graphics, Board* board, bool useClassicArt)
{
    // The native opening sod animation owns the one/three-row lawn.
    if(board&&board->mBackground==BACKGROUND_1_DAY&&!board->mApp->IsFusionSourceAdventure()&&board->mApp->IsFirstTimeAdventureMode()&&board->mLevel<=4)return false;
    NativeContext* context = GetNativeContext(board);
    return context && context->visuals && context->visuals->DrawField(graphics, board, useClassicArt);
}
void UpdateNativeFusionChooserPreview377(Board* board)
{auto* context=GetNativeContext(board);if(context&&context->visuals)context->visuals->UpdateChooserPreview(board);}
void DrawNativeFusionChooserPreview377(Sexy::Graphics* graphics,Board* board)
{const auto* context=GetNativeContext(board);if(context&&context->visuals)context->visuals->DrawChooserPreview(graphics,board);}
void ReconcileNativeFusionField277(Board* board)
{auto* context=GetNativeContext(board);if(context&&context->visuals)context->visuals->ReconcileField(board);}
bool QueryNativeFusionField277(const Board* board,NativeFieldView277& out)
{out={};const auto* context=GetNativeContext(board);return context&&context->visuals&&context->visuals->QueryField(board,out);}
}

namespace LawnFusion
{
#include "FusionSourcePlantImageVisual41.inc"
bool NativeVisuals::CapturePlant314(Plant* p,FrozenSourcePose314& out,uint16_t& modelKind,bool& nativeArtwork,CapturedMatrix314& world,std::string& error)
{
 const auto* data=GetNativePlantData(p);if(!mImpl||!data||p->mDead)return false;
 nativeArtwork=NativePlantArtwork(data->kind);modelKind=IsNativeRollingActor269(p)?GetNativeRollingActor269ArtworkKind(p):data->kind;
 if(nativeArtwork){out={};world={1,0,0,1,float(p->mX),float(p->mY)};error.clear();return true;}
 const auto found=mImpl->plants.find(modelKind);if(found==mImpl->plants.end()){error="captured source model is not resident";return false;}
 const auto& visual=*found->second;
 if(!visual.independentAnimators314.empty())
 {error="retained independent Animator requires actual clock/state binding: kind="+std::to_string(data->kind)+" path="+visual.independentAnimators314.front();return false;}
 Impl::PlantPose pose;float gx=0,gy=0;if(!mImpl->BuildPlantPose(p,visual,pose)||!SourcePlantVisualGround377(p,gx,gy))return false;
 FrozenSourcePose314 next;next.baseState=pose.baseState?pose.baseState:"";next.actionState=pose.actionState?pose.actionState:"";
 next.baseSeconds=pose.baseSeconds;next.actionSeconds=pose.actionSeconds;next.speed=data->animationSpeed;
 next.options=OwnCapturedSourceOptions314(pose.options);
 if(visual.rig993){
    SourceRigInput41 input;if(!mImpl->BuildHypnoRigInput993_41(p,visual,input)){error="source rig capture input unavailable";return false;}
    SourceFrozenRigPose41 rig;rig.kind=modelKind;rig.brightness=input.brightness;rig.effectsOverride=input.effectsOverride;rig.history=data->sourceHypnoCattailRig993_41;
    for(size_t i=0;i<3;++i){const auto&source=data->sourceHypnoCattail993_41.tracks[i];auto&target=rig.tracks[i];target.animation=uint8_t(source.animation);target.previous=uint8_t(source.previous);target.time=source.time;target.previousTime=source.previousTime;target.mix=input.tracks[i].mix;}
    if(!SourceFrozenRigPoseValid41(rig)){error="source rig capture history invalid";return false;}next.rig=std::move(rig);
 }
 // Source AnimCatch overwrites every retained child Renderer order with26.
 for(const auto& path:visual.capturedSpritePaths314)next.options.spriteSortingOverrides.push_back({path,0,26});
 world={kNativePixelsPerWorldUnit,0,0,-kNativePixelsPerWorldUnit,
  gx+p->mShakeOffsetX-visual.shadowX*kNativePixelsPerWorldUnit,gy+p->mShakeOffsetY+visual.shadowY*kNativePixelsPerWorldUnit};
 if(data->sourceAbstract210_41.applied){
    std::array<float,6>root;if(!GetNativeSourcePlantNodeTransform(p,"",root))return false;const auto&l=data->sourceAbstract210_41.local;
    const std::array<float,6>drawing{root[0]*l[0]+root[2]*l[1],root[1]*l[0]+root[3]*l[1],root[0]*l[2]+root[2]*l[3],root[1]*l[2]+root[3]*l[3],root[0]*l[4]+root[2]*l[5]+root[4],root[1]*l[4]+root[3]*l[5]+root[5]};
    const float det=world[0]*world[3]-world[1]*world[2];if(std::abs(det)<1e-12f)return false;const float a=world[3]/det,b=-world[1]/det,c=-world[2]/det,d=world[0]/det;
    next.sourceAbstract210_41=data->sourceAbstract210_41;next.sourceAbstract210_41.local={a*drawing[0]+c*drawing[1],b*drawing[0]+d*drawing[1],a*drawing[2]+c*drawing[3],b*drawing[2]+d*drawing[3],a*(drawing[4]-world[4])+c*(drawing[5]-world[5]),b*(drawing[4]-world[4])+d*(drawing[5]-world[5])};
    for(const auto&path:visual.capturedSpritePaths314)next.options.spriteEnabledOverrides.push_back({path,false});
 }
 if(!CapturedMatrix314Valid(world))return false;out=std::move(next);error.clear();return true;
}
void NativeVisuals::PinCapturedPlant314(uint16_t kind,bool pin)
{
 if(!mImpl)return;if(pin){++mImpl->capturePins314[kind];return;}
 const auto at=mImpl->capturePins314.find(kind);if(at!=mImpl->capturePins314.end()&&!--at->second)mImpl->capturePins314.erase(at);
}
bool NativeVisuals::DrawCapturedPlant314(Sexy::Graphics* g,uint16_t kind,const FrozenSourcePose314& pose,const CapturedMatrix314& matrix) const
{
 if(!mImpl||!g||!CapturedMatrix314Valid(matrix))return false;const auto found=mImpl->plants.find(kind);if(found==mImpl->plants.end())return false;
 if(bool(found->second->rig993)!=pose.rig.has_value()||pose.rig&&(pose.rig->kind!=kind||!SourceFrozenRigPoseValid41(*pose.rig)))return false;
 auto options=DrawCapturedSourceOptions314(pose.options);options.useBoardBasis=true;options.boardBasis={matrix[0],matrix[1],matrix[2],matrix[3]};
 if(mImpl->frameBoard&&mImpl->frameDestination==g->mDestImage)
 {options.useWorldMaskScope=true;options.maskScope=mImpl->frameScope;options.worldMasks=mImpl->frameMaskViews;}
 found->second->animation.DrawPose(g,matrix[4],matrix[5],1,pose.baseState.empty()?nullptr:pose.baseState.c_str(),pose.baseSeconds,
  pose.actionState.empty()?nullptr:pose.actionState.c_str(),pose.actionSeconds,pose.speed,&options);
 if(pose.sourceAbstract210_41.applied)(void)DrawNativeSourceAbstractMatrix210_41(mImpl->app->mBoard,g,pose.sourceAbstract210_41,matrix);
 if(found->second->rig993){SourceRigInput41 input;NativeRigFrame41 frame;std::string error;
    if(!mImpl->BuildFrozenHypnoRigInput993_41(*found->second,pose,input)||!found->second->rig993->Evaluate(input,pose.rig->history,frame,error))return false;
    Sexy::Graphics rigGraphics(*g);const auto&rgba=pose.options.colorMultiplierRGBA;const auto old=g->mColorizeImages?g->mColor:Sexy::Color::White;
    rigGraphics.SetColorizeImages(true);rigGraphics.SetColor(Sexy::Color(old.mRed*rgba[0]/255,old.mGreen*rgba[1]/255,old.mBlue*rgba[2]/255,old.mAlpha*rgba[3]/255));
    return found->second->rig993->Draw(&rigGraphics,frame,{matrix[0],matrix[1],matrix[2],matrix[3],matrix[4],matrix[5]},1,error);
 }
 return true;
}
bool NativeVisuals::CapturedPlantNode314(uint16_t kind,const FrozenSourcePose314& pose,const CapturedMatrix314& matrix,const char* path,float& x,float& y,bool& active) const
{
 if(!mImpl||!path||!CapturedMatrix314Valid(matrix))return false;const auto found=mImpl->plants.find(kind);if(found==mImpl->plants.end())return false;
 const auto options=DrawCapturedSourceOptions314(pose.options);float sx=0,sy=0;bool enabled=false;
 const auto* base=pose.baseState.empty()?nullptr:pose.baseState.c_str();const auto* action=pose.actionState.empty()?nullptr:pose.actionState.c_str();
 if(found->second->rig993){
    if(!pose.rig||pose.rig->kind!=kind||!SourceFrozenRigPoseValid41(*pose.rig))return false;
    const auto bone=found->second->rigBoneNodes993.find(path);if(bone!=found->second->rigBoneNodes993.end()){
        SourceRigInput41 input;std::array<double,6>sample;std::string error;
        if(!mImpl->BuildFrozenHypnoRigInput993_41(*found->second,pose,input)||!found->second->rig993->BoneTransform(bone->second.c_str(),input,pose.rig->history,sample,error)||!found->second->animation.TryGetNodeActivity(path,enabled,base,pose.baseSeconds,action,pose.actionSeconds,pose.speed,&options))return false;
        const double px=matrix[0]*sample[4]+matrix[2]*sample[5]+matrix[4],py=matrix[1]*sample[4]+matrix[3]*sample[5]+matrix[5];if(!std::isfinite(px)||!std::isfinite(py))return false;x=float(px);y=float(py);active=enabled;return true;
    }
 }else if(pose.rig)return false;
 if(!found->second->animation.TryGetNodeOffset(path,sx,sy,base,pose.baseSeconds,action,pose.actionSeconds,pose.speed,&options)||
  !found->second->animation.TryGetNodeActivity(path,enabled,base,pose.baseSeconds,action,pose.actionSeconds,pose.speed,&options))return false;
 const float px=matrix[0]*sx+matrix[2]*sy+matrix[4],py=matrix[1]*sx+matrix[3]*sy+matrix[5];
 if(!std::isfinite(px)||!std::isfinite(py))return false;x=px;y=py;active=enabled;return true;
}
bool NativeVisuals::CollectCapturedPlantMasks314(Sexy::Graphics* g,uint16_t kind,const FrozenSourcePose314& pose,const CapturedMatrix314& matrix,std::vector<FusionAnimationMask>& masks) const
{
 if(!mImpl||!g||!CapturedMatrix314Valid(matrix))return false;const auto found=mImpl->plants.find(kind);if(found==mImpl->plants.end())return false;
 auto options=DrawCapturedSourceOptions314(pose.options);options.useBoardBasis=true;options.boardBasis={matrix[0],matrix[1],matrix[2],matrix[3]};options.maskScope=mImpl->frameSerial;
 return found->second->animation.CollectMasks(g,matrix[4],matrix[5],1,pose.baseState.empty()?nullptr:pose.baseState.c_str(),pose.baseSeconds,
  pose.actionState.empty()?nullptr:pose.actionState.c_str(),pose.actionSeconds,pose.speed,&options,masks);
}
#include "FusionNativeGraveItemVisual41.inc"
#include "FusionNativeGoldScaryPot220Visual41.inc"
#include "FusionSourceNuclearPresentation41.inc"
}

namespace LawnFusion {
bool NativeVisuals::Impl::BuildHypnoRigInput993_41(Plant*p,const PlantVisual&v,SourceRigInput41&input)
{
 const auto*d=GetNativePlantData(p);if(!d||!v.rig993||!IsNativeSourceHypnoCattail993_41(p))return false;
 PlantPose pose;float gx=0,gy=0;std::array<float,6>m;
 if(!BuildPlantPose(p,v,pose)||!SourcePlantVisualGround377(p,gx,gy)||!v.animation.TryGetNodeTransform("",m,pose.baseState,pose.baseSeconds,pose.actionState,pose.actionSeconds,d->animationSpeed,&pose.options))return false;
 const double k=kNativePixelsPerWorldUnit;
 input={};input.root={m[0]*.01,m[1]*.01,m[2]*.01,m[3]*.01,(gx+p->mShakeOffsetX)/k-v.shadowX+m[4],-(gy+p->mShakeOffsetY)/k+v.shadowY+m[5]};
 const auto&s=d->sourceHypnoCattail993_41;
 for(size_t i=0;i<3;++i){const auto&t=s.tracks[i];auto&out=input.tracks[i];out.animation=SourceHypnoCattailAnimationName41(t.animation);out.previous=SourceHypnoCattailAnimationName41(t.previous);out.time=t.time;out.previousTime=t.previousTime;out.mix=t.previous==SourceHypnoCattailAnimation41::None?1:std::clamp(t.mixTime/.05f,0.f,1.f);out.loop=t.animation==SourceHypnoCattailAnimation41::Idle;out.previousLoop=t.previous==SourceHypnoCattailAnimation41::Idle;}
 input.effectsOverride=s.skillBoneOverride;input.effectsLocal={d->sourceHypnoCattailRig993_41.effectsLocalX,d->sourceHypnoCattailRig993_41.effectsLocalY};input.effectsLocalScale=1.5f;input.brightness=s.brightness*pose.options.brightnessGain;input.tintBlack=false;return true;
}
bool NativeVisuals::AdvanceHypnoCattailRig993_41(Plant*p,float delta,std::string&error)
{
 const auto*d=GetNativePlantData(p);if(!mImpl||!d||!IsNativeSourceHypnoCattail993_41(p)||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||p->mNetGhost||p->mDead)return false;
 const auto found=mImpl->plants.find(d->kind);if(found==mImpl->plants.end()||!found->second->rig993)return false;
 SourceRigInput41 input;if(!mImpl->BuildHypnoRigInput993_41(p,*found->second,input))return false;
 return found->second->rig993->Advance(input,delta,GetNativePlantData(p)->sourceHypnoCattailRig993_41,error);
}
bool NativeVisuals::QueryHypnoCattailRigSkillLocal993_41(const Plant*source,float x,float y,float&lx,float&ly)const
{
 auto*p=const_cast<Plant*>(source);const auto*d=GetNativePlantData(p);if(!mImpl||!d||!IsNativeSourceHypnoCattail993_41(p)||!std::isfinite(x)||!std::isfinite(y))return false;
 const auto found=mImpl->plants.find(d->kind);if(found==mImpl->plants.end()||!found->second->rig993)return false;
 SourceRigInput41 input;if(!mImpl->BuildHypnoRigInput993_41(p,*found->second,input))return false;
 // Actual effects.parent=root has no animated translation/rotation/scale.
 // Input root already includes prefab.35 and SkeletonData.scale.01.
 const auto&m=input.root;const double determinant=m[0]*m[3]-m[1]*m[2];if(std::abs(determinant)<1.e-14)return false;
 const double dx=x/kNativePixelsPerWorldUnit-.1-m[4],dy=-y/kNativePixelsPerWorldUnit-.1-m[5];
 const double localX=(m[3]*dx-m[2]*dy)/determinant,localY=(-m[1]*dx+m[0]*dy)/determinant;
 if(!std::isfinite(localX)||!std::isfinite(localY)||std::abs(localX)>double((std::numeric_limits<float>::max)())||std::abs(localY)>double((std::numeric_limits<float>::max)()))return false;lx=float(localX);ly=float(localY);return true;
}
bool AdvanceNativeSourceHypnoCattailRig993_41(Plant*p,float delta)
{auto*c=GetNativeContext(p?p->mBoard:nullptr);std::string error;const bool okay=c&&c->visuals&&c->visuals->AdvanceHypnoCattailRig993_41(p,delta,error);if(!okay&&!error.empty())LawnNet::NetTrace("Source993/994 rig step refused error=%s",error.c_str());return okay;}
bool QueryNativeSourceHypnoCattailRigSkillLocal993_41(const Plant*p,float x,float y,float&lx,float&ly)
{const auto*c=GetNativeContext(p?p->mBoard:nullptr);return c&&c->visuals&&c->visuals->QueryHypnoCattailRigSkillLocal993_41(p,x,y,lx,ly);}
}

namespace LawnFusion {
bool NativeVisuals::Impl::BuildFrozenHypnoRigInput993_41(const PlantVisual&v,const FrozenSourcePose314&pose,SourceRigInput41&input)
{
 if(!v.rig993||!pose.rig||!SourceFrozenRigPoseValid41(*pose.rig))return false;const auto&s=*pose.rig;
 const auto options=DrawCapturedSourceOptions314(pose.options);std::array<float,6>m;
 if(!v.animation.TryGetNodeTransform("",m,pose.baseState.empty()?nullptr:pose.baseState.c_str(),pose.baseSeconds,pose.actionState.empty()?nullptr:pose.actionState.c_str(),pose.actionSeconds,pose.speed,&options))return false;
 input={};input.root={m[0]*.01,m[1]*.01,m[2]*.01,m[3]*.01,m[4],m[5]};
 for(size_t i=0;i<3;++i){const auto&source=s.tracks[i];auto&target=input.tracks[i];target.animation=SourceHypnoCattailAnimationName41(SourceHypnoCattailAnimation41(source.animation));target.previous=SourceHypnoCattailAnimationName41(SourceHypnoCattailAnimation41(source.previous));target.time=source.time;target.previousTime=source.previousTime;target.mix=source.mix;target.loop=source.animation==uint8_t(SourceHypnoCattailAnimation41::Idle);target.previousLoop=source.previous==uint8_t(SourceHypnoCattailAnimation41::Idle);}
 input.effectsOverride=s.effectsOverride;input.effectsLocal={s.history.effectsLocalX,s.history.effectsLocalY};input.effectsLocalScale=1.5f;input.brightness=s.brightness;input.tintBlack=false;return true;
}
}

namespace LawnFusion {
bool NativeVisuals::DrawPaintingPen210_41(Sexy::Graphics*g,const FrozenSourcePose314&pose,const std::array<float,6>&world)const{
 if(!mImpl||!g)return false;const auto found=mImpl->plants.find(210);if(found==mImpl->plants.end())return false;auto options=DrawCapturedSourceOptions314(pose.options);options.useBoardBasis=true;options.boardBasis={world[0],world[1],world[2],world[3]};
 for(const auto&path:found->second->capturedSpritePaths314)if(path!="SunFlower_head/pen"&&path.rfind("SunFlower_head/pen/",0)!=0)options.spriteEnabledOverrides.push_back({path,false});
 options.sortingGroupOverrides.push_back({"",0,30000});float x=0,y=0;const char*base=pose.baseState.empty()?nullptr:pose.baseState.c_str(),*action=pose.actionState.empty()?nullptr:pose.actionState.c_str();if(!found->second->animation.TryGetNodeOffset("SunFlower_head/pen",x,y,base,pose.baseSeconds,action,pose.actionSeconds,pose.speed,&options))return false;
 found->second->animation.DrawPose(g,25-x,35-y,1,base,pose.baseSeconds,action,pose.actionSeconds,pose.speed,&options);return true;
}
}

namespace LawnFusion {
bool NativeVisuals::GetPlantSourceAxis41(const Plant*p,float&x,float&y)const{const auto*d=GetNativePlantData(p);if(!mImpl||!d)return false;const auto found=mImpl->plants.find(d->kind);return found!=mImpl->plants.end()&&GetPlantNodePoint(p,found->second->sourceAxisPath41.c_str(),x,y);}
}
