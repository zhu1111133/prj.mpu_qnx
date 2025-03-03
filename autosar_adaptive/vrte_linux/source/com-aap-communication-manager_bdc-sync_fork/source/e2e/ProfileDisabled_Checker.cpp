#include "ProfileDisabled_Checker.hpp"

namespace com
{
namespace e2e
{
namespace profile_disabled
{
std::size_t Checker::getE2EHeaderLength()
{
    return 0UL;
}

IE2EChecker::e2eResult Checker::check(const uint8_t*, std::size_t, const uint8_t*, std::size_t)
{
    return e2eResult{com::e2e::InternalProfileCheckStatus::kCheckDisabled, ara::com::e2e::SMState::kStateMDisabled};
}

IE2EChecker::e2eResult Checker::check(MessageType, MessageResult, uint32_t, const uint8_t*, std::size_t)
{
    return e2eResult{com::e2e::InternalProfileCheckStatus::kCheckDisabled, ara::com::e2e::SMState::kStateMDisabled};
}

IE2EChecker::e2eResult Checker::check(MessageType,
                                      MessageResult,
                                      uint32_t&,
                                      uint32_t&,
                                      uint32_t&,
                                      const uint8_t*,
                                      std::size_t)
{
    return e2eResult{com::e2e::InternalProfileCheckStatus::kCheckDisabled, ara::com::e2e::SMState::kStateMDisabled};
}

void Checker::setOffset(uint32_t)
{
}

} // namespace profile_disabled
} // namespace e2e
} // namespace com
