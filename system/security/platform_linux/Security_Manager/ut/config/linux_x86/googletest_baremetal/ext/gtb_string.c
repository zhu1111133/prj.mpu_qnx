//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
// Author(s): EXTERNAL Vladislav Tsendrovskii (XC-DX/ESW4)
//-----------------------------------------------------------------------------

#include <gtb_string.h>

#if !defined(GTEST_HAS_STRCASECMP) || GTEST_HAS_STRCASECMP

#include <string.h>
int gtb_strcasecmp(const char *s1, const char *s2)
{
    return strcasecmp(s1, s2);
}

#else

#include <ctype.h>
#include <stdbool.h>

// WARNING: we don't support UTF-* here!
// Only 1-byte encodings
// Actually, only latin symbols are guaranted to be supported
int gtb_strcasecmp(const char *s1, const char *s2)
{
    while(true)
    {
        const char c1 = tolower(*s1);
        const char c2 = tolower(*s2);

        if (c1 < c2)
            return -1;
        if (c1 > c2)
            return 1;
        if (!c1 && !c2)
            return 0;
        ++s1;
        ++s2;
    }
}

#endif
