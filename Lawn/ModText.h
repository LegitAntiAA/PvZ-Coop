#pragma once

#include "../SexyAppFramework/Common.h"
#include <filesystem>
#include <string>

// Local presentation only. Initialize and lookups run on the main thread;
// neither room state nor user-authored names/chat pass through this service.
namespace LawnModText
{
bool Initialize(const std::filesystem::path& installRoot, std::string& error);
const std::string& Locale();
// User-facing Russian fallback notice. Initialize's error contains diagnostics.
const std::string& Error();
std::filesystem::path EnglishAlmanacPath();
size_t RequiredKeyCount();
SexyString Text(const char* key);
// Call explicitly at a known UI literal, never on arbitrary rendered text.
SexyString FromLiteral(const SexyString& original);
}
