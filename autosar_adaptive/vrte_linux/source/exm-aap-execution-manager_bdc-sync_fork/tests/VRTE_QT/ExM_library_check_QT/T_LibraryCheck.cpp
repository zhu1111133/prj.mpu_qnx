//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file
/// @brief     Library checks for various executables.
/// @copyright Robert Bosch GmbH  2019
/// @author    Christopher Serr
/// @remarks   to be changed by user: no <BR>
///            platform dependent:    no
///

#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "GetLibraries.hpp"
#include <array>
#include <string>
#include <vector>

namespace exm
{
namespace testing
{

/// @class    LibraryCheck
/// @brief
///
class LibraryCheck : public ::testing::Test
{
public:
#if (EXM_AR_VERSION_R1810 == 1) && (EXM_CONFIG_TYPE_MANUAL == 1) && (EXM_LOGGER_TYPE_PRINTF == 1) // Standalone
    const std::vector<char const*>allowed_libraries_exmd{
            "libc",
            "libm",
            "libara-core",
            "librb-ecucfg",
            "librb-ara-exec",
            "libc++",
            "libExMConfig"
    };
    const std::vector<char const*>allowed_libraries_apps{
        {
            "libc",
            "libm",
            "libc++",
            "libara-core",
            "librb-ecucfg",
            "libExMConfig",
            "librb-ara-exec",
            "librb-state-client"
        }
    };
#else // platform
    const std::vector<char const*>allowed_libraries_exmd{
            "libc",
            "libm",
            "libExMConfig",
            "libara-core",
            "librb-ara-exec",
            "librb-aralog-core",
            "librb-aralog-ar-19-11",
            "librb-aralog-ar-20-11",
            "librb-ecucfg",
            "librb-dlt",
            "librb-json-parser",
            "libc++",
            "libsocket"
    };
    const std::vector<char const*>allowed_libraries_apps{
        {
            "libc",
            "libm",
            "libExMConfig",
            "libara-core",
            "librb-aralog-core",
            "librb-aralog-ar-19-11",
            "librb-aralog-ar-20-11",
            "librb-ecucfg",
            "librb-dlt",
            "librb-json-parser",
            "librb-ara-exec",
            "librb-state-client",
            "librb-ara-exec-state-client",
            "libc++",
            "libsocket"
        }
    };
#endif

    std::vector<std::string> libraries;

    void CheckLibraries(const char* executable, std::vector<char const*> allowed_libs)
    {
        ASSERT_OK(LibrariesFor(libraries, executable));

        printf("size of library vector: %ld\n", libraries.size());

        for (const auto& lib: libraries)
        {
            printf("library name: %s\n", lib.c_str());
        }

        for (const auto& library : libraries)
        {
            const auto& found = std::find(allowed_libs.begin(), allowed_libs.end(), library);

            EXPECT_TRUE(found != allowed_libs.end())
                << "'" << library << "' is not an allowed library!";
        }
    }
};

/// \test to check the dependencies for the exmd daemon
TEST_F(LibraryCheck, DepCheck_rb_exmd)
{
    CheckLibraries("rb-exmd", allowed_libraries_exmd);
}

/// \test to check the dependencies for the Standalone_app
TEST_F(LibraryCheck, DepCheck_Standalone_app)
{
    CheckLibraries("Standalone_app", allowed_libraries_apps);
}
} // namespace testing
} // namespace exm
