//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef RB_TED_GLOBAL_HPP_INCLUDED
#define RB_TED_GLOBAL_HPP_INCLUDED

#include <cstdint>

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ted
{

// Common return codes

#define RET_CODE_OK                      0 // Ok/no error
#define RET_CODE_CMD_UNKNOWN             1 // Error: Command is unknown/not available
#define RET_CODE_CMD_ARGS_MISMATCH       2 // Error: Mismatch of command arguments
#define RET_CODE_CMD_ARGS_INVALID        3 // Error: Command arguments are invalid
#define RET_CODE_PLUGIN_ALREADY_LOADED   4 // Error: Plugin is already loaded
#define RET_CODE_PLUGIN_UNKNOWN          5 // Error: Plugin is unknown/not available
#define RET_CODE_PLUGIN_NOT_LOADED       6 // Error: Plugin is not loaded
#define RET_CODE_PLUGIN_LIMIT_REACHED    7 // Error: Limit of loaded plugin reached
#define RET_CODE_PLUGIN_IN_USE           8 // Error: Plugin is still in use
#define RET_CODE_PLUGIN_ID_IN_USE        9 // Error: Plugin ID already in use
#define RET_CODE_PLUGIN_UNLOAD_FAIL     10 // Error: Plugin cannot be unloaded
#define RET_CODE_NO_FILENAME            11 // Error: No file name given
#define RET_CODE_PLUGIN_ID_INVALID      12 // Error: Invalid plugin ID
#define RET_CODE_PLUGIN_SYMBOL_MISSING  13 // Error: Symbol of plugin not found
#define RET_CODE_CMD_SYNTAX_INVALID     14 // Error: Command syntax invalid
#define RET_CODE_CMD_PRECOND_MISS       15 // Error: Precondition for successful command execution is missing
#define RET_CODE_CMD_FAILED             16 // Error: Command execution failed (that means: Everything
                                           // is ok and it is expected that the command executes now sucessfully
                                           // but still fails -> normally that means we have found and issue)
#define RET_CODE_NO_CONNECTION          17 // Error: No connection to peer
#define RET_CODE_COMMUNICATION_FAILED   18 // Error: Communication failed
#define RET_CODE_THREAD_LIFE_FAILED     19 // Error: Thread creation or termination failed
#define RET_CODE_THREAD_NOT_EXIST       20 // Error: Thread is not existing
#define RET_CODE_LIMIT_REACHED          21 // Error: Limit of a resource reached


// Type for program parameters
typedef struct
{
    uint16_t m_port_u16; // TCP/IP port where the daemon is listen for incoming communication
    uint8_t m_verboseLevel_u8; // Verbose level
    int8_t m_cpuCore_s8; // Pinned CPU core (-1 if not pinned)
    bool m_daemonMode_b; // Flag which indicates if program shall run in daemon mode
    bool m_showUsage_b; // Flag which indicates if program usage information shall be shown
    bool m_showVersion_b;  // Flag which indicates if program version shall be shown
} CParam;

// Program parameters
extern CParam params;

} // End of namespace ted
} // End of namespace saf
} // End of namespace vrte
} // End of namespace bosch

#endif // RB_TED_GLOBAL_HPP_INCLUDED
