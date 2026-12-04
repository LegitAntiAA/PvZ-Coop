#pragma once
#include "FusionSourceLaserUmbrella937_41Rules.h"
class Plant;class Zombie;class Projectile;class Board;
namespace Sexy {class Graphics;}
namespace LawnFusion {
struct SourceAttackTimelinePose41;
// Copies only immutable render views. All positions are BOARD PIXELS.
bool QueryNativeSourceLaserBall937Pose41(const Board*,SourceLaserBall937Key41,std::array<float,2>&,std::array<std::array<float,2>,2>&,int&);
bool GetNativeSourceLaser937BallPoint41(const Plant*,float&,float&,int&);
std::vector<SourceLaserBall937Key41> CaptureNativeSourceLaserBall937RenderKeys41(const Board*);
void PruneNativeSourceLaserBall937Managed41(Board*);
bool DrawNativeSourceLaserBall937_41(Sexy::Graphics*,Board*,SourceLaserBall937Key41);
bool IsNativeSourceLaserUmbrella937_41(const Plant*);
bool InitializeNativeSourceLaserUmbrella937_41(Plant*);
bool StartNativeSourceLaserUmbrella937_41(Plant*);
bool UpdateNativeSourceLaserUmbrella937_41(Plant*);
bool UseNativeSourceLaserUmbrella937Energy41(Plant*,int cost);
bool ApplyNativeSourceLaser937GetDamage41(Plant*,int& baseResolved);
bool NativeSourceLaser937BlockEffect41(Plant*,Zombie*);
void TriggerNativeSourceLaser937Block41(Plant*);
void NativeSourceLaser937BlockBullet41(Plant*,Projectile*,bool start);
void NativeSourceLaser937Removing41(Plant*);
bool GetNativeSourceLaser937Pose41(const Plant*,SourceAttackTimelinePose41&,bool secondary=false);
bool GetNativeSourceLaser937Segment41(const Plant*,unsigned,float&,float&,float&,float&,int&);
bool ConnectNativeSourceLaser937_41(Plant*,Plant*);
void DisconnectNativeSourceLaser937_41(Plant*);
}
