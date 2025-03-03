#ifndef CRYPTOAPI_SERVICE_SVC_KEYSTORE_UUID_HPP_
#define CRYPTOAPI_SERVICE_SVC_KEYSTORE_UUID_HPP_

#include <cstdint>

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace util
{
namespace uuid
{

void GenerateUid(std::uint64_t& uuidMs, std::uint64_t& uuidLs, bool useSeed = false);

}
} // namespace util
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
