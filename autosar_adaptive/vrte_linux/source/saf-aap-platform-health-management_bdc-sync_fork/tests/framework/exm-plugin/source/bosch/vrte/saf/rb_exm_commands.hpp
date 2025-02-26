//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef RB_EXM_COMMANDS_HPP_INCLUDED
#define RB_EXM_COMMANDS_HPP_INCLUDED

#include "bosch/vrte/saf/rb_exm_plugin_process_state_server.hpp"
#include "bosch/vrte/saf/ted/rb_ted_command.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace phm
{

/// @brief Pushes a Process structure to the PHM
class PosixProcessCmd : public ted::ICommand
{
public:
    /// @brief Constructor
    /// @param[in] server The server of the IPC communication to PHM
    /// @param[in] process The process structure to send to PHM
    PosixProcessCmd(std::weak_ptr<ProcessStateServer> server, const PosixProcessShmem& process) :
        m_server(server), m_process(process)
    {
    }

    /// @brief Send Process update to PHM
    /// Timestamp of the Process change is taken during execution of this method
    void execute() override
    {
        m_process.timestamp = saf::timers::OsClock::getMonotonicSystemClock();
        if (auto ptr = m_server.lock())
        {
            ptr->addPosixProcess(m_process);
        }
    }

    /// @copydoc ted::ICommand::getName()
    const char* getName() const override
    {
        return "PosixProcess";
    }

private:
    std::weak_ptr<ProcessStateServer> m_server;
    PosixProcessShmem m_process;
};

/// @brief Sets the overflow flag for the Exm-Phm communication
class PosixQueueOverflowCmd : public ted::ICommand
{
public:
    /// @brief Constructor
    /// @param[in] server The server of the IPC communication to PHM
    PosixQueueOverflowCmd(std::weak_ptr<ProcessStateServer> server) : m_server(server)
    {
    }

    /// @brief Sets the queue overflow status
    void execute() override
    {
        if (auto ptr = m_server.lock())
        {
            ptr->setQueueOverflowStatus();
        }
    }

    /// @copydoc ted::ICommand::getName()
    const char* getName() const override
    {
        return "PosixQueueOverflow";
    }

private:
    std::weak_ptr<ProcessStateServer> m_server;
};

}  // End of namespace phm
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch

#endif