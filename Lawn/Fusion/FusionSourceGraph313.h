#pragma once
#include <cstdint>
#include <cstddef>
namespace LawnFusion
{
// Bounded source phase tables, not a Unity object/controller interpreter.
// Indices are local to the genuine source kind; no source paths on the wire.
enum class FusionSourceGraph313Param:uint8_t {Speed,Attacking,JumpSpeed,Shooting,Wait,Die,Throw,Fall,Landing,Crash,Walk2,Shake,Walk,Ladder,LoseLadder,LadderOver,Back,Jump,JumpOver,Steal,IdleToWalk,LosePaper,Shoot,Shoot2,Stop,Rise,Surprise,Pop,Fly,BossSpawn1,BossSpawn2,BossSpawn3,BossSpawn4,BossSpawn5,BossStomp1,BossStomp2,BossStomp3,BossStomp4,BossAttack1,BossAttack2,BossAttack3,BossAttack4,BossAttack5,BossHeadEnter,BossHeadLeave,BossRv,BossBungi,BossDrive,BossDriverDie,QuickMove,JacksonPoint363,Rebound,LoseShield,Moving41,GargSkill41,PlantAttack41,PlantGrow41,FakeDie41,HorseRun41,HorseFlag41,HorseSummon41,HorseCharge41,HorseFlag3_41,HorseBigSummon41,SnowShoot3_41,SwordSkill41,SwordTo2_41,SwordTo3_41,SwordDragon41,PlantSuper41,PlantKnockback41,PlantBackToIdle41,ChomperBite13541,PlantGather41,PlantJump41,PlantUnderAttack41,PlantNotUnderAttack41,RandomInWater41,PlantRise41,PlantDown41,PlantBite41,PlantChompBack41,PlantSwallow41,PlantThreeShooting41,PlantIdle1_41,PlantIdle2_41,PlantIdle3_41,PlantShoot3_41,StormIdle33941,StormWait33941,StormThrow33941,StormSummon33941,StormDashReady33941,StormDash33941,StormPickup33941,StormDashBack33941,StormRaise33941,StormChannel33941,StormRush33941,StormRecover33941,StormDead33941,PlantBlock41,PlantMashed41,PlantBust41,PlantStage24341,PlantCactusRise41,PlantNearZombie1500_41,PlantChargeReady1500_41,PlantChargedShoot1500_41,PlantRound41,PlantThrowHead41,PlantSummon41,PlantCannonCharge41,PlantEat41,PlantCannonSub41,SquashLookLeft41,SquashLookRight41,SquashAppear41,PlantSupply41,PlantSpringCharge41,PlantUmbrellaExhausted1495_41,PlantSmallSquash1498_41,PlantKelpGrab41,PlantExplode41,PlantBlow41,PlantHolySkill311_41,PlantFlash41,PlantGet22041,PlantMagnetOrbit94441,PlantBlink210_41,PlantConnected93741,LostSnowGreen96_41,LostSnowBlue96_41,Count};
enum class FusionSourceGraph313Event:uint8_t {Throw,Crash,DieSound,FallSound,Destroy,Bite,StartLand,Land,FallComplete,Particle,Bomb,ReplaceBomb,Shoot,JumpFail,LandSound,SetLadder,BigJump,Catch,Angry,AngrySound,Shoot2,Status6,ChangeStatus=FallComplete,Pop=22,FootballThrowExit=23,SpiderRaised=24,BossSpawn=25,BossBungi,BossCrash,BossRv,BossPutBall,BossFootSound,BossDriverDie,BossDieOver,BossDieExplode,BossRemoveDebuff,BossMachineSound2,BossIdleEnter,BossHeadEnterExit,BossHeadAttackExit,BossHeadLeaveEnter,BossHeadLeaveExit,BossRvEnter,BossRvExit,StartQuickMove,QuickMoveOver,JacksonTurn363,JacksonSummon363,AnimRebound,EternalEnterMoving41,HorseFlagUp41,HorseMountGone41,HorseRevive41,GargCrash2_41,GargInWater41,GargRise41,GargStartBigger41,GargEndBigger41,BoatPopOver41,PlantAnimShoot41,PlantAnimShoot2_41,PlantShoot2_41,PlantStartShooting41,PlantEndShooting41,
    PlantEnableParticle41,PlantAttackZombie41,PlantAttack2_41,PlantAttack3_41,PlantDisableParticle41,DolphinLanding24941,PlantAnimAttack41,LegionExplode41,LegionDefaultExit41,HorseDefault41,HorseBigSummon41,HorseCharge1_41,HorseCharge2_41,HorseChargeSound41,HorseFlag3_41,HorseJumpStart41,HorseJumpEnd41,SnowGetSword22841,SnowShoot1_22841,SnowShoot2_22841,SnowShoot3_22841,SwordHammer24441,HorseEndAction41,SwordDefault24441,PlantShoot1_41,PlantAnimSuperShoot41,PlantAnimKnockBack41,PlantDefaultStatus41,ChomperBite13541,FootballCloud26041,FootballFlag26041,FootballJump26041,RemainingDefault6_41,PlantStartJump41,PlantAnimCrash41,PlantStartRise41,PlantRiseOver41,PlantChompBite41,PlantToChew41,PlantPotatoRaised41,PlantPotatoRising41,PlantRestShoots946_41,PlantFadeLine946_41,PlantAnimShoot2Start946_41,PlantAnimShoot2ing946_41,PlantAnimGrab41,PlantAnimShield41,StormThrow33941,StormFinishThrow33941,StormSummon33941,StormFinishSummon33941,StormPickup33941,StormFinishPickup33941,StormCallLightning33941,StormFinishRecover33941,PlantBlockStart41,PlantBlockOver41,PlantAllBlockOver41,PlantSmallAnimBlock41,PlantAnimMeshed41,PlantAnimStartBlow41,PlantAnimEndBlow41,PlantAnimBustUp41,PlantAnimShoot3_41,PlantAnimShoot4_41,PlantPresentZombie250_41,PlantCoffee211Die41,PlantAnimReleaseCharge41,PlantAnimFirePea41,PlantAnimBounceOver41,PlantAnimThrowHead41,LittleSquashAnimJump41,LittleSquashAnimCrash41,PlantAnimSummon41,PlantCannonShoop41,PlantCannonShootSound41,PlantCannonAnimSubShoot41,PlantPuffJumpStart1459_41,PlantPuffJumpEnd1459_41,PlantSquashAnimMove41,PlantSquashDie41,PlantSquashFinishSuper41,PlantSquashShadowReady41,PlantAnimSupply41,PlantAnimShootByMouse41,MagnetNutJumpPeak5008_41,MagnetNutJumpFall5008_41,UmbrellaSquashBlockImpact1495_41,UmbrellaSquashFinishBlock1495_41,FumeSquashJumpStart1498_41,FumeSquashJumpEnd1498_41,FumeSquashFallStart1498_41,FumeSquashFallEnd1498_41,PlantSolarSuperStart41,PlantSolarSuperEnd41,PlantKelpGrab41,PlantKelpAnimSquash41,PlantGiftOpen41,PlantImitaterExplode41,PlantAnimBlow41,PlantChomperSwallow951_41,PlantHolyExplode311_41,PlantAnimGive41,PlantLaserUp958_41,PlantLaserOver958_41,PlantGatlingRaised927_41,PlantGatlingStart927_41,PlantGatlingBlast927_41,PlantGatlingEnd927_41,PlantGatlingInterval927_41,PlantAnimBite956_41,PlantAbyssSetStatus300_41,PlantAbyssSetSwords300_41};
struct FusionSourceGraph313Condition {FusionSourceGraph313Param parameter;uint8_t mode;float threshold;};
struct FusionSourceGraph313Edge
{
    uint8_t target;float duration,offset,exitTime;bool hasExitTime,fixedDuration,self;
    const FusionSourceGraph313Condition* conditions;uint8_t conditionCount;
};
struct FusionSourceGraph313Marker {float seconds;FusionSourceGraph313Event event;int32_t sourceInt;};
struct FusionSourceGraph313State
{
    const char* name;const char* nativeTrack;float duration,speed;
    bool loop;uint8_t speedParameter;bool nullMotion; //0 none,1 Speed,2 jumpSpeed,3 attackSpeed.
    const FusionSourceGraph313Edge* edges;uint8_t edgeCount;
    const FusionSourceGraph313Marker* markers;uint8_t markerCount;
    int16_t exitEvent; // -1 none; source-proven OnStateExit at outgoing fade completion.
    int16_t entryEvent=-1; // Tail default preserves every existing aggregate/table.
    bool signedLoop41=false; // Exact markerless/edgeless source loop; default false.
};
struct FusionSourceGraph313Layer {uint8_t defaultState;const uint8_t* states;uint8_t stateCount;const FusionSourceGraph313Edge* any;uint8_t anyCount;bool additive;};
struct FusionSourceGraph313
{
    uint16_t kind;const FusionSourceGraph313State* states;uint8_t stateCount;
    const FusionSourceGraph313Layer* layers;uint8_t layerCount;
    bool signedPlayback41=false; // Source53-only immutable graph capability.
};
const FusionSourceGraph313* FindFusionSourceGraph313(uint16_t kind);
bool FusionSourceGraph313OwnsState(const FusionSourceGraph313&,uint8_t layer,uint8_t state);
// HOST ONLY trigger set. Source parameter IDs are append-only and span more
// than64 bits; no shift ever uses64 or a larger count. These parameters are
// never encoded in FNS (source graph views carry clocks/poses instead).
struct FusionSourceGraph313TriggerMask
{
    uint64_t low=0,high=0;
    constexpr FusionSourceGraph313TriggerMask()=default;
    constexpr FusionSourceGraph313TriggerMask(uint64_t value):low(value){}
    constexpr FusionSourceGraph313TriggerMask(uint64_t lo,uint64_t hi):low(lo),high(hi){}
    explicit constexpr operator bool()const{return low||high;}
    friend constexpr bool operator==(const FusionSourceGraph313TriggerMask&a,const FusionSourceGraph313TriggerMask&b){return a.low==b.low&&a.high==b.high;}
    friend constexpr FusionSourceGraph313TriggerMask operator|(FusionSourceGraph313TriggerMask a,FusionSourceGraph313TriggerMask b){return {a.low|b.low,a.high|b.high};}
    friend constexpr FusionSourceGraph313TriggerMask operator&(FusionSourceGraph313TriggerMask a,FusionSourceGraph313TriggerMask b){return {a.low&b.low,a.high&b.high};}
    friend constexpr FusionSourceGraph313TriggerMask operator~(FusionSourceGraph313TriggerMask a){return {~a.low,~a.high};}
    constexpr FusionSourceGraph313TriggerMask&operator|=(FusionSourceGraph313TriggerMask b){low|=b.low;high|=b.high;return *this;}
    constexpr FusionSourceGraph313TriggerMask&operator&=(FusionSourceGraph313TriggerMask b){low&=b.low;high&=b.high;return *this;}
};
constexpr FusionSourceGraph313TriggerMask FusionSourceGraph313TriggerPrefix(unsigned n)
{return {n>=64?~uint64_t(0):n?(uint64_t(1)<<n)-1:0,n<=64?0:n>=128?~uint64_t(0):(uint64_t(1)<<(n-64))-1};}
struct FusionSourceGraph313Parameters {float speed=1,jumpSpeed=1;bool attacking=false,shooting=false,wait=false,moving=false,plantGather41=false;FusionSourceGraph313TriggerMask triggers=0;float attackSpeed=1,rollSpeed=1;bool randomInWater41=false,stormDead33941=false;int32_t plantStage24341=0;bool plantCactusRise41=false,plantNearZombie1500_41=false,plantChargeReady1500_41=false;float plantShootSpeed41=1;bool plantMagnetOrbit94441=false;bool plantConnected93741=false;};
constexpr FusionSourceGraph313TriggerMask FusionSourceGraph313Trigger(FusionSourceGraph313Param p)
{
    constexpr unsigned count=uint8_t(FusionSourceGraph313Param::Count)-uint8_t(FusionSourceGraph313Param::Die);static_assert(count<=128);
    if(p==FusionSourceGraph313Param::PlantConnected93741||p==FusionSourceGraph313Param::PlantNearZombie1500_41||p==FusionSourceGraph313Param::PlantChargeReady1500_41||p==FusionSourceGraph313Param::PlantCactusRise41||p==FusionSourceGraph313Param::PlantStage24341||p==FusionSourceGraph313Param::StormDead33941||p==FusionSourceGraph313Param::RandomInWater41||p==FusionSourceGraph313Param::Moving41||p==FusionSourceGraph313Param::PlantGather41||p<FusionSourceGraph313Param::Die||p>=FusionSourceGraph313Param::Count)return {};
    const unsigned bit=uint8_t(p)-uint8_t(FusionSourceGraph313Param::Die);
    return bit<64?FusionSourceGraph313TriggerMask{uint64_t(1)<<bit,0}:FusionSourceGraph313TriggerMask{0,uint64_t(1)<<(bit-64)};
}
// Native body/aux Reanimation owns incoming time. Only outgoing/fade are
// canonical presentation values; cursors/parameter triggers stay HOST ONLY.
struct FusionSourceGraph313View
{
    uint8_t state=0,outgoing=0;
    float outgoingSeconds=0,fadeElapsed=0,fadeDuration=0;
    bool fadeNormalized=false; // Normalized: elapsed/duration are outgoing clip seconds.
};
bool FusionSourceGraph313ViewValid(const FusionSourceGraph313&,uint8_t layer,const FusionSourceGraph313View&);
struct FusionSourceGraph313Cursor {int64_t loop=0;float seconds=0;}; // HOST actual signed native loop, not wire.
bool FusionSourceGraph313CursorValid(const FusionSourceGraph313State&,FusionSourceGraph313Cursor);
bool AdvanceFusionSourceGraph313(const FusionSourceGraph313State&,FusionSourceGraph313Cursor,float speedParameter,float dt,FusionSourceGraph313Cursor&);
// Selection preserves ordered AnyState then ordered outgoing state edges.
// active fade is uninterruptible (all genuine source InterruptionSource=0).
// Explicit approved native death policy may replace A->B by B->Death.
// nullExitReady is supplied ONLY by a source-proven typed null-motion policy;
// false refuses its timed edge. It never invents a default null clip duration.
bool SelectFusionSourceGraph313Edge(const FusionSourceGraph313&,uint8_t layer,const FusionSourceGraph313View&,
    FusionSourceGraph313Cursor previous,FusionSourceGraph313Cursor current,const FusionSourceGraph313Parameters&,
    bool nativeDeathOverride,bool nullExitReady,const FusionSourceGraph313Edge*&,FusionSourceGraph313TriggerMask& consumedTriggers);
// Legacy callers are accepted only when the consumed mask fits losslessly.
bool SelectFusionSourceGraph313Edge(const FusionSourceGraph313&,uint8_t,const FusionSourceGraph313View&,
    FusionSourceGraph313Cursor,FusionSourceGraph313Cursor,const FusionSourceGraph313Parameters&,
    bool,bool,const FusionSourceGraph313Edge*&,uint64_t& consumedTriggers);
// Compatibility for existing cohorts whose trigger IDs fit the original U32.
bool SelectFusionSourceGraph313Edge(const FusionSourceGraph313&,uint8_t,const FusionSourceGraph313View&,
    FusionSourceGraph313Cursor,FusionSourceGraph313Cursor,const FusionSourceGraph313Parameters&,
    bool,bool,const FusionSourceGraph313Edge*&,uint32_t& consumedTriggers);
// Earliest *future* source marker or eligible exit boundary, in real seconds.
// Caller segments actual native clocks, consumes events before gameplay, then
// re-resolves full UID and source parameters after every synchronous callback.
bool NextFusionSourceGraph313Boundary(const FusionSourceGraph313&,uint8_t layer,const FusionSourceGraph313View&,
    FusionSourceGraph313Cursor,const FusionSourceGraph313Parameters&,float& realSeconds);
bool NextFusionSourceGraph313Marker(const FusionSourceGraph313State&,FusionSourceGraph313Cursor,
    FusionSourceGraph313Cursor&,FusionSourceGraph313Event&);
bool NextFusionSourceGraph313Exit(const FusionSourceGraph313&,uint8_t layer,const FusionSourceGraph313View&,
    FusionSourceGraph313Cursor,const FusionSourceGraph313Parameters&,FusionSourceGraph313Cursor&);
float FusionSourceGraph313Rate(const FusionSourceGraph313State&,float speedParameter);
float FusionSourceGraph313Multiplier(const FusionSourceGraph313State&,const FusionSourceGraph313Parameters&);
bool AdvanceFusionSourceGraph313Fade(const FusionSourceGraph313&,const FusionSourceGraph313View&,
    FusionSourceGraph313Cursor outgoingBefore,FusionSourceGraph313Cursor outgoingAfter,float dt,FusionSourceGraph313View&);
}
