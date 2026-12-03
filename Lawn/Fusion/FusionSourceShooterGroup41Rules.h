#pragma once
#include "FusionShooterParent41Rules.h"
#include <cmath>
#include <cstdint>
#include <vector>
namespace LawnFusion {
inline bool SourceShooterGroup41Kind(uint16_t k)
{return k==1298||k==1300||k==1306||k==1330||k==1358||k==1472||k==1485||k==1497;}
inline bool SourceShooterGroup41Origin(int from,uint16_t k)
{return (from==1366&&k==0)||(from==1300&&k==9)||(from==1306&&(k==11||k==168))||(from==1330&&k==178)||(from==1485&&(k==15||k==97))||(from==1497&&k==0);}
struct SourceShooterGroup41State {
 bool ready=false,shooting=false,queued=false,fuming=false;
 uint8_t scaredHeads=0,burst=0;
 float seconds=0,countdown=0,shootSpeed=1,selfSpeed=0,burstWait=0,burstX=0,burstY=0;
 float edgeWait=-1;
 SourceShooterParent41State parent;
 std::vector<float> delayedFumes; // Each real ThreeFume async invocation owns its .2s continuation.
};
struct SourceTimeBomb41State {bool present=false;float seconds=0,offsetX=0,offsetY=0;int32_t damage=0,report=-1;float chargeSeconds=-1;float basis0=1,basis1=0,basis2=0,basis3=1;};
inline bool SourceTimeBomb41Valid(const SourceTimeBomb41State&s)
{return std::isfinite(s.seconds)&&std::isfinite(s.offsetX)&&std::isfinite(s.offsetY)&&s.seconds>=0&&s.seconds<=6.02f&&s.damage>=0&&std::isfinite(s.chargeSeconds)&&s.chargeSeconds>=-1&&s.chargeSeconds<=6.02f&&std::isfinite(s.basis0)&&std::isfinite(s.basis1)&&std::isfinite(s.basis2)&&std::isfinite(s.basis3)&&(s.present||(!s.seconds&&!s.offsetX&&!s.offsetY&&!s.damage&&s.report==-1&&s.chargeSeconds==-1&&s.basis0==1&&!s.basis1&&!s.basis2&&s.basis3==1));}
inline bool SourceShooterGroup41StateValid(uint16_t kind,bool source,const SourceShooterGroup41State&s)
{
 if(!SourceShooterParent41StateValid(s.parent)||!std::isfinite(s.seconds)||!std::isfinite(s.countdown)||!std::isfinite(s.shootSpeed)||!std::isfinite(s.selfSpeed)||!std::isfinite(s.burstWait)||!std::isfinite(s.burstX)||!std::isfinite(s.burstY)||!std::isfinite(s.edgeWait))return false;
 if(!source||!SourceShooterGroup41Kind(kind))return !s.ready&&!s.shooting&&!s.queued&&!s.fuming&&!s.scaredHeads&&!s.burst&&!s.seconds&&!s.countdown&&s.shootSpeed==1&&!s.selfSpeed&&!s.burstWait&&!s.burstX&&!s.burstY&&s.edgeWait==-1&&s.delayedFumes.empty()&&SourceShooterParent41Fresh(s.parent);
 if(!s.ready||s.seconds<0||s.seconds>2||s.countdown< -10000000.f||s.countdown>2.2f||s.shootSpeed<1||s.selfSpeed<0||s.selfSpeed>1.5f||s.scaredHeads>3||s.burst>20||s.burstWait<-.011f||s.burstWait>.041f||s.edgeWait< -1||s.edgeWait>.21f)return false;
 if(kind!=1497&&(s.selfSpeed||s.scaredHeads||s.burst||s.burstWait||s.burstX||s.burstY))return false;
 if(kind!=1472&&!s.delayedFumes.empty())return false;
 for(float wait:s.delayedFumes)if(!std::isfinite(wait)||wait<0||wait>.201f)return false;
 return !s.fuming||kind==1298;
}
}
