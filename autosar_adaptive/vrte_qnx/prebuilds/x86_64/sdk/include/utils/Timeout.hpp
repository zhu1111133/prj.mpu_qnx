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

/// @file      Timeout.hpp
/// @brief     Timeout class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#ifndef UTILS_TIMEOUT_HPP_INCLUDED
#define UTILS_TIMEOUT_HPP_INCLUDED

#include "utils/ITimeout.hpp"
#include "utils/ITimeoutNotificator.hpp"
#include "utils/Mutex.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/Time.hpp"

namespace exm
{
namespace utils
{

/// @brief Internal interface to control the timeout server.
/// Allows timeout elements to safely interrupt the parent server class
/// when new actions come in.
class ITimeoutServices
{
public:
    /// @brief Destructor
    virtual ~ITimeoutServices() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    /// @brief Locks the server so state changes in a Timeout object can be done safely.
    /// @return OK on success, an error code on failure.
    virtual StdReturnType Lock() = 0;

    /// @brief Unlocks the server after a state change in a Timeout object are done.
    /// @return OK on success, an error code on failure.
    virtual StdReturnType Unlock() = 0;

    /// @brief Interrupt the server, so it processes new inputs again.
    /// @return OK on success, an error code on failure.
    virtual StdReturnType InterruptServer() = 0;
};

/// @brief Interface to allow initializing and checking individual Timout objects from the server
/// side.
class ITimeoutController
{
public:
    /// @brief Destructor
    virtual ~ITimeoutController() = default; // Not covered: Only the deleting destructor is not covered. We don't use the heap.

    /// @brief Constructor
    ITimeoutController() = default;

    /// @brief Interface to initialize individual timeout objects.
    /// @param[in] services_ A reference to the TimeoutServer.
    virtual void init(ITimeoutServices& services_) = 0;

    /// @brief Allow a timeout object if it needs to fire and if is the current minimum.
    ///
    /// @param[in] now The time at which this request is issued.
    /// @param[inout] min_abs_time Inout value to accumulate the minimum remaining value over all
    /// timeout objects.
    /// @return OK in all cases but fatal errors.
    virtual StdReturnType Check(const Time& now, Time& min_abs_time) = 0;
};

/// @brief Realizes the timeout functionality
 /* RULECHECKER_comment(1, 1, check_multiple_non_interface_bases, "WI 48449 - The class from which it is inherited is not recognized as an interface class.", false) */
class Timeout : public utils::ITimeout, public utils::ITimeoutController
{
public:
    /// @brief Constructor
    Timeout();

    /// @brief Destructor
    ~Timeout() override;

    /// @brief prevent copy construction
    /// @private
    Timeout(const Timeout&) = delete;

    /// @brief prevent copy assignment
    /// @private
    Timeout& operator=(const Timeout&) = delete;

    /// @brief Start a timeout
    /// @warning Do not pass a notification object with a shorter lifetime or at least make sure
    /// that 'Timeout' objects are not used anymore
    /// @param[in]  timeoutMs              Timeout in ms
    /// @param[in]  notification_          Timout notificator
    /// @param[in]  userData_              Pointer to userdata that will be passed to the
    /// notificator if the timeout fires.
    ///
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  FATAL_ERROR     An unexpected error occurred.
    /// @retval  GENERAL_ERROR   Not possible to start this timeout object, because it is already
    /// started.
    StdReturnType Start(uint32_t const timeoutMs, ITimeoutNotificator& notification_, void* const userData_) override;

    /// Cancel a timeout
    ///
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  FATAL_ERROR     An unexpected error occurred.
    /// @retval  GENERAL_ERROR   Not possible to cancel this timeout object, because it is already
    /// cancelled.
    StdReturnType Cancel() override;

private:
    ITimeoutServices* services;        ///< Pointer to a server object for locking and unlocking.
    ITimeoutNotificator* notification; ///< Pointer to the object which is informed in case of a timeout.
    void* userData;                    ///< Pointer to some user data which is passed in the notification call.
    Time target_time;                  ///< The absolute time at which the timeout shall fire.
    bool inUse;                        ///< Flag to check if object is in use.

    /// @brief See interface description.
    /// @param services_ init value of timeout services
    void init(ITimeoutServices& services_) override;

    /// @brief See interface description.
    /// @param now current time
    /// @param min_abs_time absolute time for timeout
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  FATAL_ERROR     An unexpected error occurred.
    StdReturnType Check(const Time& now, Time& min_abs_time) override;
};
/* class Timeout */

} /* namespace utils */
} /* namespace exm */
#endif
