#pragma once
// Opt-in diagnostics, enabled only by PVZ_COOP_SMOKE_FUSION_PERF377=1.
// Main-thread diagnostic counters; no Board/entity/clock/RNG ownership.
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdlib>

namespace LawnFusion::Perf377
{
enum class Counter : size_t
{
    VisualLoad, PortraitBake, ZombieEnsure, ZombieColdLoad, ZombieRelease,
    ZombieEviction, PoseSample, PoseWorld, NodeQuery, BoxQuery, ActivityQuery,
    DrawQuery, BundleQuery, ModelEnsure, PlantColdLoad, ProjectileColdLoad,
    BoardUpdate, BoardDraw, GameObjects, ZombieUpdate, ZombieDraw, SourceWorld,
    NativeNetworkTick, SnapshotAssembly, SnapshotCapture, SnapshotValidate,
    NetManagerUpdate, NetPump, ClientMessage, SnapshotRx, SnapshotApply, SnapshotDecode,
    NetDrain, EventApply, AudioFoley, AudioLoad, AudioInstance, AudioPlay,
    GeometryBackend, GeometryPrepare, GeometrySubmit, GeometryTriangles, MeshScratchGrowth,
    ZombieSampleUpdate, ZombieSamplePlaying, ZombieSampleActions, ZombieSamplePrey,
    ZombieSampleZombieTarget, ZombieSamplePlantTarget, ZombieSampleAnimate,
    ZombieSampleReanim, ZombieSampleBodyReanim, ZombieSampleReanimColor, Count
};
struct Metric {uint64_t calls=0,nanoseconds=0;};
using Snapshot=std::array<Metric,size_t(Counter::Count)>;

inline bool Enabled()
{
    static const bool enabled=[]
    {
        const char* value=std::getenv("PVZ_COOP_SMOKE_FUSION_PERF377");
        return value&&value[0]=='1'&&value[1]==0;
    }();
    return enabled;
}
inline Snapshot& Counters()
{
    // All call sites are the existing main-thread native resource/query paths.
    // If any are moved to workers later, use per-thread snapshots or atomics.
    static Snapshot counters{};
    return counters;
}
inline void Add(Counter counter,uint64_t calls=1)
{
    if(Enabled())Counters()[size_t(counter)].calls+=calls;
}
inline Snapshot Drain()
{
    Snapshot result{};
    if(Enabled()){result=Counters();Counters()={};}
    return result;
}
class Scope
{
public:
    explicit Scope(Counter counter,bool selected=true):mCounter(counter),mEnabled(Enabled()&&selected)
    {if(mEnabled)mStarted=Clock::now();}
    ~Scope()
    {
        if(!mEnabled)return;
        auto& metric=Counters()[size_t(mCounter)];
        ++metric.calls;
        metric.nanoseconds+=uint64_t(std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now()-mStarted).count());
    }
    Scope(const Scope&)=delete;
    Scope& operator=(const Scope&)=delete;
    double MillisecondsSoFar()const
    {return mEnabled?std::chrono::duration<double,std::milli>(Clock::now()-mStarted).count():0;}
private:
    using Clock=std::chrono::steady_clock;
    Counter mCounter;
    bool mEnabled;
    Clock::time_point mStarted{};
};
// Times are inclusive. PoseSample is already included inside Node/Box/Draw;
// never sum every metric to estimate the total frame time.
}
