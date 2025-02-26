#ifndef _IMPORTFMT_DER_COMMON_H_
#define _IMPORTFMT_DER_COMMON_H_

#include <cstdint>

namespace svc
{
namespace crypto
{
namespace importfmt
{
namespace asn1
{

/// Asn1 Tag
using Tag = std::uint8_t;

namespace tag
{

/// class
constexpr Tag kClassConstructed{0x20U};
constexpr Tag kClassContextSpecific{0x80U};

/// primitive tags

// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Constant required", true)
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Constant required PWI #49860
constexpr Tag kBoolean{1U};

// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Constant required", true)
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Constant required PWI #49860
constexpr Tag kInteger{2U};

// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Constant required", true)
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Constant required PWI #49860
constexpr Tag kBitString{3U};

// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Constant required", true)
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] Constant required PWI #49860
constexpr Tag kOctetString{4U};

/// constructed tags
constexpr Tag kSequence{16U | kClassConstructed};

} // namespace tag

} // namespace asn1
} // namespace importfmt
} // namespace crypto
} // namespace svc
#endif
