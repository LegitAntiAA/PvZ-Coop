#include "NetCommon.h"
#include "NetTraceLog.h"
#include "../Fusion/FusionCampaign272Rules.h"
#include "../../ConstEnums.h"

#include <cmath>
#include <cstdarg>
#include <cstdlib>
#include <cctype>
#include <cstdio>
#include <ctime>
#include <direct.h>
#include <filesystem>
#include <functional>
#include <mutex>
#include <process.h>
#include <thread>
#include <windows.h>

const uint32_t LawnNet::NET_PROTOCOL_VERSION = 89; // Source4.1 shared current attack, effects and expanded actor cohort.

bool LawnNet::NetNormalizeUtf8(const std::string& theInput, size_t theMaxBytes,
	size_t theMaxCodePoints, bool theAllowSpaces, std::string& theOutput, bool theTrim)
{
	theOutput.clear();
	size_t aBegin = 0;
	size_t anEnd = theInput.size();
	while (theTrim && aBegin < anEnd && (theInput[aBegin] == ' ' || theInput[aBegin] == '\t'))
		++aBegin;
	while (theTrim && anEnd > aBegin && (theInput[anEnd - 1] == ' ' || theInput[anEnd - 1] == '\t'))
		--anEnd;

	size_t aCodePointCount = 0;
	for (size_t anOffset = aBegin; anOffset < anEnd;)
	{
		const unsigned char aLead = (unsigned char)theInput[anOffset];
		size_t aLength = 0;
		uint32_t aCodePoint = 0;
		if (aLead < 0x80) { aLength = 1; aCodePoint = aLead; }
		else if (aLead >= 0xC2 && aLead <= 0xDF) { aLength = 2; aCodePoint = aLead & 0x1F; }
		else if (aLead >= 0xE0 && aLead <= 0xEF) { aLength = 3; aCodePoint = aLead & 0x0F; }
		else if (aLead >= 0xF0 && aLead <= 0xF4) { aLength = 4; aCodePoint = aLead & 0x07; }
		else return false;
		if (anOffset + aLength > anEnd)
			return false;
		for (size_t i = 1; i < aLength; ++i)
		{
			const unsigned char aContinuation = (unsigned char)theInput[anOffset + i];
			if ((aContinuation & 0xC0) != 0x80)
				return false;
			aCodePoint = (aCodePoint << 6) | (aContinuation & 0x3F);
		}
		if ((aLength == 2 && aCodePoint < 0x80) ||
			(aLength == 3 && aCodePoint < 0x800) ||
			(aLength == 4 && aCodePoint < 0x10000) ||
			(aCodePoint >= 0xD800 && aCodePoint <= 0xDFFF) || aCodePoint > 0x10FFFF)
			return false;
		if (aCodePoint < 0x20 || (aCodePoint >= 0x7F && aCodePoint <= 0x9F) ||
			(aCodePoint >= 0x202A && aCodePoint <= 0x202E) ||
			(aCodePoint >= 0x2066 && aCodePoint <= 0x2069) || aCodePoint == 0xFEFF)
			return false;
		if (!theAllowSpaces && aCodePoint == ' ')
			return false;
		if (aCodePointCount >= theMaxCodePoints || theOutput.size() + aLength > theMaxBytes)
			break;
		theOutput.append(theInput, anOffset, aLength);
		++aCodePointCount;
		anOffset += aLength;
	}
	return !theOutput.empty();
}

namespace LawnNet
{
namespace
{
bool NetValidWireNick(const std::string& theNick, bool theAllowEmpty)
{
	if (theAllowEmpty && theNick.empty()) return true;
	std::string aNormalized;
	return theNick.size() <= NET_MAX_NICK_BYTES &&
		NetNormalizeUtf8(theNick, NET_MAX_NICK_BYTES, NET_MAX_NICK_CHARS, true, aNormalized) &&
		aNormalized == theNick;
}

bool NetReadWireNick(NetBuffer& theBuffer, std::string& theNick, bool theAllowEmpty)
{
	const size_t aStart = theBuffer.mReadPos;
	char aNick[256] = {};
	if (!theBuffer.ReadString(aNick, sizeof(aNick)) ||
		theBuffer.mReadPos - aStart != strlen(aNick) + 1 ||
		!NetValidWireNick(aNick, theAllowEmpty))
		return false;
	theNick = aNick;
	return true;
}

bool NetValidLobbyPlayer(const NetPlayerInfo& thePlayer, int theSlot)
{
	return thePlayer.mSlot == theSlot && thePlayer.mReady <= 1 &&
		thePlayer.mTeam <= NETTEAM_ZOMBIES &&
		NetValidWireNick(thePlayer.mNick, !thePlayer.mActive);
}

bool NetValidStartGame(const NetStartGameState& theState, int theGameModeCount,
	int theTowerDefenseMode)
{
	if (!LawnFusion::FusionAdventureSessionValid273(theState.mSourceAdventure)) return false;
	if (theState.mSourceAdventure.enabled)
	{
		const auto& source=theState.mSourceAdventure;
		LawnFusion::FusionSourceNativeProjection272 projection;
		if (theState.mContentMode!=LawnFusion::ContentMode::Fusion ||
			theState.mGameMode!=uint8_t(GameMode::GAMEMODE_ADVENTURE) ||
			!LawnFusion::TryProjectFusionSourceAdventure272(source.run.level,projection) ||
			theState.mLevel!=projection.layoutLevel || source.run.over || source.wave ||
			source.hugeWarning || source.schedulerFailed) return false;
	}
	if (!LawnFusion::IsValidContentMode(theState.mContentMode) ||
		(theState.mContentMode == LawnFusion::ContentMode::Fusion ? !theState.mContentEpoch : theState.mContentEpoch != 0) ||
		theGameModeCount <= 0 || theState.mGameMode >= theGameModeCount ||
		theState.mPlayerCount < 1 || theState.mPlayerCount > NET_MAX_PLAYERS ||
		theState.mTDPath.size() > 254 || (theState.mTDPath.size() & 1U))
		return false;
	// Path row bytes have their own native representation (row * 2). Board's
	// existing validator checks geometry; this codec validates its frame shape.
	return theState.mGameMode == theTowerDefenseMode ?
		theState.mTDPath.size() >= 4 : theState.mTDPath.empty();
}
}

bool NetEncodeWelcomeState(const NetWelcomeState& theState, NetBuffer& theBuffer)
{
	if (theState.mSlot == 0 || theState.mSlot >= NET_MAX_PLAYERS ||
		!NetValidWireNick(theState.mHostNick, false) ||
		!LawnFusion::IsValidContentMode(theState.mContentMode))
		return false;
	NetBuffer aCandidate;
	aCandidate.WriteU8(theState.mSlot);
	aCandidate.WriteString(theState.mHostNick.c_str());
	LawnFusion::EncodeContentMode(aCandidate, theState.mContentMode);
	theBuffer.WriteBytes(aCandidate.Data(), aCandidate.Size());
	return true;
}

bool NetDecodeWelcomeState(NetBuffer& theBuffer, NetWelcomeState& theState)
{
	NetBuffer aCandidate = theBuffer;
	NetWelcomeState aState;
	if (!aCandidate.ReadU8(&aState.mSlot) || aState.mSlot == 0 || aState.mSlot >= NET_MAX_PLAYERS ||
		!NetReadWireNick(aCandidate, aState.mHostNick, false) ||
		!LawnFusion::DecodeContentMode(aCandidate, aState.mContentMode) || aCandidate.Remaining())
		return false;
	theState = aState;
	theBuffer.mReadPos = aCandidate.mReadPos;
	return true;
}

bool NetEncodeLobbyState(const NetLobbyState& theState, NetBuffer& theBuffer)
{
	if (theState.mDifficulty < 1 || theState.mDifficulty > 10 ||
		!LawnFusion::IsValidContentMode(theState.mContentMode)) return false;
	for (int i = 0; i < NET_MAX_PLAYERS; ++i)
		if (!NetValidLobbyPlayer(theState.mPlayers[i], i)) return false;
	NetBuffer aCandidate;
	for (const NetPlayerInfo& aPlayer : theState.mPlayers)
	{
		aCandidate.WriteU8(aPlayer.mActive ? 1 : 0);
		aCandidate.WriteU8(aPlayer.mSlot);
		aCandidate.WriteString(aPlayer.mNick);
		aCandidate.WriteU16(aPlayer.mPing);
		aCandidate.WriteU8(aPlayer.mTeam);
		aCandidate.WriteU8(aPlayer.mReady);
		aCandidate.WriteU8(aPlayer.mSpectator ? 1 : 0);
	}
	aCandidate.WriteU8(theState.mDifficulty);
	LawnFusion::EncodeContentMode(aCandidate, theState.mContentMode);
	theBuffer.WriteBytes(aCandidate.Data(), aCandidate.Size());
	return true;
}

bool NetDecodeLobbyState(NetBuffer& theBuffer, NetLobbyState& theState)
{
	NetBuffer aCandidate = theBuffer;
	NetLobbyState aState;
	for (int i = 0; i < NET_MAX_PLAYERS; ++i)
	{
		NetPlayerInfo& aPlayer = aState.mPlayers[i];
		uint8_t anActive = 0, aSpectator = 0;
		std::string aNick;
		if (!aCandidate.ReadU8(&anActive) || anActive > 1 ||
			!aCandidate.ReadU8(&aPlayer.mSlot) ||
			!NetReadWireNick(aCandidate, aNick, anActive == 0) ||
			!aCandidate.ReadU16(&aPlayer.mPing) || !aCandidate.ReadU8(&aPlayer.mTeam) ||
			!aCandidate.ReadU8(&aPlayer.mReady) || !aCandidate.ReadU8(&aSpectator) || aSpectator > 1)
			return false;
		aPlayer.mActive = anActive != 0;
		aPlayer.mSpectator = aSpectator != 0;
		strcpy_s(aPlayer.mNick, aNick.c_str());
		if (!NetValidLobbyPlayer(aPlayer, i)) return false;
	}
	if (!aCandidate.ReadU8(&aState.mDifficulty) || aState.mDifficulty < 1 || aState.mDifficulty > 10 ||
		!LawnFusion::DecodeContentMode(aCandidate, aState.mContentMode) || aCandidate.Remaining())
		return false;
	theState = aState;
	theBuffer.mReadPos = aCandidate.mReadPos;
	return true;
}

bool NetEncodeStartGame(const NetStartGameState& theState, NetBuffer& theBuffer,
	int theGameModeCount, int theTowerDefenseMode)
{
	if (!NetValidStartGame(theState, theGameModeCount, theTowerDefenseMode)) return false;
	NetBuffer aCandidate;
	LawnFusion::EncodeContentMode(aCandidate, theState.mContentMode);
	aCandidate.WriteU8(theState.mGameMode);
	aCandidate.WriteI32(theState.mLevel);
	aCandidate.WriteU8(theState.mPlayerCount);
	aCandidate.WriteU32(theState.mBoardSeed);
	aCandidate.WriteU8(static_cast<uint8_t>(theState.mTDPath.size()));
	for (uint8_t aCell : theState.mTDPath) aCandidate.WriteU8(aCell);
	if (theState.mContentMode == LawnFusion::ContentMode::Fusion)
	{
		aCandidate.WriteU32(theState.mContentEpoch);
		if (!LawnFusion::EncodeFusionAdventureSession273(theState.mSourceAdventure,aCandidate)) return false;
	}
	theBuffer.WriteBytes(aCandidate.Data(), aCandidate.Size());
	return true;
}

bool NetDecodeStartGame(NetBuffer& theBuffer, NetStartGameState& theState,
	int theGameModeCount, int theTowerDefenseMode)
{
	NetBuffer aCandidate = theBuffer;
	NetStartGameState aState;
	uint8_t aPathLength = 0;
	if (!LawnFusion::DecodeContentMode(aCandidate, aState.mContentMode) ||
		!aCandidate.ReadU8(&aState.mGameMode) || !aCandidate.ReadI32(&aState.mLevel) ||
		!aCandidate.ReadU8(&aState.mPlayerCount) || !aCandidate.ReadU32(&aState.mBoardSeed) ||
		!aCandidate.ReadU8(&aPathLength) || aCandidate.Remaining() < aPathLength +
			(aState.mContentMode == LawnFusion::ContentMode::Fusion ? 5U : 0U))
		return false;
	aState.mTDPath.resize(aPathLength);
	if (aPathLength && !aCandidate.ReadBytes(aState.mTDPath.data(), aPathLength)) return false;
	if (aState.mContentMode == LawnFusion::ContentMode::Fusion &&
		(!aCandidate.ReadU32(&aState.mContentEpoch) || !aState.mContentEpoch ||
		 !LawnFusion::DecodeFusionAdventureSession273(aCandidate,aState.mSourceAdventure))) return false;
	if (aCandidate.Remaining()) return false;
	if (!NetValidStartGame(aState, theGameModeCount, theTowerDefenseMode)) return false;
	theState = aState;
	theBuffer.mReadPos = aCandidate.mReadPos;
	return true;
}

bool NetSpectatorMaySend(uint8_t theMessageType)
{
	switch (theMessageType)
	{
	case NETMSG_PING: case NETMSG_PONG: case NETMSG_CHAT_SEND: case NETMSG_CURSOR:
	case NETMSG_ANNOTATION: case NETMSG_STATS: case NETMSG_ZOMBATAR: case NETMSG_KICK_ACK:
		return true;
	default:
		return false;
	}
}

int NetStrokeAlpha(uint32_t theAgeSinceEnd, int thePointIndex, int thePointCount)
{
	if (theAgeSinceEnd <= 8000U) return 255;
	const int delay = thePointCount > 1 ? 1000 * (thePointCount - 1 - thePointIndex) / (thePointCount - 1) : 0;
	const int fade = (int)(theAgeSinceEnd - 8000U) - delay;
	return fade <= 0 ? 255 : fade >= 1000 ? 0 : 255 - fade * 255 / 1000;
}

bool NetComputeSeedQuotas(int theBankCount, int theFixedHostCount,
	const bool theEligible[NET_MAX_PLAYERS], int theQuotas[NET_MAX_PLAYERS])
{
	if (!theEligible || !theQuotas || theBankCount < 0 || theBankCount > 64 ||
		theFixedHostCount < 0 || theFixedHostCount > theBankCount ||
		(theFixedHostCount && !theEligible[0])) return false;
	for (int i = 0; i < NET_MAX_PLAYERS; ++i) theQuotas[i] = 0;
	theQuotas[0] = theFixedHostCount;
	for (int n = theFixedHostCount; n < theBankCount; ++n)
	{
		int aLeast = -1;
		for (int i = 0; i < NET_MAX_PLAYERS; ++i)
			if (theEligible[i] && (aLeast < 0 || theQuotas[i] < theQuotas[aLeast])) aLeast = i;
		if (aLeast < 0) return false;
		++theQuotas[aLeast];
	}
	return true;
}

namespace
{
LawnNet::TraceDetail::Log gNetTrace;
std::filesystem::path gNetConfigPath;
std::string gNetLogDirectory("coop_logs");

const std::filesystem::path& NetConfigFilePath()
{
	if (gNetConfigPath.empty())
	{
		wchar_t aModulePath[32768] = {};
		const DWORD aLength = GetModuleFileNameW(nullptr, aModulePath, 32768);
		if (aLength && aLength < 32768)
			gNetConfigPath = std::filesystem::path(aModulePath).parent_path() / L"coop.ini";
		else
			gNetConfigPath = std::filesystem::absolute(L"coop.ini");
	}
	return gNetConfigPath;
}

}

void NetTraceOpen(const char* theRole)
{
    const char* verbose=std::getenv("PVZ_COOP_LOG_VERBOSE");
    const char* run=std::getenv("PVZ_COOP_SMOKE_RUN_ID");
    const char* perf=std::getenv("PVZ_COOP_SMOKE_FUSION_PERF377");
    const bool full=(verbose&&std::strcmp(verbose,"1")==0)||(run&&*run)||
        (perf&&std::strcmp(perf,"1")==0)||wcsstr(GetCommandLineW(),L"-coop-smoke-manifest=")||
        GetPrivateProfileIntW(L"logging",L"verbose",0,NetConfigFilePath().c_str())==1;
    gNetTrace.Open(std::filesystem::u8path(gNetLogDirectory),theRole,full,NET_PROTOCOL_VERSION);
}

void NetTraceClose(){gNetTrace.Close();}

void NetTrace(const char* theFormat, ...)
{
    va_list args;va_start(args,theFormat);gNetTrace.Write(theFormat,args);va_end(args);
}

const char* NetMessageName(uint8_t theMsgType)
{
	switch (theMsgType)
	{
	case NETMSG_PING: return "PING"; case NETMSG_PONG: return "PONG";
	case NETMSG_HELLO: return "HELLO"; case NETMSG_WELCOME: return "WELCOME";
	case NETMSG_LOBBY_FULL: return "LOBBY_FULL"; case NETMSG_VERSION_MISMATCH: return "VERSION_MISMATCH";
	case NETMSG_LOBBY_STATE: return "LOBBY_STATE"; case NETMSG_TEAM_SELECT: return "TEAM_SELECT";
	case NETMSG_START_GAME: return "START_GAME"; case NETMSG_SCENE_CMD: return "SCENE_CMD";
	case NETMSG_BACK_TO_MENU: return "BACK_TO_MENU"; case NETMSG_START_PLAYING: return "START_PLAYING";
	case NETMSG_INTRO_STATE: return "INTRO_STATE"; case NETMSG_DAVE_STATE: return "DAVE_STATE";
	case NETMSG_SNAPSHOT: return "SNAPSHOT";
	case NETMSG_BOARD_EVENT: return "BOARD_EVENT"; case NETMSG_INPUT_MOUSE: return "INPUT_MOUSE";
	case NETMSG_INPUT_KEY: return "INPUT_KEY"; case NETMSG_CURSOR: return "CURSOR";
	case NETMSG_PAUSE: return "PAUSE"; case NETMSG_PAUSE_REQ: return "PAUSE_REQ";
	case NETMSG_INPUT_EPOCH: return "INPUT_EPOCH";
	case NETMSG_CHAT_SEND: return "CHAT_SEND"; case NETMSG_CHAT_BROADCAST: return "CHAT_BROADCAST";
	case NETMSG_READY: return "READY"; case NETMSG_KICKED: return "KICKED";
	case NETMSG_KICK_ACK: return "KICK_ACK"; case NETMSG_ZOMBATAR: return "ZOMBATAR";
	case NETMSG_ANNOTATION: return "ANNOTATION"; case NETMSG_SPECTATOR_START: return "SPECTATOR_START";
	case NETMSG_CHOOSER_OPEN: return "CHOOSER_OPEN"; case NETMSG_SEED_PICK: return "SEED_PICK";
	case NETMSG_SEED_UNPICK: return "SEED_UNPICK"; case NETMSG_CHOOSER_STATE: return "CHOOSER_STATE";
	case NETMSG_CHOOSER_START: return "CHOOSER_START"; case NETMSG_PROFILE_SYNC: return "PROFILE_SYNC";
	case NETMSG_CHOOSER_MYSTERY: return "CHOOSER_MYSTERY";
	case NETMSG_STORE_ACTION: return "STORE_ACTION"; case NETMSG_STORE_SYNC: return "STORE_SYNC";
	case NETMSG_STATS: return "STATS"; case NETMSG_RATE: return "RATE";
	case NETMSG_DEBUG_TEXT: return "DEBUG_TEXT"; default: return "UNKNOWN";
	}
}

int NetApproachPresentationInt(int theCurrent, int theTarget)
{
	const int64_t aDelta = (int64_t)theTarget - (int64_t)theCurrent;
	if (aDelta >= -1 && aDelta <= 1)
		return theTarget;

	int64_t aStep = aDelta * 35 / 100;
	if (aStep == 0)
		aStep = aDelta > 0 ? 1 : -1;

	const int64_t aNext = (int64_t)theCurrent + aStep;
	if ((aDelta > 0 && aNext > theTarget) || (aDelta < 0 && aNext < theTarget))
		return theTarget;
	return (int)aNext;
}

bool NetZombieAnimStateFitsFrames(const NetZombieAnimState& theState, uint32_t theTotalFrames)
{
	if (!theState.mPresent)
		return true;
	if (theState.mFrameCount == 0 || theTotalFrames == 0)
		return false;
	const uint32_t anEndFrame = (uint32_t)theState.mFrameStart + (uint32_t)theState.mFrameCount;
	return anEndFrame <= theTotalFrames;
}

bool NetEncodeZombieAnimState(const NetZombieAnimState& theState, NetBuffer& theBuffer)
{
	NetBuffer aWire;
	if (!theState.mPresent)
	{
		// Keep absence canonical.  This makes stale/corrupt payloads observable
		// instead of silently interpreting their unused bytes later.
		aWire.WriteU16(0);
		aWire.WriteU16(0);
		aWire.WriteU16(0);
		aWire.WriteI16(0);
		aWire.WriteU8(0);
		aWire.WriteU8(0);
		aWire.WriteU8(0);
		theBuffer.WriteBytes(aWire.Data(), aWire.Size());
		return true;
	}

	const uint32_t anEndFrame = (uint32_t)theState.mFrameStart + (uint32_t)theState.mFrameCount;
	if (theState.mFrameCount == 0 || anEndFrame > 65536U ||
		!std::isfinite(theState.mAnimTime) || !std::isfinite(theState.mAnimRate) ||
		theState.mLoopType > 5)
		return false;

	float anAnimTime = theState.mAnimTime;
	if (anAnimTime < 0.0f) anAnimTime = 0.0f;
	if (anAnimTime > 1.0f) anAnimTime = 1.0f;
	const uint16_t anAnimTimeQ = (uint16_t)(anAnimTime * 65535.0f + 0.5f);

	float anAnimRate = theState.mAnimRate;
	if (anAnimRate < -1024.0f) anAnimRate = -1024.0f;
	const float aMaxRate = 32767.0f / 32.0f;
	if (anAnimRate > aMaxRate) anAnimRate = aMaxRate;
	int anAnimRateQ32 = (int)(anAnimRate * 32.0f + (anAnimRate >= 0.0f ? 0.5f : -0.5f));
	if (anAnimRateQ32 < -32768) anAnimRateQ32 = -32768;
	if (anAnimRateQ32 > 32767) anAnimRateQ32 = 32767;

	aWire.WriteU16(theState.mFrameStart);
	aWire.WriteU16(theState.mFrameCount);
	aWire.WriteU16(anAnimTimeQ);
	aWire.WriteI16((int16_t)anAnimRateQ32);
	aWire.WriteU8(theState.mLoopType);
	aWire.WriteU8(theState.mLoopCount);
	aWire.WriteU8((uint8_t)(NET_ZOMBIE_ANIM_PRESENT |
		(theState.mDead ? NET_ZOMBIE_ANIM_DEAD : 0)));
	if (aWire.Size() != NET_ZOMBIE_ANIM_WIRE_BYTES)
		return false;
	theBuffer.WriteBytes(aWire.Data(), aWire.Size());
	return true;
}

bool NetDecodeZombieAnimState(NetBuffer& theBuffer, NetZombieAnimState& theState)
{
	// Decode into locals and roll the cursor back on failure. Copying the whole
	// snapshot buffer for every zombie would make this section quadratic.
	const size_t aStartReadPos = theBuffer.mReadPos;
	if (theBuffer.Remaining() < NET_ZOMBIE_ANIM_WIRE_BYTES)
		return false;

	const uint16_t aFrameStart = theBuffer.ReadU16Or();
	const uint16_t aFrameCount = theBuffer.ReadU16Or();
	const uint16_t anAnimTimeQ = theBuffer.ReadU16Or();
	const int16_t anAnimRateQ = theBuffer.ReadI16Or();
	const uint8_t aLoopType = theBuffer.ReadU8Or();
	const uint8_t aLoopCount = theBuffer.ReadU8Or();
	const uint8_t aFlags = theBuffer.ReadU8Or();
	if ((aFlags & ~(NET_ZOMBIE_ANIM_PRESENT | NET_ZOMBIE_ANIM_DEAD)) != 0)
	{
		theBuffer.mReadPos = aStartReadPos;
		return false;
	}

	const bool aPresent = (aFlags & NET_ZOMBIE_ANIM_PRESENT) != 0;
	const bool aDead = (aFlags & NET_ZOMBIE_ANIM_DEAD) != 0;
	if (!aPresent)
	{
		if (aDead || aFrameStart != 0 || aFrameCount != 0 || anAnimTimeQ != 0 ||
			anAnimRateQ != 0 || aLoopType != 0 || aLoopCount != 0)
		{
			theBuffer.mReadPos = aStartReadPos;
			return false;
		}
	}
	else
	{
		const uint32_t anEndFrame = (uint32_t)aFrameStart + (uint32_t)aFrameCount;
		if (aFrameCount == 0 || anEndFrame > 65536U || aLoopType > 5)
		{
			theBuffer.mReadPos = aStartReadPos;
			return false;
		}
	}

	NetZombieAnimState aDecoded;
	aDecoded.mPresent = aPresent;
	aDecoded.mDead = aDead;
	aDecoded.mFrameStart = aFrameStart;
	aDecoded.mFrameCount = aFrameCount;
	aDecoded.mAnimTime = anAnimTimeQ / 65535.0f;
	aDecoded.mAnimRate = anAnimRateQ / 32.0f;
	aDecoded.mLoopType = aLoopType;
	aDecoded.mLoopCount = aLoopCount;
	theState = aDecoded;
	return true;
}

namespace
{
bool NetMowerSnapshotStateIsBounded(const NetMowerSnapshotState& theState)
{
	return theState.mId != 0 &&
		theState.mRow < NET_MOWER_ROW_COUNT &&
		theState.mState <= NET_MOWER_STATE_MAX &&
		theState.mType <= NET_MOWER_TYPE_MAX &&
		std::isfinite(theState.mPosX) &&
		std::isfinite(theState.mPosY) &&
		theState.mPosX >= NET_MOWER_POSITION_MIN &&
		theState.mPosX <= NET_MOWER_POSITION_MAX &&
		theState.mPosY >= NET_MOWER_POSITION_MIN &&
		theState.mPosY <= NET_MOWER_POSITION_MAX &&
		theState.mRenderOrder >= 0 &&
		theState.mRenderOrder <= NET_MOWER_RENDER_ORDER_MAX &&
		std::isfinite(theState.mAltitude) &&
		theState.mAltitude >= NET_MOWER_ALTITUDE_MIN &&
		theState.mAltitude <= NET_MOWER_ALTITUDE_MAX &&
		theState.mHeight <= NET_MOWER_HEIGHT_MAX;
}

int16_t NetQuantizeMowerPosition(float thePosition)
{
	const float aScaled = thePosition * 4.0f;
	const int aRounded = (int)(aScaled + (aScaled >= 0.0f ? 0.5f : -0.5f));
	return (int16_t)aRounded;
}
}

bool NetEncodeMowerSnapshotState(const NetMowerSnapshotState& theState,
	NetBuffer& theBuffer)
{
	if (!NetMowerSnapshotStateIsBounded(theState))
		return false;

	NetBuffer aWire;
	aWire.WriteU16(theState.mId);
	aWire.WriteU8(theState.mRow);
	aWire.WriteU8(theState.mState);
	aWire.WriteU8(theState.mType);
	aWire.WriteU8(theState.mVisible ? 1 : 0);
	aWire.WriteI16(NetQuantizeMowerPosition(theState.mPosX));
	aWire.WriteI16(NetQuantizeMowerPosition(theState.mPosY));
	aWire.WriteI32(theState.mRenderOrder);
	aWire.WriteF32(theState.mAltitude);
	aWire.WriteU8(theState.mHeight);
	if (!NetEncodeZombieAnimState(theState.mReanim, aWire) ||
		aWire.Size() != NET_MOWER_WIRE_BYTES)
		return false;

	theBuffer.WriteBytes(aWire.Data(), aWire.Size());
	return true;
}

bool NetDecodeMowerSnapshotState(NetBuffer& theBuffer,
	NetMowerSnapshotState& theState)
{
	const size_t aStartReadPos = theBuffer.mReadPos;
	if (theBuffer.Remaining() < NET_MOWER_WIRE_BYTES)
		return false;

	NetMowerSnapshotState aDecoded;
	aDecoded.mId = theBuffer.ReadU16Or();
	aDecoded.mRow = theBuffer.ReadU8Or();
	aDecoded.mState = theBuffer.ReadU8Or();
	aDecoded.mType = theBuffer.ReadU8Or();
	const uint8_t aVisible = theBuffer.ReadU8Or();
	aDecoded.mVisible = aVisible != 0;
	aDecoded.mPosX = theBuffer.ReadI16Or() / 4.0f;
	aDecoded.mPosY = theBuffer.ReadI16Or() / 4.0f;
	aDecoded.mRenderOrder = theBuffer.ReadI32Or();
	aDecoded.mAltitude = theBuffer.ReadF32Or();
	aDecoded.mHeight = theBuffer.ReadU8Or();
	if (aVisible > 1 || !NetDecodeZombieAnimState(theBuffer, aDecoded.mReanim) ||
		!NetMowerSnapshotStateIsBounded(aDecoded))
	{
		theBuffer.mReadPos = aStartReadPos;
		return false;
	}

	theState = aDecoded;
	return true;
}

bool NetDecodeMowerSnapshotSection(NetBuffer& theBuffer,
	std::vector<NetMowerSnapshotState>& theStates)
{
	const size_t aStartReadPos = theBuffer.mReadPos;
	if (theBuffer.Remaining() < sizeof(uint16_t))
		return false;

	const uint16_t aCount = theBuffer.ReadU16Or();
	if (aCount > NET_MOWER_MAX_COUNT ||
		(size_t)aCount > theBuffer.Remaining() / NET_MOWER_WIRE_BYTES)
	{
		theBuffer.mReadPos = aStartReadPos;
		return false;
	}

	std::vector<NetMowerSnapshotState> aDecoded;
	aDecoded.reserve(aCount);
	std::map<uint16_t, bool> aSeenIds;
	for (uint16_t anIndex = 0; anIndex < aCount; ++anIndex)
	{
		NetMowerSnapshotState aState;
		if (!NetDecodeMowerSnapshotState(theBuffer, aState) ||
			aSeenIds.find(aState.mId) != aSeenIds.end())
		{
			theBuffer.mReadPos = aStartReadPos;
			return false;
		}
		aSeenIds[aState.mId] = true;
		aDecoded.push_back(aState);
	}

	theStates.swap(aDecoded);
	return true;
}

bool NetEncodeChallengeRuntimeState(const NetChallengeRuntimeState& theState,
	NetBuffer& theBuffer)
{
	if (theState.mProgressMeterWidth > NET_CHALLENGE_PROGRESS_MAX ||
		theState.mChallengePoints < 0 ||
		theState.mChallengePoints > NET_CHALLENGE_POINTS_MAX ||
		theState.mBombsLeft < NET_CHALLENGE_BOMBS_MIN ||
		theState.mBombsLeft > NET_CHALLENGE_BOMBS_MAX ||
		theState.mSlotMachineRollCount > NET_CHALLENGE_SLOT_ROLL_MAX ||
		theState.mTreeOfWisdomTalkIndex > NET_CHALLENGE_TREE_TALK_MAX ||
		theState.mCurrentChallengeRecord < NET_CHALLENGE_RECORD_NONE ||
		theState.mCurrentChallengeRecord > NET_CHALLENGE_RECORD_MAX ||
		(theState.mBeghouledEatenBits & ~NET_CHALLENGE_BEGHOULDED_MASK) != 0)
		return false;

	NetBuffer aWire;
	aWire.WriteU16(theState.mProgressMeterWidth);
	aWire.WriteI32(theState.mChallengePoints);
	aWire.WriteI16(theState.mBombsLeft);
	aWire.WriteU16(theState.mSlotMachineRollCount);
	aWire.WriteU16(theState.mTreeOfWisdomTalkIndex);
	aWire.WriteI32(theState.mCurrentChallengeRecord);
	for (int aByte = 0; aByte < 7; ++aByte)
		aWire.WriteU8((uint8_t)(theState.mBeghouledEatenBits >> (aByte * 8)));
	if (aWire.Size() != NET_CHALLENGE_RUNTIME_WIRE_BYTES)
		return false;
	theBuffer.WriteBytes(aWire.Data(), aWire.Size());
	return true;
}

bool NetDecodeChallengeRuntimeState(NetBuffer& theBuffer,
	NetChallengeRuntimeState& theState)
{
	const size_t aStartReadPos = theBuffer.mReadPos;
	if (theBuffer.Remaining() < NET_CHALLENGE_RUNTIME_WIRE_BYTES)
		return false;

	NetChallengeRuntimeState aDecoded;
	aDecoded.mProgressMeterWidth = theBuffer.ReadU16Or();
	aDecoded.mChallengePoints = theBuffer.ReadI32Or();
	aDecoded.mBombsLeft = theBuffer.ReadI16Or();
	aDecoded.mSlotMachineRollCount = theBuffer.ReadU16Or();
	aDecoded.mTreeOfWisdomTalkIndex = theBuffer.ReadU16Or();
	aDecoded.mCurrentChallengeRecord = theBuffer.ReadI32Or();
	aDecoded.mBeghouledEatenBits = 0;
	for (int aByte = 0; aByte < 7; ++aByte)
		aDecoded.mBeghouledEatenBits |=
			(uint64_t)theBuffer.ReadU8Or() << (aByte * 8);

	if (aDecoded.mProgressMeterWidth > NET_CHALLENGE_PROGRESS_MAX ||
		aDecoded.mChallengePoints < 0 ||
		aDecoded.mChallengePoints > NET_CHALLENGE_POINTS_MAX ||
		aDecoded.mBombsLeft < NET_CHALLENGE_BOMBS_MIN ||
		aDecoded.mBombsLeft > NET_CHALLENGE_BOMBS_MAX ||
		aDecoded.mSlotMachineRollCount > NET_CHALLENGE_SLOT_ROLL_MAX ||
		aDecoded.mTreeOfWisdomTalkIndex > NET_CHALLENGE_TREE_TALK_MAX ||
		aDecoded.mCurrentChallengeRecord < NET_CHALLENGE_RECORD_NONE ||
		aDecoded.mCurrentChallengeRecord > NET_CHALLENGE_RECORD_MAX ||
		(aDecoded.mBeghouledEatenBits & ~NET_CHALLENGE_BEGHOULDED_MASK) != 0)
	{
		theBuffer.mReadPos = aStartReadPos;
		return false;
	}

	theState = aDecoded;
	return true;
}

bool NetEncodeEndlessRepickEvent(uint32_t theStage, NetBuffer& theBuffer)
{
	if (theStage > NET_ENDLESS_STAGE_MAX)
		return false;
	NetBuffer aWire;
	aWire.WriteU8(BOARDEV_ENDLESS_REPICK);
	aWire.WriteU32(theStage);
	if (aWire.Size() != NET_ENDLESS_REPICK_WIRE_BYTES)
		return false;
	theBuffer.WriteBytes(aWire.Data(), aWire.Size());
	return true;
}

bool NetDecodeEndlessRepickEvent(NetBuffer& theBuffer, uint32_t& theStage)
{
	const size_t aStartReadPos = theBuffer.mReadPos;
	uint8_t anEvent = 0;
	uint32_t aStage = 0;
	if (theBuffer.Remaining() != NET_ENDLESS_REPICK_WIRE_BYTES ||
		!theBuffer.ReadU8(&anEvent) || !theBuffer.ReadU32(&aStage) ||
		theBuffer.Remaining() != 0 || anEvent != BOARDEV_ENDLESS_REPICK ||
		aStage > NET_ENDLESS_STAGE_MAX)
	{
		theBuffer.mReadPos = aStartReadPos;
		return false;
	}
	theStage = aStage;
	return true;
}

bool NetFusionZombiePart284Supported(uint16_t kind,NetFusionZombiePart284 part)
{
	using Part=NetFusionZombiePart284;
	if(part==Part::Flag)return kind==1;
	if(part==Part::FirstArmor)return kind==2||kind==4||kind==48||kind==114||kind==9||kind==30||kind==43||kind==212;
	if(part==Part::SecondArmor)return kind==5||kind==114;
	if(part==Part::Glasses)return kind==5;
	if(part!=Part::Arm&&part!=Part::Head)return false;
	if(kind==0||kind==1||kind==2||kind==4)return true;
	if(kind==55||kind==84||kind==85)return true; // Exact source41 loss resources7100..7105; no armor PS.
    if(kind==37||kind==38||kind==39||kind==213)return part==Part::Head;
    if(kind==105||kind==110||kind==215||kind==114||kind==118||kind==119||kind==25||kind==29||kind==202||kind==204||kind==220)return part==Part::Arm;
	if(kind==207||kind==208||kind==115||kind==116||kind==117||kind==209||kind==49||kind==47||kind==48||kind==3||kind==5||kind==6||kind==7||kind==9||kind==10||kind==24||kind==30||kind==217)return true;
	if(part==Part::Head)return false;
	switch(kind){case 21:case 22:case 23:case 100:case 101:case 102:case 103:case 106:case 107:case 108:return true;default:return false;}
}
bool NetFusionLimbEvent276Valid(const NetFusionLimbEvent276& theEvent)
{
	if (!theEvent.mEpoch || !theEvent.mZombieId || !theEvent.mZombieToken ||
		theEvent.mRow >= 6 || !NetFusionZombiePart284Supported(theEvent.mSourceKind,theEvent.mPart) ||
		!std::isfinite(theEvent.mX) || !std::isfinite(theEvent.mY) ||
		std::fabs(theEvent.mX) > 4096.0f || std::fabs(theEvent.mY) > 4096.0f ||
		theEvent.mRenderOrder < 0 || theEvent.mRenderOrder > 1000000)
		return false;
	return true;
}

bool NetEncodeFusionLimbEvent276(const NetFusionLimbEvent276& theEvent, NetBuffer& theBuffer)
{
	if (!NetFusionLimbEvent276Valid(theEvent))
		return false;
	NetBuffer aWire;
	aWire.WriteU32(theEvent.mEpoch);
	aWire.WriteU16(theEvent.mZombieId);
	aWire.WriteU32(theEvent.mZombieToken);
	aWire.WriteU16(theEvent.mSourceKind);
	aWire.WriteU8(uint8_t(theEvent.mPart));
	aWire.WriteU8(theEvent.mRow);
	aWire.WriteF32(theEvent.mX);
	aWire.WriteF32(theEvent.mY);
	aWire.WriteI32(theEvent.mRenderOrder);
	if (aWire.Size() != NET_FUSION_LIMB276_WIRE_BYTES)
		return false;
	theBuffer.WriteBytes(aWire.Data(), aWire.Size());
	return true;
}

bool NetDecodeFusionLimbEvent276(NetBuffer& theBuffer, NetFusionLimbEvent276& theEvent)
{
	if (theBuffer.mReadPos > theBuffer.Size() || theBuffer.Remaining() != NET_FUSION_LIMB276_WIRE_BYTES)
		return false;
	const size_t aStartReadPos = theBuffer.mReadPos;
	NetFusionLimbEvent276 aDecoded;
	uint8_t aPart = 0;
	if (!theBuffer.ReadU32(&aDecoded.mEpoch) || !theBuffer.ReadU16(&aDecoded.mZombieId) ||
		!theBuffer.ReadU32(&aDecoded.mZombieToken) || !theBuffer.ReadU16(&aDecoded.mSourceKind) ||
		!theBuffer.ReadU8(&aPart) || !theBuffer.ReadU8(&aDecoded.mRow) ||
		!theBuffer.ReadF32(&aDecoded.mX) || !theBuffer.ReadF32(&aDecoded.mY) ||
		!theBuffer.ReadI32(&aDecoded.mRenderOrder) || aPart > uint8_t(NetFusionZombiePart284::Flag) || theBuffer.Remaining())
	{
		theBuffer.mReadPos = aStartReadPos;
		return false;
	}
	aDecoded.mPart = NetFusionZombiePart284(aPart);
	if (!NetFusionLimbEvent276Valid(aDecoded))
	{
		theBuffer.mReadPos = aStartReadPos;
		return false;
	}
	theEvent = aDecoded;
	return true;
}
bool NetDecodeSoundEvent284(NetBuffer& wire,uint16_t& sound,float& volume)
{
	if(wire.mReadPos>wire.Size()||(wire.Remaining()!=2&&wire.Remaining()!=6))return false;
	const auto saved=wire.mReadPos;uint16_t parsedSound=0;float parsedVolume=1.f;
	if(!wire.ReadU16(&parsedSound)||(wire.Remaining()&&!wire.ReadF32(&parsedVolume))||
		!std::isfinite(parsedVolume)||parsedVolume<0||parsedVolume>1)
	{wire.mReadPos=saved;return false;}
	sound=parsedSound;volume=parsedVolume;return true;
}
bool NetDecodeSoundEvent284(NetBuffer& wire,uint16_t& sound,float& volume,float& pitchRatio)
{
    if(wire.Remaining()!=10)
    {if(!NetDecodeSoundEvent284(wire,sound,volume))return false;pitchRatio=1;return true;}
    auto copy=wire;uint16_t parsedSound=0;float parsedVolume=0,parsedPitch=0;
    if(!copy.ReadU16(&parsedSound)||!copy.ReadF32(&parsedVolume)||!copy.ReadF32(&parsedPitch)||
        !std::isfinite(parsedVolume)||parsedVolume<0||parsedVolume>1||
        !std::isfinite(parsedPitch)||parsedPitch<=0||parsedPitch>4)return false;
    wire.mReadPos=copy.mReadPos;sound=parsedSound;volume=parsedVolume;pitchRatio=parsedPitch;return true;
}

namespace
{
bool NetZombieHealthStateIsBounded(const NetZombieHealthState& theState)
{
	return theState.mBody <= NET_ZOMBIE_HEALTH_MAX &&
		theState.mBodyMax <= NET_ZOMBIE_HEALTH_MAX &&
		theState.mHelm <= NET_ZOMBIE_HEALTH_MAX &&
		theState.mHelmMax <= NET_ZOMBIE_HEALTH_MAX &&
		theState.mShield <= NET_ZOMBIE_HEALTH_MAX &&
		theState.mShieldMax <= NET_ZOMBIE_HEALTH_MAX &&
		theState.mFlying <= NET_ZOMBIE_HEALTH_MAX &&
		theState.mFlyingMax <= NET_ZOMBIE_HEALTH_MAX;
}
}

bool NetEncodeZombieHealthState(const NetZombieHealthState& theState,
	NetBuffer& theBuffer)
{
	if (!NetZombieHealthStateIsBounded(theState))
		return false;
	NetBuffer aWire;
	aWire.WriteU32(theState.mBody);
	aWire.WriteU32(theState.mBodyMax);
	aWire.WriteU32(theState.mHelm);
	aWire.WriteU32(theState.mHelmMax);
	aWire.WriteU32(theState.mShield);
	aWire.WriteU32(theState.mShieldMax);
	aWire.WriteU32(theState.mFlying);
	aWire.WriteU32(theState.mFlyingMax);
	if (aWire.Size() != NET_ZOMBIE_HEALTH_WIRE_BYTES)
		return false;
	theBuffer.WriteBytes(aWire.Data(), aWire.Size());
	return true;
}

bool NetDecodeZombieHealthState(NetBuffer& theBuffer,
	NetZombieHealthState& theState)
{
	const size_t aStartReadPos = theBuffer.mReadPos;
	if (theBuffer.Remaining() < NET_ZOMBIE_HEALTH_WIRE_BYTES)
		return false;
	NetZombieHealthState aDecoded;
	aDecoded.mBody = theBuffer.ReadU32Or();
	aDecoded.mBodyMax = theBuffer.ReadU32Or();
	aDecoded.mHelm = theBuffer.ReadU32Or();
	aDecoded.mHelmMax = theBuffer.ReadU32Or();
	aDecoded.mShield = theBuffer.ReadU32Or();
	aDecoded.mShieldMax = theBuffer.ReadU32Or();
	aDecoded.mFlying = theBuffer.ReadU32Or();
	aDecoded.mFlyingMax = theBuffer.ReadU32Or();
	if (!NetZombieHealthStateIsBounded(aDecoded))
	{
		theBuffer.mReadPos = aStartReadPos;
		return false;
	}
	theState = aDecoded;
	return true;
}

// -------------------------------------------------------------------------
// Frame encoding
// -------------------------------------------------------------------------
bool NetEncodeFrame(const NetBuffer& thePayload, uint8_t theMsgType, NetBuffer& theFrame)
{
	if (thePayload.Size() > NET_MAX_FRAME || thePayload.Size() > 0xFFFFU)
		return false;
	theFrame.Clear();
	theFrame.Reserve(thePayload.Size() + 3);
	uint16_t aSize = (uint16_t)thePayload.Size();
	theFrame.WriteU16(aSize);
	theFrame.WriteU8(theMsgType);
	theFrame.WriteBytes(thePayload.Data(), thePayload.Size());
	return true;
}

bool NetDecodeFrame(const uint8_t* theData, size_t theSize, uint8_t* theMsgType, NetBuffer& thePayload)
{
	if (theSize < 3)
		return false;
	uint16_t aSize;
	memcpy(&aSize, theData, 2);
	if ((size_t)aSize + 3 != theSize)
		return false;
	*theMsgType = theData[2];
	thePayload.Clear();
	thePayload.WriteBytes(theData + 3, aSize);
	return true;
}

// -------------------------------------------------------------------------
// Config file: simple "key=value" INI parser
// -------------------------------------------------------------------------
static std::string TrimStr(const std::string& theStr)
{
	size_t aStart = theStr.find_first_not_of(" \t\r\n");
	if (aStart == std::string::npos) return "";
	size_t anEnd = theStr.find_last_not_of(" \t\r\n");
	return theStr.substr(aStart, anEnd - aStart + 1);
}

uint32_t NetFnv1a32(const void* theData, size_t theSize)
{
	const uint8_t* aBytes = static_cast<const uint8_t*>(theData);
	uint32_t aHash = 2166136261u;
	for (size_t i = 0; i < theSize; ++i)
	{
		aHash ^= aBytes[i];
		aHash *= 16777619u;
	}
	return aHash;
}

void NetSetRuntimePaths(const char* theConfigPath, const char* theLogDirectory)
{
	if (theConfigPath && theConfigPath[0])
		gNetConfigPath = std::filesystem::absolute(std::filesystem::u8path(theConfigPath));
	if (theLogDirectory && theLogDirectory[0])
		gNetLogDirectory = theLogDirectory;
}

namespace
{
bool SmokeError(std::string& theError, const std::string& theMessage)
{
	theError = theMessage;
	return false;
}

bool ParseU32Strict(const std::string& theValue, uint32_t* theOut)
{
	if (!theOut || theValue.empty())
		return false;
	uint64_t aValue = 0;
	for (size_t i = 0; i < theValue.size(); ++i)
	{
		unsigned char aChar = (unsigned char)theValue[i];
		if (!isdigit(aChar))
			return false;
		aValue = aValue * 10u + (uint64_t)(aChar - '0');
		if (aValue > 0xFFFFFFFFULL)
			return false;
	}
	*theOut = (uint32_t)aValue;
	return true;
}

bool IsDriveAbsolutePath(const std::string& thePath)
{
	return thePath.size() >= 3 && isalpha((unsigned char)thePath[0]) &&
		thePath[1] == ':' && (thePath[2] == '\\' || thePath[2] == '/');
}

bool NormalizeSmokePath(const std::string& theValue, std::string& thePath, std::string& theError,
	const char* theField)
{
	if (!IsDriveAbsolutePath(theValue))
		return SmokeError(theError, std::string(theField) + " must be an absolute drive path");
	for (size_t i = 0; i < theValue.size(); ++i)
	{
		unsigned char aChar = (unsigned char)theValue[i];
		if (aChar < 32 || aChar == '"' || aChar == '*' || aChar == '?' ||
			aChar == '<' || aChar == '>' || aChar == '|')
			return SmokeError(theError, std::string(theField) + " contains an unsafe character");
		if (aChar == ':' && i != 1)
			return SmokeError(theError, std::string(theField) + " contains an invalid colon");
	}

	char aFullPath[MAX_PATH];
	DWORD aLength = GetFullPathNameA(theValue.c_str(), MAX_PATH, aFullPath, nullptr);
	if (aLength == 0 || aLength >= MAX_PATH)
		return SmokeError(theError, std::string(theField) + " cannot be canonicalized within MAX_PATH");
	thePath.assign(aFullPath, aLength);
	for (size_t i = 0; i < thePath.size(); ++i)
		if (thePath[i] == '/') thePath[i] = '\\';
	while (thePath.size() > 3 && thePath[thePath.size() - 1] == '\\')
		thePath.erase(thePath.size() - 1);
	return true;
}

std::string SmokeParentPath(const std::string& thePath)
{
	size_t aSlash = thePath.find_last_of("\\/");
	if (aSlash == std::string::npos)
		return "";
	if (aSlash == 2)
		return thePath.substr(0, 3);
	return thePath.substr(0, aSlash);
}

bool SmokePathIsDescendant(const std::string& theRoot, const std::string& thePath)
{
	if (thePath.size() <= theRoot.size() + 1 || _strnicmp(theRoot.c_str(), thePath.c_str(), theRoot.size()) != 0)
		return false;
	return thePath[theRoot.size()] == '\\';
}

bool SmokeExistingDirectory(const std::string& thePath)
{
	DWORD anAttributes = GetFileAttributesA(thePath.c_str());
	return anAttributes != INVALID_FILE_ATTRIBUTES && (anAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0 &&
		(anAttributes & FILE_ATTRIBUTE_REPARSE_POINT) == 0;
}

bool SmokeExistingFile(const std::string& thePath)
{
	DWORD anAttributes = GetFileAttributesA(thePath.c_str());
	return anAttributes != INVALID_FILE_ATTRIBUTES && (anAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0 &&
		(anAttributes & FILE_ATTRIBUTE_REPARSE_POINT) == 0;
}

bool SmokeHasReparseBelowRoot(const std::string& theRoot, const std::string& thePath,
	bool theFinalMayBeMissing)
{
	std::string aCurrent = theFinalMayBeMissing ? SmokeParentPath(thePath) : thePath;
	for (;;)
	{
		DWORD anAttributes = GetFileAttributesA(aCurrent.c_str());
		if (anAttributes == INVALID_FILE_ATTRIBUTES ||
			(anAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0)
			return true;
		if (_stricmp(aCurrent.c_str(), theRoot.c_str()) == 0)
			return false;
		if (!SmokePathIsDescendant(theRoot, aCurrent))
			return true;
		aCurrent = SmokeParentPath(aCurrent);
	}
}

bool SmokeSameOrDescendant(const std::string& theRoot, const std::string& thePath)
{
	return _stricmp(theRoot.c_str(), thePath.c_str()) == 0 ||
		SmokePathIsDescendant(theRoot, thePath);
}

bool SmokeParserSelfTest()
{
	uint32_t aValue = 0;
	static const char aHello[] = "hello";
	return ParseU32Strict("0", &aValue) && aValue == 0 &&
		ParseU32Strict("4294967295", &aValue) && aValue == 0xFFFFFFFFu &&
		!ParseU32Strict("-1", &aValue) && !ParseU32Strict("1x", &aValue) &&
		!ParseU32Strict("4294967296", &aValue) &&
		NetFnv1a32(aHello, sizeof(aHello) - 1) == 0x4F9F2CABu;
}
}

bool NetLoadSmokeManifest(const char* theAbsolutePath, NetSmokeManifest& theManifest, std::string& theError)
{
	theManifest.Reset();
	theError.clear();
	if (!SmokeParserSelfTest())
		return SmokeError(theError, "internal smoke parser self-test failed");
	if (!theAbsolutePath || !theAbsolutePath[0])
		return SmokeError(theError, "smoke manifest path is empty");

	std::string aManifestPath;
	if (!NormalizeSmokePath(theAbsolutePath, aManifestPath, theError, "manifest path"))
		return false;
	if (!SmokeExistingFile(aManifestPath))
		return SmokeError(theError, "smoke manifest is not an existing regular file");

	FILE* aFile = nullptr;
	if (fopen_s(&aFile, aManifestPath.c_str(), "rb") != 0 || !aFile)
		return SmokeError(theError, "smoke manifest cannot be opened");

	std::map<std::string, std::string> aValues;
	char aLine[2048];
	int aLineNumber = 0;
	bool aParseOk = true;
	while (fgets(aLine, sizeof(aLine), aFile))
	{
		++aLineNumber;
		size_t aLineLength = strlen(aLine);
		if (aLineLength == sizeof(aLine) - 1 && aLine[aLineLength - 1] != '\n' && !feof(aFile))
		{
			theError = "smoke manifest line is too long at line " + std::to_string(aLineNumber);
			aParseOk = false;
			break;
		}
		std::string aText(aLine, aLineLength);
		if (aLineNumber == 1 && aText.size() >= 3 &&
			(uint8_t)aText[0] == 0xEF && (uint8_t)aText[1] == 0xBB && (uint8_t)aText[2] == 0xBF)
			aText.erase(0, 3);
		aText = TrimStr(aText);
		if (aText.empty() || aText[0] == '#' || aText[0] == ';')
			continue;
		if (aText[0] == '[')
		{
			theError = "smoke manifest sections are not allowed at line " + std::to_string(aLineNumber);
			aParseOk = false;
			break;
		}
		size_t anEquals = aText.find('=');
		if (anEquals == std::string::npos)
		{
			theError = "smoke manifest entry lacks '=' at line " + std::to_string(aLineNumber);
			aParseOk = false;
			break;
		}
		std::string aKey = TrimStr(aText.substr(0, anEquals));
		std::string aValue = TrimStr(aText.substr(anEquals + 1));
		if (aKey.empty() || aValue.empty())
		{
			theError = "smoke manifest key/value is empty at line " + std::to_string(aLineNumber);
			aParseOk = false;
			break;
		}
		if (aValues.find(aKey) != aValues.end())
		{
			theError = "duplicate smoke manifest key '" + aKey + "'";
			aParseOk = false;
			break;
		}
		aValues[aKey] = aValue;
		if (aValues.size() > 16)
		{
			theError = "smoke manifest contains too many fields";
			aParseOk = false;
			break;
		}
	}
	if (ferror(aFile))
	{
		theError = "error while reading smoke manifest";
		aParseOk = false;
	}
	fclose(aFile);
	if (!aParseOk)
		return false;

	static const char* aRequiredKeys[] = {
		"schema", "role", "endpoint", "port", "nickname", "mode", "level", "seed",
		"appdata_dir", "config_path", "log_dir", "result_path", "timeout_ms",
		"minimum_snapshots", "skip_intro", "close_on_result"
	};
	// The schema contains sixteen exact fields.  Unknown, missing and duplicate
	// entries are all fatal so a typo can never fall back to a normal profile.
	if (aValues.size() != sizeof(aRequiredKeys) / sizeof(aRequiredKeys[0]))
		return SmokeError(theError, "smoke manifest must contain exactly 16 fields");
	for (std::map<std::string, std::string>::const_iterator anIt = aValues.begin(); anIt != aValues.end(); ++anIt)
	{
		bool aKnown = false;
		for (size_t i = 0; i < sizeof(aRequiredKeys) / sizeof(aRequiredKeys[0]); ++i)
			if (anIt->first == aRequiredKeys[i]) { aKnown = true; break; }
		if (!aKnown)
			return SmokeError(theError, "unknown smoke manifest key '" + anIt->first + "'");
	}
	for (size_t i = 0; i < sizeof(aRequiredKeys) / sizeof(aRequiredKeys[0]); ++i)
		if (aValues.find(aRequiredKeys[i]) == aValues.end())
			return SmokeError(theError, std::string("smoke manifest is missing '") + aRequiredKeys[i] + "'");

	uint32_t aSchema = 0, aPort = 0, aLevel = 0, aSeed = 0, aTimeout = 0,
		aMinimumSnapshots = 0, aSkipIntro = 0, aCloseOnResult = 0;
	if (!ParseU32Strict(aValues["schema"], &aSchema) || aSchema != 1)
		return SmokeError(theError, "schema must equal 1");
	if (aValues["role"] == "host") theManifest.mRole = NETSMOKE_HOST;
	else if (aValues["role"] == "client") theManifest.mRole = NETSMOKE_CLIENT;
	else return SmokeError(theError, "role must be exactly host or client");
	if (aValues["endpoint"] != "127.0.0.1")
		return SmokeError(theError, "endpoint must be exactly 127.0.0.1");
	if (!ParseU32Strict(aValues["port"], &aPort) || aPort == 0 || aPort > 65535)
		return SmokeError(theError, "port must be in 1..65535");
	const std::string& aNickname = aValues["nickname"];
	std::string aNormalizedNickname;
	if (!NetNormalizeUtf8(aNickname, NET_MAX_NICK_BYTES, NET_MAX_NICK_CHARS,
		true, aNormalizedNickname) || aNormalizedNickname.empty() ||
		aNormalizedNickname != aNickname)
		return SmokeError(theError, "nickname must be normalized, bounded UTF-8 without controls");
	if (!ParseU32Strict(aValues["level"], &aLevel) || aLevel == 0 || aLevel > 999)
		return SmokeError(theError, "level must be in 1..999");
	NetSmokeScenarioDefinition aScenario;
	if (!NetResolveSmokeScenario(aValues["mode"], (int)aLevel, aScenario, theError))
		return false;
	if (!ParseU32Strict(aValues["seed"], &aSeed))
		return SmokeError(theError, "seed must be an unsigned 32-bit integer");
	if (!ParseU32Strict(aValues["timeout_ms"], &aTimeout) || aTimeout < 10000 || aTimeout > 3600000)
		return SmokeError(theError, "timeout_ms must be in 10000..3600000");
	if (!ParseU32Strict(aValues["minimum_snapshots"], &aMinimumSnapshots) ||
		aMinimumSnapshots == 0 || aMinimumSnapshots > 1000)
		return SmokeError(theError, "minimum_snapshots must be in 1..1000");
	if (!ParseU32Strict(aValues["skip_intro"], &aSkipIntro) || aSkipIntro > 1)
		return SmokeError(theError, "skip_intro must be 0 or 1");
	if (!ParseU32Strict(aValues["close_on_result"], &aCloseOnResult) || aCloseOnResult > 1)
		return SmokeError(theError, "close_on_result must be 0 or 1");

	std::string anAppDataDir, aConfigPath, aLogDir, aResultPath;
	if (!NormalizeSmokePath(aValues["appdata_dir"], anAppDataDir, theError, "appdata_dir") ||
		!NormalizeSmokePath(aValues["config_path"], aConfigPath, theError, "config_path") ||
		!NormalizeSmokePath(aValues["log_dir"], aLogDir, theError, "log_dir") ||
		!NormalizeSmokePath(aValues["result_path"], aResultPath, theError, "result_path"))
		return false;

	std::string aRunRoleRoot = SmokeParentPath(aManifestPath);
	if (aRunRoleRoot.empty() || !SmokeExistingDirectory(aRunRoleRoot))
		return SmokeError(theError, "manifest parent directory is unavailable");
	if (!SmokePathIsDescendant(aRunRoleRoot, anAppDataDir) ||
		!SmokePathIsDescendant(aRunRoleRoot, aConfigPath) ||
		!SmokePathIsDescendant(aRunRoleRoot, aLogDir) ||
		!SmokePathIsDescendant(aRunRoleRoot, aResultPath))
		return SmokeError(theError, "all smoke paths must stay below the manifest directory");
	if (!SmokeExistingDirectory(anAppDataDir) || !SmokeExistingDirectory(aLogDir))
		return SmokeError(theError, "appdata_dir and log_dir must be existing regular directories");
	if (!SmokeExistingFile(aConfigPath))
		return SmokeError(theError, "config_path must be an existing regular file");
	if (!SmokeExistingDirectory(SmokeParentPath(aResultPath)))
		return SmokeError(theError, "result_path parent must be an existing regular directory");
	if (SmokeHasReparseBelowRoot(aRunRoleRoot, anAppDataDir, false) ||
		SmokeHasReparseBelowRoot(aRunRoleRoot, aLogDir, false) ||
		SmokeHasReparseBelowRoot(aRunRoleRoot, aConfigPath, false) ||
		SmokeHasReparseBelowRoot(aRunRoleRoot, aResultPath, true))
		return SmokeError(theError, "smoke paths may not traverse reparse points");
	if (aResultPath.size() > MAX_PATH - 32)
		return SmokeError(theError, "result_path is too long for atomic temporary publication");
	if (SmokeSameOrDescendant(anAppDataDir, aLogDir) ||
		SmokeSameOrDescendant(aLogDir, anAppDataDir) ||
		SmokeSameOrDescendant(anAppDataDir, aConfigPath) ||
		SmokeSameOrDescendant(anAppDataDir, aResultPath) ||
		SmokeSameOrDescendant(aLogDir, aConfigPath) ||
		SmokeSameOrDescendant(aLogDir, aResultPath) ||
		_stricmp(aConfigPath.c_str(), aResultPath.c_str()) == 0 ||
		_stricmp(aManifestPath.c_str(), aResultPath.c_str()) == 0)
		return SmokeError(theError, "smoke paths overlap");
	DWORD aResultAttributes = GetFileAttributesA(aResultPath.c_str());
	DWORD aResultError = aResultAttributes == INVALID_FILE_ATTRIBUTES ? GetLastError() : ERROR_SUCCESS;
	if (aResultAttributes != INVALID_FILE_ATTRIBUTES || aResultError != ERROR_FILE_NOT_FOUND)
		return SmokeError(theError, "result_path must not already exist");

	char anEnvironmentRole[32] = {};
	DWORD anEnvironmentRoleLength = GetEnvironmentVariableA("PVZ_COOP_SMOKE_ROLE", anEnvironmentRole, sizeof(anEnvironmentRole));
	if (anEnvironmentRoleLength > 0 && (anEnvironmentRoleLength >= sizeof(anEnvironmentRole) ||
		aValues["role"] != anEnvironmentRole))
		return SmokeError(theError, "PVZ_COOP_SMOKE_ROLE does not match manifest role");

	theManifest.mEnabled = true;
	theManifest.mManifestPath = aManifestPath;
	theManifest.mEndpoint = aValues["endpoint"];
	theManifest.mPort = (uint16_t)aPort;
	theManifest.mNickname = aNickname;
	theManifest.mMode = aValues["mode"];
	theManifest.mLevel = (int)aLevel;
	theManifest.mScenario = aScenario.mId;
	theManifest.mGameMode = aScenario.mGameMode;
	theManifest.mSeed = aSeed;
	theManifest.mAppDataDir = anAppDataDir;
	theManifest.mConfigPath = aConfigPath;
	theManifest.mLogDir = aLogDir;
	theManifest.mResultPath = aResultPath;
	theManifest.mTimeoutMs = aTimeout;
	theManifest.mMinimumSnapshots = aMinimumSnapshots;
	theManifest.mSkipIntro = aSkipIntro != 0;
	theManifest.mCloseOnResult = aCloseOnResult != 0;
	return true;
}

bool NetValidLanIp(const std::string& theIp)
{
	// Match the existing IPv4-literal transport without DNS or a WSA dependency.
	if (theIp.empty() || theIp.size() > 15) return false;
	size_t aStart = 0;
	for (int anOctet = 0; anOctet < 4; ++anOctet)
	{
		const size_t anEnd = theIp.find('.', aStart);
		if ((anOctet < 3 && anEnd == std::string::npos) ||
			(anOctet == 3 && anEnd != std::string::npos)) return false;
		const size_t aCount = (anEnd == std::string::npos ? theIp.size() : anEnd) - aStart;
		if (!aCount || aCount > 3 || (aCount > 1 && theIp[aStart] == '0')) return false;
		unsigned aValue = 0;
		for (size_t i = aStart; i < aStart + aCount; ++i)
		{
			if (theIp[i] < '0' || theIp[i] > '9') return false;
			aValue = aValue * 10 + unsigned(theIp[i] - '0');
		}
		if (aValue > 255) return false;
		aStart += aCount + 1;
	}
	return true;
}

bool NetParseLanPort(const std::string& theText, uint16_t& thePort)
{
	if (theText.empty() || theText.size() > 5) return false;
	unsigned aPort = 0;
	for (char aDigit : theText)
	{
		if (aDigit < '0' || aDigit > '9') return false;
		aPort = aPort * 10 + unsigned(aDigit - '0');
	}
	if (!aPort || aPort > UINT16_MAX) return false;
	thePort = uint16_t(aPort);
	return true;
}

bool NetLoadConfig(NetConfig& theConfig)
{
	theConfig.Reset();
	FILE* aFile = _wfopen(NetConfigFilePath().c_str(), L"rb");
	if (!aFile)
		return false;

	char aLine[256];
	while (fgets(aLine, sizeof(aLine), aFile))
	{
		std::string aStr = TrimStr(aLine);
		if (aStr.empty() || aStr[0] == '#' || aStr[0] == ';')
			continue;
		size_t anEq = aStr.find('=');
		if (anEq == std::string::npos)
			continue;
		std::string aKey = TrimStr(aStr.substr(0, anEq));
		std::string aValue = TrimStr(aStr.substr(anEq + 1));

		if (aKey == "nickname" && !aValue.empty())
		{
			std::string aNick;
			if (NetNormalizeUtf8(aValue, NET_MAX_NICK_BYTES, NET_MAX_NICK_CHARS, true, aNick))
				strcpy_s(theConfig.mNick, aNick.c_str());
		}
		else if (aKey == "lan_ip" && NetValidLanIp(aValue))
			strcpy_s(theConfig.mLanIp, aValue.c_str());
		else if (aKey == "lan_port")
			NetParseLanPort(aValue, theConfig.mLanPort);
		else if (aKey == "unlock_all_minigames")
			theConfig.mUnlockAllMinigames = (aValue == "1" || aValue == "true" || aValue == "yes");
		else if (aKey == "enable_coop")
			theConfig.mEnableCoop = (aValue == "1" || aValue == "true" || aValue == "yes");
		else if (aKey == "skipIntro")
			theConfig.mSkipIntro = (aValue == "1");
		else if (aKey == "fusion_classic_field")
			theConfig.mFusionClassicField = (aValue == "1" || aValue == "true" || aValue == "yes");
		else if (aKey == "fusion_adventure_level")
		{
			const long aLevel = strtol(aValue.c_str(), nullptr, 10);
			theConfig.mFusionAdventureLevel = aLevel < 1 ? 1 : aLevel > 50 ? 50 : static_cast<int>(aLevel);
		}
		else if(aKey=="fusion_source_completed"||aKey=="fusion_source_cycle"||aKey=="fusion_source_frontier")
		{
			char* end=nullptr;const auto number=strtoull(aValue.c_str(),&end,10);
			const bool valid=!aValue.empty()&&end&&!*end;
			if(aKey=="fusion_source_completed")theConfig.mFusionSourceProfile.completedLevels=valid?number:UINT64_MAX;
			else if(aKey=="fusion_source_cycle")theConfig.mFusionSourceProfile.cycle=valid&&number<=INT32_MAX?uint32_t(number):0;
			else theConfig.mFusionSourceProfile.frontierLevel=valid&&number<=UINT16_MAX?uint16_t(number):0;
		}
        else if(aKey=="fusion_star_mission0"||aKey=="fusion_star_mission1"||aKey=="fusion_star_mission2"||aKey=="fusion_star_completed"||aKey=="fusion_star_high"||aKey=="fusion_star_cycle"||aKey=="fusion_star_frontier"||
                aKey=="fusion_snow_completed"||aKey=="fusion_snow_cycle"||aKey=="fusion_snow_frontier")
        {
            char* end=nullptr;const auto number=strtoull(aValue.c_str(),&end,10);const bool valid=!aValue.empty()&&end&&!*end;
            auto& profile=aKey.find("fusion_star_")==0?theConfig.mFusionStarProfile41:theConfig.mFusionSnowProfile41;
            if(aKey.find("fusion_star_mission")==0)profile.sourceStarMissionResults41[size_t(aKey.back()-'0')]=valid?number:UINT64_MAX;
            else if(aKey.ends_with("_completed"))profile.completedLevels=valid?number:UINT64_MAX;
            else if(aKey.ends_with("_high"))profile.completedLevelsHigh41=valid?number:UINT64_MAX;
            else if(aKey.ends_with("_cycle"))profile.cycle=valid&&number<=INT32_MAX?uint32_t(number):0;
            else profile.frontierLevel=valid&&number<=UINT16_MAX?uint16_t(number):0;
        }
        else if (aKey == "base_snapshot_rate")
			theConfig.mBaseSnapshotHz = atoi(aValue.c_str());
		else if (aKey == "window_width")
			theConfig.mWindowWidth = atoi(aValue.c_str());
		else if (aKey == "window_height")
			theConfig.mWindowHeight = atoi(aValue.c_str());
		else if (aKey == "borderless_fullscreen")
			theConfig.mBorderlessFullscreen = (aValue == "1" || aValue == "true" || aValue == "yes");
		else if (aKey == "held_plant_tint_alpha")
			theConfig.mHeldPlantTintAlpha = atoi(aValue.c_str());
		else if (aKey == "hotbar_tint_alpha")
			theConfig.mHotbarTintAlpha = atoi(aValue.c_str());
		else if (aKey == "held_plant_outline_alpha")
			theConfig.mHeldPlantOutlineAlpha = atoi(aValue.c_str());
		else if (aKey == "zombatar")
			NetDecodeZombatarHex(aValue, theConfig.mZombatar);
	}
	fclose(aFile);

	if (theConfig.mBaseSnapshotHz < NET_SNAPSHOT_HZ_MIN) theConfig.mBaseSnapshotHz = NET_SNAPSHOT_HZ_MIN;
	if (theConfig.mBaseSnapshotHz > NET_SNAPSHOT_HZ_MAX) theConfig.mBaseSnapshotHz = NET_SNAPSHOT_HZ_MAX;
	theConfig.mFusionAdventureLevel = max(1, min(50, theConfig.mFusionAdventureLevel));
	if(!LawnFusion::FusionAdventureProfileValid273(theConfig.mFusionSourceProfile))theConfig.mFusionSourceProfile={};
    if(!LawnFusion::FusionAdventureProfileValid273(theConfig.mFusionStarProfile41,10))theConfig.mFusionStarProfile41=LawnFusion::DefaultFusionCampaignProfile41(10);
    if(!LawnFusion::FusionAdventureProfileValid273(theConfig.mFusionSnowProfile41,8))theConfig.mFusionSnowProfile41=LawnFusion::DefaultFusionCampaignProfile41(8);
	theConfig.mHeldPlantTintAlpha = max(0, min(255, theConfig.mHeldPlantTintAlpha));
	theConfig.mHotbarTintAlpha = max(0, min(255, theConfig.mHotbarTintAlpha));
	theConfig.mHeldPlantOutlineAlpha = max(0, min(255, theConfig.mHeldPlantOutlineAlpha));
	return true;
}

bool NetSaveConfig(const NetConfig& theConfig)
{
	FILE* aFile = _wfopen(NetConfigFilePath().c_str(), L"wb");
	if (!aFile)
		return false;
	fprintf(aFile, "# PvZ Co-op configuration\n");
	fprintf(aFile, "# nickname - your in-game name (max %d Unicode characters)\n", NET_MAX_NICK_CHARS);
	fprintf(aFile, "# unlock_all_minigames - 1 = all minigames/modes unlocked without adventure progress\n");
	fprintf(aFile, "# base_snapshot_rate - initial sync rate (15..30), adapts automatically\n\n");
	fprintf(aFile, "nickname=%s\n", theConfig.mNick);
	fprintf(aFile, "lan_ip=%s\n", NetValidLanIp(theConfig.mLanIp) ? theConfig.mLanIp : "");
	fprintf(aFile, "lan_port=%u\n", unsigned(theConfig.mLanPort ? theConfig.mLanPort : NET_DEFAULT_PORT));
	fprintf(aFile, "unlock_all_minigames=%d\n", theConfig.mUnlockAllMinigames ? 1 : 0);
	fprintf(aFile, "enable_coop=%d\n", theConfig.mEnableCoop ? 1 : 0);
	fprintf(aFile, "# skipIntro - 1 = skip the startup video (level intros are unchanged)\n");
	fprintf(aFile, "skipIntro=%d\n", theConfig.mSkipIntro ? 1 : 0);
	fprintf(aFile, "fusion_classic_field=%d\n", theConfig.mFusionClassicField ? 1 : 0);
	fprintf(aFile, "fusion_adventure_level=%d\n", max(1, min(50, theConfig.mFusionAdventureLevel)));
	const auto sourceProfile=LawnFusion::FusionAdventureProfileValid273(theConfig.mFusionSourceProfile)?
		theConfig.mFusionSourceProfile:LawnFusion::FusionAdventureProfile273{};
	fprintf(aFile,"fusion_source_completed=%llu\n",static_cast<unsigned long long>(sourceProfile.completedLevels));
	fprintf(aFile,"fusion_source_cycle=%u\n",sourceProfile.cycle);
	fprintf(aFile,"fusion_source_frontier=%u\n",unsigned(sourceProfile.frontierLevel));
    for(uint8_t mode:{uint8_t(10),uint8_t(8)}){
        const auto* stored=theConfig.GetFusionSourceProfile41(mode);
        const auto profile=stored&&LawnFusion::FusionAdventureProfileValid273(*stored,mode)?*stored:LawnFusion::DefaultFusionCampaignProfile41(mode);
        const char* prefix=mode==10?"fusion_star":"fusion_snow";
        fprintf(aFile,"%s_completed=%llu\n",prefix,static_cast<unsigned long long>(profile.completedLevels));
        if(mode==10){fprintf(aFile,"%s_high=%llu\n",prefix,static_cast<unsigned long long>(profile.completedLevelsHigh41));
            for(size_t i=0;i<profile.sourceStarMissionResults41.size();++i)fprintf(aFile,"fusion_star_mission%u=%llu\n",unsigned(i),static_cast<unsigned long long>(profile.sourceStarMissionResults41[i]));}
        fprintf(aFile,"%s_cycle=%u\n%s_frontier=%u\n",prefix,profile.cycle,prefix,unsigned(profile.frontierLevel));
    }
	fprintf(aFile, "base_snapshot_rate=%d\n", theConfig.mBaseSnapshotHz);
	fprintf(aFile, "window_width=%d\n", theConfig.mWindowWidth);
	fprintf(aFile, "window_height=%d\n", theConfig.mWindowHeight);
	fprintf(aFile, "borderless_fullscreen=%d\n", theConfig.mBorderlessFullscreen ? 1 : 0);
	fprintf(aFile, "held_plant_tint_alpha=%d\n", max(0, min(255, theConfig.mHeldPlantTintAlpha)));
	fprintf(aFile, "hotbar_tint_alpha=%d\n", max(0, min(255, theConfig.mHotbarTintAlpha)));
	fprintf(aFile, "held_plant_outline_alpha=%d\n", max(0, min(255, theConfig.mHeldPlantOutlineAlpha)));
	fprintf(aFile, "zombatar=%s\n", NetZombatarHex(theConfig.mZombatar).c_str());
	return fclose(aFile) == 0;
}

} // namespace LawnNet
