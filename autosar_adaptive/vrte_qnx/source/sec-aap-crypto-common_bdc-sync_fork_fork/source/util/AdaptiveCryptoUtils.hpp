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
const size_t AES_BLOCK_SIZE_16{16U};
// coverity[autosar_cpp14_m3_4_1_violation] -> Because of better readability and maintenance.
const size_t AES_WRAP_KEY_SIZE{24U};
const size_t AES_KEYWRAP_BLOCK_SIZE{8U};
const size_t RSA_KEY_SIZE_256{256U};

// KEM-RSA: no padding used for encrypting => random integer size = RSA key size
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Constant required", true)
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] used in KeyEncapsulatorImpl.cpp - PWI #49860
const size_t kEncapsulateRngSize{256U};

} // namespace utils
} // namespace api

#endif /* ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_ADAPTIVECRYPTOUTILS_HPP_ */
