// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/dev/device_factory_posix.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_DEV__DEVICE_FACTORY_POSIX_H_
#define UCM_AAP_LIBRARY__UCM_LIB_DEV__DEVICE_FACTORY_POSIX_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/dev/device_factory.h"
#include "ucm/lib/fun/string_view.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dev {

/// @brief A device factory for posix device drivers
class DeviceFactoryPosix : public DeviceFactory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_dev__DeviceFactoryPosix, CTor);
#endif

private:
    static constexpr const char* EMPTY_STRING{""};

public:
    static constexpr const char* POSIX_BLKDEV_NAME{"POSIX_blkdev"};

    explicit DeviceFactoryPosix();

    DeviceFactoryPosix(DeviceFactoryPosix&&)      = default;
    DeviceFactoryPosix(const DeviceFactoryPosix&) = default;
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    DeviceFactoryPosix& operator=(DeviceFactoryPosix&&)      = default;
    DeviceFactoryPosix& operator=(const DeviceFactoryPosix&) = default;

    virtual ~DeviceFactoryPosix() = default;

    posix_dev_uptr_res_t
    create(const lib::dev::Device::Specs& dev_specs, usize_type datasize,
           usize_type offset) noexcept override;

    const lib::fun::string ipc_params() const noexcept override
    {
        return lib::fun::string{EMPTY_STRING};
    }
};

}  // namespace dev
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_DEV__DEVICE_FACTORY_POSIX_H_
