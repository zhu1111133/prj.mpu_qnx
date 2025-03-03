/// @file packagemanagement_api.h
/// @copyright 2022 DENSO Corporation. All rights reserved.

#ifndef UCM_AAP_PKGMANAGEMENT_API_H_
#define UCM_AAP_PKGMANAGEMENT_API_H_

#include <memory>
#include <functional>

#if defined(GOOGLE_TEST)
#include "gtest/gtest_prod.h"
#endif

namespace ara
{
namespace ucm
{
namespace pkgmgr
{
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wnon-virtual-dtor"

struct PackageManagement
{
    explicit PackageManagement()
    {
    }

    PackageManagement(PackageManagement&&) = delete;
    PackageManagement(PackageManagement const&) = delete;
    PackageManagement& operator=(PackageManagement&&) = delete;
    PackageManagement& operator=(PackageManagement const&) = delete;

    virtual ~PackageManagement() = default;
};

}  // namespace pkgmgr
}  // namespace ucm
}  // namespace ara

#pragma GCC diagnostic push

#endif  // UCM_AAP_PKGMANAGEMENT_API_H_
