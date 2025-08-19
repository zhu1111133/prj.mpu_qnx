//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKPHMECUCFGTRANSLATOR_HPP_INCLUDED
#define MOCKPHMECUCFGTRANSLATOR_HPP_INCLUDED

#include <math.h>

#include "bosch/vrte/saf/factory/PhmEcuCfgTranslator.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace factory
{

static ara::core::String s_mockPhmEcuCfgTranslatorResultantInstanceSpecifier;

bool PhmEcuCfgTranslator::toComInstanceSpecifier(const char* const f_iRefContextKey_p,
                                                 ara::core::String& f_returnInstanceSpecifierString_r)
{
    size_t length;

    length = strlen(f_iRefContextKey_p);
    f_returnInstanceSpecifierString_r.reserve(length);
    for (unsigned int index = 0U; index < length; index++)
    {
        if (f_iRefContextKey_p[index] != '$')
        {
            f_returnInstanceSpecifierString_r.push_back(f_iRefContextKey_p[index]);
        }
        else
        {
            if ((index > 0U) && (index < (length - 1U)))
            {
                // '$'-character is in the middle -> replace it by '/'-character in the output string

                f_returnInstanceSpecifierString_r.push_back('/');
            }
        }
    }

    return (!f_returnInstanceSpecifierString_r.empty());
}

}  // namespace factory
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
