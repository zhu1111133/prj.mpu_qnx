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

/// @file      AplAccessor.hpp
/// @brief     Accessor of the application launcher
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Arnaud Riess

#ifndef _APLACCESSOR_HPP_INCLUDED
#define _APLACCESSOR_HPP_INCLUDED

// interfaces
#include "apl/IAppInstPropertiesAccessor.hpp"
#include "apl/IExecutor.hpp"
#include "rep/IApplicationError.hpp"
#include "rep/ICriticalError.hpp"
#include "utils/ITimeoutServer.hpp"

// classes
#include "apl/ApplicationInstance.hpp"
#include "apl/Operation.hpp"
#include "utils/IAppContainer.hpp"

// configuration
#include "apl/ApplicationLauncherConfig.hpp"

namespace exm
{
namespace apl
{
class ApplicationLauncher;

/// @brief Internal accessor class that permits the sub-elements of the ApplicationLauncher to access the used interfaces.
class AplAccessor
{
public:
    /// @brief Constructor
    /// @param[in] apl_                Reference to the an object that provides ApplicationLauncher.
    /// @param[in] propertiesAccessor_ Reference to the an object that provides IAppInstPropertiesAccessor.
    /// @param[in] executor_           Reference to the an object that provides IExecutor.
    /// @param[in] criticalError_      Reference to the an object that provides rep::ICriticalError.
    /// @param[in] appError_           Reference to the an object that provides rep::IApplicationError.
    /// @param[in] timeoutServer_      Reference to the an object that provides utils::ITimeoutServer.
    /* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
    AplAccessor(
            ApplicationLauncher& apl_,
            IAppInstPropertiesAccessor& propertiesAccessor_,
            IExecutor& executor_,
            rep::ICriticalError& criticalError_,
            rep::IApplicationError& appError_,
            utils::ITimeoutServer& timeoutServer_,
            utils::IAppContainer<ApplicationInstance>& appContainer_,
            utils::IAppContainer<Operation>& opContainer_)
            : apl(apl_), // Warning: Do not use apl reference in ctor as it is partially uninitialised.
              propertiesAccessor(propertiesAccessor_),
              executor(executor_),
              criticalError(criticalError_),
              appError(appError_),
              timeoutServer(timeoutServer_),
              appContainer(appContainer_),
              opContainer(opContainer_)
    {
    }

    /// @brief Destructor
    ~AplAccessor() = default;

    /// @brief No copy constructor needed.
    AplAccessor(const AplAccessor&) = delete;

    /// @brief No copy assignment operator needed.
    AplAccessor& operator=(const AplAccessor&) = delete;

    // rule of five
    AplAccessor(AplAccessor&&) = delete;
    AplAccessor& operator=(AplAccessor&&) = delete;

    ApplicationLauncher& apl;                                ///< The ApplicationLauncher that is in use.
    IAppInstPropertiesAccessor& propertiesAccessor;          ///< Accessor for Process Manifest.
    IExecutor& executor;                                     ///< Interface to the EXE component.
    rep::ICriticalError& criticalError;                      ///< Interface to the critical error reporting.
    rep::IApplicationError& appError;                        ///< Interface to the app error reporting.
    utils::ITimeoutServer& timeoutServer;                    ///< Interface to get new timeout objects.
    utils::IAppContainer<ApplicationInstance>& appContainer; ///< Interface to the application instance container.
    utils::IAppContainer<Operation>& opContainer;            ///< Interface to the operation container.
};
} /* namespace apl */
} /* namespace exm */

#endif
