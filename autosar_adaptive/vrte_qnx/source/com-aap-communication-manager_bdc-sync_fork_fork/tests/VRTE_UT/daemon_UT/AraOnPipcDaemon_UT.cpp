//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// mockins
#include "mockins/com/iam/Iam.hpp"
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/sd/SdSocket.hpp"
//
#include "mockins/pipc/daemon/DaemonBase.hpp"
//

// clang-format off
#include <sstream>
#include "stubs/com/sd/Server.hpp"
// clang-format on

// mocks
#include "mocks/com/iam/Mock_Iam.hpp"

#define private public
#define protected public
#define Server StubServer
#include "source/daemon/AraOnPipcDaemon.hpp"
#undef Server
#undef private
#undef protected

#include "gtest/gtest.h"

using namespace ::testing;
using namespace ::com::sd;
using namespace com::iam;

namespace com
{
namespace daemon
{
/// @defgroup AraOnPipcDaemon_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: AraOnPipcDaemon_UT
///     :id: TS_UT_AraOnPipcDaemon
///     :status: accepted
///     :tests: SC_COM_SIPGW_GATEWAY
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of AraOnPipcDaemon.
///
///     **Test Design**
///
///         Call the AraOnPipcDaemon methods.
///
///     .. doxygengroup:: AraOnPipcDaemon_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
namespace testing
{
class AraOnPipcDaemon_UT : public Test
{
public:
    AraOnPipcDaemon_UT()
    {
        iam_     = std::make_shared<iam::mock::Mock_Iam>();
        iamMock_ = static_cast<iam::mock::Mock_Iam*>(iam_.get());
    }

protected:
    std::shared_ptr<iam::Iam> iam_{};
    iam::mock::Mock_Iam* iamMock_{};
};

/// @addtogroup AraOnPipcDaemon_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test AraOnPipcDaemon processProcDisconnect.**
///
/// **Test Steps**
///  #. Setup Mocks
///  #. Call processProcDisconnect
///
/// **Expected Result**
///  #. Expect doRegistration, doUnregistration, onSocketOffline are called twice
///  #. Expect processProcDisconnect of base class to be called
///
/// @endverbatim
TEST_F(AraOnPipcDaemon_UT, ProcessProcDisconnect_Ok)
{
    // Server_ptr must be initialized before AraOnPipcDaemon is created.
    com::sd::Server_ptr = std::make_unique<sd::Server>(sd::SdPortImplicitIpc,
                                                       sd::Config::ProviderIdImplicitIpc,
                                                       iam_,
                                                       NetworkBindingEnum::IMPLICIT);
    EXPECT_CALL(*Server_ptr, doRegistration()).Times(2);
    EXPECT_CALL(*Server_ptr, doUnregistration()).Times(2);
    EXPECT_CALL(*Server_ptr, onSocketOffline(_)).Times(2);

    auto myDaemon = std::make_unique<AraOnPipcDaemon>(iam_);
    pipc::daemon::ProcEntry entry;

    EXPECT_CALL(*static_cast<pipc::daemon::DaemonBase*>(myDaemon.get()), processProcDisconnect(Ref(entry))).Times(1);

    myDaemon->processProcDisconnect(entry);

    // myDeamon must be destructed before Server_ptr.
    myDaemon            = nullptr;
    com::sd::Server_ptr = nullptr;
}

/// @addtogroup AraOnPipcDaemon_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test AraOnPipcDaemon checkRegisterUserRequestGranted on accepted grant.**
///
/// **Test Steps**
///  #. Expect IAM mock to accept a component grant
///  #. Call checkRegisterUserRequestGranted
///
/// **Expected Result**
///  #. Expect checkRegisterUserRequestGranted to return true
///
/// @endverbatim
TEST_F(AraOnPipcDaemon_UT, checkRegisterUserRequestGranted_GrantOk)
{
    // Server_ptr must be initialized before AraOnPipcDaemon is created.
    com::sd::Server_ptr = std::make_unique<sd::Server>(sd::SdPortImplicitIpc,
                                                       sd::Config::ProviderIdImplicitIpc,
                                                       iam_,
                                                       NetworkBindingEnum::IMPLICIT);

    // expected for constructor
    EXPECT_CALL(*Server_ptr, doRegistration()).Times(2);
    EXPECT_CALL(*Server_ptr, doUnregistration()).Times(2);

    auto myDaemon = std::make_unique<AraOnPipcDaemon>(iam_);
    pipc::daemon::SdSocket sdSocketMock{};

    // some uid (value is irrelevant)
    uid_t uid{123};

    // create provider ids (values are irrelevant)
    const uint16_t serviceId{1};
    const InstanceId instanceId{2};
    const uint16_t componentId{3};
    const uint8_t majorVersion{4};
    pipc::session::ProviderId ipcProviderId{static_cast<pipc::session::ProviderId>(
        com::binding_pipc::IpcProviderId{serviceId, instanceId, componentId, majorVersion})};
    pipc::session::ProviderId implicitProviderId{static_cast<pipc::session::ProviderId>(
        com::binding_pipc::ImplicitProviderId{serviceId, instanceId, componentId})};
    pipc::session::ProviderId someipProviderId{static_cast<pipc::session::ProviderId>(
        com::binding_pipc::SomeIpProviderId{serviceId, instanceId, componentId, majorVersion})};

    // IAM is called only once, for IPC
    EXPECT_CALL(*iamMock_, isRequiredComponentGranted(_)).WillOnce([&](ComponentGrantInfo grantInfo) {
        EXPECT_EQ(grantInfo.uid, uid);
        EXPECT_EQ(grantInfo.instanceId, instanceId);
        EXPECT_EQ(grantInfo.serviceId, serviceId);
        EXPECT_EQ(grantInfo.componentId, componentId);
        EXPECT_EQ(grantInfo.binding, NetworkBindingEnum::IPC);
        return true;
    });

    // call function under test
    EXPECT_TRUE(myDaemon->checkRegisterUserRequestGranted(uid, ipcProviderId));
    EXPECT_TRUE(myDaemon->checkRegisterUserRequestGranted(uid, implicitProviderId));
    EXPECT_TRUE(myDaemon->checkRegisterUserRequestGranted(uid, someipProviderId));
}

/// @addtogroup AraOnPipcDaemon_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test AraOnPipcDaemon checkRegisterUserRequestGranted on rejected grant.**
///
/// **Test Steps**
///  #. Expect IAM mock to reject a component grant
///  #. Call checkRegisterUserRequestGranted
///
/// **Expected Result**
///  #. Expect checkRegisterUserRequestGranted to return false
///
/// @endverbatim
TEST_F(AraOnPipcDaemon_UT, checkRegisterUserRequestGranted_GrantRejected)
{
    // Server_ptr must be initialized before AraOnPipcDaemon is created.
    com::sd::Server_ptr = std::make_unique<sd::Server>(sd::SdPortImplicitIpc,
                                                       sd::Config::ProviderIdImplicitIpc,
                                                       iam_,
                                                       NetworkBindingEnum::IMPLICIT);

    // expected for constructor
    EXPECT_CALL(*Server_ptr, doRegistration()).Times(2);
    EXPECT_CALL(*Server_ptr, doUnregistration()).Times(2);

    auto myDaemon = std::make_unique<AraOnPipcDaemon>(iam_);
    pipc::daemon::SdSocket sdSocketMock{};

    // some uid (value is irrelevant)
    uid_t uid{123};

    // create provider id (values are irrelevant)
    const uint16_t serviceId{1};
    const InstanceId instanceId{2};
    const uint16_t componentId{3};
    const uint8_t majorVersion{4};
    pipc::session::ProviderId providerId{static_cast<pipc::session::ProviderId>(
        com::binding_pipc::IpcProviderId{serviceId, instanceId, componentId, majorVersion})};

    // set conditions for test
    EXPECT_CALL(*iamMock_, isRequiredComponentGranted(_)).WillOnce([&](ComponentGrantInfo grantInfo) {
        EXPECT_EQ(grantInfo.uid, uid);
        EXPECT_EQ(grantInfo.instanceId, instanceId);
        EXPECT_EQ(grantInfo.serviceId, serviceId);
        EXPECT_EQ(grantInfo.componentId, componentId);
        EXPECT_EQ(grantInfo.binding, NetworkBindingEnum::IPC);
        return false;
    });

    // call function under test
    EXPECT_FALSE(myDaemon->checkRegisterUserRequestGranted(uid, providerId));
}

/// @addtogroup AraOnPipcDaemon_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test AraOnPipcDaemon checkRegisterProviderRequestGranted on accepted grant.**
///
/// **Test Steps**
///  #. Expect IAM mock to accept a component grant
///  #. Call checkRegisterProviderRequestGranted
///
/// **Expected Result**
///  #. Expect checkRegisterProviderRequestGranted to return true
///
/// @endverbatim
TEST_F(AraOnPipcDaemon_UT, checkRegisterProviderRequestGranted_GrantOk)
{
    // Server_ptr must be initialized before AraOnPipcDaemon is created.
    com::sd::Server_ptr = std::make_unique<sd::Server>(sd::SdPortImplicitIpc,
                                                       sd::Config::ProviderIdImplicitIpc,
                                                       iam_,
                                                       NetworkBindingEnum::IMPLICIT);

    // expected for constructor
    EXPECT_CALL(*Server_ptr, doRegistration()).Times(2);
    EXPECT_CALL(*Server_ptr, doUnregistration()).Times(2);

    auto myDaemon = std::make_unique<AraOnPipcDaemon>(iam_);
    pipc::daemon::SdSocket sdSocketMock{};

    // some uid (value is irrelevant)
    uid_t uid{123};

    // create provider ids (values are irrelevant)
    const uint16_t serviceId{1};
    const uint32_t instanceId{2};
    const uint16_t componentId{3};
    const uint8_t majorVersion{4};
    pipc::session::ProviderId ipcProviderId{static_cast<pipc::session::ProviderId>(
        com::binding_pipc::IpcProviderId{serviceId, instanceId, componentId, majorVersion})};
    pipc::session::ProviderId implicitProviderId{static_cast<pipc::session::ProviderId>(
        com::binding_pipc::ImplicitProviderId{serviceId, instanceId, componentId})};
    pipc::session::ProviderId someipProviderId{static_cast<pipc::session::ProviderId>(
        com::binding_pipc::SomeIpProviderId{serviceId, instanceId, componentId, majorVersion})};

    // IAM is called only once, for IPC
    EXPECT_CALL(*iamMock_, isOfferGranted(_)).WillOnce([&](OfferGrantInfo grantInfo) {
        EXPECT_EQ(grantInfo.uid, uid);
        EXPECT_EQ(grantInfo.instanceId, instanceId);
        EXPECT_EQ(grantInfo.serviceId, serviceId);
        EXPECT_EQ(grantInfo.binding, NetworkBindingEnum::IPC);
        return true;
    });

    // call function under test
    EXPECT_TRUE(myDaemon->checkRegisterProviderRequestGranted(uid, ipcProviderId));
    EXPECT_TRUE(myDaemon->checkRegisterProviderRequestGranted(uid, implicitProviderId));
    EXPECT_TRUE(myDaemon->checkRegisterProviderRequestGranted(uid, someipProviderId));
}

/// @addtogroup AraOnPipcDaemon_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test AraOnPipcDaemon checkRegisterProviderRequestGranted on rejected grant.**
///
/// **Test Steps**
///  #. Expect IAM mock to reject a component grant
///  #. Call checkRegisterProviderRequestGranted
///
/// **Expected Result**
///  #. Expect checkRegisterProviderRequestGranted to return false
///
/// @endverbatim
TEST_F(AraOnPipcDaemon_UT, checkRegisterProviderRequestGranted_GrantRejected)
{
    // Server_ptr must be initialized before AraOnPipcDaemon is created.
    com::sd::Server_ptr = std::make_unique<sd::Server>(sd::SdPortImplicitIpc,
                                                       sd::Config::ProviderIdImplicitIpc,
                                                       iam_,
                                                       NetworkBindingEnum::IMPLICIT);

    // expected for constructor
    EXPECT_CALL(*Server_ptr, doRegistration()).Times(2);
    EXPECT_CALL(*Server_ptr, doUnregistration()).Times(2);

    auto myDaemon = std::make_unique<AraOnPipcDaemon>(iam_);
    pipc::daemon::SdSocket sdSocketMock{};

    // some uid (value is irrelevant)
    uid_t uid{123};

    // create provider id (values are irrelevant)
    const uint16_t serviceId{1};
    const uint32_t instanceId{2};
    const uint16_t componentId{3};
    const uint8_t majorVersion{4};
    pipc::session::ProviderId providerId{static_cast<pipc::session::ProviderId>(
        com::binding_pipc::IpcProviderId{serviceId, instanceId, componentId, majorVersion})};

    // set conditions for test
    EXPECT_CALL(*iamMock_, isOfferGranted(_)).WillOnce([&](OfferGrantInfo grantInfo) {
        EXPECT_EQ(grantInfo.uid, uid);
        EXPECT_EQ(grantInfo.instanceId, instanceId);
        EXPECT_EQ(grantInfo.serviceId, serviceId);
        EXPECT_EQ(grantInfo.binding, NetworkBindingEnum::IPC);
        return false;
    });

    // call function under test
    EXPECT_FALSE(myDaemon->checkRegisterProviderRequestGranted(uid, providerId));
}

/// @addtogroup AraOnPipcDaemon_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test extractComponentGrantInfo.**
///
/// **Test Steps**
///  #. Call extractComponentGrantInfo with valid IPC provider id
///  #. Call extractComponentGrantInfo with invalid context
///
/// **Expected Result**
///  #. Expect component grant info with IPC binding and correct instance id, service id and component id
///  #. Expect component grant info with IPC binding and zero for all other fields
///
/// @endverbatim
struct AraOnPipcDaemon_UT_extractComponentGrantInfo_Params
{
    pipc::session::ProviderId providerId;
    iam::ComponentGrantInfo expectedComponentGrantInfo;
};

TEST_F(AraOnPipcDaemon_UT, extractIpcComponentGrantInfo)
{
    using namespace com::binding_pipc;
    using namespace com::iam;
    const uint16_t serviceId{1};
    const InstanceId instanceId{2};
    const uint16_t componentId{3};
    const uint8_t majorVersion{4};
    AraOnPipcDaemon_UT_extractComponentGrantInfo_Params params[]
        = {// valid IPC provider id
           {{static_cast<pipc::session::ProviderId>(IpcProviderId{serviceId, instanceId, componentId, majorVersion})},
            {0, instanceId, serviceId, componentId, NetworkBindingEnum::IPC}},
           // invalid context
           {{pipc::session::ProviderId{0, 0, 0xFF}}, {0, 0, 0, 0, NetworkBindingEnum::IPC}}};

    size_t index = 0;
    for (const auto& param : params)
    {
        ComponentGrantInfo grantInfo{AraOnPipcDaemon::extractIpcComponentGrantInfo(param.providerId)};
        EXPECT_EQ(grantInfo.instanceId, param.expectedComponentGrantInfo.instanceId) << "Failed on index " << index;
        EXPECT_EQ(grantInfo.serviceId, param.expectedComponentGrantInfo.serviceId) << "Failed on index " << index;
        EXPECT_EQ(grantInfo.componentId, param.expectedComponentGrantInfo.componentId) << "Failed on index " << index;
        EXPECT_EQ(grantInfo.binding, param.expectedComponentGrantInfo.binding) << "Failed on index " << index;

        ++index;
    }
}

} // namespace testing
} // namespace daemon
} // namespace com
