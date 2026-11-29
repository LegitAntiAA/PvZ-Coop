#pragma once
#include "FusionSourceReactive41Rules.h"
class Plant;class Board;
namespace LawnFusion {
bool IsNativeReactive41(const Plant*);
bool InitializeNativeReactive41(Plant*);
bool UpdateNativeReactive41(Plant*);
bool InitializeNativeReactiveBlast41(Plant*);
bool ApplyNativeReactiveBlast41(Plant*);
bool GetNativeReactive41VisualPose(const Plant*,const char*&,float&);
// Source CreateFreeze488C50 ordinary-world branch, with source duration and
// source null damage maker/report(-1). No caller plant is required or retired.
bool CanApplyNativeSourceGlobalFreeze41(Board*,int ticks);
bool ApplyNativeSourceGlobalFreeze41(Board*,float x,float y,int ticks);
}
