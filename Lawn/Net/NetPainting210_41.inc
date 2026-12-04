// Included by NetManager.cpp in LawnNet. One acknowledged content registry per
// board epoch; bitmap bytes never repeat in the native snapshot metadata.
std::shared_ptr<LawnFusion::SourcePaintingRegistry210_41> NetManager::AcquirePaintingRegistry21041(uint32_t epoch){
 if(!epoch)return {};if(!mPaintingRegistry21041||mPaintingRegistry21041->epoch!=epoch){mPaintingRegistry21041=std::make_shared<LawnFusion::SourcePaintingRegistry210_41>();mPaintingRegistry21041->epoch=epoch;mPaintingIncoming21041.Clear();}return mPaintingRegistry21041;
}
bool NetManager::SendPaintingImage21041(NetConnection&connection,const SourcePaintImagePacket210_41&source,const std::vector<uint8_t>&bytes){
 if(bytes.empty()||bytes.size()>393216||bytes.size()%6)return false;for(size_t offset=0;offset<bytes.size();offset+=32768){auto p=source;p.kind=SourcePaintImageMessage210_41::Data;p.total=uint32_t(bytes.size());p.offset=uint32_t(offset);const size_t end=(std::min)(bytes.size(),offset+32768);p.bytes.assign(bytes.begin()+offset,bytes.begin()+end);NetBuffer wire;if(!EncodeSourcePaintImagePacket210_41(p,wire)||!connection.SendMessage(NETMSG_FUSION_PAINT_IMAGE,wire))return false;}return true;
}
bool NetManager::UploadPaintingImage21041(uint32_t sequence,uint16_t target,uint32_t token,const LawnFusion::SourcePaintingHash210_41&hash,const std::vector<uint8_t>&encoded,std::string&error){
 auto*b=mApp?mApp->mBoard:nullptr;const auto*c=LawnFusion::GetNativeContext(b);if(!b||!c||!LawnFusion::IsNativeFusionBoard(b)){error="The drawing board is unavailable.";return false;}
 auto registry=AcquirePaintingRegistry21041(c->epoch);if(!LawnFusion::RegisterNativeSourcePaintingBlob210_41(registry,hash,encoded,error))return false;
 if(mMode==MODE_CLIENT){if(!mHostConn||!mHostConn->IsConnected()){error="The host is unavailable.";return false;}SourcePaintImagePacket210_41 p;p.epoch=c->epoch;p.openingSequence=sequence;p.target=target;p.token=token;p.hash=hash;
  if(!SendPaintingImage21041(*mHostConn,p,encoded)){error="The drawing could not be sent. Please retry.";return false;}error.clear();return true;
 }
 if(!LawnFusion::CanReceiveNativeSourcePaintingUpload210_41(b,0,sequence,target,token)){error="The drawing target is no longer available.";return false;}
 LawnFusion::NativeSourcePaintingUploadAck210_41(b,sequence,target,token,hash);error.clear();return true;
}
void NetManager::ReceivePaintingImage21041(NetSession*session,NetBuffer&wire){
 SourcePaintImagePacket210_41 p;if(!DecodeSourcePaintImagePacket210_41(wire,p)||!mApp||mApp->GetContentMode()!=LawnFusion::ContentMode::Fusion)return;
 if(mMode==MODE_HOST){auto*b=mApp->mBoard;const auto*c=LawnFusion::GetNativeContext(b);if(!session||!session->mAssigned||!c||p.epoch!=c->epoch||session->mSlot>=NET_MAX_PLAYERS||!mPlayers[session->mSlot].mActive)return;
  if(p.kind==SourcePaintImageMessage210_41::Ack){if(!p.Canonical()||session->mPaintingEpoch21041!=p.epoch||!session->mPaintingSent21041.contains(p.hash))return;session->mPaintingKnown21041.insert(p.hash);FlushPaintingSnapshot21041(session);return;}
  if(!p.Upload()||mPlayers[session->mSlot].mSpectator||!LawnFusion::CanReceiveNativeSourcePaintingUpload210_41(b,session->mSlot,p.openingSequence,p.target,p.token))return;
  bool complete=false;if(!session->mPaintingIncoming21041.Feed(p,complete)){session->mPaintingIncoming21041.Clear();return;}if(!complete)return;
  auto registry=AcquirePaintingRegistry21041(p.epoch);std::string error;const bool okay=LawnFusion::RegisterNativeSourcePaintingBlob210_41(registry,p.hash,session->mPaintingIncoming21041.encoded,error);session->mPaintingIncoming21041.Clear();if(!okay){NetTrace("Source210 image upload rejected: %s",error.c_str());return;}
  // The uploader verifies its local pixels before uploading, but still sends
  // the canonical content ACK after receiving this complete-upload response.
  if(session->mPaintingEpoch21041!=p.epoch){session->mPaintingEpoch21041=p.epoch;session->mPaintingKnown21041.clear();session->mPaintingSent21041.clear();}
  session->mPaintingSent21041.insert(p.hash);p.kind=SourcePaintImageMessage210_41::Ack;p.total=p.offset=0;p.bytes.clear();NetBuffer ack;if(EncodeSourcePaintImagePacket210_41(p,ack))session->mConn.SendMessage(NETMSG_FUSION_PAINT_IMAGE,ack);return;
 }
 if(mMode!=MODE_CLIENT||!mHostConn)return;
 if(p.kind==SourcePaintImageMessage210_41::Ack){if(!p.Upload())return;auto registry=AcquirePaintingRegistry21041(p.epoch);if(!registry||!registry->images.contains(p.hash))return;
  SourcePaintImagePacket210_41 canonical;canonical.kind=SourcePaintImageMessage210_41::Ack;canonical.epoch=p.epoch;canonical.hash=p.hash;NetBuffer ack;
  if(!EncodeSourcePaintImagePacket210_41(canonical,ack)||!mHostConn->SendMessage(NETMSG_FUSION_PAINT_IMAGE,ack))return;
  LawnFusion::NativeSourcePaintingUploadAck210_41(mApp->mBoard,p.openingSequence,p.target,p.token,p.hash);return;
 }
 if(!p.Canonical())return;auto registry=AcquirePaintingRegistry21041(p.epoch);bool complete=false;if(!mPaintingIncoming21041.Feed(p,complete)){mPaintingIncoming21041.Clear();return;}if(!complete)return;
 std::string error;const bool okay=LawnFusion::RegisterNativeSourcePaintingBlob210_41(registry,p.hash,mPaintingIncoming21041.encoded,error);mPaintingIncoming21041.Clear();if(!okay){NetTrace("Source210 host image rejected: %s",error.c_str());return;}
 p.kind=SourcePaintImageMessage210_41::Ack;p.total=p.offset=0;p.bytes.clear();NetBuffer ack;if(EncodeSourcePaintImagePacket210_41(p,ack))mHostConn->SendMessage(NETMSG_FUSION_PAINT_IMAGE,ack);
}
bool NetManager::SendPaintingSnapshot21041(NetSession*session,const NetBuffer&payload,const std::vector<LawnFusion::SourcePaintingHash210_41>&refs){
 if(!session||!session->mAssigned)return false;const auto*c=mApp?LawnFusion::GetNativeContext(mApp->mBoard):nullptr;if(!c)return session->mConn.SendMessage(NETMSG_SNAPSHOT,payload);
 if(session->mPaintingEpoch21041!=c->epoch){session->mPaintingEpoch21041=c->epoch;session->mPaintingKnown21041.clear();session->mPaintingSent21041.clear();session->mPaintingIncoming21041.Clear();session->mPaintingHeldSnapshot21041.Clear();session->mPaintingHeldRefs21041.clear();session->mPaintingHeldBootstrap21041.Clear();}
 auto registry=AcquirePaintingRegistry21041(c->epoch);bool ready=true;for(const auto&hash:refs){if(session->mPaintingKnown21041.contains(hash))continue;ready=false;if(session->mPaintingSent21041.contains(hash))continue;const auto i=registry->images.find(hash);if(i==registry->images.end())continue;
  SourcePaintImagePacket210_41 p;p.epoch=c->epoch;p.hash=hash;if(SendPaintingImage21041(session->mConn,p,i->second->encoded))session->mPaintingSent21041.insert(hash);
 }
 if(!ready){session->mPaintingHeldSnapshot21041=payload;session->mPaintingHeldRefs21041=refs;return false;}
 session->mPaintingHeldSnapshot21041.Clear();session->mPaintingHeldRefs21041.clear();const bool sent=session->mConn.SendMessage(NETMSG_SNAPSHOT,payload);
 if(sent&&session->mPaintingHeldBootstrap21041.Size()){session->mConn.SendMessage(NETMSG_SPECTATOR_START,session->mPaintingHeldBootstrap21041);session->mPaintingHeldBootstrap21041.Clear();}return sent;
}
void NetManager::FlushPaintingSnapshot21041(NetSession*session){if(!session||!session->mPaintingHeldSnapshot21041.Size())return;for(const auto&hash:session->mPaintingHeldRefs21041)if(!session->mPaintingKnown21041.contains(hash))return;
 const auto payload=session->mPaintingHeldSnapshot21041;const auto refs=session->mPaintingHeldRefs21041;(void)SendPaintingSnapshot21041(session,payload,refs);
}
void NetManager::SendPaintingBootstrap21041(NetSession*session,const NetBuffer&bootstrap){if(!session)return;if(session->mPaintingHeldSnapshot21041.Size())session->mPaintingHeldBootstrap21041=bootstrap;else session->mConn.SendMessage(NETMSG_SPECTATOR_START,bootstrap);}
