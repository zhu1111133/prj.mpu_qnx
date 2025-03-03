//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#define _GNU_SOURCE

#include <dlfcn.h>
#include <stddef.h>

static void* (*sys_malloc)(size_t)                      = NULL;
static void* (*sys_free)(void*)                         = NULL;
static void* (*sys_calloc)(size_t, size_t)              = NULL;
static void* (*sys_realloc)(void*, size_t)              = NULL;
static void* (*sys_reallocarray)(void*, size_t, size_t) = NULL;

size_t MAX_ALLOC = 0;

#define HOOK_FN(fn_name)                                \
    {                                                   \
        if (!sys_##fn_name)                             \
        {                                               \
            sys_##fn_name = dlsym(RTLD_NEXT, #fn_name); \
        }                                               \
    }

#define HOOK_ALLOC(fn_name)                  \
    {                                        \
        HOOK_FN(fn_name)                     \
        if (MAX_ALLOC && (size > MAX_ALLOC)) \
        {                                    \
            return NULL;                     \
        }                                    \
    }

void* malloc(size_t size)
{
    HOOK_ALLOC(malloc)
    void* p = sys_malloc(size);
    return p;
}

void free(void* ptr)
{
    HOOK_FN(free)
    sys_free(ptr);
}

void* calloc(size_t nmemb, size_t size)
{
    HOOK_ALLOC(calloc)
    void* p = sys_calloc(nmemb, size);
    return p;
}

void* realloc(void* ptr, size_t size)
{
    HOOK_ALLOC(realloc)
    void* p = sys_realloc(ptr, size);
    return p;
}

void* reallocarray(void* ptr, size_t nmemb, size_t size)
{
    HOOK_ALLOC(reallocarray)
    void* p = sys_reallocarray(ptr, nmemb, size);
    return p;
}
