/// @copyright 2022 DENSO CORPORATION. All rights reserved.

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

// extern variable declared in MockConnectionClient.hpp
bool mockConnectionClientNewOperatorWillReturnNull = false;

MockConnectionClient* MockConnectionClient::mPtr{nullptr};
} // namespace ut

ConnectionClient::ConnectionClient(const Syscaller& sys,
                                   const Acl& acl,
                                   CtxID id,
                                   crypto_providers::CryptoProviderId provider,
                                   CryptoAlgId algId,
                                   uint32_t timeout):
    ConnectionImpl{sys, acl}
{
    m_CtxId = id;
    m_ServiceProvider = provider;
    mAlgId = algId;
}

ConnectionClient::~ConnectionClient()
{
}

core::Result<void> ConnectionClient::Init()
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

void* ConnectionClient::operator new(std::size_t count) noexcept
{
    if (ut::mockConnectionClientNewOperatorWillReturnNull)
    {
        return nullptr;
    }
    return malloc(count);
}

void ConnectionClient::operator delete(void* ptr) noexcept
{
    free(ptr);
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
