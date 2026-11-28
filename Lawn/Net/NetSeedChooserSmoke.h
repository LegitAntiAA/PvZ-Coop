#pragma once
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../Widget/SeedChooserScreen.h"
#include "../../SexyAppFramework/DDInterface.h"

namespace LawnNet
{
inline bool NativeSeedChooserAtRest(const LawnApp* app)
{
    if(!app||!app->mDDInterface)return false;
    const auto* chooser=app->mSeedChooserScreen;
    return chooser&&chooser->mNativeFusionChooser&&chooser->mMouseVisible&&!chooser->mSeedsInFlight&&
        chooser->mX==app->mDDInterface->mWideScreenOffsetX&&chooser->mY==app->mDDInterface->mWideScreenOffsetY;
}
}
