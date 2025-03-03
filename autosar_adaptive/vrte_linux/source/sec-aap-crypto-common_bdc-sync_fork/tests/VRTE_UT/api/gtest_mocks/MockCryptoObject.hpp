/*
 * MockCryptoObject.hpp
 *
 *  Created on: Jul 22, 2022
 *      Author: silvi
 */

#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKCRYPTOOBJECT_HPP_
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKCRYPTOOBJECT_HPP_

#include "ara/crypto/cryp/cryobj/crypto_object.h"
#include "gmock/gmock.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
class MockCryptoObject : public cryp::CryptoObject
{
public:
    MOCK_METHOD(cryp::CryptoPrimitiveId::Uptr,
                GetCryptoPrimitiveId,
                (),
                (const, noexcept, override));
    MOCK_METHOD(bool, IsSession, (), (const, noexcept, override));
    MOCK_METHOD(bool, IsExportable, (), (const, noexcept, override));
    MOCK_METHOD(COIdentifier, GetObjectId, (), (const, noexcept, override));
    MOCK_METHOD(COIdentifier, HasDependence, (), (const, noexcept, override));
    MOCK_METHOD(std::size_t, GetPayloadSize, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, Save, (IOInterface&), (const, noexcept, override));
};

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKCRYPTOOBJECT_HPP_ */
