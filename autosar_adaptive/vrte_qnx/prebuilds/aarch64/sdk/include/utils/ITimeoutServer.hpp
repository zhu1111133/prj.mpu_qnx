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

/// @file      ITimeoutServer.hpp
/// @brief     Timeout server Interface
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#ifndef UTILS_ITIMEOUTSERVER_HPP_INCLUDED
#define UTILS_ITIMEOUTSERVER_HPP_INCLUDED

#include "utils/ITimeout.hpp"
#include "ISesReporter.hpp"

namespace exm
{
namespace utils
{

/// @class   ITimeoutServer
/// @brief   Interface to Time monitoring Sever

class ITimeoutServer
{
public:
    /// @brief Destructor
    virtual ~ITimeoutServer() = default; // Not covered: Deleting destructors of pure virtual base classes
                                         // can not be called.

    /// @brief Get a new ITimeout object.
    /// @param[out] timeOut ITimeout object. This object is recycable.
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetNew(ITimeout*& timeOut) = 0;

    /// @brief Start the server.
    /// From here on, it can return new timeout objects and monitor timeouts.
    /// @param[in] Pollingtime.If not specified, no update.
    /// @param[in] An object pointer of the SesReporter class. If not specified, nullptr.
    /// @return OK on success, GENERAL_ERROR if already started or thread creation failed.
    virtual StdReturnType Start(uint32_t pollingTime_ = 0U, exm::ses::ISesReporter* sesReporter_ = nullptr) = 0;

    virtual StdReturnType Join() = 0;
    virtual StdReturnType cancel() = 0;

}; /* class ITimeoutServer */
} /* namespace utils */
} /* namespace exm */
#endif
