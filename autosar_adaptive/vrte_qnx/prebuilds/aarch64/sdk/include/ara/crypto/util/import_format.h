/// @copyright  2024 DENSO CORPORATION. All rights reserved.

#ifndef ARA_CRYPTO_UTIL_IMPORT_FORMAT_H_
#define ARA_CRYPTO_UTIL_IMPORT_FORMAT_H_

#include "ara/core/result.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/common/mem_region.h"
#include "ara/crypto/keys/key_slot_content_props.h"

namespace ara
{
namespace crypto
{
namespace util
{
namespace import_format
{

/// @brief Enumeration of encoding types
enum class PayloadEncoding : std::uint32_t
{
    raw = 0,   /// raw format
    der = 1,   /// der format
    pem = 2,   /// pem format
    custom = 3 /// custom format
};

/// @brief Description of the needed fields used for encoding and decoding raw and ASN.1 structures
struct ImportFormat
{
    keys::KeySlotContentProps contentProps{}; /// Key slot content information
    PayloadEncoding encoding{};               /// Encoding type
    bool isSession{};                         /// Store the session variable
    bool isExportable{};                      /// Store the exportability
    ReadWriteMemRegion payload{};             /// Data payload
};

/// @traceid{SWS_CRYPT_EXT_00036}@tracestatus{draft}
/// @brief Creates an ASN.1 encoded object using raw values.
/// @param input the ImportFormat input with raw values
/// @param output the ASN.1 encoded object
/// @return The number of Bytes written to the output buffer
/// @error CryptoErrorDomain::kInsufficientCapacity If the output buffer is too small to store the
/// encoded object
ara::core::Result<size_t> EncodeObject(const ImportFormat& input, ReadWriteMemRegion output);

/// @traceid{SWS_CRYPT_EXT_00038}@tracestatus{draft}
/// @brief Decodes an ASN.1 encoded object into raw values output data.
/// @param input The ASN.1 encoded object
/// @param output Used to update with the raw values output data
/// @return Result will either have value or an error
/// @error CryptoErrorDomain::kInvalidArgument if the input is not ASN1 format
ara::core::Result<void> DecodeObject(const ReadOnlyMemRegion input, ImportFormat& output);

} // namespace import_format
} // namespace util
} // namespace crypto
} // namespace ara

#endif
