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
/// @file   ErrorReporter.hpp
/// @brief  This file holds API, that can be used to publish error information from error hooks.
///         This information can be later collected by monitoring software.
//====================================================================================

#ifndef _ERRORREPORTER_HPP_INCLUDED
#define _ERRORREPORTER_HPP_INCLUDED

#include "utils/AppInstId.hpp"
#include "rep/IApplicationError.hpp"
#include "rep/ICriticalError.hpp"

namespace exm
{
namespace testing
{

using namespace exm::rep;

/// @brief Data package payload identifier
///
/// Package payload is defined as an union, hence we need a way to describe what is transported by this package.
/// This enum holds identifiers for each member of the union (payload).
enum class ErrorReporter_DataType : uint32_t
{
    APP_ERROR,     ///< This package holds Application Error info
    CRITICAL_ERROR ///< This package holds Critical Error info
};

/// @brief Application error identifier
///
/// This enum holds information about all possible application errors
/// Please note that we are not reusing ApplicationError and rolling out our own type.
/// This is done on purpose as we want them to be incompatible (you can't compare them, or assign one to another).
/// We have following reason for this:
/// We want to get compilation (or running) errors ASAP, when somebody update original definition without updating test code.
enum class ErrorReporter_AppError : uint32_t
{
    GENERAL_ERROR,               ///< ApplicationError::GENERAL_ERROR representation
    ENTER_TIMEOUT,               ///< An application didn't start within the given timeout
    EXIT_TIMEOUT,                ///< An application didn't Stop within the given timeout
    UNEXPECTED_TERMINATION,      ///< ApplicationError::UNEXPECTED_TERMINATION representation
    CHANGE_TO_RUNNING_ERROR,     ///< An application didn't change to running state correctly
    CHANGE_TO_TERMINATING_ERROR, ///< An application didn't change to terminating state correctly
    TERMINATE_TIMEOUT_ERROR,     ///< An application didn't terminate due to a timeout handling error
    TERMINATE_ERROR,             ///< An application didn't terminate
    FATAL_ERROR,                 ///< ApplicationError::FATAL_ERROR representation
    ERROR_REPORTER_RESERVED      ///< This value will be used whenever an unrecognized ApplicationError happen
};

/// @brief Critical error identifier
///
/// This enum holds information about all possible critical errors
/// Please note that we are not reusing CriticalError and rolling out our own type.
/// Reasons for doing this are the same as for ErrorReporter_AppError.
enum class ErrorReporter_CriticalError : uint32_t
{
    GENERAL_ERROR,          ///< CriticalError::GENERAL_ERROR representation
    SERVICE_ERROR,          ///< CriticalError::SERVICE_ERROR representation
    OUT_OF_RESOURCE,        ///< CriticalError::OUT_OF_RESOURCE representation
    TIMEOUT,                ///< CriticalError::TIMEOUT representation
    INVALID_ARGUMENT,       ///< CriticalError::INVALID_ARGUMENT representation
    POSIX_ERROR,            ///< CriticalError::POSIX_ERROR representation
    INVALID_STATE,          ///< CriticalError::INVALID_STATE representation
    ERROR_REPORTER_RESERVED ///< This value will be used whenever an unrecognized CriticalError happen
};

/// @brief Error reporter data package type
///
/// This data type will be used to send packages over a communication medium (fifo).
/// Usage of the struct that holds a union, allow us to have a constant size package (despite having different payload).
/// This will simplify code that deals with sending data over communication medium.
/// It will also allow us to not use pointer arithmetics or castings.
struct ErrorReporter_DataPackage
{
    ErrorReporter_DataType type; ///< Payload type identifier

    /// @brief Data package payload
    ///
    /// Each data package can transport information about only one error.
    /// For this reason payload is defined as union.
    /// Please note that this type will not make much sense outside of this structure,
    /// hence avoiding type declaration and giving it a name.
    union
    {
        /// @brief ApplicationError data (payload)
        ///
        /// This structure hold information that will be used to describe application errors.
        /// This type will not make much sense outside of this structure, hence avoiding type declaration.
        /// Please note that IApplicationError defines "const void* const errordata" in it's report method.
        /// This pointer however is not part of this struct.
        /// This is done as there is no information about the size of the data to which this pointer points.
        /// It is virtually impossible for us to deduct, how to pass this data in an automated way.
        /// Moreover, we are using this pointer sparingly in our source code anyway.
        /// For this reasons we will always use nullptr.
        struct
        {
            ErrorReporter_AppError error; ///< Type of the error.
            AppInstId appid;              ///< Application that created this error.
        } appErrorPayload;
        /// @brief CriticalError data (payload)
        ///
        /// This structure hold information that will be used to describe critical errors.
        /// This type will not make much sense outside of this structure, hence avoiding type declaration.
        struct
        {
            ErrorReporter_CriticalError error; ///< Type of the error.
        } criticalErrorPayload;
    };
};

/// @brief Class that can be used to publish errors from error hooks.
///
/// When doing testing it can be useful to check if and action requested from EM
/// resulted in a error and thus was reported to error hook.
/// While error hooks are provided by users (in our case test code), they are running in the
/// execution manager memory space. This means you can't access them easily.
/// To address this situation we provide client server communication mechanism.
/// It will allow you to send information (about what kinds of errors had been raised) from error hooks, to the test code through IPC.
/// This mechanism consist of two parts:
///     - ErrorReporter (server) which will open a named pipe (fifo) and write ErrorReporter_DataPackage's to it (publish the info).
///         - If pipe doesn't exist at that time it will simply do nothing, we will rely on the checks inside test to catch this up.
///     - ErrorMonitor (client) which will create the fifo and read the data from it, then it will invoke error hooks mocks inside the test.
///         - A concious reader will see a slight contradiction here. Namely server can only report if client is active and client is the
///           the entity that creates and control communication channel. This is done purely for practical reasons. Pipes (and fifos) only
///           exist when both ends are open, plus when we close all reading ends the data will be discarded. It's better to only report
///           when client exist (fifo created), than restrict usage of the ErrorReporter class to the static variables (open both ends
///           and let it act as a buffering device). Another option is to use a standard file for communication, but you can't remove data
///           from beginning of the file in a portable way (and only on some file systems). Second alternative will be to have multiple
///           files (one pear each error message) but this will create a lot of synchronization overhead.
///         - Please note that during design pahase, it was proposed to have a 1 to 1 restriction (one server and always one client).
///           This restriction was accepted as at the moment we don't foresee a use case where we have two clients.
/// ErrorReporter will be used in the error hooks code (EM context) and ErrorMonitor will be used directly in the test code.
class ErrorReporter
{
public:
    /// @brief Default constructor for ErrorReporter class.
    ///
    /// This constructor is empty, all the job will be done in the methods. There is nothing to be done here.
    ErrorReporter();

    /// @brief Destructor for ErrorReporter class.
    ///
    /// This destructor is empty, there is nothing to be done here (same as constructor).
    virtual ~ErrorReporter();

    /// @brief Return name of the communication channel.
    ///
    /// Intended user is ErrorMonitor class, so it can obtain name of the communication channel.
    /// Please note that this function is a static member, so name can be obtained without a need of instance creation.
    /// @return This method return path to the communication channel used by reporter.
    static const char* ComChannelName();

    /// @brief Function that sends application errors to ErrorMonitor
    ///
    /// @param[in] errortype error that should be reported (see IApplicationError::ApplicationError for more info).
    /// @param[in] appid ID of the application that caused problem (see AppInstId for more info).
    /// @param[in] errordata some debug data (see IApplicationError calss for more info)
    /// @param[out] N.A.
    /// @return N.A.
    ///     We are already in error handling, if we can't send info to the monitor the test logic should discover this
    ///     (i.e. test should fail if error was expected but not transmitted)
    void ReportAppError(IApplicationError::ApplicationError errortype, AppInstId appid, const void* const errordata);

    /// @brief Function that sends critical errors to ErrorMonitor
    ///
    /// @param[in] errortype error that should be reported (see ICriticalError::CriticalError for more info).
    /// @param[out] N.A.
    /// @return N.A.
    ///     We are already in error handling, if we can't send info to the monitor the test logic should discover this
    ///     (i.e. test should fail if error was expected but not transmitted)
    void ReportCriticalError(ICriticalError::CriticalError errortype);

private:
    /// variable that holds path to the communication channel
    static const char* fifo;

    /// @brief This function will print test fail message.
    ///
    /// During review process it has been requested, that this class shall be more verbose
    /// (especially in error situations when not much else can be done).
    /// We will use this class (thus print to the console) when there is no other way of reporting errors.
    /// @param[in] errmsg message that should be printed.
    void PrintTestFailedMessage(const char* errmsg);
};

} // namespace testing
} // namespace exm

#endif // _ERRORREPORTER_HPP_INCLUDED
