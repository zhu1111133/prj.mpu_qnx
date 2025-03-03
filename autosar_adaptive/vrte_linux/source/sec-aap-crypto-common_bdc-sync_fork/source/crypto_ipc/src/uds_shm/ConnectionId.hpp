#ifndef _CRYPTO_IPC_SERVER_SRC_CONNECTIONID_HPP_
#define _CRYPTO_IPC_SERVER_SRC_CONNECTIONID_HPP_

#include <cstdint>

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
namespace connection_id
{

std::uint64_t Next();
void Set(std::uint64_t value);

} // namespace connection_id
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
