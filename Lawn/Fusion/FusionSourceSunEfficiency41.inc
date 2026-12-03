namespace {
bool SourceSunBoard41(const Board*b)
{return b&&b->mApp&&b->mApp->mBoard==b&&!b->mApp->NetIsClient()&&GetNativeContext(b)&&NativeSourceDamage41WorldSupported(b);}
}
void ApplyNativeSourceSunEfficiency41(Board*b,int&value)
{
 if(!SourceSunBoard41(b)||value<=0)return;
 const float result=float(value)*GetNativeContext(b)->sourceSunEfficiency41;
 value=std::isfinite(result)&&result>=0&&double(result)<2147483648.?int(result):(std::numeric_limits<int>::min)();
}
int GetNativeSourceMaximumSun41(const Board*b)
{return SourceSunBoard41(b)?GetNativeContext(b)->sourceMaxSun41:9990;}
bool GrantNativeSourceSunPuff209_41(Board*b)
{
 if(!SourceSunBoard41(b))return false;auto*c=GetNativeContext(b);
 SourceDelayedAction41 action;action.kind=SourceDelayedAction41Kind::SunPuff209Efficiency41;
 action.remaining=3;action.initialNativeTick=b->mMainCounter;action.epoch=c->epoch;action.lifetimeSerial=c->lifetimeSerial;action.capturedReport=988;
 if(!SourceDelayedAction41Valid(action))return false;
 c->sourceSunEfficiency41+=.01f;c->sourceMaxSun41=std::bit_cast<int32_t>(uint32_t(c->sourceMaxSun41)+100u);
 c->sourceDelayedActions41.push_back(action);return true;
}
void ResumeNativeSourceSunPuff209_41(Board*b,const SourceDelayedAction41&a)
{
 // Actual Delay3000 uses Board.destroyCancellationToken, so neither the
 // projectile nor its emitting plant has to survive the callback.
 auto*c=GetNativeContext(b);if(!c||!SourceDelayedAction41Valid(a)||a.kind!=SourceDelayedAction41Kind::SunPuff209Efficiency41||
 c->epoch!=a.epoch||c->lifetimeSerial!=a.lifetimeSerial)return;
 c->sourceSunEfficiency41-=.01f;c->sourceMaxSun41=std::bit_cast<int32_t>(uint32_t(c->sourceMaxSun41)-100u);
}
