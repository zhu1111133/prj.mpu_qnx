/*=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
*/

/******************************************************************************
 * @file        ldpreload.c
 * @brief       Implementation of preloading algorithm. This inserts own
 *              functions between the caller and the "QNX c library"
 *              without recompiling, just with setting the "LD_PRELOAD"
 *              variable.
 *
 *******************************************************************************/

#define _GNU_SOURCE
#define __EXT_QNX
#include <dlfcn.h>
#include <signal.h>
#include <string.h>
#include <sys/mman.h>
#ifndef __QNX__
    #include <execinfo.h>
#endif
#include "ldpreload.h"
#include "mallocDb.h"
#include "numberhelpers.h"

#undef LOG_MALLOC /* define this to get a log of the mallocs */

#define MIN(a, b) ((a) < (b) ? (a) : (b))

/**
 * @brief pointer of the original malloc function of the clib
 *
 */
void* (*_ld_preload_original_malloc)(size_t) = NULL;

/**
 * @brief pointer of the original free function of the clib
 *
 */
void (*_ld_preload_original_free)(void*) = NULL;

/**
 * @brief pointer of the original realloc function of the clib
 *
 */
static void* (*_ld_preload_original_realloc)(void*, size_t) = NULL;

/**
 * @brief pointer of the original calloc function of the clib
 *
 */
static void* (*_ld_preload_original_calloc)(size_t, size_t) = NULL;

/**
 * @brief functions that is the last before main. Overloaded for activating memory observer
 *
 */
static void (*_ld_preload_original_init_array)(void*, void*) = NULL;

/**
 * @brief functions to wrap to get proper backtraces
 *
 */
static void (*_ld_preload_original_start_)() = NULL;

/**
 * @brief original normal new call
 *
 */
static void* (*_ld_preload_original_Znwm)(unsigned long) = NULL;

/**
 * @brief original new call for arrays
 *
 */
static void* (*_ld_preload_original_Znam)(unsigned long) = NULL;

#ifndef __linux

/**
 * @brief original strdup call (QNX only)
 *
 */
static char* (*_ld_preload_original_strdup)(const char*) = NULL;
#endif

static int alloc_init_pending = 0; /**< != 0 for alloc init is pending */

/**
 * @brief if this value gets 1, activate handling of allocation function for the end
 */
int useOriginalAllocFunctionAtFinish = 0;

/**
 * @brief flag if the malloc observer is activated- Only needed for tracing under QNX.
 *
 */
#ifdef LOG_MALLOC
    #ifdef __QNX__
static int malloc_activated = 0;
    #endif
#endif

/**
 * @brief memory pointer that should raise an SIGBUS
 *        this can be set externally by environment variable "CORE_ADDR"
 *
 */
static uintptr_t memory_searched_for = 0;

/*
 * "mmap" needs "NOFD" for QNX. If "NOFD" is not defined, set it to "0". This is the value Linux expects.
 *
 */
#ifndef NOFD
    #define NOFD 0
#endif

/**
 * @brief load all pointer from the Clib to the function pointers
 *        and init the database
 *
 */
static void
alloc_init(void)
{
    alloc_init_pending = 1;
    _ld_preload_original_malloc = dlsym(RTLD_NEXT, "malloc");
    _ld_preload_original_realloc = dlsym(RTLD_NEXT, "realloc");
    _ld_preload_original_calloc = dlsym(RTLD_NEXT, "calloc");
    _ld_preload_original_free = dlsym(RTLD_NEXT, "free");
    _ld_preload_original_init_array = dlsym(RTLD_NEXT, "_init_array");
    _ld_preload_original_Znwm = dlsym(RTLD_NEXT, "_Znwm");
    _ld_preload_original_Znam = dlsym(RTLD_NEXT, "_Znam");
#ifndef __linux
    _ld_preload_original_strdup = dlsym(RTLD_NEXT, "strdup");
#endif
    _ld_preload_original_start_ = dlsym(RTLD_NEXT, "_start_");
    if (!_ld_preload_original_malloc || !_ld_preload_original_realloc || !_ld_preload_original_calloc ||
        !_ld_preload_original_free)
    { /* other functions are optional */
        fputs("alloc.so: Unable to hook allocation!\n", stderr);
        fputs(dlerror(), stderr);
        exit(1);
    }
#ifndef __QNX__
    /* make one initial backtrace in linux to get
   * all memories allocated for the backtrace library in future calles
   */
    void* backtrace_initial;
    backtrace(&backtrace_initial, 1);
#endif
    initDataBase();
    atexit(displayResultAndErase);
    alloc_init_pending = 0;
}

/*
 * initial mallocs, used by "_dl_alloc" must be handled in a special manner.
 *        This simple list are used for implementation
 */

#define INITIAL_ALLOC_MAX 4096                      /**< maximal number of initial allocation */
static void* initial_alloc_list[INITIAL_ALLOC_MAX]; /**< list for memory */
static size_t initial_alloc_cnt = 0;                /**< index to the list of memory */

/**
 * @brief initial_alloc_internal allocation function used by early calls 
 * @param size : size of memory to allocate
 * @return pointer to allocated memory
 *
 */
static void*
initial_alloc_internal(size_t size)
{
    if (initial_alloc_cnt >= INITIAL_ALLOC_MAX - 1)
    {
        fputs("out of internal memory\n", stderr);
        return NULL;
    }
    /* Anonymous mapping ensures that pages are zero'd */
    void* ptr = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, NOFD, 0);
    if (MAP_FAILED == ptr)
    {
        perror("initial_alloc_internal mmap failed");
        return NULL;
    }
    initial_alloc_list[initial_alloc_cnt++] = ptr; /* keep track for later calls to free */
    return ptr;
}

/**
 * @brief "_dl_alloc" should use internal memory, so is overloaded here
 * @param size : size of memory to allocate
 */
void*
_dl_alloc(size_t size)
{
    return initial_alloc_internal(size);
}

/**
 * @brief allocate memory with backtrace information. if ""CORE_ADDR" is set, a SIGBUS is raised if
 *        the correct address is returned.
 * @param size : size of the memory that should be allocated
 * @param name : name of the callers function
 * @return pointer to the memory
 *
 */
static void*
allocateWithBacktrace(size_t size, const char* name)
{
    void* rawPointer = _ld_preload_original_malloc(size + MEMORY_OVERHEAD);
    if (rawPointer)
    {
        addMemoryToDatabase(rawPointer, size, name);
        if (memory_searched_for == (uintptr_t)rawPointer + MEMORY_OVERHEAD)
        {
            raise(SIGBUS);
        }
        return MEMORY_ADD(rawPointer, MEMORY_OVERHEAD);
    }
    else
    {
        return NULL;
    }
}

/**
 * @brief free a pointer. If it is part of the database, erase it from there
 * @param ptr : pointer to memory
 *
 */
static void
freeWithBacktraceEntry(void* ptr)
{
    if (ptr)
    {
        void* rawPointer = MEMORY_ADD(ptr, -MEMORY_OVERHEAD);
        int result = removeMemoryFromDatabase(rawPointer);
        if (result)
        {
            _ld_preload_original_free(rawPointer);
        }
        else
        {
            /* memory does not come from the database, use normal free */
            _ld_preload_original_free(ptr);
        }
    }
    else
    {
        /* let the glibc handle this error */
        _ld_preload_original_free(ptr);
    }
}

/**
 * @brief overloaded free function
 * @param ptr : pointer to memory
 *
 */
void
free(void* ptr)
{
    if (useOriginalAllocFunctionAtFinish)
    {
        /* we are at shutdown, so the process will be finished anyway */
        return;
    }
    if (alloc_init_pending)
    { /* check if alloc init is ongoing on another thread */
        fputs("free in early startup phase\n", stderr);
        /* ignore free */
        return;
    }
    if (!_ld_preload_original_malloc)
    { /* check if alloc init was called ealier */
        /* initialize handling */
        alloc_init();
    }
    size_t i;
    for (i = 0; i < initial_alloc_cnt; i++)
    {
        if (initial_alloc_list[i] == ptr)
        {
            /* memory from "initial_alloc_list" is ignored */
            return;
        }
    }
#ifdef LOG_MALLOC
    fputs("free :", stderr);
    puthex((uint64_t)ptr);
    fputs("\n", stderr);
#endif
    /* lets try to remove it from the database */
    freeWithBacktraceEntry(ptr);
}

/**
 * @brief overloaded malloc function
 * @param size : size of memory to allocate
 * @return pointer to the memory
 *
 */
void*
malloc(size_t size)
{
    if (useOriginalAllocFunctionAtFinish)
    {
        return _ld_preload_original_malloc(size);
    }
    if (alloc_init_pending)
    { /* check if alloc init is ongoing on another thread */
        return initial_alloc_internal(size);
    }
    if (!_ld_preload_original_malloc)
    { /* check if alloc init was called ealier */
        alloc_init();
    }
    void* result = allocateWithBacktrace(size, "malloc");
#ifdef LOG_MALLOC
    #ifdef __QNX__
    if (malloc_activated)
    #endif
    {
        fputs("malloc :", stderr);
        puthex(size);
        fputs(" = ", stderr);
        puthex((uint64_t)result);
        fputs("\n", stderr);
    }
#endif
    return result;
}

/**
 * @brief overloaded realloc function
 * @param ptr : pointer to old memory
 * @param size : size of memory to allocate
 * @return pointer to the memory
 *
 */
void*
realloc(void* ptr, size_t size)
{
    if (useOriginalAllocFunctionAtFinish)
    {
        return _ld_preload_original_realloc(ptr, size);
    }
    if (alloc_init_pending)
    { /* check if alloc init is ongoing on another thread */
        fputs("alloc.so: realloc internal\n", stderr);
        if (ptr)
        {
            fputs("realloc not supported in early startup\n", stderr);
            exit(1);
        }
        return initial_alloc_internal(size);
    }
    if (!_ld_preload_original_malloc)
    { /* check if alloc init was called ealier */
        alloc_init();
    }
    size_t old_size;
    void* result = NULL;
    if (NULL == ptr)
    {
        /* realloc is a normal alloc */
        result = allocateWithBacktrace(size, "realloc");
    }
    else if (getCurrentSize(ptr, &old_size))
    {
        result = allocateWithBacktrace(size, "realloc");
        if (result && ptr)
        {
            memcpy(result, ptr, MIN(size, old_size));
        }
        free(ptr);
#ifdef LOG_MALLOC
        fputs("realloc (", stderr);
        puthex(size);
        fputs("): old ", stderr);
        puthex((uint64_t)ptr);
        fputs(" new ", stderr);
        puthex((uint64_t)result);
        fputs("\n", stderr);
#endif
    }
    else
    {
        return _ld_preload_original_realloc(ptr, size);
    }
    return result;
}

/**
 * @brief overloaded calloc function
 * @param nmemb : number of elements to allocate
 * @param size : size of one element to allocate
 * @return pointer to the memory
 *
 */
void*
calloc(size_t nmemb, size_t size)
{
    if (useOriginalAllocFunctionAtFinish)
    {
        return _ld_preload_original_calloc(nmemb, size);
    }
    if (alloc_init_pending)
    { /* check if alloc init is ongoing on another thread */
        void* result = initial_alloc_internal(nmemb * size);
        memset(result, 0, nmemb * size);
        return result;
    }
    if (!_ld_preload_original_malloc)
    { /* check if alloc init was called ealier */
        alloc_init();
    }
    void* result = allocateWithBacktrace(nmemb * size, "calloc");
    if (result)
    {
        memset(result, 0, nmemb * size);
    }
#ifdef LOG_MALLOC
    fputs("calloc : ", stderr);
    puthex(nmemb * size);
    fputs(" = ", stderr);
    puthex((uint64_t)result);
    fputs("\n", stderr);
#endif
    return result;
}

/**
 * @brief wrapper of "operator new(unsigned long)" to get proper backtraces
 *
 */
void*
_Znwm(unsigned long x)
{
    void* ptr = _ld_preload_original_Znwm(x);
    if (ptr)
    {
        addAdditionalBacktrace(ptr, "operator new(unsigned long)");
    }
    return ptr;
}

/**
 * @brief wrapper of "operator new[](unsigned long)" to get proper backtraces
 *
 */
void*
_Znam(unsigned long x)
{
    void* ptr = _ld_preload_original_Znam(x);
    if (ptr)
    {
        addAdditionalBacktrace(ptr, "operator new[](unsigned long)");
    }
    return ptr;
}

#ifndef __linux

/**
 * @brief wrapper of "strdup" to get proper backtraces
 *
 */
char*
strdup(const char* s)
{
    void* ptr = _ld_preload_original_strdup(s);
    if (ptr)
    {
        addAdditionalBacktrace(ptr, "strdup");
    }
    return ptr;
}

#endif

/**
 * @brief wrapper for last function before "main"
 *
 */
void
_init_array(void* a, void* b)
{
#ifdef LOG_MALLOC
    #ifdef __QNX__
    malloc_activated = 1;
    #endif
#endif
    char* ptr = getenv("CORE_ADDR");
    if (ptr)
    {
        memory_searched_for = gethex(ptr);
        fputs("------------ coredump activated for address : ", stderr);
        puthex(memory_searched_for);
        fputs("\n\n", stderr);
    }
    _ld_preload_original_init_array(a, b);
}
