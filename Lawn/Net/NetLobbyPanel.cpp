#include "NetLobbyPanel.h"
#include "../ModText.h"
#include "NetManager.h"
#include "NetOnline.h"
#include "../../LawnApp.h"
#include "../../SexyAppFramework/Graphics.h"
#include "../../SexyAppFramework/WidgetManager.h"
#include "../../SexyAppFramework/EditWidget.h"
#include "../../SexyAppFramework/ImageFont.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../../Sexy.TodLib/TodStringFile.h"
#include "../../Resources.h"
#include "../../GameConstants.h"
#include "../../SexyAppFramework/DDImage.h"
#include "../../SexyAppFramework/Dialog.h"
#include "../Widget/NetUi.h"
#include "../Widget/GameSelector.h"
#include <charconv>

using namespace LawnNet;

namespace
{
SexyString OnlineFailureText(NetManager* theNet)
{
	NetOnline* anOnline = theNet ? theNet->GetOnline() : nullptr;
	return anOnline ? LawnModText::FromLiteral(StringToSexyString(anOnline->GetLastErrorMessage())) : SexyString();
}

SexyString ConnectionStatusText(NetManager* theNet)
{
    const std::string status = theNet->GetConnectStatus();
    int port = 0, attempt = 0, total = 0;
    const char* end = status.data()+status.size();
    if (status.rfind("Hosting on port ", 0) == 0)
    {
        const auto parsed = std::from_chars(status.data()+16, end, port);
        if (parsed.ec == std::errc() && parsed.ptr == end)
            return StrFormat(LawnModText::Text("network.hosting_port").c_str(), port);
    }
    if (status.rfind("Attempt ", 0) == 0 && status.ends_with("..."))
    {
        const auto first = std::from_chars(status.data()+8, end-3, attempt);
        if (first.ec == std::errc() && first.ptr < end-3 && *first.ptr == '/')
        {
            const auto second = std::from_chars(first.ptr+1, end-3, total);
            if (second.ec == std::errc() && second.ptr == end-3)
                return StrFormat(LawnModText::Text("network.connect_attempt").c_str(), attempt, total);
        }
    }
    return LawnModText::FromLiteral(StringToSexyString(status));
}
}

static int gPanelEditColors[][4] =
{
	{ 255, 255, 255, 255 },	// bkg
	{ 90, 70, 40, 255 },	// outline
	{ 50, 30, 10, 255 },	// text
	{ 200, 220, 255, 255 },	// hilite
	{ 20, 20, 20, 255 }		// hilite text
};

NetLobbyPanel::NetLobbyPanel(LawnApp* theApp) :
	mApp(theApp),
	mHoverButtonId(0),
	mPressedButtonId(0),
	mLastMouseX(-1),
	mLastMouseY(-1)
{
	mPaperImage = mApp->GetImage(_S("images/Almanac_PlantCard"));
	mLanExpanded = false;
	mCollapsed = true;
	mWasActive = false;
	mNickEdit = new EditWidget(100, this);
	mNickEdit->SetFont(Sexy::FONT_BRIANNETOD12);
	mNickEdit->SetColors(gPanelEditColors, EditWidget::NUM_COLORS);
	mNickEdit->mBlinkDelay = 14;
	mNickEdit->mMaxChars = NET_MAX_NICK_CHARS;
	mNickEdit->SetText(StringToSexyString(theApp->mNetManager->mConfig.mNick));
	AddWidget(mNickEdit);

	mIpEdit = new EditWidget(101, this);
	mIpEdit->SetFont(Sexy::FONT_BRIANNETOD12);
	mIpEdit->SetColors(gPanelEditColors, EditWidget::NUM_COLORS);
	mIpEdit->mBlinkDelay = 14;
	mIpEdit->mMaxChars = 15;
	mIpEdit->SetText(StringToSexyString(theApp->mNetManager->mConfig.mLanIp));
	AddWidget(mIpEdit);

	mPortEdit = new EditWidget(102, this);
	mPortEdit->SetFont(Sexy::FONT_BRIANNETOD12);
	mPortEdit->SetColors(gPanelEditColors, EditWidget::NUM_COLORS);
	mPortEdit->mBlinkDelay = 14;
	mPortEdit->mMaxChars = 5;
	mPortEdit->SetText(StringToSexyString(std::to_string(theApp->mNetManager->mConfig.mLanPort)));
	AddWidget(mPortEdit);

	Resize(0, 0, mApp->mWidth, mApp->mHeight);
}

NetLobbyPanel::~NetLobbyPanel()
{
	delete mNickEdit;
	delete mIpEdit;
	delete mPortEdit;
	delete mPaperImage;
}

Rect NetLobbyPanel::GetPanelRect() const
{
	if (mCollapsed) return Rect(8, mApp->mHeight - 52, 180, 36);
	NetManager* aNet = mApp->mNetManager;
	const SexyString anError = OnlineFailureText(aNet);
	int aHeight = 306;
	if (!anError.empty())
	{
		Graphics aMeasure;
		const int aTextHeight = TodDrawStringWrappedHelper(&aMeasure, anError, Rect(0, 0, 264, 600),
			FONT_BRIANNETOD12, NetUi::Ink(), DS_ALIGN_LEFT, false);
		const int aTop = !aNet->IsActive() || mTutorialPreview ? (mLanExpanded ? 270 : 186) : 302;
		aHeight = max(aHeight, aTop + aTextHeight + 18);
	}
	return Rect(8, mApp->mHeight - aHeight - 12, 300, aHeight);
}

bool NetLobbyPanel::IsOnMainSelector() const
{
	const GameSelector* aSelector = mApp->mGameSelector;
	return mApp->mLoadingThreadCompleted && !mApp->mBoard && aSelector &&
		aSelector->mSelectorState == SELECTOR_IDLE && aSelector->mSlideCounter == 0 &&
		aSelector->mX == 0 && aSelector->mY == 0 && aSelector->mDestX == 0 && aSelector->mDestY == 0;
}

Rect NetLobbyPanel::GetButtonRect(int theId) const
{
	for (const UiButton& aButton : mButtons)
		if (aButton.mId == theId) return aButton.mRect;
	return Rect();
}

void NetLobbyPanel::SetTutorialLayout(bool theCollapsed, bool theLanExpanded, bool thePreview)
{
	mCollapsed = theCollapsed;
	mLanExpanded = theLanExpanded;
	mTutorialPreview = thePreview;
	LayoutButtons();
	MarkDirty();
}

void NetLobbyPanel::LayoutButtons()
{
	if (!mApp->mLoadingThreadCompleted)
		return;
	mButtons.clear();
	Rect aPanel = GetPanelRect();
	int aX = aPanel.mX + 18;

	NetManager* aNet = mApp->mNetManager;
	if (!aNet)
		return;
	if (mCollapsed)
	{
		mButtons.push_back({BTN_TOGGLE, aPanel, LawnModText::Text("ui.play_together"), false,
			mHoverButtonId == BTN_TOGGLE && aPanel.Contains(mLastMouseX, mLastMouseY)});
		return;
	}
	mButtons.push_back({BTN_TOGGLE, Rect(aPanel.mX + 254, aPanel.mY + 7, 28, 26), _S("-"), false, false});

	if (!aNet->IsActive() || mTutorialPreview)
	{
		mButtons.push_back({BTN_ONLINE, Rect(aX, aPanel.mY + 94, 264, 42), LawnModText::Text("ui.online_play"), false, false});
		mButtons.push_back({BTN_LAN, Rect(aX, aPanel.mY + 146, 264, 30),
			mLanExpanded ? LawnModText::Text("ui.local_network") : LawnModText::Text("ui.local_network.2"), false, false});
		if (mLanExpanded)
		{
			mButtons.push_back({BTN_HOST, Rect(aX, aPanel.mY + 224, 124, 34), LawnModText::Text("ui.host_lan"), false, false});
			mButtons.push_back({BTN_CONNECT, Rect(aX + 140, aPanel.mY + 224, 124, 34), LawnModText::Text("ui.join_lan"), false, false});
		}
	}
	else if (aNet->IsConnecting())
	{
		UiButton aCancel = { BTN_DISCONNECT, Rect(aX, aPanel.mY + 262, 264, 34), LawnModText::Text("ui.cancel"), false, false };
		mButtons.push_back(aCancel);
	}
	else
	{
		UiButton aLeave = { BTN_DISCONNECT, Rect(aX, aPanel.mY + 262, 264, 34), LawnModText::Text("ui.leave_game"), false, false };
		mButtons.push_back(aLeave);
		mButtons.push_back({BTN_DIFFICULTY_DOWN, Rect(aPanel.mX + 202, aPanel.mY + 205, 34, 30), _S("-"), !aNet->IsHosting() || aNet->GetDifficulty() <= 1, false});
		mButtons.push_back({BTN_DIFFICULTY_UP, Rect(aPanel.mX + 248, aPanel.mY + 205, 34, 30), _S("+"), !aNet->IsHosting() || aNet->GetDifficulty() >= 10, false});
		if (aNet->IsHosting()) for (int slot = 1; slot < NET_MAX_PLAYERS; ++slot)
			if (aNet->IsPlayerActive(slot))
				mButtons.push_back({BTN_KICK_BASE + slot, Rect(aPanel.mX + 252, aPanel.mY + 65 + slot*32, 30, 26), _S("X"), false, false});
	}

	// restore hover state (LayoutButtons runs every frame and would otherwise
	// wipe the highlight set by MouseMove before Update)
	for (size_t i = 0; i < mButtons.size(); i++)
		mButtons[i].mMouseOver =
			(mHoverButtonId == mButtons[i].mId) &&
			mButtons[i].mRect.Contains(mLastMouseX, mLastMouseY);
}

void NetLobbyPanel::AddedToManager(WidgetManager* theWidgetManager)
{
	Widget::AddedToManager(theWidgetManager);
	AddWidget(mNickEdit);
	AddWidget(mIpEdit);
	AddWidget(mPortEdit);
	MarkDirty();
}

void NetLobbyPanel::RemovedFromManager(WidgetManager* theWidgetManager)
{
	RemoveWidget(mNickEdit);
	RemoveWidget(mIpEdit);
	RemoveWidget(mPortEdit);
	Widget::RemovedFromManager(theWidgetManager);
}

void NetLobbyPanel::Update()
{
	// don't touch fonts/UI until the loading thread has finished
	if (!mApp->mLoadingThreadCompleted)
		return;

	NetManager* aNet = mApp->mNetManager;
	if (!aNet)
		return;

	// Visible only in the main menu (after the title screen).  LawnApp hides
	// this full-screen widget before creating a board and restores it on return
	// to the selector; never move it to a huge negative coordinate as a proxy
	// for visibility because it remains in the draw/clip chain.
	bool aInMenu = IsOnMainSelector();
	const bool aActive = aNet->IsActive();
	if (aActive != mWasActive && !mTutorialPreview) mCollapsed = !aActive;
	mWasActive = aActive;
	const std::string anOnlineError = SexyStringToStringFast(OnlineFailureText(aNet));
	if (anOnlineError != mLastOnlineError)
	{
		mLastOnlineError = anOnlineError;
		if (!anOnlineError.empty() && !mTutorialPreview) mCollapsed = false;
	}
	if (aInMenu)
		Resize(0, 0, mApp->mWidth, mApp->mHeight);

	// the connection form's edit widgets are hidden once connected/connecting
	bool aShowEdits = aInMenu && (!aNet->IsActive() || mTutorialPreview) && !mCollapsed;
	mNickEdit->mVisible = aShowEdits;
	mIpEdit->mVisible = aShowEdits && mLanExpanded;
	mPortEdit->mVisible = aShowEdits && mLanExpanded;
	const Rect aPanel = GetPanelRect();
	mNickEdit->Resize(aPanel.mX + 82, aPanel.mY + 48, 200, 28);
	mIpEdit->Resize(aPanel.mX + 70, aPanel.mY + 184, 142, 26);
	mPortEdit->Resize(aPanel.mX + 220, aPanel.mY + 184, 62, 26);

	LayoutButtons();
	MarkDirty();
	Widget::Update();
}

// Only the panel area itself intercepts the mouse - clicks anywhere else fall
// through to the widgets below (title screen, game selector, ...).
bool NetLobbyPanel::IsPointVisible(int theX, int theY)
{
	// theX/theY are relative to the widget origin: when the panel is parked
	// off-screen (-5000) its relative rect would still match screen points and
	// swallow clicks, so require the widget to actually sit at the origin
	if (mX != 0 || mY != 0)
		return false;
	if (!IsOnMainSelector())
		return false;
	return GetPanelRect().Contains(theX, theY);
}

void NetLobbyPanel::DrawButton(Graphics* g, const UiButton& theButton)
{
    NetUi::StoneButton(g, theButton.mRect, theButton.mLabel,
        mPressedButtonId == theButton.mId && theButton.mMouseOver,
        theButton.mMouseOver, theButton.mDisabled);
}

void NetLobbyPanel::Draw(Graphics* g)
{
    NetManager* aNet = mApp->mNetManager;
    if (!aNet || !IsOnMainSelector()) return;
    if (mCollapsed)
    {
        for (const UiButton& aButton : mButtons) DrawButton(g, aButton);
        Widget::Draw(g);
        return;
    }
    const Rect aPanel = GetPanelRect();
    const SexyString anOnlineError = OnlineFailureText(aNet);
    NetUi::Paper(g, mPaperImage, aPanel);
    TodDrawString(g, LawnModText::Text("ui.play_together.2"), aPanel.mX + 150, aPanel.mY + 28,
        FONT_BRIANNETOD16, NetUi::Ink(), DS_ALIGN_CENTER);
    if (!aNet->IsActive() || mTutorialPreview)
    {
        TodDrawString(g, LawnModText::Text("ui.name"), aPanel.mX + 18, aPanel.mY + 68,
            FONT_BRIANNETOD12, NetUi::Ink(), DS_ALIGN_LEFT);
        if (mLanExpanded)
            TodDrawString(g, LawnModText::Text("ui.lan_ip"), aPanel.mX + 18, aPanel.mY + 203,
                FONT_BRIANNETOD12, NetUi::Ink(), DS_ALIGN_LEFT);
        else if (anOnlineError.empty())
        {
            TodDrawString(g, LawnModText::Text("ui.a_lawn_is_better_with_friends"), aPanel.mX + 150, aPanel.mY + 211,
                FONT_BRIANNETOD12, NetUi::MutedInk(), DS_ALIGN_CENTER);
            TodDrawString(g, LawnModText::Text("ui.find_a_room_and_join_the_fun"), aPanel.mX + 150, aPanel.mY + 237,
                FONT_BRIANNETOD12, NetUi::MutedInk(), DS_ALIGN_CENTER);
        }
        if (anOnlineError.empty())
            NetUi::Literal(g, FONT_BRIANNETOD12,
                NetUi::Fit(FONT_BRIANNETOD12, ConnectionStatusText(aNet), 264),
                aPanel.mX + 18, aPanel.mY + 288, Color(160, 48, 32));
    }
    else if (aNet->IsConnecting())
    {
        TodDrawString(g, anOnlineError.empty() ? LawnModText::Text("ui.joining_your_friend.2") : LawnModText::Text("ui.connection_notice"), aPanel.mX + 150, aPanel.mY + 126,
            FONT_BRIANNETOD16, NetUi::Ink(), DS_ALIGN_CENTER);
        if (anOnlineError.empty())
            NetUi::Literal(g, FONT_BRIANNETOD12,
                NetUi::Fit(FONT_BRIANNETOD12, ConnectionStatusText(aNet), 264),
                aPanel.mX + 150, aPanel.mY + 157, NetUi::MutedInk(), 0);
    }
    else
    {
        TodDrawString(g, aNet->IsHosting() ? StrFormat(LawnModText::Text("ui.your_room_d_4").c_str(), aNet->GetPlayerCount()) : LawnModText::Text("ui.connected_to_a_friend"),
            aPanel.mX + 150, aPanel.mY + 50, FONT_BRIANNETOD12, NetUi::MutedInk(), DS_ALIGN_CENTER);
        for (int i = 0; i < NET_MAX_PLAYERS; ++i)
        {
            const NetPlayerInfo& aPlayer = aNet->GetPlayer(i);
            const int aY = aPanel.mY + 65 + i * 32;
            g->SetColor(Color(145, 105, 58, 90));
            g->FillRect(aPanel.mX + 18, aY + 31, 264, 1);
            if (!aPlayer.mActive)
            {
                TodDrawString(g, LawnModText::Text("ui.open_slot"), aPanel.mX + 38, aY + 20,
                    FONT_BRIANNETOD12, NetUi::MutedInk(), DS_ALIGN_LEFT);
                continue;
            }
            const NetColor aColor = GetRelativePlayerColor(aNet->GetMySlot(), i);
            g->SetColor(Color(aColor.r, aColor.g, aColor.b));
            g->FillRect(aPanel.mX + 18, aY + 4, 12, 12);
            NetUi::Literal(g, FONT_BRIANNETOD12,
                NetUi::Fit(FONT_BRIANNETOD12, StringToSexyString(aPlayer.mNick), 158),
                aPanel.mX + 38, aY + 15, NetUi::Ink());
            const SexyString aRole = aPlayer.mSpectator ? LawnModText::Text("ui.watching") : i == 0 ? LawnModText::Text("ui.host.2") : LawnModText::Text("ui.player");
            TodDrawString(g, aRole + (i == aNet->GetMySlot() ? LawnModText::Text("ui.you") : _S("")),
                aPanel.mX + 38, aY + 29, FONT_BRIANNETOD12, NetUi::MutedInk(), DS_ALIGN_LEFT);
            TodDrawString(g, StrFormat(LawnModText::Text("ui.ums").c_str(), aPlayer.mPing), aPanel.mX + 244, aY + 17,
                FONT_BRIANNETOD12, NetUi::MutedInk(), DS_ALIGN_RIGHT);
        }
        TodDrawString(g, StrFormat(LawnModText::Text("ui.difficulty_d_10").c_str(), aNet->GetDifficulty()),
            aPanel.mX + 18, aPanel.mY + 225, FONT_BRIANNETOD12, NetUi::Ink(), DS_ALIGN_LEFT);
        TodDrawString(g, aNet->IsHosting() ? LawnModText::Text("ui.choose_a_game_to_start") : LawnModText::Text("ui.the_host_chooses_the_game"),
            aPanel.mX + 150, aPanel.mY + 252, FONT_BRIANNETOD12, NetUi::MutedInk(), DS_ALIGN_CENTER);
    }
    if (!anOnlineError.empty())
    {
        const int aTop = !aNet->IsActive() || mTutorialPreview ? (mLanExpanded ? 270 : 186) : 302;
        TodDrawStringWrappedHelper(g, anOnlineError, Rect(aPanel.mX + 18, aPanel.mY + aTop, 264, aPanel.mHeight - aTop - 12),
            FONT_BRIANNETOD12, Color(145, 45, 27), DS_ALIGN_LEFT, true);
    }
    for (const UiButton& aButton : mButtons) DrawButton(g, aButton);
    MarkDirty();
    Widget::Draw(g);
}

void NetLobbyPanel::MouseMove(int x, int y)
{
	mLastMouseX = x;
	mLastMouseY = y;
	mHoverButtonId = 0;
	for (size_t i = 0; i < mButtons.size(); i++)
	{
		mButtons[i].mMouseOver = mButtons[i].mRect.Contains(x, y);
		if (mButtons[i].mMouseOver)
			mHoverButtonId = mButtons[i].mId;
	}
	MarkDirty();
	Widget::MouseMove(x, y);
}

void NetLobbyPanel::MouseLeave()
{
	mLastMouseX = -1;
	mLastMouseY = -1;
	mHoverButtonId = 0;
	for (size_t i = 0; i < mButtons.size(); i++)
		mButtons[i].mMouseOver = false;
	Widget::MouseLeave();
}

void NetLobbyPanel::MouseDown(int x, int y, int theClickCount)
{
	mPressedButtonId = 0;
	for (size_t i = 0; i < mButtons.size(); i++)
	{
		if (mButtons[i].mDisabled || !mButtons[i].mRect.Contains(x, y))
			continue;
		mPressedButtonId = mButtons[i].mId;
		mApp->PlaySample(Sexy::SOUND_TAP2);
		MarkDirty();
		return;
	}
}

void NetLobbyPanel::MouseUp(int x, int y, int theClickCount)
{
	int aPressedButtonId = mPressedButtonId;
	mPressedButtonId = 0;
	for (size_t i = 0; i < mButtons.size(); i++)
	{
		if (mButtons[i].mId == aPressedButtonId && !mButtons[i].mDisabled && mButtons[i].mRect.Contains(x, y))
		{
			ActivateButton(aPressedButtonId);
			break;
		}
	}
	MarkDirty();
}

void NetLobbyPanel::ActivateButton(int theButtonId)
{
	NetManager* aNet = mApp->mNetManager;
	if (!aNet)
		return;

	if (theButtonId > BTN_KICK_BASE && theButtonId < BTN_KICK_BASE + NET_MAX_PLAYERS)
	{ aNet->KickPlayer(theButtonId - BTN_KICK_BASE); return; }
	switch (theButtonId)
	{
		case BTN_HOST:
		{
			uint16_t aPort = 0;
			if (!NetParseLanPort(SexyStringToStringFast(mPortEdit->mString), aPort))
			{
				mApp->DoDialog(DIALOG_INFO, true, _S("LAN"), LawnModText::Text("ui.enter_a_port_from_1_to_65535"), _S("[OK_LABEL]"), Dialog::BUTTONS_FOOTER);
				break;
			}
			ApplyNick();
			mApp->NetRestoreLocalProfile();
			if (aNet->StartHost(aPort))
			{
				aNet->mConfig.mLanPort = aPort;
				NetSaveConfig(aNet->mConfig);
				mApp->NetBroadcastProfile();
			}
			break;
		}
		case BTN_CONNECT:
		{
			uint16_t aPort = 0;
			const std::string anIP = SexyStringToStringFast(mIpEdit->mString);
			if (!NetParseLanPort(SexyStringToStringFast(mPortEdit->mString), aPort) || !NetValidLanIp(anIP))
			{
				mApp->DoDialog(DIALOG_INFO, true, _S("LAN"), LawnModText::Text("ui.enter_an_ipv4_address_and_a_port_from_1_to_65535"), _S("[OK_LABEL]"), Dialog::BUTTONS_FOOTER);
				break;
			}
			ApplyNick();
			mApp->NetRestoreLocalProfile();
			if (aNet->StartClient(anIP.c_str(), aPort))
			{
				strcpy_s(aNet->mConfig.mLanIp, anIP.c_str());
				aNet->mConfig.mLanPort = aPort;
				NetSaveConfig(aNet->mConfig);
			}
			break;
		}
		case BTN_DISCONNECT:
			aNet->Disconnect();
			mApp->NetRestoreLocalProfile();
			break;
		case BTN_ONLINE:
			ApplyNick(); mApp->NetShowOnlineBrowser(); break;
		case BTN_LAN:
			mLanExpanded = !mLanExpanded; LayoutButtons(); break;
		case BTN_TOGGLE:
			mCollapsed = !mCollapsed; LayoutButtons(); break;
		case BTN_DIFFICULTY_DOWN:
			aNet->SetDifficulty(aNet->GetDifficulty() - 1); break;
		case BTN_DIFFICULTY_UP:
			aNet->SetDifficulty(aNet->GetDifficulty() + 1); break;
		case BTN_TEAM_PLANTS:
			aNet->SetMyTeam(NETTEAM_PLANTS);
			break;
		case BTN_TEAM_ZOMBIES:
			aNet->SetMyTeam(NETTEAM_ZOMBIES);
			break;
	}
}

void NetLobbyPanel::ApplyNick()
{
	NetManager* aNet = mApp->mNetManager;
	if (!aNet)
		return;
	std::string aNick;
	if (!NetNormalizeUtf8(SexyStringToStringFast(mNickEdit->mString), NET_MAX_NICK_BYTES,
		NET_MAX_NICK_CHARS, true, aNick))
		return;
	if (aNick != aNet->mConfig.mNick)
	{
		strcpy_s(aNet->mConfig.mNick, aNick.c_str());
		NetSaveConfig(aNet->mConfig);
	}
	if (aNet->IsHosting() && aNet->GetPlayerCount() == 1)
	{
		strcpy_s(aNet->GetPlayerMutable(0).mNick, aNet->mConfig.mNick);
		aNet->SendLobbyState();
	}
}
