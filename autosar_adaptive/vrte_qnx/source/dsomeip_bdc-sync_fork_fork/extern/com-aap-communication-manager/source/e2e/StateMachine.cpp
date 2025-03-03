#include "StateMachine.hpp"

#include "utils/Logger.hpp"

#include <algorithm>

namespace com
{
namespace e2e
{
StateMachine::StateMachine(StateMachineConfig config, const uint32_t dataId)
    : m_config(config), m_dataId(dataId), m_profileStatusWindow{config.windowSizeValid, E2ECheckStatus::kNotAvailable}
{
    utils::Logger::GetInstance().LogDebug()
        << "StateMachine Ctor: DataId=" << m_dataId
        << " windowSizeValid=" << static_cast<uint32_t>(m_config.windowSizeValid)
        << " windowSizeInvalid=" << static_cast<uint32_t>(m_config.windowSizeInvalid)
        << " windowSizeInit=" << static_cast<uint32_t>(m_config.windowSizeInit)
        << " clearFromValidToInvalid=" << static_cast<uint32_t>(m_config.clearFromValidToInvalid)
        << " maxErrorStateInit=" << static_cast<uint32_t>(m_config.maxErrorStateInit)
        << " maxErrorStateInvalid=" << static_cast<uint32_t>(m_config.maxErrorStateInvalid)
        << " maxErrorStateValid=" << static_cast<uint32_t>(m_config.maxErrorStateValid)
        << " minOkStateInit=" << static_cast<uint32_t>(m_config.minOkStateInit)
        << " minOkStateInvalid=" << static_cast<uint32_t>(m_config.minOkStateInvalid)
        << " minOkStateValid=" << static_cast<uint32_t>(m_config.minOkStateValid);
}

bool StateMachine::isConfigValid(StateMachineConfig config)
{
    bool checkOk{true};

    utils::Logger::GetInstance().LogDebug()
        << "StateMachine isConfigValid:"
        << " windowSizeValid=" << static_cast<uint32_t>(config.windowSizeValid)
        << " windowSizeInvalid=" << static_cast<uint32_t>(config.windowSizeInvalid)
        << " windowSizeInit=" << static_cast<uint32_t>(config.windowSizeInit)
        << " clearFromValidToInvalid=" << static_cast<uint32_t>(config.clearFromValidToInvalid)
        << " maxErrorStateInit=" << static_cast<uint32_t>(config.maxErrorStateInit)
        << " maxErrorStateInvalid=" << static_cast<uint32_t>(config.maxErrorStateInvalid)
        << " maxErrorStateValid=" << static_cast<uint32_t>(config.maxErrorStateValid)
        << " minOkStateInit=" << static_cast<uint32_t>(config.minOkStateInit)
        << " minOkStateInvalid=" << static_cast<uint32_t>(config.minOkStateInvalid)
        << " minOkStateValid=" << static_cast<uint32_t>(config.minOkStateValid);

    if ((config.windowSizeValid < 1U) || (config.windowSizeInvalid > config.windowSizeValid)
        || (config.windowSizeInit > config.windowSizeValid))
    {
        utils::Logger::GetInstance().LogError()
            << "State Machine invalid:"
            << " Window Size Configuration error!"
            << "  windowSizeValid (" << static_cast<uint32_t>(config.windowSizeValid) << ")"
            << "should be >= 1"
            << "; windowSizeInvalid (" << static_cast<uint32_t>(config.windowSizeInvalid) << ")"
            << " should be <= then windowSizeValid(" << static_cast<uint32_t>(config.windowSizeValid) << ")"
            << "; windowSizeInit (" << static_cast<uint32_t>(config.windowSizeInit) << ")"
            << " should be <= then windowSizeValid(" << static_cast<uint32_t>(config.windowSizeValid) << ")";
        checkOk = false;
    }

    if ((config.maxErrorStateInit > config.maxErrorStateValid)
        || (config.maxErrorStateInit < config.maxErrorStateInvalid))
    {
        utils::Logger::GetInstance().LogError()
            << "State Machine invalid:"
            << " Max Error State Configuration error!"
            << "  maxErrorStateValid (" << static_cast<uint32_t>(config.maxErrorStateValid) << ")"
            << " should be >= then maxErrorStateInit (" << static_cast<uint32_t>(config.maxErrorStateInit) << ")"
            << " that should be >= then maxErrorStateInvalid(" << static_cast<uint32_t>(config.maxErrorStateInvalid)
            << ")";
        checkOk = false;
    }

    if ((config.minOkStateInit < config.minOkStateValid) || (config.minOkStateInit > config.minOkStateInvalid)
        || (config.minOkStateValid < 1U))
    {
        utils::Logger::GetInstance().LogError()
            << "State Machine invalid:"
            << " Min Ok State Configuration error!"
            << "  minOkStateInvalid (" << static_cast<uint32_t>(config.minOkStateInvalid) << ")"
            << " should be >= then minOkStateInit (" << static_cast<uint32_t>(config.minOkStateInit) << ")"
            << " that should be >= then minOkStateValid(" << static_cast<uint32_t>(config.minOkStateValid) << ")"
            << " that should be >= then 1"
            << ")";
        checkOk = false;
    }

    if ((config.windowSizeValid < (config.minOkStateInit + config.maxErrorStateInit))
        || (config.windowSizeValid < (config.minOkStateValid + config.maxErrorStateValid))
        || (config.windowSizeValid < (config.minOkStateInvalid + config.maxErrorStateInvalid)))
    {
        utils::Logger::GetInstance().LogError()
            << "State Machine invalid:"
            << " Window Size Valid Configuration error!"
            << "  windowSizeValid (" << static_cast<uint32_t>(config.windowSizeValid) << ")"
            << " should be >= then minOkStateInit (" << static_cast<uint32_t>(config.minOkStateInit) << ")"
            << " + maxErrorStateInit(" << static_cast<uint32_t>(config.maxErrorStateInit) << ")"
            << "  windowSizeValid (" << static_cast<uint32_t>(config.windowSizeValid) << ")"
            << " should be >= then minOkStateValid (" << static_cast<uint32_t>(config.minOkStateValid) << ")"
            << " + maxErrorStateValid(" << static_cast<uint32_t>(config.maxErrorStateValid) << ")"
            << "  windowSizeValid (" << static_cast<uint32_t>(config.windowSizeValid) << ")"
            << " should be >= then minOkStateInvalid (" << static_cast<uint32_t>(config.minOkStateInvalid) << ")"
            << " + maxErrorStateInvalid(" << static_cast<uint32_t>(config.maxErrorStateInvalid) << ")";
        checkOk = false;
    }

    return checkOk;
}

StateMachine::E2ESMState StateMachine::check(const E2ECheckStatus checkStatus)
{
    switch (m_State)
    {
    case E2ESMState::kNoData:
        handleStateNoData(checkStatus);
        break;
    case E2ESMState::kInit:
        handleStateInit(checkStatus);
        break;
    case E2ESMState::kValid:
        handleStateValid(checkStatus);
        break;
    case E2ESMState::kInvalid:
        handleStateInvalid(checkStatus);
        break;
    case E2ESMState::kStateMDisabled:
    default:
        utils::Logger::GetInstance().LogError() << "StateMachine::check Invalid switch branch!";
        break;
    }
    return m_State;
}

void StateMachine::handleStateNoData(const E2ECheckStatus profileStatus)
{
    if ((profileStatus != E2ECheckStatus::kError) && (profileStatus != E2ECheckStatus::kNoNewData)
        && (profileStatus != E2ECheckStatus::kNotAvailable))
    {
        changeState(E2ESMState::kInit);
    }
}

void StateMachine::handleStateInit(const E2ECheckStatus profileStatus)
{
    addStatus(profileStatus);
    if ((m_errorCount <= m_config.maxErrorStateInit) && (m_okCount >= m_config.minOkStateInit))
    {
        changeState(E2ESMState::kValid);
    }
    else if (m_errorCount > m_config.maxErrorStateInit)
    {
        changeState(E2ESMState::kInvalid);
    }
}

void StateMachine::handleStateValid(const E2ECheckStatus profileStatus)
{
    addStatus(profileStatus);
    if ((m_errorCount <= m_config.maxErrorStateValid) && (m_okCount >= m_config.minOkStateValid))
    {
        // Remain in valid state
    }
    else
    {
        changeState(E2ESMState::kInvalid);
    }
}

void StateMachine::handleStateInvalid(const E2ECheckStatus profileStatus)
{
    addStatus(profileStatus);
    if ((m_errorCount <= m_config.maxErrorStateInvalid) && (m_okCount >= m_config.minOkStateInvalid))
    {
        changeState(E2ESMState::kValid);
    }
}

void StateMachine::addStatus(const E2ECheckStatus profileStatus)
{
    // Check oldest element in the list and update counters
    uint8_t oldestIndex{getOldestIndex()};
    if (m_profileStatusWindow[static_cast<std::size_t>(oldestIndex)] == E2ECheckStatus::kOk)
    {
        m_okCount--;
    }
    else if (m_profileStatusWindow[static_cast<std::size_t>(oldestIndex)] == E2ECheckStatus::kError)
    {
        m_errorCount--;
    }

    // Add newest element to the list and update counters
    m_profileStatusWindow[static_cast<std::size_t>(m_windowTopIndex)] = profileStatus;

    if (profileStatus == E2ECheckStatus::kOk)
    {
        m_okCount++;
    }
    else if (profileStatus == E2ECheckStatus::kError)
    {
        m_errorCount++;
    }

    if (m_windowTopIndex == (m_profileStatusWindow.size() - 1UL))
    {
        m_windowTopIndex = 0U;
    }
    else
    {
        m_windowTopIndex++;
    }
}

void StateMachine::clearStatus()
{
    std::fill(m_profileStatusWindow.begin(), m_profileStatusWindow.end(), E2ECheckStatus::kNotAvailable);
    m_okCount        = 0U;
    m_errorCount     = 0U;
    m_windowTopIndex = 0U;
}

void StateMachine::changeState(const StateMachine::E2ESMState nextState)
{
    utils::Logger::GetInstance().LogDebug()
        << "StateMachine::changeState: DataId=" << m_dataId << " currentState=" << getStateAsString(m_State)
        << " nextState=" << getStateAsString(nextState) << " okCount=" << static_cast<uint32_t>(m_okCount)
        << " errorCount=" << static_cast<uint32_t>(m_errorCount);
    switch (nextState)
    {
    case E2ESMState::kInit:
        m_currentWindowSize = m_config.windowSizeInit;
        m_State             = E2ESMState::kInit;
        break;
    case E2ESMState::kValid:
        calculateTransitionChanges(m_config.windowSizeValid);
        m_currentWindowSize = m_config.windowSizeValid;
        m_State             = E2ESMState::kValid;
        break;
    case E2ESMState::kInvalid:
        if (m_config.clearFromValidToInvalid)
        {
            clearStatus();
        }
        else
        {
            calculateTransitionChanges(m_config.windowSizeInvalid);
        }
        m_currentWindowSize = m_config.windowSizeInvalid;
        m_State             = E2ESMState::kInvalid;
        break;
    case E2ESMState::kNoData:
    case E2ESMState::kStateMDisabled:
    default:
        utils::Logger::GetInstance().LogError() << "StateMachine::changeState Invalid switch branch!";
        break;
    }
}

uint8_t StateMachine::getOldestIndex() const
{
    uint8_t oldestIndex{0U};

    if (m_windowTopIndex < m_currentWindowSize)
    {
        oldestIndex = static_cast<uint8_t>(m_config.windowSizeValid - (m_currentWindowSize - m_windowTopIndex));
    }
    else
    {
        oldestIndex = static_cast<uint8_t>(m_windowTopIndex - m_currentWindowSize);
    }

    return oldestIndex;
}

void StateMachine::calculateTransitionChanges(const uint8_t nextWindowSize)
{
    if (nextWindowSize > m_currentWindowSize)
    {
        uint8_t difference{static_cast<uint8_t>(nextWindowSize - m_currentWindowSize)};
        transitionToLargerWindow(difference);
    }
    else if (nextWindowSize < m_currentWindowSize)
    {
        uint8_t difference{static_cast<uint8_t>(m_currentWindowSize - nextWindowSize)};
        transitionToSmallerWindow(difference);
    }
}

void StateMachine::transitionToLargerWindow(uint8_t difference)
{
    uint8_t currentOldestIndex{getOldestIndex()};

    // Clear all N oldest elements, where N = nextWindowSize - m_currentWindowSize
    // The current window oldest index should not be cleared, because of this we need
    // to start at currentOldestIndex - 1
    if (currentOldestIndex == 0U)
    {
        currentOldestIndex = static_cast<uint8_t>(static_cast<uint8_t>(m_profileStatusWindow.size() & 0xFFu)
                                                  - static_cast<uint8_t>(1u));
    }
    else
    {
        currentOldestIndex--;
    }
    while (difference != 0U)
    {
        m_profileStatusWindow[static_cast<std::size_t>(currentOldestIndex)] = E2ECheckStatus::kNotAvailable;
        // wrap around
        if (currentOldestIndex == 0U)
        {
            currentOldestIndex = static_cast<uint8_t>(static_cast<uint8_t>(m_profileStatusWindow.size() & 0xFFUL)
                                                      - static_cast<uint8_t>(1UL));
        }
        else
        {
            currentOldestIndex--;
        }
        difference--;
    }
}

void StateMachine::transitionToSmallerWindow(uint8_t difference)
{
    uint8_t currentOldestIndex{getOldestIndex()};

    // Go Right from currentOldestIndex resulting in decrementation of m_okCount and m_errorCount
    while (difference != 0U)
    {
        if (m_profileStatusWindow[static_cast<std::size_t>(currentOldestIndex)] == E2ECheckStatus::kOk)
        {
            m_okCount--;
        }
        else if (m_profileStatusWindow[static_cast<std::size_t>(currentOldestIndex)] == E2ECheckStatus::kError)
        {
            m_errorCount--;
        }

        currentOldestIndex++;
        // wrap around
        if (currentOldestIndex == m_profileStatusWindow.size())
        {
            currentOldestIndex = 0U;
        }
        difference--;
    }
}

std::string StateMachine::getStateAsString(const StateMachine::E2ESMState state)
{
    std::string retVal;
    switch (state)
    {
    case E2ESMState::kNoData:
        retVal = "NoDataState";
        break;
    case E2ESMState::kInit:
        retVal = "InitState";
        break;
    case E2ESMState::kValid:
        retVal = "ValidState";
        break;
    case E2ESMState::kInvalid:
        retVal = "InvalidState";
        break;
    case E2ESMState::kStateMDisabled:
    default:
        retVal = "DisabledState";
        break;
    }
    return retVal;
}

} // namespace e2e
} // namespace com
