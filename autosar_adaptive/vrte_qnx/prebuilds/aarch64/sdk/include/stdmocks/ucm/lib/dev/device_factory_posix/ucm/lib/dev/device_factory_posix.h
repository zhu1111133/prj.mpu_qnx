//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/dev/device_factory_posix.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_DEV__DEVICE_FACTORY_POSIX_H_
#define UCM_AAP_LIBRARY__UCM_LIB_DEV__DEVICE_FACTORY_POSIX_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/dev/device_factory.h"
#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dev {

class DeviceFactoryPosix
    : public DeviceFactory
    , virtual protected ucm::mock::Sequence
{

private:
    static constexpr const char* EMPTY_STRING{""};

public:
    static constexpr const char* POSIX_BLKDEV_NAME{"POSIX_blkdev"};
    explicit DeviceFactoryPosix()
        : DeviceFactory{"POSIX_blkdev", ""}
    {}

    DeviceFactoryPosix(DeviceFactoryPosix&&)      = default;
    DeviceFactoryPosix(const DeviceFactoryPosix&) = default;

    DeviceFactoryPosix& operator=(DeviceFactoryPosix&&)      = default;
    DeviceFactoryPosix& operator=(const DeviceFactoryPosix&) = default;

    virtual ~DeviceFactoryPosix() = default;

    posix_dev_uptr_res_t create(const lib::dev::Device::Specs&, usize_type,
                                usize_type) noexcept override
    {
        auto is_err{pop<bool>()};
        if (is_err) {
            return posix_dev_uptr_res_t{pop<lib::err::Error>()};
        }
        return posix_dev_uptr_res_t{pop<std::unique_ptr<Posix>>()};
    }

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
