/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKCONNECTION_HPP_
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKCONNECTION_HPP_

#include "gmock/gmock.h"

#include "Connection.hpp"

using namespace ::testing;

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace ut
{

class MockConnection : public Connection
{
public:
    MockConnection();
    virtual ~MockConnection();

    MOCK_METHOD(CryptoDataType*, GetTargetMem, (), (const, override));
    MOCK_METHOD(CtxID, GetCtxId, (), (const, override));
    MOCK_METHOD(crypto_providers::CryptoProviderId, GetServiceProvider, (), (const, override));
    MOCK_METHOD(std::uint64_t, GetConnectionID, (), (const, override));
    MOCK_METHOD(bool, GetPeerCredentials, (PeerCredentials & credentials), (const, override));
    MOCK_METHOD(bool, Send, (const void* buf, size_t bufSize), (override));
    MOCK_METHOD(bool, Recv, (void* buf, size_t& bufSize), (override));
    MOCK_METHOD(CryptoAlgId, GetAlgId, (), (const, override));
};

} // namespace ut
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
