#include "FusionNativeMenu.h"
#include "FusionMode.h"
#include "FusionNativeAdventure273.h"
#include "FusionAdventureProgress273.h"
#include "../ModText.h"
#include "../Net/NetManager.h"
#include "../Widget/GameSelector.h"
#include "../Widget/GameButton.h"
#include "../System/PlayerInfo.h"
#include "../../LawnApp.h"
#include "../../Resources.h"
#include "../../SexyAppFramework/Graphics.h"
#include "../../SexyAppFramework/Dialog.h"
#include "../../SexyAppFramework/Font.h"
#include "../../SexyAppFramework/ImageFont.h"
#include "../../SexyAppFramework/SDL3Font.h"
#include "../../SexyAppFramework/MemoryImage.h"
#include "../../SexyAppFramework/SharedImage.h"
#include "../../SexyAppFramework/KeyCodes.h"
#include "../../Sexy.TodLib/TodStringFile.h"
#include "../../third_party/nlohmann/json.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <functional>
#include <limits>
#include <map>
#include <set>
#include <stdexcept>
#include <vector>

namespace LawnFusion
{
namespace
{
using Json=nlohmann::json;
constexpr int kFirstButton41=5000,kScrollButton41=4999;
struct Vec41 {double x=0,y=0;};
Vec41 Vec(const Json& j)
{
    if(!j.is_array()||j.size()!=2)throw std::runtime_error("invalid source UI vector");
    const Vec41 v{j[0].get<double>(),j[1].get<double>()};
    if(!std::isfinite(v.x)||!std::isfinite(v.y))throw std::runtime_error("nonfinite source UI vector");
    return v;
}
std::string LocalText(const char* en,const char* ru)
{return LawnModText::Locale()=="ru"?ru:en;}
std::string ImageName(const Json& j,const char* field)
{
    const auto name=j.value(field,std::string{});
    if(!name.empty()&&(name.size()!=43||name.substr(0,7)!="sprite-"||name.substr(39)!=".png"||
       name.find_first_not_of("0123456789abcdef",7)<39))throw std::runtime_error("invalid source UI sprite path");
    return name;
}
double Slope41(const Json& j)
{
    if(j.is_number())return j.get<double>();
    if(j=="Infinity")return std::numeric_limits<double>::infinity();
    if(j=="-Infinity")return -std::numeric_limits<double>::infinity();
    throw std::runtime_error("invalid source UI tangent");
}
struct Key41 {double time,value,inSlope,outSlope;};
struct Curve41 {std::string path;int axis=0;std::vector<Key41> keys;};
struct Clip41 {double length=0;std::vector<Curve41> curves;};
double Sample41(const Curve41& c,double t)
{
    if(t<=c.keys.front().time)return c.keys.front().value;
    if(t>=c.keys.back().time)return c.keys.back().value;
    for(size_t i=1;i<c.keys.size();++i)if(t<c.keys[i].time)
    {
        const auto&a=c.keys[i-1];const auto&b=c.keys[i];
        if(!std::isfinite(a.outSlope)||!std::isfinite(b.inSlope))return a.value;
        const double dt=b.time-a.time,u=(t-a.time)/dt,u2=u*u,u3=u2*u;
        return (2*u3-3*u2+1)*a.value+(u3-2*u2+u)*dt*a.outSlope+
          (-2*u3+3*u2)*b.value+(u3-u2)*dt*b.inSlope;
    }
    return c.keys.back().value;
}
class SourceScroll41:public NewLawnButton
{
public:
    std::function<void(double)> changed;
    explicit SourceScroll41(ButtonListener* listener):NewLawnButton(nullptr,kScrollButton41,listener)
    {mBtnNoDraw=true;mFrameNoDraw=true;}
    void MouseDown(int x,int y,int clicks)override
    {NewLawnButton::MouseDown(x,y,clicks);if(changed&&mWidth>0)changed(double(x)/mWidth);}
    void MouseDrag(int x,int y)override
    {if(changed&&mWidth>0)changed(double(x)/mWidth);}
};
}
struct NativeFusionMenu::Impl
{
    struct Graphic
    {
        std::string image,hover,en,ru;
        std::array<double,4> color{1,1,1,1};
        double fontSize=32,ppuMultiplier=1;int type=0,control=-1,alignment=2;bool enabled=true,text=false,solid=false,preserve=false;
    };
    struct Node
    {
        std::string name,path,dynamic;int parent=-1;
        Vec41 anchorMin,anchorMax,position,size,pivot,scale;
        bool active=true,clip=false;int visibleAfter=0,unlockAfter=0;Json action;std::vector<Graphic> graphics;
    };
    struct Frame
    {
        Vec41 size,position,scale,pivot;Sexy::Rect bounds,clip;bool active=false;int owner=-1;
    };
    struct Menu {std::vector<Node> nodes;std::map<std::string,int> paths;std::vector<Frame> frames;};
    struct Nav
    {std::string menu="MainMenu";std::map<int,bool> active;std::map<int,int> pages;int chapter=0;double scroll=0;};
    struct Saved
    {Sexy::Widget* widget;bool visible,mouse;};
    struct Control
    {std::string menu;int node=-1,hitNode=-1;std::unique_ptr<NewLawnButton> button;bool available=false,allowed=false,completed=false,held=false;};
    struct Sprite {Sexy::SharedImageRef source,localized;Sexy::Image* image=nullptr;std::array<double,4> border{};double ppu=100;};
    LawnApp* app=nullptr;GameSelector* selector=nullptr;
    std::filesystem::path root;
    std::map<std::pair<std::string,int>,size_t> controlIndex;
    std::map<std::string,Menu> menus;std::map<std::string,Sprite> sprites;std::map<std::string,Clip41> clips;
    std::map<SexyString,std::unique_ptr<Sexy::MemoryImage>> textImages;
    std::vector<Control> controls;std::vector<Saved> saved;std::vector<Nav> stack{Nav{}};
    std::unique_ptr<SourceScroll41> scrollbar;
    bool ready=false,active=false,refreshAvailability=true;
    std::array<uint64_t,19> profileView{};
    std::string previousMenu;
    double seconds=0;
    double Scale()const{return (std::min)(app->mWidth/1920.0,app->mHeight/1080.0);}
    Nav& Current(){return stack.back();}const Nav& Current()const{return stack.back();}
    bool Russian()const{return LawnModText::Locale()=="ru";}
    FusionAdventureProfile273 Profile(uint8_t mode)const
    {
        if(app->NetIsClient())return DefaultFusionCampaignProfile41(mode); // Lobby does not publish the host profile.
        const auto* p=app->mNetManager?app->mNetManager->mConfig.GetFusionSourceProfile41(mode):nullptr;
        return p?*p:DefaultFusionCampaignProfile41(mode);
    }
    bool MainUnlocked(int level)const
    {
        if(app->NetIsClient()||app->NetUnlockAllMinigames())return true;
        const auto profile=Profile(0);return profile.cycle>1||FusionAdventureLevelCompleted273(profile,level,0);
    }
    void RefreshProfile()
    {
        std::array<uint64_t,19> next{};size_t index=0;
        for(uint8_t mode:{uint8_t(0),uint8_t(8),uint8_t(10)})
        {
            const auto p=Profile(mode);next[index++]=p.completedLevels;next[index++]=p.completedLevelsHigh41;
            next[index++]=(uint64_t(p.cycle)<<16)|p.frontierLevel;
            for(auto result:p.sourceStarMissionResults41)next[index++]=result;
        }
        next[index]=uint64_t(app->NetUnlockAllMinigames())|(uint64_t(app->NetIsClient())<<1);
        if(next!=profileView){profileView=next;refreshAvailability=true;}
    }
    void Notice(bool host=false,bool locked=false)
    {
        const SexyString body=host?LawnModText::Text("ui.only_the_host_can_start_games"):
          Sexy::StringToSexyString(locked?LocalText("Complete the earlier Adventure levels first.","Сначала пройдите предыдущие уровни приключения."):LocalText("This source mode is not ported yet.","Этот исходный режим ещё не перенесён."));
        app->LawnMessageBox(DIALOG_MESSAGE,_S("Fusion"),body.c_str(),
          _S("[DIALOG_BUTTON_OK]"),_S(""),Sexy::Dialog::BUTTONS_FOOTER);
    }
    void Availability()
    {
        for(auto& c:controls)
        {
            c.available=true;c.allowed=true;c.completed=false;
            const auto& a=menus.at(c.menu).nodes[c.node].action;const auto kind=a.value("kind",std::string{});
            c.held=kind=="held";
            if(c.held)c.available=c.allowed=false;
            const int unlock=menus.at(c.menu).nodes[c.node].unlockAfter;
            if(unlock&&!MainUnlocked(unlock))c.allowed=false;
            if(kind=="play")
            {
                const int mode=a.value("mode",-1),level=a.value("level",0);const auto profile=Profile(uint8_t(mode));
                c.available=mode>=0&&mode<=255&&level>0&&level<=65535&&NativeSourceCampaignLevelReady41({uint8_t(mode),uint16_t(level)},profile.cycle);
                c.allowed=c.available&&(app->NetIsClient()||CanEnterFusionAdventureLevel273(profile,level,uint8_t(mode)));
                c.completed=!app->NetIsClient()&&FusionAdventureLevelCompleted273(profile,level,uint8_t(mode));
            }
        }
        refreshAvailability=false;
    }
    Sexy::Rect Project(double x,double y,double w,double h)const
    {
        // Source CanvasScaler: ScaleWithScreenSize + Expand, not Fill/crop.
        const double factor=Scale();
        if(w<0){x+=w;w=-w;}if(h<0){y+=h;h=-h;}
        return Sexy::Rect(int(std::lround(x*factor)),int(std::lround(y*factor)),
          (std::max)(0,int(std::lround(w*factor))),(std::max)(0,int(std::lround(h*factor))));
    }
    void Layout()
    {
        auto& menu=menus.at(Current().menu);auto& nav=Current();const double width=app->mWidth/Scale(),height=app->mHeight/Scale();
        const bool authoredMain=nav.menu=="MainMenu"||nav.menu=="MainMenu_travel";
        std::vector<Vec41> positions;positions.reserve(menu.nodes.size());for(const auto&n:menu.nodes)positions.push_back(n.position);
        if(nav.menu=="MainMenu")
        {
            auto apply=[&](const char* name,double time,double mix)
            {
                const auto it=clips.find(name);if(it==clips.end())return;
                for(const auto& curve:it->second.curves)
                {
                    const auto found=menu.paths.find(curve.path);if(found==menu.paths.end())continue; // Retained source orphan in manifest.
                    auto& p=positions[found->second];auto& v=curve.axis?p.y:p.x;v=v+(Sample41(curve,time)-v)*mix;
                }
            };
            if(seconds<1.5)apply("Enter",seconds,1);
            else {apply("Enter",1.5,1);apply("idle",std::fmod(seconds-1.5,2.0),(std::min)(1.0,(seconds-1.5)/.02));}
            apply("water",std::fmod(seconds,2.0),1);apply("cloud",std::fmod(seconds,6.0),1);
        }
        const Sexy::Rect screen(0,0,app->mWidth,app->mHeight);
        for(size_t i=0;i<menu.nodes.size();++i)
        {
            const auto& n=menu.nodes[i];auto& f=menu.frames[i];
            const Frame rootFrame{{width,height},{width/2,height/2},{1,1},{.5,.5},screen,screen,true};
            auto p=n.parent<0?rootFrame:menu.frames[n.parent];
            // Source Main prefabs are authored at16:9. Keep foreground anchors in that
            // reference frame; the original Background subtree retains Canvas Expand.
            if(authoredMain&&n.parent==0&&n.name!="Background")
            {
                const auto& root=menu.nodes.front();
                p.size={1920.0*(root.anchorMax.x-root.anchorMin.x)+root.size.x,
                        1080.0*(root.anchorMax.y-root.anchorMin.y)+root.size.y};
            }
            f.owner=p.owner;
            if(const auto c=controlIndex.find({nav.menu,int(i)});c!=controlIndex.end())f.owner=int(c->second);
            f.active=p.active&&n.active;
            if(const auto a=nav.active.find(int(i));a!=nav.active.end())f.active=p.active&&a->second;
            if(n.parent>=0)if(const auto a=nav.pages.find(n.parent);a!=nav.pages.end())
            {
                int sibling=0;for(size_t j=0;j<i;++j)if(menu.nodes[j].parent==n.parent)++sibling;
                f.active=p.active&&sibling==a->second;
            }
            if(nav.menu=="AdvantureMenu")
            {
                const std::string prefix="AdvantureMenu/Pages/Page";
                if(n.path.rfind(prefix,0)==0&&n.path.find('/',prefix.size())==std::string::npos)
                    f.active=p.active&&n.name=="Page"+std::to_string(nav.chapter+1);
                if(n.path=="AdvantureMenu/LastScene")f.active=p.active&&nav.chapter>0;
                if(n.path=="AdvantureMenu/NextScene")f.active=p.active&&nav.chapter<5;
            }
            if(nav.menu=="NightSnowAdvantureMenu"&&n.name=="Content"&&n.parent>=0)
            {
                const double contentWidth=p.size.x*(n.anchorMax.x-n.anchorMin.x)+n.size.x;
                positions[i].x-=nav.scroll*(std::max)(0.0,contentWidth-p.size.x);
            }
            auto amin=n.anchorMin,amax=n.anchorMax;
            if(nav.menu=="NightSnowAdvantureMenu"&&n.name=="Handle"&&n.path.find("Scrollbar Horizontal/")!=std::string::npos)
            {
                const auto content=menu.paths.find("NightSnowAdvantureMenu/Map/Viewport/Content"),viewport=menu.paths.find("NightSnowAdvantureMenu/Map/Viewport");
                if(content!=menu.paths.end()&&viewport!=menu.paths.end())
                {const double ratio=std::clamp(menu.frames[viewport->second].size.x/(std::max)(1.0,menu.frames[content->second].size.x),0.0,1.0);amin.x=nav.scroll*(1-ratio);amax.x=amin.x+ratio;}
            }
            f.size={p.size.x*(amax.x-amin.x)+n.size.x,p.size.y*(amax.y-amin.y)+n.size.y};
            f.scale={p.scale.x*n.scale.x,p.scale.y*n.scale.y};f.pivot=n.pivot;
            if(!authoredMain&&n.parent==0&&n.name=="Background")
            {
                // Keep backdrop labels in the same uniformly scaled frame as their artwork.
                const double cover=(std::max)({1.0,width/(std::max)(1.0,std::abs(f.size.x*f.scale.x)),height/(std::max)(1.0,std::abs(f.size.y*f.scale.y))});
                f.scale.x*=cover;f.scale.y*=cover;
            }
            f.position={p.position.x+p.scale.x*(p.size.x*(amin.x+(amax.x-amin.x)*n.pivot.x-p.pivot.x)+positions[i].x),
              p.position.y+p.scale.y*(p.size.y*(amin.y+(amax.y-amin.y)*n.pivot.y-p.pivot.y)+positions[i].y)};
            f.bounds=Project(f.position.x-f.pivot.x*f.size.x*f.scale.x,height-f.position.y-(1-f.pivot.y)*f.size.y*f.scale.y,
              f.size.x*f.scale.x,f.size.y*f.scale.y);
            f.clip=n.clip?p.clip.Intersection(f.bounds):p.clip;
            if(authoredMain&&(n.name=="info2"||n.name=="info4"))f.active=false;
            if(n.visibleAfter&&!MainUnlocked(n.visibleAfter))f.active=false;
            if(f.owner>=0&&n.name=="Trophy")f.active=p.active&&controls[f.owner].completed;
            if(f.owner>=0&&(n.name=="Lock"||n.name=="Locked"))f.active=p.active&&!controls[f.owner].allowed;
        }
        for(auto& c:controls)
        {
            const bool show=c.menu==nav.menu&&menu.frames[c.hitNode].active;
            c.button->mVisible=show;c.button->mMouseVisible=show;c.button->mBtnNoDraw=true;
            if(show)
            {
                const auto& f=menu.frames[c.hitNode];const auto rect=f.bounds.Intersection(f.clip);
                c.button->Resize(rect.mX,rect.mY,rect.mWidth,rect.mHeight);
                c.button->SetDisabled(rect.mWidth<=0||rect.mHeight<=0||selector->mStartingGame||selector->mSelectorState!=SELECTOR_IDLE||app->GetDialogCount()>0);
            }
        }
        if(scrollbar)
        {
            const auto found=menu.paths.find("NightSnowAdvantureMenu/Map/Scrollbar Horizontal");
            const bool show=nav.menu=="NightSnowAdvantureMenu"&&found!=menu.paths.end();
            scrollbar->mVisible=show;scrollbar->mMouseVisible=show;
            if(show){const auto& r=menu.frames[found->second].bounds;scrollbar->Resize(r.mX,r.mY,r.mWidth,r.mHeight);}
        }
    }
    Sexy::MemoryImage* TextImage(const SexyString& label)
    {
        auto it=textImages.find(label);if(it!=textImages.end())return it->second.get();
        // The selector's native font is loaded with the menu; Brianne32 belongs to delayed credits.
        auto* font=Sexy::FONT_BRIANNETOD16;
        // Measure the actual fallback glyphs as well as drawing them, including line spacing.
        if(std::any_of(label.begin(),label.end(),[](auto value){return static_cast<uint32_t>(value)>127;}))
            if(auto* bitmap=dynamic_cast<Sexy::ImageFont*>(font))font=bitmap->GetUnicodeFallback();
        std::vector<SexyString> lines;size_t begin=0;
        for(;;){const auto end=label.find('\n',begin);lines.push_back(label.substr(begin,end==SexyString::npos?end:end-begin));if(end==SexyString::npos)break;begin=end+1;}
        int width=1;for(const auto& line:lines)width=(std::max)(width,font->StringWidth(line)+4);
        auto image=std::make_unique<Sexy::MemoryImage>(app);image->Create((std::min)(4096,width),(std::min)(2048,int(lines.size())*font->GetHeight()+4));
        Sexy::Graphics g(image.get());g.SetFont(font);g.SetColor(Sexy::Color::White);
        int y=font->GetAscent()+2;for(const auto& line:lines){g.DrawString(line,2,y);y+=font->GetHeight();}
        image->BitsChanged();auto* result=image.get();textImages.emplace(label,std::move(image));return result;
    }
    const Control* Owner(const std::string& menu,int node)const
    {
        const auto it=controlIndex.find({menu,node});return it==controlIndex.end()?nullptr:&controls[it->second];
    }
    void DrawSprite(Sexy::Graphics* g,Sexy::Image* image,const Sprite& sprite,const Sexy::Rect& dest,int type,double factor,bool mirror)
    {
        auto draw=[&](Sexy::Rect cell,const Sexy::Rect& source)
        {
            if(mirror)cell.mX=dest.mX+dest.mWidth-(cell.mX-dest.mX)-cell.mWidth;
            g->DrawImageMirror(image,cell,source,mirror);
        };
        if(type!=1||std::all_of(sprite.border.begin(),sprite.border.end(),[](double v){return v==0;}))
        {draw(dest,Sexy::Rect(0,0,image->GetWidth(),image->GetHeight()));return;}
        const auto& b=sprite.border;const double fw=(std::min)(1.0,dest.mWidth/(std::max)(1.0,(b[0]+b[2])*factor));
        const double fh=(std::min)(1.0,dest.mHeight/(std::max)(1.0,(b[1]+b[3])*factor));
        const int sx[4]={0,int(b[0]),image->GetWidth()-int(b[2]),image->GetWidth()};
        const int sy[4]={0,int(b[3]),image->GetHeight()-int(b[1]),image->GetHeight()};
        const int dx[4]={dest.mX,dest.mX+int(b[0]*factor*fw),dest.mX+dest.mWidth-int(b[2]*factor*fw),dest.mX+dest.mWidth};
        const int dy[4]={dest.mY,dest.mY+int(b[3]*factor*fh),dest.mY+dest.mHeight-int(b[1]*factor*fh),dest.mY+dest.mHeight};
        for(int y=0;y<3;++y)for(int x=0;x<3;++x)if(sx[x+1]>sx[x]&&sy[y+1]>sy[y]&&dx[x+1]>dx[x]&&dy[y+1]>dy[y])
            draw(Sexy::Rect(dx[x],dy[y],dx[x+1]-dx[x],dy[y+1]-dy[y]),Sexy::Rect(sx[x],sy[y],sx[x+1]-sx[x],sy[y+1]-sy[y]));
    }
};
NativeFusionMenu::NativeFusionMenu():mImpl(std::make_unique<Impl>()){}
NativeFusionMenu::~NativeFusionMenu(){if(mImpl->selector)Detach(mImpl->selector);}
bool NativeFusionMenu::Load(LawnApp* app,std::string& error)
{
    if(mImpl->ready)return true;
    try
    {
        std::wstring executable(32768,L'\0');const DWORD length=GetModuleFileNameW(nullptr,executable.data(),DWORD(executable.size()));
        if(!length||length>=executable.size())throw std::runtime_error("source UI install path unavailable");executable.resize(length);
        auto next=std::make_unique<Impl>();next->app=app;next->root=std::filesystem::path(executable).parent_path()/"fusion/menu";
        std::ifstream input(next->root/"source41-menu.json");if(!input)throw std::runtime_error("source41-menu.json missing");const auto data=Json::parse(input);
        if(data.at("schema")!=2||data.at("sourceVersion")!="4.1"||data.at("canvas")!=Json::array({1920,1080})||data.at("canvasScreenMatchMode")!=1)
            throw std::runtime_error("source UI schema/canvas mismatch");
        if(data.at("sprites").size()>512)throw std::runtime_error("source UI sprite count exceeds package domain");
        for(const auto& [name,row]:data.at("sprites").items())
        {
            const auto safe=ImageName(Json{{"image",name}},"image");Impl::Sprite sprite;
            auto path=next->root/safe;path.replace_extension();sprite.source=app->GetSharedImage(Sexy::StringToSexyString(path.string()));
            auto* image=static_cast<Sexy::Image*>(sprite.source);if(!image||image->GetWidth()<=0||image->GetHeight()<=0||image->GetWidth()>8192||image->GetHeight()>8192)
                throw std::runtime_error("source UI sprite missing: "+safe);
            sprite.image=image;
            if(next->Russian())
            {
                auto ru=next->root/"ru"/safe;
                if(std::filesystem::is_regular_file(ru)){ru.replace_extension();sprite.localized=app->GetSharedImage(Sexy::StringToSexyString(ru.string()));
                    if(auto* localized=static_cast<Sexy::Image*>(sprite.localized);localized&&localized->GetWidth()==image->GetWidth()&&localized->GetHeight()==image->GetHeight())sprite.image=localized;
                    else throw std::runtime_error("localized source sprite bounds mismatch: "+safe);}
            }
            sprite.border=row.at("border").get<std::array<double,4>>();sprite.ppu=row.at("pixelsPerUnit").get<double>();
            if(!std::isfinite(sprite.ppu)||sprite.ppu<=0)throw std::runtime_error("invalid UI pixels per unit");next->sprites.emplace(safe,std::move(sprite));
        }
        for(const char* name:{"MainMenu","MainMenu_travel","ChallengeMenu","HotLevelMenu","AdvantureMenu","AdvantureMenu2","NightSnowAdvantureMenu"})
        {
            Impl::Menu menu;const auto& rows=data.at("menus").at(name).at("nodes");if(rows.empty()||rows.size()>2048)throw std::runtime_error("invalid source UI node count");
            for(const auto& row:rows)
            {
                Impl::Node n;n.name=row.at("name");n.path=row.at("path");n.dynamic=row.value("dynamic",std::string{});n.parent=row.at("parent");n.active=row.at("active");n.clip=row.value("clip",false);n.visibleAfter=row.value("visibleAfterCompleted0",0);n.unlockAfter=row.value("unlockCompleted0",0);
                if(n.parent<-1||n.parent>=int(menu.nodes.size()))throw std::runtime_error("invalid source UI hierarchy");
                n.anchorMin=Vec(row.at("anchorMin"));n.anchorMax=Vec(row.at("anchorMax"));n.position=Vec(row.at("position"));n.size=Vec(row.at("size"));n.scale=Vec(row.at("scale"));n.pivot=Vec(row.at("pivot"));
                n.action=row.value("action",Json{});
                for(const auto& entry:row.at("graphics"))
                {
                    Impl::Graphic v;v.image=ImageName(entry,"image");v.hover=ImageName(entry,"hover");v.control=entry.value("control",-1);v.enabled=entry.value("enabled",true);v.type=entry.value("type",0);v.solid=entry.value("solid",false);v.preserve=entry.value("preserveAspect",false);
                    v.color=entry.at("color").get<std::array<double,4>>();v.text=entry.contains("textEn");
                    for(double value:v.color)if(!std::isfinite(value)||value<0||value>1)throw std::runtime_error("invalid source UI color");
                    if(v.text){v.en=entry.at("textEn");v.ru=entry.at("textRu");v.fontSize=entry.value("fontSize",32.0);v.alignment=entry.value("alignment",2);}
                    if((!v.image.empty()&&!next->sprites.contains(v.image))||(!v.hover.empty()&&!next->sprites.contains(v.hover)))throw std::runtime_error("unbound source UI Image");
                    v.ppuMultiplier=entry.value("ppuMultiplier",1.0);
                    if(!std::isfinite(v.fontSize)||v.fontSize<=0||v.fontSize>1024||!std::isfinite(v.ppuMultiplier)||v.ppuMultiplier<=0)throw std::runtime_error("invalid source UI font/PPU");
                    n.graphics.push_back(std::move(v));
                }
                if(!menu.paths.emplace(n.path,int(menu.nodes.size())).second)throw std::runtime_error("duplicate source UI path");menu.nodes.push_back(std::move(n));
            }
            menu.frames.resize(menu.nodes.size());next->menus.emplace(name,std::move(menu));
        }
        for(const auto&[name,row]:data.at("mainAnimations").items())
        {
            Clip41 clip;clip.length=row.at("length");if(!std::isfinite(clip.length)||clip.length<=0)throw std::runtime_error("invalid UI animation length");
            for(const auto& entry:row.at("curves"))
            {
                Curve41 c;c.path=entry.at("path");c.axis=entry.at("axis");if(c.axis<0||c.axis>1)throw std::runtime_error("invalid UI animation axis");
                for(const auto& k:entry.at("keys")){if(k.size()!=4)throw std::runtime_error("invalid UI key");Key41 key{k[0].get<double>(),k[1].get<double>(),Slope41(k[2]),Slope41(k[3])};
                    if(!std::isfinite(key.time)||!std::isfinite(key.value)||key.time<0||(!c.keys.empty()&&key.time<=c.keys.back().time))throw std::runtime_error("invalid UI key ordering");c.keys.push_back(key);}
                if(c.keys.empty())throw std::runtime_error("empty UI curve");clip.curves.push_back(std::move(c));
            }
            next->clips.emplace(name,std::move(clip));
        }
        next->ready=true;mImpl=std::move(next);error.clear();return true;
    }
    catch(const std::exception& e){error=e.what();return false;}
}
void NativeFusionMenu::Detach(GameSelector* selector)
{
    if(mImpl->selector!=selector)return;
    // A native action may detach this menu from inside the child's MouseUp.
    // Keep that widget alive until the application's input dispatch unwinds.
    if(mImpl->scrollbar)
    {
        mImpl->scrollbar->changed={};selector->RemoveWidget(mImpl->scrollbar.get());
        mImpl->app->SafeDeleteWidget(mImpl->scrollbar.release());
    }
    for(auto& c:mImpl->controls)
    {selector->RemoveWidget(c.button.get());mImpl->app->SafeDeleteWidget(c.button.release());}
    mImpl->controls.clear();mImpl->controlIndex.clear();
    for(auto& saved:mImpl->saved){saved.widget->mVisible=saved.visible;saved.widget->mMouseVisible=saved.mouse;}
    mImpl->saved.clear();mImpl->selector=nullptr;mImpl->active=false;mImpl->stack={Impl::Nav{}};mImpl->seconds=0;
}
bool NativeFusionMenu::Sync(GameSelector* selector)
{
    const bool active=mImpl->ready&&selector&&selector->mApp->GetContentMode()==ContentMode::Fusion&&(selector->mSelectorState==SELECTOR_IDLE||selector->mSelectorState==SELECTOR_OPEN)&&selector->mSlideCounter==0&&selector->mX==0&&selector->mY==0;
    if(!active){const bool restore=mImpl->selector!=nullptr;if(restore)Detach(mImpl->selector);return restore;}
    if(mImpl->selector!=selector)
    {
        if(mImpl->selector)Detach(mImpl->selector);mImpl->selector=selector;
        std::vector<Sexy::Widget*> old{selector->mAdventureButton,selector->mMinigameButton,selector->mPuzzleButton,selector->mOptionsButton,selector->mHelpButton,selector->mQuitButton,
          selector->mStoreButton,selector->mAlmanacButton,selector->mZenGardenButton,selector->mSurvivalButton,selector->mChangeUserButton};
#ifdef _HAS_ZOMBATAR
        old.push_back(selector->mZombatarButton);
#endif
#ifdef _HAS_ACHIEVEMENTS
        old.push_back(selector->mAchievementsButton);old.push_back(selector->mTrophyButton);
#endif
#ifdef _HAS_MORESCREEN
        old.push_back(selector->mQuickPlayButton);
#endif
#ifdef _HAS_UNLOCK
        old.push_back(selector->mUnlockButton);
#endif
        for(auto* widget:old)if(widget)mImpl->saved.push_back({widget,widget->mVisible,widget->mMouseVisible});
        for(auto&[name,menu]:mImpl->menus)for(size_t i=0;i<menu.nodes.size();++i)if(!menu.nodes[i].action.is_null())
        {
            const auto& a=menu.nodes[i].action;const int hit=a.value("hitNode",int(i));if(hit<0||hit>=int(menu.nodes.size()))continue;
            Impl::Control c;c.menu=name;c.node=int(i);c.hitNode=hit;c.button=std::make_unique<NewLawnButton>(nullptr,kFirstButton41+int(mImpl->controls.size()),selector);
            c.button->mBtnNoDraw=true;c.button->mFrameNoDraw=true;selector->AddWidget(c.button.get());mImpl->controlIndex[{name,int(i)}]=mImpl->controls.size();mImpl->controls.push_back(std::move(c));
        }
        mImpl->scrollbar=std::make_unique<SourceScroll41>(selector);mImpl->scrollbar->changed=[impl=mImpl.get()](double value){impl->Current().scroll=std::clamp(value,0.0,1.0);impl->Layout();};selector->AddWidget(mImpl->scrollbar.get());
        mImpl->refreshAvailability=true;mImpl->previousMenu.clear();
    }
    for(auto& saved:mImpl->saved){saved.widget->mVisible=false;saved.widget->mMouseVisible=false;}
    mImpl->RefreshProfile();if(mImpl->refreshAvailability)mImpl->Availability();
    if(mImpl->previousMenu!=mImpl->Current().menu){if(mImpl->Current().menu=="MainMenu")mImpl->seconds=0;mImpl->previousMenu=mImpl->Current().menu;}
    if(mImpl->Current().menu=="MainMenu")mImpl->seconds+=.01;mImpl->active=true;mImpl->Layout();return false;
}
bool NativeFusionMenu::Active(const GameSelector* selector)const
{return mImpl->active&&mImpl->selector==selector&&selector->mApp->GetContentMode()==ContentMode::Fusion;}
bool NativeFusionMenu::ButtonDepress(GameSelector* selector,int id)
{
    if(!Active(selector))return false;if(id==kScrollButton41)return true;
    if(id<kFirstButton41||id-kFirstButton41>=int(mImpl->controls.size()))return false;
    const auto& c=mImpl->controls[id-kFirstButton41];if(c.menu!=mImpl->Current().menu||selector->mStartingGame||!c.button->mVisible||c.button->mDisabled)return true;
    const auto action=mImpl->menus.at(c.menu).nodes[c.node].action;const bool allowed=c.allowed,available=c.available;
    const auto kind=action.value("kind",std::string{});auto* app=mImpl->app;
    if(kind=="menu")
    {
        if(!allowed){mImpl->Notice(false,available);return true;}
        Impl::Nav nav;nav.menu=action.at("menu");
        if(mImpl->menus.contains(nav.menu))
        {
            if(nav.menu=="MainMenu")mImpl->stack={nav};else mImpl->stack.push_back(nav);
            mImpl->refreshAvailability=true;mImpl->Layout();
        }
        return true;
    }
    if(kind=="back")
    {if(action.value("main",false)){mImpl->stack={Impl::Nav{}};}else if(mImpl->stack.size()>1)mImpl->stack.pop_back();mImpl->refreshAvailability=true;mImpl->Layout();return true;}
    if(kind=="group")
    {auto& nav=mImpl->Current();nav.active[action.at("show").get<int>()]=true;nav.active[action.at("hide").get<int>()]=false;mImpl->Layout();return true;}
    if(kind=="page")
    {
        auto& nav=mImpl->Current();const int group=action.at("group"),delta=action.at("delta");int count=0;
        for(const auto& n:mImpl->menus.at(nav.menu).nodes)if(n.parent==group)++count;
        nav.pages[group]=std::clamp(nav.pages[group]+delta,0,(std::max)(0,count-1));mImpl->Layout();return true;
    }
    if(kind=="chapter")
    {auto& nav=mImpl->Current();nav.chapter=std::clamp(nav.chapter+action.at("delta").get<int>(),0,5);mImpl->Layout();return true;}
    if(kind=="adventure")
    {if(app->NetIsClient()){mImpl->Notice(true);return true;}selector->ClickedAdventure();return true;}
    if(kind=="play")
    {
        if(app->NetIsClient()){mImpl->Notice(true);return true;}
        if(!allowed){mImpl->Notice(false,available);return true;}
        const int mode=action.at("mode"),level=action.at("level");app->StartFusionSourceAdventure(level,false,uint8_t(mode));return true;
    }
    if(kind=="url")
    {
        const auto url=action.value("url",std::string{});
        if(url.rfind("https://space.bilibili.com/",0)==0)app->OpenURL(Sexy::StringToSexyString(url),false);
        return true;
    }
    if(kind=="native")
    {
        const auto native=action.value("native",std::string{});
        if(native=="almanac")selector->ButtonDepress(GameSelector::GameSelector_Almanac);
        else if(native=="options")selector->ButtonDepress(GameSelector::GameSelector_Options);
        else if(native=="profile")selector->ButtonDepress(GameSelector::GameSelector_ChangeUser);
        else if(native=="quit")selector->ButtonDepress(GameSelector::GameSelector_Quit);
        return true;
    }
    mImpl->Notice();return true;
}
bool NativeFusionMenu::KeyDown(GameSelector* selector,int key)
{
    if(!Active(selector))return false;
    if(key==Sexy::KEYCODE_ESCAPE)
    {
        if(mImpl->stack.size()>1){mImpl->stack.pop_back();mImpl->Layout();return true;}
        if(!mImpl->Current().active.empty()){mImpl->Current().active.clear();mImpl->Current().pages.clear();mImpl->Layout();return true;}
        return false;
    }
    if(mImpl->Current().menu=="NightSnowAdvantureMenu"&&(key==Sexy::KEYCODE_LEFT||key==Sexy::KEYCODE_RIGHT))
    {mImpl->Current().scroll=std::clamp(mImpl->Current().scroll+(key==Sexy::KEYCODE_LEFT?-.1:.1),0.0,1.0);mImpl->Layout();return true;}
    return false;
}
bool NativeFusionMenu::MouseWheel(GameSelector* selector,int delta)
{
    if(!Active(selector)||mImpl->Current().menu!="NightSnowAdvantureMenu")return false;
    mImpl->Current().scroll=std::clamp(mImpl->Current().scroll-delta*.08,0.0,1.0);mImpl->Layout();return true;
}
bool NativeFusionMenu::Draw(Sexy::Graphics* g,GameSelector* selector)const
{
    if(!Active(selector))return false;
    auto& impl=*mImpl;auto& menu=impl.menus.at(impl.Current().menu);
    g->PushState();g->ClearClipRect();g->SetLinearBlend(true);g->SetColor(Sexy::Color::Black);g->FillRect(0,0,impl.app->mWidth,impl.app->mHeight);
    for(size_t i=0;i<menu.nodes.size();++i)
    {
        const auto& n=menu.nodes[i];const auto& f=menu.frames[i];if(!f.active||f.bounds.mWidth<=0||f.bounds.mHeight<=0)continue;
        const Impl::Control* owner=f.owner>=0?&impl.controls[f.owner]:nullptr;
        if(n.name=="Trophy"&&owner&&!owner->completed)continue;
        if((n.name=="Lock"||n.name=="Locked")&&owner&&owner->allowed)continue;
        for(const auto& graphic:n.graphics)
        {
            if(!graphic.enabled)continue;g->PushState();g->ClipRect(f.clip);
            const double tint=owner&&!owner->allowed&&!owner->held?.48:1.0;const auto& color=graphic.color;
            g->SetColorizeImages(true);g->SetColor(Sexy::Color(int(color[0]*255*tint),int(color[1]*255*tint),int(color[2]*255*tint),int(color[3]*255)));
            if(graphic.text)
            {
                auto label=Sexy::StringToSexyString(impl.Russian()?graphic.ru:graphic.en);
                if(n.name=="Playername"&&impl.app->mPlayerInfo)label=impl.app->mPlayerInfo->mName;
                if(n.dynamic=="adventureChapter"||n.dynamic=="adventureLevel")
                {const int level=impl.Profile(0).frontierLevel;label=Sexy::StringToSexyString(std::to_string(n.dynamic=="adventureChapter"?(level-1)/9+1:(level-1)%9+1));}
                if(impl.Current().menu=="AdvantureMenu"&&n.path=="AdvantureMenu/SubLevel/Text2")
                {int completed=0;const auto profile=impl.Profile(10);for(int j=7;j<=12;++j)completed+=FusionAdventureLevelCompleted273(profile,impl.Current().chapter*12+j,10);label=Sexy::StringToSexyString(std::to_string(completed)+"/6");}
                if(impl.Current().menu=="AdvantureMenu"&&(n.name=="Difficulty"||n.name=="ChapterDifficulty"))label=_S("—");
                if(impl.app->NetIsClient()&&(n.dynamic=="adventureChapter"||n.dynamic=="adventureLevel"||n.path=="AdvantureMenu/SubLevel/Text2"))label=_S("—");
                if(impl.Current().menu=="AdvantureMenu"&&(n.path=="AdvantureMenu/Background/Name"||n.path=="AdvantureMenu/Background/Shadow"))
                {
                    static const char*en[]={"Starlight: Day","Starlight: Night","Starlight: Pool","Starlight: Night Pool","Starlight: Roof","Starlight: Snow"};
                    static const char*ru[]={"Звёздный свет: День","Звёздный свет: Ночь","Звёздный свет: Бассейн","Звёздный свет: Ночной бассейн","Звёздный свет: Крыша","Звёздный свет: Снег"};
                    label=Sexy::StringToSexyString(impl.Russian()?ru[impl.Current().chapter]:en[impl.Current().chapter]);
                }
                if(!label.empty())
                {
                    auto textBounds=f.bounds;
                    if(n.parent>=0&&std::any_of(menu.nodes[n.parent].graphics.begin(),menu.nodes[n.parent].graphics.end(),[](const auto& v){return !v.image.empty();}))
                    {
                        // TMP labels can be wider than their card. Fit native glyphs inside its image.
                        const int width=(std::min)(textBounds.mWidth,menu.frames[n.parent].bounds.mWidth);
                        if(width>0){textBounds.mX+=(textBounds.mWidth-width)/2;textBounds.mWidth=width;}
                    }
                    if(impl.Russian()&&n.name=="Playername")
                    {
                        if(const auto sign=menu.paths.find(impl.Current().menu+"/Nameboard");sign!=menu.paths.end())
                        {
                            const auto& board=menu.frames[sign->second].bounds;
                            textBounds.mY=board.mY+int(std::lround(board.mHeight*110.0/152.0));
                            textBounds.mHeight=(std::max)(1,int(std::lround(board.mHeight*22.0/152.0)));
                        }
                    }
                    auto* raster=impl.TextImage(label);int lines=1;for(auto ch:label)if(ch=='\n')++lines;
                    const double requested=graphic.fontSize*std::abs(f.scale.y)*impl.Scale()*lines;
                    double scale=(std::min)({requested/raster->GetHeight(),double(textBounds.mWidth)/raster->GetWidth(),double(textBounds.mHeight)/raster->GetHeight()});
                    const int w=(std::max)(1,int(std::lround(raster->GetWidth()*scale))),h=(std::max)(1,int(std::lround(raster->GetHeight()*scale)));
                    int x=textBounds.mX+(textBounds.mWidth-w)/2;if(graphic.alignment==1)x=textBounds.mX;if(graphic.alignment==4)x=textBounds.mX+textBounds.mWidth-w;
                    g->DrawImage(raster,Sexy::Rect(x,textBounds.mY+(textBounds.mHeight-h)/2,w,h),Sexy::Rect(0,0,raster->GetWidth(),raster->GetHeight()));
                }
            }
            else if(!graphic.image.empty())
            {
                auto filename=graphic.image;const auto* control=impl.Owner(impl.Current().menu,graphic.control>=0?graphic.control:int(i));
                if(control&&(control->allowed||control->held)&&control->button->mIsOver&&!graphic.hover.empty())filename=graphic.hover;
                auto& sprite=impl.sprites.at(filename);auto destination=f.bounds;
                if(graphic.preserve)
                {
                    const double ratio=(std::min)(double(destination.mWidth)/sprite.image->GetWidth(),double(destination.mHeight)/sprite.image->GetHeight());
                    const int w=int(std::lround(sprite.image->GetWidth()*ratio)),h=int(std::lround(sprite.image->GetHeight()*ratio));
                    destination=Sexy::Rect(destination.mX+(destination.mWidth-w)/2,destination.mY+(destination.mHeight-h)/2,w,h);
                }
                impl.DrawSprite(g,sprite.image,sprite,destination,graphic.type,
                  impl.Scale()*std::abs(f.scale.x)*100/(sprite.ppu*graphic.ppuMultiplier),f.scale.x<0);
            }
            else if(graphic.solid)g->FillRect(f.bounds);
            g->PopState();
        }
    }
    g->PopState();return true;
}
}
