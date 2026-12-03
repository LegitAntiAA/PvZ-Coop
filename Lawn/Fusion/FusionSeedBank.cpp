#include "FusionSeedBank.h"
#include "FusionSourceHammer19Rules.h"
#include "FusionConveyor305Rules.h"
#include "FusionNativePlacement.h"
#include "../Net/NetCommon.h"
#include "../Net/NetGameplayPolicy.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace LawnFusion
{
namespace
{
static_assert(kFusionBankPlayers == LawnNet::NET_MAX_PLAYERS, "Fusion uses the existing co-op slots");
constexpr uint8_t kPlayerMask = (1U << kFusionBankPlayers) - 1;

bool Active(const FusionBankState& state, int slot)
{
    return slot >= 0 && slot < static_cast<int>(kFusionBankPlayers) && (state.activeMask & (1U << slot)) != 0;
}

bool Identity(FusionPlantId kind, bool extra, const FusionBankEligibleCard& card)
{
    return card.kind == kind && card.isExtra == extra;
}

bool Identity(const FusionBankPacket& first, const FusionBankPacket& second)
{
    return first.kind == second.kind && first.isExtra == second.isExtra;
}

const FusionBankEligibleCard* Find(const std::vector<FusionBankEligibleCard>& eligible, FusionPlantId kind, bool extra)
{
    for (const auto& card : eligible) if (Identity(kind, extra, card)) return &card;
    return nullptr;
}

bool EligibleValid(const std::vector<FusionBankEligibleCard>& eligible)
{
    if (eligible.empty()) return false;
    for (size_t i = 0; i < eligible.size(); ++i)
    {
        const auto& card = eligible[i];
        if (card.kind == kFusionNoPlant || !std::isfinite(card.rechargeSeconds) || card.rechargeSeconds < 0.0f)
            return false;
        if(card.baseCost<0)
        {FusionBankEligibleCard source;if(!TryMakeFusionEligibleCard(card.kind,card.isExtra,source)||source.baseCost!=card.baseCost)return false;}
        for (size_t j = 0; j < i; ++j) if (Identity(card.kind, card.isExtra, eligible[j])) return false;
    }
    return true;
}

bool ConveyorEligibleValid(const std::vector<FusionBankEligibleCard>& eligible)
{
    if (!EligibleValid(eligible)) return false;
    for (const auto& card : eligible)
        if (card.isExtra || card.baseCost || card.rechargeSeconds != 0.0f || !FusionFindPlant(card.kind)) return false;
    return true;
}

bool ConveyorSnapshotValid(const FusionBankState& state, const std::vector<FusionBankEligibleCard>& eligible, size_t capacity)
{
    if (capacity != kFusionSourceConveyor305Capacity || !ConveyorEligibleValid(eligible) ||
        !state.epoch || !state.revision || state.difficulty < 1 || state.difficulty > 10 ||
        !state.activeMask || (state.activeMask & ~kPlayerMask) || state.readyMask || state.mysteryMask ||
        (state.phase != FusionBankPhase::Intro && state.phase != FusionBankPhase::Playing) ||
        state.targetCount != kFusionSourceConveyor305Capacity || state.packets.size() > kFusionSourceConveyor305Capacity ||
        state.quotas != std::array<uint8_t,kFusionBankPlayers>{} || !state.nextPacketId ||
        state.nextPacketId > static_cast<uint32_t>((std::numeric_limits<uint16_t>::max)()) + 1) return false;
    uint16_t previousId = 0;
    for (const auto& packet : state.packets)
    {
        if (!packet.id || packet.id <= previousId || packet.id >= state.nextPacketId ||
            !Find(eligible, packet.kind, false) || packet.isExtra || packet.owner != 0xff ||
            packet.randomOrigin || packet.mysteryPending || packet.price || packet.rechargeSeconds != 0.0f ||
            packet.remainingRechargeSeconds != 0.0f || packet.conveyorUses >= (IsFusionSourcePuffKind(packet.kind) ? 3 : 1)) return false;
        previousId = packet.id;
    }
    return true;
}

bool Quotas(size_t target, uint8_t mask, std::array<uint8_t, kFusionBankPlayers>& result)
{
    if (!mask || (mask & ~kPlayerMask) != 0 || target > kFusionBankCapacity) return false;
    bool active[LawnNet::NET_MAX_PLAYERS] = {};
    int quotas[LawnNet::NET_MAX_PLAYERS] = {};
    for (size_t i = 0; i < kFusionBankPlayers; ++i) active[i] = (mask & (1U << i)) != 0;
    if (!LawnNet::NetComputeSeedQuotas(static_cast<int>(target), 0, active, quotas)) return false;
    for (size_t i = 0; i < kFusionBankPlayers; ++i) result[i] = static_cast<uint8_t>(quotas[i]);
    return true;
}

size_t Count(const FusionBankState& state, int slot)
{
    size_t count = 0;
    for (const auto& packet : state.packets) if (packet.owner == slot) ++count;
    return count;
}

void Resolve(FusionBankPacket& packet, const FusionBankEligibleCard& card)
{
    packet.kind = card.kind;
    packet.isExtra = card.isExtra;
    packet.mysteryPending = false;
    packet.price = FusionBankPacketCost(card.baseCost, packet.randomOrigin);
    packet.rechargeSeconds = card.rechargeSeconds;
    packet.remainingRechargeSeconds = 0.0f;
}

bool Same(const FusionBankState& first, const FusionBankState& second)
{
    if (first.epoch != second.epoch || first.revision != second.revision || first.phase != second.phase ||
        first.difficulty != second.difficulty || first.activeMask != second.activeMask || first.readyMask != second.readyMask ||
        first.mysteryMask != second.mysteryMask || first.targetCount != second.targetCount || first.quotas != second.quotas ||
        first.nextPacketId != second.nextPacketId || first.packets.size() != second.packets.size()) return false;
    for (size_t i = 0; i < first.packets.size(); ++i)
    {
        const auto& a = first.packets[i]; const auto& b = second.packets[i];
        if (a.id != b.id || !Identity(a, b) || a.owner != b.owner || a.randomOrigin != b.randomOrigin ||
            a.mysteryPending != b.mysteryPending || a.price != b.price || a.rechargeSeconds != b.rechargeSeconds ||
            a.remainingRechargeSeconds != b.remainingRechargeSeconds || a.conveyorUses != b.conveyorUses) return false;
    }
    return true;
}
}

int FusionBankPacketCost(int baseCost,int randomOrigin)
{return baseCost<0?baseCost:LawnNet::DiscountedPacketCost(baseCost,randomOrigin,0);}

bool TryMakeFusionEligibleCard(FusionPlantId kind, bool extra, FusionBankEligibleCard& output)
{
    const auto* definition = FusionFindPlant(kind);
    if (!definition || !definition->hasStats ||
        !std::isfinite(definition->rechargeSeconds) || definition->rechargeSeconds < 0 ||
        static_cast<double>(definition->rechargeSeconds)*100.0 > (std::numeric_limits<int>::max)()) return false;
    int cost = definition->sunCost;
    if (extra)
    {
        // CardUI.Awake0x18042DD70: exact source kinds6/19, not all Puff tags.
        if (kind == 6 || kind == 19) cost = 25;
        else
        {
            if (cost > (std::numeric_limits<int>::max)()/2 || cost < (std::numeric_limits<int>::min)()/2) return false;
            cost *= 2;
        }
    }
    output = {kind, extra, cost, definition->rechargeSeconds};
    return true;
}

bool TryMakeFusionEnvironmentEligibleCard280(FusionPlantId kind, bool extra, bool night, bool shooting, FusionBankEligibleCard& output)
{
    FusionBankEligibleCard card;
    if(!TryMakeFusionEligibleCard(kind,extra,card))return false;
    if(!night&&!shooting&&(((kind>=6&&kind<=11)||kind==19||kind==25)||(FusionUsesSource41Plant(kind)&&((kind>=42&&kind<=44)||(kind>=358&&kind<=360)||kind==362))))
    {
        const int surcharge=extra?150:75;
        if(card.baseCost>(std::numeric_limits<int>::max)()-surcharge)return false;
        card.baseCost+=surcharge;
    }
    output=card;return true;
}

bool FusionSeedBank::HasContext(uint32_t epoch, FusionBankPhase phase) const
{
    return epoch != 0 && epoch == mState.epoch && mState.phase == phase &&
        mState.revision < (std::numeric_limits<uint32_t>::max)();
}

bool FusionSeedBank::CanChoose(uint32_t epoch, int slot) const
{
    return mPolicy == FusionBankPolicy::Selected && HasContext(epoch, FusionBankPhase::Choosing) && Active(mState, slot);
}

void FusionSeedBank::Commit(FusionBankState& state)
{
    ++state.revision;
    std::swap(mState, state);
}

bool FusionSeedBank::Open(uint32_t epoch, int difficulty, const std::vector<FusionBankEligibleCard>& eligible, uint8_t activeMask, size_t capacity)
{
    if (!epoch || epoch <= mState.epoch || difficulty < 1 || difficulty > 10 || !EligibleValid(eligible) ||
        !capacity || capacity > kFusionBankCapacity) return false;
    FusionBankState state;
    state.epoch = epoch;
    state.revision = 1;
    state.phase = FusionBankPhase::Choosing;
    state.difficulty = static_cast<uint8_t>(difficulty);
    state.activeMask = activeMask;
    state.targetCount = static_cast<uint8_t>((std::min)(capacity, eligible.size()));
    if (!Quotas(state.targetCount, activeMask, state.quotas)) return false;
    mEligible = eligible;
    mCapacity = capacity;
    mState = state;
    mPolicy = FusionBankPolicy::Selected;
    return true;
}

bool FusionSeedBank::OpenHammer19(uint32_t epoch,int difficulty,const std::vector<FusionBankEligibleCard>&eligible,uint8_t activeMask,size_t capacity)
{
 if(!epoch||epoch<=mState.epoch||difficulty<1||difficulty>10||!EligibleValid(eligible)||capacity<5||capacity>kFusionBankCapacity||eligible.size()!=4)return false;
 FusionBankState next;next.epoch=epoch;next.revision=1;next.phase=FusionBankPhase::Intro;next.difficulty=uint8_t(difficulty);next.activeMask=activeMask;next.readyMask=activeMask;next.targetCount=5;
 if(!Quotas(5,activeMask,next.quotas))return false;size_t index=0;
 for(int slot=0;slot<int(kFusionBankPlayers);++slot)for(unsigned n=0;n<next.quotas[slot];++n){
  const auto*card=Find(eligible,sourceHammer19Cards41[index++],false);if(!card)return false;FusionBankPacket packet;packet.id=uint16_t(next.nextPacketId++);packet.owner=uint8_t(slot);Resolve(packet,*card);next.packets.push_back(packet);
 }
 if(!ValidateSnapshot(next,eligible,capacity,FusionBankPolicy::SourceHammer19))return false;
 mState=std::move(next);mEligible=eligible;mCapacity=capacity;mPolicy=FusionBankPolicy::SourceHammer19;return true;
}

bool FusionSeedBank::OpenConveyor(uint32_t epoch, int difficulty, const std::vector<FusionBankEligibleCard>& eligible, uint8_t activeMask)
{
    if (!epoch || epoch <= mState.epoch || difficulty < 1 || difficulty > 10 || !ConveyorEligibleValid(eligible) ||
        !activeMask || (activeMask & ~kPlayerMask)) return false;
    FusionBankState state;
    state.epoch = epoch;
    state.revision = 1;
    state.phase = FusionBankPhase::Intro;
    state.difficulty = static_cast<uint8_t>(difficulty);
    state.activeMask = activeMask;
    state.targetCount = static_cast<uint8_t>(kFusionSourceConveyor305Capacity);
    mEligible = eligible;
    mCapacity = kFusionSourceConveyor305Capacity;
    mState = std::move(state);
    mPolicy = FusionBankPolicy::SourceConveyor;
    return true;
}

bool FusionSeedBank::AppendConveyor(uint32_t epoch, FusionPlantId kind, uint16_t* packetId)
{
    if (mPolicy != FusionBankPolicy::SourceConveyor || !HasContext(epoch, FusionBankPhase::Playing) ||
        mState.packets.size() >= kFusionSourceConveyor305Capacity || !Find(mEligible,kind,false) ||
        mState.nextPacketId > (std::numeric_limits<uint16_t>::max)()) return false;
    FusionBankState state = mState;
    FusionBankPacket packet;
    packet.id = static_cast<uint16_t>(state.nextPacketId++);
    packet.kind = kind;
    state.packets.push_back(packet);
    Commit(state);
    if (packetId) *packetId = packet.id;
    return true;
}

bool FusionSeedBank::ConsumeConveyor(uint32_t epoch, int slot, uint16_t packetId)
{
    if (mPolicy != FusionBankPolicy::SourceConveyor || !PeekReadyPacket(epoch,slot,packetId)) return false;
    FusionBankState state = mState;
    const auto packet = std::find_if(state.packets.begin(),state.packets.end(),
        [=](const auto& value) { return value.id == packetId; });
    if (++packet->conveyorUses >= (IsFusionSourcePuffKind(packet->kind) ? 3 : 1)) state.packets.erase(packet);
    Commit(state);
    return true;
}

bool FusionSeedBank::Choose(uint32_t epoch, int slot, FusionPlantId kind, bool isExtra, uint16_t* packetId)
{
    if (!CanChoose(epoch, slot) || (mState.mysteryMask & (1U << slot)) || Count(mState, slot) >= mState.quotas[slot] ||
        mState.nextPacketId > (std::numeric_limits<uint16_t>::max)()) return false;
    const auto* card = Find(mEligible, kind, isExtra);
    if (!card) return false;
    for (const auto& packet : mState.packets) if (!packet.mysteryPending && packet.kind == kind && packet.isExtra == isExtra) return false;
    FusionBankState state = mState;
    FusionBankPacket packet;
    packet.id = static_cast<uint16_t>(state.nextPacketId++);
    packet.owner = static_cast<uint8_t>(slot);
    Resolve(packet, *card);
    state.packets.push_back(packet);
    state.readyMask = 0;
    Commit(state);
    if (packetId) *packetId = packet.id;
    return true;
}

bool FusionSeedBank::Unchoose(uint32_t epoch, int slot, uint16_t packetId)
{
    if (!CanChoose(epoch, slot) || (mState.mysteryMask & (1U << slot))) return false;
    FusionBankState state = mState;
    auto packet = std::find_if(state.packets.begin(), state.packets.end(), [=](const FusionBankPacket& card) { return card.id == packetId && card.owner == slot; });
    if (packet == state.packets.end()) return false;
    state.packets.erase(packet);
    state.readyMask = 0;
    Commit(state);
    return true;
}

bool FusionSeedBank::ToggleMystery(uint32_t epoch, int slot, bool enabled)
{
    if (!CanChoose(epoch, slot) || mState.quotas[slot] == 0 || ((mState.mysteryMask & (1U << slot)) != 0) == enabled) return false;
    if (enabled && mState.nextPacketId + mState.quotas[slot] > static_cast<uint32_t>((std::numeric_limits<uint16_t>::max)()) + 1) return false;
    FusionBankState state = mState;
    state.packets.erase(std::remove_if(state.packets.begin(), state.packets.end(), [=](const FusionBankPacket& card) { return card.owner == slot; }), state.packets.end());
    if (enabled)
    {
        state.mysteryMask |= static_cast<uint8_t>(1U << slot);
        for (int i = 0; i < state.quotas[slot]; ++i)
        {
            FusionBankPacket packet;
            packet.id = static_cast<uint16_t>(state.nextPacketId++);
            packet.owner = static_cast<uint8_t>(slot);
            packet.randomOrigin = state.difficulty;
            packet.mysteryPending = true;
            state.packets.push_back(packet);
        }
    }
    else state.mysteryMask &= static_cast<uint8_t>(~(1U << slot));
    state.readyMask = 0;
    Commit(state);
    return true;
}

bool FusionSeedBank::SetReady(uint32_t epoch, int slot, bool ready)
{
    if (!CanChoose(epoch, slot) || (ready && Count(mState, slot) != mState.quotas[slot])) return false;
    if (((mState.readyMask & (1U << slot)) != 0) == ready) return true;
    FusionBankState state = mState;
    if (ready) state.readyMask |= static_cast<uint8_t>(1U << slot);
    else state.readyMask &= static_cast<uint8_t>(~(1U << slot));
    Commit(state);
    return true;
}

bool FusionSeedBank::CommitIntro(uint32_t epoch)
{
    if (!HasContext(epoch, FusionBankPhase::Choosing) || mState.readyMask != mState.activeMask || mState.packets.size() != mState.targetCount) return false;
    FusionBankState state = mState;
    state.phase = FusionBankPhase::Intro;
    Commit(state);
    return true;
}

bool FusionSeedBank::BeginPlaying(uint32_t epoch)
{
    if (!HasContext(epoch, FusionBankPhase::Intro)) return false;
    FusionBankState state = mState;
    state.phase = FusionBankPhase::Playing;
    Commit(state);
    return true;
}

bool FusionSeedBank::Reveal(uint32_t epoch, const RandomIndex& randomIndex)
{
    if (mPolicy != FusionBankPolicy::Selected || !HasContext(epoch, FusionBankPhase::Playing)) return false;
    bool pending = false;
    for (const auto& packet : mState.packets) pending |= packet.mysteryPending;
    if (!pending) return true;
    if (!randomIndex) return false;
    FusionBankState state = mState;
    try
    {
        for (size_t slot = 0; slot < kFusionBankPlayers; ++slot)
        {
            std::vector<size_t> pool(mEligible.size());
            for (size_t i = 0; i < pool.size(); ++i) pool[i] = i;
            for (auto& packet : state.packets)
            {
                if (packet.owner != slot || !packet.mysteryPending) continue;
                size_t index = 0;
                if (pool.empty() || !randomIndex(pool.size(), index) || index >= pool.size()) return false;
                Resolve(packet, mEligible[pool[index]]);
                pool.erase(pool.begin() + index);
            }
        }
    }
    catch (...) { return false; }
    Commit(state);
    return true;
}

const FusionBankPacket* FusionSeedBank::PeekReadyPacket(uint32_t epoch, int slot, uint16_t packetId) const
{
    if (!HasContext(epoch, FusionBankPhase::Playing) || !Active(mState, slot)) return nullptr;
    for (const auto& packet : mState.packets) if (packet.mysteryPending) return nullptr;
    for (const auto& packet : mState.packets)
        if (packet.id == packetId && (packet.owner == slot ||
            (mPolicy == FusionBankPolicy::SourceConveyor && packet.owner == 0xff)) &&
            !packet.mysteryPending && packet.remainingRechargeSeconds == 0.0f) return &packet;
    return nullptr;
}

bool FusionSeedBank::CommitPacketUse(uint32_t epoch, int slot, uint16_t packetId)
{
    if (mPolicy == FusionBankPolicy::SourceConveyor || !PeekReadyPacket(epoch, slot, packetId)) return false;
    FusionBankState state = mState;
    for (auto& packet : state.packets) if (packet.id == packetId) packet.remainingRechargeSeconds = packet.rechargeSeconds;
    Commit(state);
    return true;
}

bool FusionSeedBank::AdvanceRecharge(uint32_t epoch, float deltaSeconds)
{
    if (!HasContext(epoch, FusionBankPhase::Playing) || !std::isfinite(deltaSeconds) || deltaSeconds < 0.0f) return false;
    FusionBankState state = mState;
    bool changed = false;
    for (auto& packet : state.packets)
    {
        const float remaining = (std::max)(0.0f, packet.remainingRechargeSeconds - deltaSeconds);
        changed |= remaining != packet.remainingRechargeSeconds;
        packet.remainingRechargeSeconds = remaining;
    }
    if (changed) Commit(state);
    return true;
}

bool FusionSeedBank::ReassignOwners(uint32_t epoch, uint8_t activeMask)
{
    if (mPolicy == FusionBankPolicy::SourceConveyor) return ReconcilePlayers(epoch,activeMask);
    if (!HasContext(epoch, FusionBankPhase::Playing)) return false;
    FusionBankState state = mState;
    if (!Quotas(state.targetCount, activeMask, state.quotas)) return false;
    state.activeMask = activeMask;
    state.readyMask = 0;
    state.mysteryMask &= activeMask;
    std::array<uint8_t, kFusionBankPlayers> remaining = state.quotas;
    std::vector<size_t> reassign;
    for (size_t i = 0; i < state.packets.size(); ++i)
    {
        const int owner = state.packets[i].owner;
        if (Active(state, owner) && remaining[owner]) --remaining[owner];
        else reassign.push_back(i);
    }
    for (size_t index : reassign)
    {
        size_t owner = 0;
        for (size_t i = 1; i < remaining.size(); ++i) if (remaining[i] > remaining[owner]) owner = i;
        if (!remaining[owner]) return false;
        state.packets[index].owner = static_cast<uint8_t>(owner);
        --remaining[owner];
    }
    for (size_t i = 0; i < kFusionBankPlayers; ++i) if (!state.quotas[i]) state.mysteryMask &= static_cast<uint8_t>(~(1U << i));
    Commit(state);
    return true;
}

bool FusionSeedBank::ReconcilePlayers(uint32_t epoch, uint8_t activeMask)
{
    if (mPolicy == FusionBankPolicy::SourceConveyor)
    {
        if ((!HasContext(epoch,FusionBankPhase::Intro) && !HasContext(epoch,FusionBankPhase::Playing)) ||
            !activeMask || (activeMask & ~mState.activeMask)) return false;
        if (activeMask == mState.activeMask) return true;
        FusionBankState state = mState;
        state.activeMask = activeMask;
        Commit(state);
        return true;
    }
    if ((!HasContext(epoch, FusionBankPhase::Choosing) && !HasContext(epoch, FusionBankPhase::Playing)) ||
        !activeMask || (activeMask & ~mState.activeMask) != 0) return false;
    if (activeMask == mState.activeMask) return true;
    if (mState.phase == FusionBankPhase::Playing)
    {
        FusionSeedBank candidate = *this;
        if (!candidate.ReassignOwners(epoch, activeMask) ||
            !ValidateSnapshot(candidate.mState, mEligible, mCapacity,mPolicy)) return false;
        std::swap(mState, candidate.mState);
        return true;
    }

    FusionBankState state = mState;
    if (!Quotas(state.targetCount, activeMask, state.quotas)) return false;
    state.activeMask = activeMask;
    state.readyMask = 0;
    state.mysteryMask &= activeMask;
    state.packets.erase(std::remove_if(state.packets.begin(), state.packets.end(),
        [&](const FusionBankPacket& packet) { return !Active(state, packet.owner); }), state.packets.end());

    uint32_t missing = 0;
    for (size_t slot = 0; slot < kFusionBankPlayers; ++slot)
    {
        const size_t count = Count(state, static_cast<int>(slot));
        if (count > state.quotas[slot]) return false;
        if (state.mysteryMask & (1U << slot)) missing += static_cast<uint32_t>(state.quotas[slot] - count);
    }
    if (state.nextPacketId + missing > static_cast<uint32_t>((std::numeric_limits<uint16_t>::max)()) + 1) return false;
    for (size_t slot = 0; slot < kFusionBankPlayers; ++slot)
    {
        if (!(state.mysteryMask & (1U << slot))) continue;
        for (size_t count = Count(state, static_cast<int>(slot)); count < state.quotas[slot]; ++count)
        {
            FusionBankPacket packet;
            packet.id = static_cast<uint16_t>(state.nextPacketId++);
            packet.owner = static_cast<uint8_t>(slot);
            packet.randomOrigin = state.difficulty;
            packet.mysteryPending = true;
            state.packets.push_back(packet);
        }
    }
    if (!ValidateSnapshot(state, mEligible, mCapacity,mPolicy)) return false;
    Commit(state);
    return true;
}

bool FusionSeedBank::ValidateSnapshot(const FusionBankState& state, const std::vector<FusionBankEligibleCard>& eligible, size_t capacity, FusionBankPolicy policy)
{
    if (policy == FusionBankPolicy::SourceConveyor) return ConveyorSnapshotValid(state,eligible,capacity);
    const bool hammer=policy==FusionBankPolicy::SourceHammer19;
    if (policy != FusionBankPolicy::Selected&&!hammer) return false;
    if(hammer&&(eligible.size()!=4||state.targetCount!=5||state.packets.size()!=5||state.mysteryMask||state.nextPacketId!=6||state.phase==FusionBankPhase::Choosing))return false;
    if (!capacity || capacity > kFusionBankCapacity || !EligibleValid(eligible) || !state.epoch || !state.revision || state.difficulty < 1 || state.difficulty > 10 ||
        state.phase < FusionBankPhase::Choosing || state.phase > FusionBankPhase::Playing ||
        state.targetCount != (hammer?size_t(5):(std::min)(capacity, eligible.size())) || state.packets.size() > state.targetCount ||
        (state.readyMask & ~state.activeMask) != 0 || (state.mysteryMask & ~state.activeMask) != 0 ||
        state.nextPacketId < 1 || state.nextPacketId > static_cast<uint32_t>((std::numeric_limits<uint16_t>::max)()) + 1) return false;
    std::array<uint8_t, kFusionBankPlayers> quotas{};
    if (!Quotas(state.targetCount, state.activeMask, quotas) || quotas != state.quotas) return false;
    if (state.phase != FusionBankPhase::Choosing && state.packets.size() != state.targetCount) return false;
    if (state.phase == FusionBankPhase::Intro && state.readyMask != state.activeMask) return false;
    for (size_t slot = 0; slot < kFusionBankPlayers; ++slot)
    {
        const size_t count = Count(state, static_cast<int>(slot));
        if (count > quotas[slot] || (state.phase != FusionBankPhase::Choosing && count != quotas[slot]) ||
            ((state.readyMask & (1U << slot)) && count != quotas[slot]) ||
            ((state.mysteryMask & (1U << slot)) && (!quotas[slot] || (state.phase != FusionBankPhase::Playing && count != quotas[slot])))) return false;
    }
    bool pendingMystery = false, revealedMystery = false;
    for (size_t i = 0; i < state.packets.size(); ++i)
    {
        const auto& packet = state.packets[i];
        if(hammer&&(packet.id!=i+1||packet.kind!=sourceHammer19Cards41[i]||packet.isExtra||packet.randomOrigin||packet.mysteryPending))return false;
        if (packet.conveyorUses || !packet.id || packet.id >= state.nextPacketId || !Active(state, packet.owner) ||
            (packet.randomOrigin != 0 && packet.randomOrigin != state.difficulty) ||
            !std::isfinite(packet.rechargeSeconds) || !std::isfinite(packet.remainingRechargeSeconds) ||
            packet.remainingRechargeSeconds < 0.0f || packet.remainingRechargeSeconds > packet.rechargeSeconds) return false;
        for (size_t j = 0; j < i; ++j)
        {
            const auto& previous = state.packets[j];
            if (packet.id == previous.id || (!hammer&&!packet.randomOrigin && !previous.randomOrigin && Identity(packet, previous))) return false;
        }
        const bool mystery = (state.mysteryMask & (1U << packet.owner)) != 0;
        if (state.phase != FusionBankPhase::Playing && (packet.mysteryPending != mystery || (packet.randomOrigin != 0) != mystery || packet.remainingRechargeSeconds != 0.0f)) return false;
        if (packet.mysteryPending)
        {
            pendingMystery = true;
            if (!packet.randomOrigin || packet.kind != kFusionNoPlant || packet.isExtra || packet.price != 0 ||
                packet.rechargeSeconds != 0.0f || packet.remainingRechargeSeconds != 0.0f) return false;
        }
        else
        {
            revealedMystery |= packet.randomOrigin != 0;
            const auto* card = Find(eligible, packet.kind, packet.isExtra);
            if (!card || packet.price != FusionBankPacketCost(card->baseCost, packet.randomOrigin) || packet.rechargeSeconds != card->rechargeSeconds) return false;
        }
    }
    return !pendingMystery || !revealedMystery;
}

bool FusionSeedBank::ApplySnapshot(const FusionBankState& state)
{
    if (state.epoch != mState.epoch || state.revision < mState.revision || state.phase < mState.phase ||
        state.difficulty != mState.difficulty || state.nextPacketId < mState.nextPacketId || !ValidateSnapshot(state, mEligible, mCapacity, mPolicy) ||
        (state.revision == mState.revision && !Same(state, mState))) return false;
    if (mPolicy == FusionBankPolicy::SourceConveyor)
    {
        if (state.activeMask & ~mState.activeMask) return false;
        for (const auto& packet : state.packets)
        {
            const auto old = std::find_if(mState.packets.begin(),mState.packets.end(),
                [&](const auto& value) { return value.id == packet.id; });
            if (old == mState.packets.end())
            { if (packet.id < mState.nextPacketId) return false; }
            else if (!Identity(packet,*old) || packet.conveyorUses < old->conveyorUses) return false;
        }
    }
    else if (mState.phase >= FusionBankPhase::Intro)
    {
        if (mState.packets.size() != state.packets.size()) return false;
        for (const auto& old : mState.packets)
        {
            const auto found = std::find_if(state.packets.begin(), state.packets.end(), [&](const FusionBankPacket& packet) { return packet.id == old.id; });
            if (found == state.packets.end() || found->randomOrigin != old.randomOrigin ||
                (!old.mysteryPending && (found->mysteryPending || !Identity(*found, old)))) return false;
        }
        if (state.phase == FusionBankPhase::Intro && state.activeMask != mState.activeMask) return false;
    }
    mState = state;
    return true;
}
}
