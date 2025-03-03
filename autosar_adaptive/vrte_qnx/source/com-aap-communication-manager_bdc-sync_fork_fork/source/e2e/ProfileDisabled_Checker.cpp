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
// clang-format off
// RULECHECKER_comment(2, 1, check_max_parameters, "Function check() of the Checker class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on
IE2EChecker::e2eResult Checker::check(const uint8_t*, std::size_t, const uint8_t*, std::size_t)
{
    return e2eResult{com::e2e::InternalProfileCheckStatus::kCheckDisabled, ara::com::e2e::SMState::kStateMDisabled};
}
// clang-format off
// RULECHECKER_comment(2, 1, check_max_parameters, "Function check() of the Checker class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on
IE2EChecker::e2eResult Checker::check(MessageType, MessageResult, uint32_t, const uint8_t*, std::size_t)
{
    return e2eResult{com::e2e::InternalProfileCheckStatus::kCheckDisabled, ara::com::e2e::SMState::kStateMDisabled};
}
// clang-format off
// RULECHECKER_comment(2, 1, check_max_parameters, "Function check() of the Checker class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on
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
