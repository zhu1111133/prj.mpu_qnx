//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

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
static const ted::CCmdInfo k_cmdInfo_a[] = {{"pqo", "Set Posix Queue Overflow status"},
                                            {"pp", "Add a posix process entry"}};

// Version information
static const char k_version_ac[] = RB_EXM_PLUGIN_VERSION;

CExmPlugin::CExmPlugin() : m_scServer(std::make_shared<ProcessStateServer>())
{
}

CExmPlugin::~CExmPlugin()
{
    m_scServer.reset();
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
    else if ("pqo" == *cmd_p)
    {
        retCode_i = setPosixQueueOverflow(parser, queue);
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
    process.processStateId = static_cast<xaap::exm::apl::ApplicationInstance::State>(processStateId);
    process.timestamp = 0; /*Set during command execution*/
    std::unique_ptr<ted::ICommand> cmd = std::make_unique<PosixProcessCmd>(m_scServer, process);
    queue.push(std::move(cmd));

    return RB_TED_RET_CODE_OK;
}

int CExmPlugin::setPosixQueueOverflow(bosch::vrte::saf::ted::utils::CStringParser& f_parser_r, ted::CommandQueue& queue)
{
    if (f_parser_r.isOkEndPosition())
    {
        std::unique_ptr<ted::ICommand> cmd = std::make_unique<PosixQueueOverflowCmd>(m_scServer);
        queue.push(std::move(cmd));
        return RB_TED_RET_CODE_OK;
    }
    return RB_TED_RET_CODE_CMD_ARGS_MISMATCH;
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
