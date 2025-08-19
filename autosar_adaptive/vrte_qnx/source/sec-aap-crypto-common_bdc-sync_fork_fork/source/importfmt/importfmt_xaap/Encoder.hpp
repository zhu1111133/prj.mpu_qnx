/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef _IMPORTFMT_ENCODER_H_
#define _IMPORTFMT_ENCODER_H_

#include "Common.hpp"
#include "ara/core/span.h"
#include "der/Encoder.hpp"

namespace svc
{
namespace crypto
{
namespace importfmt
{
namespace encoder
{

/// Encode a given format into the output buffer
/// @param[in] in  the input buffer
/// @param[out] in  the input buffer
/// @param[out] encodingLength how many bytes were written into outBuf
/// @returns true if
bool Encode(const Format& fmt, ara::core::Span<uint8_t> outBuf, size_t& encodingLength);

} // namespace encoder
} // namespace importfmt
} // namespace crypto
} // namespace svc

#endif
