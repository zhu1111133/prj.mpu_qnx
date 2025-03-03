// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      CallbackStateClient.hpp
/// @brief     Intermediate class between StateClient and FuncGroup
/// @details   where the data received via PiPC will be stored and the callback function will be called
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Denis GURITA
//====================================================================================

#ifndef _CALLBACK_STATE_CLIENT
#define _CALLBACK_STATE_CLIENT

#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/exec/execution_error_event.h"
#include "exm/psc/common.hpp"
#include "pipc_sa/pimp/Socket.hpp"
#include "utils/vector.hpp"
#include "utils/PmrTypes.hpp"
#include "utils/PipcChannelSTM.hpp"
#include "UnrecoverableStateAccessor.hpp"
#include "ara_exec_state_client/MemoryPool.hpp"

namespace ara
{
namespace exec
{

struct fgStopped;

/// @brief Class to hold both the address of the callback function and its parameters
class CallbackStateClient final
{

public:
    /// @brief Constructor that creates the CallbackStateClient.
    CallbackStateClient() noexcept;

    /// @brief Destructor of the CallbackStateClient instance.
    ~CallbackStateClient() noexcept;

    /// @brief Copy constructor
    CallbackStateClient(const CallbackStateClient& other);

    /// @brief Copy assignment operator
    CallbackStateClient& operator=(const CallbackStateClient& other);

    /// @brief  Move constructor
    CallbackStateClient(CallbackStateClient&& other);

    /// @brief Move assignment operator
    CallbackStateClient& operator=(CallbackStateClient&& other) noexcept;

    /// @brief   Static function to send the address of the callback function
    /// @return  void
    /// @param[in] error Address of the callback
    static void SendAdressOfCallback(std::function<void(const ara::exec::ExecutionErrorEvent&)> error) noexcept;

    /// @brief   Static function to set the parameters of the callback function
    /// @return  void
    /// @param[in] error Address of the ExecutionErrorEvent
    static void SetParameters(ara::exec::ExecutionErrorEvent& error) noexcept;

    /// @brief   Static function to send the address of the callback instance
    /// @return  void
    /// @param[in] callback Address of the callback instance
    static void setSharedCallback(CallbackStateClient* callback) noexcept;

    /// @brief   Retrieve a pointer to the CallbackStateClient instance
    /// @return  CallbackStateClient*
    static CallbackStateClient* getSharedCallback() noexcept;

    /// @brief   Open the connection to the PiPC
    /// @return  ara::core::Result
    /// @retval  void                  OK
    /// @retval  kCommunicationError   Error occurred
    ara::core::Result<void> InitSocket() noexcept;

    /// @brief   This call shall give EXM an overview, if any changes occured since the last time it read the data.
    /// @return  bool
    /// @retval  true       New changes have been sent
    /// @retval  false      No new changes have been sent
    bool AnyExecErrorEventChanged() noexcept;

    /// @brief This call shall give EXM an overview, if an overflow happened. After each EXM polling, this flag is set to false.
    /// @details Meaning EXM did not managed to parse all changes before the maximum queue size was reached.
    ///          in this case information gets lost and EXM cannot retrieve it anymore.
    /// @returns true if an overflow happened since the last time EXM retrieved the queued posix process information.
    bool QueuedExecErrorEvent() noexcept;

    /// @brief Returns the changes that are not yet parsed by EXM.
    /// @details the maximum number of queued changes will be set during implementation phase and
    ///          is tighly related to the maximum amount of shared memory defined in a project
    /// @returns Returns the queued changes that are not yet parsed by EXM.
    ara::core::Result<fgStopped> GetNextChangedExecErrorEvent() noexcept;

    /// @brief Sends the PiPC reading thread into a wait routine until a notification is received
    void WaitForMessage() noexcept;

    /// @brief Sends a notification to the socket to wake up the PiPC reading thread for destruction
    void StopThread() noexcept;

private:
    /// @brief Function object to store the address of callback.
    static std::function<void(const ara::exec::ExecutionErrorEvent&)> _undefinedStateCallback;

    static CallbackStateClient* _sharedCallback;

    /// @brief pipc_sa::pimp::Socket through which we retrive process state updates from EXM
    pipc_sa::pimp::Socket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true> m_FGM_STM_socket{};

    /// @brief path of the pipc_sa::pimp::Socket
    exm::utils::PmrString m_socket_name;

    /// @brief variable to check if the connection to socket is successfully
    bool m_socketConnected{false};
};

/// @brief Structure to hold the ExecutionErrorEvent parameters sent via PiPC
struct alignas(8) fgStopped
{
    uint8_t error;
    char short_name[exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH + 1U];

    fgStopped() : error(0), short_name(""){};
};

} // namespace exec
} // namespace ara
#endif