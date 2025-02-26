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
/// @file   ErrorMonitor.hpp
/// @brief  This file holds API that collects information published from error hooks and translates this
///         to mock calls. This way we can set expectation on mock calls that are invoked in different process.
//====================================================================================

#ifndef _ERRORMONITOR_HPP_INCLUDED
#define _ERRORMONITOR_HPP_INCLUDED

#include <pthread.h>
#include "utils/Expectations.hpp"
#include "mocks/Mock_IApplicationError.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "ErrorReporter.hpp"

namespace exm
{
namespace testing
{

/// @brief Class that can be used to monitor errors published from error hooks.
///
/// For explanation why this class exist and what role it performs please see ErrorReporter class documentation.
/// In short: this class will perform those things:
///     * create monitoring thread
///     * then inside monitoring thread:
///         * create communication channel (fifo)
///             * if one is already created it will do nothing as per "1 to 1" agreed restriction
///             * so essentially only a single instance of the class is the working one at a given point in time
///         * start listening to the ErrorReporter communication
///         * translate reports to the mock calls
///         * close and unlink fifo when destructor signals it's time to terminate
/// This implementation is not aiming to be perfect, but just good enough for testing.
/// This means whenever something bad happened we will default to not report the communication,
/// so test can fail if it expects an error to be raised.
/// Please note that there is one problem here, if there is no errors expected and at the same time communication
/// fails, this will not be discovered by the current solution. This isn't covered by requirements gathered in PJIF-16117.
/// Future improvements to address this may however hinder the user experience, as fix will involve
/// a established and verified communication channel. Moreover a verification of intended transmission would need
/// to happen before the closure of the transmission.
/// Please note that it's expected that possible race condition would create result fluctuation in Jenkins runs,
/// thus this will be noticed in long run.
/// One thing to note: we will use utils::Expectations class to ensure, that monitoring thread has enough CPU time
/// to perform it's job. This will essentially put synchronization points, where main thread will go to sleep and
/// monitoring thread will start working.
class ErrorMonitor
{
public:
    /// @brief Default constructor for ErrorMonitor class.
    ///
    /// This constructor will create a thread that will handle listening and will pass mock references to it.
    /// @param[in] appErrorMock reference to a object that shall be used for application errors reporting.
    /// @param[in] criticalErrorMock reference to a object that shall be used for critical errors reporting.
    ErrorMonitor(Mock_IApplicationError& appErrorMock, Mock_ICriticalError& criticalErrorMock);

    /// @brief Destructor for ErrorMonitor class.
    ///
    /// This destructor will signal the thread to finish listening and will wait for it to finish.
    virtual ~ErrorMonitor();

    /// @brief Tell the monitor how many calls you expect to happen.
    ///
    /// This is a very simple function, that just pass this info to the underlying utils::Expectations object.
    /// @param amount Number of calls that you expected to monitor.
    /// @return OK if success
    StdReturnType IncrementExpectationsBy(const uint32_t amount);

    /// @brief Lets wait for monitor to collect the errors.
    ///
    /// We need to give monitoring thread some CPU time, so it's can read out errors from communication channel.
    /// This is a very simple function, that just call the underlying utils::Expectations object.
    /// @param ms_relative_timeout Relative timeout value for waiting for the expectation in milliseconds.
    /// @return OK if success, TIMEOUT if the timeout value overruns. Any other value is a fatal error.
    StdReturnType StartWaiting(const uint32_t ms_relative_timeout);

private:
    /// zombie flag that marks if object was fully created
    bool working_object;

    /// identifier of our monitoring thread
    pthread_t monitoringThread;

    /// @brief Structure that defines data used by the monitoring thread
    ///
    /// This structure holds the information on which mock objects, error reporting should be invoked.
    /// It also holds a flag used by destructor to terminate the thread.
    struct ThreadData
    {
        Mock_IApplicationError& appErrorMock;   ///< reference to a object used to raise application errors
        Mock_ICriticalError& criticalErrorMock; ///< reference to a object used to raise critical errors
        volatile bool terminateFlag;            ///< flag to signal when thread should terminate
        utils::Expectations expectation;        ///< object used for synchronization between monitoring thread and main thread
        /// @brief Constructor to solve reference initialization problem
        ///
        /// @param[in] appErrMock reference to a object that shall be used for application errors reporting.
        /// @param[in] criticalErrMock reference to a object that shall be used for critical errors reporting.
        ThreadData(Mock_IApplicationError& appErrMock, Mock_ICriticalError& criticalErrMock)
                : appErrorMock(appErrMock), criticalErrorMock(criticalErrMock), terminateFlag(false)
        {
        }
    };

    /// instance of the data passed to the monitoring thread
    ThreadData threadData;

    /// @brief start_routine used by pthread_create function
    ///
    /// @param[in] data Data passed to the thread, please see pthread documentation for more info.
    /// @return N.A. This function will always return nullptr
    /// This function represents the body of the monitoring thread and implements most of it's logic.
    /// See ErrorMonitor class description for more information
    /// Please note that this function is declared as static, so it's not getting the "this" pointer,
    /// thus fits the C API provided by POSIX threads.
    /// Another solution will be to declare this function outside of the class, but in author opinion
    /// this function belongs to this class.
    static void* MonitoringThread(void* data);

    /// @brief This routine will unpack application error package and translate it to the proper error call
    ///
    /// @param[in] dataPackage Error package read out from communication channel.
    /// @param[in] threadData Variables used by monitoring thread to perform it's job.
    /// @return N.A.
    /// Please note that this function is declared static as is intended to be called from monitoring thread.
    static void ProcessAppErrorPackage(ErrorReporter_DataPackage& dataPackage, ThreadData& threadData);

    /// @brief This routine will unpack critical error package and translate it to the proper error call
    ///
    /// @param[in] dataPackage Error package read out from communication channel.
    /// @param[in] threadData Variables used by monitoring thread to perform it's job.
    /// @return N.A.
    /// Please note that this function is declared static as is intended to be called from monitoring thread.
    static void ProcessCriticalErrorPackage(ErrorReporter_DataPackage& dataPackage, ThreadData& threadData);
};

} // namespace testing
} // namespace exm

#endif // _ERRORMONITOR_HPP_INCLUDED
