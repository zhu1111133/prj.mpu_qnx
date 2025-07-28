/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef ARA_IAM_MOCK_GRANTREQUEST_HPP
#define ARA_IAM_MOCK_GRANTREQUEST_HPP

#include "ara/core/result.h"
#include "ara/iam/grantCOMObject.hpp"
#include "ara/iam/grantRequest.hpp"

#include "gmock/gmock.h"
#include <cstdint>
#include <memory>

namespace ara
{
namespace iam
{
namespace grantrequest
{
namespace testing
{
/**
 * @brief Mock class with mocks for all function ::ara::iam::grantrequest::IGrantRequest.
 */
template<typename T>
class Mock_GrantRequest : public ::ara::iam::grantrequest::IGrantRequest<T>
{
public:
    MOCK_METHOD(bool,
                IsGrantedOfferService,
                (const T subject, const uint16_t ServiceId, const uint32_t InstanceId),
                (const override));
    MOCK_METHOD(bool,
                IsGrantedFindService,
                (const T subject, const uint16_t ServiceId, const uint32_t InstanceId),
                (const override));
    MOCK_METHOD(bool,
                IsGrantedRequiredComponent,
                (const T subject, const uint16_t ServiceId, const uint32_t InstanceId, const uint16_t ComponentID),
                (const override));
    MOCK_METHOD(bool,
                IsGrantExists,
                (const T subject,
                 const uint64_t ServiceId,
                 const uint64_t InstanceId,
                 const uint64_t OperationId,
                 const grant::Operations Operation),
                (const override));
};
} // namespace testing
} // namespace grantrequest
} // namespace iam
} // namespace ara

#endif // ARA_IAM_MOCK_GRANTREQUEST_HPP
