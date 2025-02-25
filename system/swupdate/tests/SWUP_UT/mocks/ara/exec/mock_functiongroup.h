//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
//=============================================================================

#ifndef MOCK_FUNCTIONGROUP_H_INCLUDED
#define MOCK_FUNCTIONGROUP_H_INCLUDED

namespace ara
{
namespace exec
{

FunctionGroup::FunctionGroup(ara::core::String f_shortName)
{
    short_name = f_shortName;
}

FunctionGroup::FunctionGroup(FunctionGroup&& fg) noexcept
{
    short_name = fg.short_name;
}

FunctionGroup::~FunctionGroup() {}

} /* namespace exec */
} /* namespace ara */

#endif  // MOCK_FUNCTIONGROUP_H_INCLUDED
