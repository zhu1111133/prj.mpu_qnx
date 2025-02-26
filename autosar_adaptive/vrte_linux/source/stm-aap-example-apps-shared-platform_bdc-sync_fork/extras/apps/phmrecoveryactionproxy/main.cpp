//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      main.cpp
/// @brief
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//=============================================================================

#include "app.hpp"
#include "aracomutils.hpp"

#include "bosch/vrte/saf/recovery/supervision/recoveryaction_proxy.h"

#include <cstdlib>  // EXIT_FAILURE, std::atoi

static constexpr char c_AppName[]       = "/ara-phmapp";
static constexpr char c_aralogContext[] = "PHMR";

/// @brief main function
///
/// @param[in]:  argc : number of arguments
/// @param[in]:  argv[0] : name of application
/// @param[in]:  argv[1] : function group (string) to send message to
/// @param[in]:  argv[2] : ExecutionError number (int). This is optional.
/// @returns: 0 -> success, EXIT_FAILURE -> failure
int main(int argc, const char** argv)
{
    if (argc < 2)
    {
        std::cout << "Usage : " << argv[0] << " <FGshort_name> [errno]\n";
        return EXIT_FAILURE;
    }

    CApp app(c_AppName, c_aralogContext);
    if (!app.init())
    {
        return EXIT_FAILURE;
    }

    auto instance_specifier = ara::core::InstanceSpecifier::Create(
        "rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_phm/pSP_Port");
    if (!instance_specifier)
    {
        LOG_ERROR() << "Could not create instance specifier: " << instance_specifier.Error().Message();
        return EXIT_FAILURE;
    }
    ara::com::InstanceIdentifier instance_identifier(instance_specifier.Value().ToString());

    using proxy_t = bosch::vrte::saf::recovery::supervision::proxy::RecoveryActionProxy;
    LOG_INFO() << "ConnectSync<bosch::vrte::saf::recovery::supervision::proxy::RecoveryActionProxy>("
               << quote(instance_specifier.Value().ToString().data()) << ")";
    auto proxy = ConnectSync<proxy_t>(instance_identifier);

    bosch::vrte::saf::recovery::supervision::SupervisionErrorInfo errorInfo;
    errorInfo.failedProcessExecutionError = 0U;
    if (argc > 2)
    {
        errorInfo.failedProcessExecutionError = static_cast<uint32_t>(std::atoi(argv[2]));
    }

    // supervisiontype is currently ignored
    errorInfo.failedSupervisionType                = 0U;
    errorInfo.failedfunctionGroupInstanceSpecifier = argv[1];

    // send the error
    LOG_INFO() << "Calling RecoveryHandlerWrapper("
               << "failedProcessExecutionError=" << errorInfo.failedProcessExecutionError << ", "
               << "failedSupervisionType=" << errorInfo.failedSupervisionType << ", "
               << "failedfunctionGroupInstanceSpecifier = " << errorInfo.failedfunctionGroupInstanceSpecifier << ")";
    auto future = proxy->RecoveryHandlerWrapper(errorInfo);
    future.wait();

    auto result = future.GetResult();

    if (result.HasValue())
    {
        if (result.Value().isSuccess)
        {
            LOG_INFO() << "Calling RecoveryHandlerWrapper was successfull";
        }
        else
        {
            LOG_ERROR() << "Calling RecoveryHandlerWrapper failed";
        }
    }
    else
    {
        LOG_ERROR() << "Calling RecoveryHandlerWrapper failed (error: " << result.Error().Value() << ")";
    }

    return app.deinit();
}
