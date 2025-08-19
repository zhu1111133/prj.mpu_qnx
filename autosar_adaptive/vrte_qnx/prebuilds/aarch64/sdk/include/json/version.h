/// @copyright 2025 Robert Bosch GmbH. All rights reserved.

#ifndef VRTE_JSON_VERSION_H
#define VRTE_JSON_VERSION_H

#include <json/_export.h>
#include <ara/core/extension/version_info.h>

/// @brief The major version the library was built as.
/// @warning This is a header-only constant and may differ at runtime from the
///          actual library version found if dynamically linked.
#define VRTE_JSON_VERSION_MAJOR 2

/// @brief The minor version the library was built as.
/// @warning This is a header-only constant and may differ at runtime from the
///          actual library version found if dynamically linked.
#define VRTE_JSON_VERSION_MINOR 4

/// @brief The patch version the library was built as.
/// @warning This is a header-only constant and may differ at runtime from the
///          actual library version found if dynamically linked.
#define VRTE_JSON_VERSION_PATCH 13

/// @brief The full version string the library was built as.
/// @note  This format of this string depends on how the library is built. It
///        will always be a valid Semantic Version string.
/// @warning This is a header-only constant and may differ at runtime from the
///          actual library version found if dynamically linked.
#define VRTE_JSON_VERSION_STRING "2.4.13"

/// @brief An optional string providing build-time version control information.
/// @note  The format of this string is unspecified and may even be empty, but
///        is expected to be semantically similar to a Git hash if non-empty.
/// @warning This is a header-only constant and may differ at runtime from the
///          actual library's version control ID found if dynamically linked.
#define VRTE_JSON_VERSION_CONTROL_ID ""


namespace bosch
{
namespace vrte
{
namespace json
{

/// @brief Provides a counterpart to the version macros, obtained at runtime
///        from the library to be consistent even if dynamically linked.
VRTE_JSON_EXPORT ara::core::extension::VersionInfoView
Version() noexcept;

} // namespace json
}  // namespace vrte
}  // namespace bosch


#endif  // VRTE_JSON_VERSION_H
