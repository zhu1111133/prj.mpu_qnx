/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef ARA_IAM_MOCK_IAM_HPP
#define ARA_IAM_MOCK_IAM_HPP

#include "ara/core/result.h"
#include "ara/iam/grantRequest.hpp"

#include "gmock/gmock.h"
#include <cstdint>
#include <memory>

namespace ara
{
namespace iam
{
namespace testing
{
/**
 * @brief Mock class with mocks for all function ara::iam::Iam.
 */
class Mock_Iam
{
public:
    MOCK_METHOD(ara::core::Result<bool>, Init, ());
    MOCK_METHOD(std::shared_ptr<grantrequest::IGrantRequest<uint64_t>>, GenerateGrantRequestPIPC, ());
    MOCK_METHOD(std::shared_ptr<grantrequest::IGrantRequest<std::string>>, GenerateGrantRequestSomeIP, ());
};

} // namespace testing

} // namespace iam
} // namespace ara

#endif // ARA_IAM_MOCK_IAM_HPP
