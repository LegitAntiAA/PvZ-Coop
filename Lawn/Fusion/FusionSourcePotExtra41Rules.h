#pragma once
#include <cmath>
#include <cstdint>
#include <vector>
namespace LawnFusion {
// IcePot.Update5416A0: its own field+278, not the Attribute countdown.
struct SourcePotAuraRecipient41 {uint32_t uid=0,token=0;uint16_t kind=0xffff,netId=0;};
struct SourcePotExtra41State {
 float iceElapsed=0;uint16_t bloverDelayTicks=0;bool hypnoAlternate=false;
 float fireCooldown=0,dragonRecoveryCooldown=0,dragonDamageCountdown=0;
 std::vector<SourcePotAuraRecipient41> dragonRecipients;
 float threeDamageCountdown=0;
 std::vector<SourcePotAuraRecipient41> threeRecipients;
};
inline bool SourcePotExtra41Kind(uint16_t kind){return kind==1287||kind==1437||kind==1380;}
inline bool SourcePotExtra41StateValid(uint16_t kind,bool source,const SourcePotExtra41State& s)
{
 if(!std::isfinite(s.fireCooldown)||s.fireCooldown< -1||s.fireCooldown>.2f||
    !std::isfinite(s.dragonRecoveryCooldown)||s.dragonRecoveryCooldown< -1||s.dragonRecoveryCooldown>.2f||
    !std::isfinite(s.dragonDamageCountdown)||s.dragonDamageCountdown<0||s.dragonDamageCountdown>1||s.dragonRecipients.size()>65535)return false;
 if((!source||(kind!=1474&&kind!=5005))&&s.fireCooldown!=0)return false;
 if((!source||kind!=5005)&&(s.dragonRecoveryCooldown!=0||s.dragonDamageCountdown!=0||!s.dragonRecipients.empty()))return false;
 for(const auto& ref:s.dragonRecipients)if(!ref.uid||!ref.token||ref.kind==0xffff)return false;
 if(!std::isfinite(s.threeDamageCountdown)||s.threeDamageCountdown<0||s.threeDamageCountdown>1||s.threeRecipients.size()>65535||
    ((!source||kind!=1442)&&(s.threeDamageCountdown!=0||!s.threeRecipients.empty())))return false;
 for(const auto& ref:s.threeRecipients)if(!ref.uid||!ref.token||ref.kind==0xffff)return false;
 return std::isfinite(s.iceElapsed)&&s.iceElapsed>=0&&s.iceElapsed<=10&&
  ((source&&kind==1287)||s.iceElapsed==0)&&s.bloverDelayTicks<=100&&
  ((source&&kind==1437)||s.bloverDelayTicks==0)&&((source&&kind==1380)||!s.hypnoAlternate);
}
inline uint16_t SourceIcePot41Replacement(uint16_t kind)
{
 switch(kind){case 1057:return 13;case 1283:return 3;case 1289:return 24;case 1422:return 4;default:return 0xffff;}
}
// Called once PER MATCHING RECEIVER in source list order. Strict >10; no carry.
inline bool StepSourceIcePot41(SourcePotExtra41State& s,float delta)
{
 s.iceElapsed+=delta;if(s.iceElapsed<=10.f)return false;s.iceElapsed=0;return true;
}
}
