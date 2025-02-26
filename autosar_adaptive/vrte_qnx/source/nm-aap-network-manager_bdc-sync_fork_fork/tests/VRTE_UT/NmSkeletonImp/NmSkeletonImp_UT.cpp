#include "Stubs/NmNetworkHandleStateProvider.h"
#include <ara/nm/networkstate_skeleton.h>
#include <ara/com/com_error_domain.h>

#include <NmSkeletonImp.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Return;
using ::testing::ByMove;
using namespace nm;

namespace nm
{
std::mutex s_serviceInterfaceUpdateMutex;
} // namespace nm

class CNmSkeletonImpTest : public testing::Test
{
public:
    CNmSkeletonImpTest()
        : m_instanceId("1000"),
          m_provider(new CNmNetworkHandleStateProvider({})),
          nm_skeleton(m_instanceId, std::shared_ptr<CNmNetworkHandleStateProvider>(m_provider))
    {
    }

    virtual void SetUp()
    {
        ON_CALL(nm_skeleton, OfferService()).WillByDefault(Return(ara::core::Result<void>::FromValue()));
        ON_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kNoCom)).WillByDefault(Return(ara::core::Result<void>::FromValue()));
        ON_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kFullCom)).WillByDefault(Return(ara::core::Result<void>::FromValue()));
        ON_CALL(nm_skeleton.NetworkRequestedState, Update(_)).WillByDefault(Return(ara::core::Result<void>::FromValue()));
    }
    virtual void TearDown()
    {
    }
    ara::com::InstanceIdentifier m_instanceId;
    CNmNetworkHandleStateProvider* m_provider;
    CNmSkeletonImp nm_skeleton;
};

TEST_F(CNmSkeletonImpTest, initialize_shallDoInitializeOfComService)
{
    EXPECT_CALL(*m_provider, getCurrentState()).Times(1);
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kNoCom)).Times(1);
    EXPECT_CALL(*m_provider, getRequestedState()).Times(1);
    EXPECT_CALL(nm_skeleton.NetworkRequestedState, Update(NetworkStateType::kNoCom)).Times(1);
    EXPECT_CALL(nm_skeleton, OfferService()).Times(1);
    EXPECT_EQ(nm_skeleton.initialize(), ENmResultInit::ok);

    EXPECT_CALL(*m_provider, getCurrentState()).Times(1);
    nm_skeleton.NetworkCurrentState.TriggerCallback();

    EXPECT_CALL(*m_provider, setRequestedState(_)).Times(1);
    nm_skeleton.NetworkRequestedState.SetTriggerCallback(NetworkStateType::kNoCom);

    EXPECT_CALL(*m_provider, getRequestedState()).Times(1);
    nm_skeleton.NetworkRequestedState.GetTriggerCallback();

    // Check if the currentStateUpdateCallback has been registered.
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kFullCom)).Times(1);
    m_provider->TriggerCallback();
}

TEST_F(CNmSkeletonImpTest, initialize_NoComCallback)
{
    EXPECT_CALL(*m_provider, getCurrentState()).Times(1);
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kNoCom)).Times(2);
    EXPECT_CALL(*m_provider, getRequestedState()).Times(1);
    EXPECT_CALL(nm_skeleton.NetworkRequestedState, Update(NetworkStateType::kNoCom)).Times(1);
    EXPECT_CALL(nm_skeleton, OfferService()).Times(1);
    EXPECT_EQ(nm_skeleton.initialize(), ENmResultInit::ok);
    // Check if the currentStateUpdateCallback has been registered.
    m_provider->TriggerCallbackNoCom();
}

TEST_F(CNmSkeletonImpTest, terminate_shallDoTerminateOfComService)
{
    // Initialize to check if the callback is unregistered by termination
    EXPECT_CALL(*m_provider, getCurrentState()).Times(1);
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kNoCom)).Times(2);
    EXPECT_CALL(*m_provider, getRequestedState()).Times(1);
    EXPECT_CALL(nm_skeleton.NetworkRequestedState, Update(NetworkStateType::kNoCom)).Times(1);
    EXPECT_CALL(nm_skeleton, OfferService()).Times(1);
    EXPECT_EQ(nm_skeleton.initialize(), ENmResultInit::ok);

    EXPECT_CALL(nm_skeleton, StopOfferService()).Times(1);
    nm_skeleton.terminate();

    // Check if the currentStateUpdateCallback has been unregistered.
    m_provider->TriggerCallback();
}

TEST_F(CNmSkeletonImpTest, terminate_shallDoTerminateOfComServiceWithRegisterHandlerFailed)
{
    // Initialize to check if the callback is unregistered by termination
    EXPECT_CALL(*m_provider, getCurrentState()).Times(0);
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kNoCom)).Times(0);
    EXPECT_CALL(*m_provider, getRequestedState()).Times(0);
    EXPECT_CALL(nm_skeleton.NetworkRequestedState, Update(NetworkStateType::kNoCom)).Times(0);
    EXPECT_CALL(nm_skeleton, OfferService()).Times(0);
    nm_skeleton.NetworkCurrentState.setErrorFlag(1);
    EXPECT_EQ(nm_skeleton.initialize(), ENmResultInit::errorRegisterHandler);

    EXPECT_CALL(nm_skeleton, StopOfferService()).Times(0);
    nm_skeleton.terminate();

    // Check if the currentStateUpdateCallback has been unregistered.
    m_provider->TriggerCallback();
}

TEST_F(CNmSkeletonImpTest, terminate_shallDoTerminateOfComServiceWithUpdateFailed)
{
    // Initialize to check if the callback is unregistered by termination
    EXPECT_CALL(*m_provider, getCurrentState()).Times(1);
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kNoCom)).Times(2)
            .WillRepeatedly(Return(ara::core::Result<void>::FromError(ara::com::ComErrc::kServiceNotAvailable)));
    EXPECT_CALL(*m_provider, getRequestedState()).Times(0);
    EXPECT_CALL(nm_skeleton.NetworkRequestedState, Update(NetworkStateType::kNoCom)).Times(0);
    EXPECT_CALL(nm_skeleton, OfferService()).Times(0);
    EXPECT_EQ(nm_skeleton.initialize(), ENmResultInit::errorCurrentStateUpdate);

    EXPECT_CALL(nm_skeleton, StopOfferService()).Times(0);
    nm_skeleton.terminate();

    // Check if the currentStateUpdateCallback has been unregistered.
    m_provider->TriggerCallback();
}

TEST_F(CNmSkeletonImpTest, update_shallDoUpdateOfProvider)
{
    EXPECT_CALL(*m_provider, updateState()).Times(1);
    nm_skeleton.updateState();
}

TEST_F(CNmSkeletonImpTest, getCurrentStateHandler_shallReturnTheValueRetrievedViaProvider)
{
    // In case of noCom
    {
        EXPECT_CALL(*m_provider, getCurrentState()).WillOnce(Return(NetworkStateType::kNoCom));
        NetworkStateType result = nm_skeleton.getCurrentStateHandler().get();
        EXPECT_EQ(result, NetworkStateType::kNoCom);
    }
    // In case of fullCom
    {
        EXPECT_CALL(*m_provider, getCurrentState()).WillOnce(Return(NetworkStateType::kFullCom));
        NetworkStateType result = nm_skeleton.getCurrentStateHandler().get();
        EXPECT_EQ(result, NetworkStateType::kFullCom);
    }
}

TEST_F(CNmSkeletonImpTest, getRequestedStateHandler_shallReturnTheValueRetrievedViaProvider)
{
    // In case of noCom
    {
        EXPECT_CALL(*m_provider, getRequestedState()).WillOnce(Return(NetworkStateType::kNoCom));
        NetworkStateType result = nm_skeleton.getRequestedStateHandler().get();
        EXPECT_EQ(result, NetworkStateType::kNoCom);
    }
    // In case of fullCom
    {
        EXPECT_CALL(*m_provider, getRequestedState()).WillOnce(Return(NetworkStateType::kFullCom));
        NetworkStateType result = nm_skeleton.getRequestedStateHandler().get();
        EXPECT_EQ(result, NetworkStateType::kFullCom);
    }
}

TEST_F(CNmSkeletonImpTest, setRequestedStateHandler_shallCallSetRequestedStateOfProvider)
{
    // In case of noCom
    {
        EXPECT_CALL(*m_provider, setRequestedState(NetworkStateType::kNoCom)).Times(1);
        NetworkStateType result = nm_skeleton.setRequestedStateHandler(NetworkStateType::kNoCom).get();
        EXPECT_EQ(result, NetworkStateType::kNoCom);
    }
    // In case of fullCom
    {
        EXPECT_CALL(*m_provider, setRequestedState(NetworkStateType::kFullCom)).Times(1);
        NetworkStateType result = nm_skeleton.setRequestedStateHandler(NetworkStateType::kFullCom).get();
        EXPECT_EQ(result, NetworkStateType::kFullCom);
    }
}

TEST_F(CNmSkeletonImpTest, initialize_shallDoInitializeWithComApiFailedReasonCurrentStateRegisterGetHandler)
{
    EXPECT_CALL(*m_provider, getCurrentState()).Times(0);
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kNoCom)).Times(0);
    EXPECT_CALL(*m_provider, getRequestedState()).Times(0);
    EXPECT_CALL(nm_skeleton.NetworkRequestedState, Update(NetworkStateType::kNoCom)).Times(0);
    EXPECT_CALL(nm_skeleton, OfferService()).Times(0);
    nm_skeleton.NetworkCurrentState.setErrorFlag(1);
    nm_skeleton.NetworkRequestedState.setErrorSetFlag(0);
    nm_skeleton.NetworkRequestedState.setErrorGetFlag(0);
    EXPECT_EQ(nm_skeleton.initialize(), ENmResultInit::errorRegisterHandler);

    EXPECT_CALL(*m_provider, getCurrentState()).Times(0);
    nm_skeleton.NetworkCurrentState.TriggerCallback();

    EXPECT_CALL(*m_provider, setRequestedState(_)).Times(0);
    nm_skeleton.NetworkRequestedState.SetTriggerCallback(NetworkStateType::kNoCom);

    EXPECT_CALL(*m_provider, getRequestedState()).Times(0);
    nm_skeleton.NetworkRequestedState.GetTriggerCallback();

    // Check if the currentStateUpdateCallback has not been registered.
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kFullCom)).Times(0);
    m_provider->TriggerCallback();
}

TEST_F(CNmSkeletonImpTest, initialize_shallDoInitializeWithComApiFailedReasonRequestedStateRegisterSetHandler)
{
    EXPECT_CALL(*m_provider, getCurrentState()).Times(0);
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kNoCom)).Times(0);
    EXPECT_CALL(*m_provider, getRequestedState()).Times(0);
    EXPECT_CALL(nm_skeleton.NetworkRequestedState, Update(NetworkStateType::kNoCom)).Times(0);
    EXPECT_CALL(nm_skeleton, OfferService()).Times(0);
    nm_skeleton.NetworkCurrentState.setErrorFlag(0);
    nm_skeleton.NetworkRequestedState.setErrorSetFlag(1);
    nm_skeleton.NetworkRequestedState.setErrorGetFlag(0);
    EXPECT_EQ(nm_skeleton.initialize(), ENmResultInit::errorRegisterHandler);

    EXPECT_CALL(*m_provider, getCurrentState()).Times(1);
    nm_skeleton.NetworkCurrentState.TriggerCallback();

    EXPECT_CALL(*m_provider, setRequestedState(_)).Times(0);
    nm_skeleton.NetworkRequestedState.SetTriggerCallback(NetworkStateType::kNoCom);

    EXPECT_CALL(*m_provider, getRequestedState()).Times(0);
    nm_skeleton.NetworkRequestedState.GetTriggerCallback();

    // Check if the currentStateUpdateCallback has not been registered.
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kFullCom)).Times(0);
    m_provider->TriggerCallback();
}

TEST_F(CNmSkeletonImpTest, initialize_shallDoInitializeWithComApiFailedReasonRequestedStateRegisterGetHandler)
{
    EXPECT_CALL(*m_provider, getCurrentState()).Times(0);
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kNoCom)).Times(0);
    EXPECT_CALL(*m_provider, getRequestedState()).Times(0);
    EXPECT_CALL(nm_skeleton.NetworkRequestedState, Update(NetworkStateType::kNoCom)).Times(0);
    EXPECT_CALL(nm_skeleton, OfferService()).Times(0);
    nm_skeleton.NetworkCurrentState.setErrorFlag(0);
    nm_skeleton.NetworkRequestedState.setErrorSetFlag(0);
    nm_skeleton.NetworkRequestedState.setErrorGetFlag(1);
    EXPECT_EQ(nm_skeleton.initialize(), ENmResultInit::errorRegisterHandler);

    EXPECT_CALL(*m_provider, getCurrentState()).Times(1);
    nm_skeleton.NetworkCurrentState.TriggerCallback();

    EXPECT_CALL(*m_provider, setRequestedState(_)).Times(1);
    nm_skeleton.NetworkRequestedState.SetTriggerCallback(NetworkStateType::kNoCom);

    EXPECT_CALL(*m_provider, getRequestedState()).Times(0);
    nm_skeleton.NetworkRequestedState.GetTriggerCallback();

    // Check if the currentStateUpdateCallback has not been registered.
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kFullCom)).Times(0);
    m_provider->TriggerCallback();
}

TEST_F(CNmSkeletonImpTest, initialize_shallDoInitializeWithComApiFailedReasonCurrentStateUpdate)
{
    EXPECT_CALL(*m_provider, getCurrentState()).Times(1);
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kNoCom)).Times(1)
            .WillOnce(Return(ByMove(ara::core::Result<void>::FromError(ara::com::ComErrc::kServiceNotAvailable))));
    EXPECT_CALL(*m_provider, getRequestedState()).Times(0);
    EXPECT_CALL(nm_skeleton.NetworkRequestedState, Update(NetworkStateType::kNoCom)).Times(0);
    EXPECT_CALL(nm_skeleton, OfferService()).Times(0);
    EXPECT_EQ(nm_skeleton.initialize(), ENmResultInit::errorCurrentStateUpdate);

    // Check if the currentStateUpdateCallback has not been registered.
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kFullCom)).Times(1)
            .WillOnce(Return(ByMove(ara::core::Result<void>::FromError(ara::com::ComErrc::kServiceNotAvailable))));
    m_provider->TriggerCallback();
}

TEST_F(CNmSkeletonImpTest, initialize_shallDoInitializeWithComApiFailedReasonRequestedStateUpdate)
{
    EXPECT_CALL(*m_provider, getCurrentState()).Times(1);
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kNoCom)).Times(1);
    EXPECT_CALL(*m_provider, getRequestedState()).Times(1);
    EXPECT_CALL(nm_skeleton.NetworkRequestedState, Update(NetworkStateType::kNoCom)).Times(1)
            .WillOnce(Return(ByMove(ara::core::Result<void>::FromError(ara::com::ComErrc::kServiceNotAvailable))));
    EXPECT_CALL(nm_skeleton, OfferService()).Times(0);
    EXPECT_EQ(nm_skeleton.initialize(), ENmResultInit::errorRequestedStateUpdate);

    // Check if the currentStateUpdateCallback has not been registered.
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kFullCom)).Times(1)
            .WillOnce(Return(ByMove(ara::core::Result<void>::FromError(ara::com::ComErrc::kServiceNotAvailable))));
    m_provider->TriggerCallback();
}

TEST_F(CNmSkeletonImpTest, initialize_shallDoInitializeWithComApiFailedReasonOfferService)
{
    EXPECT_CALL(*m_provider, getCurrentState()).Times(1);
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kNoCom)).Times(1);
    EXPECT_CALL(*m_provider, getRequestedState()).Times(1);
    EXPECT_CALL(nm_skeleton.NetworkRequestedState, Update(NetworkStateType::kNoCom)).Times(1);
    EXPECT_CALL(nm_skeleton, OfferService()).Times(1)
            .WillOnce(Return(ByMove(ara::core::Result<void>::FromError(ara::com::ComErrc::kServiceNotAvailable))));
    EXPECT_EQ(nm_skeleton.initialize(), ENmResultInit::errorOfferService);

    // Check if the currentStateUpdateCallback has not been registered.
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kFullCom)).Times(1)
            .WillOnce(Return(ByMove(ara::core::Result<void>::FromError(ara::com::ComErrc::kServiceNotAvailable))));
    m_provider->TriggerCallback();
}

TEST_F(CNmSkeletonImpTest, initialize_shallDoInitializeWithComApiFailedReasonCurrentStateUpdateServiceNotOffered)
{
    EXPECT_CALL(*m_provider, getCurrentState()).Times(1);
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kNoCom)).Times(1)
            .WillOnce(Return(ByMove(ara::core::Result<void>::FromError(ara::com::ComErrc::kServiceNotOffered))));
    EXPECT_CALL(*m_provider, getRequestedState()).Times(1);
    EXPECT_CALL(nm_skeleton.NetworkRequestedState, Update(NetworkStateType::kNoCom)).Times(1);
    EXPECT_CALL(nm_skeleton, OfferService()).Times(1);
    EXPECT_EQ(nm_skeleton.initialize(), ENmResultInit::ok);

    // Check if the currentStateUpdateCallback has not been registered.
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kFullCom)).Times(1)
            .WillOnce(Return(ByMove(ara::core::Result<void>::FromError(ara::com::ComErrc::kServiceNotOffered))));
    m_provider->TriggerCallback();
}

TEST_F(CNmSkeletonImpTest, initialize_shallDoInitializeWithComApiFailedReasonRequestedStateUpdateServiceNotOffered)
{
    EXPECT_CALL(*m_provider, getCurrentState()).Times(1);
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kNoCom)).Times(1);
    EXPECT_CALL(*m_provider, getRequestedState()).Times(1);
    EXPECT_CALL(nm_skeleton.NetworkRequestedState, Update(NetworkStateType::kNoCom)).Times(1)
            .WillOnce(Return(ByMove(ara::core::Result<void>::FromError(ara::com::ComErrc::kServiceNotOffered))));
    EXPECT_CALL(nm_skeleton, OfferService()).Times(1);
    EXPECT_EQ(nm_skeleton.initialize(), ENmResultInit::ok);

    // Check if the currentStateUpdateCallback has not been registered.
    EXPECT_CALL(nm_skeleton.NetworkCurrentState, Update(NetworkStateType::kFullCom)).Times(1)
            .WillOnce(Return(ByMove(ara::core::Result<void>::FromError(ara::com::ComErrc::kServiceNotOffered))));
    m_provider->TriggerCallback();
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
