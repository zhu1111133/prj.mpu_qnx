#ifndef _IMPORTFMT_DER_COMMON_H_
#define _IMPORTFMT_DER_COMMON_H_

#include <cstdint>

namespace svc
{
namespace crypto
{
namespace importfmt
{
namespace der
{
using Tag = std::uint8_t;

static const der::Tag kSequenceTag = 0x30U; // 0b00110000
static const der::Tag kContextSpecificTag = 0x80U;  // 0b10000000

} // namespace der
} // namespace importfmt
} // namespace crypto
} // namespace svc
#endif
