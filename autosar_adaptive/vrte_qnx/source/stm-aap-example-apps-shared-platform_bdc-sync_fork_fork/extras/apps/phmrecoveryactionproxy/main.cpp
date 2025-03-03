//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      main.cpp
/// @brief
/// @copyright Robert Bosch GmbH 2022-2024
/// @author    VRTE StM Team
//=============================================================================

#include "app.hpp"
#include "aracomutils.hpp"
#include "stringutils.hpp"

#include "xaap/vrte/saf/recovery/supervision/recoveryaction_proxy.h"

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

    const auto instance_specifier =
        ara::core::InstanceSpecifier::Create("phmrecoveryactionproxy_exe/phmrecoveryactionproxy_rootswc/rSP_Port_COM");
    if (!instance_specifier)
    {
        LOG_ERROR() << "Could not create instance specifier: " << instance_specifier.Error().Message();
        return EXIT_FAILURE;
    }

    using proxy_t = xaap::vrte::saf::recovery::supervision::proxy::RecoveryActionProxy;
    LOG_INFO() << "ConnectSync<xaap::vrte::saf::recovery::supervision::proxy::RecoveryActionProxy>("
               << quote(instance_specifier.Value().ToString().data()) << ")";
    auto proxy = ConnectSync_WithRetries<proxy_t>(*instance_specifier);

    xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo errorInfo;
    errorInfo.failedProcessExecutionError = 0U;
    if (argc > 2)
    {
        errorInfo.failedProcessExecutionError = static_cast<uint32_t>(std::atoi(argv[2]));
    }

    // supervisiontype is currently ignored
    errorInfo.failedSupervisionType = 0U;

    std::string fgName{argv[1]};
    errorInfo.failedfunctionGroupMetaModelIdentifier.fill(0);
    std::copy(fgName.begin(), fgName.end(), errorInfo.failedfunctionGroupMetaModelIdentifier.data());

    // send the error
    LOG_INFO() << "Calling RecoveryHandlerWrapper("
               << "failedProcessExecutionError=" << errorInfo.failedProcessExecutionError << ", "
               << "failedSupervisionType=" << errorInfo.failedSupervisionType << ", "
               << "failedfunctionGroupMetaModelIdentifier = " << fgName << ")";
    auto future = proxy->RecoveryHandlerWrapper(errorInfo);
    if (!future.valid())
    {
        LOG_ERROR() << "Invalid future response";
        return EXIT_FAILURE;
    }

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
