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
/// @file      ExecutionManagerBase.hpp
/// @brief     Declaration/Definition of ExecutionManagerBase
/// @author    Bastian Baetz
//====================================================================================

#ifndef EXECUTIONMANAGERBASE_HPP_INCLUDED
#define EXECUTIONMANAGERBASE_HPP_INCLUDED

#include "utils/StdReturnType.hpp"
#include "utils/Types.hpp"
#include "utils/String.hpp"
#include "utils/ITimeoutServer.hpp"
#include "utils/PrimaryConfig.hpp"
#include "prd/ProcessDriver.hpp"
#include "rep/Reporter.hpp"
#include "mfe/ManifestFrontEnd.hpp"
#include "apl/ApplicationLauncher.hpp"
#include "apw/ApplicationWorker.hpp"
#include "fds/FileDescriptorServer.hpp"
#include "ldr/ILoaderControl.hpp"
#include "cfgldr/IConfigLoaderDriver.hpp"
#include "utils/Thread.hpp"
#include "ISesReporter.hpp"
#include "SesReporter.hpp"

namespace exm
{
namespace em
{

/// @brief Max size of an opt string
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] This value is used subsequently.
static constexpr uint32_t OPT_STR_MAX_SIZE = 100U;

/// @brief Contains an opt string
using OptString = utils::String<OPT_STR_MAX_SIZE>;

/// @brief Class to start basic Execution Manager components
///
/// Instantiates all basic sub-components of ExM and calls the start and/or init routines of them.
/// It does set up everything that is necessary to handle process startup, monitoring and shutdown,
/// but does not work standalone, as the input which processes to start is missing.
/// The specialisation sub-class is called to extend the basic functionality after
/// all basic subcomponents are started.
class ExecutionManagerBase : public utils::IThread
{
public:
    /// @brief Constructor
    /// @param[in]  timeoutServer Reference to TimeoutServer object
    explicit ExecutionManagerBase(utils::ITimeoutServer& timeoutServer);

    /// @brief Destructor
    virtual ~ExecutionManagerBase() = default;

    /// @brief No copy constructor needed.
    ExecutionManagerBase(const ExecutionManagerBase&) = delete;

    /// @brief No copy assignment operator needed.
    ExecutionManagerBase& operator=(const ExecutionManagerBase&) = delete;

    // rule of five
    ExecutionManagerBase(ExecutionManagerBase&&) = delete;
    ExecutionManagerBase& operator=(ExecutionManagerBase&&) = delete;

    /// @brief Starts the components of Execution Manager.
    /// @param[in]  ldrctrl    Loader Control object, comes from an external library "plugin".
    /// @return OK: success, GENERAL_ERROR : some error occurred.
    StdReturnType start(ldr::ILoaderControl& ldrctrl);

    /// @brief routines the components of Execution Manager.
    /// @return void
    void routine();

    /// @brief Cancels the components of Execution Manager.
    /// @return void
    void cancel();

    /// @brief Joins the components of Execution Manager.
    /// @return void
    void join();

    /// @brief Performs cleanup actions on the components of Execution Manager, which needs to be done before call to dtor.
    /// @return void
    void preCleanup();

    /// @brief Main routine to parse process arguments.
    /// This method calls #ParseMoreArguments of the subclass to allow subclasses
    /// to extract additional arguments.
    /// If something fails or -h is given, #helpMessageBase and a subclass
    /// extension taken from #GetSubclassHelpMessage is printed to the screen
    /// (via printf).
    /// @param[in] argc Number of arguments given.
    /// @param[in] argv Argument array.
    /// @return OK if all arguments where successfully parsed, INVALID_ARGUMENTS else.
    StdReturnType ParseArguments(const Integer argc, char* const argv[]);

    /// @brief ILogStaticDataAccessor getter interface.
    /// @return mfe object
    log::ILogStaticDataAccessor& getILogStaticDataAccessor()
    {
        log::Log(Severity::CT_DEBUG, "ExecutionManagerBase::getILogStaticDataAccessor successfully executed");
        return mfeObject;
    }

    /// @brief getIFuncGroupUniqueIdTranslator getter interface.
    /// @return mfe object
    fga::IFuncGroupUniqueIdTranslator& getIFuncGroupUniqueIdTranslator()
    {
        log::Log(Severity::CT_DEBUG, "ExecutionManagerBase::getIFuncGroupUniqueIdTranslator successfully executed");
        return mfeObject;
    }

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This value is used subsequently.
    static constexpr uint32_t EXMD_MAXTIMEOUTS =
            exm::utils::PROCESS_MAX + 1U;               ///< @brief Maximum number of timeouts. + 1 is for internal purpose
    static constexpr uint32_t POLLING_TIME = 60000U;    ///< @brief Polling time is required. It can be a huge value, as it is not used for
                                                        ///< cancellation. Here we choose 1 minute.

    static constexpr uint16_t SIGNALPOLLING_TIME = 10U; ///< @brief Polling time for termination signal(ms)

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: This value is used subsequently.
    static constexpr uint16_t SIGNAL_REG_MAX = 10U; ///< @brief Number of signal types when sigaction() is registered

protected:
    /// @brief Method to start any additional user extensions.
    /// This method shall start all additional components for a specific extension.
    /// It shall not block.
    /// @return OK on succuess, any error code on failure. Failure will cancel the EM.
    virtual StdReturnType StartEMUserMode() = 0;

    /// @brief Cancel any user mode threads.
    /// Shall stop all looping threads.
    /// @return OK on success, any error code on failure.
    virtual StdReturnType CancelEMUserMode() = 0;

    /// @brief Join any user mode threads.
    /// Shall join all user mode threads.
    /// @return OK on success, any error code on failure.
    virtual StdReturnType JoinEMUserMode() = 0;

    /// @brief Extend the option string from the subclass
    /// @param[in] string  The array to put additional short opts.
    /// @param[in] maxSize Maximum size of the array for error checking.
    /// @return OK on success, an error code on failure.
    virtual StdReturnType ExtendOptString(OptString& opt_string) = 0;

    /// @brief Extension to base class argument passing
    /// @param[in] selection The argument identified by getopt.
    /// @param[in] argc Number of arguments given.
    /// @param[in] argv Argument array.
    /// @return OK if all arguments where successfully parsed, INVALID_ARGUMENTS else.
    virtual StdReturnType ParseMoreArguments(const Integer selection) = 0;

    /// @subclass extension for help message printed on the screen.
    /// @return A string pointer if needed, nullptr else.
    virtual const char* GetSubclassHelpMessage() = 0;

    /// @brief Retrieves the scheduling policy and priority of the exmd provided by the configuration via the LDR component and sets these
    /// @param[in]  ldrctrl    Loader Control object, comes from an external library "plugin".
    /// @return OK if no errors occur, FATAL_ERROR else.
    static StdReturnType em_scheduling(ldr::ILoaderControl& ldrctrl);

    /// @brief Rewrite flags for signal handlers.
    /// @return void
    static void SignalHandler(int signal);

    /// @brief Create a signal monitoring thread.
    /// @return OK on succuess, any error code on failure.
    StdReturnType SetTerminateBehavior();

    /// @brief Signal handler registration.
    /// @return OK on succuess, any error code on failure.
    StdReturnType RegisterSignalHandlers();

    utils::ITimeoutServer& toutserver;   ///< @brief Interface to get new timeout objects.
    fds::FileDescriptorServer fdsObject; ///< @brief FileDescriptor object
    mfe::ManifestFrontEnd mfeObject;     ///< @brief ManifestFrontEnd object
    rep::Reporter repObject;             ///< @brief Reporter object
    prd::ProcessDriver prdObject;        ///< @brief ProcessDriver object
    apl::ApplicationLauncher aplObject;  ///< @brief ApplicationLauncher object
    apw::ApplicationWorker apwObject;    ///< @brief ApplicationWorker object
    utils::Thread signalThread;          ///< @brief Thread object for signal monitoring
    ses::SesReporter sesrepObject;       ///< @brief SesReporter object

    static const char* helpMessage; ///< @brief Help message to be printed on the screen.
    bool cancelFlag;                ///< @brief Flag if the signal monitoring thread was canceled
    cfgldr::EmProcessConfig emProcessConfig;  ///< @brief Configuration for exmd

};

} // namespace em
} // namespace exm

#endif // EXECUTIONMANAGERBASE_HPP_INCLUDED
