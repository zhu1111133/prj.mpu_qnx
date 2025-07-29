//====================================================================================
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
/// @file      FuncGroupClientResponseHandler.hpp
/// @brief     Declaration of response handler on client side.
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    baetz
//====================================================================================

#ifndef EXM_FUNCGROUPCLIENTRESPONSEHANDLER_HPP_INCLUDED
#define EXM_FUNCGROUPCLIENTRESPONSEHANDLER_HPP_INCLUDED

#include "fgclt/FuncGroupClientConfig.hpp"
#include "fgclt/FuncGroupJob.hpp"
#include "utils/Channel.hpp"
#include "utils/Thread.hpp"
#include "utils/PipcMessageSTM.hpp"
#include <atomic>

namespace exm
{
struct PipcMessageSTM; // forward declaration of struct

///@brief Class to handle incoming responses on client side.
/// Main purpose for creating an additional class is testability.
/// FuncGroupClient class ensures channel and container are initialized before first use.
class FuncGroupClientResponseHandler : public utils::IThread
{
public:
    ///@brief Constructor sets references to channel and container.
    ///@param[in] channel_       The Channel instance to operate on.
    ///@param[in] container      The job container to use.
    FuncGroupClientResponseHandler(utils::PipcChannelSTM& channel_, FuncGroupJob (&container)[fgclt::config::maxNrOfParallelJobs]);

    ///@brief Empty destructor.
    ~FuncGroupClientResponseHandler() = default;

    /// @brief copy constructor not needed
    FuncGroupClientResponseHandler(const FuncGroupClientResponseHandler&) = delete;

    /// @brief copy assignment operator not needed
    FuncGroupClientResponseHandler& operator=(const FuncGroupClientResponseHandler&) = delete;

    // rule of five
    FuncGroupClientResponseHandler(FuncGroupClientResponseHandler&&) = delete;
    FuncGroupClientResponseHandler& operator=(FuncGroupClientResponseHandler&&) = delete;

    ///@brief Main method called within readThread.
    /// Waits in a loop for result messages from the channel, calls handleResponse on reception.
    /// Contains a semi-infinite loop, which stops only on destruction of the object or failure to read a message.
    void routine() override;

    ///@brief Method to return from infinite read loop.
    /// Sets cancelLoop to true.
    void DoShutdown();

private:
    ///@brief Reads and handles a message from the channel.
    /// Reads the basic PipcMessageSTM, tries to find the associated job
    /// If no job is found, it silently discards the message, as this may happen
    /// due to timeouts.
    void HandleResponse();

    ///@brief Handle a get state response.
    /// Handles message depending on content.
    /// Forwards content to job to check if retry is necessary.
    ///@param[in] response  The PipcMessageSTM read from the channel.
    void HandleGetStateResponse(exm::PipcMessageSTM& response);

    ///@brief Handle a set state response.
    /// Notifies original caller.
    ///@param[in] response  The PipcMessageSTM read from the channel.
    void HandleSetStateResponse(exm::PipcMessageSTM& response);

    ///@brief Handle a GetExecutionError response.
    /// Notifies original caller.
    ///@param[in] response  The PipcMessageSTM read from the channel.
    void HandleGetExecutionErrorResponse(exm::PipcMessageSTM& response);

    utils::PipcChannelSTM& channel; ///< The channel to read responses and dispatch follow-on requests.

    FuncGroupJob (&jobContainer)[fgclt::config::maxNrOfParallelJobs]; ///< The job container to find associated jobs.

    std::atomic<bool> cancelLoop; ///< If this is true, the semi-infinite read loop returns.
};

} // namespace exm

#endif // EXM_FUNCGROUPCLIENTRESPONSEHANDLER_HPP_INCLUDED
