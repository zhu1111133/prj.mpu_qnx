/*=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      mallocDb.h
/// @brief     interface for the malloc database
/// @copyright Robert Bosch GmbH  2021
*/

#ifndef MALLOC_DB
#define MALLOC_DB

#include "Backtrace.h"
#include "red_black_tree.h"

#include <stddef.h>

/**
 * @brief maximum deepness of back call generation
 *
 */
#define MAX_BACKTRACE_ENTRIES 50

/**
 * @brief for normal backtrace, 5 enries are always the same, so they can be deleted
 *
 */
#define BACKTRACE_ELIMINATE_TOP_ENTRIES 5

/**
 * @brief struct to hold information for the memory
 *
 */
typedef struct
{
    /**
     * @brief used for linking into a red black tree. This must be always on top of the struct
     */
    rb_red_blk_node redBlackNode;
    uint32_t numOfBacktraces;  /**< number of valid backtraces entries stored */
    size_t size;               /**< size of this memory blocks */
    const char* function_name; /**< function name of the function that has generated the backtrace */
    /**
     * @brief table of call chain. This holds the addresses of the program counters
     */
    BacktraceEntry backtraceEntries[MAX_BACKTRACE_ENTRIES];
    uint8_t realMemory[0]; /**< start of the memory. Must be at end< */
} MemoryBacktrace;

/**
 * @brief overhead in bytes that is occupied by the memory header
 *
 */
#define MEMORY_OVERHEAD offsetof(MemoryBacktrace, realMemory)

/**
 * @brief macro to handle addition to pointers
 *
 */
#define MEMORY_ADD(x, y) (void*)((uintptr_t)(x) + (y))

/**
 * @brief initialize the database
 *
 */
void
initDataBase();

/**
 * @brief add memory to database
 * @param [in] memory : pointer to memory, starting with "MemoryBacktrace" struct
 * @param [in] size : size of the memory block in bytes
 * @param [in] name : name of the function that calls this function
 *
 */
void
addMemoryToDatabase(void* memory, size_t size, const char* name);

/**
 * @brief remove memory from database. Memory itself is not freed here !
 * @param [in] memory : pointer to memory, starting with "MemoryBacktrace" struct
 * @return 0 -> memory not found, 1 -> memory removed from map
 *
 */
int
removeMemoryFromDatabase(void* memory);

/**
 * @brief display memory that is still in use, deactivate memory observer.
 *        This should be called at termination of the process
 *
 */
void
displayResultAndErase();

/**
 * @brief add a backtrace in a memory block that is in map.
 * @param [in] ptr : pointer to memory, starting after "MemoryBacktrace" !!!
 * @param [in] name : name of the function that calls this function
 *
 */
void
addAdditionalBacktrace(void* ptr, const char* name);

/**
 * @brief get the size of a memory block
 * @param [in] ptr : pointer to memory, starting after "MemoryBacktrace" !!!
 * @param [in] size : pointer to hold the result
 * @return 0 -> memory not found, 1 -> *size is valid
 *
 */
int
getCurrentSize(void* ptr, size_t* size);

#endif
