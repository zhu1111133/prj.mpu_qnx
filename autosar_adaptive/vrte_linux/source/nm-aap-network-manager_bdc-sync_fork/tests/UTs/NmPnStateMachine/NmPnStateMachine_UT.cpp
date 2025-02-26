#include <NmPnStateMachine.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <mutex>
#include <memory>
#include <atomic>
#include <typeinfo>

using ::testing::_;
using ::testing::Return;
using ::testing::NotNull;
using ::testing::Ref;
using ::testing::Invoke;
using ::testing::InSequence;
using ::testing::Assign;

using namespace nm;

namespace nm
{
std::atomic<bool> s_killSwitch{false};
std::mutex s_sentCallbackMutex;
std::mutex s_receivedCallbackMutex;
} // namespace nm

class CNmPnStateMachineUT : public CNmPnStateMachine
{
public:
    CNmPnStateMachineUT(const CNmPartialStateMachineConfig& f_config, ara::core::Vector<std::shared_ptr<CNmMessage>> f_msgs)
        : CNmPnStateMachine(f_config, f_msgs)
    {
    }
};

class NmPnStateMachineTest : public testing::Test
{
public:
    NmPnStateMachineTest()
        : m_dummyChannelConfig{},
          m_pnConfig{},
          m_nmMessages{std::make_shared<CNmMessage>(m_dummyChannelConfig), std::make_shared<CNmMessage>(m_dummyChannelConfig)},
          nm_pnStateMachineUT(m_pnConfig, m_nmMessages)
    {
    }

    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }

    CNmChannelConfig m_dummyChannelConfig;
    CNmPartialStateMachineConfig m_pnConfig;
    ara::core::Vector<std::shared_ptr<CNmMessage>> m_nmMessages;
    CNmPnStateMachineUT nm_pnStateMachineUT;
};

TEST_F(NmPnStateMachineTest, getCurrentState_shallReturnNoCom)
{
	// Return value test.
    ENmStateType currentState = nm_pnStateMachineUT.getCurrentState();
    EXPECT_EQ(currentState, ENmStateType::noCom);
}

TEST_F(NmPnStateMachineTest, updateState_shallReturnNoCom)
{
	// Return value test.
    ENmStateType currentState = nm_pnStateMachineUT.updateState();
    EXPECT_EQ(currentState, ENmStateType::noCom);
}

TEST_F(NmPnStateMachineTest, getLocalNodeIdentifier_shallNotGetAnyNodeIds)
{
    ara::core::Vector<uint8_t> identifiers{};
    nm_pnStateMachineUT.getLocalNodeIdentifier(identifiers);

    EXPECT_EQ(identifiers.size(), 0U);
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
