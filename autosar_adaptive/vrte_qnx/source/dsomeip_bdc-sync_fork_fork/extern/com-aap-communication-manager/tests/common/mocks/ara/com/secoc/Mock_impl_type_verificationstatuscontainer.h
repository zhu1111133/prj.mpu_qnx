/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef ARA_COM_TESTING_MOCK_IMPL_TYPE_VERIFICATIONSTATUSCONTAINER_H
#define ARA_COM_TESTING_MOCK_IMPL_TYPE_VERIFICATIONSTATUSCONTAINER_H

#include "Mock_impl_type_verificationstatusresult.h"

#include <cstdint>
namespace ara
{
namespace com
{
namespace secoc
{
namespace testing
{
struct Mock_VerificationStatusContainer
{
    uint16_t freshnessValueID;
    Mock_VerificationStatusResult verificationStatus;
    uint16_t secOCDataId;
};
} // namespace testing
} // namespace secoc
} // namespace com
} // namespace ara
#endif