/*
 * AdaptiveCryptoUtils.hpp
 *
 *  Created on: Mar 27, 2019
 *      Author: silvi
 */

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ADAPTIVECRYPTOUTILS_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ADAPTIVECRYPTOUTILS_HPP_

#include <cstdint>
#include <iomanip>
#include <limits>

#include "ara/core/instance_specifier.h"
#include "base_id_types.h"
#include "guid.hpp"
#include "mem_region.h"

namespace api
{
namespace utils
{
const size_t AES_BLOCK_SIZE_16 = 16U;
const size_t AES_WRAP_KEY_SIZE = 24U;
const size_t AES_KEYWRAP_BLOCK_SIZE = 8U;
const size_t SYMM_KEY_SIZE_16 = 16U;
const size_t RSA_KEY_SIZE_256 = 256U;
const size_t ELLIPTIC_SECRET_SIZE_32 = 32U;
const size_t GMAC_IV_SIZE = 12U;

// KEM-RSA: no padding used for encrypting => random integer size = RSA key size
const size_t kEncapsulateRngSize = 256U;

} // namespace utils
} // namespace api

#endif /* ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ADAPTIVECRYPTOUTILS_HPP_ */
