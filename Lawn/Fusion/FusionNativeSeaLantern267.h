#ifndef LAWN_FUSION_NATIVE_SEA_LANTERN267_H
#define LAWN_FUSION_NATIVE_SEA_LANTERN267_H
class Plant;class Board;
namespace LawnFusion
{
bool IsNativeSourceLantern41Plant(const Plant*);
bool QueryNativeSourceTerrainLight41(const Board*,int column,int row,int& level);
void RemoveNativeSourceLantern41(Plant*);
bool ChargeNativeSourceDoomPlantern41(Plant*,int delta);
bool InitializeNativeSeaLantern267Plant(Plant*);
bool UpdateNativeSeaLantern267Plant(Plant*);
bool UpdateNativeSeaLantern267Phase(Plant*);
bool GetNativeSeaLantern267VisualPose(const Plant*,const char*& state,float& seconds);
int NativeSeaLantern267LightRadius(const Plant*);
}
#endif
