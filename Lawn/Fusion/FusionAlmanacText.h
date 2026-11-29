#ifndef LAWN_FUSION_ALMANAC_TEXT_H
#define LAWN_FUSION_ALMANAC_TEXT_H

#include "FusionPortraitCache.h"
#include <memory>
#include <string>

namespace LawnFusion
{
// Convert Unity text styles into the native Almanac color vocabulary.
std::string FusionAlmanacRichText(const std::string& source);

struct FusionAlmanacTranslation
{
    std::string nameUtf8;
    std::string infoUtf8;
    std::string loreUtf8;
    std::string costUtf8;
};

// Verified translations are presentation-only. English is admitted as a complete
// catalog; FindRussian remains available to the existing Russian smoke seams.
class FusionAlmanacTextProvider
{
public:
    FusionAlmanacTextProvider();
    ~FusionAlmanacTextProvider();
    FusionAlmanacTextProvider(const FusionAlmanacTextProvider&) = delete;
    FusionAlmanacTextProvider& operator=(const FusionAlmanacTextProvider&) = delete;

    bool Load(const std::string& catalogDirectory, std::string& error);
    bool LoadLocalized(const std::string& catalogDirectory, const std::string& locale,
        const std::string& englishJsonFile, std::string& error);
    const FusionAlmanacTranslation* Find(FusionPortraitGroup group, uint16_t id,
        bool* english = nullptr) const;
    const FusionAlmanacTranslation* FindRussian(FusionPortraitGroup group, uint16_t id) const;

private:
    struct Impl;
    std::unique_ptr<Impl> mImpl;
};
}

#endif
