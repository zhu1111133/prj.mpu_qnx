#include "IpcConnectionHandler.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{

CryptoErrc IpcConnectionHandler::HandleInit(const ipc::Connection& conn)
{
    return CryptoErrc::kNoError;
}

void IpcConnectionHandler::HandleConnection(ipc::Connection::Uptr&& conn)
{
}

} // namespace daemon
} // namespace crypto
} // namespace ara
