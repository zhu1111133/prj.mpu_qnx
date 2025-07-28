#ifndef PROFILE06_CHECKER_HPP
#define PROFILE06_CHECKER_HPP

#include "Profile06_Common.hpp"
#include "StateMachine.hpp"

namespace com
{
namespace e2e
{
namespace profile06
{
class Checker : public IE2EChecker, protected ProfileCommon
{
public:
    using E2ESMState = ara::com::e2e::SMState;

    Checker(const ProfileConfig_06& cfg);

    std::size_t getE2EHeaderLength() override;
    e2eResult check(const uint8_t* buf,
                            std::size_t len,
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
     * @brief Check if E2E header is valid
     * @param buf Input buffer which contains the E2E header
     * @param len Size of the input buffer
     * @return Output of the validation
     */
    e2eResult checkData(const uint8_t* buf, std::size_t len);

    E2ESMState m_smStatus{E2ESMState::kStateMDisabled};
    bool m_receivedAny{false};
    StateMachine m_stateMachine;
};

} // namespace profile06
} // namespace e2e
} // namespace com

#endif
