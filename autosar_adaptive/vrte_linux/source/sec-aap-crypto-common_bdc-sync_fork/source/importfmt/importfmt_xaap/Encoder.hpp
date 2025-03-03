#ifndef _IMPORTFMT_ENCODER_H_
#define _IMPORTFMT_ENCODER_H_

#include "Common.hpp"
#include "der/Encoder.hpp"

namespace svc
{
namespace crypto
{
namespace importfmt
{
namespace encoder
{
bool Encode(const Format& fmt,
            std::uint8_t* outBuf,
            std::size_t outBufSize,
            size_t& encodingLength);
}
} // namespace importfmt
} // namespace crypto
} // namespace svc

#endif
