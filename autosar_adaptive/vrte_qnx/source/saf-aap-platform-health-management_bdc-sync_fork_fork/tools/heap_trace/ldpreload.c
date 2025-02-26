//==================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------
// Copyright (c) 2023-2024, by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==================================================================================

#define _GNU_SOURCE
#ifdef __QNX__
#    define __EXT_QNX
#endif
#include <alloca.h>
#include <dlfcn.h>
#include <errno.h>
#ifdef __linux
#    include <execinfo.h>
#endif
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#include "backtrace.h"
#include "ldpreload.h"

#define ENV_LOGNAME "HEAP_TRACE"
#define ENV_TRACE_ENABLED_LATER "HEAP_TRACE_ENABLED_LATER"

/* number of addresses in callstack that contains the call of the backtrace itself at the top */
#define LEVEL_OMIT 2

/* enable and disabled logging of "free" */
#undef LOG_FREE

#define MAX_TRACELEN 16384
#define MAX_THREADNAME_SIZE 64

/**
 * @brief lock used for safe access to trace
 *
 */
static pthread_mutex_t lock;

/**
 * @brief output for log
 *
 */
static FILE* output = NULL;

/**
 * @brief counter for numbering trace messages
 *
 */
static uint64_t _counter = 0ULL;

pthread_key_t inAllocKey;

static int alloc_init_pending = 0; /**< != 0 for alloc init is pending */

/**
 * @brief pointers of the original functions of the clib
 *
 */
static void* (*_ld_preload_original_malloc)(size_t) = NULL;
static void (*_ld_preload_original_free)(void*) = NULL;
static void* (*_ld_preload_original_realloc)(void*, size_t) = NULL;
static void* (*_ld_preload_original_calloc)(size_t, size_t) = NULL;
static void* (*_ld_preload_original_Znwm)(unsigned long) = NULL;
static void* (*_ld_preload_original_Znam)(unsigned long) = NULL;

size_t _heap_trace_memory_current = 0ULL;
size_t _heap_trace_memory_max = 0ULL;
int _heap_trace_enabled = 1;

/*
 * "mmap" needs "NOFD" for QNX. If "NOFD" is not defined, set it to "0". This is the value Linux expects.
 *
 */
#ifndef NOFD
#    define NOFD 0
#endif

/**
 * @brief open file with given filename. If this exists, append ".000", ".001", ".002" until ".999".
 *        If all these files exists, return NULL to indicate failure
 *
 */

static FILE* open_file(const char* filename)
{
    size_t filename_length = strlen(filename);
    // +1 for ending zero, +4 for ".xxx" with "x" as number
    char* new_filename = alloca(filename_length + 5);
    strcpy(new_filename, filename);
    unsigned int number = 0U;
    do
    {
        int file;
        /* retry if EINTR occurred */
        do
        {
            file = open(new_filename, O_EXCL | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH);
        } while ((file < 0) && (errno == EINTR));
        if (file >= 0)
        {
            int ret;
            /* retry if EINTR occurred */
            do
            {
                ret = close(file);
                if ((ret != 0) && (errno != EINTR))
                {
                    /* close really fails ? problem with file system ? */
                    perror("close failed");
                    return NULL;
                }
            } while (ret != 0);
            return fopen(new_filename, "w");
        }
        new_filename[filename_length] = '.';
        unsigned int tempNumber = number;
        new_filename[filename_length + 1] = (char)((tempNumber / 100) + (unsigned int)'0');
        tempNumber = tempNumber % 100;
        new_filename[filename_length + 2] = (char)((tempNumber / 10) + (unsigned int)'0');
        tempNumber = tempNumber % 10;
        new_filename[filename_length + 3] = (char)(tempNumber + (unsigned int)'0');
        new_filename[filename_length + 4] = 0;
        number++;
    } while (number <= 1000);
    /* Note: filename for 1000 is not generated. */
    /* See the sequence of filename generation, incremented number and file creation */

    return NULL;
}

/**
 * @brief load all pointer from the Clib to the function pointers
 *        and initialize the database
 *
 */
static void alloc_init(void)
{
    output = stderr;
    alloc_init_pending = 1;
    _ld_preload_original_malloc = dlsym(RTLD_NEXT, "malloc");
    _ld_preload_original_realloc = dlsym(RTLD_NEXT, "realloc");
    _ld_preload_original_calloc = dlsym(RTLD_NEXT, "calloc");
    _ld_preload_original_free = dlsym(RTLD_NEXT, "free");
    _ld_preload_original_Znwm = dlsym(RTLD_NEXT, "_Znwm");
    _ld_preload_original_Znam = dlsym(RTLD_NEXT, "_Znam");
    /* "_Znwm" and "_Znam" are optional, a plain C program does not have them */
    if (!_ld_preload_original_malloc || !_ld_preload_original_realloc || !_ld_preload_original_calloc ||
        !_ld_preload_original_free)
    {
        fputs("alloc.so: Unable to hook allocation!\n", stderr);
        fputs(dlerror(), stderr);
        exit(-1);
    }
    if (pthread_key_create(&inAllocKey, NULL) != 0)
    {
        fputs("\n key creation failed\n", stderr);
        exit(-1);
    }
    if (pthread_mutex_init(&lock, NULL) != 0)
    {
        fputs("\n mutex init failed\n", stderr);
        exit(-1);
    }
    /* call all pthread functions because they might allocate static memory internally */
    pthread_mutex_lock(&lock);
    pthread_mutex_unlock(&lock);
    pthread_setspecific(inAllocKey, pthread_getspecific(inAllocKey));
    char* fname = getenv(ENV_LOGNAME);
    if (fname)
    {
        output = open_file(fname);
        if (!output)
        {
            fputs("cannot open tracefile \"", stderr);
            fputs(fname, stderr);
            fputs("[.x]\", using stderr\n", stderr);
            output = stderr;
        }
    }
    char* trace_enabled_later = getenv(ENV_TRACE_ENABLED_LATER);
    if (trace_enabled_later)
    {
        _heap_trace_enabled = 0;
    }
    /* make some inital trace to allocate all the resources before */
#if defined(__linux)
    fputs("#linux\n", output);
    /* make one initial backtrace in linux to get
     * all memories allocated for the backtrace library in future calls
     */
    void* backtrace_initial;
    backtrace(&backtrace_initial, 1);
#elif defined(__QNX__)
    fputs("#qnx\n", output);
#else
    fputs("#unknown\n", output);
#endif

    fflush(output);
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
static void* initial_alloc_internal(size_t size)
{
    if (initial_alloc_cnt >= INITIAL_ALLOC_MAX - 1)
    {
        fputs("out of internal memory\n", output);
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
void* _dl_alloc(size_t size)
{
    return initial_alloc_internal(size);
}

/**
 * @brief get the size of memore that is written by the memory management just before the pointer itself
 *        does only work under linux at the moment
 * @param ptr : pointer of memory to subtract
 *
 */

static size_t get_memory_size_of_pointer(void* ptr)
{
#ifdef __linux
    if (!ptr)
    {
        return 0U;
    }
    /* size is written before memory itself in linux */
    size_t* size_ptr = (size_t*)ptr;
    return size_ptr[-1];
#else
    /* QNX seems not to be that simple, find some function like "find_malloc_ptr", but usage is unclear */
    (void)ptr;
    return 0U;
#endif
}

/**
 * @brief add memory size to statistic
 * @param ptr : pointer of memory to subtract
 *
 */

static void memory_statistic_add(void* ptr)
{
    if (!ptr)
    {
        return;
    }
    if ((uintptr_t)pthread_getspecific(inAllocKey))
    {
        return;
    }
    size_t size = get_memory_size_of_pointer(ptr);
    size_t new_memused = __atomic_add_fetch(&_heap_trace_memory_current, size, __ATOMIC_SEQ_CST);
    size_t current_heap_trace_memory_max;
    do
    {
        current_heap_trace_memory_max = _heap_trace_memory_max;
        if (new_memused <= current_heap_trace_memory_max)
        {
            break;
        }
    } while (!__atomic_compare_exchange(&_heap_trace_memory_max, &current_heap_trace_memory_max, &new_memused, 0,
                                        __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST));
}

/**
 * @brief subtract memory size from statistic
 * @param ptr : pointer of memory to subtract
 *
 */

static void memory_statistics_sub(void* ptr)
{
    if (ptr)
    {
        size_t size = get_memory_size_of_pointer(ptr);
        __atomic_sub_fetch(&_heap_trace_memory_current, size, __ATOMIC_SEQ_CST);
    }
}

/**
 * @brief overloaded free function
 * @param ptr : pointer to memory
 *
 */
void free(void* ptr)
{
    if (alloc_init_pending)
    { /* check if alloc init is ongoing on another thread */
#ifdef LOG_FREE
        fputs("=== free in early startup phase\n", output);
#endif
        /* ignore free */
        return;
    }
    if (!_ld_preload_original_free)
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
    if (!(uintptr_t)pthread_getspecific(inAllocKey))
    {
        memory_statistics_sub(ptr);
    }
#ifdef LOG_FREE
    if (_heap_trace_enabled)
    {
        uintptr_t old_isInAllocFunction = (uintptr_t)pthread_getspecific(inAllocKey);
        if (!old_isInAllocFunction)
        {
            pthread_setspecific(inAllocKey, (void*)1);
            pthread_mutex_lock(&lock);
            uint64_t counter = __atomic_add_fetch(&_counter, 1, __ATOMIC_SEQ_CST);
            fprintf(output, "====# %ld free (%p) %ld\n", counter, ptr, get_memory_size_of_pointer(ptr));
            fflush(output);
            pthread_mutex_unlock(&lock);
            pthread_setspecific(inAllocKey, (void*)old_isInAllocFunction);
        }
    }
#endif
    _ld_preload_original_free(ptr);
}

/**
 * @brief print out backtrace
 * @param entries : pointer to array of addresses for backtrace adresses
 * @param number : number of valid adresses in "entries"
 * @param func_name : function name that is used for allocation
 * @param size : number of bytes allocated
 *
 */

static void print_backtrace(BacktraceEntry* entries, uint32_t number, const char* func_name, size_t size)
{
    uint64_t counter = __atomic_add_fetch(&_counter, 1, __ATOMIC_SEQ_CST);
    /* test image file system seems to lock up if more traces are written to file system */
    if (counter > 5000U)
    {
        /* heap log gets too large, disable trace */
        _heap_trace_enabled = 0;
    }
    else
    {
        /* get the name of the thread */
        char buffer[MAX_THREADNAME_SIZE + 1];

        if (0 == pthread_getname_np(pthread_self(), buffer, MAX_THREADNAME_SIZE))
        {
            buffer[MAX_THREADNAME_SIZE] = 0;
        }
        else
        {
            strcpy(buffer, "unknown_thread");
        }
        pthread_mutex_lock(&lock);
        fprintf(output, "====# %ld %s (%ld) thread : %s %d\n", counter, func_name, size, buffer, gettid());
        interpretAddresses(entries + LEVEL_OMIT, number - LEVEL_OMIT, output);
        fflush(output);
        pthread_mutex_unlock(&lock);
    }
}

/**
 * @brief macro to implement the hooks
 * @param FUNC : name of the replaced function
 * @param FUNC_NAME : call of the original allocation function including parameters
 * @param result : result pointer of the allocation
 *
 */
#define FUNCTION_REPLACE(FUNC, FUNC_NAME, SIZE)                             \
    void* result;                                                           \
    if (!_heap_trace_enabled || (uintptr_t)pthread_getspecific(inAllocKey)) \
    {                                                                       \
        result = FUNC;                                                      \
    }                                                                       \
    else                                                                    \
    {                                                                       \
        pthread_setspecific(inAllocKey, (void*)1U);                         \
        result = FUNC;                                                      \
        if (result)                                                         \
        {                                                                   \
            BacktraceEntry entries[NUM_BACKTRACES];                         \
            uint32_t number = generateBacktrace(entries, NUM_BACKTRACES);   \
            if (number > LEVEL_OMIT)                                        \
            {                                                               \
                print_backtrace(entries, number, FUNC_NAME, SIZE);          \
            }                                                               \
        }                                                                   \
        pthread_setspecific(inAllocKey, 0U);                                \
    }                                                                       \
    if (!(uintptr_t)pthread_getspecific(inAllocKey))                        \
    {                                                                       \
        memory_statistic_add(result);                                       \
    }                                                                       \
    return result;

/**
 * @brief overloaded realloc function
 * @param ptr  : old pointer to memory
 * @param size : size of memory to allocate
 * @return pointer to the memory
 *
 */
void* realloc(void* ptr, size_t size)
{
#ifdef __linux
    memory_statistics_sub(ptr);
    FUNCTION_REPLACE(_ld_preload_original_realloc(ptr, size), "realloc", size);
#else
    /* QNX backtrace does not work for C functions because c++ exception unwinder is used */
    return _ld_preload_original_realloc(ptr, size);
#endif
}

/**
 * @brief overloaded malloc function
 * @param size : size of memory to allocate
 * @return pointer to the memory
 *
 */
void* malloc(size_t size)
{
    if (alloc_init_pending)
    {
        return initial_alloc_internal(size);
    }
    if (!_ld_preload_original_malloc)
    { /* check if alloc init was called ealier */
        alloc_init();
    }
#ifdef __linux
    FUNCTION_REPLACE(_ld_preload_original_malloc(size), "malloc", size);
#else
    /* QNX backtrace does not work for C functions because c++ exception unwinder is used */
    return _ld_preload_original_malloc(size);
#endif
}

/**
 * @brief overloaded calloc function
 * @param nmemb : number of elements to allocate
 * @param size : size of one element to allocate
 * @return pointer to the memory
 *
 */
void* calloc(size_t nmemb, size_t size)
{
    /* check if alloc init is ongoing on another thread */
    if (alloc_init_pending)
    {
        void* result = initial_alloc_internal(nmemb * size);
        memset(result, 0, nmemb * size);
        return result;
    }
    if (!_ld_preload_original_calloc)
    { /* check if alloc init was called ealier */
        alloc_init();
    }
#ifdef __linux
    FUNCTION_REPLACE(_ld_preload_original_calloc(nmemb, size), "calloc", nmemb * size);
#else
    /* QNX backtrace does not work for C functions because c++ exception unwinder is used */
    return _ld_preload_original_calloc(nmemb, size);
#endif
}

/**
 * @brief wrapper of "operator new(unsigned long)" to get proper backtraces
 * @param size : size of one element to allocate
 * @return pointer to the memory
 *
 */
void* _Znwm(unsigned long size)
{
    FUNCTION_REPLACE(_ld_preload_original_Znwm(size), "operator new", size);
}

/**
 * @brief wrapper of "operator new[](unsigned long)" to get proper backtraces
 * @param size : size of one element to allocate
 * @return pointer to the memory
 *
 */
void* _Znam(unsigned long size)
{
    FUNCTION_REPLACE(_ld_preload_original_Znam(size), "operator new[]", size);
}
