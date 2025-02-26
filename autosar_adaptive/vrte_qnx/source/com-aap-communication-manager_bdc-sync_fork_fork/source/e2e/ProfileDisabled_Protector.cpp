#include "ProfileDisabled_Protector.hpp"

namespace com
{
namespace e2e
{
namespace profile_disabled
{
std::size_t Protector::getE2EHeaderLength()
{
    return 0UL;
}
// clang-format off
// RULECHECKER_comment(2, 1, check_max_parameters, "Function protect of the Protector class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on
ProtectStatus Protector::protect(uint8_t*, std::size_t, const uint8_t*, std::size_t)
{
    return ProtectStatus::kProtectDisabled;
}
// clang-format off
// RULECHECKER_comment(2, 1, check_max_parameters, "Function protect of the Protector class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on
ProtectStatus Protector::protect(MessageType, MessageResult, uint32_t&, uint8_t*, std::size_t)
{
    return ProtectStatus::kProtectDisabled;
}
// clang-format off
// RULECHECKER_comment(2, 1, check_max_parameters, "Function protect of the Protector class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on
ProtectStatus Protector::protect(MessageType, MessageResult, uint32_t, uint32_t, uint8_t*, std::size_t)
{
    return ProtectStatus::kProtectDisabled;
}

void Protector::setOffset(uint32_t)
{
}
} // namespace profile_disabled
} // namespace e2e
} // namespace com
