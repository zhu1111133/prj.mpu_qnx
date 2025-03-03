#ifndef STATE_MACHINE_HPP
#define STATE_MACHINE_HPP

#include "ara/com/e2e/e2e_error_domain.h"
#include "ara/core/vector.h"
#include "e2e/E2EProfiles.hpp"
#include "e2e/e2e_types.hpp"

namespace com
{
namespace e2e
{
class StateMachine final
{
public:
    using E2ESMState     = ara::com::e2e::SMState;
    using E2ECheckStatus = com::e2e::InternalProfileCheckStatus;

    StateMachine(StateMachineConfig config, const uint32_t dataId);
    ~StateMachine() = default;

    StateMachine(const StateMachine&) = delete;
    StateMachine& operator=(const StateMachine&) = delete;
    StateMachine(StateMachine&&)                 = delete;
    StateMachine& operator=(StateMachine&&) = delete;

    static bool isConfigValid(StateMachineConfig config);

    E2ESMState check(const E2ECheckStatus checkStatus);

private:
    StateMachineConfig m_config;
    uint32_t m_dataId;
    ara::core::Vector<E2ECheckStatus> m_profileStatusWindow;
    E2ESMState m_State{E2ESMState::kNoData};
    uint8_t m_windowTopIndex{0U};
    uint8_t m_currentWindowSize{0U};
    uint8_t m_okCount{0U};
    uint8_t m_errorCount{0U};

    void handleStateNoData(const E2ECheckStatus profileStatus);
    void handleStateInit(const E2ECheckStatus profileStatus);
    void handleStateValid(const E2ECheckStatus profileStatus);
    void handleStateInvalid(const E2ECheckStatus profileStatus);
    void addStatus(const E2ECheckStatus profileStatus);
    void clearStatus();
    void changeState(const E2ESMState nextState);
    uint8_t getOldestIndex() const;
    void calculateTransitionChanges(const uint8_t nextWindowSize);
    void transitionToLargerWindow(uint8_t difference);
    void transitionToSmallerWindow(uint8_t difference);
    static std::string getStateAsString(const E2ESMState state);
};

} // namespace e2e
} // namespace com

#endif
