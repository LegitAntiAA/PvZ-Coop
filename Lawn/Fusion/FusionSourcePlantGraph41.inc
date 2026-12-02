// Finite genuine Plant profiles over the existing pure Graph313 mathematics.
// Canonical time remains sourceAttack41.timeline; no Zombie/Reanimation cast,
// second scheduler, native wall clock, or separately serialized graph state.
bool AdvanceNativeSourcePlantGraph41(const NativePlant41Key&owner,const SourcePlantGraph41Profile&profile,
 float elapsed,bool secondTrigger,SourcePlantGraphEventCallback41 callback)
{
 if(!callback||!std::isfinite(elapsed)||elapsed<0||elapsed>1)return false;
 const auto enter=[&](Plant*p,SourceAttackTimeline41 t,uint32_t events,const FusionSourceGraph313Edge&edge,FusionSourceGraph313TriggerMask consumed){
  if(!SourcePlantGraph41Enter(profile,t,events,edge,consumed))return false;
  const auto&state=profile.graph->states[edge.target];const auto zero=SourcePlantGraph41Reached(state,0.f);
  events=(events&0xff00)|zero;auto*d=GetNativePlantData(p);d->sourceAttack41.timeline=t;d->batchShotCount=events;
  if(profile.consumeParameters&&!profile.consumeParameters(p,consumed))return false;
  // A real time0 marker belongs to this entry. Consume its complete group
  // before factories/damage can reenter a frame or actor validator.
  for(unsigned i=0;i<zero;++i){p=ResolveNativeAttributePlant41(owner);if(!p)return true;
   if(!callback(p,state.markers[i].event,state.markers[i].sourceInt))return false;
   p=ResolveNativeAttributePlant41(owner);if(!p)return true;d=GetNativePlantData(p);const auto&now=d->sourceAttack41.timeline;
   if(now.phase!=t.phase||now.loops!=t.loops||now.seconds!=t.seconds||now.blending!=t.blending||
      now.outgoing!=t.outgoing||now.outgoingLoops!=t.outgoingLoops||now.outgoingSeconds!=t.outgoingSeconds||
      now.fadeElapsed!=t.fadeElapsed||now.fadeDuration!=t.fadeDuration||d->batchShotCount!=events)return true;
  }return true;
 };
 float remaining=elapsed;
 for(unsigned split=0;remaining>0&&split<128;++split){
  auto*p=ResolveNativeAttributePlant41(owner);if(!p)return true;auto*d=GetNativePlantData(p);
  auto t=d->sourceAttack41.timeline;auto events=d->batchShotCount;
  if(!SourcePlantGraph41TimelineValid(profile,t,events,secondTrigger))return false;
  auto view=SourcePlantGraph41View(profile,t);FusionSourceGraph313Parameters input;
  if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
  const auto&g=*profile.graph;const auto state=view.state;const auto&s=g.states[state];
  const FusionSourceGraph313Cursor before{t.loops,t.seconds},outBefore{t.outgoingLoops,t.outgoingSeconds};
  const FusionSourceGraph313Edge*edge=nullptr;FusionSourceGraph313TriggerMask consumed=0;
  if(!SelectFusionSourceGraph313Edge(g,0,view,before,before,input,false,false,edge,consumed))return false;
  if(edge){
   if(!enter(p,t,events,*edge,consumed))return false;continue;
  }
  float boundary=0;if(!NextFusionSourceGraph313Boundary(g,0,view,before,input,boundary))return false;
  float dt=(std::min)(remaining,boundary);const bool blending=t.blending;auto outAfter=outBefore;
  const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));
  if(blending){const auto&old=g.states[view.outgoing];FusionSourceGraph313Cursor marker;FusionSourceGraph313Event event;
   const float oldRate=FusionSourceGraph313Rate(old,FusionSourceGraph313Multiplier(old,input));
   if(oldRate>0&&NextFusionSourceGraph313Marker(old,outBefore,marker,event))
    dt=(std::min)(dt,float((double(marker.loop-outBefore.loop)*old.duration+marker.seconds-outBefore.seconds)/oldRate));
   dt=(std::min)(dt,t.fadeDuration-t.fadeElapsed);
   if(!AdvanceFusionSourceGraph313(old,outBefore,FusionSourceGraph313Multiplier(old,input),dt,outAfter))return false;
   if(oldRate>0&&NextFusionSourceGraph313Marker(old,outBefore,marker,event)&&
      float((double(marker.loop-outBefore.loop)*old.duration+marker.seconds-outBefore.seconds)/oldRate)==dt)outAfter=marker;
  }
  if(!std::isfinite(dt)||dt<0)return false;FusionSourceGraph313Cursor after;
  if(!AdvanceFusionSourceGraph313(s,before,FusionSourceGraph313Multiplier(s,input),dt,after))return false;
  FusionSourceGraph313Cursor marker,exit;FusionSourceGraph313Event event;
  if(rate>0&&NextFusionSourceGraph313Marker(s,before,marker,event)&&
     float((double(marker.loop-before.loop)*s.duration+marker.seconds-before.seconds)/rate)==dt)after=marker;
  if(rate>0&&NextFusionSourceGraph313Exit(g,0,view,before,input,exit)&&
     float((double(exit.loop-before.loop)*s.duration+exit.seconds-before.seconds)/rate)==dt)after=exit;
  t.loops=after.loop;t.seconds=after.seconds;
  if(blending){FusionSourceGraph313View advanced;if(!AdvanceFusionSourceGraph313Fade(g,view,outBefore,outAfter,dt,advanced))return false;
   t.outgoingLoops=outAfter.loop;t.outgoingSeconds=outAfter.seconds;t.fadeElapsed=advanced.fadeElapsed;}
  events=SourcePlantGraph41Reached(s,after.seconds)|(blending?SourcePlantGraph41Reached(g.states[view.outgoing],outAfter.seconds)<<8:0);
  // Fade completion is already consumed when a marker invokes factories. A
  // reentrant state validator must never observe elapsed==duration.
  if(t.blending&&t.fadeElapsed>=t.fadeDuration)SourcePlantGraph41ClearFade(t,events);
  // Time and both event cursors are consumed before reentrant factories/damage.
  d->sourceAttack41.timeline=t;d->batchShotCount=events;
  const auto sameProgress=[&](const NativePlantData&data){const auto&now=data.sourceAttack41.timeline;
   return now.phase==t.phase&&now.loops==t.loops&&now.seconds==t.seconds&&now.blending==t.blending&&
    now.outgoing==t.outgoing&&now.outgoingLoops==t.outgoingLoops&&now.outgoingSeconds==t.outgoingSeconds&&
    now.fadeElapsed==t.fadeElapsed&&now.fadeDuration==t.fadeDuration&&data.batchShotCount==events;
  };
  bool replaced=false;
  const auto emit=[&](uint8_t which,FusionSourceGraph313Cursor a,FusionSourceGraph313Cursor b){
   const auto&source=g.states[which];
   for(uint32_t loop=a.loop;loop<=b.loop;++loop){
    for(unsigned i=0;i<source.markerCount;++i){const auto m=source.markers[i];
     const double at=double(loop)*source.duration+m.seconds;
     if(at<=double(a.loop)*source.duration+a.seconds||at>double(b.loop)*source.duration+b.seconds)continue;
     auto*q=ResolveNativeAttributePlant41(owner);if(!q){replaced=true;return true;}
     if(!callback(q,m.event,m.sourceInt))return false;
     q=ResolveNativeAttributePlant41(owner);if(!q){replaced=true;return true;}
     if(!sameProgress(*GetNativePlantData(q))){replaced=true;return true;}
    }if(loop==UINT32_MAX)break;
   }return true;
  };
  if(blending&&!emit(view.outgoing,outBefore,outAfter))return false;
  if(!replaced&&!emit(state,before,after))return false;
  remaining=(std::max)(0.f,remaining-dt);
  if(!(p=ResolveNativeAttributePlant41(owner)))return true;d=GetNativePlantData(p);
  // An actual callback may replace/reset this controller. Never restore the
  // pre-callback copy over it; continue the unspent delta on the fresh state.
  if(replaced||!sameProgress(*d))continue;
  view=SourcePlantGraph41View(profile,d->sourceAttack41.timeline);
  if(!ReadNativeSourcePlantGraph41Input(p,profile,d->sourceAttack41.timeline,d->animationSpeed,input))return false;
  if(!SelectFusionSourceGraph313Edge(g,0,view,before,after,input,false,false,edge,consumed))return false;
  if(edge){t=d->sourceAttack41.timeline;events=d->batchShotCount;
   if(!enter(p,t,events,*edge,consumed))return false;}
  if(dt==0&&!edge)return false;
 }return remaining<=0;
}
