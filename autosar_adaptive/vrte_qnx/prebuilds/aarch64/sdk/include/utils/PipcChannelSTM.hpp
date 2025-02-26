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

/// @file      PipcChannelSTM.hpp
/// @brief     PIPC Channel STM Header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Denis Gurita

#ifndef UTILS_PIPCCHANNEL_STM_HPP_INCLUDED
#define UTILS_PIPCCHANNEL_STM_HPP_INCLUDED

#include "utils/PipcMessageSTM.hpp"
#include "pipc_sa/pimp/Socket.hpp"
#include <utils/StdReturnType.hpp>
#include <condition_variable>

namespace exm
{
namespace utils
{
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: This value is used subsequently.
constexpr unsigned long PIPCSTM_MAXPAYLOAD = 2232UL; // pipc_sa::Socket max payload size
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: This value is used subsequently.
constexpr unsigned long PIPCSTM_QUEUE_SIZE = 128UL; // pipc_sa::Socket queue size

/// @class    PipcChannelSTM
/// @brief    PIPC Channel STM class based on sockets
class PipcChannelSTM
{
public:
    /// @brief Default Constructor
    PipcChannelSTM();

    /// @brief Destructor
    ~PipcChannelSTM() = default;

    /// @brief copy constructor not needed
    PipcChannelSTM(const PipcChannelSTM&) = delete;

    /// @brief move constructor not needed
    PipcChannelSTM(PipcChannelSTM&&) = delete;

    /// @brief Copy assignment operator
    PipcChannelSTM& operator=(const PipcChannelSTM& other) = delete;

    /// @brief  constructor not needed
    PipcChannelSTM& operator=(PipcChannelSTM&&) = delete;

    /// @brief Initialize PipcChannelSTM class with a mandatory server.
    /// @param[in]   nameSocketCreate    Name for the socket
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType Init(const char* nameSocketCreate);

    /// @brief Connects client socket to existing server.
    /// @param[in]   nameSocketConnect    Name for the socket
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType Connect(const char* nameSocketConnect);

    /// @brief Write data to the pipe
    /// @param[in]   message    Message to be transferred
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  INSUFFICIENT_RESOURCES   Error occurred
    StdReturnType SendMessage(const PipcMessageSTM& message);

    /// @brief This call shall give an overview, if an overflow happened. After each polling, this flag is set to false.
    /// @retval true    if there has been an overflow since the last time information was retrieved from the queue
    /// @retval false   no overflow
    bool QueuedMessagesOverflow();

    /// @brief   This call shall give an overview if any changes occured since the last time the data has been read
    /// @return  bool
    /// @retval  true       New changes have been sent
    /// @retval  false      No new changes have been sent
    bool AnyMessageChanged() noexcept;

    /// @brief Read data from the pipe.
    /// Use WaitForNewData to check for new data beforehand.
    /// @param[out]   message    Message to be read
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType ReadNextMessage(PipcMessageSTM& message);

    /// @brief Waits until data to read becomes available.
    /// @param[in] timeInMs     Time to wait in ms.
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    /// @retval  TIMEOUT         Wait timed out, no new data.
    StdReturnType WaitForNewData(const uint32_t timeInMs);

    /// @brief Send a notification to the sockets
    void WakeUp();

    /// @brief Close the sockets
    void Close();

    /// @brief Waits until data to read becomes available.
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    void WaitForNewData();

private:
    /// @brief socket for the client
    pipc_sa::pimp::Socket<PIPCSTM_MAXPAYLOAD, PIPCSTM_QUEUE_SIZE, true> socket;
    std::mutex mutex;
    std::condition_variable condition;
};

} /* namespace utils */
} /* namespace exm */

#endif
