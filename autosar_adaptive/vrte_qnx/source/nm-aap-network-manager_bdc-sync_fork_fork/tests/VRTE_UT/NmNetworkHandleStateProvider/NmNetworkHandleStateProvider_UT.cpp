#include <NmNetworkHandleStateProvider.h>
#include "Stubs/NmPnStateMachine.h"
#include "Stubs/NmChannel.h"
#include "Stubs/NmMessage.h"
#include "Stubs/NmChannelConfig.h"
#include "Stubs/NmPartialStateMachineConfig.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <mutex>
#include <memory>
#include <typeinfo>

using ::testing::_;
using ::testing::Return;

using namespace nm;
/// @defgroup NmNetworkHandleStateProvider_UT_Tests CNmNetworkHandleStateProvider tests.
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: NmNetworkHandleStateProvider_UT
///     :id: TS_UT_NmNetworkHandleStateProvider
///     :status: accepted
///     :tests: SC_NM_NETWORK_MANAGEMENT
///     :tags: test_req_based, test_boundary
///
///         **Test Design**
///             Testing that member functions of CNmNetworkHandleStateProvider class work correctly.
///
///         **void CNmNetworkHandleStateProvider::setRequestedState(NetworkStateType f_requestedState)**
///
///         =========== ================ ===================================== ============== ==============================================================
///         Pattern No. test case        test pattern                          expected       test name
///         =========== ================ ===================================== ============== ==============================================================
///         1           boundary values  f_requestedState = -1 (Invalid value) Return noCom
///         2                            f_requestedState =  0 (kNoCom)        Return noCom   setRequestedState_shallCallSetRequestedStateForAllStateMachine
///         3                            f_requestedState =  1 (kFullCom)      Return fullCom setRequestedState_shallCallSetRequestedStateForAllStateMachine
///         4                            f_requestedState =  2 (Invalid value) Return noCom
///         =========== ================ ===================================== ============== ==============================================================
///
///         .. doxygengroup:: NmNetworkHandleStateProvider_UT_Test_Cases
///             :project: VRTE
///
/// @endverbatim

namespace nm
{
std::mutex s_serviceInterfaceUpdateMutex;
std::mutex s_timerUpdateMutex;
} // namespace nm

class NmNetworkHandleStateProvider_UT : public testing::Test
{
public:
    NmNetworkHandleStateProvider_UT()
        : m_channelConfig{ true, 10 },
          m_pnConfig{ { { true, 10 }, { true, 11 }, { true, 12 } } },
          m_nmMessages{std::make_shared<CNmMessage>(m_channelConfig), std::make_shared<CNmMessage>(m_channelConfig)},
          m_channelSM(std::make_shared<CNmChannel>(m_channelConfig, *m_nmMessages[0])),
          m_pnSM(std::make_shared<CNmPnStateMachine>(m_pnConfig, m_nmMessages)),
          m_smList{ m_channelSM, m_pnSM },
          nm_providerUT(m_smList)
    {
    }

    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }

    static ara::core::String toString(NetworkStateType stateType)
    {
        ara::core::String retStr;
        switch(stateType)
        {
        case  NetworkStateType::kFullCom:
            retStr = ara::core::String("kFullCom");
            break;
        case  NetworkStateType::kNoCom:
        default:
            retStr = ara::core::String("kNoCom");
            break;
        }
        return retStr;
    }

    CNmChannelConfig m_channelConfig;
    CNmPartialStateMachineConfig m_pnConfig;
    ara::core::Vector<std::shared_ptr<CNmMessage>> m_nmMessages;
    std::shared_ptr<CNmChannel> m_channelSM;
    std::shared_ptr<CNmPnStateMachine> m_pnSM;
    ara::core::Vector<std::shared_ptr<CNmStateMachine>> m_smList;
    CNmNetworkHandleStateProvider nm_providerUT;
};

TEST_F(NmNetworkHandleStateProvider_UT, initialize_shallCallInitializeForAllStateMachine)
{
    for (auto& sm : m_smList)
    {
        EXPECT_CALL(*sm, initialize()).Times(1);
    }

    nm_providerUT.initialize();
}

TEST_F(NmNetworkHandleStateProvider_UT, terminate_shallCallTerminateForAllStateMachine)
{
    for (auto& sm : m_smList)
    {
        EXPECT_CALL(*sm, terminate()).Times(1);
    }

    nm_providerUT.terminate();
}

TEST_F(NmNetworkHandleStateProvider_UT, getCurrentState_shallReturnLatestReturnValueOfUpdateState)
{
    // Initial current state is noCom
    {
        EXPECT_EQ(nm_providerUT.getCurrentState(), NetworkStateType::kNoCom);
    }
    // If latest return value of updateState is fullCom, getCurrentState shall return fullCom
    {
        for (auto& sm : m_smList)
        {
            EXPECT_CALL(*sm, updateState()).WillOnce(Return(ENmStateType::fullCom));
        }

        NetworkStateType stateAfterUpdated = nm_providerUT.updateState();
        EXPECT_EQ(stateAfterUpdated, NetworkStateType::kFullCom);
        EXPECT_EQ(nm_providerUT.getCurrentState(), NetworkStateType::kFullCom);
    }
    // If latest return value of updateState is fullCom, getCurrentState shall return noCom 
    {
        for (auto& sm : m_smList)
        {
            EXPECT_CALL(*sm, updateState()).WillOnce(Return(ENmStateType::noCom));
        }

        NetworkStateType stateAfterUpdated = nm_providerUT.updateState();
        EXPECT_EQ(stateAfterUpdated, NetworkStateType::kNoCom);
        EXPECT_EQ(nm_providerUT.getCurrentState(), NetworkStateType::kNoCom);
    }
}

/// @addtogroup NmNetworkHandleStateProvider_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case : VALID(boundary values)**
///  | Pattern3 : kFullCom (1)
///  | Pattern2 : kNoCom (0)
///
/// @endverbatim
TEST_F(NmNetworkHandleStateProvider_UT, setRequestedState_shallCallSetRequestedStateForAllStateMachine)
{
    // Pattern3
    // If fullCom is set, then fullCom is also set for associated StateMachine
    {
        for (auto& sm : m_smList)
        {
            EXPECT_CALL(*sm, setRequestedState(ENmStateType::fullCom)).Times(1);
        }

        nm_providerUT.setRequestedState(NetworkStateType::kFullCom);
    }

    // Pattern2
    // If noCom is set, then noCom is also set for associated StateMachine
    {
        for (auto& sm : m_smList)
        {
            EXPECT_CALL(*sm, setRequestedState(ENmStateType::noCom)).Times(1);
        }

        nm_providerUT.setRequestedState(NetworkStateType::kNoCom);
    }
}

TEST_F(NmNetworkHandleStateProvider_UT, getRequestedState_shallReturnLatestReturnValueOfSetRequestedState)
{
    // Initial current state is noCom
    {
        EXPECT_EQ(nm_providerUT.getRequestedState(), NetworkStateType::kNoCom);
    }
    // If latest return value of setRequestedState is fullCom, then getRequestedState shall return fullCom
    {
        for (auto& sm : m_smList)
        {
            EXPECT_CALL(*sm, setRequestedState(ENmStateType::fullCom)).Times(1);
        }
        nm_providerUT.setRequestedState(NetworkStateType::kFullCom);
        EXPECT_EQ(nm_providerUT.getRequestedState(), NetworkStateType::kFullCom);
    }
    // If latest return value of setRequestedState is noCom, then getRequestedState shall return noCom
    {
        for (auto& sm : m_smList)
        {
            EXPECT_CALL(*sm, setRequestedState(ENmStateType::noCom)).Times(1);
        }
        nm_providerUT.setRequestedState(NetworkStateType::kNoCom);
        EXPECT_EQ(nm_providerUT.getRequestedState(), NetworkStateType::kNoCom);
    }
}

TEST_F(NmNetworkHandleStateProvider_UT, updateState_shallCallUpdateStateForAllStateMachine)
{
//    ::testing::FLAGS_gmock_verbose = "info";
    // If all StateMachine is noCom, then updateState return noCom
    {
        for (auto& sm : m_smList)
        {
            EXPECT_CALL(*sm, updateState()).WillOnce(Return(ENmStateType::noCom));
        }

        NetworkStateType stateAfterUpdated = nm_providerUT.updateState();
        EXPECT_EQ(stateAfterUpdated, NetworkStateType::kNoCom);
    }
    // If all StateMachine is fullCom, then updateState return fullCom
    {
        for (auto& sm : m_smList)
        {
            EXPECT_CALL(*sm, updateState()).WillOnce(Return(ENmStateType::fullCom));
        }

        NetworkStateType stateAfterUpdated = nm_providerUT.updateState();
        EXPECT_EQ(stateAfterUpdated, NetworkStateType::kFullCom);
    }
    // If both noCom StateMachine and fullCom StateMachine exist, then updateState return noCom
    {
        int index = 0;
        for (auto& sm : m_smList)
        {
            ENmStateType retValue = ENmStateType::noCom;
            if(index % 2 == 0)
            {
                retValue = ENmStateType::fullCom;
            }
            EXPECT_CALL(*sm, updateState()).WillOnce(Return(retValue));
            index++;
        }

        NetworkStateType stateAfterUpdated = nm_providerUT.updateState();
        EXPECT_EQ(stateAfterUpdated, NetworkStateType::kNoCom);
    }
}

TEST_F(NmNetworkHandleStateProvider_UT, updateState_stateMachineList_is_empty)
{
    ara::core::Vector<std::shared_ptr<CNmStateMachine>> stateMachineList;
    CNmNetworkHandleStateProvider   providerUT(stateMachineList);
    NetworkStateType stateAfterUpdated = providerUT.updateState();
    EXPECT_EQ(stateAfterUpdated, NetworkStateType::kNoCom);
}

TEST_F(NmNetworkHandleStateProvider_UT, registerCurrentStateUpdateCallback_shallRegisteredCallbackCollectry)
{
    NetworkStateType currentState = nm_providerUT.getCurrentState();
    EXPECT_EQ(currentState , NetworkStateType::kNoCom);

    // Register callback
    nm_providerUT.registerCurrentStateUpdateCallback([&currentState](NetworkStateType newState) {
        std::cout << "currentState updated:[" << toString(currentState) << "->" << toString(newState) << "]" << std::endl;
        currentState = newState;
    });

    // Set to fullCom
    {
        // Set requestedState
        for (auto& sm : m_smList)
        {
            EXPECT_CALL(*sm, setRequestedState(ENmStateType::fullCom)).Times(1);
        }
        nm_providerUT.setRequestedState(NetworkStateType::kFullCom);
        EXPECT_EQ(nm_providerUT.getRequestedState(), NetworkStateType::kFullCom);

        // Apply requestedState
        for (auto& sm : m_smList)
        {
            EXPECT_CALL(*sm, updateState()).WillOnce(Return(ENmStateType::fullCom));
        }
        NetworkStateType stateAfterUpdated = nm_providerUT.updateState();
        EXPECT_EQ(stateAfterUpdated, NetworkStateType::kFullCom);

        // Check if the callback has been called.
        EXPECT_EQ(currentState, NetworkStateType::kFullCom);
    }

    // Unregister callback
    nm_providerUT.unregisterCurrentStateUpdateCallback();

    // Set to noCom after unregistered
    {
        // Set requestedState to noCom
        for (auto& sm : m_smList)
        {
            EXPECT_CALL(*sm, setRequestedState(ENmStateType::noCom)).Times(1);
        }
        nm_providerUT.setRequestedState(NetworkStateType::kNoCom);
        EXPECT_EQ(nm_providerUT.getRequestedState(), NetworkStateType::kNoCom);

        // Apply requestedState
        for (auto& sm : m_smList)
        {
            EXPECT_CALL(*sm, updateState()).WillOnce(Return(ENmStateType::noCom));
        }

        NetworkStateType stateAfterUpdated = nm_providerUT.updateState();
        EXPECT_EQ(stateAfterUpdated, NetworkStateType::kNoCom);

        // Check if the callback has been called.
        EXPECT_NE(currentState, NetworkStateType::kNoCom);
    }
}

TEST_F(NmNetworkHandleStateProvider_UT, registerNmMessageReceivedCallback_shallCallbackWhenNmMessageIsReceived)
{
    // initialize provider
    for (auto& sm : m_smList)
    {
        EXPECT_CALL(*sm, initialize()).Times(1);
    }
    nm_providerUT.initialize();

    bool isCallbacked = false;
    nm_providerUT.registerNmMessageReceivedCallback(
        [&isCallbacked](const CNmMessageData&) -> void { isCallbacked = true; });

    // Check that the callback is called.
    CNmMessageData nmMsg{{ true }, { 1 } };
    m_channelSM->triggerNmMessageReceivedHandler(nmMsg);
    EXPECT_TRUE(isCallbacked);
}

TEST_F(NmNetworkHandleStateProvider_UT, unregisterNmMessageReceivedCallback_shallNotCallbackAfterUnregistered)
{
    // initialize provider
    for (auto& sm : m_smList)
    {
        EXPECT_CALL(*sm, initialize()).Times(1);
    }
    nm_providerUT.initialize();

    bool isCallbacked = false;
    nm_providerUT.registerNmMessageReceivedCallback(
        [&isCallbacked](const CNmMessageData&) -> void { isCallbacked = true; });

    // unregister callback
    nm_providerUT.unregisterNmMessageReceivedCallback();

    // Check that the callback is not called.
    CNmMessageData nmMsg{{ true }, { 1 } };
    m_channelSM->triggerNmMessageReceivedHandler(nmMsg);
    EXPECT_FALSE(isCallbacked);
}

TEST_F(NmNetworkHandleStateProvider_UT, getLocalNodeIdentifier_shallReturnAllNodeIdsTakenFromStateMachines)
{
    ara::core::Vector<uint8_t> identifiers{};
    nm_providerUT.getLocalNodeIdentifier(identifiers);

    // Check if getLocalNodeIdentifier() have been called for each StateMachines.
    EXPECT_TRUE(m_pnSM->m_getLocalNodeIdentifierIsCalled);
    EXPECT_TRUE(m_channelSM->m_getLocalNodeIdentifierIsCalled);

    // Check if duplicate values have been removed.
    EXPECT_EQ(identifiers.size(), 3U);
    EXPECT_EQ(identifiers[0], m_pnConfig.m_referenceChannelInfoList[0].m_nmNodeId);
    EXPECT_EQ(identifiers[1], m_pnConfig.m_referenceChannelInfoList[1].m_nmNodeId);
    EXPECT_EQ(identifiers[2], m_pnConfig.m_referenceChannelInfoList[2].m_nmNodeId);
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
