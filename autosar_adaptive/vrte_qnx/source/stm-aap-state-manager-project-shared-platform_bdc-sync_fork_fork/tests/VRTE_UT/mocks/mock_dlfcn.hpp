//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/mock_dlfcn.hpp
/// @brief     Mock of dlfcn.h
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_DLFCN_HPP_INCLUDED
#define MOCK_DLFCN_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include <dlfcn.h>

class Mock_dlfcn
{
public:
    MOCK_METHOD2(dlopen, void*(const char*, int));
    MOCK_METHOD2(dlsym, void*(void*, const char*));
    MOCK_METHOD1(dlclose, int(void*));
    MOCK_METHOD0(dlerror, char*());
};

Mock_dlfcn* g_mockdlfcn = nullptr;
CREATE_MOCK_INSTANCE(Mock_dlfcn, g_mockdlfcn);

#if defined(__QNX__) || defined(__QNXNTO__)
void* Mock_dlopen(const char* file, int mode)
{
    return g_mockdlfcn->dlopen(file, mode);
}

void* Mock_dlsym(void* handle, const char* name)
{
    return g_mockdlfcn->dlsym(handle, name);
}
int Mock_dlclose(void* handle)
{
    return g_mockdlfcn->dlclose(handle);
}

char* Mock_dlerror()
{
    return g_mockdlfcn->dlerror();
    ;
}
#else  // Linux
void* Mock_dlopen(const char* file, int mode) __THROWNL
{
    return g_mockdlfcn->dlopen(file, mode);
}

void* Mock_dlsym(void* handle, const char* name) __THROWNL
{
    return g_mockdlfcn->dlsym(handle, name);
}

int Mock_dlclose(void* handle) __THROWNL
{
    return g_mockdlfcn->dlclose(handle);
}

char* Mock_dlerror() __THROWNL
{
    return g_mockdlfcn->dlerror();
}
#endif

#endif  // MOCK_DLFCN_HPP_INCLUDED
