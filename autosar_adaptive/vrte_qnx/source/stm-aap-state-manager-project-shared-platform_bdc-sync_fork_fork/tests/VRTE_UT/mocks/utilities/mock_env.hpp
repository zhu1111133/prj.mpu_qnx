//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/utilities/mock_env.hpp
/// @brief     Mock get/set environment variable
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_ENV_HPP_INCLUDED
#define MOCK_ENV_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

class MockEnv
{
public:
    MOCK_CONST_METHOD1(getenv, char*(const char*));
    MOCK_METHOD3(setenv, int(const char*, const char*, int));
    MOCK_METHOD1(unsetenv, int(const char*));
};

MockEnv* g_MockEnvPtr = nullptr;

CREATE_MOCK_INSTANCE(MockEnv, g_MockEnvPtr);

char* getenvMock(const char* name)
{
    return g_MockEnvPtr->getenv(name);
}

int setenvMock(const char* name, const char* value, int overwrite)
{
    return g_MockEnvPtr->setenv(name, value, overwrite);
}

int unsetenvMock(const char* name)
{
    return g_MockEnvPtr->unsetenv(name);
}

#endif  // MOCK_ENV_HPP_INCLUDED
