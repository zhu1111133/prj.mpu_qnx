#include "ConnectionClient.hpp"

#include "MockConnectionClient.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

namespace ut
{
MockConnectionClient* MockConnectionClient::mPtr{nullptr};
}

ConnectionClient::ConnectionClient(const Syscaller& sys,
                                   CtxID id,
                                   crypto_providers::CryptoProviderId provider,
                                   CryptoAlgId algId):
    ConnectionImpl{sys}
{
    m_CtxId = id;
    m_ServiceProvider = provider;
    mAlgId = algId;
}

ConnectionClient::~ConnectionClient()
{
}

bool ConnectionClient::Init()
{
    return ut::MockConnectionClient::mPtr->Init();
}

bool ConnectionClient::Deinit()
{
    return true;
}

bool ConnectionClient::waitForIOEvent()
{
    return true;
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
