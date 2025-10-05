#include "fsUtils.h"

#include <filesystem>
#include <algorithm>
#include <vector>
#include <cassert>

namespace
{
    namespace FS = std::filesystem;
    using OptionalPath = std::optional <FS::path>;
    using OptionalDirEntry = std::optional <FS::directory_entry>;

    std::string getAbsolutePath(FS::directory_entry file)
    {
        const auto& rootPath = file.path().root_path();
        const auto& relativePath = file.path().relative_path();
        return rootPath.string() + relativePath.string();
    }

    OptionalDirEntry getNewestFile(FS::directory_iterator dirIterator) // assuming nonempty
    {
        auto dirEntryCmp = [](const auto& a, const auto& b) {
            if (a.is_regular_file() != b.is_regular_file())
                return a.is_regular_file();
            else
                return a.last_write_time() > b.last_write_time();
        };

        auto newestFile = *dirIterator;

        for (const auto& entry : dirIterator)
            if (dirEntryCmp(entry, newestFile))
                newestFile = entry;

        if (newestFile.is_regular_file())
            return newestFile;
        else
            return std::nullopt;
    }

    std::vector <std::string> getCaseVariations(std::string p)
    {
        std::string lower, upper;
        std::ranges::transform(p, std::back_inserter(lower), [](char x)
            { return std::tolower(x); }
        );
        std::ranges::transform(p, std::back_inserter(upper), [](char x)
            { return std::toupper(x); }
        );
        return { std::move(p), std::move(lower), std::move(upper) };
    }

    std::vector <std::string> getCaseVariantNames(const std::vector <std::string>& names)
    {
        std::vector <std::string> cVariantNames {};
        
        for (auto& name : names)
        {
            auto variations = getCaseVariations(name);
            std::ranges::move(variations, std::back_inserter(cVariantNames));
        }

        return cVariantNames;
    }
    
    OptionalPath getHomeDir()
    {
#if defined _WIN32 || defined _WIN64

        auto homeDrive = getenv("HOMEDRIVE");
        auto homePath = getenv("HOMEPATH");
        if (homeDrive == nullptr or homePath == nullptr)
            return std::nullopt;
        else
            return std::string(homeDrive) + "\\" + std::string(homePath);

#else
        if (auto home = getenv("HOME"))
            return std::string(home);
        else
            return std::nullopt;
#endif
    }

    bool hasChild(const FS::path& p, const std::string& child)
    {
        return FS::exists(p / child);
    }

    OptionalPath getChild(const FS::path& p, const std::vector <std::string>& keys)
    {
        for (auto& child : keys)
            if (hasChild(p, child))
                return p / child;
        return std::nullopt;
    }

    OptionalPath getPicturesDir(FS::path home)
    {
        const std::vector <std::string> SCREENSHOTS_DIR_NAMES { "Screenshots", "Zrzuty ekranu" };
        const std::vector <std::string> PICTURES_DIR_NAMES { "Pictures", "Obrazy" };

        auto screenshotsDirNames = getCaseVariantNames(SCREENSHOTS_DIR_NAMES);
        auto picturesDirNames = getCaseVariantNames(PICTURES_DIR_NAMES);

        if (auto screenshotsInHomeDir = getChild(home, screenshotsDirNames))
            return screenshotsInHomeDir.value();

        auto picturesDir = getChild(home, picturesDirNames);
        if (not picturesDir)
            return std::nullopt;

        if (auto screenshotsInPicturesDir = getChild(*picturesDir, screenshotsDirNames))
            return screenshotsInPicturesDir.value();
        else
            return picturesDir.value();
    }
}

FSutils::OptionalString FSutils::getHomeDir()
{
    if (auto homeDir = ::getHomeDir())
        return homeDir->string();
    else
        return std::nullopt;
}

FSutils::OptionalString FSutils::getPicturesDir()
{
    auto home = getHomeDir();

    if (not home)
        return std::nullopt;

    if (auto picturesDir = ::getPicturesDir(home.value()))
        return picturesDir->string();
    else
        return std::nullopt;
}

FSutils::OptionalString FSutils::getNewestFile(const std::string& dirPath)
{
    if (FS::is_empty(dirPath))
        return std::nullopt;

    FS::directory_iterator iterator(dirPath);

    if (OptionalDirEntry newestFile = ::getNewestFile(iterator))
        return getAbsolutePath(newestFile.value());
    else
        return std::nullopt;
}

FSutils::OptionalString FSutils::getNewestPicture()
{
    if (auto dir = getPicturesDir())
        if (auto newest = getNewestFile(*dir))
            return newest;
    return std::nullopt;
}

std::string FSutils::getFileExtension(const std::string& filePath)
{
    return FS::path(filePath).extension().string();
}
