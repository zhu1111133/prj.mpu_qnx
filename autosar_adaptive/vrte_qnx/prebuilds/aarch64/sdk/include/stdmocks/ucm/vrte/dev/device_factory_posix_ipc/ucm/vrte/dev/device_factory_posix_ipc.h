// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/vrte/dev/device_factory_posix_ipc.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_VRTE_DEV__DEVICE_FACTORY_POSIX_IPC_H_
#define UCM_AAP_LIBRARY__UCM_VRTE_DEV__DEVICE_FACTORY_POSIX_IPC_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/dev/device_factory.h"
#include "ucm/lib/dev/image.h"
#include "ucm/lib/dev/memslot.h"

#include "ucm/ipc_processing/processing_types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace dev {

class DeviceFactoryPosixIPC
    : public lib::dev::DeviceFactory
    , virtual protected ucm::mock::Sequence
{

public:
    using DataFormat   = ucm::ipc_processing::DataFormat;
    using TransferType = ucm::ipc_processing::TransferType;

    static constexpr const char* POSIX_IPCDEV_NAME{"POSIX_ipcdev"};

    explicit DeviceFactoryPosixIPC(DataFormat, TransferType)
        : lib::dev::DeviceFactory(POSIX_IPCDEV_NAME, "")
    {}

    DeviceFactoryPosixIPC(DeviceFactoryPosixIPC&&)                 = default;
    DeviceFactoryPosixIPC(const DeviceFactoryPosixIPC&)            = default;
    DeviceFactoryPosixIPC& operator=(DeviceFactoryPosixIPC&&)      = default;
    DeviceFactoryPosixIPC& operator=(const DeviceFactoryPosixIPC&) = default;

    virtual ~DeviceFactoryPosixIPC() = default;

    posix_dev_uptr_res_t
    create(const lib::dev::Device::Specs&, usize_type, usize_type) override
    {
        bool is_err{pop<bool>()};
        if (is_err) {
            return posix_dev_uptr_res_t::FromValue(
                pop<std::unique_ptr<lib::dev::Posix>>());
        }
        return posix_dev_uptr_res_t::FromError(pop<lib::err::Error>());
    }

    const lib::fun::string ipc_params() const noexcept override
    {
        return pop<lib::fun::string>();
    }
};

}  // namespace dev
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_VRTE_DEV__DEVICE_FACTORY_POSIX_IPC_H_
