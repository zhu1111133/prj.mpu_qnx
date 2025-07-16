/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef ARA_COM_TESTING_MOCK_IMPL_TYPE_VERIFICATIONSTATUSRESULT_H
#define ARA_COM_TESTING_MOCK_IMPL_TYPE_VERIFICATIONSTATUSRESULT_H

#include <cstdint>

namespace ara
{
namespace com
{
namespace secoc
{
namespace testing
{
enum class Mock_VerificationStatusResult : uint8_t
{
    kSecOcVerificationSuccess            = 0x00U,
    kSecOcVerificationFailure            = 0x01U,
    kSecOcFreshnessFailure               = 0x02U,
    kSecOcAuthenticationBuildFailure     = 0x03U,
    kSecOcNoVerification                 = 0x04U,
    kSecOcVerificationFailureOverwritten = 0x05U
};
}
} // namespace secoc
} // namespace com
} // namespace ara

#endif