#pragma once

#include <string>
#include <optional>

namespace FSutils
{
    using OptionalString = std::optional <std::string>;

    OptionalString getHomeDir();
    OptionalString getPicturesDir();
    OptionalString getNewestFile(const std::string& path);
    OptionalString getNewestPicture();
    std::string getFileExtension(const std::string& path);
}
