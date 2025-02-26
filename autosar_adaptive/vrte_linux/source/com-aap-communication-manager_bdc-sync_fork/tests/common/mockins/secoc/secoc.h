/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef SECOC_H
#define SECOC_H

#include <cstdint>

namespace ara
{
namespace com
{
namespace secoc
{
enum class VerificationStatusResult : std::uint8_t
{
    kSecOcVerificationSuccess            = 0x00,
    kSecOcVerificationFailure            = 0x01,
    kSecOcFreshnessFailure               = 0x02,
    kSecOcAuthenticationBuildFailure     = 0x03,
    kSecOcNoVerification                 = 0x04,
    kSecOcVerificationFailureOverwritten = 0x05
};

struct VerificationStatusContainer
{
    std::uint16_t freshnessValueID;
    VerificationStatusResult verificationStatus;
    std::uint16_t secOCDataId;
};

} // namespace secoc
} // namespace com
} // namespace ara

#endif // SECOC_H