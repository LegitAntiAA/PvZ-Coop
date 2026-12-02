// Finite genuine Plant profiles over the existing pure Graph313 mathematics.
// Main cursor remains sourceAttack41.timeline. Optional source layers read
// their own existing actor state; no Zombie/Reanimation cast or wall clock.
bool ReadNativeSourcePlantGraph41State(const Plant*p,const SourcePlantGraph41Profile&profile,SourceAttackTimeline41&t,uint32_t&events)
{if(profile.readState)return profile.readState(p,t,events);const auto*d=GetNativePlantData(p);if(!d)return false;t=d->sourceAttack41.timeline;events=d->batchShotCount;return true;}
bool WriteNativeSourcePlantGraph41State(Plant*p,const SourcePlantGraph41Profile&profile,const SourceAttackTimeline41&t,uint32_t events)
{if(profile.writeState)return profile.writeState(p,t,events);auto*d=GetNativePlantData(p);if(!d)return false;d->sourceAttack41.timeline=t;d->batchShotCount=events;return true;}
namespace {
bool SourcePlantGraph41SameProgress(const SourceAttackTimeline41&a,uint32_t ae,const SourceAttackTimeline41&b,uint32_t be)
{return a.phase==b.phase&&a.loops==b.loops&&a.seconds==b.seconds&&a.blending==b.blending&&
 a.outgoing==b.outgoing&&a.outgoingLoops==b.outgoingLoops&&a.outgoingSeconds==b.outgoingSeconds&&
 a.fadeElapsed==b.fadeElapsed&&a.fadeDuration==b.fadeDuration&&ae==be;}
bool EnterNativeSourcePlantGraphState41(const NativePlant41Key&owner,const SourcePlantGraph41Profile&profile,
 SourceAttackTimeline41 t,uint32_t events,const FusionSourceGraph313Edge&edge,FusionSourceGraph313TriggerMask consumed,
 bool retainSharedTriggers,FusionSourceGraph313TriggerMask&layerConsumed,SourcePlantGraphEventCallback41 callback)
{
 auto*p=ResolveNativeAttributePlant41(owner);if(!p||!callback)return !p;
 const auto current=[&](SourceAttackTimeline41&now,uint32_t&ne){p=ResolveNativeAttributePlant41(owner);return p&&ReadNativeSourcePlantGraph41State(p,profile,now,ne);};
 const auto call=[&](int16_t event){p=ResolveNativeAttributePlant41(owner);return !p||event<0||callback(p,FusionSourceGraph313Event(event),0);};
 // Actual Animator.Play/CrossFade can abandon an existing fade. Consume that
 // outgoing state before its exit callback, then rebind/read fresh canonical flags.
 if(t.blending){const int old=SourcePlantGraph41Index(profile,t.outgoing);if(old<0)return false;
  SourcePlantGraph41ClearFade(t,events);if(!WriteNativeSourcePlantGraph41State(p,profile,t,events)||!call(profile.graph->states[old].exitEvent))return false;
  SourceAttackTimeline41 now;uint32_t ne=0;if(!current(now,ne))return true;
  if(!SourcePlantGraph41SameProgress(now,ne,t,events))return true;t=now;events=ne;
 }
 const int previous=SourcePlantGraph41Index(profile,t.phase);if(previous<0)return false;
 const bool shoot=t.shootQueued,shoot2=t.shoot2Queued;
 if(!SourcePlantGraph41Enter(profile,t,events,edge,consumed))return false;
 if(retainSharedTriggers){t.shootQueued=shoot;t.shoot2Queued=shoot2;}layerConsumed|=consumed;
 const auto&state=profile.graph->states[edge.target];const auto zero=t.seconds==0.f?SourcePlantGraph41Reached(state,0.f):0;
 events=(events&0xff00)|SourcePlantGraph41Reached(state,t.seconds);if(!WriteNativeSourcePlantGraph41State(p,profile,t,events))return false;
 if(!retainSharedTriggers&&profile.consumeParameters&&!profile.consumeParameters(p,consumed))return false;
 const auto still=[&](){SourceAttackTimeline41 now;uint32_t ne=0;return current(now,ne)&&SourcePlantGraph41SameProgress(now,ne,t,events);};
 // Same established ordering as NativeSourceGraph313: immediate old exit,
 // incoming entry, then time-zero animation markers. A fade exits the old
 // state when that fade finishes, while entry belongs to its beginning.
 if(edge.duration==0&&previous!=edge.target){if(!call(profile.graph->states[previous].exitEvent))return false;if(!still())return true;}
 if(state.entryEvent>=0){if(!call(state.entryEvent))return false;if(!still())return true;}
 for(unsigned i=0;i<zero;++i){p=ResolveNativeAttributePlant41(owner);if(!p)return true;
  if(!callback(p,state.markers[i].event,state.markers[i].sourceInt))return false;if(!still())return true;}
 return true;
}
}
bool CrossFadeNativeSourcePlantGraph41(const NativePlant41Key&owner,const SourcePlantGraph41Profile&profile,
 SourceAttackPhase41 target,float duration,SourcePlantGraphEventCallback41 callback)
{
 auto*p=ResolveNativeAttributePlant41(owner);const int index=SourcePlantGraph41Index(profile,target);
 if(!p||p->mNetGhost||!p->mApp||p->mApp->NetIsClient()||!NativeSourcePlantDamage41WorldSupported(owner.board)||
  !callback||index<0||!std::isfinite(duration)||duration<0)return false;
 SourceAttackTimeline41 t;uint32_t events=0;if(!ReadNativeSourcePlantGraph41State(p,profile,t,events))return false;
 if(!SourcePlantGraph41TimelineValid(profile,t,events,t.shoot2Queued))return false;
 const int from=SourcePlantGraph41Index(profile,t.phase);if(from<0)return false;
 if(duration>0){const auto&source=profile.graph->states[from];bool known=profile.externalFade&&profile.externalFade(t.phase,target,duration);
  for(unsigned i=0;i<source.edgeCount;++i)known|=source.edges[i].target==index&&source.edges[i].fixedDuration&&source.edges[i].duration==duration;
  for(unsigned i=0;i<profile.graph->layers[0].anyCount;++i){const auto&e=profile.graph->layers[0].any[i];known|=e.target==index&&e.fixedDuration&&e.duration==duration;}if(!known)return false;}
 FusionSourceGraph313Edge edge{uint8_t(index),duration,0,0,false,true,true,nullptr,0};FusionSourceGraph313TriggerMask consumed=0;
 return EnterNativeSourcePlantGraphState41(owner,profile,t,events,edge,0,false,consumed,callback);
}
bool AdvanceNativeSourcePlantGraphLayer41(const NativePlant41Key&owner,const SourcePlantGraph41Profile&profile,
 float elapsed,bool secondTrigger,SourcePlantGraphEventCallback41 callback,
 const FusionSourceGraph313Parameters*triggerSnapshot,FusionSourceGraph313TriggerMask&layerConsumed)
{
 if(!callback||!std::isfinite(elapsed)||elapsed<0||elapsed>1)return false;
 const auto enter=[&](Plant*,SourceAttackTimeline41 t,uint32_t events,const FusionSourceGraph313Edge&edge,FusionSourceGraph313TriggerMask consumed){
  return EnterNativeSourcePlantGraphState41(owner,profile,t,events,edge,consumed,triggerSnapshot!=nullptr,layerConsumed,callback);
 };
 float remaining=elapsed;
 for(unsigned split=0;remaining>0&&split<128;++split){
  auto*p=ResolveNativeAttributePlant41(owner);if(!p)return true;auto*d=GetNativePlantData(p);
  SourceAttackTimeline41 t;uint32_t events=0;if(!ReadNativeSourcePlantGraph41State(p,profile,t,events))return false;
  if(!SourcePlantGraph41TimelineValid(profile,t,events,secondTrigger))return false;
  auto view=SourcePlantGraph41View(profile,t);FusionSourceGraph313Parameters input;
  if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
  if(triggerSnapshot){input.triggers=triggerSnapshot->triggers&~layerConsumed;input.shooting=triggerSnapshot->shooting;}
  const auto&g=*profile.graph;const auto state=view.state;const auto&s=g.states[state];
  const auto rootBefore=t;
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
  const auto rootAfter=t;
  const int16_t completedExit=t.blending&&t.fadeElapsed>=t.fadeDuration?g.states[view.outgoing].exitEvent:-1;
  if(t.blending&&t.fadeElapsed>=t.fadeDuration)SourcePlantGraph41ClearFade(t,events);
  // Time and both event cursors are consumed before reentrant factories/damage.
  if(!WriteNativeSourcePlantGraph41State(p,profile,t,events))return false;
  if(profile.applyRootMotion){if(!profile.applyRootMotion(p,rootBefore,rootAfter,dt))return false;p=ResolveNativeAttributePlant41(owner);if(!p)return true;}
  const auto sameProgress=[&](const Plant*q){SourceAttackTimeline41 now;uint32_t nowEvents=0;
   if(!ReadNativeSourcePlantGraph41State(q,profile,now,nowEvents))return false;
   return now.phase==t.phase&&now.loops==t.loops&&now.seconds==t.seconds&&now.blending==t.blending&&
    now.outgoing==t.outgoing&&now.outgoingLoops==t.outgoingLoops&&now.outgoingSeconds==t.outgoingSeconds&&
    now.fadeElapsed==t.fadeElapsed&&now.fadeDuration==t.fadeDuration&&nowEvents==events;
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
     if(!sameProgress(q)){replaced=true;return true;}
    }if(loop==UINT32_MAX)break;
   }return true;
  };
  if(blending&&!emit(view.outgoing,outBefore,outAfter))return false;
  if(!replaced&&!emit(state,before,after))return false;
  // The completed fade was consumed before markers could reenter. Its exit
  // remains due even if a marker starts another state; never target another owner.
  if(completedExit>=0){auto*q=ResolveNativeAttributePlant41(owner);if(!q)return true;
   if(!callback(q,FusionSourceGraph313Event(completedExit),0))return false;
   q=ResolveNativeAttributePlant41(owner);if(!q)return true;if(!sameProgress(q))replaced=true;}
  remaining=(std::max)(0.f,remaining-dt);
  if(!(p=ResolveNativeAttributePlant41(owner)))return true;d=GetNativePlantData(p);
  // An actual callback may replace/reset this controller. Never restore the
  // pre-callback copy over it; continue the unspent delta on the fresh state.
  if(replaced||!sameProgress(p))continue;
  if(!ReadNativeSourcePlantGraph41State(p,profile,t,events))return false;
  view=SourcePlantGraph41View(profile,t);
  if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
  if(triggerSnapshot){input.triggers=triggerSnapshot->triggers&~layerConsumed;input.shooting=triggerSnapshot->shooting;}
  if(!SelectFusionSourceGraph313Edge(g,0,view,before,after,input,false,false,edge,consumed))return false;
  if(edge){if(!ReadNativeSourcePlantGraph41State(p,profile,t,events))return false;
   if(!enter(p,t,events,*edge,consumed))return false;}
  if(dt==0&&!edge)return false;
 }return remaining<=0;
}

bool AdvanceNativeSourcePlantGraph41(const NativePlant41Key&owner,const SourcePlantGraph41Profile&profile,
 float elapsed,bool secondTrigger,SourcePlantGraphEventCallback41 callback)
{FusionSourceGraph313TriggerMask consumed=0;return AdvanceNativeSourcePlantGraphLayer41(owner,profile,elapsed,secondTrigger,callback,nullptr,consumed);}
bool AdvanceNativeSourcePlantGraphs41(const NativePlant41Key&owner,const SourcePlantGraph41Profile*const*profiles,
 unsigned count,float elapsed,const bool*secondTriggers,SourcePlantGraphEventCallback41 callback)
{
 if(!profiles||!secondTriggers||!count||count>3)return false;
 FusionSourceGraph313Parameters snapshots[3];FusionSourceGraph313TriggerMask consumed[3]={};
 for(unsigned i=0;i<count;++i){auto*p=ResolveNativeAttributePlant41(owner);if(!p)return true;SourceAttackTimeline41 t;uint32_t events=0;
  if(!profiles[i]||!ReadNativeSourcePlantGraph41State(p,*profiles[i],t,events)||
     !ReadNativeSourcePlantGraph41Input(p,*profiles[i],t,GetNativePlantData(p)->animationSpeed,snapshots[i]))return false;}
 for(unsigned i=0;i<count;++i){if(!AdvanceNativeSourcePlantGraphLayer41(owner,*profiles[i],elapsed,secondTriggers[i],callback,&snapshots[i],consumed[i]))return false;}
 // Shared source triggers are consumed once after the complete Animator step.
 FusionSourceGraph313TriggerMask all=0;for(unsigned i=0;i<count;++i)all|=consumed[i];
 auto*p=ResolveNativeAttributePlant41(owner);if(!p)return true;
 auto&main=GetNativePlantData(p)->sourceAttack41.timeline;
 for(unsigned i=0;i<count;++i){
  if(!profiles[i]->shootIsBool&&(all&FusionSourceGraph313Trigger(profiles[i]->primaryParameter)))main.shootQueued=false;
  if(all&FusionSourceGraph313Trigger(profiles[i]->secondaryParameter))main.shoot2Queued=false;
  if(profiles[i]->consumeParameters&&!profiles[i]->consumeParameters(p,all))return false;}
 return true;
}
