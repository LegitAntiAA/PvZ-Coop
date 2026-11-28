#pragma once
// Conservative native target hint. True writes notify immediately; false/free
// can only leave extra scans. Raw restore invalidates even if the tick repeats.
namespace LawnFusion
{
class FusionFriendlyHint377
{
public:
    void Invalidate() noexcept{mKnown=false;mMayFriendly=true;mBlock=nullptr;}
    void FriendlyAssigned() noexcept{mMayFriendly=true;}
    bool NeedsScan(int counter,const void* block)const noexcept
    {return !mKnown||mCounter!=counter||mBlock!=block;}
    void Scanned(int counter,const void* block,bool anyFriendly) noexcept
    {mCounter=counter;mBlock=block;mMayFriendly=anyFriendly;mKnown=true;}
    bool MayHaveFriendly()const noexcept{return !mKnown||mMayFriendly;}
private:
    bool mKnown=false,mMayFriendly=true;int mCounter=0;const void* mBlock=nullptr;
};
}
