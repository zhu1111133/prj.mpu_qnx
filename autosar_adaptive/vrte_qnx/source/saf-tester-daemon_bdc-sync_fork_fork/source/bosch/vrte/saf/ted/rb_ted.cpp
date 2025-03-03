//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <sched.h>

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <list>
#include <string>
#include <vector>
#ifdef __QNXNTO__
#    include <sys/neutrino.h>
#    include <sys/syspage.h>
#endif
#include "bosch/vrte/saf/ted/rb_ted_api.hpp"
#include "bosch/vrte/saf/ted/rb_ted_global.hpp"
#include "bosch/vrte/saf/ted/rb_ted_plugin.hpp"
#include "bosch/vrte/saf/ted/rb_ted_tcpip.hpp"
#include "bosch/vrte/saf/ted/rb_ted_version.hpp"
#include "bosch/vrte/saf/ted/utils/rb_utils.hpp"

#define DEBUG_LEVEL  1

#define CMD_LASTCMD             "." // Replace current command with last command
#define CMD_LEAVE               "0" // Exit program or leave current mode
#define CMD_LOAD_PLUGIN         "1" // Load plugin
#define CMD_UNLOAD_PLUGIN       "2" // Unload plugin
#define CMD_SHOW_PLUGIN_INFO    "3" // Show plugin information
#define CMD_CLOSE_CONNECTION    "9" // Close connection
#define CMD_DO_NOTHING          "10" // Do nothing command
#define CMD_CONFIG              "11" // Change configuration
#define CMD_CONFIG_LONG         ".config" // Change configuration (alias for "11")
#define CMD_COMMAND_QUEUE_START "13" // Start queue execution

using namespace bosch::vrte::saf;

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ted
{

static void showProgUsage(const char *f_progName_pc);
static void showProgVersion(void);
static int32_t parseProgArgs(int f_argc_i, const char * const *f_argv_ppc);
static void setupDaemon(void);
static void finishDaemon(void);
static void showCmd(void);
static int parseCmdLine(const std::string &f_cmdRaw_r, std::vector<std::string> &f_cmdArgs_r);
static int getCmd(std::vector<std::string> &f_cmdArgs_r);
static void process(void);
static void showErrorMessage(unsigned int f_retCode_i);
static bool isPluginIdValid(const std::string &f_pluginId_r);

// General status
static struct
{
    CPluginInfo *m_selectedPlugin_p;
    bool m_serverOnline_b; // Flag which indicates if the server is online (socket is opened)
} status;
static CTcpIp tcpIp;

static CommandQueue cmdQueue;

// *************************************************************************************************
// \brief Show program usage information on standard output channel.
// \param[in] f_progName_pc Program name C-string (equals to argv[0]).
// *************************************************************************************************
static void showProgUsage(const char *f_progName_pc)
{
    std::cout << "Usage: " << f_progName_pc << " [-p <port number>] [-h] [-v] [--verbose <level>] [--core <coreid>]\n"
              << "  -p <port number>   Daemon is listening on TCP/IP port <port number> for incoming connections.\n"
              << "  -h                 Show this help information and exit.\n"
              << "  -v                 Show daemon version information and exit.\n"
              << " --core <coreId>     Pin all TED threads to a specific CPU core\n"
              << " --verbose <level>   Set the initial verbose level to <level>. <level> can be in the range\n"
              << "                     from 0 to 255. The default level is 0 which means least verbose." << std::endl;
}

// *************************************************************************************************
// \brief Show program version on standard output channel.
// *************************************************************************************************
static void showProgVersion(void)
{
    std::cout << k_version_ac << std::endl;
}

// *************************************************************************************************
// \brief Parse the program arguments.
// \param[in] f_argc_i Number of program arguments including the name of the process.
// \param[in] f_argv_ppc The program arguments including the name of the process.
// \return Status of parsing (0=valid syntax, 1=syntax error).
// *************************************************************************************************
static int32_t parseProgArgs(int f_argc_i, const char *const *f_argv_ppc)
{
    unsigned long temp_u;
    char *end_pc;
    int32_t ret_i32 = 0;
    int32_t state_i32 = 0;

    for (int i = 1; (i < f_argc_i) && (0 == ret_i32); i++)
    {
        if (0 == state_i32)
        {
            if (true == utils::compareString(f_argv_ppc[i], "-p"))
            {
                params.m_daemonMode_b = true;
                state_i32 = 1;
            }
            else if (true == utils::compareString(f_argv_ppc[i], "-h"))
            {
                params.m_showUsage_b = true;
            }
            else if (true == utils::compareString(f_argv_ppc[i], "-v"))
            {
                params.m_showVersion_b = true;
            }
            else if (true == utils::compareString(f_argv_ppc[i], "--verbose"))
            {
                state_i32 = 2;
            }
            else if (true == utils::compareString(f_argv_ppc[i], "--core"))
            {
                state_i32 = 3;
            }
            else
            {
                ret_i32 = 1;
            }
        }
        else if (1 == state_i32)
        {
            // *** TCP/IP port number expected

            end_pc = nullptr;
            temp_u = strtoul(f_argv_ppc[i], &end_pc, 10);
            if ((temp_u <= 0xFFFFu) && (0U < temp_u))
            {
                params.m_port_u16 = static_cast<uint16_t>(temp_u);
                state_i32 = 0;
            }
            else
            {
                ret_i32 = 1;
            }
        }
        else if (2 == state_i32)
        {
            // *** Verbose level expected

            end_pc = nullptr;
            temp_u = strtoul(f_argv_ppc[i], &end_pc, 10);
            if (temp_u <= 0xFFu)
            {
                params.m_verboseLevel_u8 = static_cast<uint8_t>(temp_u);
                state_i32 = 0;
            }
            else
            {
                ret_i32 = 1;
            }
        }
        else if (3 == state_i32)
        {
            // *** CPU Core expected

            end_pc = nullptr;
            const long temp_s = strtol(f_argv_ppc[i], &end_pc, 10);
            if (temp_s <= std::numeric_limits<std::int8_t>::max() && temp_s >= std::numeric_limits<std::int8_t>::min())
            {
                params.m_cpuCore_s8 = static_cast<int8_t>(temp_s);
                state_i32 = 0;
            }
            else
            {
                ret_i32 = 1;
            }
        }
        else
        {
            ret_i32 = 1;
        }
    }
    if (0 != state_i32)
    {
        // *** Open expectation

        ret_i32 = 1;
    }

    return ret_i32;
}

// *************************************************************************************************
// \brief Setup daemon for communication over TCP/IP.
// *************************************************************************************************
static void setupDaemon(void)
{
    status.m_serverOnline_b = tcpIp.init(params.m_port_u16);
}

// *************************************************************************************************
// \brief Setup daemon for communication over TCP/IP.
// *************************************************************************************************
static void finishDaemon(void)
{
    if (true == status.m_serverOnline_b)
    {
        tcpIp.terminate();
        status.m_serverOnline_b = false;
    }
}

// *************************************************************************************************
// \brief Show all available commands on CLI.
// *************************************************************************************************
static void showCmd(void)
{
    const CCmdInfo *cmdInfo_p;
    uint8_t count_u8;

    std::cout << "Available commands:\n";
    if (status.m_selectedPlugin_p != nullptr)
    {
        status.m_selectedPlugin_p->m_plugin_p->getCmdInfo(&cmdInfo_p, &count_u8);
        for (uint8_t index_u8 = 0; index_u8 < count_u8; index_u8++)
        {
            std::cout << "  " << status.m_selectedPlugin_p->m_pluginId << "." << cmdInfo_p->m_cmdId_ac << " - " <<
                    cmdInfo_p->m_description_ac << "\n";
            cmdInfo_p++;
        }
        std::cout << "  " << CMD_LEAVE << " - Leave mode\n";
    }
    else
    {
        for (std::list<CPluginInfo>::iterator itr = plugins.begin(); itr != plugins.end(); itr++)
        {
            std::cout << "  " << itr->m_pluginId << " - Enter mode of plugin " << itr->m_libName << "\n";
        }
        std::cout << "  " << CMD_LEAVE << " - Exit program\n";
    }
    std::cout <<
            "  " << CMD_LOAD_PLUGIN << " - Load plugin\n" <<
            "  " << CMD_UNLOAD_PLUGIN << " - Unload plugin\n" <<
            "  " << CMD_SHOW_PLUGIN_INFO << " - Show plugin information\n" <<
            "  " << CMD_DO_NOTHING << " - Do nothing\n" <<
            "  " << CMD_CONFIG << " - Change configuration\n" <<
            "  " << CMD_COMMAND_QUEUE_START << " - Start execution of commands in queue\n";
}

// *************************************************************************************************
// \brief Parse the raw command line / command line part f_cmdRaw_r and append it to the command
// arguments f_cmdArgs_r.
// \param[in] f_cmdRaw_r Reference to string which holds the raw command line/command line part.
// \param[in,out] f_cmdArgs_r Reference to vector of strings at which retrieved command arguments
// are appended.
// \return Return code of the methode. RET_CODE_OK if parsing is successfull and
// RET_CODE_CMD_SYNTAX_INVALID if there is an syntax error.
// *************************************************************************************************
static int parseCmdLine(const std::string &f_cmdRaw_r, std::vector<std::string> &f_cmdArgs_r)
{
    std::string cmdPart;
    int retCode_i = RET_CODE_OK;
    uint8_t mode_u8 = 0U; // 1 = escape sequence mode, 2 = quotation mode, 0 = no special treatment

    for (size_t index = 0U; index < f_cmdRaw_r.length(); index++)
    {
        if (' ' == f_cmdRaw_r[index])
        {
            if (1U == mode_u8)
            {
                mode_u8 = 0U;
                // Append current character to current token
                cmdPart += f_cmdRaw_r[index];
            }
            else if (2U == mode_u8)
            {
                // Append current character to current token
                cmdPart += f_cmdRaw_r[index];
            }
            else
            {
                if (cmdPart.length() > 0)
                {
                    // Store current token
                    f_cmdArgs_r.push_back(cmdPart);
                    cmdPart.clear();
                }
            }

        }
        else if ('"' == f_cmdRaw_r[index])
        {
            if (0U == mode_u8)
            {
                // Activate quotation mode
                mode_u8 = 2U;
            }
            else if (2U == mode_u8)
            {
                // Deactivate quotation mode
                mode_u8 = 0U;
            }
            else
            {
                // Deactivate escape sequence mode
                mode_u8 = 0U;
                // Append current character to current token
                cmdPart += f_cmdRaw_r[index];
            }
        }
        else if ('\\' == f_cmdRaw_r[index])
        {
            if (0U == mode_u8)
            {
                // Activate escape sequence mode
                mode_u8 = 1U;
            }
            else if (1U == mode_u8)
            {
                // Deactivate escape sequence mode
                mode_u8 = 0U;
                // Append current character to current token
                cmdPart += f_cmdRaw_r[index];
            }
            else
            {
                // Append current character to current token
                cmdPart += f_cmdRaw_r[index];
            }
        }
        else
        {
            if ((1U == mode_u8) || (isprint(f_cmdRaw_r[index]) == 0))
            {
                // *** No special meaning defined for current character or none-printable character found
                //     -> invalid command

                retCode_i = RET_CODE_CMD_SYNTAX_INVALID;
                // Leave loop immediately
                break;
            }
            else
            {
                // Append current character to current token
                cmdPart += f_cmdRaw_r[index];
            }
        }
    }
    if (RET_CODE_OK == retCode_i)
    {
        if (mode_u8 != 0U)
        {
            // *** Escape sequence mode or quotation mode is still activated

            retCode_i = RET_CODE_CMD_SYNTAX_INVALID;
        }
        else
        {
            if (cmdPart.length() > 0)
            {
                // Store current token
                f_cmdArgs_r.push_back(cmdPart);
            }
        }
    }

    return retCode_i;
}

// *************************************************************************************************
// \brief Retrieve the next command from CLI, TCP/IP, ...
// \param[in,out] f_cmdArgs_r Reference to vector of strings at which retrieved command arguments
// are appended.
// *************************************************************************************************
static int getCmd(std::vector<std::string> &f_cmdArgs_r)
{
    std::string cmdRaw;
    int retCode_i;
    uint32_t length_u32;

    if (false == params.m_daemonMode_b)
    {
        std::cout.flush();
        // Show currently available commands
        showCmd();
        // *** Show prompt on console
        std::cout << "> "<< std::flush;
        // Request input from console
        (void)std::getline(std::cin, cmdRaw);
    }
    else
    {
        if (true == status.m_serverOnline_b)
        {
            // Retrieve the next command over TCP/IP
            retCode_i = tcpIp.receiveData(cmdRaw, length_u32);
            if ((RET_CODE_OK == retCode_i) && (0U == length_u32))
            {
                cmdRaw.assign(CMD_CLOSE_CONNECTION);
            }
        }
        else
        {
            cmdRaw.assign(CMD_LEAVE);
        }
    }
    retCode_i = parseCmdLine(cmdRaw, f_cmdArgs_r);

    if (params.m_verboseLevel_u8 > 10U)
    {
        std::cout << "--- Return code = " << retCode_i << "\n";
        for (unsigned int index_u = 0U; index_u < f_cmdArgs_r.size(); index_u++)
        {
            std::cout << "--- arg " << index_u << " = '" << f_cmdArgs_r[index_u] << "'\n";
        }
    }

    return retCode_i;
}

// *************************************************************************************************
// \brief TODO
// *************************************************************************************************
static void process(void)
{
    int retCode_i;
    std::vector<std::string> cmd;
    std::vector<std::string> cmdLast;
    std::string libName;
    std::string pluginId;
    std::string prefix;
    std::string cmdResultDetails;
    CPluginInfo *pluginInfo_p;
    size_t size;
    uint8_t leaveStatus_u8;

    do
    {
        if ((true == params.m_daemonMode_b) && (true == status.m_serverOnline_b))
        {
            tcpIp.waitConnection();
        }
        do
        {
            leaveStatus_u8 = 0U;
            cmd.clear();
            cmdResultDetails.clear();
            retCode_i = getCmd(cmd);
            if ((RET_CODE_OK == retCode_i) && (cmd.empty() == false))
            {
                // *** No general syntax error in command and command not empty

                if (CMD_LASTCMD == cmd[0])
                {
                    // *** Replace current command with the last command

                    if (cmd.size() == 1)
                    {
                        cmd.swap(cmdLast);
                        std::cout << "> ";
                        for (std::vector<std::string>::iterator itr = cmd.begin(); itr != cmd.end(); itr++)
                        {
                            std::cout << *itr << " ";
                        }
                        std::cout << "\n";
                    }
                    else
                    {
                        // *** Too many command parameters given

                        retCode_i = RET_CODE_CMD_ARGS_MISMATCH;
                    }
                }
            }
            // Save command to support history feature
            cmdLast = cmd;
            if ((RET_CODE_OK == retCode_i) && (cmd.empty() == false))
            {
                if (CMD_LEAVE == cmd[0])
                {
                    // *** Exit program or leave current mode command given

                    if (cmd.size() == 1)
                    {
                        if (nullptr == status.m_selectedPlugin_p)
                        {
                            // Exit program
                            leaveStatus_u8 = 2U;
                        }
                        status.m_selectedPlugin_p = nullptr;
                    }
                    else
                    {
                        // *** Too many command parameters given

                        retCode_i = RET_CODE_CMD_ARGS_MISMATCH;
                    }
                }
                else if (CMD_LOAD_PLUGIN == cmd[0])
                {
                    // *** Load plugin

                    if ((false == params.m_daemonMode_b) && (cmd.size() == 1))
                    {
                        // *** Daemon mode inactive and command parameters not provided

                        std::cout << "Name of plugin library to load> ";
                        std::getline(std::cin, libName);
                        (void)parseCmdLine(libName, cmd);
                        std::cout << "ID which will be assigned to the plugin> ";
                        std::getline(std::cin, pluginId);
                        (void)parseCmdLine(pluginId, cmd);
                    }
                    if (cmd.size() == 3)
                    {
                        if (true == isPluginIdValid(cmd[2]))
                        {
                            // *** Plugin ID is valid

                            // Load plugin library
                            retCode_i = loadPlugin(cmd[1], cmd[2]);
                        }
                        else
                        {
                            // *** Plugin ID is invalid

                            retCode_i = RET_CODE_PLUGIN_ID_INVALID;
                        }
                    }
                    else
                    {
                        // *** Number of parameters do not match

                        retCode_i = RET_CODE_CMD_ARGS_MISMATCH;
                    }
                }
                else if (CMD_UNLOAD_PLUGIN == cmd[0])
                {
                    // *** Unload plugin

                    if ((false == params.m_daemonMode_b) && (cmd.size() == 1))
                    {
                        // *** Daemon mode inactive and command parameters not provided

                        std::cout << "ID of plugin to unload> ";
                        std::getline(std::cin, pluginId);
                        (void)parseCmdLine(pluginId, cmd);
                    }
                    if (cmd.size() == 2)
                    {
                        if ((status.m_selectedPlugin_p != nullptr) && (status.m_selectedPlugin_p->m_pluginId == cmd[1]))
                        {
                            // *** Plugin still in use

                            retCode_i = RET_CODE_PLUGIN_IN_USE;
                        }
                        else
                        {
                            retCode_i = unloadPlugin(cmd[1]);
                        }
                    }
                    else
                    {
                        // *** Number of parameters do not match

                        retCode_i = RET_CODE_CMD_ARGS_MISMATCH;
                    }
                }
                else if (CMD_SHOW_PLUGIN_INFO == cmd[0])
                {
                    // *** Show plugin information

                    if ((false == params.m_daemonMode_b) && (cmd.size() == 1))
                    {
                        // *** Daemon mode inactive and command parameters not provided

                        std::cout << "ID of plugin to show information for> ";
                        std::getline(std::cin, pluginId);
                        (void)parseCmdLine(pluginId, cmd);
                    }
                    if (cmd.size() == 2)
                    {
                        pluginInfo_p = getPlugin(cmd[1]);
                        if (pluginInfo_p != nullptr)
                        {
                            const char *version_pc = pluginInfo_p->m_plugin_p->getVersionInfo();
                            if (version_pc != nullptr)
                            {
                                cmdResultDetails = version_pc;
                            }
                            else
                            {
                                cmdResultDetails = "No version information provided by plugin";
                            }
                        }
                        else
                        {
                            retCode_i = RET_CODE_PLUGIN_ID_INVALID;
                        }
                    }
                    else
                    {
                        // *** Too many command parameters given

                        retCode_i = RET_CODE_CMD_ARGS_MISMATCH;
                    }
                }
                else if (CMD_CLOSE_CONNECTION == cmd[0])
                {
                    // *** Close connection

                    if (cmd.size() == 1)
                    {
                        if (true == status.m_serverOnline_b)
                        {
                            tcpIp.closeConnection();
                        }
                        leaveStatus_u8 = 1U;
                    }
                    else
                    {
                        // *** Too many command parameters given

                        retCode_i = RET_CODE_CMD_ARGS_MISMATCH;
                    }
                }
                else if ((CMD_CONFIG == cmd[0]) || (CMD_CONFIG_LONG == cmd[0]))
                {
                    if ((cmd.size() == 3) && ("verbose" == cmd[1]))
                    {
                        // *** Verbose level expected

                        char *end_pc = nullptr;
                        unsigned long temp_u;
                        temp_u = strtoul(cmd[2].c_str(), &end_pc, 10);
                        if (temp_u <= 0xFFu)
                        {
                            params.m_verboseLevel_u8 = static_cast<uint8_t>(temp_u);
                        }
                        else
                        {
                            retCode_i = RET_CODE_CMD_ARGS_INVALID;
                        }
                    }
                    else
                    {
                        retCode_i = RET_CODE_CMD_ARGS_INVALID;
                    }
                }
                else if (CMD_DO_NOTHING == cmd[0])
                {
                    // *** Do nothing command

                    if (cmd.size() > 2)
                    {
                        // *** Too many command parameters given

                        retCode_i = RET_CODE_CMD_ARGS_MISMATCH;
                    }
                    else if (cmd.size() == 2)
                    {
                        // *** The optional command parameter is given

                        char *end_pc = nullptr;
                        long temp_i;
                        temp_i = strtol(cmd[1].c_str(), &end_pc, 10);
                        if ((temp_i <= 0xFF) && (0 <= temp_i))
                        {
                            retCode_i = static_cast<int>(temp_i);
                        }
                        else
                        {
                            retCode_i = RET_CODE_CMD_ARGS_INVALID;
                        }
                    }
                }
                else if (CMD_COMMAND_QUEUE_START == cmd[0])
                {
                    // *** Start execution of command queue

                    if (cmd.size() == 1)
                    {
                        if (cmdQueue.isExecuting())
                        {
                            // Queue is already executing, only one concurrent execution allowed
                            retCode_i = RET_CODE_CMD_PRECOND_MISS;
                        } else
                        {
                            cmdQueue.startExecution();
                        }
                    }
                    else
                    {
                        // *** Too many command parameters given

                        retCode_i = RET_CODE_CMD_ARGS_MISMATCH;
                    }
                }
                else
                {
                    if (nullptr == status.m_selectedPlugin_p)
                    {
                        // *** Enter plugin command is given

                        if (cmd.size() == 1)
                        {
                            status.m_selectedPlugin_p = getPlugin(cmd[0]);
                            if (nullptr == status.m_selectedPlugin_p)
                            {
                                // *** Unknown command

                                retCode_i = RET_CODE_CMD_UNKNOWN;
                            }
                        }
                        else
                        {
                            // *** Too many command parameters given

                            retCode_i = RET_CODE_CMD_ARGS_MISMATCH;
                        }
                    }
                    else
                    {
                        // *** Plugin already selected -> plugin command given

                        prefix = status.m_selectedPlugin_p->m_pluginId;
                        prefix.append(".");

                        size = cmd[0].length() - prefix.length();
                        if ((cmd[0].compare(0, prefix.length(), prefix) == 0) && (size > 0))
                        {
                            cmd[0] = cmd[0].substr(prefix.length(), size);
                            retCode_i = status.m_selectedPlugin_p->m_plugin_p->execCmd(cmd, cmdResultDetails, cmdQueue);
                        }
                        else
                        {
                            // *** Unknown command

                            retCode_i = RET_CODE_CMD_UNKNOWN;
                        }
                    }
                }
            }
            if (retCode_i != RET_CODE_OK)
            {
                // Show error message on console
                showErrorMessage(retCode_i);
            }
            else
            {
                if (params.m_verboseLevel_u8 > 5U)
                {
                    std::cout << "OK" << std::endl;
                }
            }
            if (cmdResultDetails.empty() == false)
            {
                std::cout << "Command result details: \n" << cmdResultDetails << std::endl;
            }
            if (true == tcpIp.isConnected())
            {
                retCode_i = tcpIp.sendData(static_cast<uint8_t>(retCode_i & 0xFF), cmdResultDetails);
                if (retCode_i != RET_CODE_OK)
                {
                    // Show error message on console
                    showErrorMessage(retCode_i);
                }
            }
        } while (leaveStatus_u8 < 1U);
    } while (leaveStatus_u8 < 2U);
}

// *************************************************************************************************
// \brief Show error messages on on standard output channel.
// \param[in] f_retCode_i Return code.
// *************************************************************************************************
static void showErrorMessage(unsigned int f_retCode_i)
{
    std::cout << "Error: ";
    if (RET_CODE_CMD_UNKNOWN == f_retCode_i)
    {
        std::cout << "Invalid command\n";
    }
    else if (RET_CODE_CMD_ARGS_INVALID == f_retCode_i)
    {
        std::cout << "Invalid command argument(s)\n";
    }
    else if (RET_CODE_PLUGIN_ALREADY_LOADED == f_retCode_i)
    {
        std::cout << "Plugin already loaded\n";
    }
    else if (RET_CODE_PLUGIN_UNKNOWN == f_retCode_i)
    {
        std::cout << "Plugin not available\n";
    }
    else if (RET_CODE_PLUGIN_NOT_LOADED == f_retCode_i)
    {
        std::cout << "Plugin not loaded\n";
    }
    else if (RET_CODE_PLUGIN_IN_USE == f_retCode_i)
    {
        std::cout << "Plugin still in use\n";
    }
    else if (RET_CODE_PLUGIN_ID_IN_USE == f_retCode_i)
    {
        std::cout << "Plugin ID already in use\n";
    }
    else if (RET_CODE_PLUGIN_ID_INVALID == f_retCode_i)
    {
        std::cout << "Plugin ID invalid\n";
    }
    else if (RET_CODE_PLUGIN_LIMIT_REACHED == f_retCode_i)
    {
        std::cout << "Limit of loaded plugins reached\n";
    }
    else if (RET_CODE_PLUGIN_SYMBOL_MISSING == f_retCode_i)
    {
        std::cout << "Symbol missing in plugin\n";
    }
    else if (RET_CODE_CMD_ARGS_MISMATCH == f_retCode_i)
    {
        std::cout << "Mismatch at number of command arguments\n";
    }
    else if (RET_CODE_NO_FILENAME == f_retCode_i)
    {
        std::cout << "File name has 0 length\n";
    }
    else if (RET_CODE_CMD_PRECOND_MISS == f_retCode_i)
    {
        std::cout << "Precondition for successful command execution isn't fulfilled\n";
    }
    else if (RET_CODE_CMD_FAILED == f_retCode_i)
    {
        std::cout << "Command executed but failed\n";
    }
    else if (RET_CODE_THREAD_LIFE_FAILED == f_retCode_i)
    {
        std::cout << "Thread creation/termination failed\n";
    }
    else if (RET_CODE_THREAD_NOT_EXIST == f_retCode_i)
    {
        std::cout << "Thread is not existing\n";
    }
    else
    {
        std::cout << f_retCode_i << "\n";
    }
    std::cout.flush();
}

// *************************************************************************************************
// \brief Check if plugin ID f_pluginId_r is valid.
// \param[in] f_pluginId_r Reference to string where the plugin ID is stored.
// \return Valid status (true if the plugin ID has a valid syntax, false otherwise).
// *************************************************************************************************
static bool isPluginIdValid(const std::string &f_pluginId_r)
{
    bool isValid_b = true;

    if (f_pluginId_r.empty() == false)
    {
        if (isalpha(f_pluginId_r[0]) != 0)
        {
            for (unsigned int index_u = 1U; index_u < f_pluginId_r.length(); index_u++)
            {
                if (isalnum(f_pluginId_r[index_u]) == 0)
                {
                    isValid_b = false;
                    break;
                }
            }
        }
        else
        {
            isValid_b = false;
        }
    }
    else
    {
        isValid_b = false;
    }

    return isValid_b;
}

}  // End of namespace ted
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch

bool setCoreAffinity(std::int8_t coreId)
{
#ifndef __QNXNTO__
    cpu_set_t cpu_set;
    CPU_ZERO(&cpu_set);
    CPU_SET(coreId, &cpu_set);
    return sched_setaffinity(0, sizeof(cpu_set_t), &cpu_set) == 0;
#else
    unsigned int *rsizep, rsize, struct_size;
    unsigned *runmaskp, *inheritmaskp;

    // Conceptually we have a struct like this:
    // struct
    //    rsize : unsigned int
    //    rmask[rsize] : unsigned int*
    //    inheritmask[rsize] : unsigned int*
    // whose size depends on dynamic variable rsize

    // calculate total size of the imaginary struct
    rsize = RMSK_SIZE(_syspage_ptr->num_cpu);
    struct_size = static_cast<unsigned>(sizeof(*rsizep));
    struct_size += static_cast<unsigned>(sizeof(*runmaskp)) * rsize;
    struct_size += static_cast<unsigned>(sizeof(*inheritmaskp)) * rsize;

    void* freep = malloc(struct_size);
    rsizep = static_cast<unsigned int*>(freep);
    if (rsizep == NULL)
    {
        // fail to allocator memory
        return false;
    }
    // init complete structure with 0
    memset(rsizep, 0x00, struct_size);
    // init rsize
    *rsizep = rsize;
    // set runmask
    runmaskp = (unsigned*)(rsizep + 1);
    RMSK_SET(coreId, runmaskp);
    // set inheritmask
    inheritmaskp = runmaskp + rsize;
    RMSK_SET(coreId, inheritmaskp);

    const bool success = ThreadCtl(_NTO_TCTL_RUNMASK_GET_AND_SET_INHERIT, rsizep) != -1;
    free(freep);
    return success;
#endif
}

std::string getCoreAffinityText(std::int8_t coreId)
{
    if (coreId < 0)
    {
        return "None";
    }
    else
    {
        return std::to_string(coreId);
    }
}

// *************************************************************************************************
// \brief The main function of the process.
// \param[in] argc Number of program arguments incl. the name of the process.
// \param[in] argv The program arguments incl. the name of the process.
// \return The value which is returned to the calling process. The value 0 means process execution
//         was successful.
// *************************************************************************************************
int main(int argc, char **argv)
{
    int32_t result_i32;

    // Initialize the status
    ted::status.m_serverOnline_b = false;
    ted::status.m_selectedPlugin_p = nullptr;
    // Initialize the program parameters
    ted::params = {0U, 0U, -1, false, false, false};

    result_i32 = ted::parseProgArgs(argc, argv);
    if (0 != result_i32)
    {
        // Argument is missing, ambiguous or is unknown
        std::cerr << "Argument is missing, ambiguous or is unknown" << std::endl;
        ted::showProgUsage(argv[0]);
        exit(1);
    }
    else if (true == ted::params.m_showUsage_b)
    {
        ted::showProgUsage(argv[0]);
        exit(0);
    }
    else if (true == ted::params.m_showVersion_b)
    {
        ted::showProgVersion();
        exit(0);
    }
    else if (ted::params.m_cpuCore_s8 >= 0)
    {
        if (!setCoreAffinity(ted::params.m_cpuCore_s8))
        {
            std::cerr << "Could not set cpu affinity to " << static_cast<int>(ted::params.m_cpuCore_s8) << std::endl;
            exit(1);
        }
    }

    std::cout << argv[0] << " - ";
    ted::showProgVersion();
    std::string pinnedCpuCore = std::to_string(ted::params.m_cpuCore_s8);
    if (ted::params.m_cpuCore_s8 < 0)
    {
        pinnedCpuCore = "None";
    }

    std::cout << "Configuration:\n";
    std::cout << "  Daemon mode requested: " << ted::params.m_daemonMode_b << "\n";
    std::cout << "  TCP/IP port: " << ted::params.m_port_u16 << "\n";
    std::cout << "  Pinned CPU core: " << getCoreAffinityText(ted::params.m_cpuCore_s8) << "\n";
    std::cout << "  Verbose level: " << static_cast<uint16_t>(ted::params.m_verboseLevel_u8) << "\n";

    if (true == ted::params.m_daemonMode_b)
    {
        ted::setupDaemon();
    }
    ted::process();
    if (true == ted::params.m_daemonMode_b)
    {
        ted::finishDaemon();
    }

    return 0;
}
