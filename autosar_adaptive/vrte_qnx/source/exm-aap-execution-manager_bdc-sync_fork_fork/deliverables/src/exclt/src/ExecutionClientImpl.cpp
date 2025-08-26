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

/// @file      ExecutionClientImpl.cpp
/// @brief     ExecutionClientImplementation Class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Jyothi Kuntegowda

#include "exclt/ExecutionClientImpl.hpp"
#include "utils/c/stdio.hpp"  //wrapper to prevent direct inclusion of libc headers
#include "utils/c/stdlib.hpp" //wrapper to prevent direct inclusion of libc headers
#include <unistd.h>

namespace exm
{
namespace exclt
{
ExecutionClientImpl::ExecutionClientImpl() noexcept : envVar(-1), pipcc{}
{
    const char* const ExecutionClientEnv = getenv(::exm::utils::EXE_CLIENT_ENV_VAR);

    if (nullptr != ExecutionClientEnv)
    {
        const char* const format = "%d";
        if (sscanf(ExecutionClientEnv, format, &envVar) != 1)
        {
            envVar = -1;
        }
    }
}

StdReturnType ExecutionClientImpl::ReportExecutionState(const exm::exclt::ExecutionState state)
{
    // If one of env vars is less than 0 means process is non reporting
    if (envVar < 0)
    {
        /*Fatal error is returned for non reporting processes*/
        /// @traceid{SWS_EM_01403}
        /// @uptrace{RS_EM_00103}
        return StdReturnType::FATAL_ERROR;
    }

    /// This is used before any kRunning is reported by any process, thus it can use heap allocation.
    ara::core::String client("EXM_ExecClient");
    client += ara::core::to_string(envVar);

    if (pipcc.Init(nullptr, client.c_str()) != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    PipcMessage pipcMessageReport;
    pipcMessageReport.transactionId2 = static_cast<int8_t>(state);

    if (pipcc.SendMessage(pipcMessageReport) != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    // Timeout for new data was increased to 30000 ms to ensure new data is indeed available.
    // This is a workaround as less than this value lead to timeout errors.
    static constexpr uint16_t TIMEOUT_FOR_NEW_DATA = 30000U;
    if (pipcc.WaitForNewData(static_cast<uint32_t>(TIMEOUT_FOR_NEW_DATA)) == StdReturnType::OK)
    {
        PipcMessage pipcMessage;

        auto rv = pipcc.ReadNextMessage(pipcMessage);
        pipcc.close();

// clang-format off
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ANNOTATION <UT can not cover true state as ReadNextMessage cannot be forced to fail.Uncovered route is reviewed that it matches design>
        #    pragma CTC SKIP
        #endif

        if (rv != StdReturnType::OK)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ENDSKIP
        #endif
        // clang-format on

        else
        {
            return static_cast<StdReturnType>(pipcMessage.transactionId);
        }
    }
    else
    {
        return StdReturnType::INVALID_STATE;
    }
}

} /* namespace exclt */
} // namespace exm