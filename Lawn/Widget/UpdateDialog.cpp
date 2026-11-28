#include "UpdateDialog.h"
#include "../ModText.h"
#include "../Net/NetCommon.h"
#include "GameButton.h"
#include "NetUi.h"
#include "../../LawnApp.h"
#include "../../Resources.h"
#include "../../SexyAppFramework/WidgetManager.h"
#include "../../Sexy.TodLib/TodStringFile.h"
#include <algorithm>
#include <cstring>
#include <utility>

namespace
{
using LawnUpdate::Phase;
using View = UpdateDialogOptions::View;

// Bootstrap labels keep the language dialog readable before its pack is installed.
// Keys and translations match the downloadable ModText dictionary.
struct Label { const char* key; const char* russian; const char* english; };
constexpr Label kLabels[] = {
    {"update.title", "Обновление игры", "Game update"}, {"language.title", "Язык игры", "Game language"},
    {"update.check", "Проверить", "Check"}, {"update.download", "Скачать", "Download"},
    {"update.install", "Обновить", "Update"}, {"update.restart", "Перезапустить", "Restart"},
    {"update.retry", "Повторить", "Retry"}, {"update.cancel", "Отменить", "Cancel"},
    {"update.close", "Закрыть", "Close"}, {"update.later", "Позже", "Later"},
    {"update.release", "Открыть GitHub", "Open GitHub"}, {"language.selected", "выбран", "selected"},
    {"update.idle", "Проверка обновлений", "Check for updates"}, {"update.checking", "Проверяем обновления…", "Checking for updates…"},
    {"update.current", "Установлена актуальная версия", "Your game is up to date"}, {"update.available", "Вышла новая версия", "A new version is available"},
    {"update.manual", "Доступна новая версия", "A new version is available"}, {"update.downloading", "Загружаем файлы…", "Downloading files…"},
    {"update.preparing", "Проверяем загруженные файлы…", "Verifying downloaded files…"}, {"update.ready", "Обновление готово", "Update ready"},
    {"language.ready", "Языковой пакет готов", "Language pack ready"}, {"update.applying", "Перезапускаем игру…", "Restarting the game…"},
    {"update.cancelled", "Загрузка отменена", "Download cancelled"}, {"update.failed", "Не удалось завершить действие", "Could not complete the action"},
    {"language.choose", "Выберите язык", "Choose a language"}, {"language.other_job", "Дождитесь текущей загрузки", "Please wait for the current download"},
    {"language.unavailable", "Английский пакет пока недоступен", "The English pack is not available yet"},
    {"update.idle_body", "Проверьте, появилась ли новая версия игры.", "Check whether a new game version is available."},
    {"update.checking_body", "Игра остаётся доступна после закрытия этого окна.", "You can close this window and continue using the game."},
    {"update.current_body", "Новых обновлений для этой сборки не найдено.", "No newer update was found for this build."},
    {"update.available_body", "Скачайте обновление. Установить его можно сразу или при следующем запуске игры.", "Download the update. You can install it now or the next time you start the game."},
    {"update.manual_body", "Эта версия доступна на странице релиза. Откройте GitHub, чтобы скачать её.", "This version is available on its release page. Open GitHub to download it."},
    {"update.downloading_body", "Можно закрыть окно: загрузка продолжится. Кнопка «Отменить» остановит её.", "You can close this window: the download will continue. Cancel stops it."},
    {"update.preparing_body", "После проверки появится кнопка установки.", "The install button will appear after verification."},
    {"update.ready_body", "Файлы проверены. Кнопка «Обновить» установит их и перезапустит игру.", "The files are verified. Update will install them and restart the game."},
    {"language.ready_body", "Пакет проверен. Перезапустите игру, чтобы применить выбранный язык.", "The language pack is verified. Restart the game to apply it."},
    {"update.applying_body", "Подождите, пока игра завершит работу и запустится снова.", "Please wait while the game closes and starts again."},
    {"update.cancelled_body", "Можно повторить загрузку или закрыть окно.", "You can retry the download or close this window."},
    {"update.failed_body", "Проверьте подключение и повторите попытку.", "Check your connection and try again."},
    {"language.choose_body", "Язык изменится после перезапуска. Загруженные файлы сохраняются для повторного переключения.", "The language changes after a restart. Downloaded files are kept for future switches."},
    {"language.other_job_body", "Сейчас выполняется другое обновление. Вы сможете сменить язык после его завершения.", "Another update is in progress. You can change the language after it finishes."},
    {"language.unavailable_body", "Файлы английского языка ещё не доступны для загрузки. Русская версия продолжает работать.", "The English files are not available for download yet. The Russian version remains playable."},
    {"update.service_unavailable", "Проверка обновлений сейчас недоступна.", "Update checking is currently unavailable."},
    {"update.action_failed", "Действие не началось. Попробуйте ещё раз.", "The action did not start. Please try again."},
    {"update.menu_required", "Для установки вернитесь в главное меню.", "Return to the main menu before installing."},
    {"update.downloaded", "Загружено", "Downloaded"}, {"update.version", "Версия", "Version"},
    {"update.bytes", "Б", "B"}, {"update.kib", "КБ", "KB"}, {"update.mib", "МБ", "MB"}, {"update.gib", "ГБ", "GB"}
};

SexyString Fallback(const char* key,bool english=false)
{
    for(const auto& label:kLabels)if(std::strcmp(key,label.key)==0)return StringToSexyString(english?label.english:label.russian);
    return StringToSexyString(key);
}

class UpdateButton : public LawnStoneButton
{
public:
    UpdateButton(int id,ButtonListener* listener):LawnStoneButton(nullptr,id,listener){mHasAlpha=true;}
    void Draw(Graphics* g) override
    {if(!mBtnNoDraw)NetUi::StoneButton(g,Rect(0,0,mWidth,mHeight),mLabel,mIsDown&&mIsOver&&!mDisabled,mIsOver&&!mDisabled,mDisabled);}
};

const char* StatusKey(Phase phase)
{
    switch(phase)
    {
    case Phase::Checking:return "update.checking";
    case Phase::UpToDate:return "update.current";
    case Phase::Available:return "update.available";
    case Phase::ManualDownload:return "update.manual";
    case Phase::Downloading:return "update.downloading";
    case Phase::Preparing:return "update.preparing";
    case Phase::Ready:return "update.ready";
    case Phase::Applying:return "update.applying";
    case Phase::Cancelled:return "update.cancelled";
    case Phase::Failed:return "update.failed";
    default:return "update.idle";
    }
}
}

UpdateDialog::UpdateDialog(LawnApp* app,int dialogId,UpdateDialogOptions options):
    LawnDialog(app,dialogId,true,Fallback(options.view==View::Language?"language.title":"update.title"),_S(""),_S(""),Dialog::BUTTONS_NONE),
    mOptions(std::move(options)),mPrimary(std::make_unique<UpdateButton>(PRIMARY,this)),
    mCancel(std::make_unique<UpdateButton>(CANCEL,this)),mClose(std::make_unique<UpdateButton>(CLOSE,this)),
    mRussian(std::make_unique<UpdateButton>(RUSSIAN,this)),mEnglish(std::make_unique<UpdateButton>(ENGLISH,this))
{
    mDialogHeader=Text(mOptions.view==View::Language?"language.title":"update.title");
    const int edges=IMAGE_DIALOG_TOPLEFT->mWidth+IMAGE_DIALOG_TOPRIGHT->mWidth,tile=IMAGE_DIALOG_TOPMIDDLE->mWidth;
    const int width=edges+((620-edges+tile-1)/tile)*tile;
    const int caps=DIALOG_HEADER_OFFSET+IMAGE_DIALOG_TOPLEFT->mHeight+IMAGE_DIALOG_BOTTOMLEFT->mHeight,row=IMAGE_DIALOG_CENTERLEFT->mHeight;
    LawnApp::CenterDialog(this,width,caps+((470-caps+row-1)/row)*row);
    const int inner=mWidth-110;
    mPrimary->Resize(55,mHeight-84,inner-260,44);mCancel->Resize(mWidth-305,mHeight-84,120,44);mClose->Resize(mWidth-175,mHeight-84,120,44);
    mRussian->Resize(55,116,(inner-16)/2,44);mEnglish->Resize(55+(inner+16)/2,116,(inner-16)/2,44);
    Poll();
}

UpdateDialog::~UpdateDialog()=default;

SexyString UpdateDialog::Text(const char* key) const
{
    if(mOptions.view==View::Language)return Fallback(key,DisplayLocale()=="en");
    if(mOptions.text){const auto value=mOptions.text(key);if(!value.empty()&&value!=StringToSexyString(key))return value;}
    const auto localized=LawnModText::Text(key);if(localized!=StringToSexyString(key))return localized;
    return Fallback(key);
}

bool UpdateDialog::OwnJob() const
{return mSnapshot.kind==(mOptions.view==View::Language?LawnUpdate::ArtifactKind::Language:LawnUpdate::ArtifactKind::Game);}

bool UpdateDialog::Busy() const
{return mSnapshot.phase==Phase::Checking||mSnapshot.phase==Phase::Downloading||mSnapshot.phase==Phase::Preparing||mSnapshot.phase==Phase::Applying;}

void UpdateDialog::Poll()
{
    const auto previous=mSnapshot.phase;
    if(mOptions.service)mSnapshot=mOptions.service->GetSnapshot();
    if(previous!=mSnapshot.phase)mNotice.clear();
    if(OwnJob()&&!mSnapshot.locale.empty())mRequestedLocale=mSnapshot.locale;
    mLastPoll=GetTickCount();SyncButtons();
}

void UpdateDialog::SyncButtons()
{
    const bool language=mOptions.view==View::Language,available=mOptions.service&&!mExiting;
    mDialogHeader=Text(language?"language.title":"update.title");
    mRussian->SetVisible(language);mEnglish->SetVisible(language);
    mRussian->SetLabel(_S("Русский")+(mOptions.activeLocale=="ru"?_S(" (")+Text("language.selected")+_S(")"):_S("")));
    mEnglish->SetLabel(_S("English")+(mOptions.activeLocale=="en"?_S(" (")+Text("language.selected")+_S(")"):_S("")));
    mRussian->SetDisabled(!available||Busy()||mOptions.activeLocale=="ru"||(OwnJob()&&mSnapshot.phase==Phase::Ready&&mSnapshot.locale=="ru"));
    mEnglish->SetDisabled(!available||Busy()||!mOptions.englishLanguage||(mOptions.activeLocale=="en"&&LawnModText::Error().empty())||(OwnJob()&&mSnapshot.phase==Phase::Ready&&mSnapshot.locale=="en"));
    const char* primary="update.check";bool canPrimary=!language&&!Busy();
    if(OwnJob())
    {
        if(mSnapshot.phase==Phase::Available){primary="update.download";canPrimary=mSnapshot.hasPlan;}
        else if(mSnapshot.phase==Phase::ManualDownload){primary="update.release";canPrimary=!mSnapshot.releaseUrl.empty();}
        else if(mSnapshot.phase==Phase::Ready){primary=language?"update.restart":"update.install";canPrimary=true;}
        else if(mSnapshot.phase==Phase::Failed||mSnapshot.phase==Phase::Cancelled)
        {primary="update.retry";canPrimary=!language||mSnapshot.hasPlan||mRequestedLocale=="ru"||bool(mOptions.englishLanguage);}
    }
    mPrimary->SetLabel(Text(primary));mPrimary->SetDisabled(!available||!canPrimary);
    mCancel->SetLabel(Text("update.cancel"));mCancel->SetDisabled(!available||!OwnJob()||!Busy()||mSnapshot.phase==Phase::Applying);
    mClose->SetLabel(Text(OwnJob()&&mSnapshot.phase==Phase::Ready?"update.later":"update.close"));
    mClose->SetDisabled(mExiting||mSnapshot.phase==Phase::Applying);
}

void UpdateDialog::AddedToManager(WidgetManager* manager)
{
    LawnDialog::AddedToManager(manager);
    for(auto* button:{mPrimary.get(),mCancel.get(),mClose.get(),mRussian.get(),mEnglish.get()})AddWidget(button);
}
void UpdateDialog::RemovedFromManager(WidgetManager* manager)
{
    for(auto* button:{mPrimary.get(),mCancel.get(),mClose.get(),mRussian.get(),mEnglish.get()})RemoveWidget(button);
    LawnDialog::RemovedFromManager(manager);
}
void UpdateDialog::Update()
{
    LawnDialog::Update();
    if(GetTickCount()-mLastPoll>=100)Poll();
}

void UpdateDialog::Draw(Graphics* g)
{
    LawnDialog::Draw(g);
    const bool language=mOptions.view==View::Language,own=OwnJob();
    const char* status=StatusKey(mSnapshot.phase);
    if(language&&!own)status=Busy()?"language.other_job":mOptions.englishLanguage?"language.choose":"language.unavailable";
    else if(language&&mSnapshot.phase==Phase::Idle)status="language.choose";
    else if(language&&mSnapshot.phase==Phase::Ready)status="language.ready";
    const int titleY=language?192:134;
    NetUi::Literal(g,FONT_BRIANNETOD12,NetUi::Fit(FONT_BRIANNETOD12,Text(status),mWidth-120),mWidth/2,titleY,NetUi::Cream(),0);
    SexyString body;
    if(!mOptions.service)body=Text("update.service_unavailable");
    else if(!mNotice.empty())body=mNotice;
    else body=Text((std::string(status)+"_body").c_str());
    const Rect bodyBox(55,titleY+16,mWidth-110,language?62:106);
    g->PushState();g->ClipRect(bodyBox);TodDrawStringWrappedHelper(g,body,bodyBox,FONT_BRIANNETOD12,NetUi::Cream(),DS_ALIGN_CENTER,true);g->PopState();
    if(own&&!mSnapshot.tag.empty()&&!language)
        NetUi::Literal(g,FONT_BRIANNETOD12,NetUi::Fit(FONT_BRIANNETOD12,Text("update.version")+_S(": ")+StringToSexyString(mSnapshot.tag),mWidth-120),mWidth/2,mHeight-187,NetUi::Cream(),0);
    if(own&&(mSnapshot.totalBytes||mSnapshot.receivedBytes)&&
        (mSnapshot.phase==Phase::Downloading||mSnapshot.phase==Phase::Preparing||mSnapshot.phase==Phase::Ready))
    {
        const long double fraction=mSnapshot.phase==Phase::Ready?1.0L:mSnapshot.totalBytes?std::clamp(static_cast<long double>(mSnapshot.receivedBytes)/mSnapshot.totalBytes,0.0L,1.0L):0.0L;
        // Use the TitleScreen artwork at its native size and original offsets.
        const int barX=(mWidth-IMAGE_LOADBAR_DIRT->GetWidth())/2,grassY=mHeight-190;
        g->DrawImage(IMAGE_LOADBAR_DIRT,barX,grassY+18);
        g->PushState();g->ClipRect(barX-2,grassY,static_cast<int>(IMAGE_LOADBAR_GRASS->GetWidth()*fraction),IMAGE_LOADBAR_GRASS->GetHeight());
        g->DrawImage(IMAGE_LOADBAR_GRASS,barX-2,grassY);g->PopState();
        const auto bytes=[&](uint64_t count)
        {
            const char* unit="update.bytes";double value=static_cast<double>(count);
            if(count>=1073741824ULL){unit="update.gib";value/=1073741824.;}
            else if(count>=1048576){unit="update.mib";value/=1048576.;}
            else if(count>=1024){unit="update.kib";value/=1024.;}
            return StrFormat(_S("%.1f "),value)+Text(unit);
        };
        const SexyString progress=mSnapshot.totalBytes?bytes(mSnapshot.receivedBytes)+_S(" / ")+bytes(mSnapshot.totalBytes):Text("update.downloaded")+_S(": ")+bytes(mSnapshot.receivedBytes);
        NetUi::Literal(g,FONT_BRIANNETOD12,progress,mWidth/2,grassY+51,NetUi::Cream(),0);
    }
}

void UpdateDialog::SelectLanguage(const char* locale)
{
    if(!mOptions.service||Busy()||mExiting)return;
    mNotice.clear();mRequestedLocale=locale;
    const bool started=mRequestedLocale=="ru"?mOptions.service->PrepareRussianLanguage():
        mOptions.englishLanguage&&mOptions.service->StartDownload(*mOptions.englishLanguage);
    if(!started)mNotice=Text("update.action_failed");Poll();
}

void UpdateDialog::PrimaryAction()
{
    if(!mOptions.service||mExiting||mPrimary->mDisabled)return;
    mNotice.clear();bool started=false;
    if(OwnJob()&&mSnapshot.phase==Phase::Ready)
    {
        if(mApp->mBoard||mApp->mGameScene!=SCENE_MENU){mNotice=Text("update.menu_required");return;}
        std::string error;
        if(!mOptions.service->LaunchInstallAndRestart(error))
        {LawnNet::NetTrace("Update install launch failed: %s",error.c_str());mNotice=Text("update.action_failed");return;}
        mExiting=true;SyncButtons();mApp->CloseRequestAsync();return;
    }
    if(OwnJob()&&mSnapshot.phase==Phase::ManualDownload)
    {mApp->OpenURL(mSnapshot.releaseUrl,false);return;}
    if(mOptions.view==View::Language)
    {
        if(mRequestedLocale=="ru")started=mOptions.service->PrepareRussianLanguage();
        else if(mSnapshot.hasPlan&&OwnJob())started=mOptions.service->DownloadAvailable();
        else if(mOptions.englishLanguage)started=mOptions.service->StartDownload(*mOptions.englishLanguage);
    }
    else if(OwnJob()&&mSnapshot.hasPlan&&(mSnapshot.phase==Phase::Available||mSnapshot.phase==Phase::Failed||mSnapshot.phase==Phase::Cancelled))
        started=mOptions.service->DownloadAvailable();
    else started=mOptions.service->StartCheck();
    if(!started)mNotice=Text("update.action_failed");Poll();
}

void UpdateDialog::Close()
{if(!mExiting&&mSnapshot.phase!=Phase::Applying)mApp->KillDialog(mId);}
void UpdateDialog::ButtonDepress(int id)
{
    if(id==CLOSE)Close();
    else if(id==CANCEL&&mOptions.service&&!mCancel->mDisabled){mOptions.service->Cancel();Poll();}
    else if(id==PRIMARY)PrimaryAction();
    else if(id==RUSSIAN&&!mRussian->mDisabled)SelectLanguage("ru");
    else if(id==ENGLISH&&!mEnglish->mDisabled)SelectLanguage("en");
}
void UpdateDialog::KeyDown(KeyCode key)
{if(key==KEYCODE_ESCAPE)Close();else if(key==KEYCODE_RETURN||key==KEYCODE_SPACE)PrimaryAction();}
