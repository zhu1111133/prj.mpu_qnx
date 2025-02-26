/*=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      mallocDb.c
/// @brief     implementation of the malloc database
/// @copyright Robert Bosch GmbH  2021
*/

#include "ldpreload.h"
#include "mallocDb.h"
#include "numberhelpers.h"
#include "pthread.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief lock used for safe access to the database
 *
 */
static pthread_mutex_t lock;

/**
 * @brief global red black tree root pointer
 *
 */
static rb_red_blk_tree* redBlackTree = NULL;

/**
 * @brief compare function for the red black tree that is used for sorting
 *
 */
static int
CompFunc(const rb_red_blk_node* first, const rb_red_blk_node* second)
{
    return (int)(first - second);
}

/**
 * @brief initialize the database
 *
 */
void
initDataBase()
{
    redBlackTree = RBTreeCreate(CompFunc);
    if (pthread_mutex_init(&lock, NULL) != 0)
    {
        fputs("\n mutex init failed\n", stderr);
        exit(-1);
        ;
    }
    fputs("---------------------------------------------------\n", stderr);
    fputs("----------- malloc observer installed -------------\n", stderr);
    fputs("---------------------------------------------------\n\n", stderr);
}

/**
 * @brief delete the database
 *
 */
static void
deleteDataBase()
{
    RBTreeDestroy(redBlackTree);
    redBlackTree = NULL;
    pthread_mutex_destroy(&lock);
}

/**
 * @brief lock the database
 *
 */
static void
lockDataBase()
{
    pthread_mutex_lock(&lock);
}

/**
 * @brief unlock the database
 *
 */
static void
unlockDataBase()
{
    pthread_mutex_unlock(&lock);
}

/**
 * @brief generated backtraces
 * @param [in] memory : pointer to memory, starting with "MemoryBacktrace" struct
 * @param [in] backtracesDelete : number of backtraces that should be deleted on top
 *
 */
static void
makeBacktraces(void* memory, uint32_t backtracesDelete)
{
    uint32_t numberOfBacktraces;
    MemoryBacktrace* memEntry = (MemoryBacktrace*)memory;

    /* generate backtrace entries locally with also the entries on top that should be deleted*/
    BacktraceEntry entries[MAX_BACKTRACE_ENTRIES + backtracesDelete];
    /* clear the memory */
    memset(entries, 0, sizeof(entries));
    /* do the backtrace */
    numberOfBacktraces = collectAddresses(entries, MAX_BACKTRACE_ENTRIES + backtracesDelete);
    if (numberOfBacktraces > backtracesDelete)
    {
        memEntry->numOfBacktraces = numberOfBacktraces - backtracesDelete;
    }
    else
    {
        /* after subtracting "backtracesDelete", there is no backtrace entry left */
        memEntry->numOfBacktraces = 0;
    }
    /* copy "entries" to struct */
    memcpy(memEntry->backtraceEntries, &entries[backtracesDelete], sizeof(memEntry->backtraceEntries));
}

/**
 * @brief add a backtrace in a memory block that is in map.
 * @param [in] ptr : pointer to memory, starting after "MemoryBacktrace" !!!
 * @param [in] name : name of the function that calls this function
 *
 */
void
addAdditionalBacktrace(void* ptr, const char* name)
{
    lockDataBase();
    MemoryBacktrace* memEntry = (MemoryBacktrace*)(MEMORY_ADD(ptr, -MEMORY_OVERHEAD));
    /* check if the memory is in database */
    if (RBExactQuery(redBlackTree, memEntry))
    {
        makeBacktraces(memEntry, BACKTRACE_ELIMINATE_TOP_ENTRIES - 1);
        memEntry->function_name = name;
    }
    unlockDataBase();
}

#define MEMORY_LOG_STEPS 1024U * 1024U                    /**< memory allocation steps reported */

static size_t memory_used = 0U;                           /**< memory currently used */
static size_t memory_used_low_border = 0U;                /**< memory used, lower boundary for tracing */
static size_t memory_used_high_border = MEMORY_LOG_STEPS; /**< memory used, upper boundary for tracing */

/**
 * @brief add memory to database
 * @param [in] memory : pointer to memory, starting with "MemoryBacktrace" struct
 * @param [in] size : size of the memory block in bytes
 * @param [in] name : name of the function that calls this function
 *
 */
void
addMemoryToDatabase(void* memory, size_t size, const char* name)
{
    lockDataBase();
    memory_used += size;
    if (memory_used >= memory_used_high_border)
    {
        putnocr("**** allocated size reached high boundary ");
        putdec(memory_used_high_border);
        putnocr("\n");
        memory_used_low_border += MEMORY_LOG_STEPS;
        memory_used_high_border += MEMORY_LOG_STEPS;
    }
    MemoryBacktrace* memEntry = (MemoryBacktrace*)memory;
    makeBacktraces(memory, BACKTRACE_ELIMINATE_TOP_ENTRIES);
    memEntry->size = size;
    memEntry->function_name = name;
    RBTreeInsert(redBlackTree, (rb_red_blk_node*)memory);
    unlockDataBase();
}

/**
 * @brief remove memory from database. Memory itself is not freed here !
 * @param [in] memory : pointer to memory, starting with "MemoryBacktrace" struct
 * @return 0 -> memory not found, 1 -> memory removed from map
 *
 */
int
removeMemoryFromDatabase(void* memory)
{
    int result = 0;
    lockDataBase();
    if (RBExactQuery(redBlackTree, memory))
    {
        MemoryBacktrace* memEntry = (MemoryBacktrace*)memory;
        memory_used -= memEntry->size;
        if (memory_used < memory_used_low_border)
        {
            putnocr("**** allocated size reached low boundary ");
            putdec(memory_used_low_border);
            putnocr("\n");
            memory_used_low_border -= MEMORY_LOG_STEPS;
            memory_used_high_border -= MEMORY_LOG_STEPS;
        }
        RBDelete(redBlackTree, (rb_red_blk_node*)memory);
        result = 1;
    }
    unlockDataBase();
    return result;
}

/**
 * @brief get the size of a memory block
 * @param [in] ptr : pointer to memory, starting after "MemoryBacktrace" !!!
 * @param [in] size : pointer to hold the result
 * @return 0 -> memory not found, 1 -> *size is valid
 *
 */
int
getCurrentSize(void* ptr, size_t* size)
{
    int result = 0;
    lockDataBase();
    MemoryBacktrace* mb = (MemoryBacktrace*)RBExactQuery(redBlackTree, MEMORY_ADD(ptr, -MEMORY_OVERHEAD));
    if (mb)
    {
        *size = mb->size;
        result = 1;
    }
    unlockDataBase();
    return result;
}

/**
 * @brief global counter for number of calls of "print_function"
 *
 */
static int print_function_called;

/**
 * @brief print function ofr results
 * @param [in] rb : node entries of the red black tree
 *
 */
static void
print_function(rb_red_blk_node* rb)
{
    char buffer[4096];
    MemoryBacktrace* memEntry = (MemoryBacktrace*)rb;
    fprintf(stderr,
            "################## memory %p (%ld bytes) still in use, allocated by \"%s\"\n",
            &(memEntry->realMemory[0]),
            memEntry->size,
            memEntry->function_name);
    interpretAddresses(memEntry->backtraceEntries, memEntry->numOfBacktraces, buffer, sizeof(buffer));
    fprintf(stderr, "%s\n", buffer);
    ++print_function_called;
}

/**
 * @brief display memory that is still in use, deactivate memory observer.
 *        This should be called at termination of the process
 *
 */
void
displayResultAndErase()
{
    useOriginalAllocFunctionAtFinish = 1;
    lockDataBase();
    print_function_called = 0;
    RBTreePrint(redBlackTree, print_function);
    unlockDataBase();
    deleteDataBase();
    fprintf(stderr, "#### found %d blocks in total\n", print_function_called);
}
