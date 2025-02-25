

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

/// @file         examples/adapter-autosar/testucmmvdaprovider.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "ara/runtime.h"
#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"

#include <iostream>
#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_common.h"

#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_skeleton.h"
#include "logcontextcapturer.hpp"
#include "consolechannel.hpp"

using bosch::bsw::swupdate::log::ConsoleChannel;
using bosch::bsw::swupdate::log::LogChannel;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::log::LogLevel;

using InstanceId = UInt32;
using PortPath = ara::core::StringView;
using namespace ara::ucm::pkgmgr::vdi;

using namespace std;

class DemoServer : public ara::ucm::pkgmgr::vdi::skeleton::VehicleDriverApplicationSkeleton
{
public:
    DemoServer(const ara::com::InstanceIdentifier& instance, ara::com::MethodCallProcessingMode mode)
        : ara::ucm::pkgmgr::vdi::skeleton::VehicleDriverApplicationSkeleton(instance, mode)
    {
        SafetyConditions.Update({"aaa"});
        ApprovalRequired.Update(false);
        CampaignState.Update({});
        SafetyState.Update({});
        OfferService();
    }

    Future<OutputCancelCampaign> CancelCampaign(const bool input0) override
    {
        return Future<OutputCancelCampaign>();
    }
    Future<OutputAllowCampaign> AllowCampaign(void) override
    {
        return Future<OutputAllowCampaign>();
    }
    Future<OutputDriverApproval> DriverApproval(const bool input0, const SafetyStatesVectorType input1) override
    {
        return Future<OutputDriverApproval>();
    }
    Future<OutputGetCampaignHistory> GetCampaignHistory(const uint64_t input0, const uint64_t input1) override
    {
        return Future<OutputGetCampaignHistory>();
    }
    Future<OutputGetSwClusterDescription> GetSwClusterDescription(void) override
    {
        return Future<OutputGetSwClusterDescription>();
    }
    Future<OutputGetSwPackageDescription> GetSwPackageDescription(void) override
    {
        return Future<OutputGetSwPackageDescription>();
    }
    Future<OutputGetSwProcessProgress> GetSwProcessProgress(void) override
    {
        return Future<OutputGetSwProcessProgress>();
    }
    Future<OutputGetSwTransferProgress> GetSwTransferProgress(void) override
    {
        return Future<OutputGetSwTransferProgress>();
    }

    void CampaignStateType()
    {
        WarnL << "CampaignStateType" << endl;
        CM_CampaignStateType campaignState{CM_CampaignStateType::kIdle};
        CampaignState.Update(campaignState);
    }

    void SafetyConditionsUpdate()
    {
        WarnL << "SafetyConditionsUpdate" << endl;

        vector<SafetyConditionType> curr_sfty_conditions{"aaa", "bbb"};
        SafetyConditions.Update(curr_sfty_conditions);
    }

    void ApprovalRequiredUpdate()
    {
        WarnL << "ApprovalRequiredUpdate" << endl;
        ApprovalRequired.Update(false);
    }

    void SafetyStateUpdate()
    {
        WarnL << "SafetyStateUpdate" << endl;
        vector<SafetyStatesType> safetyStatesType{CM_SafetyStatesType::Safe};
        SafetyState.Update(safetyStatesType);
    }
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
    // 可以统一设置log等级，也可以单独设置log等级
    Logger::get()->setLevel(LogLevel::LDebug);

    ara::exec::ExecutionClient exec_client;
    static_cast<void>(ara::Runtime::GetInstance("test_ara_com_client"));  // This function initialises COM-Runtime

    DemoServer demoServer{ara::com::InstanceIdentifier("6829"), ara::com::MethodCallProcessingMode::kEvent};
    std::string cmd_line;
    while (cin.good()) {
        InfoL << "1.SafetyConditionsUpdate" << endl;
        InfoL << "2.CampaignStateType" << endl;
        InfoL << "3.ApprovalRequiredUpdate" << endl;
        InfoL << "4.SafetyStateUpdate" << endl;
        InfoL << "0.exit" << endl;

        DebugL << "> please input action number:" << endl;
        try {
            cout << "> ";
            getline(cin, cmd_line);
            if (cmd_line == "1") {
                demoServer.SafetyConditionsUpdate();
            }
            if (cmd_line == "2") {
                demoServer.CampaignStateType();
            }
            if (cmd_line == "3") {
                demoServer.ApprovalRequiredUpdate();
            }
            if (cmd_line == "4") {
                demoServer.SafetyStateUpdate();
            }
            else {
                ErrorL << "Action error" << std::endl;
            }
        }
        catch (std::exception& ex) {
            ErrorL << ex.what() << endl;
        }

        std::cout << "\n---------------------------------------------------------------" << std::endl;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    ErrorL << "no value";
    return 0;
}
