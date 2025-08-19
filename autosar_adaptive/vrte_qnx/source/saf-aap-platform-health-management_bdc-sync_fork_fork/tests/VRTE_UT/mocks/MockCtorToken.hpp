//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#ifndef MOCKCTORTOKEN_HPP_INCLUDED
#define MOCKCTORTOKEN_HPP_INCLUDED

#include <ara/core/result.h>
#include <ara/core/string_view.h>

#include <ara/exec/IStateClient.hpp>

#include "gmock/gmock.h"

namespace ara
{
namespace exec
{

class MockCtorToken : public FunctionGroup::CtorToken
{
public:
    MockCtorToken() = delete;
    virtual ~MockCtorToken() = default;
};

ara::core::StringView s_mockFunctionGroupIdentifierPath{""};

ara::core::Result<FunctionGroup::CtorToken> FunctionGroup::CtorToken::Preconstruct(
    ara::core::StringView metaModelIdentifier) noexcept
{
    FunctionGroup::CtorToken ctorTokenInstance(metaModelIdentifier);

    ara::core::Result<FunctionGroup::CtorToken> ctorTokenResult(ctorTokenInstance);

    s_mockFunctionGroupIdentifierPath = metaModelIdentifier;

    return ctorTokenResult;
}

}  // namespace exec
}  // namespace ara

#endif
