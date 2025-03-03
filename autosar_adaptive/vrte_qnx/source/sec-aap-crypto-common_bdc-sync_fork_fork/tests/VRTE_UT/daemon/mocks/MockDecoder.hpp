#ifndef MOCKDECODER_HPP
#define MOCKDECODER_HPP

#include "gmock/gmock.h"
#include <gtest/gtest.h>

#include "importfmt_xaap/Decoder.hpp"

namespace svc
{
namespace crypto
{
namespace importfmt
{
namespace test
{
class MockDecoder
{
public:
    MockDecoder()
    {
        ON_CALL(*this, Decode).WillByDefault(::testing::Return(false));
    }

    MOCK_METHOD(void, Decoder, (const std::uint8_t* in, std::size_t inSize), ());

    MOCK_METHOD(bool, Decode, (Format & fmt), ());
};

extern MockDecoder* p_mockDecoder;

} // namespace test
} // namespace importfmt
} // namespace crypto
} // namespace svc

#endif // MOCKDECODER_HPP
