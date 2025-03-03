/// @file vehiclestatemanager_api.h
/// @copyright 2022 DENSO Corporation. All rights reserved.

#ifndef UCM_AAP_VEHICLESTATEMANAGER_API_H_
#define UCM_AAP_VEHICLESTATEMANAGER_API_H_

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

struct VehicleStateManager
{
    explicit VehicleStateManager()
    {
    }

    VehicleStateManager(VehicleStateManager&&) = delete;
    VehicleStateManager(VehicleStateManager const&) = delete;
    VehicleStateManager& operator=(VehicleStateManager&&) = delete;
    VehicleStateManager& operator=(VehicleStateManager const&) = delete;

    virtual ~VehicleStateManager() = default;
};

}  // namespace pkgmgr
}  // namespace ucm
}  // namespace ara

#pragma GCC diagnostic push

#endif  // UCM_AAP_VEHICLESTATEMANAGER_API_H_
