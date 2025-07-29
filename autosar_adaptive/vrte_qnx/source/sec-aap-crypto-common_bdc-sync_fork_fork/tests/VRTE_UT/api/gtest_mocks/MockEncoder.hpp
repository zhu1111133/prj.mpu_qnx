#ifndef MOCKENCODER_HPP
#define MOCKENCODER_HPP

#include "gmock/gmock.h"
#include <gtest/gtest.h>

#include "importfmt_xaap/Decoder.hpp"

namespace svc
{
namespace crypto
{
namespace importfmt
{
namespace encoder
{
namespace test
{
class MockEncoder
{
public:
    MOCK_METHOD(bool,
                Encode,
                (const Format& fmt, ara::core::Span<uint8_t> outBuf, size_t& encodingLength),
                ());
};

extern MockEncoder* p_mockEncoder;

} // namespace test
} // namespace encoder
} // namespace importfmt
} // namespace crypto
} // namespace svc

#endif // MOCKDECODER_HPP
