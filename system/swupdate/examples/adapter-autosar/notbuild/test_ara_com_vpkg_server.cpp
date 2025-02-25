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

/// @file         examples/adapter-autosar/test_ara_com_vpkg_server.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks
#include "ara/runtime.h"
#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"

#include <thread>
#include <csignal>
#include <atomic>

#include <iostream>
#include <bitset>
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_common.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_skeleton.h"
#include "typesdefine.hpp"
#include "fileUtility.hpp"
#include "executable.hpp"

using namespace std;
using namespace ara::ucm::vpkgmgr;
using namespace bosch::bsw;

namespace
{
static void signalHandler(std::int32_t signal)
{
    static_cast<void>(signal);
    stopMain = true;
}
const unsigned int kVpkgBlockSize = 640U;
const String VPKG_NAME = "vehiclepkg.tar";
const String SWPKG_NAME = "OrinMaster";
String TMP_PKG_DIR = "/opt/app/tmp/ucmm";
SwNameVersionType package{SWPKG_NAME, "0.0.1"};

enum class TestStep
{
    Unknown = 0,
    TriggerVpkgTransferring = 1,
    TriggerSoftPkgTransferring = 2,
    TriggerUpdating = 3,
    TriggerIdle = 4,
    TriggerCancelling = 5,
    exit = 6,
};
}  // namespace

class VpkgServer : public ara::ucm::vpkgmgr::skeleton::VehiclePackageManagementSkeleton
{
public:
    VpkgServer(const ara::com::InstanceIdentifier& f_instance)
        : VehiclePackageManagementSkeleton(f_instance)
        , m_step{TestStep::Unknown}
        , m_oper{}
        , m_vpkgSize{0}
        , m_vpkgId{}
        , m_swpkgId{}
        , m_swpkgName{}
        , m_fd{}
    {
        TransferState.Update(TransferStateType::kIdle);
        SwNameVersionType package{"abcd", "0.0.1"};
        RequestedPackage.Update(package);
    }

    void startTest()
    {
        Bool end = false;
        // testing
        while (!end) {
            switch (m_step) {
            case TestStep::Unknown:
                cout << "unknown step" << endl;
                break;
            case TestStep::TriggerVpkgTransferring:
                // trigger vehicle package data transferring
                sleep(3);
                if (!m_oper.test((int)TestStep::TriggerVpkgTransferring)) {
                    signalTransferState(TransferStateType::kTransferring);
                    m_oper.set((int)TestStep::TriggerVpkgTransferring);
                }
                break;
            case TestStep::TriggerSoftPkgTransferring:
                // trigger software package data transferring
                sleep(3);
                if (!m_oper.test((int)TestStep::TriggerSoftPkgTransferring)) {
                    signalRequestedPackage(package);
                    m_oper.set((int)TestStep::TriggerSoftPkgTransferring);
                }
                break;
            case TestStep::TriggerUpdating:
                // trigger updating
                sleep(3);
                if (!m_oper.test((int)TestStep::TriggerUpdating)) {
                    signalTransferState(TransferStateType::kUpdating);
                    m_oper.set((int)TestStep::TriggerUpdating);
                }
                sleep(3);
                m_step = TestStep::TriggerIdle;
                break;
            case TestStep::TriggerIdle:
                // trigger finish
                sleep(3);
                if (!m_oper.test((int)TestStep::TriggerIdle)) {
                    signalTransferState(TransferStateType::kIdle);
                    m_oper.set((int)TestStep::TriggerIdle);
                }
                m_step = TestStep::exit;
                break;
            case TestStep::TriggerCancelling:
                // trigger cancelling
                sleep(3);
                if (!m_oper.test((int)TestStep::TriggerCancelling)) {
                    signalTransferState(TransferStateType::kCancelling);
                    m_oper.set((int)TestStep::TriggerCancelling);
                }
                m_step = TestStep::TriggerIdle;
                break;
            case TestStep::exit:
                end = true;
                break;
            default:
                break;
            }
            sleep(3);
        }
    }

    void signalTransferState(TransferStateType type)
    {
        cout << "transfer state: " << static_cast<int>(type) << endl;
        TransferState.Update(type);
    }

    void signalRequestedPackage(SwNameVersionType package)
    {
        cout << "request package: " << package.Name.c_str() << endl;
        RequestedPackage.Update(package);
    }

    ara::core::Future<OutputSwPackageInventory> SwPackageInventory(const SwNameVersionVectorType input0) override
    {
        return ara::core::Future<OutputSwPackageInventory>();
    }
    ara::core::Future<OutputGetSwClusterInfo> GetSwClusterInfo(void) override
    {
        return ara::core::Future<OutputGetSwClusterInfo>();
    }
    ara::core::Future<OutputGetSwPackages> GetSwPackages(void) override
    {
        return ara::core::Future<OutputGetSwPackages>();
    }
    ara::core::Future<OutputTransferStart> TransferStart(const SwNameType input0) override
    {
        m_swpkgName = input0;
        cout << "swpkgName: " << m_swpkgName << endl;
        TransferIdType id{'s', 'w', 'p', 'k', 'g', 'i', 'd', '_', '0', '0', '0', '0', '0', '0', '0', '1'};
        m_swpkgId = id;
        OutputTransferStart out{};
        out.transfer_id = m_swpkgId;

        String tmpPath(TMP_PKG_DIR + "/" + SWPKG_NAME);
        // open
        {
            m_fd = open(tmpPath.c_str(), O_RDWR | O_CREAT, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
        }
        ara::core::Promise<OutputTransferStart> promise;
        promise.set_value(out);
        return promise.get_future();
    }
    ara::core::Future<OutputTransferVehiclePackage> TransferVehiclePackage(const uint64_t input0) override
    {
        m_vpkgSize = input0;
        cout << "vpkgSize: " << m_vpkgSize << endl;
        TransferIdType id{'v', 'p', 'k', 'g', 'i', 'd', '_', '0', '0', '0', '0', '0', '0', '0', '0', '1'};
        m_vpkgId = id;
        OutputTransferVehiclePackage out{};
        out.transfer_id = m_vpkgId;
        ara::core::Promise<OutputTransferVehiclePackage> promise;
        promise.set_value(out);

        if (swupdate::utl::dirExists(TMP_PKG_DIR)) {
            cout << TMP_PKG_DIR << " exists, remove it" << endl;
            swupdate::utl::deleteAllFiles(TMP_PKG_DIR);
        }
        if (!swupdate::utl::createDir(TMP_PKG_DIR)) {
            cout << "can not create dir " << TMP_PKG_DIR << endl;
            return promise.get_future();
        }

        String tmpPath(TMP_PKG_DIR + "/" + VPKG_NAME);
        // open
        {
            m_fd = open(tmpPath.c_str(), O_RDWR | O_CREAT, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
        }

        m_step = TestStep::TriggerVpkgTransferring;
        return promise.get_future();
    }
    ara::core::Future<OutputTransferData> TransferData(const TransferIdType input0, const ByteVectorType input1, const uint64_t input2) override
    {
        write(m_fd, &input1[0], input1.size());
        cout << "write data: " << input1.size() << endl;
        OutputTransferData out{ApplicationErrorType::Ok};
        ara::core::Promise<OutputTransferData> promise;
        promise.set_value(out);
        return promise.get_future();
    }
    ara::core::Future<OutputTransferExit> TransferExit(const TransferIdType input0) override
    {
        (void)close(m_fd);
        m_fd = -1;
        OutputTransferExit out{ApplicationErrorType::Ok};
        if (input0 == m_vpkgId) {
            m_step = TestStep::TriggerSoftPkgTransferring;
        }
        else if (input0 == m_swpkgId) {
            m_step = TestStep::TriggerUpdating;
        }
        else {
            cout << "wrong transfer id" << endl;
        }
        ara::core::Promise<OutputTransferExit> promise;
        promise.set_value(out);
        return promise.get_future();
    }
    ara::core::Future<OutputDeleteTransfer> DeleteTransfer(const TransferIdType input0) override
    {
        return ara::core::Future<OutputDeleteTransfer>();
    }
    ara::core::Future<OutputCancel> Cancel(const TransferIdType input0) override
    {
        return ara::core::Future<OutputCancel>();
    }
    // ara::core::Future<OutputGetHistory> GetHistory(const uint64_t input0, const uint64_t input1) override
    // {
    //     return ara::core::Future<OutputGetHistory>();
    // }
    ara::core::Future<OutputAllowCampaign> AllowCampaign(void) override
    {
        return ara::core::Future<OutputAllowCampaign>();
    }
    ara::core::Future<OutputCancelCampaign> CancelCampaign(const bool input0) override
    {
        return ara::core::Future<OutputCancelCampaign>();
    }

    ara::core::Future<OutputGetCampaignHistory> GetCampaignHistory(const uint64_t input0, const uint64_t input1) override
    {
        return ara::core::Future<OutputGetCampaignHistory>();
    }

    int32_t Init()
    {
        this->OfferService();
        return 0;
    };
    int32_t Shutdown()
    {
        this->StopOfferService();
        return 0;
    }

private:
    TestStep m_step;
    bitset<(int)TestStep::exit> m_oper;
    UInt64 m_vpkgSize;
    TransferIdType m_vpkgId;
    TransferIdType m_swpkgId;
    SwNameType m_swpkgName;
    int m_fd;
};

int main(int argc, char* argv[])
{
    if (argc == 2) {
        TMP_PKG_DIR = argv[1];
    }
    ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false) {
        cout << "Initialize failed" << endl;
        return -1;
    }

    std::signal(SIGINT, &signalHandler);
    std::signal(SIGTERM, &signalHandler);

    ara::exec::ExecutionClient exec_client;
    static_cast<void>(ara::Runtime::GetInstance("test_ara_com_vpkg_server"));  // This function initialises COM-Runtime
    ara::com::InstanceIdentifier l_instance("829");
    VpkgServer* server = new VpkgServer(l_instance);
    server->Init();

    // Report running state of the executable as running
    auto ret = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (ret) {
        cout << "[EXM] Successfully reported execution state RUNNING";
    }
    else {
        cout << "[EXM] Could not report execution state RUNNING";
        cout << "Error:" << ret.Error();
    }

    Thread(&VpkgServer::startTest, server).detach();

    // Wait for someone to stop the executable via a SIGINT (ctrl+C)
    while (stopMain == false) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        cout << "..." << endl;
    }

    // Shutdown the server
    cout << "Main: Return" << endl;
    server->Shutdown();
    delete server;
    ara::core::Deinitialize();
    return 0;
}
