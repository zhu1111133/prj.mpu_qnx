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

#ifndef GTB_STRING_H_INCLUDED
#define GTB_STRING_H_INCLUDED

#ifdef __cplusplus
extern "C" {
#endif

// WARNING: we don't support UTF-* here!
// Only 1-byte encodings
// Actually, only latin symbols are guaranted to be supported
int gtb_strcasecmp(const char *s1, const char *s2);

#ifdef __cplusplus
}
#endif

#endif // GTB_STRING_H_INCLUDED
