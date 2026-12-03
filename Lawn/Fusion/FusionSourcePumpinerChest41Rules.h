#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionCatalog.h"
#include "FusionShooterParent41Rules.h"
#include "FusionWorldActors269Rules.h"
#include "FusionSourcePresentGift41Rules.h"
#include "FusionSourceTravelPlantInfo41Data.h"
#include "FusionPlantKind41Rules.h"
#include <algorithm>
#include <bit>
#include <cmath>
#include <vector>
namespace LawnFusion {
inline bool SourcePumpinerChest41Kind(uint16_t k){return k==1410||k==5002;}
// Dictionary enumeration is entry-slot order. Removed slots are reused from
// the actual LIFO free list; vector erase/append would change later UI/ties.
struct SourcePumpinerEntry41 {uint16_t kind=0xffff;int32_t count=0;};
struct SourcePumpinerDictionary41 {std::vector<SourcePumpinerEntry41> slots;std::vector<uint16_t> freeSlots;};
struct SourcePumpinerChestActor41 {int32_t maxGridCount=27;bool gambling=false;std::vector<uint16_t> contains;SourcePumpinerDictionary41 local;float collectRemaining=-1;int32_t lastPlacedPlant=-1;};
struct SourcePumpinerChestOpen41 {FusionWorld269Reference owner;uint8_t slot=255;};
inline bool SourcePumpinerDictionaryFresh41(const SourcePumpinerDictionary41&d){return d.slots.empty()&&d.freeSlots.empty();}
inline bool SourcePumpinerDictionaryValid41(const SourcePumpinerDictionary41&d){
 if(d.slots.size()>54||d.freeSlots.size()>d.slots.size())return false;
 std::vector<uint16_t>keys,holes;for(unsigned i=0;i<d.slots.size();++i){const auto&e=d.slots[i];if(e.kind==0xffff){if(e.count)return false;holes.push_back(uint16_t(i));}else{if(!FusionFindPlant(e.kind)||std::find(keys.begin(),keys.end(),e.kind)!=keys.end())return false;keys.push_back(e.kind);}}
 if(holes.size()!=d.freeSlots.size())return false;for(auto i:d.freeSlots){const auto p=std::find(holes.begin(),holes.end(),i);if(p==holes.end())return false;holes.erase(p);}return holes.empty();
}
inline size_t SourcePumpinerDictionaryCount41(const SourcePumpinerDictionary41&d){return d.slots.size()-d.freeSlots.size();}
inline int SourcePumpinerFind41(const SourcePumpinerDictionary41&d,uint16_t kind){for(unsigned i=0;i<d.slots.size();++i)if(d.slots[i].kind==kind)return int(i);return -1;}
inline bool SourcePumpinerWrite41(SourcePumpinerDictionary41&d,uint16_t kind,int32_t count){const int i=SourcePumpinerFind41(d,kind);if(i>=0){d.slots[size_t(i)].count=count;return true;}
 if(!d.freeSlots.empty()){const auto slot=d.freeSlots.back();d.freeSlots.pop_back();d.slots[slot]={kind,count};return true;}if(d.slots.size()>=54)return false;d.slots.push_back({kind,count});return true;}
inline bool SourcePumpinerRemove41(SourcePumpinerDictionary41&d,uint16_t kind){const int i=SourcePumpinerFind41(d,kind);if(i<0)return false;d.slots[size_t(i)]={};d.freeSlots.push_back(uint16_t(i));return true;}
inline int SourcePumpinerCardLevel41(uint16_t k){for(auto id:sourceRedPlants41)if(id==k)return 5;if(SourcePresentBasic41(k))return 0;if(!SourceIsUltiPlant41(k))return 1+int(SourcePresentSuper41(k));
 for(const auto&v:sourceTravelPlantInfo41)if(v.isStrongUltimate&&(v.kind==k||v.subType==int32_t(k)))return 4;return 3;}
inline bool SourcePumpinerAdd41(SourcePumpinerChestActor41&s,SourcePumpinerDictionary41&d,uint16_t kind,bool ignoreStack){
 if(s.gambling||!FusionFindPlant(kind)||SourcePumpinerDictionaryCount41(d)>=size_t(s.maxGridCount)||s.contains.size()>=65535)return false;
 const int i=SourcePumpinerFind41(d,kind);if(i>=0){constexpr int caps[]={32,16,8,4,2,1};if(!ignoreStack&&d.slots[size_t(i)].count>=caps[SourcePumpinerCardLevel41(kind)])return false;}
 const int32_t next=i<0?1:std::bit_cast<int32_t>(uint32_t(d.slots[size_t(i)].count)+1u);if(!SourcePumpinerWrite41(d,kind,next))return false;s.contains.push_back(kind);return true;
}
inline bool SourcePumpinerOpenValid41(const SourcePumpinerChestOpen41&s){return s.owner.id?(s.owner.token&&s.slot<4):(!s.owner.token&&s.slot==255);}
namespace SourcePumpinerChestGraph41 {
inline constexpr FusionSourceGraph313State state={"idle","idle",2,1,true,1,false,nullptr,0,nullptr,0,-1};
inline constexpr uint8_t indices[]={0};inline constexpr FusionSourceGraph313Layer layer={0,indices,1,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={1410,&state,1,&layer,1};inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1};
}
inline bool SourcePumpinerChestFresh41(const SourcePumpinerChestActor41&s){return s.maxGridCount==27&&!s.gambling&&s.contains.empty()&&SourcePumpinerDictionaryFresh41(s.local)&&s.collectRemaining==-1&&s.lastPlacedPlant==-1;}
inline bool SourcePumpinerChestShape41(uint16_t k,const SourcePumpinerChestActor41&s){
 if((s.maxGridCount!=27&&s.maxGridCount!=54)||s.contains.size()>65535||!SourcePumpinerDictionaryValid41(s.local)||!std::isfinite(s.collectRemaining))return false;
 for(auto kind:s.contains)if(!FusionFindPlant(kind))return false;
 if(k==1410)return s.collectRemaining==-1&&s.lastPlacedPlant==-1;
 return k==5002&&SourcePumpinerDictionaryFresh41(s.local)&&(s.collectRemaining==-1||(s.collectRemaining>=0&&s.collectRemaining<=1))&&(s.lastPlacedPlant==-1||(s.lastPlacedPlant>=0&&s.lastPlacedPlant<=65535&&FusionFindPlant(s.lastPlacedPlant)));
}
inline bool SourcePumpinerChestFields41(uint16_t k,bool source,const SourcePumpinerChestActor41&s){return source&&SourcePumpinerChest41Kind(k)?SourcePumpinerChestShape41(k,s):SourcePumpinerChestFresh41(s);}
inline bool SourcePumpinerChestAttackValid41(const SourcePlantAttack41State&s,uint32_t events){return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.baseDamage&&!s.interval&&SourceShooterParent41Fresh(s.parent)&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourcePumpinerChestGraph41::profile,s.timeline,events,false):!events);}
}
