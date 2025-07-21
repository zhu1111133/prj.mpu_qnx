// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/vrte/dev/device_factory_posix_ipc.h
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

/// @brief A device factory for posix ipc device drivers
class DeviceFactoryPosixIPC : public lib::dev::DeviceFactory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_vrte_dev__DeviceFactoryPosixIPC, CTor);
#endif

public:
    using DataFormat   = ucm::ipc_processing::DataFormat;
    using TransferType = ucm::ipc_processing::TransferType;

    static constexpr const char* POSIX_IPCDEV_NAME{"POSIX_ipcdev"};

    explicit DeviceFactoryPosixIPC(DataFormat data_format,
                                   TransferType transfer_type);

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    DeviceFactoryPosixIPC(DeviceFactoryPosixIPC&&)      = default;
    DeviceFactoryPosixIPC(const DeviceFactoryPosixIPC&) = default;
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    DeviceFactoryPosixIPC& operator=(DeviceFactoryPosixIPC&&)      = default;
    DeviceFactoryPosixIPC& operator=(const DeviceFactoryPosixIPC&) = default;

    virtual ~DeviceFactoryPosixIPC() = default;

    posix_dev_uptr_res_t
    create(const lib::dev::Device::Specs& dev_specs, usize_type datasize,
           usize_type offset) override;

    const lib::fun::string ipc_params() const noexcept override
    {
        // coverity[UNCAUGHT_EXCEPT] this exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
        return lib::fun::string{ucm::ipc_processing::to_string(data_format_)} +
               "#" +
               lib::fun::string{ucm::ipc_processing::to_string(transfer_type_)};
    }

private:
    ucm::ipc_processing::DataFormat data_format_;
    ucm::ipc_processing::TransferType transfer_type_;
};

}  // namespace dev
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_VRTE_DEV__DEVICE_FACTORY_POSIX_IPC_H_
