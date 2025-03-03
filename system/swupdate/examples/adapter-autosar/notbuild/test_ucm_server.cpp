

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         examples/adapter-autosar/test_ucm_server.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "ara/runtime.h"
#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"
#include "ara/ucm/pkgmgr/packagemanagement_proxy.h"
#include "ara/ucm/pkgmgr/packagemanagement_skeleton.h"
#include "logcontextcapturer.hpp"
#include "consolechannel.hpp"
#include "uuidv4.hpp"

#include <iostream>
using namespace std;

using ara::ucm::pkgmgr::OutputActivate;
using ara::ucm::pkgmgr::OutputCancel;
using ara::ucm::pkgmgr::OutputDeleteTransfer;
using ara::ucm::pkgmgr::OutputFinish;
using ara::ucm::pkgmgr::OutputGetId;
using ara::ucm::pkgmgr::OutputGetSwClusterChangeInfo;
using ara::ucm::pkgmgr::OutputGetSwClusterDescription;
using ara::ucm::pkgmgr::OutputGetSwClusterInfo;
using ara::ucm::pkgmgr::OutputGetSwPackages;
using ara::ucm::pkgmgr::OutputGetSwProcessProgress;
using ara::ucm::pkgmgr::OutputProcessSwPackage;
using ara::ucm::pkgmgr::OutputRevertProcessedSwPackages;
using ara::ucm::pkgmgr::OutputRollback;
using ara::ucm::pkgmgr::OutputTransferData;
using ara::ucm::pkgmgr::OutputTransferExit;
using ara::ucm::pkgmgr::OutputTransferStart;

using bosch::bsw::swupdate::log::ConsoleChannel;
using bosch::bsw::swupdate::log::LogChannel;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::log::LogLevel;
using namespace bosch::bsw;

class UcmDemoServer : public ara::ucm::pkgmgr::skeleton::PackageManagementSkeleton
{
public:
    void start()
    {
        CurrentStatus.Update({});
        STUB;
        OfferService();
    }
    void stop()
    {
        StopOfferService();
    }

    UcmDemoServer(const com::InstanceIdentifier& instanceId)
        : PackageManagementSkeleton(instanceId)
    {
    }
    ara::core::Future<OutputGetId> GetId(void) override
    {
        STUB;
        return ara::core::Future<OutputGetId>();
    }
    ara::core::Future<OutputFinish> Finish(void) override
    {
        STUB;
        return ara::core::Future<OutputFinish>();
    }
    ara::core::Future<OutputCancel> Cancel(const TransferIdType input0) override
    {
        STUB;
        return ara::core::Future<OutputCancel>();
    }
    ara::core::Future<OutputRollback> Rollback(void) override
    {
        STUB;
        return ara::core::Future<OutputRollback>();
    }
    ara::core::Future<OutputActivate> Activate(void) override
    {
        STUB;
        return ara::core::Future<OutputActivate>();
    }
    ara::core::Future<OutputTransferStart> TransferStart(const uint64_t input0) override
    {
        STUB;
        String tmpPath("/cache/update/ige1szh/tmp/app_1_temp.zip");
        {
            m_fd = open(tmpPath.c_str(), O_RDWR | O_CREAT, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
        }
        OutputTransferStart out{};
        swupdate::utl::UUIDv4 uuid;
        out.transfer_id = std::move(uuid.getId());
        ara::core::Promise<OutputTransferStart> promise;
        promise.set_value(out);
        return promise.get_future();
    }

    ara::core::Future<OutputTransferData> TransferData(const TransferIdType input0, const ByteVectorType input1, const uint64_t input2) override
    {
        //STUB;
        write(m_fd, &input1[0], input1.size());
        cout << "write data: " << input1.size() << endl;
        OutputTransferData out{ApplicationErrorsType::Ok};
        ara::core::Promise<OutputTransferData> promise;
        promise.set_value(out);
        return promise.get_future();
    }
    ara::core::Future<OutputTransferExit> TransferExit(const TransferIdType input0) override
    {
        STUB;
        (void)close(m_fd);
        m_fd = -1;
        OutputTransferExit out{ApplicationErrorsType::Ok};
        ara::core::Promise<OutputTransferExit> promise;
        promise.set_value(out);
        return promise.get_future();
    }
    ara::core::Future<OutputProcessSwPackage> ProcessSwPackage(const TransferIdType input0) override
    {
        STUB;
        return ara::core::Future<OutputProcessSwPackage>();
    }
    ara::core::Future<OutputGetSwProcessProgress> GetSwProcessProgress(const TransferIdType input0) override
    {
        STUB;
        return ara::core::Future<OutputGetSwProcessProgress>();
    }
    ara::core::Future<OutputGetSwClusterChangeInfo> GetSwClusterChangeInfo(void) override
    {
        STUB;
        return ara::core::Future<OutputGetSwClusterChangeInfo>();
    }
    ara::core::Future<OutputDeleteTransfer> DeleteTransfer(const TransferIdType input0) override
    {
        STUB;
        return ara::core::Future<OutputDeleteTransfer>();
    }
    ara::core::Future<OutputGetSwClusterInfo> GetSwClusterInfo(void) override
    {
        STUB;
        return ara::core::Future<OutputGetSwClusterInfo>();
    }
    ara::core::Future<OutputGetSwClusterDescription> GetSwClusterDescription(void) override
    {
        STUB;
        return ara::core::Future<OutputGetSwClusterDescription>();
    }
    ara::core::Future<OutputGetSwPackages> GetSwPackages(void) override
    {
        STUB;
        return ara::core::Future<OutputGetSwPackages>();
    }
    ara::core::Future<OutputRevertProcessedSwPackages> RevertProcessedSwPackages(void) override
    {
        STUB;
        return ara::core::Future<OutputRevertProcessedSwPackages>();
    }

private:
    int m_fd;
};
int main()
{
    ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false) {
        cout << "Initialize failed" << endl;
        return -1;
    }
    LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("aaa", LogLevel::LTrace);
    Logger::get()->add(logChannel);
    ;

    ara::exec::ExecutionClient exec_client;
    static_cast<void>(ara::Runtime::GetInstance("test_ucm_server"));  // This function initialises COM-Runtime
    ara::com::InstanceIdentifier l_instance("1999");
    UcmDemoServer* demo = new UcmDemoServer(l_instance);
    demo->start();

    for (;;) {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    demo->stop();

    delete demo;
    ara::core::Deinitialize();
    return 0;
}
