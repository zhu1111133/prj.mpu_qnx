/// @file version.h.in
/// @copyright 2022 DENSO Corporation. All rights reserved.

#ifndef VERSION_H_
#define VERSION_H_

#if !defined(BUILD_TYPE_STRING)
#define BUILD_TYPE_STRING "undefined"
#endif

namespace bosch
{
namespace bsw
{
constexpr static const char *project_name() noexcept
{
    return "@PROJECT_NAME@";
}

constexpr static const char *version_string() noexcept
{
    return "@PROJECT_VERSION@";
}

constexpr static const char *project_buildid() noexcept
{
    return "@PROJECT_NAME@ v@PROJECT_VERSION@ "
           "(" BUILD_TYPE_STRING ") / built " __DATE__ " : " __TIME__;
}

constexpr static const char *buildtype_string() noexcept
{
    return BUILD_TYPE_STRING;
}

constexpr static const char* commitid_string() noexcept
{
    return "@GIT_COMMIT_HASH@";
}


}  // namespace bsw
}  // namespace bosch

#endif // VERSION_H_
