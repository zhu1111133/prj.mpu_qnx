//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_IAM_MOCK_IAM_HPP
#define COM_IAM_MOCK_IAM_HPP

#include "iam/IamTypes.hpp"

#include <gmock/gmock.h>

namespace com
{
namespace iam
{
namespace mock
{
class Mock_Iam
{
public:
    MOCK_METHOD(bool, isOfferGranted, (OfferGrantInfo), (const));
    MOCK_METHOD(bool, isFindGranted, (FindGrantInfo), (const));
    MOCK_METHOD(bool, isProviderComponentGranted, (ComponentGrantInfo), (const));
    MOCK_METHOD(bool, isRequiredComponentGranted, (ComponentGrantInfo), (const));
};
} // namespace mock
} // namespace iam
} // namespace com

#endif
