//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2022-2023, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "bosch/vrte/saf/rb_exm_plugin.hpp"

#include <cstring>

#include "bosch/vrte/saf/rb_exm_commands.hpp"
#include "bosch/vrte/saf/rb_exm_plugin_version.hpp"
#include "bosch/vrte/saf/ted/rb_ted_api.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace phm
{

// List of command information
static const ted::CCmdInfo k_cmdInfo_a[] = {{"pp", "Add a posix process entry"}, {"pe", "Insert a process error"}};

// Version information
static const char k_version_ac[] = RB_EXM_PLUGIN_VERSION;

CExmPlugin::CExmPlugin() :
    m_scServer(std::make_shared<ProcessStateServer>()), m_databaseServer(std::make_shared<ProcessDatabaseServer>())
{
}

CExmPlugin::~CExmPlugin()
{
    m_scServer.reset();
    m_databaseServer.reset();
}

const char* CExmPlugin::getVersionInfo(void)
{
    return k_version_ac;
}

void CExmPlugin::getCmdInfo(const ted::CCmdInfo** f_cmdInfo_pa, uint8_t* f_count_pu8)
{
    *f_cmdInfo_pa = k_cmdInfo_a;
    *f_count_pu8 = sizeof(k_cmdInfo_a) / sizeof(k_cmdInfo_a[0]);
}

int CExmPlugin::execCmd(const std::vector<std::string>& f_cmdArgs_r, std::string& /*f_cmdResultDetails_r*/,
                        ted::CommandQueue& queue)
{
    bool error_b;
    int retCode_i = RB_TED_RET_CODE_CMD_ARGS_MISMATCH;
    bosch::vrte::saf::ted::utils::CStringParser parser(f_cmdArgs_r, 0U);
    const std::string* cmd_p = parser.getString(error_b);
    if ("pp" == *cmd_p)
    {
        retCode_i = addPosixProcess(parser, queue);
    }
    else if ("pe" == *cmd_p)
    {
        retCode_i = setProcessError(parser, queue);
    }
    else
    {
        retCode_i = RB_TED_RET_CODE_CMD_UNKNOWN;
    }

    return retCode_i;
}

int CExmPlugin::addPosixProcess(bosch::vrte::saf::ted::utils::CStringParser& f_parser_r, ted::CommandQueue& queue)
{
    bool error_b{false};

    const std::string* asrPath = f_parser_r.getString(error_b);
    if (error_b)
    {
        return RB_TED_RET_CODE_CMD_ARGS_MISMATCH;
    }

    std::uint8_t processStateId =
        static_cast<uint8_t>(f_parser_r.getUnsignedInteger(error_b, 0U, std::numeric_limits<std::uint8_t>::max()));
    if (error_b)
    {
        return RB_TED_RET_CODE_CMD_ARGS_MISMATCH;
    }

    const std::string* fgStatePath = f_parser_r.getString(error_b);
    if (!f_parser_r.isOkEndPosition())
    {
        return RB_TED_RET_CODE_CMD_ARGS_MISMATCH;
    }

    PosixProcessShmem process{};
    strcpy(process.asrPath, asrPath->c_str());
    strcpy(process.asrFGState, fgStatePath->c_str());
    process.processStateId = static_cast<exm::apl::State>(processStateId);
    process.timestamp = 0; /*Set during command execution*/
    std::unique_ptr<ted::ICommand> cmd = std::make_unique<PosixProcessCmd>(m_scServer, process);
    queue.push(std::move(cmd));

    return RB_TED_RET_CODE_OK;
}

int CExmPlugin::setProcessError(bosch::vrte::saf::ted::utils::CStringParser& f_parser_r, ted::CommandQueue& queue)
{
    bool error_b{false};

    const std::uint8_t errorSourceId =
        static_cast<uint8_t>(f_parser_r.getUnsignedInteger(error_b, 0U, std::numeric_limits<std::uint8_t>::max()));
    if (error_b)
    {
        return RB_TED_RET_CODE_CMD_ARGS_MISMATCH;
    }

    const std::uint8_t errorCodeId =
        static_cast<uint8_t>(f_parser_r.getUnsignedInteger(error_b, 0U, std::numeric_limits<std::uint8_t>::max()));
    if (error_b || !f_parser_r.isOkEndPosition())
    {
        return RB_TED_RET_CODE_CMD_ARGS_MISMATCH;
    }

    std::unique_ptr<ted::ICommand> cmd = std::make_unique<ProcessErrorInjectionCmd>(
        m_scServer, m_databaseServer, errorCodeId, static_cast<ProcessErrorSource>(errorSourceId));
    queue.push(std::move(cmd));

    return RB_TED_RET_CODE_OK;
}

}  // End of namespace phm
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch

// *************************************************************************************************
// \brief Factory for object creation.
// *************************************************************************************************
extern "C" bosch::vrte::saf::ted::CPlugin* rb_ted_createObject(void)
{
    // Create instance of the Exm plugin class
    return new bosch::vrte::saf::phm::CExmPlugin();
}

// *************************************************************************************************
// \brief Factory for object destruction.
// *************************************************************************************************
extern "C" void rb_ted_destroyObject(bosch::vrte::saf::ted::CPlugin* f_object_p)
{
    // Destroy instance of the PHM plugin class
    delete f_object_p;
}
