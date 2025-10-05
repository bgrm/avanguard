#include "../fsUtils.h"

#include <gtest/gtest.h>

// depends on local filesystem:

TEST(PictureExtractor, callTest)
{
    auto picturesDir = FSutils::getPicturesDir();
    EXPECT_TRUE(picturesDir);

    auto newestPicture = FSutils::getNewestPicture();
    EXPECT_TRUE(newestPicture);

    if (newestPicture)
        ASSERT_TRUE(newestPicture->ends_with(".png"));
}