#include "NetPresentation377Smoke.h"
#include "../ModText.h"
#include "../Fusion/FusionNativeMenu.h"
#include "../../LawnApp.h"
#include "NetManager.h"
#include "NetLobbyPanel.h"
#include "../Widget/GameSelector.h"
#include "../Widget/GameModesDialog.h"
#include "../Widget/AlmanacDialog.h"
#include "../Widget/StoreScreen.h"
#include "../Widget/UpdateDialog.h"
#include "../../SexyAppFramework/ButtonWidget.h"
#include "../Widget/GameButton.h"
#include "../System/PlayerInfo.h"
#include "../Fusion/FusionCatalog.h"
#include "../Fusion/FusionPortraitCache.h"
#include <filesystem>
#include <fstream>
#include <iterator>
#include <cctype>
#include <stdexcept>
#include <wincrypt.h>
#include "../../third_party/nlohmann/json.hpp"
#include "../../SexyAppFramework/WidgetManager.h"
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <typeinfo>
#include <map>
#include "../Board.h"
#include "../Fusion/FusionNative.h"

namespace
{
struct State
{
    int stage=0,drawAtAction=0,drawAtObservation=0,storePage=-1;
    int plantPageProbe377=0,zombiePageProbe377=0,pageReadyTicket377=-1;
    uint32_t since=0,observedAt=0,hoverAt=0,lastInput=0;
    bool prepared=false,captured=false,timed=false,zenLogged=false,lobbyCollapsedLogged=false;
    Sexy::Rect hover;
    LARGE_INTEGER frequency{},action{},previous{};
    double maximumGapMs=0;
} s;

bool Require(LawnApp* app,bool value,const char* error)
{if(!value)app->CoopSmokeFail(error);return value;}
double Since(LARGE_INTEGER start)
{LARGE_INTEGER now{};QueryPerformanceCounter(&now);return (now.QuadPart-start.QuadPart)*1000.0/s.frequency.QuadPart;}
void Next(LawnApp* app,int stage)
{
    s.stage=stage;s.since=GetTickCount();s.captured=s.timed=false;s.hoverAt=s.observedAt=0;
    s.drawAtAction=app->mDrawCount;QueryPerformanceCounter(&s.action);
    LawnNet::NetTrace("SMOKE_PRESENTATION377_STAGE stage=%d",stage);
}
void Timing(LawnApp* app,const char* tag)
{
    if(s.timed||app->mDrawCount<=s.drawAtAction)return;
    s.timed=true;LawnNet::NetTrace("SMOKE_PRESENTATION377_LATENCY tag=%s ms=%.3f qpc=1 actualDraw=1",tag,Since(s.action));
}
bool Capture(LawnApp* app,const char* tag)
{
    if(s.captured)return true;
    if(!s.observedAt){s.observedAt=GetTickCount();s.drawAtObservation=app->mDrawCount;return false;}
    if(GetTickCount()-s.observedAt<250||!app->CoopSmokeEnsureFreshFrameAfterDraw(s.drawAtObservation+2))return false;
    if(!Require(app,app->CoopSmokeCaptureFrame((std::string("presentation377_")+tag).c_str()),"presentation377 actual renderer capture failed"))return false;
    s.captured=true;LawnNet::NetTrace("SMOKE_PRESENTATION377_FRAME tag=%s width=%d height=%d actualRenderer=1 visualReviewPending=1",tag,app->mWidth,app->mHeight);return true;
}
bool Click(LawnApp* app,const Sexy::Rect& rect,Sexy::Widget* expected=nullptr,GameButton* manual=nullptr)
{
    const uint32_t now=GetTickCount();if(s.lastInput&&now-s.lastInput<150)return false;
    if(!s.hoverAt||!(s.hover==rect))
    {
        s.hover=rect;s.hoverAt=now;SDL_Event motion{};motion.type=SDL_EVENT_MOUSE_MOTION;
        motion.motion.windowID=SDL_GetWindowID(app->mSDLWindow);motion.motion.x=rect.mX+rect.mWidth*.5f;motion.motion.y=rect.mY+rect.mHeight*.5f;
        Require(app,SDL_PushEvent(&motion),"presentation377 window motion failed");return false;
    }
    if(now-s.hoverAt<100)return false;
    if(expected&&(!expected->mIsOver||app->mWidgetManager->mOverWidget!=expected))return false;
    if(manual&&!manual->IsMouseOver())return false;
    for(bool down:{true,false})
    {
        SDL_Event event{};event.type=down?SDL_EVENT_MOUSE_BUTTON_DOWN:SDL_EVENT_MOUSE_BUTTON_UP;
        event.button.windowID=SDL_GetWindowID(app->mSDLWindow);event.button.button=SDL_BUTTON_LEFT;event.button.down=down;event.button.clicks=1;
        event.button.x=rect.mX+rect.mWidth*.5f;event.button.y=rect.mY+rect.mHeight*.5f;
        if(!Require(app,SDL_PushEvent(&event),"presentation377 window click failed"))return false;
    }
    s.lastInput=now;s.hoverAt=0;
    LawnNet::NetTrace("SMOKE_PRESENTATION377_INPUT stage=%d x=%d y=%d nativeHover=%d manualHover=%d",s.stage,
        rect.mX+rect.mWidth/2,rect.mY+rect.mHeight/2,expected?expected->mIsOver:0,manual?manual->IsMouseOver():0);
    return true;
}
Sexy::Rect Absolute(Sexy::Widget* widget)
{const auto p=widget->GetAbsPos();return Sexy::Rect(p.mX,p.mY,widget->mWidth,widget->mHeight);}
Sexy::Rect Local(Sexy::Widget* parent,const Sexy::Rect& rect)
{const auto p=parent->GetAbsPos();return Sexy::Rect(p.mX+rect.mX,p.mY+rect.mY,rect.mWidth,rect.mHeight);}
const char* WidgetType(Sexy::Widget* widget)
{return widget?typeid(*widget).name():"null";}
void ZenEvidence(LawnApp* app,const char* tag)
{
    auto* selector=app->mGameSelector;auto* button=selector->mZenGardenButton;
    auto* lobby=app->mNetLobbyPanel;const auto b=Absolute(button);
    const auto panel=lobby?lobby->GetPanelRect():Sexy::Rect();
    const auto dash=lobby?lobby->GetButtonRect(LawnNet::NetLobbyPanel::BTN_TOGGLE):Sexy::Rect();
    LawnNet::NetTrace("SMOKE_PRESENTATION377_ZEN tag=%s type=%s rect=%d,%d,%d,%d visible=%d mouse=%d disabled=%d noDraw=%d over=%d translate=%d,%d artOffset=%d,%d polygon=%d manager=%d parent=%s selectorState=%d slide=%d lastMouse=%d,%d overType=%s lobbyCollapsed=%d lobbyVisible=%d lobbyMouse=%d lobbyOrigin=%d,%d lobbyRect=%d,%d,%d,%d dash=%d,%d,%d,%d",
        tag,WidgetType(button),b.mX,b.mY,b.mWidth,b.mHeight,button->mVisible,button->mMouseVisible,button->mDisabled,button->mBtnNoDraw,button->mIsOver,
        button->mTranslateX,button->mTranslateY,button->mButtonOffsetX,button->mButtonOffsetY,button->mUsePolygonShape,button->mWidgetManager==app->mWidgetManager,
        WidgetType(dynamic_cast<Sexy::Widget*>(button->mParent)),selector->mSelectorState,selector->mSlideCounter,
        app->mWidgetManager->mLastMouseX,app->mWidgetManager->mLastMouseY,WidgetType(app->mWidgetManager->mOverWidget),
        lobby?lobby->IsCollapsed():-1,lobby?lobby->mVisible:0,lobby?lobby->mMouseVisible:0,lobby?lobby->mX:0,lobby?lobby->mY:0,
        panel.mX,panel.mY,panel.mWidth,panel.mHeight,dash.mX,dash.mY,dash.mWidth,dash.mHeight);
    for(int row=0;row<3;++row)for(int col=0;col<3;++col)
    {
        const int x=b.mX+b.mWidth*(1+col*2)/6,y=b.mY+b.mHeight*(1+row*2)/6;
        auto* hit=app->mWidgetManager->GetWidgetAt(x,y,nullptr,nullptr);
        LawnNet::NetTrace("SMOKE_PRESENTATION377_ZEN_HIT tag=%s x=%d y=%d type=%s isZen=%d isLobby=%d pointVisible=%d",tag,x,y,WidgetType(hit),hit==button,hit==lobby,button->IsPointVisible(x-b.mX,y-b.mY));
    }
}
bool Button(LawnApp* app,Sexy::Widget* button,Sexy::Widget* parent=nullptr)
{
    if(!Require(app,button!=nullptr,"presentation377 required native button absent"))return false;
    if(button->mDisabled||!button->mVisible||!button->mMouseVisible)return false;
    const auto bounds=parent?Local(parent,Sexy::Rect(button->mX,button->mY,button->mWidth,button->mHeight)):Absolute(button);
    // Keep a valid hover point stable while source animation tracks move.
    if(s.hoverAt&&bounds.Contains(s.hover.mX,s.hover.mY)&&
        app->mWidgetManager->GetWidgetAt(s.hover.mX,s.hover.mY,nullptr,nullptr)==button)
        return Click(app,s.hover,button);
    // Source selector buttons can overlap and use transparent/polygon hit
    // geometry. Choose a point actually routed to this widget, not its center.
    for(int row=0;row<5;++row)for(int column=0;column<5;++column)
    {
        const int x=bounds.mX+bounds.mWidth*(1+column*2)/10;
        const int y=bounds.mY+bounds.mHeight*(1+row*2)/10;
        if(x<0||y<0||x>=app->mWidth||y>=app->mHeight)continue;
        if(app->mWidgetManager->GetWidgetAt(x,y,nullptr,nullptr)==button)
            return Click(app,Sexy::Rect(x,y,1,1),button);
    }
    return false;
}
bool Button(LawnApp* app,NewLawnButton* button,Sexy::Widget* parent=nullptr)
{
    // Native selector/Store buttons are manually Render'ed while mBtnNoDraw
    // remains true. Their actual input still belongs to WidgetManager.
    return Button(app,static_cast<Sexy::Widget*>(button),parent);
}
bool Button(LawnApp* app,GameButton* button,Sexy::Widget* parent=nullptr)
{
    if(!Require(app,button!=nullptr,"presentation377 required manual native button absent"))return false;
    if(button->mDisabled||button->mBtnNoDraw)return false;
    return Click(app,Local(parent?parent:button->mParentWidget,Sexy::Rect(button->mX,button->mY,button->mWidth,button->mHeight)),nullptr,button);
}
AlmanacDialog* Book(LawnApp* app)
{return dynamic_cast<AlmanacDialog*>(app->GetDialog(DIALOG_ALMANAC));}
bool Menu(LawnApp* app)
{
    if(!app->mGameSelector||!app->mGameSelector->MainMenuIconsVisible()||app->mGameSelector->mLoading||app->GetDialogCount()!=0)return false;
    return app->GetContentMode()!=LawnFusion::ContentMode::Fusion||
        (app->mFusionMenuVisuals&&app->mFusionMenuVisuals->Active(app->mGameSelector));
}
bool Centered(LawnApp* app,Sexy::Widget* widget)
{
    const auto p=widget->GetAbsPos();return Require(app,p.mX==(app->mWidth-widget->mWidth)/2&&p.mY==(app->mHeight-widget->mHeight)/2,"presentation377 native dialog not centered");
}
bool HiddenSidePanels(LawnApp* app)
{
    auto* menu=app->mGameSelector;if(!menu)return false;
#ifdef _HAS_ZOMBATAR
    if(!Require(app,!menu->mZombatarWidget->mVisible,"presentation377 inactive Zombatar panel exposed"))return false;
#endif
#ifdef _HAS_LEVELSELECTOR
    if(!Require(app,!menu->mLevelSelectorWidget->mVisible,"presentation377 inactive level panel exposed"))return false;
#endif
    return true;
}
bool EntryReady(AlmanacDialog* book,bool model=false)
{
    bool russian=false,portrait=false,sourceModel=false,translated=false;
    if(!book->GetFusionRenderedEntryStatus(russian,portrait,sourceModel,&translated))return false;
    const bool localeReady=LawnModText::Locale()=="en"?translated&&!russian:russian;
    return localeReady&&portrait&&(!model||sourceModel);
}
bool PortraitPages377()
{const char* value=std::getenv("PVZ_COOP_SMOKE_PORTRAIT_PAGES377");return value&&std::strcmp(value,"1")==0;}
bool AllPortraitPages377(LawnApp* app,AlmanacDialog* book,bool plants)
{
    auto* cache=app->mFusionAlmanacPortraits.get();
    if(!Require(app,cache&&cache->HasBakedPages377(),"all-page QA requires admitted baked pages; legacy fallback is not acceptance"))return false;
    const auto group=plants?LawnFusion::FusionPortraitGroup::Plants:LawnFusion::FusionPortraitGroup::Zombies;
    const size_t count=plants?LawnFusion::FusionPlantAlmanacCount():LawnFusion::FusionZombieAlmanacCount();
    const size_t capacity=plants?40:25,pages=(count+capacity-1)/capacity;
    if(!Require(app,pages>=4,"all-page QA requires four pages for the LRU revisit"))return false;
    int& step=plants?s.plantPageProbe377:s.zombiePageProbe377;
    const size_t visits=pages+1; // 0,1,2,3,0(revisit),4...N: exceeds the three-page LRU.
    const bool restore=size_t(step)>=visits,revisit=step==4;
    const size_t target=restore||revisit?0:step<4?size_t(step):size_t(step-1);
    uint16_t selected=0;size_t page=0;bool actualPlants=false;
    if(!book->GetFusionUiSelection(selected,page,actualPlants))return false;
    if(!Require(app,actualPlants==plants,"all-page QA group changed unexpectedly"))return false;
    if(page!=target)
    {
        if(Click(app,Local(book,Sexy::Rect(page<target?292:32,505,117,46))))
        {
            s.drawAtAction=app->mDrawCount;QueryPerformanceCounter(&s.action);
            s.captured=false;s.observedAt=0;s.pageReadyTicket377=-1;
        }
        return false;
    }
    if(app->mDrawCount<s.drawAtAction+2)return false;
    const size_t first=target*capacity,visible=(std::min)(capacity,count-first);size_t ready=0;
    for(size_t i=first;i<first+visible;++i)
    {
        const auto* entry=plants?LawnFusion::FusionPlantAlmanacAt(i):LawnFusion::FusionZombieAlmanacAt(i);
        if(!Require(app,entry!=nullptr,"all-page QA source entry absent"))return false;
        if(cache->Has(group,entry->id)&&!cache->IsPending(group,entry->id))++ready;
    }
    if(ready!=visible)return false;
    if(restore)return true; // Preserve the original plants/zombies page0 screenshot/detail flow.
    const int ticket=step+(plants?0:32);
    if(s.pageReadyTicket377!=ticket)
    {
        s.pageReadyTicket377=ticket;
        LawnNet::NetTrace("SMOKE_PORTRAIT_PAGES377_READY group=%s page=%zu visit=%d visible=%zu ready=%zu baked=1 actualDraw=%d freshDraws=%d ms=%.3f navigation=SDL revisitAfterPage3=%d",plants?"plants":"zombies",page,step,visible,ready,app->mDrawCount,app->mDrawCount-s.drawAtAction,Since(s.action),revisit?1:0);
    }
    const std::string tag=std::string("portraits_")+(plants?"plants":"zombies")+"_page"+std::to_string(page)+(revisit?"_revisit":"");
    if(!Capture(app,tag.c_str()))return false;
    ++step;s.captured=false;s.observedAt=0;s.pageReadyTicket377=-1;
    return false;
}
bool UpdateUiPrivate377(LawnApp* app)
{
    namespace fs=std::filesystem;
    try
    {
        std::wstring exe(32768,L'\0');const DWORD n=GetModuleFileNameW(nullptr,exe.data(),DWORD(exe.size()));
        if(!n||n>=exe.size())return false;exe.resize(n);
        const auto root=fs::weakly_canonical(fs::path(exe).parent_path());
        const auto leaf=root.filename().wstring();
        if(leaf.size()!=32||!std::all_of(leaf.begin(),leaf.end(),[](wchar_t c){return (c>=L'0'&&c<=L'9')||(c>=L'a'&&c<=L'f');})||
            root.parent_path().filename()!=L"update-ui"||root.parent_path().parent_path().filename()!=L"stage377")return false;
        const auto owned=[&](const std::string& value)
        {
            const auto relative=fs::weakly_canonical(fs::u8path(value)).lexically_relative(root);
            return !relative.empty()&&!relative.is_absolute()&&*relative.begin()!=L"..";
        };
        const DWORD pak=GetFileAttributesW((root/L"main.pak").c_str());
        return pak!=INVALID_FILE_ATTRIBUTES&&!(pak&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))&&
            owned(app->mCoopSmokeManifest.mAppDataDir)&&owned(app->mCoopSmokeManifest.mResultPath);
    }
    catch(...){return false;}
}
Sexy::ButtonWidget* UpdateUiButton377(UpdateDialog* dialog,int id)
{
    for(auto* widget:dialog->mWidgets)
        if(auto* button=dynamic_cast<Sexy::ButtonWidget*>(widget);button&&button->mId==id)return button;
    return nullptr;
}
bool UpdateCycleEnabled377()
{const char* flag=std::getenv("PVZ_COOP_SMOKE_UPDATE_CYCLE377");return flag&&std::strcmp(flag,"1")==0;}
uint64_t UpdateCycleStart377()
{
    static const uint64_t value=[](){FILETIME created{},exit{},kernel{},user{};
        if(!GetProcessTimes(GetCurrentProcess(),&created,&exit,&kernel,&user))return uint64_t(0);
        return (uint64_t(created.dwHighDateTime)<<32)|created.dwLowDateTime;}();return value;
}
std::string UpdateCycleTag377(const char* tag)
{return "cy_"+std::to_string(GetCurrentProcessId())+"_"+std::to_string(UpdateCycleStart377())+"_"+tag;}
bool UpdateUiCapture377(LawnApp* app,const char* tag)
{return UpdateCycleEnabled377()?Capture(app,UpdateCycleTag377(tag).c_str()):Capture(app,tag);}

struct UpdateCycleState377
{
    using Json=nlohmann::json;
    bool initialized=false,verified=false,restoreCheck=false,resumedReady=false;int mode=0;uint32_t requestedAt=0,restoreAt=0;
    std::filesystem::path root,dir;Json initial,readyRecord;
    // mode0 downloads through the original Ready-only flow; mode1 awaits EN,
    // mode2 awaits RU; mode3 is the original process waiting for its own exit.
    std::filesystem::path Checked(const std::filesystem::path& value) const
    {
        const auto absolute=std::filesystem::absolute(value).lexically_normal();
        const auto relative=absolute.lexically_relative(root);
        if(relative.empty()||relative.is_absolute()||*relative.begin()==L"..")throw std::runtime_error("cycle path is outside its owned runtime");
        auto cursor=root;
        for(const auto& component:relative)
        {
            cursor/=component;const DWORD attributes=GetFileAttributesW(cursor.c_str());
            if(attributes!=INVALID_FILE_ATTRIBUTES&&(attributes&FILE_ATTRIBUTE_REPARSE_POINT))throw std::runtime_error("cycle target is linked");
        }
        return absolute;
    }
    Json Read(const std::filesystem::path& path) const
    {
        const auto file=Checked(path);
        if(!std::filesystem::is_regular_file(file)||std::filesystem::file_size(file)>65536)throw std::runtime_error("cycle evidence is missing/oversized");
        std::ifstream input(file);return Json::parse(input);
    }
    void Record(const char* name,Json record) const
    {
        record["schema"]=1;record["pid"]=GetCurrentProcessId();record["processStart100ns"]=UpdateCycleStart377();
        const auto bytes=record.dump(2);const auto file=Checked(dir/name);
        HANDLE handle=CreateFileW(file.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
        if(handle==INVALID_HANDLE_VALUE)throw std::runtime_error("cycle evidence already exists or cannot be created");
        DWORD written=0;const bool okay=WriteFile(handle,bytes.data(),DWORD(bytes.size()),&written,nullptr)&&written==bytes.size()&&FlushFileBuffers(handle);
        CloseHandle(handle);if(!okay)throw std::runtime_error("cycle evidence did not become durable");
    }
    std::string Hash(const std::filesystem::path& path) const
    {
        const auto file=Checked(path);HCRYPTPROV provider=0;HCRYPTHASH hash=0;
        struct Release {HCRYPTPROV& p;HCRYPTHASH& h;~Release(){if(h)CryptDestroyHash(h);if(p)CryptReleaseContext(p,0);}} release{provider,hash};
        if(!CryptAcquireContextW(&provider,nullptr,nullptr,PROV_RSA_AES,CRYPT_VERIFYCONTEXT)||!CryptCreateHash(provider,CALG_SHA_256,0,0,&hash))throw std::runtime_error("cycle SHA256 unavailable");
        std::ifstream input(file,std::ios::binary);if(!input)throw std::runtime_error("cycle file cannot be hashed");
        char block[65536];while(input){input.read(block,sizeof(block));const auto n=input.gcount();if(n&&!CryptHashData(hash,reinterpret_cast<BYTE*>(block),DWORD(n),0))throw std::runtime_error("cycle SHA256 read failed");}
        if(!input.eof())throw std::runtime_error("cycle file read was incomplete");
        BYTE digest[32];DWORD size=sizeof(digest);if(!CryptGetHashParam(hash,HP_HASHVAL,digest,&size,0)||size!=32)throw std::runtime_error("cycle SHA256 result missing");
        const char* hex="0123456789abcdef";std::string result;for(BYTE b:digest){result.push_back(hex[b>>4]);result.push_back(hex[b&15]);}return result;
    }
    void Match(const std::filesystem::path& path,uint64_t size,const std::string& sha) const
    {const auto file=Checked(path);if(!std::filesystem::is_regular_file(file)||std::filesystem::file_size(file)!=size||Hash(file)!=sha)throw std::runtime_error("cycle installed file size/SHA256 differs");}
    void DifferentProcess(const Json& intent) const
    {if(intent.value("pid",DWORD(0))==GetCurrentProcessId()&&intent.value("processStart100ns",uint64_t(0))==UpdateCycleStart377())throw std::runtime_error("cycle restart did not create a new process");}
    void Helper(const std::filesystem::path& path) const
    {
        const auto file=Checked(path);if(!std::filesystem::is_regular_file(file)||std::filesystem::file_size(file)>1048576)throw std::runtime_error("private cycle helper is missing/oversized");
        std::ifstream input(file);const std::string code((std::istreambuf_iterator<char>(input)),std::istreambuf_iterator<char>());
        if(code.find("PVZ_UI_MANIFEST377")==std::string::npos||code.find("-coop-smoke-manifest=")==std::string::npos)throw std::runtime_error("private helper lacks the original-manifest restart shim");
    }
    void ReadyHelper() const
    {
        const auto state=Read(root/".updates/state.json");const auto id=state.at("readyJob").get<std::string>();
        if(id.size()!=32||!std::all_of(id.begin(),id.end(),[](char x){return (x>='0'&&x<='9')||(x>='a'&&x<='f');}))throw std::runtime_error("cycle Ready job identity differs");
        Helper(root/".updates/jobs"/id/"ApplyUpdate.ps1");
    }
    void Initialize(LawnApp* app)
    {
        if(!UpdateUiPrivate377(app)||!app->mCoopSmokeManifest.IsHost()||app->mCoopSmokeManifest.mScenario!=LawnNet::NETSMOKE_SCENARIO_ADVENTURE_1||app->mCoopSmokeManifest.mCloseOnResult||!UpdateCycleStart377())throw std::runtime_error("cycle requires the isolated solo Adventure1 runtime and close_on_result=0");
        std::wstring exe(32768,L'\0');const DWORD n=GetModuleFileNameW(nullptr,exe.data(),DWORD(exe.size()));if(!n||n>=exe.size())throw std::runtime_error("cycle executable path unavailable");exe.resize(n);
        root=std::filesystem::weakly_canonical(std::filesystem::path(exe).parent_path());
        const auto* manifest=std::getenv("PVZ_UI_MANIFEST377");
        if(!manifest||std::filesystem::weakly_canonical(std::filesystem::u8path(manifest))!=std::filesystem::weakly_canonical(std::filesystem::u8path(app->mCoopSmokeManifest.mManifestPath)))throw std::runtime_error("private helper restart manifest differs");
        Checked(app->mCoopSmokeManifest.mManifestPath);Checked(app->mCoopSmokeManifest.mAppDataDir);
        Helper(root/"tools/ApplyUpdate.ps1");
        if(std::filesystem::exists(Checked(app->mCoopSmokeManifest.mResultPath)))throw std::runtime_error("cycle needs a fresh result path; completed results are never replaced");
        dir=Checked(std::filesystem::u8path(app->mCoopSmokeManifest.mAppDataDir)/"update-cycle377");std::filesystem::create_directory(dir);Checked(dir);
        if(std::filesystem::exists(dir/"40-ru-restored.json"))throw std::runtime_error("cycle was already completed; preserve this evidence and use a fresh manifest");
        if(std::filesystem::exists(dir/"10-en-install-intent.json"))
        {
            initial=Read(dir/"10-en-install-intent.json");
            if(initial.value("manifestSha256",std::string())!=Hash(app->mCoopSmokeManifest.mManifestPath)||initial.value("exeSha256",std::string())!=Hash(root/"PlantsVsZombies.exe"))throw std::runtime_error("cycle manifest/executable changed between phases");
            if(std::filesystem::exists(dir/"30-ru-install-intent.json"))
            {
                if(Read(dir/"20-en-activated.json").value("locale",std::string())!="en")throw std::runtime_error("cycle RU intent has no durable English activation evidence");
                DifferentProcess(Read(dir/"30-ru-install-intent.json"));mode=2;
            }
            else {DifferentProcess(initial);mode=1;}
        }
        else if(std::filesystem::exists(Checked(root/".updates/state.json")))
        {
            // Normal startup performs StartCheck; smoke suppresses that notice.
            // Exercise the same real worker Restore path, never edit Ready state.
            auto* service=app->GetUpdateService();
            if(!service||!service->StartCheck())throw std::runtime_error("cycle could not request genuine persisted Ready recovery");
            restoreCheck=true;restoreAt=GetTickCount();
            LawnNet::NetTrace("SMOKE_UPDATE_CYCLE377_RESTORE_REQUEST actualStartCheck=1 smokeAutomaticNoticeSuppressed=1 manualStateWrites=0 cachedJobExpected=1");
        }
        initialized=true;
    }
} cycle377;

bool UpdateCyclePrimary377(LawnApp* app,Sexy::ButtonWidget* primary,const char* marker,UpdateCycleState377::Json record)
{
    const auto rect=Absolute(primary);const auto now=GetTickCount();
    if(primary->mDisabled||!primary->mVisible||!primary->mMouseVisible)return false;
    if(!s.hoverAt||!(s.hover==rect)){Click(app,rect,primary);return false;}
    if(now-s.hoverAt<100||(s.lastInput&&now-s.lastInput<150)||!primary->mIsOver||app->mWidgetManager->mOverWidget!=primary)return false;
    // This durable record is an INSTALL INTENT, never a completion claim.
    // It is committed before queuing actual SDL down/up to the real button.
    cycle377.Record(marker,std::move(record));
    if(!Click(app,rect,primary))throw std::runtime_error("cycle primary SDL input was not queued");
    cycle377.mode=3;cycle377.requestedAt=now;
    LawnNet::NetTrace("SMOKE_UPDATE_CYCLE377_INSTALL_INTENT marker=%s pid=%u nativeSDL=1 partialOnly=1",marker,GetCurrentProcessId());return true;
}
bool UpdateCycleEnglishReady377(LawnApp* app,const LawnUpdate::Snapshot& snapshot,Sexy::ButtonWidget* primary)
{
    auto& c=cycle377;
    if(c.readyRecord.is_null())
    {
    c.ReadyHelper();UpdateCycleState377::Json record;
    record["phase"]="English install intent; not activation";record["manifestSha256"]=c.Hash(app->mCoopSmokeManifest.mManifestPath);
    record["exeSha256"]=c.Hash(c.root/"PlantsVsZombies.exe");record["russianSha256"]=c.Hash(c.root/"main.pak");
    record["russianSize"]=std::filesystem::file_size(c.root/"main.pak");
    auto preparation=c.Read(c.root/"preparation.json");auto original=preparation.at("originalRussianSha256").get<std::string>();
    std::transform(original.begin(),original.end(),original.begin(),[](unsigned char x){return char(std::tolower(x));});
    if(original!=record.at("russianSha256").get<std::string>())throw std::runtime_error("cycle main.pak differs from the prepared original Russian identity");
    if(snapshot.plan.files.size()!=4)throw std::runtime_error("cycle English plan must contain the real four install targets");
    record["englishFiles"]=UpdateCycleState377::Json::array();
    for(const auto& file:snapshot.plan.files)record["englishFiles"].push_back({{"path",file.path},{"size",file.size},{"sha256",file.sha256}});
    record["downloadCache"]="Verified staged/cache reuse allowed; actual network bytes not independently observed";
    record["resumedReady"]=c.resumedReady;c.readyRecord=std::move(record);
    }
    return UpdateCyclePrimary377(app,primary,"10-en-install-intent.json",c.readyRecord);
}
bool UpdateCycleResume377(LawnApp* app)
{
    using LawnUpdate::Phase;auto& c=cycle377;
    if(app->mCoopSmokeResultWritten)return true;
    if(!c.initialized)c.Initialize(app);
    if(c.restoreCheck)
    {
        if(GetTickCount()-c.restoreAt>300000)throw std::runtime_error("cycle persisted Ready verification deadline");
        const auto snapshot=app->GetUpdateService()->GetSnapshot();
        if(snapshot.phase==Phase::Checking)return true;
        if(snapshot.phase!=Phase::Ready||snapshot.kind!=LawnUpdate::ArtifactKind::Language||snapshot.locale!="en"||!snapshot.hasPlan)throw std::runtime_error("cycle existing private Ready job was not recovered as verified English");
        c.restoreCheck=false;c.resumedReady=true;
        LawnNet::NetTrace("SMOKE_UPDATE_CYCLE377_RESTORED_READY actualWorkerVerified=1 englishSelection=AlreadyReady networkTransfer=NotClaimed bytesCounter=%llu totalCounter=%llu",snapshot.receivedBytes,snapshot.totalBytes);
    }
    if(!c.mode)return false;
    if(c.mode==3){if(GetTickCount()-c.requestedAt>30000)throw std::runtime_error("cycle install intent did not exit the original process");return true;}
    if(!s.frequency.QuadPart){QueryPerformanceFrequency(&s.frequency);QueryPerformanceCounter(&s.previous);Next(app,0);}
    if(GetTickCount()-s.since>300000)throw std::runtime_error("cycle native UI phase deadline");
    if(app->mBoard||app->mSeedChooserScreen)throw std::runtime_error("cycle unexpectedly entered gameplay");
    const std::string locale=c.mode==1?"en":"ru";
    auto* service=app->GetUpdateService();if(!service)throw std::runtime_error("cycle real native update service is unavailable after restart");
    if(!c.verified)
    {
        if(LawnModText::Locale()!=locale||!LawnModText::Error().empty()||app->GetModLocale()!=locale)throw std::runtime_error("cycle restarted locale/dictionary validation differs");
        const auto ru=c.initial.at("russianSha256").get<std::string>();const auto size=c.initial.at("russianSize").get<uint64_t>();
        c.Match(c.root/"languages/ru/main.pak",size,ru);
        const auto backup=c.Read(c.root/"languages/ru/backup.json"),active=c.Read(c.root/"languages/active.json");
        if(backup.value("schema",0)!=1||backup.value("size",uint64_t(0))!=size||backup.value("sha256",std::string())!=ru||active.value("schema",0)!=1||active.value("locale",std::string())!=locale||active.value("backupSha256",std::string())!=ru)throw std::runtime_error("cycle trusted RU backup/active metadata differs");
        if(c.mode==1)
        {
            for(const auto& file:c.initial.at("englishFiles"))
            {
                const auto path=file.at("path").get<std::string>();
                if(!LawnUpdate::SafeRelativePath(path)||(path!="main.pak"&&!path.starts_with("languages/en/")))throw std::runtime_error("cycle recorded an unexpected English target");
                const auto sha=file.at("sha256").get<std::string>();c.Match(c.root/path,file.at("size").get<uint64_t>(),sha);
                if(path=="main.pak"&&active.value("pakSha256",std::string())!=sha)throw std::runtime_error("cycle English active main.pak identity differs");
            }
        }
        else {c.Match(c.root/"main.pak",size,ru);if(active.value("pakSha256",std::string())!=ru)throw std::runtime_error("cycle restored active RU main.pak identity differs");}
        c.verified=true;LawnNet::NetTrace("SMOKE_UPDATE_CYCLE377_RELOAD locale=%s pid=%u hashVerified=1 trustedRUBackup=1 dictionaryValidated=1",locale.c_str(),GetCurrentProcessId());
    }
    if(s.stage==0)
    {
        if(!Menu(app)||!Capture(app,UpdateCycleTag377(c.mode==1?"english_menu":"russian_restored_menu").c_str()))return true;
        if(c.mode==2)
        {
            c.Record("40-ru-restored.json",{{"phase","Complete after actual RU restart"},{"mainPakSha256",c.initial.at("russianSha256")},{"locale","ru"},{"englishActivated",true},{"russianRestored",true}});
            LawnNet::NetTrace("SMOKE_UPDATE_CYCLE377_COMPLETE nativeSDL=1 helperRestarts=2 englishActivated=1 russianRestored=1 contentHashesVerified=1 trustedRUBackup=1 noBoard=1 resourceWritesByFixture=0 visualReview=Pending");
            app->CoopSmokeWriteResult(true,nullptr);return true;
        }
        if(!std::filesystem::exists(c.dir/"20-en-activated.json"))c.Record("20-en-activated.json",{{"phase","English activation verified after actual restart"},{"locale","en"},{"mainAndEnglishFilesHashVerified",true}});
        if(Button(app,static_cast<Sexy::Widget*>(app->mGameSelector->mLanguageButton)))Next(app,1);return true;
    }
    auto* dialog=dynamic_cast<UpdateDialog*>(app->GetDialog(DIALOG_MOD_UPDATE));if(!dialog)return true;
    auto* russian=UpdateUiButton377(dialog,103);auto* english=UpdateUiButton377(dialog,104);auto* primary=UpdateUiButton377(dialog,100);
    if(!russian||!english||!primary||!Centered(app,dialog))return true;
    if(s.stage==1)
    {
        if(russian->mDisabled||!english->mDisabled)throw std::runtime_error("cycle actual English language choices differ");
        if(!Capture(app,UpdateCycleTag377("english_choices").c_str()))return true;
        if(Button(app,static_cast<Sexy::Widget*>(russian)))Next(app,2);return true;
    }
    const auto snapshot=service->GetSnapshot();
    if(snapshot.phase==Phase::Failed||snapshot.phase==Phase::Cancelled)throw std::runtime_error("cycle genuine Russian restore worker failed/cancelled");
    if(snapshot.phase!=Phase::Ready)return true;
    bool identity=false;for(const auto& file:snapshot.plan.files)if(file.path=="main.pak")identity=file.sha256==c.initial.at("russianSha256").get<std::string>()&&file.size==c.initial.at("russianSize").get<uint64_t>();
    if(snapshot.kind!=LawnUpdate::ArtifactKind::Language||snapshot.locale!="ru"||snapshot.totalBytes||!identity)throw std::runtime_error("cycle actual Ready RU plan does not restore the original offline backup");
    if(!Require(app,dialog->DisplayLocale()=="ru"&&dialog->mDialogHeader==StringToSexyString("Язык игры")&&
        UpdateUiButton377(dialog,101)->mLabel==StringToSexyString("Отменить"),"cycle Russian request must immediately localize its dialog while the game remains English"))return true;
    if(primary->mDisabled||primary->mLabel!=StringToSexyString("Перезапустить"))return true;
    if(!Capture(app,UpdateCycleTag377("russian_ready").c_str()))return true;
    c.ReadyHelper();UpdateCyclePrimary377(app,primary,"30-ru-install-intent.json",{{"phase","Russian install intent; not restoration"},{"russianSha256",c.initial.at("russianSha256")},{"localeStill","en"}});return true;
}

bool UpdateUi377(LawnApp* app)
{
    using LawnUpdate::Phase;
    static bool checked=false,planLogged=false,downloadSeen=false,prepareSeen=false,progressFrame=false;
    static int lastPhase=-1;static uint64_t expected=0,received=0;
    if(app->mCoopSmokeResultWritten)return true;
    if(!s.frequency.QuadPart){QueryPerformanceFrequency(&s.frequency);QueryPerformanceCounter(&s.previous);Next(app,0);}
    if(!checked)
    {
        checked=true;
        if(!Require(app,app->mCoopSmokeManifest.IsHost()&&app->mCoopSmokeManifest.mScenario==LawnNet::NETSMOKE_SCENARIO_ADVENTURE_1&&
            UpdateUiPrivate377(app),"update-ui377 requires owned private update-ui runtime, isolated solo Adventure1 manifest and regular main.pak"))return true;
    }
    if(!Require(app,!app->mBoard&&!app->mSeedChooserScreen,"update-ui377 unexpectedly entered a Board/chooser"))return true;
    if(GetTickCount()-s.since>300000){app->CoopSmokeFail("update-ui377 native language UI deadline");return true;}
    if(!Require(app,LawnModText::Locale()=="ru"&&LawnModText::Error().empty(),"update-ui377 ready-only flow must retain validated Russian locale before install"))return true;
    if(s.stage==0)
    {
        if(!Menu(app))return true;
        if(!UpdateUiCapture377(app,"update_menu_ru"))return true;
        if(Button(app,static_cast<Sexy::Widget*>(app->mGameSelector->mLanguageButton)))Next(app,1);
        return true;
    }
    auto* dialog=dynamic_cast<UpdateDialog*>(app->GetDialog(DIALOG_MOD_UPDATE));
    if(!dialog){if(s.stage>1)app->CoopSmokeFail("update-ui377 language dialog disappeared");return true;}
    if(!Centered(app,dialog))return true;
    auto* english=UpdateUiButton377(dialog,104);auto* russian=UpdateUiButton377(dialog,103);
    auto* primary=UpdateUiButton377(dialog,100);auto* cancel=UpdateUiButton377(dialog,101);
    if(!Require(app,english&&russian&&primary&&cancel,"update-ui377 missing actual UpdateDialog native children"))return true;
    auto* service=app->GetUpdateService();
    if(!Require(app,service!=nullptr,"update-ui377 real app update service is absent"))return true;
    const auto snapshot=service->GetSnapshot();
    if(s.stage==1)
    {
        if(UpdateCycleEnabled377()&&cycle377.resumedReady)
        {
            if(!Require(app,russian->mDisabled&&english->mDisabled,"cycle recovered Ready must disable both active RU and already-ready EN choices"))return true;
            if(UpdateUiCapture377(app,"update_choices_ru"))Next(app,2);return true;
        }
        if(!Require(app,russian->mDisabled&&!english->mDisabled&&english->mVisible,
            "update-ui377 English selection unavailable or Russian active choice differs"))return true;
        if(!UpdateUiCapture377(app,"update_choices_ru"))return true;
        if(Button(app,static_cast<Sexy::Widget*>(english)))Next(app,2);
        return true;
    }
    if(int(snapshot.phase)!=lastPhase)
    {
        lastPhase=int(snapshot.phase);
        LawnNet::NetTrace("SMOKE_UPDATE_UI377_PHASE phase=%d locale=%s received=%llu total=%llu hasPlan=%d nativeDialog=1",
            lastPhase,snapshot.locale.c_str(),snapshot.receivedBytes,snapshot.totalBytes,snapshot.hasPlan?1:0);
    }
    if(snapshot.phase==Phase::Failed||snapshot.phase==Phase::Cancelled)
    {
        LawnNet::NetTrace("SMOKE_UPDATE_UI377_ERROR phase=%d message=%s",int(snapshot.phase),snapshot.message.c_str());
        app->CoopSmokeFail("update-ui377 genuine language worker failed/cancelled; inspect service message");return true;
    }
    if(!snapshot.hasPlan)return true;
    if(!Require(app,dialog->DisplayLocale()=="en"&&dialog->mDialogHeader==StringToSexyString("Game language")&&
        cancel->mLabel==StringToSexyString("Cancel"),"update-ui377 English request must localize the dialog before changing the Russian game locale"))return true;
    if(!planLogged)
    {
        unsigned names=0;const auto& plan=snapshot.plan;
        if(!Require(app,snapshot.kind==LawnUpdate::ArtifactKind::Language&&snapshot.locale=="en"&&plan.locale=="en"&&plan.downloads.size()==3,
            "update-ui377 real English plan is not the three expected language artifacts"))return true;
        for(const auto& file:plan.downloads)
        {
            if(file.name=="main.en.pak")names|=1;else if(file.name=="mod.en.json")names|=2;else if(file.name=="almanac.en.json")names|=4;
            if(!Require(app,file.size>0&&file.sha256.size()==64&&
                file.url.starts_with("https://raw.githubusercontent.com/LegitAntiAA/PvZ-Coop/")&&
                file.url.find("/"+plan.build.commit+"/")!=std::string::npos,
                "update-ui377 artifact lacks the actual immutable remote URL/hash/size"))return true;
            expected+=file.size;
            LawnNet::NetTrace("SMOKE_UPDATE_UI377_ARTIFACT name=%s bytes=%llu sha256=%s url=%s",file.name.c_str(),file.size,file.sha256.c_str(),file.url.c_str());
        }
        if(!Require(app,names==7,"update-ui377 language plan has duplicate/unexpected artifact names"))return true;
        planLogged=true;
    }
    downloadSeen|=snapshot.phase==Phase::Downloading;prepareSeen|=snapshot.phase==Phase::Preparing;
    if(!Require(app,snapshot.receivedBytes>=received&&snapshot.receivedBytes<=snapshot.totalBytes,
        "update-ui377 actual language byte progress moved backwards/out of bounds"))return true;
    received=snapshot.receivedBytes;
    if(s.stage==2)
    {
        if((snapshot.phase==Phase::Downloading||snapshot.phase==Phase::Preparing)&&snapshot.receivedBytes>0&&primary->mDisabled&&!cancel->mDisabled)
        {
            if(UpdateUiCapture377(app,"update_progress"))
            {
                const auto atFrame=service->GetSnapshot();
                progressFrame=atFrame.phase==Phase::Downloading||atFrame.phase==Phase::Preparing;
                LawnNet::NetTrace("SMOKE_UPDATE_UI377_PROGRESS_FRAME phaseAfterCapture=%d received=%llu total=%llu busyFrameConfirmed=%d",int(atFrame.phase),atFrame.receivedBytes,atFrame.totalBytes,progressFrame?1:0);
                Next(app,3);
            }
        }
        else if(snapshot.phase==Phase::Ready)
        {
            LawnNet::NetTrace("SMOKE_UPDATE_UI377_FAST_READY progressFrame=NotCaptured cachedOrFastWorker=Possible");Next(app,3);
        }
        return true;
    }
    if(snapshot.phase!=Phase::Ready)return true;
    const bool restoredReady=UpdateCycleEnabled377()&&cycle377.resumedReady&&snapshot.receivedBytes==0&&snapshot.totalBytes==0;
    if(!Require(app,restoredReady||(snapshot.receivedBytes==expected&&snapshot.totalBytes==expected),
        "update-ui377 verified Ready byte totals differ from the real three-artifact plan"))return true;
    if(primary->mDisabled||primary->mLabel!=StringToSexyString("Restart"))return true;
    if(!UpdateUiCapture377(app,"update_ready_en"))return true;
    if(UpdateCycleEnabled377()){UpdateCycleEnglishReady377(app,snapshot,primary);return true;}
    LawnNet::NetTrace("SMOKE_UPDATE_UI377_COMPLETE nativeSDL=1 language=en downloads=3 installTargets=%zu bytes=%llu verifiedReady=1 downloadingObserved=%d preparingObserved=%d progressFrame=%d localeStill=ru noBoard=1 install=NotExecuted restart=NotExecuted activatedEnglish=NotExecuted russianRestore=NotExecuted liveBinWrites=0 visualReview=Pending",
        snapshot.plan.files.size(),expected,downloadSeen?1:0,prepareSeen?1:0,progressFrame?1:0);
    app->CoopSmokeWriteResult(true,nullptr);return true;
}


struct SourceMenu41Control {std::string menu,path;int id=0;nlohmann::json action;};
std::vector<SourceMenu41Control>& SourceMenu41Controls()
{
    static std::vector<SourceMenu41Control> controls;
    if(!controls.empty())return controls;
    std::wstring exe(32768,L'\0');const DWORD n=GetModuleFileNameW(nullptr,exe.data(),DWORD(exe.size()));
    if(!n||n>=exe.size())throw std::runtime_error("menu41 executable path missing");exe.resize(n);
    std::ifstream input(std::filesystem::path(exe).parent_path()/"fusion/menu/source41-menu.json");
    const auto data=nlohmann::json::parse(input);
    if(data.at("schema")!=2||data.at("sourceVersion")!="4.1")throw std::runtime_error("menu41 source schema mismatch");
    const auto menus=data.at("menus").get<std::map<std::string,nlohmann::json>>();
    for(const auto&[name,menu]:menus)for(size_t i=0;i<menu.at("nodes").size();++i)
    {
        const auto& node=menu.at("nodes")[i];if(!node.contains("action")||node.at("action").is_null())continue;const auto& action=node.at("action");
        const int hit=action.value("hitNode",int(i));if(hit<0||hit>=int(menu.at("nodes").size()))continue;
        controls.push_back({name,node.at("path").get<std::string>(),5000+int(controls.size()),action});
    }
    return controls;
}
NewLawnButton* SourceMenu41Button(LawnApp* app,const char* path)
{
    const auto& controls=SourceMenu41Controls();const auto found=std::find_if(controls.begin(),controls.end(),[&](const auto& c){return c.path==path;});
    if(!Require(app,found!=controls.end(),"menu41 requested source action missing"))return nullptr;
    if(!app->mGameSelector)return nullptr;
    for(auto* child:app->mGameSelector->mWidgets)if(auto* button=dynamic_cast<NewLawnButton*>(child);button&&button->mId==found->id)
        return button->mVisible&&button->mMouseVisible&&!button->mDisabled?button:nullptr;
    return nullptr;
}
bool SourceMenu41Key(LawnApp* app,SDL_Keycode key)
{
    SDL_Event down{};down.type=SDL_EVENT_KEY_DOWN;down.key.windowID=SDL_GetWindowID(app->mSDLWindow);down.key.key=key;down.key.down=true;
    SDL_Event up=down;up.type=SDL_EVENT_KEY_UP;up.key.down=false;
    return Require(app,SDL_PushEvent(&down)&&SDL_PushEvent(&up),"menu41 SDL key input failed");
}
bool SourceMenu41Mode(LawnApp* app,LawnFusion::ContentMode target)
{
    if(app->GetContentMode()==target)return Menu(app);
    auto* dialog=dynamic_cast<GameModesDialog*>(app->GetDialog(DIALOG_GAME_MODES));
    if(dialog)Click(app,dialog->GetModeButtonRect(target));
    else if(Menu(app))Click(app,app->mGameSelector->GetGameModesButtonRect());
    return false;
}
bool SourceMenu41(LawnApp* app)
{
    if(app->mCoopSmokeResultWritten)return true;
    if(!Require(app,app->IsFusionValidationFixture()&&app->mCoopSmokeManifest.IsHost(),"menu41 requires isolated FusionValidation host"))return true;
    const char* offline = std::getenv("PVZ_COOP_SMOKE_FUSION_SOLO41");
    if(offline && std::strcmp(offline,"1")==0)
    {
        static bool disconnected=false;
        if(!disconnected)
        {
            if(app->mNetManager)app->mNetManager->Disconnect();
            disconnected=true;Next(app,0);
            LawnNet::NetTrace("SMOKE_FUSION_SOLO41_BEGIN netActive=%d",int(app->NetActive()));
            return true;
        }
        if(!Require(app,!app->NetActive(),"solo41 unexpectedly connected"))return true;
        if(GetTickCount()-s.since>60000){app->CoopSmokeFail("solo41 offline Adventure deadline");return true;}
        const auto ready=[&]{if(!s.prepared){s.prepared=true;s.since=GetTickCount();}return GetTickCount()-s.since>=2000;};
        if(s.stage==0)
        {
            if(!SourceMenu41Mode(app,LawnFusion::ContentMode::Fusion)||!ready())return true;
            const auto& controls=SourceMenu41Controls();
            const auto action=std::find_if(controls.begin(),controls.end(),[](const auto& c){return c.menu=="MainMenu"&&c.action.value("kind",std::string{})=="adventure";});
            if(!Require(app,action!=controls.end(),"solo41 source Adventure action missing"))return true;
            auto* button=SourceMenu41Button(app,action->path.c_str());if(!button)return true;
            if(Capture(app,"menu41_solo_main")&&Button(app,button)){s.prepared=false;Next(app,1);}
            return true;
        }
        if(!app->mBoard||app->mGameSelector||!ready())return true;
        if(!Require(app,LawnFusion::IsNativeFusionBoard(app->mBoard),"solo41 offline board is not Fusion"))return true;
        if(!Capture(app,"menu41_solo_board"))return true;
        LawnNet::NetTrace("SMOKE_FUSION_SOLO41_COMPLETE netActive=0 nativeSDL=1 validBoard=1");
        app->CoopSmokeWriteResult(true,nullptr);return true;
    }
    if(!app->NetIsHost())return true;
    if(!s.frequency.QuadPart){QueryPerformanceFrequency(&s.frequency);Next(app,0);}
    const char* locale=std::getenv("PVZ_COOP_SMOKE_FUSION_MENU41_LOCALE");
    if(locale&&!Require(app,LawnModText::Locale()==locale,"menu41 actual installed locale differs from requested fixture"))return true;
    if(GetTickCount()-s.since>30000){app->CoopSmokeFail("menu41 native action/witness deadline");return true;}
    app->mCoopSmokePeerReady=true;
    if(s.stage<31&&!Require(app,!app->mBoard&&!app->mSeedChooserScreen,"menu41 premature game start"))return true;
    const auto advance=[&]{s.prepared=false;Next(app,s.stage+1);};
    const auto ready=[&]{if(!s.prepared){s.prepared=true;s.since=GetTickCount();}return GetTickCount()-s.since>=2000;};
    if(s.stage==27)
    {
        if(!SourceMenu41Mode(app,LawnFusion::ContentMode::Classic)||!ready())return true;
        if(!Require(app,(!app->mFusionMenuVisuals||!app->mFusionMenuVisuals->Active(app->mGameSelector))&&app->mGameSelector->mAdventureButton->mVisible,"menu41 Classic widgets not restored"))return true;
        for(auto* child:app->mGameSelector->mWidgets)if(auto* button=dynamic_cast<NewLawnButton*>(child))
            if(!Require(app,button->mId!=4999&&(button->mId<5000||button->mId>=5000+int(SourceMenu41Controls().size())),"menu41 detached source child retained"))return true;
        if(Capture(app,"menu41_classic_restored"))advance();return true;
    }
    if(s.stage==31)
    {
        if(!app->mBoard||app->mGameSelector||!ready())return true;
        if(!Require(app,app->mBoard->mApp==app&&LawnFusion::IsNativeFusionBoard(app->mBoard),"menu41 source level widget did not create valid native Board"))return true;
        if(!Capture(app,"menu41_started_board"))return true;
        LawnNet::NetTrace("SMOKE_FUSION_MENU41_COMPLETE views=7 nativeSDL=1 fixtureUnlockAll=1 sourceActionIDs=1 classicRestore=1 deferredStart=1 validBoard=1 visualReviewPending=1 locale=%s",LawnModText::Locale().c_str());
        app->CoopSmokeWriteResult(true,nullptr);return true;
    }
    if(!Require(app,app->NetUnlockAllMinigames(),"menu41 explicit isolated unlock-all fixture required"))return true;
    if(s.stage==14)
    {
        auto* dialog=dynamic_cast<LawnDialog*>(app->GetDialog(DIALOG_MESSAGE));if(!dialog||!ready())return true;
        if(Capture(app,"menu41_unavailable_notice")&&Button(app,dialog->mLawnYesButton,dialog))advance();return true;
    }
    if(s.stage==19)
    {
        auto* book=Book(app);if(!book||!ready())return true;
        if(PortraitPages377())
        {
            static int bookStage=0;
            if(bookStage==0)
            {
                if(Capture(app,"menu41_native_almanac")&&Button(app,book->mPlantButton,book))
                {bookStage=1;s.captured=false;s.drawAtAction=app->mDrawCount;}
                return true;
            }
            if(bookStage==1)
            {
                if(book->mOpenPage!=ALMANAC_PAGE_PLANTS||!AllPortraitPages377(app,book,true))return true;
                if(Button(app,book->mIndexButton,book))bookStage=2;
                return true;
            }
            if(bookStage==2)
            {
                if(Button(app,book->mZombieButton,book))
                {bookStage=3;s.captured=false;s.drawAtAction=app->mDrawCount;}
                return true;
            }
            if(bookStage==3)
            {
                if(book->mOpenPage!=ALMANAC_PAGE_ZOMBIES||!AllPortraitPages377(app,book,false))return true;
                bookStage=4;s.captured=false;
            }
            if(Button(app,book->mCloseButton,book))advance();return true;
        }
        if(Capture(app,"menu41_native_almanac")&&Button(app,book->mCloseButton,book))advance();return true;
    }
    if(!SourceMenu41Mode(app,LawnFusion::ContentMode::Fusion))return true;
    if(s.stage==0)if(auto* lobby=app->mNetLobbyPanel;lobby&&lobby->mVisible&&!lobby->IsCollapsed())
    {Click(app,Local(lobby,lobby->GetButtonRect(LawnNet::NetLobbyPanel::BTN_TOGGLE)),lobby);return true;}
    // Witnesses and actions are authored node paths; IDs are derived from the exact source schema.
    struct Step{const char* tag;const char* witness;const char* action;};
    static const Step steps[]={
      {"main","MainMenu/Grave/GraveButtons/ChallengeLevels","MainMenu/Grave/GraveButtons/ChallengeLevels"},
      {"challenge","ChallengeMenu/Levels/FirstBtns/Advanture2","ChallengeMenu/Levels/FirstBtns/Advanture/Window"},
      {"challenge_adventure","ChallengeMenu/Levels/PageAdvantureLevel/Pages/Page1/Lv1/Window","ChallengeMenu/Levels/PageAdvantureLevel/Nextpage"},
      {"challenge_page2","ChallengeMenu/Levels/PageAdvantureLevel/Pages/Page2/Lv21/Window","ChallengeMenu/Levels/PageAdvantureLevel/LastPage"},
      {"challenge_page1_return","ChallengeMenu/Levels/PageAdvantureLevel/Pages/Page1/Lv1/Window","ChallengeMenu/Levels/PageAdvantureLevel/BackToIndex"},
      {"challenge_index","ChallengeMenu/Levels/FirstBtns/Advanture2","ChallengeMenu/Levels/FirstBtns/Advanture2"},
      {"star_chapter1","AdvantureMenu/Pages/Page1/Lv1","AdvantureMenu/NextScene"},
      {"star_chapter2","AdvantureMenu/Pages/Page2/Lv1","AdvantureMenu/LastScene"},
      {"star_chapter1_return","AdvantureMenu/Pages/Page1/Lv1","AdvantureMenu/StarGame"},
      {"star_challenges","AdvantureMenu2/Goback","AdvantureMenu2/Goback"},
      {"star_return","AdvantureMenu/StarGame","AdvantureMenu/Goback"},
      {"challenge_return","ChallengeMenu/Levels/FirstBtns/Advanture2","ChallengeMenu/Goback"},
      {"main_return","MainMenu/Grave/LowerButtons/Travel","MainMenu/Grave/LowerButtons/Travel"},
      {"travel","MainMenu_travel/Grave/LowerButtons/Shop","MainMenu_travel/Grave/GraveButtons/ClassicTravel"},
      {"unused_dialog",nullptr,nullptr},
      {"travel_home","MainMenu_travel/Grave/LowerButtons/Shop","MainMenu_travel/Grave/LowerButtons/Shop"},
      {"main_home","MainMenu/Grave/LowerButtons/Travel","MainMenu/Grave/LowerButtons/Travel"},
      {"travel_escape","MainMenu_travel/Grave/LowerButtons/Shop",nullptr},
      {"main_after_escape","MainMenu/Grave/LowerButtons/Almanac","MainMenu/Grave/LowerButtons/Almanac"},
      {"unused_book",nullptr,nullptr},
      {"main_after_book","MainMenu/Leaves/HotLevel","MainMenu/Leaves/HotLevel"},
      {"hotlevels","HotLevelMenu/Levels/NightSnowAdvanture","HotLevelMenu/Levels/NightSnowAdvanture"},
      {"nightsnow","NightSnowAdvantureMenu/Map/Viewport/Content/Level_1",nullptr},
      {"nightsnow_scrolled","NightSnowAdvantureMenu/Goback",nullptr},
      {"nightsnow_restored","NightSnowAdvantureMenu/Goback","NightSnowAdvantureMenu/Goback"},
      {"hotlevels_return","HotLevelMenu/Levels/NightSnowAdvanture","HotLevelMenu/Goback"},
      {"main_before_classic","MainMenu/Grave/GraveButtons/ChallengeLevels",nullptr},
      {"unused_classic",nullptr,nullptr},
      {"main_reentered","MainMenu/Grave/GraveButtons/ChallengeLevels","MainMenu/Grave/GraveButtons/ChallengeLevels"},
      {"challenge_start","ChallengeMenu/Levels/FirstBtns/Advanture2","ChallengeMenu/Levels/FirstBtns/Advanture2"},
      {"star_before_start","AdvantureMenu/Pages/Page1/Lv1","AdvantureMenu/Pages/Page1/Lv1"}
    };
    if(!Require(app,s.stage>=0&&s.stage<int(std::size(steps)),"menu41 invalid fixture stage"))return true;
    const auto& step=steps[s.stage];if(!SourceMenu41Button(app,step.witness)||!ready())return true;
    static int initialMapX=0;auto* firstMap=SourceMenu41Button(app,"NightSnowAdvantureMenu/Map/Viewport/Content/Level_1");
    if(s.stage==22)initialMapX=firstMap->mX;
    if(s.stage==23&&firstMap&&firstMap->mX==initialMapX)return true;
    if(s.stage==24&&(!firstMap||firstMap->mX!=initialMapX))return true;
    const std::string tag="menu41_"+std::string(step.tag);if(!Capture(app,tag.c_str()))return true;
    LawnNet::NetTrace("SMOKE_FUSION_MENU41_VIEW stage=%d tag=%s witness=%s nativeSDL=1 capturedDraw=%d",s.stage,step.tag,step.witness,app->mCoopSmokeFrameDrawCount);
    bool sent=false;
    if(s.stage==17)sent=SourceMenu41Key(app,SDLK_ESCAPE);
    else if(s.stage==22)sent=SourceMenu41Key(app,SDLK_RIGHT);
    else if(s.stage==23)sent=SourceMenu41Key(app,SDLK_LEFT);
    else if(s.stage==26)sent=true;
    else sent=Button(app,SourceMenu41Button(app,step.action));
    if(sent)advance();return true;
}

const char* MenuPairRole377(LawnApp* app){return app->NetIsHost()?"host":"client";}
bool MenuPairBarrier377(LawnApp* app)
{
    static uint32_t lastChat=0;
    const std::string tag="MENU377_"+std::to_string(s.stage);
    const auto has=[&](int slot){for(const auto& line:app->mNetManager->mChatLines)if(line.mSlot==slot&&line.mText==tag)return true;return false;};
    if(!has(app->mNetManager->GetMySlot())&&(!lastChat||GetTickCount()-lastChat>=500))
    {lastChat=GetTickCount();app->mNetManager->SendChat(tag);}
    return has(0)&&has(1);
}
bool MenuPair377(LawnApp* app)
{
    static int recordedStage=-1;
    static uint32_t sourceActiveAt=0;
    if(app->mCoopSmokeResultWritten)return true;
    if(!s.frequency.QuadPart){QueryPerformanceFrequency(&s.frequency);QueryPerformanceCounter(&s.previous);Next(app,0);}
    if(!Require(app,app->mCoopSmokeManifest.mScenario==LawnNet::NETSMOKE_SCENARIO_ADVENTURE_1,
        "menu377 requires paired Adventure1 manifest; no board is started"))return true;
    if(GetTickCount()-s.since>30000){app->CoopSmokeFail("menu377 authoritative mode/menu barrier timed out");return true;}
    if(!Require(app,!app->mBoard&&!app->mSeedChooserScreen,"menu377 unexpectedly created a board/chooser"))return true;
    if(!app->mNetManager||!app->mNetManager->IsActive()||app->mNetManager->GetPlayerCount()!=2||
        (app->NetIsClient()&&!app->mNetManager->IsConnectedToHost()))return true;
    app->mCoopSmokePeerReady=true;
    // Once the local fresh frame is recorded, finish its barrier even if a
    // faster host has already delivered the following authoritative mode.
    if(recordedStage==s.stage)
    {
        if(!MenuPairBarrier377(app))return true;
        if(s.stage==2)
        {
            LawnNet::NetTrace("SMOKE_MENU_MODE377_COMPLETE role=%s switches=2 noBoard=1 hostInputOnly=1 peerEcho=1 freshFrames=3 visualReviewPending=1",MenuPairRole377(app));
            app->CoopSmokeWriteResult(true,nullptr);return true;
        }
        s.prepared=false;Next(app,s.stage+1);return true;
    }
    const auto target=s.stage==1?LawnFusion::ContentMode::Fusion:LawnFusion::ContentMode::Classic;
    if(s.stage==0&&!Require(app,app->GetContentMode()==target,"menu377 must start Classic on both peers"))return true;
    if(app->NetIsHost()&&app->GetContentMode()!=target)
    {
        auto* modes=dynamic_cast<GameModesDialog*>(app->GetDialog(DIALOG_GAME_MODES));
        if(!modes)
        {
            if(Menu(app))Click(app,app->mGameSelector->GetGameModesButtonRect());
        }
        else if(!s.prepared&&Click(app,modes->GetModeButtonRect(target)))
        {
            s.prepared=true;
            LawnNet::NetTrace("SMOKE_MENU_MODE377_SELECT role=host stage=%d mode=%s nativeSDL=1",s.stage,LawnFusion::ContentModeName(target));
        }
        return true;
    }
    if(app->GetContentMode()!=target||!Menu(app)){sourceActiveAt=0;return true;}
    const bool sourceActive=app->mFusionMenuVisuals&&app->mFusionMenuVisuals->Active(app->mGameSelector);
    if(sourceActive!=(target==LawnFusion::ContentMode::Fusion)){sourceActiveAt=0;return true;}
    if(sourceActive)
    {
        if(!sourceActiveAt)sourceActiveAt=GetTickCount();
        if(GetTickCount()-sourceActiveAt<2000)return true; // Authored MainMenu entrance lasts1.5s.
    }
    else sourceActiveAt=0;
    const char* tag=s.stage==0?"pair_classic_initial":s.stage==1?"pair_fusion":"pair_classic_return";
    if(!Capture(app,tag))return true;
    LawnNet::NetTrace("SMOKE_MENU_MODE377_STATE role=%s stage=%d mode=%s sourceActive=%d noBoard=1 noChooser=1 capturedDraw=%d nativeRenderer=1 authoritativeLobby=1 sourceEntranceSettledMs=%u",
        MenuPairRole377(app),s.stage,LawnFusion::ContentModeName(target),sourceActive?1:0,app->mCoopSmokeFrameDrawCount,static_cast<unsigned>(sourceActive?GetTickCount()-sourceActiveAt:0u));
    recordedStage=s.stage;return true;
}

}

namespace LawnNet
{
bool NetSmokePresentation377RestartPending(LawnApp* app)
{
    return app&&app->CoopSmokeActive()&&UpdateCycleEnabled377()&&cycle377.initialized&&
        cycle377.mode==3&&UpdateUiPrivate377(app)&&app->GetUpdateService()&&
        app->GetUpdateService()->GetSnapshot().phase==LawnUpdate::Phase::Applying;
}
bool NetSmokeUpdatePresentation377(LawnApp* app)
{
    if(app&&UpdateCycleEnabled377()&&app->CoopSmokeActive())
    {
        try {if(UpdateCycleResume377(app))return true;return UpdateUi377(app);}
        catch(const std::exception& error){LawnNet::NetTrace("SMOKE_UPDATE_CYCLE377_ERROR message=%s",error.what());app->CoopSmokeFail(error.what());return true;}
    }
    const char* updateFlag=std::getenv("PVZ_COOP_SMOKE_UPDATE_UI377");
    if(app&&updateFlag&&std::strcmp(updateFlag,"1")==0&&app->CoopSmokeActive())return UpdateUi377(app);
    const char* fullMenu=std::getenv("PVZ_COOP_SMOKE_FUSION_MENU41");
    if(app&&fullMenu&&std::strcmp(fullMenu,"1")==0&&app->CoopSmokeActive())
    {try{return SourceMenu41(app);}catch(const std::exception& e){app->CoopSmokeFail(e.what());return true;}}
    const char* enabled=std::getenv("PVZ_COOP_SMOKE_PRESENTATION377");
    const char* pairFlag=std::getenv("PVZ_COOP_SMOKE_MENU_MODE377");
    const bool pair=pairFlag&&std::strcmp(pairFlag,"1")==0;
    if(!app||(!pair&&(!enabled||std::strcmp(enabled,"1")))||!app->CoopSmokeActive())return false;
    if(pair)return MenuPair377(app);
    if(app->mCoopSmokeResultWritten)return true;
    if(!s.frequency.QuadPart){QueryPerformanceFrequency(&s.frequency);QueryPerformanceCounter(&s.previous);Next(app,0);}
    s.maximumGapMs=(std::max)(s.maximumGapMs,Since(s.previous));QueryPerformanceCounter(&s.previous);
    if(!Require(app,app->mCoopSmokeManifest.IsHost()&&app->IsFusionValidationFixture(),"presentation377 requires isolated solo FusionValidation host"))return true;
    if(GetTickCount()-s.since>30000){app->CoopSmokeFail("presentation377 native UI stage deadline");return true;}
    if(!Require(app,!app->mBoard&&!app->mSeedChooserScreen,"presentation377 left the native menu UI"))return true;
    auto* selector=app->mGameSelector;auto* book=Book(app);
    if(s.stage==0)
    {
        if(!Menu(app))return true;
        if(!s.prepared){app->mPlayerInfo->mFinishedAdventure=1;selector->mUnlockSelectorCheat=true;selector->SyncProfile(false);s.prepared=true;}
        if(!HiddenSidePanels(app)||!Capture(app,"menu"))return true;
        if(Click(app,selector->GetGameModesButtonRect()))Next(app,1);
    }
    else if(s.stage==1)
    {
        auto* modes=dynamic_cast<GameModesDialog*>(app->GetDialog(DIALOG_GAME_MODES));if(!modes)return true;
        if(!Centered(app,modes))return true;
        for(auto mode:{LawnFusion::ContentMode::Classic,LawnFusion::ContentMode::Fusion})
        {const auto r=modes->GetModeButtonRect(mode);if(!Require(app,r.mX>modes->mX+40&&r.mX+r.mWidth<modes->mX+modes->mWidth-40,"presentation377 mode button outside dialog interior"))return true;}
        if(Capture(app,"modes")&&Click(app,modes->GetModeButtonRect(LawnFusion::ContentMode::Fusion)))Next(app,2);
    }
    else if(s.stage==2)
    {
        if(!Menu(app))return true;
        if(!Require(app,app->GetContentMode()==LawnFusion::ContentMode::Fusion,"presentation377 real mode selection failed"))return true;
        const char* exportDirectory=std::getenv("PVZ_COOP_SMOKE_PORTRAIT_EXPORT377");
        if(exportDirectory&&*exportDirectory)
        {
            std::wstring executable(32768,L'\0');const DWORD length=GetModuleFileNameW(nullptr,executable.data(),DWORD(executable.size()));
            if(!Require(app,length&&length<executable.size(),"portrait export cannot locate native assets"))return true;executable.resize(length);
            const auto manifest=std::filesystem::path(executable).parent_path()/L"fusion"/L"almanac"/L"portraits"/L"manifest.json";
            LawnFusion::FusionPortraitCache exporter;std::string error;
            if(!exporter.Load(app,manifest.string(),error,false)){Require(app,false,error.c_str());return true;}
            LawnNet::NetTrace("SMOKE_PORTRAIT_EXPORT377_BEGIN plants=%zu zombies=%zu nativeMenu=1 noBoard=1",LawnFusion::FusionPlantAlmanacCount(),LawnFusion::FusionZombieAlmanacCount());
            if(!exporter.ExportBakedPages377(exportDirectory,error)){Require(app,false,error.c_str());return true;}
            LawnNet::NetTrace("SMOKE_PORTRAIT_EXPORT377_COMPLETE plants=%zu zombies=%zu nativeBake=1 allAlphaVisible=1 noBoard=1",LawnFusion::FusionPlantAlmanacCount(),LawnFusion::FusionZombieAlmanacCount());
            app->CoopSmokeWriteResult(true,nullptr);return true;
        }
        selector->mUnlockSelectorCheat=true;selector->SyncButtons();
        if(!s.zenLogged){ZenEvidence(app,"before_lobby_collapse");s.zenLogged=true;}
        auto* lobby=app->mNetLobbyPanel;
        if(lobby&&lobby->mVisible&&!lobby->IsCollapsed())
        {
            const auto dash=Local(lobby,lobby->GetButtonRect(NetLobbyPanel::BTN_TOGGLE));
            if(dash.mWidth>0&&dash.mHeight>0&&Click(app,dash,lobby))
                NetTrace("SMOKE_PRESENTATION377_LOBBY_COLLAPSE action=nativeSDL_toggle requested=1");
            return true;
        }
        if(!s.lobbyCollapsedLogged){ZenEvidence(app,"after_lobby_collapse");s.lobbyCollapsedLogged=true;}
        if(Button(app,selector->mZenGardenButton))Next(app,3);
    }
    else if(s.stage==3)
    {
        auto* base=app->GetDialog(DIALOG_INFO);if(!base)return true;
        auto* info=dynamic_cast<LawnDialog*>(base);
        if(!Require(app,info!=nullptr,"presentation377 INFO dialog is not the native LawnDialog"))return true;
        if(!Require(app,selector!=nullptr,"presentation377 Zen refusal deleted its menu"))return true;
        if(Capture(app,"zen_refusal")&&Button(app,info->mLawnYesButton,info))Next(app,4);
    }
    else if(s.stage==4)
    {
        if(!Menu(app)||!HiddenSidePanels(app)||!Capture(app,"zen_returned"))return true;
        if(Button(app,selector->mAlmanacButton))Next(app,5);
    }
    else if(s.stage==5||s.stage==8)
    {
        if(!book||book->mOpenPage!=ALMANAC_PAGE_INDEX)return true;
        Timing(app,s.stage==5?"almanac_open_cold":"almanac_open_warm");
        if(!Centered(app,book)||!HiddenSidePanels(app))return true;
        if(Capture(app,s.stage==5?"book_index_cold":"book_index_warm")&&Button(app,s.stage==5?book->mPlantButton:book->mZombieButton,book))Next(app,s.stage==5?6:9);
    }
    else if(s.stage==6)
    {
        if(!book||book->mOpenPage!=ALMANAC_PAGE_PLANTS||!EntryReady(book))return true;
        Timing(app,"plants_tab_portrait_ready");
        if(PortraitPages377()&&!AllPortraitPages377(app,book,true))return true;
        if(Capture(app,"plants")&&Button(app,book->mCloseButton,book))Next(app,7);
    }
    else if(s.stage==7)
    {
        if(Menu(app)&&Button(app,selector->mAlmanacButton))Next(app,8);
    }
    else if(s.stage==9)
    {
        if(!book||book->mOpenPage!=ALMANAC_PAGE_ZOMBIES||!EntryReady(book))return true;
        Timing(app,"zombies_tab_portrait_ready");
        if(PortraitPages377()&&!AllPortraitPages377(app,book,false))return true;
        if(Capture(app,"zombies"))Next(app,10);
    }
    else if(s.stage==10)
    {
        if(!book)return true;size_t index=0;
        while(index<LawnFusion::FusionZombieAlmanacCount()&&LawnFusion::FusionZombieAlmanacAt(index)->id!=206)++index;
        if(!Require(app,index<LawnFusion::FusionZombieAlmanacCount(),"presentation377 MiniKirov absent from source catalog"))return true;
        uint16_t selected=0;size_t page=0;bool plants=false;if(!book->GetFusionUiSelection(selected,page,plants))return true;
        if(!Require(app,!plants,"presentation377 zombie tab lost"))return true;
        if(page!=index/25){Click(app,Local(book,Sexy::Rect(page<index/25?292:32,505,117,46)));return true;}
        if(selected!=206)
        {const size_t cell=index%25;if(Click(app,Local(book,Sexy::Rect(22+int(cell%5)*85,86+int(cell/5)*80,76,76)))){QueryPerformanceCounter(&s.action);s.drawAtAction=app->mDrawCount;s.timed=false;}return true;}
        if(!EntryReady(book,true))return true;Timing(app,"mini_kirov206_portrait_ready");
        if(Capture(app,"mini_kirov206")&&Button(app,book->mCloseButton,book))Next(app,11);
    }
    else if(s.stage==11)
    {if(Menu(app)&&Button(app,selector->mStoreButton))Next(app,12);}
    else if(s.stage==12)
    {
        auto* store=dynamic_cast<StoreScreen*>(app->GetDialog(DIALOG_STORE));if(!store||!store->mDrawnOnce)return true;
        if(!Centered(app,store)||!HiddenSidePanels(app)||!Capture(app,"store"))return true;
        s.storePage=store->mPage;
        if(store->mNextButton->mDisabled){NetTrace("SMOKE_PRESENTATION377_STORE_NEXT status=Skipped reason=native_disabled");if(Button(app,store->mBackButton,store))Next(app,14);}
        else if(Button(app,store->mNextButton,store))Next(app,13);
    }
    else if(s.stage==13)
    {
        auto* store=dynamic_cast<StoreScreen*>(app->GetDialog(DIALOG_STORE));if(!store||store->mPage==s.storePage)return true;
        if(Capture(app,"store_next")&&Button(app,store->mBackButton,store))Next(app,14);
    }
    else if(s.stage==14)
    {
        if(!Menu(app)||!HiddenSidePanels(app)||!Capture(app,"complete_menu"))return true;
        if(PortraitPages377())
        {
            if(!Require(app,s.plantPageProbe377==9&&s.zombiePageProbe377==5,"all-page QA did not visit all12 pages and both LRU revisits"))return true;
            NetTrace("SMOKE_PORTRAIT_PAGES377_COMPLETE plantPages=8 zombiePages=4 catalogIDs=369 page3To0Revisits=2 readyAfterActualDraw=1 nativeSDL=1 offlineAlphaAudit=Required");
        }
        NetTrace("SMOKE_PRESENTATION377_COMPLETE nativeSDL=1 noBoard=1 mini206Portrait=1 qpcMaxUpdateGapMs=%.3f visualReviewPending=1",s.maximumGapMs);
        app->CoopSmokeWriteResult(true,nullptr);
    }
    return true;
}
}
