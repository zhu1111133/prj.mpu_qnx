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
    MockEncoder()
    {
        ON_CALL(*this, Encode).WillByDefault(::testing::Return(false));
    }

    MOCK_METHOD(
        bool,
        Encode,
        (const Format& fmt, std::uint8_t* outBuf, std::size_t outBufSize, size_t& encodingLength),
        ());
};

extern MockEncoder* p_mockEncoder;

} // namespace test
} // namespace encoder
} // namespace importfmt
} // namespace crypto
} // namespace svc

#endif // MOCKDECODER_HPP
