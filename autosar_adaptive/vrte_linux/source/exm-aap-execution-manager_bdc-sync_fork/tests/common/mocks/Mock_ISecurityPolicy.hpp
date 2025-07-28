//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   Mock_ISecurityPolicy.hpp
/// @brief  Definition of class Mock_ISecurityPolicy
//=============================================================================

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
}
} // namespaces

#endif