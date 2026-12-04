#pragma once
#include <filesystem>
#include <sstream>
#include <string>

namespace LawnFusion
{
// Compact packages preserve the original decompressed bytes and model hashes.
std::string ReadFusionAssetText(const std::filesystem::path& path);
bool FusionAssetFileExists(const std::filesystem::path& path);
std::filesystem::path ResolveFusionAssetPath(const std::filesystem::path& path);
std::filesystem::path ResolveFusionTexturePath(const std::filesystem::path& path);

// Same input/seek/failbit contract used by existing model readers.
class FusionAssetInputStream : public std::istringstream
{
public:
    explicit FusionAssetInputStream(const std::filesystem::path& path,
        std::ios::openmode mode = std::ios::in);
};
}
