//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/utilities/mock_env.h
/// @brief     Mock get/set environment variable
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_ENV_H_INCLUDED
#define MOCK_ENV_H_INCLUDED

#include "mock_base.h"
#include "gmock/gmock.h"

extern std::map<const char*, const char*> envs;

static inline char* getenvMock(const char* name)
{
    char* result = nullptr;
    auto  it     = envs.find(name);
    if (it != envs.end())
    {
        result = (char*)it->second;
    }

    return result;
}

static inline int setenvMock(const char* name, const char* value, int overwrite)
{
    (void)overwrite;

    envs[name] = value;

    return 1;
}

static inline int unsetenvMock(const char* name)
{
    envs.erase(name);

    return 1;
}

#endif  // MOCK_ENV_H_INCLUDED
