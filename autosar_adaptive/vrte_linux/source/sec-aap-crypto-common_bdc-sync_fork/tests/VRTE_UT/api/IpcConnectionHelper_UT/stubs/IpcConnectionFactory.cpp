#include "ConnectionFactory.hpp"

#include "MockConnection.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{

Connection::Uptr Connect(CtxID ctxId, crypto_providers::CryptoProviderId provider, CryptoAlgId algId)
{
    return std::make_unique<ut::MockConnection>();
}

} // namespace ipc
} // namespace crypto
} // namespace ara
