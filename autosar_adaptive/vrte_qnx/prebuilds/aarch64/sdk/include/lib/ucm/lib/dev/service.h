//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/dev/service.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_DEV__SERVICE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_DEV__SERVICE_H_

#include <mutex>
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/app/service.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/dev/device_factory.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dev {

/// @brief A registry for Device Factories
///
/// To find the correct device driver factory for a given node the Device
/// Factory Registry will search over its registeres Device Factories which
/// supports this node
class Service final : public app::Service
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_dev_Service, add_factory);
    FRIEND_TEST(Test_ucm_lib_dev_Service, get_factory);
    FRIEND_TEST(Test_ucm_lib_dev_Service, app_service_overrides);
#endif

public:
    using dev_factory_res_t =
        lib::fun::Result<std::reference_wrapper<DeviceFactory>,
                         lib::err::Error>;
    explicit Service();

    Service(Service&&)      = delete;
    Service(const Service&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(const Service&) = delete;

    virtual ~Service() = default;

    /// Adds a factory to the registry
    /// @param factory The factory to be added
    void add_factory(std::unique_ptr<DeviceFactory>&& factory);

    /// Searches the most specific device driver factory for the given type and
    /// node
    /// @param type Type of the node
    /// @param node Name of the node
    /// @return Reference wrapper to the device factory or error
    dev_factory_res_t
    get_factory(const fun::string& type, const fun::string& node,
                const fun::string& ipc_params = "") noexcept;

protected:
    bool setup_nolock() noexcept override;
    bool startoff_nolock() noexcept override;
    bool shutdown_nolock() noexcept override;

private:
    mutable std::mutex mutex_{};
    fun::vector<std::unique_ptr<DeviceFactory>> cache_{};
};

}  // namespace dev
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_DEV__SERVICE_H_
