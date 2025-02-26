#ifndef SOURCE_CRYPTOAPI_INC_UTIL_COMMONCONSTANTS_HPP
#define SOURCE_CRYPTOAPI_INC_UTIL_COMMONCONSTANTS_HPP

#include <cstddef>

namespace api
{
namespace utils
{

// used as default capacity for VolatileTrustedContainer and
// as maximum capacity for crypto objects stored in daemon RamKeyContainer
const std::size_t kMaxCryptoObjectCapacity{3U * 1024U}; // 3KB

} // namespace utils
} // namespace api

#endif
