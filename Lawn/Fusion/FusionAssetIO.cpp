#include "FusionAssetIO.h"
#include "../../third_party/nlohmann/json.hpp"
#include <zlib.h>
#include <array>
#include <cctype>
#include <cstdint>
#include <fstream>
#include <map>
#include <mutex>
#include <set>
#include <stdexcept>
#include <system_error>

namespace LawnFusion
{
namespace
{
constexpr size_t kMaximumAssetBytes = 128u * 1024u * 1024u;
constexpr char kCompactAssetFormat[] = "PvZCoop/FusionCompactAssetFormat/1";

bool IsMissing(const std::filesystem::path& path)
{
    std::error_code error;
    const auto status = std::filesystem::status(path, error);
    return status.type() == std::filesystem::file_type::not_found &&
        (!error || error == std::errc::no_such_file_or_directory || error == std::errc::not_a_directory);
}

bool IsRegular(const std::filesystem::path& path)
{
    std::error_code error;
    return std::filesystem::is_regular_file(path, error) && !error;
}

std::string ReadPlain(const std::filesystem::path& path)
{
    std::ifstream input(path, std::ios::binary | std::ios::ate);
    if (!input) throw std::runtime_error("cannot open Fusion asset: " + path.string());
    const auto length = input.tellg();
    if (length < 0 || static_cast<uint64_t>(length) > kMaximumAssetBytes)
        throw std::runtime_error("Fusion asset exceeds supported size: " + path.string());
    std::string bytes(static_cast<size_t>(length), '\0');
    input.seekg(0);
    if (!bytes.empty() && !input.read(bytes.data(), static_cast<std::streamsize>(bytes.size())))
        throw std::runtime_error("cannot read Fusion asset: " + path.string());
    if (input.peek() != std::char_traits<char>::eof())
        throw std::runtime_error("Fusion asset changed during read: " + path.string());
    return bytes;
}

std::string PoolKey(std::string name)
{
    for (char& value : name) value = static_cast<char>(std::tolower(static_cast<unsigned char>(value)));
    return name;
}

struct CompactPolicy
{
    bool active = false;
    std::set<std::string> textures;
    std::map<std::string, std::string> aliases;
};

const CompactPolicy& PolicyFor(const std::filesystem::path& fusion)
{
    // Updates replace assets only while the game is closed. Cache both compact
    // and ordinary roots, so texture admission performs no repeated disk reads.
    static std::mutex mutex;
    static std::map<std::filesystem::path, CompactPolicy> policies;
    const auto root = std::filesystem::absolute(fusion).lexically_normal();
    std::lock_guard<std::mutex> lock(mutex);
    const auto found = policies.find(root);
    if (found != policies.end()) return found->second;
    CompactPolicy policy;
    const auto marker = root / "compact-assets.json";
    if (!IsMissing(marker))
    {
        if (!IsRegular(marker)) throw std::runtime_error("invalid Fusion compact asset marker");
        const auto metadata = nlohmann::json::parse(ReadPlain(marker));
        if (metadata.at("schema") != 1 || !metadata.at("sharedTextureFiles").is_array())
            throw std::runtime_error(std::string(kCompactAssetFormat) + ": unsupported Fusion compact asset marker");
        for (const auto& entry : metadata.at("sharedTextureFiles"))
        {
            const auto name = entry.get<std::string>();
            if (name.empty() || name.find_first_of("/\\:") != std::string::npos ||
                name.find('\0') != std::string::npos || std::filesystem::path(name).extension() != ".png" ||
                !policy.textures.insert(PoolKey(name)).second)
                throw std::runtime_error("invalid Fusion compact texture filename");
        }
        if (metadata.contains("textureAliases"))
        {
            const auto& aliases = metadata.at("textureAliases");
            if (!aliases.is_object()) throw std::runtime_error("invalid Fusion compact texture aliases");
            const std::string prefix = "almanac/portraits/textures/";
            for (auto entry = aliases.begin(); entry != aliases.end(); ++entry)
            {
                const auto& key = entry.key();
                const auto name = key.substr((std::min)(prefix.size(), key.size()));
                const auto target = entry.value().get<std::string>();
                if (key.compare(0, prefix.size(), prefix) != 0 || name.empty() ||
                    name.find_first_of("/\\:") != std::string::npos || name.find('\0') != std::string::npos ||
                    std::filesystem::path(name).extension() != ".png" ||
                    !policy.textures.count(PoolKey(target)))
                    throw std::runtime_error("invalid Fusion compact texture alias");
                policy.aliases.emplace(key, target);
            }
        }
        policy.active = true;
    }
    return policies.emplace(root, std::move(policy)).first->second;
}

std::string InflateGzip(const std::string& encoded)
{
    z_stream stream{};
    if (inflateInit2(&stream, 15 + 16) != Z_OK)
        throw std::runtime_error("cannot initialize Fusion gzip reader");
    struct End { z_stream* stream; ~End() { inflateEnd(stream); } } end{&stream};
    stream.next_in = reinterpret_cast<Bytef*>(const_cast<char*>(encoded.data()));
    stream.avail_in = static_cast<uInt>(encoded.size());
    std::array<char, 65536> buffer;
    std::string result;
    for (;;)
    {
        stream.next_out = reinterpret_cast<Bytef*>(buffer.data());
        stream.avail_out = static_cast<uInt>(buffer.size());
        const int status = inflate(&stream, Z_NO_FLUSH);
        const size_t count = buffer.size() - stream.avail_out;
        if (count > kMaximumAssetBytes - result.size())
            throw std::runtime_error("inflated Fusion asset exceeds supported size");
        result.append(buffer.data(), count);
        if (status == Z_STREAM_END)
        {
            if (stream.avail_in) throw std::runtime_error("trailing data in Fusion gzip asset");
            return result; // Gzip trailer CRC and original length have been validated by zlib.
        }
        if (status != Z_OK || (!count && !stream.avail_in))
            throw std::runtime_error("corrupt or truncated Fusion gzip asset");
    }
}
}

std::filesystem::path ResolveFusionAssetPath(const std::filesystem::path& path)
{
    const bool missing = IsMissing(path);
    if (!missing && !IsRegular(path)) return path;
    auto compressed = path;
    compressed += ".gz";
    const auto pilot = path.parent_path().parent_path();
    const auto fusion = pilot.parent_path();
    if (path.filename() == "animation.json" && pilot.filename() == "pilot" && fusion.filename() == "fusion" &&
        PolicyFor(fusion).active && IsRegular(compressed))
        return compressed;
    if (!missing) return path;
    return IsRegular(compressed) ? compressed : path;
}

bool FusionAssetFileExists(const std::filesystem::path& path)
{
    return IsRegular(ResolveFusionAssetPath(path));
}

std::string ReadFusionAssetText(const std::filesystem::path& path)
{
    const auto actual = ResolveFusionAssetPath(path);
    auto bytes = ReadPlain(actual);
    return actual.extension() == ".gz" ? InflateGzip(bytes) : bytes;
}

std::filesystem::path ResolveFusionTexturePath(const std::filesystem::path& path)
{
    // Only admitted pilot textures and exact portrait aliases use the pool.
    // Without a compact marker local files win. Compact aliases may override
    // stale local copies left by older installations.
    const bool missing = IsMissing(path);
    if ((!missing && !IsRegular(path)) || path.extension() != ".png") return path;
    const auto logical = path.lexically_normal();
    const auto textures = logical.parent_path();
    const auto portraits = textures.parent_path();
    const auto almanac = portraits.parent_path();
    const auto portraitFusion = almanac.parent_path();
    if (textures.filename() == "textures" && portraits.filename() == "portraits" &&
        almanac.filename() == "almanac" && portraitFusion.filename() == "fusion")
    {
        const auto& policy = PolicyFor(portraitFusion);
        const auto alias = policy.aliases.find("almanac/portraits/textures/" + logical.filename().string());
        if (policy.active && alias != policy.aliases.end())
        {
            const auto shared = portraitFusion / "shared-textures" / alias->second;
            if (IsRegular(shared)) return shared;
        }
        return path;
    }
    const auto pilot = textures.parent_path().parent_path();
    const auto fusion = pilot.parent_path();
    if (textures.filename() != "textures" || pilot.filename() != "pilot" || fusion.filename() != "fusion")
        return path;
    const auto shared = fusion / "shared-textures" / path.filename();
    const auto& policy = PolicyFor(fusion);
    if (policy.active)
        return policy.textures.count(PoolKey(path.filename().string())) && IsRegular(shared) ? shared : path;
    if (!missing) return path;
    return IsRegular(shared) ? shared : path;
}

FusionAssetInputStream::FusionAssetInputStream(const std::filesystem::path& path, std::ios::openmode)
    : std::istringstream(std::ios::in | std::ios::binary)
{
    try { str(ReadFusionAssetText(path)); }
    catch (...) { setstate(std::ios::failbit); }
}
}
