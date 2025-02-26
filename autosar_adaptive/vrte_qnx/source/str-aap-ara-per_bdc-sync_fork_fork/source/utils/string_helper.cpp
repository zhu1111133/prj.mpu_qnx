/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "string_helper.h"

#include "utils/chrono_measurement.h"
#include "utils/global_constants.h"

namespace utils
{

/// @brief param full path including .filename
/// @return firectory path without filename
utils::pmr::String
getDirName(ara::core::StringView path_str)
{
    CHRONO_MEASUREMENT;

    ara::core::pmr::polymorphic_allocator<void> alloc { GLOBAL_MEM::get().get_memory_resource() };

    utils::pmr::String temp { path_str, alloc};

    // empty string results in "."
    if (temp.empty())
    {
        temp = ".";
    }
    // remove trailing slashes
    while ((temp.back() == '/') && (temp.length() > 1U))
    {
        temp.pop_back();
    }

    std::size_t pos { temp.find_last_of("/") };

    // only slash is root so return root
    if (pos == 0U)
    {
        temp = "/";
    }
    // found a slash somewhere inbetween
    else if (utils::pmr::String::npos != pos)
    {
        temp = temp.substr(0U, pos);
    }
    // no match means we have a relative path
    else
    {
        temp = ".";
    }
    return temp;
}

//@brief param full path
// return only filename
utils::pmr::String
getFileName(ara::core::StringView path_str)
{
    CHRONO_MEASUREMENT;

    ara::core::pmr::polymorphic_allocator<void> alloc { GLOBAL_MEM::get().get_memory_resource() };
    utils::pmr::String temp { path_str, alloc};

    // empty string results in "."
    if (temp.empty())
    {
        temp = ".";
    }
    // remove trailing slashes
    while ((temp.back() == '/') && (temp.length() > 1U))
    {
        temp.pop_back();
    }

    std::size_t pos { temp.find_last_of("/") };
    if ((pos != utils::pmr::String::npos) && (temp.length() > 1U))
    {
        temp = temp.substr(pos + 1U);
    }
    return temp;
}

bool
directoryExists(const utils::pmr::String& path_str)
{
    CHRONO_MEASUREMENT;
    // RULECHECKER_comment(1, 1, check_union_object, "This is the definition provided by the external library.", true)
    struct stat statbuf;
    /* RULECHECKER_comment(2, 1, check_underlying_signedness_conversion, "This is the definition provided by the external library.", true) */
    /* RULECHECKER_comment(1, 1, check_bitop_type, "External library does bit operations with signed constant.", true) */
    return ((stat(path_str.c_str(), &statbuf) == 0) && (S_ISDIR(statbuf.st_mode)));
}

/* RULECHECKER_comment(1, 2, check_max_parameters, "Required by current design.", false) */
int
rem_File(const char* filepath, const struct stat* sb, int typefl, struct FTW* ftw)
{
    CHRONO_MEASUREMENT;
    (void)sb;
    (void)typefl;
    (void)ftw;  // fix vrteb [-Wunused-parameter]
    int remv { remove(filepath) };

    if (remv)
    {
        perror(filepath);
    }
    return remv;
}

int
removedir(const char* path)
{
    CHRONO_MEASUREMENT;
    return nftw(
        path, rem_File, 64, static_cast<int>(static_cast<unsigned int>(FTW_DEPTH) | static_cast<unsigned int>(FTW_PHYS)));
}

}  // namespace utils
