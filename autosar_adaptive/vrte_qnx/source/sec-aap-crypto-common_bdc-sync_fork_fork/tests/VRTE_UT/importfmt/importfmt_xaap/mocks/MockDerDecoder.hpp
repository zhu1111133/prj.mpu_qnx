#ifndef MOCK_DER_DECODER_HPP
#define MOCK_DER_DECODER_HPP

#include "gmock/gmock.h"
#include <gtest/gtest.h>

#include "importfmt_xaap/der/Common.hpp"

namespace svc
{
namespace crypto
{
namespace importfmt
{
namespace der
{
namespace test
{
class MockDerDecoder
{
public:
    static MockDerDecoder* p_mockDerDecoder;

    MockDerDecoder()
    {
        p_mockDerDecoder = this;
        ON_CALL(*this, getUnsignedInteger).WillByDefault(::testing::Return(false));
        ON_CALL(*this, getBoolean).WillByDefault(::testing::Return(false));
        ON_CALL(*this, getOctetString).WillByDefault(::testing::Return(false));
        ON_CALL(*this, skip).WillByDefault(::testing::Return(false));
        ON_CALL(*this, expectTag).WillByDefault(::testing::Return(false));
        ON_CALL(*this, getLength).WillByDefault(::testing::Return(false));
    }

    ~MockDerDecoder()
    {
        p_mockDerDecoder = nullptr;
    }

    MOCK_METHOD(void, ctor, (const std::uint8_t* in, std::size_t inSize));

    MOCK_METHOD(bool, getUnsignedInteger, (std::uint64_t & value));

    MOCK_METHOD(bool, getBoolean, (bool& value), ());

    MOCK_METHOD(bool, getOctetString, (const std::uint8_t*& addr, size_t& size));

    MOCK_METHOD(bool, skip, (std::size_t bytesToSkip));

    MOCK_METHOD(bool, expectTag, (asn1::Tag expectedTag));

    MOCK_METHOD(bool, getLength, (std::size_t & outLength));
};

} // namespace test
} // namespace der
} // namespace importfmt
} // namespace crypto
} // namespace svc

#endif // MOCK_DER_DECODER_HPP
