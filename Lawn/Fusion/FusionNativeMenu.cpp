#include "FusionNativeMenu.h"
#include "FusionMode.h"
#include "../Widget/GameSelector.h"
#include "../Widget/GameButton.h"
#include "../System/PlayerInfo.h"
#include "../../LawnApp.h"
#include "../../Resources.h"
#include "../../SexyAppFramework/Graphics.h"
#include "../../SexyAppFramework/Font.h"
#include "../../SexyAppFramework/DDImage.h"
#include "../../SexyAppFramework/SharedImage.h"
#include "../../Sexy.TodLib/TodStringFile.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../../third_party/nlohmann/json.hpp"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <set>
#include <stdexcept>
#include <vector>

namespace LawnFusion
{
namespace
{
NewLawnButton* Button(GameSelector* s,const std::string& name)
{
    if(name=="adventure")return s->mAdventureButton;
    if(name=="minigame")return s->mMinigameButton;
    if(name=="puzzle")return s->mPuzzleButton;
    if(name=="survival")return s->mSurvivalButton;
    if(name=="store")return s->mStoreButton;
    if(name=="almanac")return s->mAlmanacButton;
    if(name=="zen")return s->mZenGardenButton;
    if(name=="options")return s->mOptionsButton;
    if(name=="help")return s->mHelpButton;
    if(name=="quit")return s->mQuitButton;
    if(name=="profile")return s->mChangeUserButton;
    return nullptr;
}
Sexy::Rect SourceRect(const std::vector<float>& r,const LawnApp* app,float width)
{
    const float scale=(std::max)(app->mWidth/width,app->mHeight/1080.0f);
    const float x=(app->mWidth-width*scale)/2,y=(app->mHeight-1080*scale)/2;
    return Sexy::Rect(int(std::lround(x+r[0]*scale)),int(std::lround(y+r[1]*scale)),
        int(std::lround(r[2]*scale)),int(std::lround(r[3]*scale)));
}
}
struct NativeFusionMenu::Impl
{
    struct Binding {std::string name;std::vector<float> source;};
    struct Saved {NewLawnButton* button;Sexy::Rect rect;bool polygon,mouse,visible,noDraw,disabled;};
    struct Scene {Sexy::SharedImageRef background;Sexy::Image* raster=nullptr;std::vector<Binding> bindings;std::vector<float> playerName;float width=1920;};
    LawnApp* app=nullptr;
    Scene wide,narrow;
    Scene& Current(){return app->mWidth*1080.0f/app->mHeight<1680?narrow:wide;}
    const Scene& Current() const{return app->mWidth*1080.0f/app->mHeight<1680?narrow:wide;}
    std::vector<Saved> saved;
    GameSelector* selector=nullptr;
    bool ready=false,active=false;
};
NativeFusionMenu::NativeFusionMenu():mImpl(std::make_unique<Impl>()){}
NativeFusionMenu::~NativeFusionMenu()=default;

bool NativeFusionMenu::Load(LawnApp* app,std::string& error)
{
    if(mImpl->ready)return true;
    try
    {
        std::wstring executable(32768,L'\0');
        const DWORD length=GetModuleFileNameW(nullptr,executable.data(),static_cast<DWORD>(executable.size()));
        if(!length||length>=executable.size())throw std::runtime_error("cannot locate source menu assets");
        executable.resize(length);
        const auto root=std::filesystem::path(executable).parent_path()/"fusion/menu";
        std::ifstream input(root/"menu.json");if(!input)throw std::runtime_error("source menu manifest missing");
        const auto manifest=nlohmann::json::parse(input);
        if(manifest.at("schema")!=1||manifest.at("sourceViewport")!=nlohmann::json::array({1920,1080}))throw std::runtime_error("unsupported source menu schema");
        // The manifest supplies the authored layout for each viewport width;
        // actions and localized button graphics remain native selector controls.
        auto next=std::make_unique<Impl>();next->app=app;
        const std::set<std::string> required{"adventure","minigame","puzzle","survival","store","almanac","zen","options","help","quit","profile"};
        for(bool narrow:{false,true})
        {
            const std::string variant=narrow?"MainMenuFHD-4x3":"MainMenuFHD";
            const auto& scene=manifest.at("variants").at(variant);auto& out=narrow?next->narrow:next->wide;out.width=narrow?1440.0f:1920.0f;
            if(scene.at("background").get<std::string>()!=variant+"-background.png")throw std::runtime_error("invalid source menu image path");
            // Authored layout stays fixed; cleaned siblings remove embedded
            // Chinese decoration and the logo without changing native hitboxes.
            const auto filename=variant+"-clean";
            // The native ImageLib API appends .png itself.
            out.background=app->GetSharedImage(Sexy::StringToSexyString((root/filename).string()));
            auto* image=static_cast<Sexy::Image*>(out.background);
            if(!image)throw std::runtime_error("cannot load clean source menu background: "+filename);
            if(image->GetWidth()<=0||image->GetHeight()<=0||image->GetWidth()>4096||image->GetHeight()>4096||
                std::abs(double(image->GetWidth())*1080.0/image->GetHeight()-out.width)>2.0)
                throw std::runtime_error("clean source menu background bounds/aspect differ");
            out.raster=image;
            std::set<std::string> seen;
            for(const auto& row:scene.at("buttons"))
            {
                const auto name=row.at("button").get<std::string>();auto rect=row.at("rect").get<std::vector<float>>();
                if(!required.contains(name)||!seen.insert(name).second||rect.size()!=4||!std::all_of(rect.begin(),rect.end(),[](float f){return std::isfinite(f);})||rect[2]<=0||rect[3]<=0)
                    throw std::runtime_error("invalid source menu rectangle/binding");
                out.bindings.push_back({name,std::move(rect)});
            }
            if(seen!=required)throw std::runtime_error("source menu binding coverage differs");
            out.playerName=scene.at("playerNameRect").get<std::vector<float>>();
            if(out.playerName.size()!=4||!std::all_of(out.playerName.begin(),out.playerName.end(),[](float f){return std::isfinite(f);}))throw std::runtime_error("invalid source player name rectangle");
        }
        next->ready=true;mImpl=std::move(next);error.clear();return true;
    }
    catch(const std::exception& exception){error=exception.what();return false;}
}

void NativeFusionMenu::Detach(GameSelector* selector)
{
    if(mImpl->selector!=selector)return;
    for(const auto& saved:mImpl->saved)
    {saved.button->Resize(saved.rect.mX,saved.rect.mY,saved.rect.mWidth,saved.rect.mHeight);saved.button->mUsePolygonShape=saved.polygon;saved.button->mMouseVisible=saved.mouse;saved.button->mVisible=saved.visible;saved.button->mBtnNoDraw=saved.noDraw;saved.button->SetDisabled(saved.disabled);}
    mImpl->saved.clear();mImpl->selector=nullptr;mImpl->active=false;
}
bool NativeFusionMenu::Sync(GameSelector* selector)
{
    const bool active=mImpl->ready&&selector&&selector->mApp->GetContentMode()==ContentMode::Fusion&&
        selector->mSelectorState==SELECTOR_IDLE&&selector->mSlideCounter==0&&selector->mX==0&&selector->mY==0;
    if(!active){const bool restored=mImpl->selector!=nullptr;if(restored)Detach(mImpl->selector);return restored;}
    if(mImpl->selector!=selector)
    {
        if(mImpl->selector)Detach(mImpl->selector);
        mImpl->selector=selector;
        for(const auto& binding:mImpl->Current().bindings)
        {
            auto* button=Button(selector,binding.name);if(!button)continue;
            mImpl->saved.push_back({button,Sexy::Rect(button->mX,button->mY,button->mWidth,button->mHeight),button->mUsePolygonShape,button->mMouseVisible,button->mVisible,button->mBtnNoDraw,button->mDisabled});
        }
        std::vector<NewLawnButton*> extras;
#ifdef _HAS_ZOMBATAR
        extras.push_back(selector->mZombatarButton);
#endif
#ifdef _HAS_ACHIEVEMENTS
        extras.push_back(selector->mAchievementsButton);
        extras.push_back(selector->mTrophyButton);
#endif
#ifdef _HAS_MORESCREEN
        extras.push_back(selector->mQuickPlayButton);
#endif
#ifdef _HAS_UNLOCK
        extras.push_back(selector->mUnlockButton);
#endif
        for(auto* button:extras)if(button)
            mImpl->saved.push_back({button,Sexy::Rect(button->mX,button->mY,button->mWidth,button->mHeight),button->mUsePolygonShape,button->mMouseVisible,button->mVisible,button->mBtnNoDraw,button->mDisabled});
    }
    const auto& scene=mImpl->Current();
    for(const auto& binding:scene.bindings)
    {
        auto* button=Button(selector,binding.name);if(!button)continue;
        const auto rect=SourceRect(binding.source,mImpl->app,scene.width);
        button->Resize(rect.mX,rect.mY,rect.mWidth,rect.mHeight);button->mUsePolygonShape=false;button->mBtnNoDraw=true;
        if(binding.name=="minigame")button->SetDisabled(false); // Source side campaigns have their own progress.
    }
    for(size_t i=scene.bindings.size();i<mImpl->saved.size();++i)
    {mImpl->saved[i].button->mVisible=false;mImpl->saved[i].button->mMouseVisible=false;mImpl->saved[i].button->mBtnNoDraw=true;}
    mImpl->active=true;
    return false;
}
bool NativeFusionMenu::Active(const GameSelector* selector) const
{return mImpl->active&&mImpl->selector==selector&&selector->mApp->GetContentMode()==ContentMode::Fusion;}
bool NativeFusionMenu::Draw(Sexy::Graphics* g,GameSelector* selector) const
{
    if(!Active(selector))return false;
    const auto& scene=mImpl->Current();
    g->PushState();g->ClearClipRect();g->SetLinearBlend(true);
    g->DrawImage(scene.raster,SourceRect({0,0,scene.width,1080},mImpl->app,scene.width),
        Sexy::Rect(0,0,scene.raster->GetWidth(),scene.raster->GetHeight()));
    for(const auto& binding:scene.bindings)
    {
        auto* button=Button(selector,binding.name);if(!button||!button->mVisible)continue;
        // The original localized pak supplies native button captions. In source
        // FHD the Shop graphic says Travel, so it must not label native DaveShop.
        Sexy::Image* art=button->mButtonImage;
        if(button->mIsOver&&button->mOverImage)art=button->mOverImage;
        if(button->mIsDown&&button->mIsOver&&button->mDownImage)art=button->mDownImage;
        if(binding.name=="profile")art=Sexy::IMAGE_REANIM_SELECTORSCREEN_WOODSIGN2_PRESS;
        if(!art)continue;
        auto rect=SourceRect(binding.source,mImpl->app,scene.width);
        if(button->mDisabled){g->SetColorizeImages(true);g->SetColor(Sexy::Color(150,150,150));}
        g->DrawImage(art,rect,Sexy::Rect(0,0,art->GetWidth(),art->GetHeight()));g->SetColorizeImages(false);
    }
    if(mImpl->app->mPlayerInfo)
    {
        const auto rect=SourceRect(scene.playerName,mImpl->app,scene.width);
        auto* font=Sexy::FONT_BRIANNETOD16;
        const int baseline=rect.mY+(rect.mHeight-font->GetHeight())/2+font->GetAscent();
        g->PushState();g->ClipRect(rect);
        TodDrawString(g,mImpl->app->mPlayerInfo->mName,rect.mX+rect.mWidth/2,baseline,
            font,Sexy::Color(255,245,200),DS_ALIGN_CENTER);
        g->PopState();
    }
    g->PopState();return true;
}
}
