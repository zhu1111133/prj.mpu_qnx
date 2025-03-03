/// @file vehicledriverapplication_api.h
/// @copyright 2022 DENSO Corporation. All rights reserved.

#ifndef UCM_AAP_VEHICLEDRIVERAPPLICATION_API_H_
#define UCM_AAP_VEHICLEDRIVERAPPLICATION_API_H_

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
namespace vdi
{
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wnon-virtual-dtor"

struct VehicleDriverApplication
{
    explicit VehicleDriverApplication()
    {
    }

    VehicleDriverApplication(VehicleDriverApplication&&) = delete;
    VehicleDriverApplication(VehicleDriverApplication const&) = delete;
    VehicleDriverApplication& operator=(VehicleDriverApplication&&) = delete;
    VehicleDriverApplication& operator=(VehicleDriverApplication const&) = delete;

    virtual ~VehicleDriverApplication() = default;
};

}  // namespace vdi
}  // namespace pkgmgr
}  // namespace ucm
}  // namespace ara

#pragma GCC diagnostic push

#endif  // UCM_AAP_VEHICLEDRIVERAPPLICATION_API_H_
