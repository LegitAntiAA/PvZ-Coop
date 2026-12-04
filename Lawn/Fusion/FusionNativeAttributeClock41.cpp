#include "FusionAction267Rules.h"
#include "FusionSourcePumpkin41Rules.h"
#include "FusionEquipmentRules.h"
#include "FusionSeaLantern267Rules.h"
#include "FusionSourceBamboo41Rules.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionSourceShooterGraphLeaf41Rules.h"
#include "FusionSourceShooterGrowth3_41Rules.h"
#include "FusionShulk268Rules.h"
#include "FusionSourceChomper41Rules.h"
#include "FusionSourceCherryRunner41Rules.h"
#include "FusionNative.h"
#include "FusionNativePlantDamage.h"
#include "../Plant.h"
#include "../Board.h"
#include "../../LawnApp.h"
namespace LawnFusion {
SourceAttributeClock41* EditNativeAttributeClock41(Plant* p)
{
    NativePlant41Key key;
    if(!TryBindNativePlant41(p,key))return nullptr;
    auto* d=GetNativePlantData(p);
    return d&&(((SourceOrdinaryCurse3500Kind41(d->kind)||d->kind==944||d->kind==956||SourceHypnoCattail993Kind41(d->kind)||d->kind==958||d->kind==223||d->kind==227||d->kind==910||d->kind==311||SourceSolarLunar41Kind(d->kind)||d->kind==1244||d->kind==998||SourceUltimateTorch41Kind(d->kind)||SourceGiftUtility41Kind(d->kind)||d->kind==926||d->kind==973||d->kind==1240||d->kind==34||d->kind==941||d->kind==218||d->kind==1150||d->kind==236||d->kind==1495||d->kind==1498||d->kind==1372||d->kind==1337||d->kind==1458||d->kind==953||d->kind==915||d->kind==964||SourceLanternPea41Kind(d->kind)||SourceTower41Kind(d->kind)||SourceShooterGraphLeaf41ClockKind(d->kind)||d->kind==1076||d->kind==939||d->kind==1302||d->kind==960||d->kind==1290||d->kind==1175)&&FusionUsesSource41Plant(d->kind))||((d->kind==1423||d->kind==255||d->kind==251||d->kind==1215||SourceElementWallNut41Kind(d->kind)||SourceWallNut41Kind(d->kind)||d->kind==1271||d->kind==1432||d->kind==1471||SourceGatling41Kind(d->kind))&&FusionUsesSource41Plant(d->kind))||SourcePumpkin41ClockKind(d->kind)||((d->kind==1013||SourceUltimateChomper41Kind(d->kind))&&FusionUsesSource41Plant(d->kind))||SourceCherryRunner41Kind(d->kind)||SourceSpruce41ClockKind(d->kind)||SourceProducer41Kind(d->kind)||d->kind==5007||d->kind==959||d->kind==965||d->kind==906||d->kind==1154||d->kind==974||d->kind==1266||SourceLantern41ClockKind(d->kind)||SourceMagnetCapture41Kind(d->kind)||SourceObsidian41Kind(d->kind)||d->kind==1291||d->kind==1362||d->kind==924||d->kind==900||d->kind==917||d->kind==1147||d->kind==1199||d->kind==1171||d->kind==1294||d->kind==1452||d->kind==37||SourceMagnetPumpkin41Kind(d->kind)||SourceBamboo41ClockKind(d->kind)||FindSourceFurnace41Profile(d->kind)||SourceFreePeaTap41Kind(d->kind)||FusionShulkCore41Kind(d->kind)||SourceReactive41ClockKind(d->kind)||SourceUmbrella41MainKind(d->kind)||(FusionUsesSource41Plant(d->kind)&&SourceCornUmbrella41Kind(d->kind))||SourceChomper41SimpleKind(d->kind))?&d->sourceAttribute41:nullptr;
}
Plant* ResolveNativeAttributePlant41(const NativePlant41Key& key) {
    NativePlant41Facts facts;
    if(!TryReadNativePlant41(key,facts))return nullptr;
    auto* p=key.board->mPlants.DataArrayTryToGet(key.fullUid);
    if(!p||p->mDead)return nullptr;
    // No callbacks between the full existing generation/lifetime check and
    // this pointer read. This function never accepts a wire/local UID alias.
    return p;
}
NativeAttributeStep41Result AdvanceNativeAttributeClock41(Plant* p,float elapsed,NativeAttributeCallback41 callback) {
    NativePlant41Key key;
    if(!p||!callback||!TryBindNativePlant41(p,key))return NativeAttributeStep41Result::NotReady;
    const auto* current=EditNativeAttributeClock41(p);
    if(!current||!current->ready)return NativeAttributeStep41Result::NotReady;
    if(key.app->NetIsClient()||p->mNetGhost||key.board->mPaused||key.app->mGameScene!=SCENE_PLAYING)
        return NativeAttributeStep41Result::PausedOrGhost;
    if(!NativeSourcePlantDamage41WorldSupported(key.board))return NativeAttributeStep41Result::Refused;
    const SourceAttributeClock41 before=*current;
    SourceAttributeClock41 prefix;SourceAttributeDispatch41 event;
    if(!TryBeginSourceAttributeStep41(before,elapsed*GetNativeSourceAttributeSpeedFactor41(p),prefix,event))return NativeAttributeStep41Result::Refused;
    p=ResolveNativeAttributePlant41(key);if(!p)return NativeAttributeStep41Result::CallbackRetired;
    auto* commit=EditNativeAttributeClock41(p);if(!commit||!commit->ready)return NativeAttributeStep41Result::Refused;
    *commit=prefix;
    if(!event.due)return NativeAttributeStep41Result::Advanced;
    // The callback may Die/replace the Plant, destroy/replace Board, or mutate
    // this clock through either of its two different source setter APIs.
    if(!callback(key))return NativeAttributeStep41Result::Refused;
    p=ResolveNativeAttributePlant41(key);if(!p)return NativeAttributeStep41Result::CallbackRetired;
    const auto* fresh=EditNativeAttributeClock41(p);if(!fresh||!fresh->ready)return NativeAttributeStep41Result::Refused;
    const SourceAttributeClock41 afterCallback=*fresh;
    SourceAttributeClock41 finished;
    if(!TryFinishSourceAttributeStep41(afterCallback,event,finished))return NativeAttributeStep41Result::Refused;
    // Never reuse the pre-callback state pointer or replace the callback's
    // state with 'before'. Finish preserves its exact revision/maximum.
    auto* destination=EditNativeAttributeClock41(p);if(!destination||!destination->ready)return NativeAttributeStep41Result::Refused;
    *destination=finished;return NativeAttributeStep41Result::Advanced;
}
}
