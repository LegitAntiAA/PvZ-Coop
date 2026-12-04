#pragma once
#include <memory>
#include <string>

class LawnApp;
class GameSelector;
namespace Sexy { class Graphics; }

namespace LawnFusion
{
// App-owned source 4.1 presenter and local navigation. Actual source Images and
// RectTransforms use native child widgets; game starts retain host authority.
// Detach before removing or destroying a selector.
class NativeFusionMenu
{
public:
    NativeFusionMenu();
    ~NativeFusionMenu();
    bool Load(LawnApp*,std::string& error);
    // True means a prior source layout was restored; caller then SyncButtons.
    bool Sync(GameSelector*);
    void Detach(GameSelector*);
    bool Active(const GameSelector*) const;
    bool Draw(Sexy::Graphics*,GameSelector*) const;
    bool ButtonDepress(GameSelector*,int id);
    bool KeyDown(GameSelector*,int key);
    bool MouseWheel(GameSelector*,int delta);
private:
    struct Impl;
    std::unique_ptr<Impl> mImpl;
};
}
