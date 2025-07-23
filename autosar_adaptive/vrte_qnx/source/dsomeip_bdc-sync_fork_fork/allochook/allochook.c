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

#define MALLOC_STAT
#undef MALLOC_STAT_SIGNAL

#include <dlfcn.h>
#ifdef MALLOC_STAT_SIGNAL
#    include <signal.h>
#endif
#include <stdio.h>
#include <unistd.h>

#ifdef MALLOC_STAT

#    ifndef MALLOC_STATS_FILE
// This should match the malloc_stats_file fixture in tests/COMMON_BT/scapy/conftest.py
#        define MALLOC_STATS_FILE "/opt/vrte/bin/malloc_stats_%s.log"
#    endif
// In case the strings in MALLOC_STATS_FILE or __progname are unusable
#    define FALL_BACK_STATS_FILE "/opt/vrte/bin/malloc_stats.log"

typedef struct call_stat_s
{
    size_t min_size;
    size_t max_size;
    unsigned long long int total_size;
    unsigned long long int count;
} call_stat;

static call_stat malloc_stats;
static call_stat free_stats;
static call_stat calloc_stats;
static call_stat realloc_stats;
static call_stat reallocarray_stats;

#    define UPDATE_STATS(fn_name, size)               \
        {                                             \
            size_t eval_size = (size);                \
            if (fn_name##_stats.min_size > eval_size) \
            {                                         \
                fn_name##_stats.min_size = eval_size; \
            }                                         \
            if (fn_name##_stats.max_size < eval_size) \
            {                                         \
                fn_name##_stats.max_size = eval_size; \
            }                                         \
            fn_name##_stats.total_size += eval_size;  \
            fn_name##_stats.count++;                  \
        }

#endif // MALLOC_STAT

static void* (*sys_malloc)(size_t)                      = NULL;
static void* (*sys_free)(void*)                         = NULL;
static void* (*sys_calloc)(size_t, size_t)              = NULL;
static void* (*sys_realloc)(void*, size_t)              = NULL;
static void* (*sys_reallocarray)(void*, size_t, size_t) = NULL;

#define HOOK_FN(fn_name)                                \
    {                                                   \
        if (!sys_##fn_name)                             \
        {                                               \
            sys_##fn_name = dlsym(RTLD_NEXT, #fn_name); \
        }                                               \
    }

void* malloc(size_t size)
{
    HOOK_FN(malloc)
    void* p = sys_malloc(size);
#ifdef MALLOC_STAT
    UPDATE_STATS(malloc, size)
#endif
    return p;
}

void free(void* ptr)
{
    HOOK_FN(free)
#ifdef MALLOC_STAT
    UPDATE_STATS(free, 0)
#endif
    sys_free(ptr);
}

void* calloc(size_t nmemb, size_t size)
{
    HOOK_FN(calloc)
    void* p = sys_calloc(nmemb, size);
#ifdef MALLOC_STAT
    UPDATE_STATS(calloc, nmemb * size)
#endif
    return p;
}

void* realloc(void* ptr, size_t size)
{
    HOOK_FN(realloc)
    void* p = sys_realloc(ptr, size);
#ifdef MALLOC_STAT
    UPDATE_STATS(realloc, size)
#endif
    return p;
}

void* reallocarray(void* ptr, size_t nmemb, size_t size)
{
    HOOK_FN(reallocarray)
    void* p = sys_reallocarray(ptr, nmemb, size);
#ifdef MALLOC_STAT
    UPDATE_STATS(reallocarray, nmemb * size)
#endif
    return p;
}

#ifdef MALLOC_STAT
#    define PRINT_STATS(fn_name, stats_file)               \
        {                                                  \
            fprintf(stats_file,                            \
                    "*MALLOC_STATS* %s %Lu %lu %lu %Lu\n", \
                    #fn_name,                              \
                    fn_name##_stats.count,                 \
                    fn_name##_stats.min_size,              \
                    fn_name##_stats.max_size,              \
                    fn_name##_stats.total_size);           \
        }

#    if _QNX_
extern char* __progname;

char* getprogname(void)
{
    return __progname;
}
#    endif

void __attribute__((destructor)) unload_library()
{
    const int FILE_NAME_MAX_SIZE = 256;
    char file_name[FILE_NAME_MAX_SIZE];
    FILE* stats_file;
    int written_file_name_size = snprintf(file_name, FILE_NAME_MAX_SIZE, MALLOC_STATS_FILE, getprogname());
    if (written_file_name_size >= FILE_NAME_MAX_SIZE || written_file_name_size < 0)
    {
        written_file_name_size = snprintf(file_name, FILE_NAME_MAX_SIZE, MALLOC_STATS_FILE, "truncated");
        if (written_file_name_size >= FILE_NAME_MAX_SIZE || written_file_name_size < 0)
        {
            // Unusable strings in MALLOC_STATS_FILE and/or __progname
            stats_file = fopen(FALL_BACK_STATS_FILE, "a");
        }
        else
        {
            stats_file = fopen(file_name, "a");
        }
    }
    else
    {
        stats_file = fopen(file_name, "a");
    }

    if (!stats_file)
    {
        stats_file = stdout;
    }
    fprintf(stats_file, "%s\n", getprogname());
    PRINT_STATS(malloc, stats_file)
    PRINT_STATS(free, stats_file)
    PRINT_STATS(calloc, stats_file)
    PRINT_STATS(realloc, stats_file)
    PRINT_STATS(reallocarray, stats_file)
    fclose(stats_file);
}

#    ifdef MALLOC_STAT_SIGNAL
struct sigaction old_sa;

void sigusr2_handler(int sig)
{
    if (sig == SIGUSR2)
    {
        unload_library();
        pid_t pid = getpid();
        kill(pid, SIGINT);
    }
}

void __attribute__((constructor)) load_library()
{
    struct sigaction sa;
    sa.sa_handler = sigusr2_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    printf("allochook: Installing malloc stats SIGUSR2 signal handler.\n");
    if (sigaction(SIGUSR2, &sa, &old_sa) == -1)
    {
        printf("allochook: Can't install SIGUSR2 signal handler. Malloc stats will not be available.\n");
    }
}
#    endif // MALLOC_STAT_SIGNAL
#endif     // MALLOC_STAT
