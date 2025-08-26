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

/// @file        Reporter.hpp
/// @brief       handle ExM internal errors
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author

#ifndef DELIVERABLES_SRC_REP_INC_REP_REPORTER_HPP_
#define DELIVERABLES_SRC_REP_INC_REP_REPORTER_HPP_

#include "IApplicationError.hpp"
#include "ICriticalError.hpp"
#include "prd_base/IExecInstanceStaticDataAccessor.hpp"
#include "utils/IMutex.hpp"

namespace exm
{
namespace rep
{

/// @class    Reporter
/// @brief    handle critical error and application error
 /* RULECHECKER_comment(1, 1, check_multiple_non_interface_bases, "WI 48449 - The class from which it is inherited is not recognized as an interface class.", false) */
class Reporter : public IApplicationError, public ICriticalError
{
public:
    /// @brief      constructor
    /// @param stat interface to MFE
    /// @param fdslock_ reference to FDS lock
    Reporter(prd::IExecInstanceStaticDataAccessor& stat, utils::IMutex& fdslock_);

    /// @brief      destructor
    ~Reporter() override = default; // Not covered: Only the deleting destructor is not covered. We don't use the heap.

    /// @brief No copy constructor needed.
    Reporter(const Reporter&) = delete;

    /// @brief No copy assignment operator needed.
    Reporter& operator=(const Reporter&) = delete;

    /// @brief      report application error
    ///     - This is used to report application specific errors
    ///     - This error is invoked when ExM faces any errors while handling an application instance
    ///     - examples of application errors:
    ///          - error while starting an application instance
    ///          - error while setting dependency to an application instance
    /// @param      errortype = type of application error. e.g. UNEXPECTED_TERMINATION
    /// @param      appid = application id internally maintained by ExM for each application instance
    /// @param      errordata = data relevant for the error. The actual content depend upon the error being reported. Below are some
    /// examples:
    ///                  - for UNEXPECTED_TERMINATION, errordata will be a pointer to siginfo_t structure
    virtual void report(const ApplicationError errortype, const AppInstId appid, const void* const errordata) override;

    /// @brief      report critical error
    ///     - This is used to report generic errors which are not linked to an application
    ///     - some examples are:
    ///          - Invalid parameters passed to a function
    ///          - system call returned an error value
    /// @param      errortype = type of critical error
    virtual void report(const CriticalError errortype) override;

private:
    prd::IExecInstanceStaticDataAccessor& istatDataAccessor; ///< @brief interface to MFE
    utils::IMutex& fdsLock;                                  ///< @brief reference to file descriptor server lock variable
};

} // namespace rep
} // namespace exm

#endif
