#ifndef UT_UTILS_H_
#define UT_UTILS_H_

#include <cstdint>

const size_t SYMM_KEY_SIZE_24 = 24U;
const size_t SYMM_KEY_SIZE_32 = 32U;
const size_t PRIVATE_KEY_SIZE_3072 = 3072U;

namespace api
{
namespace utils

{
const size_t RSA_KEY_SIZE_384 = 384U;
const size_t RSA_KEY_SIZE_512 = 512U;
const size_t DIGEST_MAX_SIZE_64 = 64U;
const size_t ED25519_KEY_SIZE_32 = 32U;
const size_t ED25519_KEY_SIZE_64 = 64U;
const size_t ECC_KEY_SIZE_32 = 32U;
const size_t ECC_KEY_SIZE_64 = 64U;
const size_t MAX_PUBLIC_DATA_16 = 16U;
const size_t MAX_PUBLIC_DATA_24 = 24U;
const size_t MAX_PUBLIC_DATA_32 = 32U;
} // namespace utils
} // namespace api

#endif // UT_UTILS_H_
