/// @copyright 2022 DENSO CORPORATION. All rights reserved.

// GENERATED FILE, DO NOT EDIT!

#ifndef CRYPTO_API_INC_ALGIDMAPPING_HPP
#define CRYPTO_API_INC_ALGIDMAPPING_HPP

#include "ara/core/string_view.h"
#include "ara/crypto/common/base_id_types.h"

namespace ara
{
namespace crypto
{
namespace cryp
{

CryptoAlgId AlgIdFromName(core::StringView primitiveName);
core::StringView AlgNameFromId(CryptoAlgId algId);

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
