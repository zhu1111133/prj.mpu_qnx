//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef RB_EXM_COMMANDS_HPP_INCLUDED
#define RB_EXM_COMMANDS_HPP_INCLUDED

#include <sstream>

#include "bosch/vrte/saf/rb_exm_plugin_process_database_server.hpp"
#include "bosch/vrte/saf/rb_exm_plugin_process_state_server.hpp"
#include "bosch/vrte/saf/ted/rb_ted_command.hpp"
#include "bosch/vrte/saf/timers/Timers_OsClock.hpp"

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

/// @brief Definition of where to inject the error
enum class ProcessErrorSource : std::uint8_t
{
    kProcessStateClientInit = 0,             ///< Make ProcessStateClient::Init() fail
    kProcessStateClientGetPosixProcess = 1,  ///< Make ProcessStateClient::GetNextChangedPosixProcess() fail
    kProcessDatabaseClientInit = 2,          ///< Make ProcessDataBaseClient::Init() fail
    kProcessDatabaseClientFgLookupInvalidId =
        3,  ///< Make ProcessDataBaseClient::GetFunctionGroupStateIdsByNames() fail for invalid id
    kProcessDatabaseClientFgLookupUnrecoverableFailure =
        4,  ///< Make ProcessDataBaseClient::GetFunctionGroupStateIdsByNames() fail for unrecoverable error
    kProcessDatabaseClientProcessLookupInvalidId = 5,  ///< Make ProcessDataBaseClient::GetProcessIdsByNames() &
                                                       ///< ProcessDataBaseClient::GetIdByProcess() fail for invalid id
    kProcessDatabaseClientProcessLookupUnrecoverableFailure =
        6  ///< Make ProcessDataBaseClient::GetProcessIdsByNames() & ProcessDataBaseClient::GetIdByProcess() fail for
           ///< unrecoverable error
};

class ProcessErrorInjectionCmd : public ted::ICommand
{
public:
    /// @brief Constructor
    /// @param[in] stateClientServer The ipc connection for ProcessStateClient interface
    /// @param[in] databaseServer The ipc connection for ProcessDataBaseClient interface
    /// @param[in] errorCode The error code when returning an error within an ara::core::Result
    /// @param[in] source The definition of where to return the error (i.e. for which API function)
    ProcessErrorInjectionCmd(std::weak_ptr<ProcessStateServer> stateClientServer,
                             std::weak_ptr<ProcessDatabaseServer> databaseServer, int errorCode,
                             ProcessErrorSource source) :
        m_stateClientServer(stateClientServer),
        m_databaseServer(databaseServer),
        m_errorCode(errorCode),
        m_source(source)
    {
        std::stringstream name;
        name << "ProcessErrorInjectionCmd (Error Source: ";
        name << static_cast<int>(m_source);
        name << " Error Code: ";
        name << static_cast<int>(m_errorCode);
        name << " )";
        m_name = name.str();
    }

    /// @brief Writes the error information to ipc
    void execute() override
    {
        auto stateClientPtr = m_stateClientServer.lock();
        auto databasePtr = m_databaseServer.lock();
        if (stateClientPtr && databasePtr)
        {
            switch (m_source)
            {
                case ProcessErrorSource::kProcessStateClientInit:
                {
                    stateClientPtr->setInitFailure(m_errorCode);
                    break;
                }
                case ProcessErrorSource::kProcessStateClientGetPosixProcess:
                {
                    stateClientPtr->setGetNextChangedPosixProcessError(m_errorCode);
                    break;
                }
                case ProcessErrorSource::kProcessDatabaseClientInit:
                {
                    databasePtr->setInitFailure(m_errorCode);
                    break;
                }
                case ProcessErrorSource::kProcessDatabaseClientFgLookupInvalidId:
                {
                    databasePtr->setGetFunctionGroupStateIdsByNamesInvalidId();
                    break;
                }
                case ProcessErrorSource::kProcessDatabaseClientFgLookupUnrecoverableFailure:
                {
                    databasePtr->setGetFunctionGroupStateIdsByNamesError(m_errorCode);
                    break;
                }
                case ProcessErrorSource::kProcessDatabaseClientProcessLookupInvalidId:
                {
                    databasePtr->setGetIdByProcessInvalidId();
                    break;
                }
                case ProcessErrorSource::kProcessDatabaseClientProcessLookupUnrecoverableFailure:
                {
                    databasePtr->setGetIdByProcessError(m_errorCode);
                    break;
                }
                default:
                {
                    throw std::runtime_error("Unsupported error source " +
                                             std::to_string(static_cast<std::uint8_t>(m_source)));
                }
            }
        }
    }

    /// @copydoc ted::ICommand::getName()
    const char* getName() const override
    {
        return m_name.c_str();
    }

private:
    std::weak_ptr<ProcessStateServer> m_stateClientServer;
    std::weak_ptr<ProcessDatabaseServer> m_databaseServer;
    const int m_errorCode;
    const ProcessErrorSource m_source;
    std::string m_name;
};

}  // End of namespace phm
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch

#endif