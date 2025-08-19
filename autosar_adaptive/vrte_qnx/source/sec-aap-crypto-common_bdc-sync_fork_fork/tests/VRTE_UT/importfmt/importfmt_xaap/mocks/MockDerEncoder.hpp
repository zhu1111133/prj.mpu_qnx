#ifndef MOCK_DER_DECODER_HPP
#define MOCK_DER_DECODER_HPP

#include "gmock/gmock.h"
#include <gtest/gtest.h>

#include "ara/core/span.h"
#include "importfmt_xaap/der/Common.hpp"

namespace svc
{
namespace crypto
{
namespace importfmt
{
namespace der
{
namespace ut
{
class MockDerEncoder
{
public:
    MockDerEncoder()
    {
        ON_CALL(*this, SequenceBegin).WillByDefault(::testing::Return(false));
        ON_CALL(*this, SequenceEnd).WillByDefault(::testing::Return(false));
        ON_CALL(*this, PutUnsignedInteger).WillByDefault(::testing::Return(false));
        ON_CALL(*this, PutBoolean).WillByDefault(::testing::Return(false));
        ON_CALL(*this, PutOctetString).WillByDefault(::testing::Return(false));
        ON_CALL(*this, Length).WillByDefault(::testing::Return(0));
        ON_CALL(*this, put).WillByDefault(::testing::Return(false));
        ON_CALL(*this, putLength).WillByDefault(::testing::Return(false));
        ON_CALL(*this, putLongLength).WillByDefault(::testing::Return(false));
        ON_CALL(*this, checkSpace).WillByDefault(::testing::Return(false));
        ON_CALL(*this, checkOffset).WillByDefault(::testing::Return(false));
    }

    MOCK_METHOD(bool, SequenceBegin, ());
    MOCK_METHOD(bool, SequenceEnd, ());
    MOCK_METHOD(bool, PutUnsignedInteger, (asn1::Tag tag, std::uint64_t value));
    MOCK_METHOD(bool, PutBoolean, (asn1::Tag tag, bool value));
    MOCK_METHOD(bool, PutOctetString, (asn1::Tag tag, ara::core::Span<const uint8_t> value));
    MOCK_METHOD(bool, PutBitString, (asn1::Tag tag, ara::core::Span<const uint8_t> value));
    MOCK_METHOD(std::size_t, Length, ());
    MOCK_METHOD(void, Reset, ());
    MOCK_METHOD(bool, put, (size_t & pos, uint8_t v));
    MOCK_METHOD(bool, putLength, (std::size_t length));
    MOCK_METHOD(bool, putLongLength, (size_t & pos, size_t length));
    MOCK_METHOD(bool, checkSpace, (size_t needed), (const));
    MOCK_METHOD(bool, checkOffset, (size_t offset), (const));
};

extern MockDerEncoder* p_mockDerEncoder;

} // namespace ut
} // namespace der
} // namespace importfmt
} // namespace crypto
} // namespace svc

#endif // MOCK_DER_DECODER_HPP
