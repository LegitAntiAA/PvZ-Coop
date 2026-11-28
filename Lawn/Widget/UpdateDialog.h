#pragma once

#include "LawnDialog.h"
#include "../Update/UpdateService.h"
#include <memory>
#include <optional>

// The application owns the service and supplies verified language metadata.
// A resolver can read the local ModText dictionary; it must not capture a widget.
struct UpdateDialogOptions
{
    enum class View { Game, Language };
    LawnUpdate::UpdateService* service = nullptr;
    View view = View::Game;
    std::string activeLocale = "ru";
    std::optional<LawnUpdate::ArtifactPlan> englishLanguage;
    SexyString (*text)(const char* key) = nullptr;
};

class UpdateDialog : public LawnDialog
{
    enum { PRIMARY = 100, CANCEL, CLOSE, RUSSIAN, ENGLISH };
    UpdateDialogOptions mOptions;
    LawnUpdate::Snapshot mSnapshot;
    std::unique_ptr<LawnStoneButton> mPrimary, mCancel, mClose, mRussian, mEnglish;
    SexyString mNotice;
    std::string mRequestedLocale;
    uint32_t mLastPoll = 0;
    bool mExiting = false;

    SexyString Text(const char* key) const;
    bool OwnJob() const;
    bool Busy() const;
    void Poll();
    void SyncButtons();
    void PrimaryAction();
    void SelectLanguage(const char* locale);
    void Close();

public:
    UpdateDialog(LawnApp* app, int dialogId, UpdateDialogOptions options);
    ~UpdateDialog() override;
    const std::string& DisplayLocale() const { return mRequestedLocale.empty()?mOptions.activeLocale:mRequestedLocale; }
    void AddedToManager(Sexy::WidgetManager*) override;
    void RemovedFromManager(Sexy::WidgetManager*) override;
    void Update() override;
    void Draw(Sexy::Graphics*) override;
    void ButtonDepress(int id) override;
    void KeyDown(Sexy::KeyCode) override;
};
