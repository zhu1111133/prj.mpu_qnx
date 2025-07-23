//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/core/mock_instance_specifier.hpp
/// @brief     Mock instance_specifier
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_INSTANCE_SPECIFIER_HPP_INCLUDED
#define MOCK_INSTANCE_SPECIFIER_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

// all header included by "ara/core/instance_specifier" must be included here
#include "ara/core/core_error_domain.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include <algorithm>

namespace ara
{
namespace core
{

inline namespace noncompliant{

// forward declaration
class InstanceSpecifier;

class InstanceSpecifierBase
{
public:
    static ara::core::Result<ara::core::InstanceSpecifier> Create(const ara::core::StringView path);
};

}  // namespace noncompliant
}  // namespace core
}  // namespace ara

// inject base class to get our own "Create" method
#define final : public InstanceSpecifierBase
// to mock the inline implemented "Create" method, it will be renamed
#define Create CreateOriginal
#include "ara/core/instance_specifier.h"
#undef final
#undef Create

namespace ara
{
namespace core
{
class MockInstanceSpecifier
{
public:
    MOCK_METHOD1(Create, ara::core::Result<ara::core::InstanceSpecifier>(const ara::core::StringView));
};

MockInstanceSpecifier* g_MockInstanceSpecifierPtr = nullptr;

CREATE_MOCK_INSTANCE(MockInstanceSpecifier, g_MockInstanceSpecifierPtr);

ara::core::Result<ara::core::InstanceSpecifier> InstanceSpecifierBase::Create(const ara::core::StringView path)
{
    return g_MockInstanceSpecifierPtr->Create(path);
}

}  // namespace core
}  // namespace ara

#endif  // MOCK_INSTANCE_SPECIFIER_HPP_INCLUDED
