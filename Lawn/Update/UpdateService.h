#pragma once

#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace LawnUpdate
{
enum class ArtifactKind { Game, Language };
enum class Phase { Idle, Checking, UpToDate, Available, ManualDownload, Downloading,
    Preparing, Ready, Applying, Cancelled, Failed };

struct BuildIdentity
{
    std::string buildId, commit, architecture = "Win32";
    uint64_t buildUtcMs = 0;
};

struct DownloadFile
{
    std::string name, url, sha256;
    uint64_t size = 0;
    // Optional reusable language file below languages/en/, never a live game file.
    std::string cachePath;
};

struct InstallFile
{
    std::string path, source, sha256;
    uint64_t size = 0;
};

struct ArtifactPlan
{
    int schema = 1;
    ArtifactKind kind = ArtifactKind::Game;
    uint64_t releaseId = 0;
    std::string tag, releaseUrl;
    BuildIdentity build;
    std::string archive; // Empty means direct language files; otherwise a downloaded ZIP name.
    std::string locale; // Language jobs: en or ru.
    std::vector<DownloadFile> downloads;
    std::vector<InstallFile> files;
};

struct Options
{
    std::filesystem::path installRoot;
    BuildIdentity current;
    std::string repository = "LegitAntiAA/PvZ-Coop";
    std::string apiBaseUrl = "https://api.github.com";
    std::filesystem::path helperRelativePath = L"tools/ApplyUpdate.ps1";
};

struct Snapshot
{
    Phase phase = Phase::Idle;
    ArtifactKind kind = ArtifactKind::Game;
    uint64_t receivedBytes = 0, totalBytes = 0;
    std::string tag, releaseUrl, locale, message;
    bool hasPlan = false;
    ArtifactPlan plan;
};

// Shared policy/parser seams. No application, renderer, Board or network state.
bool SafeRelativePath(std::string_view path);
bool ParseArtifactManifest(std::string_view json, ArtifactPlan& result, std::string& error);
bool ValidateArtifactPlan(const ArtifactPlan&, const Options&, std::string& error);
bool IsNewerBuild(const BuildIdentity& local, const ArtifactPlan& remote, uint64_t installedReleaseId);
std::wstring QuoteWindowsArgument(std::wstring_view argument);
enum class RecoveryResult { NotNeeded, Launched, Failed };
// Call before mounting game assets. On Launched, exit normally; the helper rolls back/restarts.
RecoveryResult RecoverPendingInstall(const Options&, std::string& error);

// One app-owned serial worker. The caller polls value snapshots on the UI thread.
// LaunchInstallAndRestart launches the fixed helper; the caller then exits normally.
class UpdateService
{
public:
    explicit UpdateService(Options options);
    ~UpdateService();
    UpdateService(const UpdateService&) = delete;
    UpdateService& operator=(const UpdateService&) = delete;

    bool StartCheck(); // Restores a verified completed job before checking GitHub.
    bool StartDownload(const ArtifactPlan&);
    bool DownloadAvailable();
    bool PrepareRussianLanguage(); // Uses the saved languages/ru/main.pak; no network.
    Snapshot GetSnapshot() const;
    void Cancel();
    bool LaunchInstallAndRestart(std::string& error);
    void Shutdown();

private:
    struct Impl;
    std::unique_ptr<Impl> mImpl;
};
}
