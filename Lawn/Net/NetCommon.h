#ifndef __NETCOMMON_H__
#define __NETCOMMON_H__

/**
 * PvZ Co-op — common network definitions.
 *
 * Architecture: host-authoritative (server-client).
 *  - The host runs the only real simulation (Board, zombies, plants, sun, waves, RNG).
 *  - Clients mirror the state from full-state snapshots and send raw input events.
 *  - Reliable ordered transport: LAN/VPN TCP or WebRTC DataChannel, using the same frames.
 */

#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <deque>
#include <map>

#include "NetSmokeScenario.h"
#include "NetZombatar.h"
#include "../Fusion/FusionMode.h"
#include "../Fusion/FusionAdventureSession273.h"

namespace LawnNet
{

// Set while the client creates ghost entities so their init sounds stay silent
// (the host broadcasts the same sounds via events).
extern bool gNetSuppressSounds;

extern const uint32_t NET_PROTOCOL_VERSION; // Defined out of line so version bumps do not rebuild every caller.
static const uint16_t NET_DEFAULT_PORT = 27713;			// PvZ co-op port
static const int NET_MAX_PLAYERS = 4;					// 1 host + 3 clients
static const int NET_MAX_NICK_CHARS = 16;
static const int NET_MAX_NICK_BYTES = 64;				// UTF-8 bytes (without terminator)
static const int NET_MAX_NICK = NET_MAX_NICK_BYTES;	// compatibility alias for fixed buffers
static const int NET_MAX_CHAT_CHARS = 96;
static const int NET_MAX_CHAT_BYTES = 192;
static const int NET_MAX_FRAME = 65535;					// u16 wire length hard cap
static const uint8_t NET_SHARED_OWNER = 0xFF;			// team-shared seed packet

static const int NET_SNAPSHOT_HZ_MIN = 15;				// adaptive snapshot rate bounds
static const int NET_SNAPSHOT_HZ_MAX = 30;
static const int NET_SNAPSHOT_HZ_DEFAULT = 15;
static const int NET_CURSOR_HZ = 30;					// cosmetic cursor updates
static const int NET_INPUT_MOVE_HZ = 30;				// authoritative motion/drag cap
static const int NET_INPUT_QUEUE_PER_PLAYER = 64;	// hard back-pressure limit per peer
static const int NET_INPUT_QUEUE_TOTAL = 128;		// hard back-pressure limit for the host
static const int NET_INPUT_APPLY_BUDGET = 16;		// maximum remote actions applied per frame

// Shared chooser/bank policy: local player's cards precede the other slots.
inline int NetSeedBankOwnerAt(int theViewerSlot, int theOffset)
{
	if (theViewerSlot < 0 || theViewerSlot >= NET_MAX_PLAYERS) theViewerSlot = 0;
	return (theViewerSlot + theOffset) % NET_MAX_PLAYERS;
}

inline int NetSeedBankOwnerRank(int theViewerSlot, int theOwnerSlot)
{
	if (theViewerSlot < 0 || theViewerSlot >= NET_MAX_PLAYERS) theViewerSlot = 0;
	if (theOwnerSlot < 0 || theOwnerSlot >= NET_MAX_PLAYERS) return NET_MAX_PLAYERS;
	return (theOwnerSlot - theViewerSlot + NET_MAX_PLAYERS) % NET_MAX_PLAYERS;
}

// Relative player colors: viewer always sees self uncolored; others get
// blue/red/green in stable slot order after removing the viewer's own slot.
// Thus a two-player host/client pair mutually sees the other player as blue,
// while four players still get three distinct remote colors on every screen.
static const int NET_PLAYER_COLOR_COUNT = 3;
struct NetColor { uint8_t r, g, b; };
inline NetColor GetRelativePlayerColor(int theViewerSlot, int theOwnerSlot)
{
	if (theOwnerSlot == theViewerSlot)
		return { 255, 255, 255 };
        static const NetColor aColors[NET_PLAYER_COLOR_COUNT] = { { 105, 175, 255 }, { 255, 70, 70 }, { 80, 200, 80 } };
        int aRemoteIndex = theOwnerSlot;
        if (theOwnerSlot > theViewerSlot)
                aRemoteIndex--;
        return aColors[max(0, min(NET_PLAYER_COLOR_COUNT - 1, aRemoteIndex))];
}
inline NetColor GetPlayerColorBySlot(int theSlot)
{
	static const NetColor aColors[NET_MAX_PLAYERS] = { { 255, 255, 255 }, { 105, 175, 255 }, { 255, 70, 70 }, { 80, 200, 80 } };
	return aColors[theSlot];
}

// -------------------------------------------------------------------------
// Message types
// -------------------------------------------------------------------------
enum NetMsgType : uint8_t
{
	NETMSG_PING = 1,			// both: u32 seq
	NETMSG_PONG = 2,			// both: u32 seq
	NETMSG_HELLO = 3,			// c->h: u32 version, string nick
	NETMSG_WELCOME = 4,			// h->c: u8 yourSlot, string hostNick, u8 contentMode
	NETMSG_LOBBY_FULL = 5,		// h->c: (disconnect after)
	NETMSG_VERSION_MISMATCH = 6,// h->c: (disconnect after)

	NETMSG_LOBBY_STATE = 10,	// h->all: 4 x participant, u8 difficulty, u8 contentMode
	NETMSG_TEAM_SELECT = 11,	// c->h: u8 team (0 plants / 1 zombies); h echoes via LOBBY_STATE
	NETMSG_START_GAME = 12,		// h->all: u8 contentMode/gameMode, i32 level, u8 count, u32 seed, TD path cells
	NETMSG_SCENE_CMD = 13,		// h->all: u8 cmd, i32 param (menu/challenge/award/etc sync)
	NETMSG_BACK_TO_MENU = 14,	// h->all: (host ended the game)
	NETMSG_START_PLAYING = 15,	// h->all: camera8, bounded mystery reveal by packet id; enter gameplay atomically
	NETMSG_INTRO_STATE = 16,	// h->all: authoritative cutscene presentation + preview zombies
	NETMSG_DAVE_STATE = 17,		// h->all: fixed 12-byte Crazy Dave presentation state
	NETMSG_READY = 18,           // c->h: u8 ready; authoritative echo in lobby
	NETMSG_KICKED = 19,          // h->c: kicked by host

	NETMSG_SNAPSHOT = 20,		// h->c: full logical board state
	NETMSG_BOARD_EVENT = 21,	// h->c: u8 eventType + payload (sounds, instant visuals)

	NETMSG_INPUT_MOUSE = 30,	// c->h: u32 epoch/seq, u8 action/button, i16 canonical x/y/index, u16 packet id, u8 type/imitater/owner
	NETMSG_INPUT_KEY = 31,		// c->h: u32 epoch/seq, u16 keyCode (Q only), u8 down
	NETMSG_CURSOR = 32,			// both: slot, relative x/y, held cursor state/id, 6-byte semantic hover target
	NETMSG_PAUSE = 33,			// h->c: u8 paused
	NETMSG_PAUSE_REQ = 34,		// c->h: (client asks; host may ignore)
	NETMSG_INPUT_EPOCH = 35,	// h->c: u32 epoch, u8 NetInputPhase
	NETMSG_ANNOTATION = 36,       // both: epoch, kind, canonical x/y, packet/stroke id
	NETMSG_SPECTATOR_START = 37,  // h->c: current scene and camera for read-only late join

	NETMSG_CHOOSER_OPEN = 40,	// h->all: u8 bankCount, u8 pickQuota[4]
	NETMSG_SEED_PICK = 41,		// c->h: u8 seedType, u8 imitaterType
	NETMSG_SEED_UNPICK = 42,	// c->h: u8 seedType
	NETMSG_CHOOSER_STATE = 43,	// h->all: per player: picked list
	NETMSG_CHOOSER_START = 44,	// h->all: per-owner committed seed identities and mystery origin
	NETMSG_CHOOSER_MYSTERY = 45, // c->h: u8 enabled; authoritative echo in CHOOSER_STATE

	NETMSG_PROFILE_SYNC = 50,	// h->c: coins, level, seed counts, challenge records
	NETMSG_STORE_ACTION = 51,	// c->h: u8 item, u8 action
	NETMSG_STORE_SYNC = 52,		// h->c: coins + store purchases
	NETMSG_ZOMBATAR = 53,         // client: appearance; host: slot + appearance
	NETMSG_KICK_ACK = 54,         // c->h: kick reason received; host may close now

	NETMSG_STATS = 60,			// c->h: u16 pingMs, u16 snapshotApplyMs
	NETMSG_RATE = 61,			// h->c: u16 snapshotHz

	NETMSG_DEBUG_TEXT = 70,		// both: string (debug log)
	NETMSG_CHAT_SEND = 71,		// c->h: UTF-8 string; sender slot comes from session
	NETMSG_CHAT_BROADCAST = 72,	// h->c: u8 sender slot, UTF-8 string
	NETMSG_FUSION_COMMAND = 80,
	NETMSG_FUSION_ROOM = 81,
	NETMSG_FUSION_START = 82,
	NETMSG_FUSION_PAINT_IMAGE = 83 // Source210 lossless runtime-image data/ACK; independent of snapshots.
};

// An input epoch is a host-issued lifetime token for one UI/gameplay phase.
// Mouse input is accepted only in NETINPUT_PLAYING and only for the current
// epoch, so a delayed click can never cross a board or chooser transition.
enum NetInputPhase : uint8_t
{
	NETINPUT_MENU = 0,
	NETINPUT_INTRO = 1,
	NETINPUT_CHOOSER = 2,
	NETINPUT_PLAYING = 3
};

enum NetInputAction : uint8_t
{
	NETINPUT_MOUSE_UP = 0,
	NETINPUT_MOUSE_DOWN = 1,
	NETINPUT_MOUSE_MOVE = 2
};

// Scene commands (NETMSG_SCENE_CMD)
enum NetSceneCmd : uint8_t
{
	SCENECMD_SHOW_GAME_SELECTOR = 0,
	SCENECMD_SHOW_CHALLENGE_PAGE = 1,	// param = page
	SCENECMD_SHOW_STORE = 2,
	SCENECMD_SHOW_AWARD = 3,			// param = award type
	SCENECMD_KILL_BOARD = 4,
	SCENECMD_SHOW_SEED_CHOOSER = 5,
	SCENECMD_SHOW_QUICKPLAY = 6,
	SCENECMD_ADVENTURE_START_FX = 7,	// param = non-zero presentation generation
	SCENECMD_CLOSE_AWARD = 8,
	SCENECMD_CLOSE_CHALLENGE = 9,
	SCENECMD_CLOSE_STORE = 10,
	SCENECMD_STORE_PAGE = 11,
	SCENECMD_TEAM_SELECT = 12,
	SCENECMD_CLOSE_TEAM_SELECT = 13
};

// Board event types (NETMSG_BOARD_EVENT)
enum NetBoardEvent : uint8_t
{
	BOARDEV_PLANT_ADDED = 0,		// u16 id, u8 type, u8 imitater, u8 row, u8 col, u8 flags
	BOARDEV_PLANT_REMOVED = 1,		// u16 id
	BOARDEV_SUN_ADDED = 2,			// u16 id, u8 coinType, u8 motion, i16 x4/y4, u16 value, u8 usableSeed, u8 potted seed/garden/facing/variation/age
	BOARDEV_SUN_COLLECTED = 3,		// u16 id
	BOARDEV_ZOMBIE_ADDED = 4,		// u16 id, u8 type, u8 row, u8 variant, u8 fromWave, f32 speed, f32 posX
	BOARDEV_ZOMBIE_REMOVED = 5,		// u16 id
	BOARDEV_WAVE_SPAWNED = 6,		// u8 wave (banner/horn handled by host sound events below)
	BOARDEV_SOUND = 7,				// u16 soundId
	BOARDEV_FOLEY = 8,				// u16 foleyId, u16 pitch
	BOARDEV_MOWER_USED = 9,			// u8 row
	BOARDEV_LEVEL_PROGRESS = 10,	// u8 progress
	BOARDEV_ZOMBIE_KILLED = 11,		// u16 id, u8 deathType
	BOARDEV_SHAKE = 12,				// u16 amount
	BOARDEV_FOG_BLOWN = 13,
	BOARDEV_PVP_BRAIN = 14,			// u8 brainRow
	BOARDEV_ENDLESS_REPICK = 15,	// (every 10 waves notice)
	BOARDEV_BOSS_EVENT = 16,
	BOARDEV_GRIDITEM_SYNC = 17,		// full grid item state refresh
	BOARDEV_SEED_PACKET_UPDATE = 18,// packet cooldown refresh
	BOARDEV_PLANT_STATE = 19,		// u16 id, u8 state byte (anim transitions)
	BOARDEV_ZOMBIE_STATE = 20,		// u16 id, phase byte (anim transitions)
	BOARDEV_POTATO_EXPLODED = 21,	// u16 plant id, i16 effect x/y, u8 row
	BOARDEV_BUSH_RUSTLE = 22,		// u8 row
	BOARDEV_ADVICE_STATE = 23,		// u32 board seed, u8 op/style/help/len, label bytes
	BOARDEV_READY_SET_PLANT = 24,		// empty: materialize the stock intro reanimation
	BOARDEV_PRESENTATION_PARTICLE = 25, // u16 type, f32 x/y, i32 render order
	BOARDEV_PRESENTATION_REANIM = 26,   // u16 type, f32 x/y, i32 order, animation state
	BOARDEV_PRESENTATION_FWOOSH = 27,   // u8 row; native Board owns the finite effect lifecycle.
	BOARDEV_FUSION_LIMB276 = 28,       // Exact26-byte NetFusionLimbEvent276 payload; source callback, not raw resource/path.
    BOARDEV_FUSION_CHARRED315 = 29     // Immutable standalone source pose; may outlive its owner.
};

// Exact payload sizes for coin/sun board events.  Keep these shared by the
// runtime decoder and the protocol tests so trailing data is never silently
// accepted as part of an older wire contract.
static const size_t NET_SUN_ADDED_PAYLOAD_BYTES = 16;
static const size_t NET_SUN_COLLECTED_PAYLOAD_BYTES = 2;

// Board snapshot flags
enum NetSnapshotFlag : uint8_t
{
	SNAPFLAG_PAUSED = 1,
	SNAPFLAG_LEVEL_COMPLETE = 2,
	SNAPFLAG_ZOMBIES_WON = 4,
	SNAPFLAG_FOG_BLOWN = 8,
	SNAPFLAG_HEALTHBAR = 0x10,
	SNAPFLAG_BOWLING_LINE = 0x20
};

// PvP teams
enum NetTeam : uint8_t
{
	NETTEAM_NONE = 0,
	NETTEAM_PLANTS = 1,
	NETTEAM_ZOMBIES = 2
};

// -------------------------------------------------------------------------
// Player info
// -------------------------------------------------------------------------
struct NetPlayerInfo
{
	bool	mActive;
	bool    mSpectator;
	uint8_t	mSlot;			// 0 = host
	uint8_t	mTeam;			// NetTeam (PvP only)
	uint8_t	mReady;			// seed chooser / team select readiness
	uint16_t mPing;
	char	mNick[NET_MAX_NICK + 1];

	NetPlayerInfo() { Reset(); }
	void Reset()
	{
		mActive = false;
		mSpectator = false;
		mSlot = 0;
		mTeam = NETTEAM_NONE;
		mReady = 0;
		mPing = 0;
		memset(mNick, 0, sizeof(mNick));
	}
};

// -------------------------------------------------------------------------
// Byte buffer for serialization
// -------------------------------------------------------------------------
class NetBuffer
{
public:
	std::vector<uint8_t> mData;
	size_t mReadPos;

public:
	NetBuffer() : mReadPos(0) {}

	inline void Clear() { mData.clear(); mReadPos = 0; }
	inline size_t Size() const { return mData.size(); }
	inline const uint8_t* Data() const { return mData.data(); }
	inline size_t Remaining() const { return mData.size() - mReadPos; }

	inline void Reserve(size_t theSize) { mData.reserve(theSize); }

	inline void WriteBytes(const void* theData, size_t theSize)
	{
		const uint8_t* aPtr = (const uint8_t*)theData;
		mData.insert(mData.end(), aPtr, aPtr + theSize);
	}
	inline bool ReadBytes(void* theData, size_t theSize)
	{
		if (Remaining() < theSize)
			return false;
		memcpy(theData, mData.data() + mReadPos, theSize);
		mReadPos += theSize;
		return true;
	}

	inline void WriteU8(uint8_t v) { WriteBytes(&v, 1); }
	inline void WriteU16(uint16_t v) { WriteBytes(&v, 2); }
	inline void WriteU32(uint32_t v) { WriteBytes(&v, 4); }
	inline void WriteI16(int16_t v) { WriteBytes(&v, 2); }
	inline void WriteI32(int32_t v) { WriteBytes(&v, 4); }
	inline void WriteF32(float v) { WriteBytes(&v, 4); }

	inline bool ReadU8(uint8_t* v) { return ReadBytes(v, 1); }
	inline bool ReadU16(uint16_t* v) { return ReadBytes(v, 2); }
	inline bool ReadU32(uint32_t* v) { return ReadBytes(v, 4); }
	inline bool ReadI16(int16_t* v) { return ReadBytes(v, 2); }
	inline bool ReadI32(int32_t* v) { return ReadBytes(v, 4); }
	inline bool ReadF32(float* v) { return ReadBytes(v, 4); }

	inline void WriteString(const char* theStr)
	{
		size_t aLen = theStr ? strlen(theStr) : 0;
		if (aLen > 255) aLen = 255;
		WriteU8((uint8_t)aLen);
		WriteBytes(theStr, aLen);
	}
	inline bool ReadString(char* theOut, int theMaxLen)
	{
		uint8_t aLen;
		if (!ReadU8(&aLen)) return false;
		if (Remaining() < aLen) return false;
		int aCopy = aLen < theMaxLen - 1 ? aLen : theMaxLen - 1;
		memcpy(theOut, mData.data() + mReadPos, aCopy);
		theOut[aCopy] = 0;
		mReadPos += aLen;
		return true;
	}

	// Bounds-safe integer reads that return 0 on truncation (robust against malformed frames)
	inline uint8_t ReadU8Or() { uint8_t v = 0; ReadU8(&v); return v; }
	inline uint16_t ReadU16Or() { uint16_t v = 0; ReadU16(&v); return v; }
	inline uint32_t ReadU32Or() { uint32_t v = 0; ReadU32(&v); return v; }
	inline int16_t ReadI16Or() { int16_t v = 0; ReadI16(&v); return v; }
	inline int32_t ReadI32Or() { int32_t v = 0; ReadI32(&v); return v; }
	inline float ReadF32Or() { float v = 0.f; ReadF32(&v); return v; }
};

// Content identity is decoded before a profile, scene or board is changed.
// These complete-payload codecs commit neither output nor read position on error.
struct NetWelcomeState
{
	uint8_t mSlot = 0;
	std::string mHostNick;
	LawnFusion::ContentMode mContentMode = LawnFusion::ContentMode::Classic;
};

struct NetLobbyState
{
	NetPlayerInfo mPlayers[NET_MAX_PLAYERS];
	uint8_t mDifficulty = 1;
	LawnFusion::ContentMode mContentMode = LawnFusion::ContentMode::Classic;
};

struct NetStartGameState
{
	LawnFusion::FusionAdventureSession273 mSourceAdventure;
	LawnFusion::ContentMode mContentMode = LawnFusion::ContentMode::Classic;
	uint32_t mContentEpoch = 0;
	uint8_t mGameMode = 0;
	int32_t mLevel = 0;
	uint8_t mPlayerCount = 0;
	uint32_t mBoardSeed = 0;
	std::vector<uint8_t> mTDPath;
};

bool NetEncodeWelcomeState(const NetWelcomeState& theState, NetBuffer& theBuffer);
bool NetDecodeWelcomeState(NetBuffer& theBuffer, NetWelcomeState& theState);
bool NetEncodeLobbyState(const NetLobbyState& theState, NetBuffer& theBuffer);
bool NetDecodeLobbyState(NetBuffer& theBuffer, NetLobbyState& theState);
bool NetEncodeStartGame(const NetStartGameState& theState, NetBuffer& theBuffer,
	int theGameModeCount, int theTowerDefenseMode);
bool NetDecodeStartGame(NetBuffer& theBuffer, NetStartGameState& theState,
	int theGameModeCount, int theTowerDefenseMode);

inline bool NetPayloadHasExactBytes(const NetBuffer& thePayload, size_t theExpectedBytes)
{
	return thePayload.Remaining() == theExpectedBytes;
}

// The body animation is part of the authoritative zombie snapshot.  The wire
// representation is deliberately fixed-size so the zombie section keeps its
// count/remaining hard bounds and malformed records cannot shift later data.
// Animation time is Q0.16 over [0, 1], rate is signed Q10.5, and the two flag
// bits distinguish a missing body reanimation from a terminal one.
static const size_t NET_ZOMBIE_ANIM_WIRE_BYTES = 11;
enum NetZombieAnimFlag : uint8_t
{
	NET_ZOMBIE_ANIM_PRESENT = 1,
	NET_ZOMBIE_ANIM_DEAD = 2
};

struct NetZombieAnimState
{
	bool mPresent;
	bool mDead;
	uint16_t mFrameStart;
	uint16_t mFrameCount;
	float mAnimTime;
	float mAnimRate;
	uint8_t mLoopType;
	uint8_t mLoopCount;

	NetZombieAnimState() { Reset(); }
	void Reset()
	{
		mPresent = false;
		mDead = false;
		mFrameStart = 0;
		mFrameCount = 0;
		mAnimTime = 0.0f;
		mAnimRate = 0.0f;
		mLoopType = 0;
		mLoopCount = 0;
	}
};

bool NetEncodeZombieAnimState(const NetZombieAnimState& theState, NetBuffer& theBuffer);
bool NetDecodeZombieAnimState(NetBuffer& theBuffer, NetZombieAnimState& theState);
bool NetZombieAnimStateFitsFrames(const NetZombieAnimState& theState, uint32_t theTotalFrames);

// Lawn, pool and roof cleaners share one fixed, host-authoritative record.
// Positions use signed quarter-pixels; the exact attached reanimation record
// prevents triggered/squished/pool tracks from drifting independently.
static const size_t NET_MOWER_WIRE_BYTES = 30;
static const uint16_t NET_MOWER_MAX_COUNT = 32;
static const uint8_t NET_MOWER_ROW_COUNT = 6;
static const uint8_t NET_MOWER_STATE_MAX = 3;
static const uint8_t NET_MOWER_TYPE_MAX = 2;
static const uint8_t NET_MOWER_HEIGHT_MAX = 3;
static const int32_t NET_MOWER_RENDER_ORDER_MAX = 1000000;
static const float NET_MOWER_POSITION_MIN = -8192.0f;
static const float NET_MOWER_POSITION_MAX = 8191.75f;
static const float NET_MOWER_ALTITUDE_MIN = -256.0f;
static const float NET_MOWER_ALTITUDE_MAX = 256.0f;

struct NetMowerSnapshotState
{
	uint16_t mId;
	uint8_t mRow;
	uint8_t mState;
	uint8_t mType;
	bool mVisible;
	float mPosX;
	float mPosY;
	int32_t mRenderOrder;
	float mAltitude;
	uint8_t mHeight;
	NetZombieAnimState mReanim;

	NetMowerSnapshotState() { Reset(); }
	void Reset()
	{
		mId = 0;
		mRow = 0;
		mState = 0;
		mType = 0;
		mVisible = false;
		mPosX = 0.0f;
		mPosY = 0.0f;
		mRenderOrder = 0;
		mAltitude = 0.0f;
		mHeight = 0;
		mReanim.Reset();
	}
};

bool NetEncodeMowerSnapshotState(const NetMowerSnapshotState& theState,
	NetBuffer& theBuffer);
bool NetDecodeMowerSnapshotState(NetBuffer& theBuffer,
	NetMowerSnapshotState& theState);
bool NetDecodeMowerSnapshotSection(NetBuffer& theBuffer,
	std::vector<NetMowerSnapshotState>& theStates);

// Fixed-size, host-authoritative challenge presentation state.  Beghouled's
// 9x6 removal mask is column-major (bit = x * 6 + y), matching the native
// bool mBeghouledEated[9][6] layout without putting compiler bools on the wire.
static const size_t NET_CHALLENGE_RUNTIME_WIRE_BYTES = 23;
static const int NET_CHALLENGE_PROGRESS_MAX = 150;
static const int NET_CHALLENGE_POINTS_MAX = 100000000;
static const int NET_CHALLENGE_BOMBS_MIN = -1;
static const int NET_CHALLENGE_BOMBS_MAX = 1000;
static const int NET_CHALLENGE_SLOT_ROLL_MAX = 10000;
static const int NET_CHALLENGE_TREE_TALK_MAX = 1100;
static const int NET_CHALLENGE_RECORD_NONE = -1;
static const int NET_CHALLENGE_RECORD_MAX = 1000000;
static const uint64_t NET_CHALLENGE_BEGHOULDED_MASK = (UINT64_C(1) << 54) - 1;

struct NetChallengeRuntimeState
{
	uint16_t mProgressMeterWidth;
	int32_t mChallengePoints;
	int16_t mBombsLeft;
	uint16_t mSlotMachineRollCount;
	uint16_t mTreeOfWisdomTalkIndex;
	int32_t mCurrentChallengeRecord;
	uint64_t mBeghouledEatenBits;

	NetChallengeRuntimeState() { Reset(); }
	void Reset()
	{
		mProgressMeterWidth = 0;
		mChallengePoints = 0;
		mBombsLeft = NET_CHALLENGE_BOMBS_MIN;
		mSlotMachineRollCount = 0;
		mTreeOfWisdomTalkIndex = 0;
		mCurrentChallengeRecord = NET_CHALLENGE_RECORD_NONE;
		mBeghouledEatenBits = 0;
	}
	bool IsBeghouledEaten(int theX, int theY) const
	{
		if (theX < 0 || theX >= 9 || theY < 0 || theY >= 6)
			return false;
		return (mBeghouledEatenBits & (UINT64_C(1) << (theX * 6 + theY))) != 0;
	}
	void SetBeghouledEaten(int theX, int theY, bool theEaten)
	{
		if (theX < 0 || theX >= 9 || theY < 0 || theY >= 6)
			return;
		const uint64_t aBit = UINT64_C(1) << (theX * 6 + theY);
		if (theEaten)
			mBeghouledEatenBits |= aBit;
		else
			mBeghouledEatenBits &= ~aBit;
	}
};

bool NetEncodeChallengeRuntimeState(const NetChallengeRuntimeState& theState, NetBuffer& theBuffer);
bool NetDecodeChallengeRuntimeState(NetBuffer& theBuffer, NetChallengeRuntimeState& theState);

// Endless stages are unbounded gameplay counters.  Keep both the reliable
// repick barrier and snapshot representation wider than the old 8-bit stage.
static const size_t NET_ENDLESS_REPICK_WIRE_BYTES = 5; // event u8 + stage u32
static const uint32_t NET_ENDLESS_STAGE_MAX = UINT32_C(0x7FFFFFFF);
bool NetEncodeEndlessRepickEvent(uint32_t theStage, NetBuffer& theBuffer);
bool NetDecodeEndlessRepickEvent(NetBuffer& theBuffer, uint32_t& theStage);

// Reliable host source loss survives removal before the next Board snapshot.
// SendBoardEvent prepends the event byte; this payload contains no event type.
static const size_t NET_FUSION_LIMB276_WIRE_BYTES = 26;
enum class NetFusionZombiePart284 : uint8_t {Arm=0,Head=1,FirstArmor=2,SecondArmor=3,Glasses=4,Flag=5};
bool NetFusionZombiePart284Supported(uint16_t sourceKind,NetFusionZombiePart284 part);
struct NetFusionLimbEvent276
{
	uint32_t mEpoch = 0;
	uint16_t mZombieId = 0;
	uint32_t mZombieToken = 0;
	uint16_t mSourceKind = 0;
	NetFusionZombiePart284 mPart = NetFusionZombiePart284::Arm;
	uint8_t mRow = 0;
	float mX = 0.0f;
	float mY = 0.0f;
	int32_t mRenderOrder = 0;
};
bool NetFusionLimbEvent276Valid(const NetFusionLimbEvent276&);
bool NetEncodeFusionLimbEvent276(const NetFusionLimbEvent276&, NetBuffer&);
// Exact remaining payload required. Invalid input preserves cursor and output.
bool NetDecodeFusionLimbEvent276(NetBuffer&, NetFusionLimbEvent276&);
// Existing two-byte native cues keep volume1. Source cues may append one F32
// per-playback volume. Exact framing; failure preserves cursor and outputs.
bool NetDecodeSoundEvent284(NetBuffer&,uint16_t& sound,float& volume);
// Source pitch is a per-instance frequency ratio, not native semitones.
bool NetDecodeSoundEvent284(NetBuffer&,uint16_t& sound,float& volume,float& pitchRatio);

// Every current/max health pool is authoritative.  U32 prevents Endless health
// scaling from silently pinning client ghosts at 65535 and keeps health-bar
// denominators identical to the host.
static const size_t NET_ZOMBIE_HEALTH_WIRE_BYTES = 32;
static const uint32_t NET_ZOMBIE_HEALTH_MAX = UINT32_C(0x7FFFFFFF);
struct NetZombieHealthState
{
	uint32_t mBody;
	uint32_t mBodyMax;
	uint32_t mHelm;
	uint32_t mHelmMax;
	uint32_t mShield;
	uint32_t mShieldMax;
	uint32_t mFlying;
	uint32_t mFlyingMax;

	NetZombieHealthState() { Reset(); }
	void Reset()
	{
		mBody = mBodyMax = 0;
		mHelm = mHelmMax = 0;
		mShield = mShieldMax = 0;
		mFlying = mFlyingMax = 0;
	}
};
bool NetEncodeZombieHealthState(const NetZombieHealthState& theState, NetBuffer& theBuffer);
bool NetDecodeZombieHealthState(NetBuffer& theBuffer, NetZombieHealthState& theState);

// Presentation-only integer smoothing used between authoritative samples.
// It is monotonic, cannot overshoot, and always converges even when integer
// truncation would otherwise produce a zero step.
int NetApproachPresentationInt(int theCurrent, int theTarget);

// Frame: [u16 payloadSize][u8 msgType][payload]
bool NetEncodeFrame(const NetBuffer& thePayload, uint8_t theMsgType, NetBuffer& theFrame);
bool NetDecodeFrame(const uint8_t* theData, size_t theSize, uint8_t* theMsgType, NetBuffer& thePayload);

// Per-session diagnostics. Logs are written beside the executable under
// coop_logs and are safe to call from the connection worker threads.
void NetTraceOpen(const char* theRole);
void NetTraceClose();
void NetTrace(const char* theFormat, ...);
const char* NetMessageName(uint8_t theMsgType);

enum NetSmokeRole : uint8_t
{
	NETSMOKE_NONE = 0,
	NETSMOKE_HOST = 1,
	NETSMOKE_CLIENT = 2
};

// Strict, test-only process contract loaded from -coop-smoke-manifest.  The
// regular game never populates this structure and keeps all legacy paths and
// lifecycle behavior unchanged.
struct NetSmokeManifest
{
	bool mEnabled;
	NetSmokeRole mRole;
	std::string mManifestPath;
	std::string mEndpoint;
	uint16_t mPort;
	std::string mNickname;
	std::string mMode;
	int mLevel;
	NetSmokeScenarioId mScenario;
	uint8_t mGameMode;
	uint32_t mSeed;
	std::string mAppDataDir;
	std::string mConfigPath;
	std::string mLogDir;
	std::string mResultPath;
	uint32_t mTimeoutMs;
	uint32_t mMinimumSnapshots;
	bool mSkipIntro;
	bool mCloseOnResult;

	NetSmokeManifest() { Reset(); }
	void Reset()
	{
		mEnabled = false;
		mRole = NETSMOKE_NONE;
		mManifestPath.clear();
		mEndpoint.clear();
		mPort = 0;
		mNickname.clear();
		mMode.clear();
		mLevel = 0;
		mScenario = NETSMOKE_SCENARIO_INVALID;
		mGameMode = 0;
		mSeed = 0;
		mAppDataDir.clear();
		mConfigPath.clear();
		mLogDir.clear();
		mResultPath.clear();
		mTimeoutMs = 0;
		mMinimumSnapshots = 0;
		mSkipIntro = false;
		mCloseOnResult = false;
	}
	bool IsHost() const { return mEnabled && mRole == NETSMOKE_HOST; }
	bool IsClient() const { return mEnabled && mRole == NETSMOKE_CLIENT; }
};

bool NetLoadSmokeManifest(const char* theAbsolutePath, NetSmokeManifest& theManifest, std::string& theError);
void NetSetRuntimePaths(const char* theConfigPath, const char* theLogDirectory);
uint32_t NetFnv1a32(const void* theData, size_t theSize);
bool NetNormalizeUtf8(const std::string& theInput, size_t theMaxBytes, size_t theMaxCodePoints,
	bool theAllowSpaces, std::string& theOutput, bool theTrim = true);

// Config file (coop.ini): local preferences, including the last accepted LAN endpoint.
struct NetConfig
{
	char mNick[NET_MAX_NICK + 1];
	char mLanIp[16];			// IPv4 literal; empty until a LAN join is accepted
	uint16_t mLanPort;			// shared by the existing HOST/JOIN port field
	bool mUnlockAllMinigames;
	bool mEnableCoop;			// master switch
	bool mSkipIntro;			// skip the startup video, not level cutscenes
	bool mFusionClassicField;	// local presentation only; both skins use the same native10x5 board
	int  mFusionAdventureLevel;	// separate Fusion campaign progress1..50; Classic profile is unchanged
	LawnFusion::FusionAdventureProfile273 mFusionSourceProfile;
    LawnFusion::FusionAdventureProfile273 mFusionStarProfile41,mFusionSnowProfile41;
    LawnFusion::FusionAdventureProfile273* GetFusionSourceProfile41(uint8_t mode)
    {return mode==0?&mFusionSourceProfile:mode==10?&mFusionStarProfile41:mode==8?&mFusionSnowProfile41:nullptr;}
    const LawnFusion::FusionAdventureProfile273* GetFusionSourceProfile41(uint8_t mode) const
    {return mode==0?&mFusionSourceProfile:mode==10?&mFusionStarProfile41:mode==8?&mFusionSnowProfile41:nullptr;}
	int  mBaseSnapshotHz;
	int  mWindowWidth;			// 0 = default 1066
	int  mWindowHeight;			// 0 = default 600
	bool mBorderlessFullscreen;	// fullscreen = borderless desktop (native res)
	int  mHeldPlantTintAlpha;
	int  mHotbarTintAlpha;
	int  mHeldPlantOutlineAlpha;
	NetZombatarAppearance mZombatar;

	NetConfig() { Reset(); }
	void Reset()
	{
		strcpy_s(mNick, "Player");
		mLanIp[0] = 0;
		mLanPort = NET_DEFAULT_PORT;
		mUnlockAllMinigames = false;
		mEnableCoop = true;
		mSkipIntro = false;
		mFusionClassicField = false;
		mFusionAdventureLevel = 1;
		mFusionSourceProfile = {};
        mFusionStarProfile41=LawnFusion::DefaultFusionCampaignProfile41(10);
        mFusionSnowProfile41=LawnFusion::DefaultFusionCampaignProfile41(8);
		mBaseSnapshotHz = NET_SNAPSHOT_HZ_DEFAULT;
		mWindowWidth = 0;
		mWindowHeight = 0;
		mBorderlessFullscreen = true;
		mHeldPlantTintAlpha = 150;
		mHotbarTintAlpha = 110;
		mHeldPlantOutlineAlpha = 180;
		mZombatar = {};
	}
};

bool NetLoadConfig(NetConfig& theConfig);		// reads coop.ini next to the executable
bool NetSaveConfig(const NetConfig& theConfig);
bool NetValidLanIp(const std::string& theIp);
bool NetParseLanPort(const std::string& theText, uint16_t& thePort);
bool NetComputeSeedQuotas(int theBankCount, int theFixedHostCount,
	const bool theEligible[NET_MAX_PLAYERS], int theQuotas[NET_MAX_PLAYERS]);
int NetStrokeAlpha(uint32_t theAgeSinceEnd, int thePointIndex, int thePointCount);
bool NetSpectatorMaySend(uint8_t theMessageType);

} // namespace LawnNet

#endif // __NETCOMMON_H__
