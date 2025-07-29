/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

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
/// @brief Method to generate Uid
/// @param[in] uuidMs Most significant uuid (Universally Unique Identifier type)
/// @param[in] uuidLs Less significant uuid
/// @param[in] useSeed Bool variable for seed (if is used or not)
void GenerateUid(std::uint64_t& uuidMs, std::uint64_t& uuidLs, bool useSeed = false);

}
} // namespace util
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
