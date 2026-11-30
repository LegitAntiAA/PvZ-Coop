#include "FusionDayZombie273Rules.h"
#include "FusionCatalog.h"
#include "FusionNextZombie343Rules.h"
#include <cstring>
#include "FusionZombieMotion.h"
#include <cmath>
#include <limits>

namespace LawnFusion
{
namespace
{
constexpr FusionZombieProfile profiles[]={
    {126,270,2200,0,100,false},{127,1500,4500,0,200,false},{128,270,1100,0,50,false},{129,270,1100,0,50,false},
    {78,270,1400,0,50,false},{66,720,1400,0,50,false},{256,3000,6000,0,100,false},{257,3000,12000,0,200,false},{125,9527,0,0,50,false},{225,3000,3000,0,100,false},{306,24000,24000,0,200,false},{131,500,0,0,50,false},{130,500,0,0,50,false},{80,720,1100,0,50,false},{77,1350,0,0,50,false},{91,720,1400,0,50,false},{3,720,0,0,50,false},{6,720,0,0,50,false},{7,270,0,0,50,false},{21,2000,4400,0,50,false},
    {22,2000,2200,0,50,false},{23,2000,1100,0,50,false},
    {100,270,0,0,50,false},{101,500,0,0,50,false},{102,500,0,0,50,false},
    {103,270,1100,0,50,false},{106,270,2200,0,50,false},
    {107,270,1100,0,50,false},{108,1350,0,0,50,false}};
constexpr uint16_t whiteDeps78[]={9,79,303};
constexpr uint16_t coachDeps[]={3};
constexpr uint16_t danceDeps[]={7},jacksonDeps[]={6,7};
constexpr uint16_t diamondDeps[]={22,23,2},goldDeps[]={23,2},silverDeps[]={2};
struct RootKey {float time,value,inSlope,outSlope;};
// Actual Pole controller10f6cfec... clips. Values and Hermite slopes are from
// source-clips.json, NOT the similarly named unused/dance animation clips.
constexpr RootKey run[]={ {0,1.9616f,0,0},{3,1.5680001f,-1.1175871e-8f,0} };
constexpr RootKey jump[]={ {0,4.1048f,0,0},{3.5f,2.2784f,2.6077032e-7f,0} };
constexpr RootKey walk[]={
    {0,5.131f,0,0},{.35f,5.0848f,-.23107746f,-.23107749f},
    {.65f,4.9807997f,-.3419996f,-.34199956f},{1.0166667f,4.8568f,3.7498587e-8f,0},
    {1.3f,4.9272f,-1.02942316e-7f,0},{1.6833333f,4.8287997f,-.2923634f,-.29236338f},
    {2.0333333f,4.7128f,-.33726257f,-.33726266f},{2.3166666f,4.6152f,-.28676912f,-.2867691f},
    {2.6833334f,4.5264f,4.0772832e-8f,0},{2.8333333f,4.5344f,.10666531f,.106665306f},
    {2.9833333f,4.5592f,.0064011076f,.0064010634f},{3.3333333f,4.56f,4.191303e-10f,0}};

// Actual DancePole6 walk uses its own source root curve; kind7 shares Pole3.
constexpr RootKey danceWalk[]={
    {0,5.131f,0,0},
    {0.35f,5.0512f,-0.26923028f,-0.26923034f},
    {0.65f,4.9560003f,-0.3155994f,-0.31559947f},
    {1.0166667f,4.8408003f,4.5058783e-08f,0},
    {1.3f,4.8888f,2.6227122e-08f,0},
    {1.6833333f,4.7784f,-0.303273f,-0.303273f},
    {2.0333333f,4.6664f,-0.35494748f,-0.35494754f},
    {2.3166666f,4.5536f,-0.36685672f,-0.3668567f},
    {2.5f,4.4952f,-0.24436378f,-0.24436378f},
    {2.6833334f,4.4639997f,-5.983824e-10f,0},
    {2.9833333f,4.4751997f,0.046769667f,0.046769667f},
    {3.3333333f,4.4944f,-1.0605386e-08f,0}};
constexpr RootKey footballPolewalk[]={{0.f,6.73f,0.f,-0.24000025f},{2.f,6.2499995f,-0.24000025f,0.f}};
constexpr RootKey footballPolejump[]={{0.f,5.608333f,0.f,0.f},{0.75f,5.6016665f,-0.030188657f,-0.030188652f},{0.8833333f,5.5341663f,-0.4599993f,-0.45999908f},{1.f,5.4866667f,-0.101784915f,-0.10178498f},{2.75f,4.1024995f,-0.868799f,-0.86879915f},{3.0833333f,3.6499999f,4.393099e-07f,0.f}};
constexpr RootKey footballPolewalk2[]={{0.f,6.73f,0.f,-0.24000025f},{2.f,6.2499995f,-0.24000025f,0.f}};
constexpr RootKey superPoleJump[]={{0.f,4.1048f,0.f,0.f},{1.f,3.536f,-0.5765333f,-0.5765333f},{1.5f,3.2400002f,-0.59199953f,-0.59199953f},{3.f,-0.12159979f,4.7683716e-07f,-(std::numeric_limits<float>::infinity)()},{3.5f,-0.121599995f,0.f,0.f}};
constexpr RootKey flagRoll41[]={{0.f,5.60928f,0.f,-(std::numeric_limits<float>::infinity)()},{0.16666667f,5.60928f,0.f,0.f},{0.33333334f,5.4224997f,-0.8150421f,-0.8150419f},{1.0833334f,2.3866665f,2.569222e-06f,0.f}};
bool SpanValid(FusionZombieClipPosition a,FusionZombieClipPosition b,float duration,bool loop=true)
{
    return std::isfinite(a.seconds)&&std::isfinite(b.seconds)&&a.seconds>=0&&b.seconds>=0&&
        a.seconds<=duration&&b.seconds<=duration&&b.loop>=a.loop&&
        (b.loop!=a.loop||b.seconds>=a.seconds)&&(loop||(!a.loop&&!b.loop));
}
float Sample(std::span<const RootKey> keys,float seconds)
{
    if(seconds<=keys.front().time)return keys.front().value;
    if(seconds>=keys.back().time)return keys.back().value;
    size_t i=1;while(keys[i].time<=seconds)++i;
    const auto& a=keys[i-1];const auto& b=keys[i];
    if(!std::isfinite(a.outSlope)||!std::isfinite(b.inSlope))return a.value;
    const float d=b.time-a.time,t=(seconds-a.time)/d,t2=t*t,t3=t2*t;
    return (2*t3-3*t2+1)*a.value+(t3-2*t2+t)*d*a.outSlope+
        (-2*t3+3*t2)*b.value+(t3-t2)*d*b.inSlope;
}
bool Count(FusionZombieClipPosition a,FusionZombieClipPosition b,float duration,std::span<const float> events,uint32_t& out)
{
    if(!SpanValid(a,b,duration))return false;
    uint64_t count=uint64_t(b.loop-a.loop)*events.size();
    for(float e:events){if(a.seconds>=e)--count;if(b.seconds>=e)++count;}
    if(count>(std::numeric_limits<uint32_t>::max)())return false;
    out=uint32_t(count);return true;
}
int WrappedTwoThirds(int maximum)
{
    const uint32_t twice=uint32_t(maximum)*2U;
    const int64_t signedTwice=twice&0x80000000U?int64_t(twice)-0x100000000LL:twice;
    return int(signedTwice/3);
}
}
const FusionZombieProfile* FindFusionDayZombie273Profile(uint16_t kind)
{if(kind==217)return FindFusionNextZombie343Profile(kind);for(const auto& p:profiles)if(p.kind==kind)return &p;return nullptr;}
bool FusionDayZombie273RollingFlag41(uint16_t kind)
{return (kind==66||kind==256||kind==257)&&FusionUsesSource41Zombie(kind);}
bool FusionDayZombie273Pole(uint16_t kind){return kind==3||FusionDancePole343Kind(kind)||kind==7||((kind==91||kind==77||kind==80)&&FusionUsesSource41Zombie(kind));}
bool FusionDayZombie273Doll(uint16_t kind){return kind==21||kind==22||kind==23;}
bool FusionDayZombie273Shooter(uint16_t kind){return FusionSourceRapidFootball41Kind(kind)||kind==100||kind==101||kind==102||kind==108||((kind==130||kind==131)&&FusionUsesSource41Zombie(kind));}
bool FusionDayZombie273NutArmor(uint16_t kind){return kind==103||kind==106||kind==107||FusionSourceNutExtra41Kind(kind);}
float FusionDayZombie273ShootInterval(uint16_t kind){return FusionDayZombie273Shooter(kind)?(kind==102?3.f:1.5f):0.f;}
std::span<const uint16_t> FusionDayZombie273NpcDependencies(uint16_t kind)
{
    static constexpr uint16_t fireNut[]={127},sunNut[]={129};if(kind==126)return fireNut;if(kind==128)return sunNut;
    if(kind==78&&FusionUsesSource41Zombie(78))return whiteDeps78;
    if(kind==81&&FusionUsesSource41Zombie(81))return coachDeps;
    if(kind==10)return jacksonDeps;if(FusionDancePole343Kind(kind))return danceDeps;if(kind==21)return diamondDeps;if(kind==22)return goldDeps;if(kind==23)return silverDeps;
    return {};
}
uint32_t FusionDayZombie273RequiredCapabilities(uint16_t kind)
{
    if(!FindFusionDayZombie273Profile(kind))return 0;
    uint32_t result=Day273Model|Day273Wire|Day273SharedBody|Day273BodyParts;
    if(((kind==125||kind==78)&&FusionUsesSource41Zombie(kind))||FusionDayZombie273RollingFlag41(kind))return result|Day273PlantContact;
    if(FusionDayZombie273Pole(kind))return result|Day273Pole|Day273PlantContact|Day273Fx;
    if(FusionDayZombie273Doll(kind))return result|Day273Armor|Day273DollFall|Day273Fx|Day273HeadClock;
    if(FusionDayZombie273NutArmor(kind))return result|Day273Armor|(kind==106?Day273BucketItem:0);
    return result|Day273HeadClock|Day273PlantContact|Day273Fx|((kind==100||kind==130)?Day273Bullet0:
        kind==131?Day273BulletCold:kind==101?Day273BulletCherry:kind==102?Day273BulletSuperCherry:Day273Bullet11|Day273BucketItem);
}
bool FusionDayZombie273CapabilitiesReady(uint16_t kind,uint32_t actual)
{const auto needed=FusionDayZombie273RequiredCapabilities(kind);return needed&&(actual&needed)==needed;}
bool FusionDayZombie273Ready(uint16_t kind,uint32_t actual,std::span<const uint16_t> ready)
{
    if(!FusionDayZombie273CapabilitiesReady(kind,actual))return false;
    for(uint16_t dependency:FusionDayZombie273NpcDependencies(kind))
    {
        bool found=false;for(uint16_t npc:ready)if(npc==dependency){found=true;break;}
        if(!found)return false;
    }
    return true;
}
bool TryGetFusionDayZombie273Clip(uint16_t kind,int status,bool eating,FusionDayZombie273Clip& out)
{
    FusionDayZombie273Clip c;
    if(FusionDayZombie273RollingFlag41(kind)||(kind==78&&FusionUsesSource41Zombie(78)))
    {
        if(status==3)c={"roll","anim_jump",1.0833334f,1.f,false};
        else if(status==1)c={"die","anim_death",1.4166666f,1.2f,false};
        else if(status==0||status==34)c=eating?FusionDayZombie273Clip{(kind==66||kind==78)?"eat":"eat_black","anim_eat",2.9166667f,2.f,true}:
            FusionDayZombie273Clip{(kind==66||kind==78)?"walk":"walk_black","anim_walk",2.f,1.7f,true};
        else return false;out=c;return true;
    }
    if(FusionDayZombie273Pole(kind)||(kind==125&&FusionUsesSource41Zombie(125)))
    {
        if(status==2)c={"walk","anim_run",3,2.5f,true};
        else if(status==3)c={"jump","anim_jump",3.5f,2,false};
        else if(status==0)c=eating?FusionDayZombie273Clip{"attack","anim_eat",2.25f,1,true}:
            FusionDayZombie273Clip{"walk2","anim_walk",3.3333333f,.5f,true};
        else if(status==1)c={"die","anim_death",2.1666667f,FusionDancePole343Kind(kind)?2.f:1.8f,false};
        else return false;
        if(kind==91&&FusionUsesSource41Zombie(kind))
        {
            if(status==2)c={"walk","anim_run",2.0166667f,1.7f,true};
            else if(status==3)c={"jump","anim_jump",3.2666667f,2.f,false};
            else if(status==0)c=eating?FusionDayZombie273Clip{"eat","anim_eat",2.9333334f,2.f,true}:
                FusionDayZombie273Clip{"walk2","anim_walk",2.0166667f,1.7f,true};
            else if(status==1)c={"die","anim_death",1.4166666f,1.2f,false};
            out=c;return true;
        }
        // The staged Pole6/7 Animator serializes original clip names.
        if(kind!=3||FusionUsesSource41Zombie(kind))c.sourceName=status==2?"Zombie_polevaulter_run":status==3?
            (FusionDancePole343Kind(kind)?"Zombie_polevaulter_jump 1":"Zombie_polevaulter_jump"):status==1?
            "Zombie_polevaulter_die":eating?"Zombie_polevaulter_eat":"Zombie_polevaulter_walk";
        if(kind==77&&FusionUsesSource41Zombie(kind)&&status==3)c.sourceName="jump";
    }
    else if(FusionDayZombie273Shooter(kind)||FusionDayZombie273NutArmor(kind))
    {
        if(status==1)c={"die","anim_death",1.3333334f,1,false};
        else if(status==0)c=eating?FusionDayZombie273Clip{"attack","anim_eat",1.35f,1,true}:
            FusionDayZombie273Clip{"walk","anim_walk2",1.9166666f,.5f,true};
        else return false;
    }
    else return false;
    out=c;return true;
}
bool TryGetFusionDayZombie273RootDelta(uint16_t kind,int status,FusionZombieClipPosition before,
    FusionZombieClipPosition after,bool right,double projection,double& out)
{
    if(!std::isfinite(projection)||projection<0)return false;
    if(FusionDayZombie273RollingFlag41(kind)||(kind==78&&FusionUsesSource41Zombie(78)))
    {
        if(status!=0&&status!=3&&status!=34)return false;
        const auto keys=status==3?std::span<const RootKey>(flagRoll41):std::span<const RootKey>(footballPolewalk);
        const float duration=status==3?1.0833334f:2.f;
        if(status==3&&after.loop==1&&after.seconds==duration)after.loop=0;
        if(!SpanValid(before,after,duration,status!=3))return false;
        const double raw=double(after.loop-before.loop)*(double(Sample(keys,duration))-Sample(keys,0))+double(Sample(keys,after.seconds))-Sample(keys,before.seconds);
        out=raw*projection*(1.2/.31)*(right?-1:1);return std::isfinite(out);
    }
    if(FusionDayZombie273Shooter(kind)||FusionDayZombie273NutArmor(kind))
        return status==0&&TryGetFusionZombieRootDelta(0,true,before,after,right,out,projection);
    if(!FusionDayZombie273Pole(kind)&&!(kind==125&&FusionUsesSource41Zombie(125)))return false;

    if(kind==91&&FusionUsesSource41Zombie(kind))
    {
        const std::span<const RootKey> keys=status==2?std::span<const RootKey>(footballPolewalk):
            status==3?std::span<const RootKey>(footballPolejump):std::span<const RootKey>(footballPolewalk2);
        const float duration=status==3?3.2666667f:2.0166667f;
        if(status!=0&&status!=2&&status!=3)return false;
        if(status==3&&after.loop==1&&after.seconds==duration)after.loop=0;
        if(!SpanValid(before,after,duration,status!=3))return false;
        const double raw=double(after.loop-before.loop)*(double(Sample(keys,duration))-Sample(keys,0))+
            double(Sample(keys,after.seconds))-Sample(keys,before.seconds);
        out=raw*projection*(1.2/1.25)*(right?-1:1);return std::isfinite(out);
    }
    if(kind==217){const auto* graph=FindFusionSourceGraph343(kind);if(!graph)return false;const char* state=status==2?"walk":status==3?"jump":status==0?"walk2":nullptr;if(!state)return false;
      for(uint8_t i=0;i<graph->stateCount;++i)if(!std::strcmp(graph->states[i].name,state)){if(status==3&&after.loop==1&&after.seconds==3.5f)after.loop=0;double scaled=0;if(!SourceRootDelta343(kind,i,{before.loop,before.seconds},{after.loop,after.seconds},scaled))return false;out=scaled*(projection/1.25)*(right?-1:1);return std::isfinite(out);}return false;}
    std::span<const RootKey> keys;float duration=0;
    if(status==2){keys=run;duration=3;}else if(status==3){keys=kind==77&&FusionUsesSource41Zombie(kind)?std::span<const RootKey>(superPoleJump):std::span<const RootKey>(jump);duration=3.5f;}
    else if(status==0){keys=FusionDancePole343Kind(kind)?std::span<const RootKey>(danceWalk):std::span<const RootKey>(walk);duration=3.3333333f;}else return false;
    // A native PLAY_ONCE carrier may report loopCount1 at its final held frame.
    if(status==3&&after.loop==1&&after.seconds==duration)after.loop=0;
    if(!SpanValid(before,after,duration,status!=3))return false;
    const double raw=double(after.loop-before.loop)*(double(keys.back().value)-keys.front().value)+
        double(Sample(keys,after.seconds))-Sample(keys,before.seconds);
    const double delta=raw*projection*(right?-1:1);
    if(!std::isfinite(delta))return false;out=delta;return true;
}
bool TryCountFusionDayZombie273Bites(uint16_t kind,FusionZombieClipPosition a,FusionZombieClipPosition b,uint32_t& count)
{
    if(FusionDayZombie273RollingFlag41(kind)||(kind==78&&FusionUsesSource41Zombie(78)))
    {constexpr float events[]={1.0166667f,2.4833333f};return Count(a,b,2.9166667f,events,count);}
    if(!FusionDayZombie273Pole(kind)&&!(kind==125&&FusionUsesSource41Zombie(125)))return false;
    if(kind==91&&FusionUsesSource41Zombie(kind))
    {constexpr float events[]={1.0166667f,2.4833333f};return Count(a,b,2.9333334f,events,count);}
    constexpr float events[]={.98333335f,2.f};return Count(a,b,2.25f,events,count);
}
bool TryGetFusionDayZombie273PoleEvents(FusionZombieClipPosition a,FusionZombieClipPosition b,uint8_t& out)
{
    if(b.loop==1&&b.seconds==3.5f)b.loop=0;
    if(!SpanValid(a,b,3.5f,false))return false;
    constexpr float times[]={.75f,1.5f,2.f,3.5f};uint8_t events=0;
    for(int i=0;i<4;++i)if(a.seconds<times[i]&&b.seconds>=times[i])events|=uint8_t(1U<<i);
    out=events;return true;
}
bool TryGetFusionDayZombie273PoleEvents(uint16_t kind,FusionZombieClipPosition a,FusionZombieClipPosition b,uint8_t& out)
{
    if(kind!=91||!FusionUsesSource41Zombie(kind))return TryGetFusionDayZombie273PoleEvents(a,b,out);
    constexpr float duration=3.2666667f;
    if(b.loop==1&&b.seconds==duration)b.loop=0;
    if(!SpanValid(a,b,duration,false))return false;
    constexpr float times[]={.75f,1.5f,2.f,3.25f};uint8_t events=0;
    for(int i=0;i<4;++i)if(a.seconds<times[i]&&b.seconds>=times[i])events|=uint8_t(1U<<i);
    out=events;return true;
}
bool FusionDayZombie273PoleCanStart(int status,bool controlled,bool frozen,bool sameRow,bool ahead,
    const FusionDayZombie273PlantTraits& p)
{return status==2&&!controlled&&!frozen&&sameRow&&ahead&&!p.caltrop&&!p.flying&&!p.ladder;}
bool FusionDayZombie273PoleBlocksLanding(bool sameRow,const FusionDayZombie273PlantTraits& p)
{return sameRow&&p.tallNut&&!p.ladder;}
bool TryStepFusionDayZombie273Shoot(uint16_t kind,float before,float interval,float delta,int status,
    bool stopped,bool pending,float jitter,float& after,bool& play)
{
    if(!FusionDayZombie273Shooter(kind)||!std::isfinite(before)||!std::isfinite(interval)||interval<=0||
        !std::isfinite(delta)||delta<0||delta>1||!std::isfinite(jitter)||jitter<-.1f||jitter>.1f)return false;
    float next=before;bool due=false;
    if(status!=1&&!stopped&&!pending){next-=delta;if(next<0){next=interval+jitter;due=true;}}
    after=next;play=due;return true;
}
std::span<const float> FusionDayZombie273ShotEvents(uint16_t kind)
{
    static constexpr float pea[]={.6666667f},gatling[]={.33333334f,.5f,.6666667f,.8333333f};
    return (kind==130||kind==131)&&FusionUsesSource41Zombie(kind)?std::span<const float>(gatling):std::span<const float>(pea);
}
float FusionDayZombie273HeadRate(uint16_t kind)
{return FusionSourceRapidFootball41Kind(kind)?10.f:(kind==130||kind==131)&&FusionUsesSource41Zombie(kind)?1.f:2.f;}
bool TryMakeFusionDayZombie273Shot(uint16_t kind,int status,bool pending,bool changing,int move,bool controlled,FusionDayZombie273Shot& out)
{
    if(!FusionDayZombie273Shooter(kind)||status==1||pending||changing||(move!=0&&move!=1))return false;
    FusionDayZombie273Shot shot;shot.kind=kind==131?15:(kind==100||kind==130)?0:kind==101?1:kind==102?3:11;
    shot.damage=(kind==100||kind==130||kind==131)?20:kind==101?60:kind==102?300:80;
    shot.way=move==0?9:0;shot.hostile=!controlled;
    shot.offsetX=kind==102?(controlled?.1f:-.1f):(move==0?-.4f:.4f);out=shot;return true;
}
bool FusionDayZombie273ProjectileTuple(uint16_t kind,int damage,uint8_t way,bool hostile)
{
    if((kind!=0&&kind!=1&&kind!=11&&kind!=15)||(way!=0&&way!=9))return false;
    const int original=(kind==0||kind==15)?20:kind==1?60:80;
    return damage==original||(!hostile&&damage==original*2);
}
bool FusionDayZombie273ProjectileCanHit(int status)
{
    // Bullet.HitZombieCondition422BB0, ordinary way0/backwards way9.
    return status>=0&&status!=1&&status!=3&&status!=7&&status!=9&&status!=10&&
        status!=12&&status!=13&&status!=16&&status!=20&&status!=21;
}
bool TryPlanFusionDayZombie273ZombieHit(uint16_t kind,uint8_t way,int damage,int secondArmor,bool controlled,FusionDayZombie273ZombieHit& out)
{
    if((kind!=0&&kind!=1&&kind!=11)||(way!=0&&way!=9)||damage<0||secondArmor<0)return false;
    FusionDayZombie273ZombieHit hit;hit.damage=damage;
    if(kind==0||kind==1)hit.sourceDamageType=way==9?4:0;
    else
    {
        const uint32_t sum=uint32_t(damage)+uint32_t(secondArmor);
        hit.damage=int(sum&0x80000000U?int64_t(sum)-0x100000000LL:int64_t(sum));
        hit.knockback=controlled?-.2f:.2f;
    }
    out=hit;return true;
}
bool TryGetFusionDayZombie273ArmorStage(uint16_t kind,int health,int maximum,uint8_t previous,uint8_t& stage,int& sprite)
{
    if((!FusionDayZombie273Doll(kind)&&!FusionDayZombie273NutArmor(kind))||maximum<=0||health<0||health>maximum||previous>2)return false;
    uint8_t next=previous;
    if(kind==103||kind==107||FusionSourceNutExtra41Kind(kind))
    {
        const uint32_t twice=uint32_t(maximum)*2U;
        const int64_t wrapped=twice&0x80000000U?int64_t(twice)-0x100000000LL:twice;
        if(float(health)<float(wrapped)/3.f&&next<1)next=1;
        if(float(health)<float(maximum)/3.f&&next<2)next=2;
    }
    else
    {
        if(health<WrappedTwoThirds(maximum)&&next<1)next=1;
        if(health<maximum/3&&next<2)next=2;
    }
    stage=next;
    // GameAPP.zombieSprite indices:21=44/45,22=46/47,23=48/49,
    // BucketNut=14/15, CherryNut=16/17. stage0 retains original prefab sprite.
    const int base=FusionDayZombie273Doll(kind)?44+(kind-21)*2:kind==103?8:kind==106?14:16;
    sprite=next?base+int(next)-1:-1;return true;
}
bool TryStepFusionDayZombie273Armor(uint16_t kind,int before,int damage,int& after,int& overkill)
{
    if((!FusionDayZombie273Doll(kind)&&!FusionDayZombie273NutArmor(kind))||before<0||damage<0)return false;
    after=before>damage?before-damage:0;overkill=damage>before?damage-before:0;return true;
}
bool TryGetFusionDayZombie273DollChild(uint16_t kind,uint16_t& child)
{if(!FusionDayZombie273Doll(kind))return false;child=kind==21?22:kind==22?23:2;return true;}
bool FusionDayZombie273DollCanFall(int live,int capacity)
{return live>=0&&capacity>1&&live<capacity-1;}
}
