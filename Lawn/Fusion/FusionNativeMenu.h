#pragma once
#include <memory>
#include <string>

class LawnApp;
class GameSelector;
namespace Sexy { class Graphics; }

namespace LawnFusion
{
// App-owned, main-thread-only source art cache. Native widgets keep all input,
// visibility/availability and listeners. Detach before destroying a selector.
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
private:
    struct Impl;
    std::unique_ptr<Impl> mImpl;
};
}
