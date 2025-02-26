/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UTILS_STRING_HELPER_H
#define UTILS_STRING_HELPER_H

#include "utils/pmr.h"

#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include <ftw.h>
#include <sys/stat.h>
#include <unistd.h>

namespace utils
{

//@brief param full path icluding .filename
// return firectory path without filename
utils::pmr::String
getDirName(ara::core::StringView path_str);

//@brief param full path
// return only filename
utils::pmr::String
getFileName(ara::core::StringView path_str);

bool
directoryExists(const utils::pmr::String& path_str);

int
rem_File(const char* filepath, const struct stat* sb, int typefl, struct FTW* ftw);

int
removedir(const char* path);

}  // namespace utils

#endif  // UTILS_STRING_HELPER_H
