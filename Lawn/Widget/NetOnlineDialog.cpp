#include "NetOnlineDialog.h"
#include "../ModText.h"
#include "GameButton.h"
#include "../../LawnApp.h"
#include "../../Resources.h"
#include "../Net/NetManager.h"
#include "../../SexyAppFramework/EditWidget.h"
#include "../../SexyAppFramework/ListWidget.h"
#include "../../SexyAppFramework/WidgetManager.h"
#include "../../SexyAppFramework/Font.h"
#include "../../SexyAppFramework/DDImage.h"
#include "../../Sexy.TodLib/TodStringFile.h"
#include "NetUi.h"

using namespace LawnNet;

namespace
{
SexyString FitOnlineText(const SexyString& theText, int theWidth)
{ return NetUi::Fit(FONT_BRIANNETOD12, theText, theWidth); }

SexyString OnlineFailure(NetManager* theNet, const SexyString& theFallback)
{
    NetOnline* anOnline = theNet->GetOnline();
    const std::string aDetail = anOnline ? anOnline->GetLastErrorMessage() : std::string();
    return aDetail.empty() ? theFallback : LawnModText::FromLiteral(StringToSexyString(aDetail));
}

SexyString RoomError(const std::string& theCode)
{
    if (theCode == "wrong-password") return LawnModText::Text("ui.that_password_is_incorrect_please_try_again");
    if (theCode == "room-full") return LawnModText::Text("ui.this_room_is_full_choose_another_room_or_refresh");
    if (theCode == "room-not-found") return LawnModText::Text("ui.this_room_has_closed_refresh_to_find_another");
    if (theCode == "version-mismatch") return LawnModText::Text("ui.this_room_uses_a_different_mod_version");
    if (theCode == "rate-limit" || theCode == "password-retry-later") return LawnModText::Text("ui.please_wait_a_moment_before_trying_again");
    if (theCode == "directory-full") return LawnModText::Text("ui.online_rooms_are_busy_please_try_again_shortly");
    if (theCode == "direct-connection-failed") return LawnModText::Text("ui.could_not_reach_this_room_try_again_or_another_network");
    return LawnModText::Text("ui.the_room_could_not_be_opened_please_try_again");
}
}

class NetOnlineDialog::RoomList : public ListWidget
{
    NetOnlineDialog* mOwner;
public:
    explicit RoomList(NetOnlineDialog* theOwner) : ListWidget(204, FONT_BRIANNETOD12, theOwner), mOwner(theOwner) {}
    void Draw(Graphics* g) override
    {
        for (int i = 0; i < GetLineCount(); ++i)
        {
            const NetOnlineRoom& aRoom = mOwner->mRooms[mOwner->mPage * mOwner->mRowsPerPage + i];
            const Rect aRect(0, i * mItemHeight, mWidth, mItemHeight - 4);
            NetUi::Paper(g, mOwner->mPaperImage, aRect);
            if (i == mSelectIdx || i == mHiliteIdx)
            {
                g->SetColor(i == mSelectIdx ? Color(80, 125, 42) : Color(183, 124, 40));
                g->DrawRect(2, aRect.mY + 2, mWidth - 5, aRect.mHeight - 5);
                if (i == mSelectIdx) g->DrawRect(3, aRect.mY + 3, mWidth - 7, aRect.mHeight - 7);
            }
            NetUi::Literal(g, FONT_BRIANNETOD16,
                NetUi::Fit(FONT_BRIANNETOD16, StringToSexyString(aRoom.mName), mWidth - 120),
                13, aRect.mY + 18, NetUi::Ink());
            TodDrawString(g, StrFormat(_S("%d / %d"), aRoom.mPlayers, aRoom.mMaxPlayers),
                mWidth - 13, aRect.mY + 18, FONT_BRIANNETOD16, NetUi::Ink(), DS_ALIGN_RIGHT);
            const SexyString aHost = LawnModText::Text("ui.host") + StringToSexyString(aRoom.mHost);
            TodDrawString(g, FitOnlineText(aHost, mWidth - 175), 13, aRect.mY + 34,
                FONT_BRIANNETOD12, NetUi::MutedInk(), DS_ALIGN_LEFT);
            const SexyString aState = aRoom.mPlayers >= aRoom.mMaxPlayers ? LawnModText::Text("ui.full") :
                aRoom.mPlaying ? LawnModText::Text("ui.playing") : aRoom.mHasPassword ? LawnModText::Text("ui.password") : LawnModText::Text("ui.open_lobby");
            TodDrawString(g, aState, mWidth - 13, aRect.mY + 34,
                FONT_BRIANNETOD12, NetUi::MutedInk(), DS_ALIGN_RIGHT);
        }
    }
};

namespace
{
class OnlineButton : public LawnStoneButton
{
public:
    OnlineButton(int id, ButtonListener* listener, const SexyString& label) : LawnStoneButton(nullptr, id, listener)
    { SetLabel(label); mHasAlpha = true; mHasTransparencies = true; }
    void Draw(Graphics* g) override
    {
        if (!mBtnNoDraw)
            NetUi::StoneButton(g, Rect(0, 0, mWidth, mHeight), mLabel,
                mIsDown && mIsOver && !mDisabled, mIsOver && !mDisabled, mDisabled);
    }
};
}

NetOnlineDialog::NetOnlineDialog(LawnApp* theApp, bool theTutorialPreview) :
    LawnDialog(theApp, Dialogs::DIALOG_COOP_ONLINE, true, LawnModText::Text("ui.online_rooms"),
        _S(""), LawnModText::Text("ui.close"), Dialog::BUTTONS_FOOTER),
    mPage(0), mRowsPerPage(6), mMaxPlayers(4), mLastActionTick(0), mAttemptedRoom(false), mPendingAction(0)
{
    mPassword = new EditWidget(202, this);
    mCreatePassword = new EditWidget(205, this);
    mRoomName = new EditWidget(203, this);
    mPaperImage = mApp->GetImage(_S("images/Almanac_PlantCard"));
    for (EditWidget* anEdit : { mPassword, mCreatePassword, mRoomName })
    {
        anEdit->SetFont(FONT_BRIANNETOD12);
        anEdit->SetColor(EditWidget::COLOR_BKG, Color(248, 243, 219));
        anEdit->SetColor(EditWidget::COLOR_OUTLINE, Color(95, 80, 50));
        anEdit->SetColor(EditWidget::COLOR_TEXT, Color(35, 30, 20));
        anEdit->mBlinkDelay = 14;
    }
    mPassword->mMaxChars = 64;
    mPassword->mPasswordChar = '*';
    mCreatePassword->mMaxChars = 64;
    mCreatePassword->mPasswordChar = '*';
    mRoomName->mMaxChars = 32;
    mRoomName->SetText(StringToSexyString(theApp->mNetManager->mConfig.mNick) + LawnModText::Text("ui.s_room"));

    mRoomList = new RoomList(this);
    static int aListColors[][3] = {
        { 248, 243, 219 }, { 95, 80, 50 }, { 35, 30, 20 },
        { 225, 218, 180 }, { 85, 110, 60 }, { 255, 255, 235 }
    };
    mRoomList->SetColors(aListColors, 6);
    mRoomList->mItemHeight = 44;
    mRoomList->mDrawSelectWhenHilited = true;

    mConnect = new OnlineButton(REFRESH, this, LawnModText::Text("ui.refresh"));
    mJoin = new OnlineButton(JOIN, this, LawnModText::Text("ui.join_room"));
    mCreate = new OnlineButton(CREATE, this, LawnModText::Text("ui.create"));
    mCapacity = new OnlineButton(CAPACITY, this, LawnModText::Text("ui.4_players"));
    mPrevious = new OnlineButton(PREV, this, LawnModText::Text("ui.prev"));
    mNext = new OnlineButton(NEXT, this, LawnModText::Text("ui.next"));

    const int aFrameEdges = IMAGE_DIALOG_TOPLEFT->mWidth + IMAGE_DIALOG_TOPRIGHT->mWidth;
    const int aFrameTile = IMAGE_DIALOG_TOPMIDDLE->mWidth;
    const int aFrameWidth = aFrameEdges + ((760 - aFrameEdges + aFrameTile - 1) / aFrameTile) * aFrameTile;
    const int aFrameHeight = DIALOG_HEADER_OFFSET + IMAGE_DIALOG_TOPLEFT->mHeight +
        6 * IMAGE_DIALOG_CENTERLEFT->mHeight + IMAGE_DIALOG_BOTTOMLEFT->mHeight;
    Resize(0, 0, aFrameWidth, aFrameHeight);
    LawnApp::CenterDialog(this, mWidth, mHeight);
    mConnect->Resize(mWidth - 184, 104, 130, 30);
    mRoomList->Resize(40, 172, 445, 264);
    mPrevious->Resize(318, 142, 76, 26);
    mNext->Resize(406, 142, 76, 26);
    mPassword->Resize(145, 447, 180, 28);
    mJoin->Resize(345, 443, 140, 36);
    mRoomName->Resize(514, 212, 205, 30);
    mCreatePassword->Resize(514, 279, 205, 30);
    mCapacity->Resize(514, 326, 205, 34);
    mCreate->Resize(514, 380, 205, 40);
    if (!theTutorialPreview && !mApp->mNetManager->IsActive()) ButtonDepress(REFRESH);
}

NetOnlineDialog::~NetOnlineDialog()
{
    delete mPassword;
    delete mCreatePassword;
    delete mRoomName;
    delete mRoomList;
    delete mConnect;
    delete mJoin;
    delete mCreate;
    delete mCapacity;
    delete mPrevious;
    delete mNext;
    delete mPaperImage;
}

void NetOnlineDialog::AddedToManager(WidgetManager* theManager)
{
    LawnDialog::AddedToManager(theManager);
    Widget* aWidgets[] = { mPassword, mCreatePassword, mRoomName, mRoomList,
        mConnect, mJoin, mCreate, mCapacity, mPrevious, mNext };
    for (Widget* aWidget : aWidgets)
        AddWidget(aWidget);
}

void NetOnlineDialog::RemovedFromManager(WidgetManager* theManager)
{
    Widget* aWidgets[] = { mPassword, mCreatePassword, mRoomName, mRoomList,
        mConnect, mJoin, mCreate, mCapacity, mPrevious, mNext };
    for (Widget* aWidget : aWidgets)
        RemoveWidget(aWidget);
    LawnDialog::RemovedFromManager(theManager);
}

void NetOnlineDialog::RebuildRoomList()
{
    const int aPageCount = max(1, ((int)mRooms.size() + mRowsPerPage - 1) / mRowsPerPage);
    for (int i = 0; i < (int)mRooms.size(); ++i)
        if (mRooms[i].mId == mSelectedRoom) mPage = i / mRowsPerPage;
    mPage = max(0, min(mPage, aPageCount - 1));
    mRoomList->RemoveAll();
    mRoomList->SetVisible(!mRooms.empty());
    int aSelection = -1;
    for (int i = mPage * mRowsPerPage; i < (int)mRooms.size() && i < (mPage + 1) * mRowsPerPage; i++)
    {
        const NetOnlineRoom& aRoom = mRooms[i];
        SexyString aName = FitOnlineText(StringToSexyString(aRoom.mName), 330);
        SexyString aLine = aName + StrFormat(_S("   %d/%d   "), aRoom.mPlayers, aRoom.mMaxPlayers) +
            (aRoom.mHasPassword ? LawnModText::Text("ui.password") : LawnModText::Text("ui.open")) +
            (aRoom.mPlaying ? LawnModText::Text("ui.watch") : LawnModText::Text("ui.lobby"));
        const int anIndex = mRoomList->AddLine(aLine, false);
        if (aRoom.mId == mSelectedRoom)
            aSelection = anIndex;
    }
    if (aSelection < 0 && mRoomList->GetLineCount() > 0)
        aSelection = 0;
    mRoomList->SetSelect(aSelection);
    const int aGlobalIndex = mPage * mRowsPerPage + aSelection;
    mSelectedRoom = aSelection >= 0 && aGlobalIndex < (int)mRooms.size() ? mRooms[aGlobalIndex].mId : "";
    mPrevious->SetDisabled(mPage <= 0);
    mNext->SetDisabled(mPage >= aPageCount - 1);
    mPrevious->SetVisible(aPageCount > 1);
    mNext->SetVisible(aPageCount > 1);
}

void NetOnlineDialog::SyncRooms()
{
    NetOnline* anOnline = mApp->mNetManager->GetOnline();
    const std::vector<NetOnlineRoom> aRooms = anOnline ? anOnline->GetRooms() : std::vector<NetOnlineRoom>();
    std::string aStamp;
    for (const NetOnlineRoom& aRoom : aRooms)
        aStamp += aRoom.mId + '\n' + aRoom.mName + '\n' + std::to_string(aRoom.mPlayers) + '/' +
            std::to_string(aRoom.mMaxPlayers) + (aRoom.mHasPassword ? "P" : "O") +
            (aRoom.mPlaying ? "G" : "L");
    if (aStamp == mRoomsStamp && !mRoomsStamp.empty())
        return;
    mRoomsStamp = aStamp;
    mRooms = aRooms;
    for (int i = 0; i < (int)mRooms.size(); i++)
        if (mRooms[i].mId == mSelectedRoom)
            mPage = i / mRowsPerPage;
    RebuildRoomList();
}

void NetOnlineDialog::Update()
{
    LawnDialog::Update();
    NetManager* aNet = mApp->mNetManager;
    NetOnline* anOnline = aNet->GetOnline();
    const std::string aDetail = anOnline ? anOnline->GetLastErrorMessage() : std::string();
    if (!aDetail.empty() && (aDetail != mOnlineErrorStamp || mPendingAction))
    {
        mError = LawnModText::FromLiteral(StringToSexyString(aDetail));
        mPendingAction = 0;
    }
    mOnlineErrorStamp = aDetail;
    if (mPendingAction && anOnline && !anOnline->GetLastErrorCode().empty())
    {
        mError = RoomError(anOnline->GetLastErrorCode());
        mPendingAction = 0;
    }
    if (mPendingAction && (!anOnline || (!anOnline->IsConnected() && !anOnline->IsConnecting())))
    {
        mError = LawnModText::Text("ui.the_connection_was_interrupted_please_try_refresh");
        mPendingAction = 0;
    }
    int aRows = 6;
    if (!mError.empty())
    {
        Graphics aMeasure;
        const int aMessageHeight = TodDrawStringWrappedHelper(&aMeasure, mError, Rect(0, 0, 421, 600),
            FONT_BRIANNETOD12, NetUi::Ink(), DS_ALIGN_LEFT, false);
        aRows = max(1, min(5, (264 - aMessageHeight - 26) / 44));
    }
    if (aRows != mRowsPerPage)
    {
        mRowsPerPage = aRows;
        mRoomList->Resize(40, 172, 445, 44 * mRowsPerPage);
        RebuildRoomList();
    }
    if (mAttemptedRoom && ((anOnline && anOnline->IsHostingRoom() && !anOnline->GetRoomId().empty()) ||
        aNet->IsConnectedToHost()))
    {
        mApp->KillDialog(Dialogs::DIALOG_COOP_ONLINE);
        return;
    }
    SyncRooms();
    const bool aCanAct = anOnline && anOnline->IsConnected() && !aNet->IsActive() && !mPendingAction;
    mConnect->SetLabel(anOnline && anOnline->IsConnecting() ? LawnModText::Text("ui.searching") : LawnModText::Text("ui.refresh"));
    mConnect->SetDisabled(aNet->IsActive() || (anOnline && anOnline->IsConnecting()));
    mCreate->SetDisabled(!aCanAct);
    mCapacity->SetDisabled(!aCanAct);
    mCreate->SetLabel(mPendingAction == CREATE ? LawnModText::Text("ui.creating") : LawnModText::Text("ui.create"));
    const int aSelectedIndex = mPage * mRowsPerPage + mRoomList->mSelectIdx;
    const NetOnlineRoom* aSelected = aSelectedIndex >= 0 && aSelectedIndex < (int)mRooms.size() ? &mRooms[aSelectedIndex] : nullptr;
    mJoin->SetDisabled(!aCanAct || !aSelected || aSelected->mPlayers >= aSelected->mMaxPlayers);
    mJoin->SetLabel(mPendingAction == JOIN ? LawnModText::Text("ui.joining") :
        aSelected && aSelected->mPlaying ? LawnModText::Text("ui.watch_game") : LawnModText::Text("ui.join_room"));
    mCapacity->SetLabel(StrFormat(LawnModText::Text("ui.d_players").c_str(), mMaxPlayers));
    MarkDirty();
}

void NetOnlineDialog::Draw(Graphics* g)
{
    LawnDialog::Draw(g);
    const Color aText(240, 228, 190);
    NetUi::Paper(g, mPaperImage, Rect(494, 172, 245, 264));
    TodDrawString(g, StrFormat(LawnModText::Text("ui.rooms_d").c_str(), (int)mRooms.size()), 40, 161,
        FONT_BRIANNETOD16, aText, DS_ALIGN_LEFT);
    TodDrawString(g, LawnModText::Text("ui.create_a_room"), 616, 161, FONT_BRIANNETOD16, aText, DS_ALIGN_CENTER);
    TodDrawString(g, LawnModText::Text("ui.room_name"), 512, 202, FONT_BRIANNETOD12, NetUi::Ink(), DS_ALIGN_LEFT);
    TodDrawString(g, LawnModText::Text("ui.password_optional"), 512, 269, FONT_BRIANNETOD12, NetUi::Ink(), DS_ALIGN_LEFT);
    TodDrawString(g, LawnModText::Text("ui.password"), 40, 468, FONT_BRIANNETOD12, aText, DS_ALIGN_LEFT);
    NetOnline* anOnline = mApp->mNetManager->GetOnline();
    const SexyString aStatus = mApp->mNetManager->IsActive() ? LawnModText::Text("ui.leave_your_current_game_to_join_another_room") :
        mPendingAction == CREATE ? LawnModText::Text("ui.opening_your_new_room") :
        mPendingAction == JOIN ? LawnModText::Text("ui.joining_your_friend") :
        anOnline && anOnline->IsConnecting() ? LawnModText::Text("ui.looking_for_online_rooms") :
        anOnline && anOnline->IsConnected() ? LawnModText::Text("ui.choose_a_room_or_invite_friends_to_a_new_one") :
        LawnModText::Text("ui.online_play_is_unavailable_refresh_to_try_again");
    TodDrawString(g, FitOnlineText(mError.empty() ? aStatus : LawnModText::Text("ui.connection_needs_attention_see_the_message_below"), 550), 40, 139,
        FONT_BRIANNETOD12, mError.empty() ? aText : Color(255, 150, 130), DS_ALIGN_LEFT);
    if (!mError.empty())
    {
        const int aTop = mRoomList->mY + mRoomList->mHeight + 10;
        const Rect aNotice(40, aTop, 445, 436 - aTop);
        NetUi::Paper(g, mPaperImage, aNotice);
        TodDrawStringWrappedHelper(g, mError, Rect(aNotice.mX + 12, aNotice.mY + 8, aNotice.mWidth - 24, aNotice.mHeight - 16),
            FONT_BRIANNETOD12, Color(125, 42, 25), DS_ALIGN_LEFT, true);
    }
    if (mRooms.empty())
    {
        const Rect aListRect(mRoomList->mX, mRoomList->mY, mRoomList->mWidth, mRoomList->mHeight);
        NetUi::Paper(g, mPaperImage, aListRect);
        const int aCaptionY = aListRect.mY + aListRect.mHeight / 2 - 19;
        TodDrawString(g, anOnline && anOnline->IsConnecting() ? LawnModText::Text("ui.finding_your_neighbors") : LawnModText::Text("ui.no_rooms_yet"),
            aListRect.mX + aListRect.mWidth / 2, aCaptionY, FONT_BRIANNETOD16, NetUi::Ink(), DS_ALIGN_CENTER);
        TodDrawString(g, LawnModText::Text("ui.create_the_first_room_and_invite_a_friend"),
            aListRect.mX + aListRect.mWidth / 2, aCaptionY + 31, FONT_BRIANNETOD12, NetUi::MutedInk(), DS_ALIGN_CENTER);
    }
}

void NetOnlineDialog::CloseBrowser()
{
    NetManager* aNet = mApp->mNetManager;
    if (mAttemptedRoom && !aNet->IsActive())
        aNet->Disconnect();
    mApp->KillDialog(Dialogs::DIALOG_COOP_ONLINE);
}

void NetOnlineDialog::ButtonDepress(int theId)
{
    if (theId == 1000)
    {
        CloseBrowser();
        return;
    }
    if (theId == CAPACITY)
    {
        mMaxPlayers = mMaxPlayers == 4 ? 2 : mMaxPlayers + 1;
        return;
    }
    if (theId == PREV || theId == NEXT)
    {
        mPage += theId == PREV ? -1 : 1;
        mSelectedRoom.clear();
        RebuildRoomList();
        return;
    }
    const unsigned int aNow = GetTickCount();
    if (mLastActionTick && aNow - mLastActionTick < 500U)
        return;
    mLastActionTick = aNow;
    mError.clear();
    NetManager* aNet = mApp->mNetManager;
    NetOnline* anOnline = aNet->GetOnline();
    if (theId == REFRESH)
    {
        if (aNet->IsActive()) return;
        if (anOnline && anOnline->IsConnected())
            anOnline->RefreshRooms();
        else if (!aNet->ConnectOnlineDirectory())
            mError = OnlineFailure(aNet, LawnModText::Text("ui.online_play_is_unavailable_please_try_again"));
        return;
    }
    if (!anOnline || !anOnline->IsConnected())
    {
        mError = OnlineFailure(aNet, LawnModText::Text("ui.online_play_is_unavailable_please_try_refresh"));
        return;
    }
    if (mPendingAction || aNet->IsActive()) return;
    const std::string aPassword = SexyStringToStringFast(theId == CREATE ? mCreatePassword->mString : mPassword->mString);
    if (aPassword.size() > 64)
    {
        mError = LawnModText::Text("ui.that_password_is_too_long_please_shorten_it");
        return;
    }
    if (theId == CREATE)
    {
        std::string aName;
        if (!NetNormalizeUtf8(SexyStringToStringFast(mRoomName->mString), 64, 32, true, aName) || aName.empty())
        {
            mError = LawnModText::Text("ui.enter_a_room_name_up_to_32_characters");
            return;
        }
        mAttemptedRoom = aNet->CreateOnlineRoom(aName, aPassword, mMaxPlayers);
        if (mAttemptedRoom) mPendingAction = CREATE;
        if (!mAttemptedRoom)
            mError = OnlineFailure(aNet, LawnModText::Text("ui.could_not_create_the_room_please_try_again"));
    }
    else if (theId == JOIN && !mSelectedRoom.empty())
    {
        mAttemptedRoom = aNet->JoinOnlineRoom(mSelectedRoom, aPassword);
        if (mAttemptedRoom) mPendingAction = JOIN;
        if (!mAttemptedRoom)
            mError = OnlineFailure(aNet, LawnModText::Text("ui.could_not_join_the_room_check_password_capacity_and_status"));
    }
}

void NetOnlineDialog::ListClicked(int, int theIndex, int theClickCount)
{
    const int aGlobalIndex = mPage * mRowsPerPage + theIndex;
    if (theIndex < 0 || aGlobalIndex >= (int)mRooms.size())
        return;
    mRoomList->SetSelect(theIndex);
    mSelectedRoom = mRooms[aGlobalIndex].mId;
    if (theClickCount == 2)
        ButtonDepress(JOIN);
}

void NetOnlineDialog::EditWidgetText(int theId, const SexyString&)
{
    if (theId == 202)
        ButtonDepress(JOIN);
    else if (theId == 203 || theId == 205)
        ButtonDepress(CREATE);
}

void NetOnlineDialog::KeyDown(KeyCode theKey)
{
    if (theKey == KEYCODE_ESCAPE)
        CloseBrowser();
    else if (theKey == KEYCODE_RETURN)
        ButtonDepress(JOIN);
}
