//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef RB_EXM_PLUGIN_HPP_INCLUDED
#define RB_EXM_PLUGIN_HPP_INCLUDED

#include <memory>

#include "bosch/vrte/saf/rb_exm_plugin_process_state_server.hpp"
#include "bosch/vrte/saf/ted/rb_ted_api.hpp"
#include "bosch/vrte/saf/ted/utils/rb_stringparser.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace phm
{

/// @brief Exm Plugin entrypoint
/// The Exm plugin behaves as Exm in that it the shared memory for communication with PHM.
/// The content of the shared memory can be defined using the following TED commands:
///     pp <process asr Path> <processStateId> <fgState asrPath>    // adds a new process to shared memory
///     pqo                                                         // sets the queue overflow flag
///
/// Note that the shared memory layout is custom to Safety team and will be different for the real Exm application.
class CExmPlugin : public ted::CPlugin
{
public:
    /// @brief Creation of the shared memory
    CExmPlugin();
    /// @brief Destruction of shared memory
    ~CExmPlugin();
    /// @copydoc ted::CPlugin::getVersionInfo()
    const char* getVersionInfo(void) override;
    /// @copydoc ted::CPlugin::getCmdInfo()
    void getCmdInfo(const ted::CCmdInfo** f_cmdInfo_pa, uint8_t* f_count_pu8) override;
    /// @copydoc ted::CPlugin::execCmd()
    int execCmd(const std::vector<std::string>& f_cmdArgs_r, std::string& f_cmdResultDetails_r,
                ted::CommandQueue& queue);

private:
    int addPosixProcess(bosch::vrte::saf::ted::utils::CStringParser& f_parser_r, ted::CommandQueue& queue);
    int setPosixQueueOverflow(bosch::vrte::saf::ted::utils::CStringParser& f_parser_r, ted::CommandQueue& queue);

    std::shared_ptr<ProcessStateServer> m_scServer;
};

}  // End of namespace phm
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch

#endif  // RB_PHMTEST_HPP_INCLUDED
