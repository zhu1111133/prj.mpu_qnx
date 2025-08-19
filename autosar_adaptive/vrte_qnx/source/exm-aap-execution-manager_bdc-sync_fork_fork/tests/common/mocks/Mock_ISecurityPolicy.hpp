//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file   Mock_ISecurityPolicy.hpp
/// @brief  Definition of class Mock_ISecurityPolicy
//====================================================================================

#ifndef MOCK_ISECURITYPOLICY_HPP_INCLUDED_
#define MOCK_ISECURITYPOLICY_HPP_INCLUDED_

#include "gmock/gmock.h"

#include "utils/ISecurityPolicy.hpp"

namespace exm
{
namespace testing
{

/// @brief class definition Mock_ISecurityPolicy
///
/// Mocking class ISecurityPolicy
class Mock_ISecurityPolicy : public utils::ISecurityPolicy
{
public:
    MOCK_METHOD3(getQNXSecpol, StdReturnType(utils::IMutex& guard, const char* secpolname, uint32_t& type_id));
};
} // namespace testing
} // namespace exm

#endif