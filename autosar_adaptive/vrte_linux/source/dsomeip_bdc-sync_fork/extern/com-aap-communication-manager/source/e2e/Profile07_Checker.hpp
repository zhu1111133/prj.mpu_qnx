#ifndef PROFILE_07_CHECKER_HPP
#define PROFILE_07_CHECKER_HPP

#include "Profile07_Common.hpp"
#include "StateMachine.hpp"

namespace com
{
namespace e2e
{
namespace profile07
{
class Checker : public IE2EChecker, protected ProfileCommon
{
public:
    using E2ESMState = ara::com::e2e::SMState;

    Checker(const ProfileConfig_07& profileConfig);

    std::size_t getE2EHeaderLength() override;
    e2eResult check(const uint8_t* buffer,
                            std::size_t length,
                            const uint8_t* additionalHeader,
                            std::size_t additionalHeaderLength) override;

    e2eResult check(MessageType messageType,
                            MessageResult messageResult,
                            uint32_t counter,
                            const uint8_t* buffer,
                            std::size_t length) override;
    e2eResult check(MessageType messageType,
                            MessageResult messageResult,
                            uint32_t& dataId,
                            uint32_t& sourceId,
                            uint32_t& counter,
                            const uint8_t* buffer,
                            std::size_t length) override;
    void setOffset(uint32_t offset) override;

private:
    /**
     * @brief Checks the E2E header to be valid
     * @param buffer Input buffer which contains the E2E header
     * @param length Size of the Input buffer
     * @param result Output of the E2E validation
     */
    void checkData(const uint8_t* buffer, uint32_t length, e2eResult& result);

    E2ESMState m_smStatus{E2ESMState::kStateMDisabled};
    bool m_receivedAny{false};
    StateMachine m_stateMachine;
};

} // namespace profile07
} // namespace e2e
} // namespace com

#endif
