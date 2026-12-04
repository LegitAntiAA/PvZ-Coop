#pragma once
#include "FusionSourcePainting210_41Rules.h"
#include <string>
class Board;class Plant;
namespace Sexy {class Graphics;}
namespace LawnNet {class NetBuffer;}
namespace LawnFusion {
struct FusionCommand;struct SourceAttackTimelinePose41;struct SourceDelayedAction41;
void ResumeNativeSourcePaintingTrack210_41(Board*,const SourceDelayedAction41&);
bool CloseNativeSourcePaintingFromKey210_41(Board*);
void PrepareNativeSourcePaintCursor210_41(Plant*);
bool DrawNativeSourcePaintCursor210_41(Board*,Sexy::Graphics*);
bool DrawNativeSourceAbstractMatrix210_41(Board*,Sexy::Graphics*,const SourceAbstractPlant210_41&,const std::array<float,6>&);
bool DrawNativeSourceAbstractPlant210_41(Plant*,Sexy::Graphics*);
bool IsNativeSourcePainting210_41(const Plant*);
bool InitializeNativeSourcePainting210_41(Plant*);
bool UpdateNativeSourcePainting210_41(Plant*);
bool NativeSourcePaintingAttribute210_41(Plant*);
bool CanAimNativeSourcePainting210_41(const Plant*);
bool AimNativeSourcePainting210_41(Plant*,int column,int row,int activeSlot,uint32_t openingSequence);
bool HandleNativeSourcePaintingCommand210_41(Board*,int activeSlot,const FusionCommand&);
bool GetNativeSourcePaintingPose210_41(const Plant*,SourceAttackTimelinePose41&base,SourceAttackTimelinePose41&face,SourceAttackTimelinePose41&pen);
void UpdateNativeSourcePaintingUI210_41(Board*);
void DrawNativeSourcePaintingUI210_41(Board*,Sexy::Graphics*);
bool HandleNativeSourcePaintingAppPointer210_41(Board*,int action,int button,int x,int y);
bool HandleNativeSourcePaintingPointer210_41(Board*,int button,int x,int y);
bool HandleNativeSourcePaintingDrag210_41(Board*,int x,int y,bool released);
void RemoveNativeSourcePaintingTarget210_41(Plant*);
void StepNativeSourcePaintingYields210_41(Board*);
bool BeginNativeSourceAbstractPlant210_41(Plant*,const SourcePaintingHash210_41&);
bool SourcePaintingHashPixels210_41(const std::vector<uint32_t>&,SourcePaintingHash210_41&,std::string&);
bool RegisterNativeSourcePaintingBlob210_41(const std::shared_ptr<SourcePaintingRegistry210_41>&,const SourcePaintingHash210_41&,const std::vector<uint8_t>&,std::string&);
std::shared_ptr<SourcePaintingRegistry210_41> AcquireNativeSourcePaintingRegistry210_41(Board*);
bool CaptureNativeSourcePaintingImageRefs210_41(Board*,std::vector<SourcePaintingHash210_41>&);
bool CanReceiveNativeSourcePaintingUpload210_41(Board*,int activeSlot,uint32_t sequence,uint16_t target,uint32_t token);
void NativeSourcePaintingUploadAck210_41(Board*,uint32_t sequence,uint16_t target,uint32_t token,const SourcePaintingHash210_41&);
}
