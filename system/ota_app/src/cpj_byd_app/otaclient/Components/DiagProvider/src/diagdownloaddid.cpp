/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Components/DiagProvider/diagdownloaddid.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       mse1sgh
/// @version
/// @remarks
#include "diagdownloaddid.hpp"
#include "diagprovider.hpp"
#include "typesdefine.hpp"

#include <ara/diag/diag_uds_nrc_error_domain.h> /*PRQA S 1012 ++*/
#include <ara/diag/generic_data_identifier.h>   /*PRQA S 1012 ++*/
#include <memory>
//#include <cctype>
#include <fstream>
#include <algorithm>
#include <array>
#include <vector>
#include <sstream>
#include <iomanip>

//#include "didmessage.hpp"
#include "serviceconditiontypes.hpp"

/* PRQA S 2442,5003 EOF */

#ifdef __cplusplus
extern "C" {
#endif
#ifdef __cplusplus
}
#endif

// PRQA S 2442, 5003, 4117, 2427, 5404, 3078, 4297, 3803, 4070, 3840, 4211 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
// 4117 # current unused variables will be updated later
// 2427 # False positive: Vector copy constructor used, no direct fundamental type access
// 5404 # Argument explicitly cast to unsigned char as per C++ standard requirement
// 3078 # Will fix in the future release
// 4297 # Will fix in the future release
// 3803 # Will fix in the future release
// 4070 # Will fix in the future release
// 3840 # Will fix in the future release
// 4211 # Will fix in the future release

namespace
{
inline std::string toString(const bosch::bsw::Vector<bosch::bsw::UInt8>& payload)
{
    std::ostringstream out{};
    //std::ios::fmtflags ostFlag(out.flags());
    for (auto& byte : payload) {
        out << std::hex << std::setfill('0') << std::setw(2) << static_cast<bosch::bsw::UInt32>(byte) << " ";
    }
    //std::ignore = out.flags(ostFlag);
    /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_dataflow_2976 */
    return out.str();
}

inline ara::core::ErrorCode MakeNrcError(ara::diag::DiagUdsNrcErrc nrc)
{
    const auto& domain = ara::diag::GetDiagUdsNrcDomain();
    return ara::core::ErrorCode(
        static_cast<ara::core::ErrorDomain::CodeType>(nrc),
        domain,
        0);
}

inline const bosch::bsw::otaclient::checker::ServiceCheckStrategy* FindStrategy(uint16_t sid)
{
    const auto& strategies = bosch::bsw::otaclient::checker::g_serviceStrategies;
    const auto it = std::find_if(
        strategies.begin(),
        strategies.end(),
        [sid](const bosch::bsw::otaclient::checker::ServiceCheckStrategy& strategy) { return strategy.serviceId == sid; });

    return (it != strategies.end()) ? &(*it) : nullptr;
}
}  // namespace

namespace bosch
{
namespace bsw
{
namespace otaclient
{
/* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
/* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
DiagDownloadDid::DiagDownloadDid(ComponentParameterRef& paraRef, ara::core::InstanceSpecifier insSpecifier, DiagProvider::Ptr providerPtr)
    : ara::diag::GenericDataIdentifier{std::move(insSpecifier)}
    , m_paraRef{paraRef}
    , m_providerPtr{providerPtr}
{
    Log_Debug(m_paraRef.log) << "DiagDownloadDid";
}

ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput>
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
DiagDownloadDid::Read(std::uint16_t dataIdentifier, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    //    Log_Info(m_paraRef.log) << "[DiagDownloadDid] Read, sid: " << std::hex << Int32(dataIdentifier);
    ara::core::Promise<ara::diag::GenericDataIdentifier::OperationOutput, ara::core::ErrorCode> promise;
    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::diag::GenericDataIdentifier::OperationOutput operationOutput{};
    auto future = promise.get_future();

    constexpr uint16_t kReadDataByIdentifierSid = 0x22u;
    const checker::ServiceCheckStrategy* strategyPtr = FindStrategy(kReadDataByIdentifierSid);

    if (strategyPtr == nullptr) {
        Log_Error(m_paraRef.log) << "Config Error: No strategy found for SID 0x22.";
        promise.SetError(MakeNrcError(ara::diag::DiagUdsNrcErrc::kServiceNotSupported));
        return future;
    }

    checker::CheckContext ctx{};
    ctx.hasData = false;
    ctx.progStateMask = 0xFFFFFFFFu;    // TODO: Query actual program state
    ctx.isFunctionalRequest = false;    // TODO: Derive from metaInfo if available
    ctx.isSuppressPosRespMsgBitSet = false;
    ctx.identifiedSubId = dataIdentifier;

    const checker::UdsNrc nrc = checker::ExecuteChecks(*strategyPtr, ctx);
    if (nrc != checker::kNoError) {
        Log_Warn(m_paraRef.log) << "Policy Check Failed for DID 0x" << std::hex << dataIdentifier
                                << " (Parsed SubID: 0x" << ctx.identifiedSubId
                                << "). NRC: 0x" << static_cast<int>(nrc);
        promise.SetError(MakeNrcError(nrc));
        return future;
    }
    Log_Debug(m_paraRef.log) << "Policy Check Passed for DID 0x" << std::hex << dataIdentifier;

    // Response data of positive respone message
    //switch (dataIdentifier) {
    //default: {
    //    Log_Error(m_paraRef.log) << "[DiagDownloadDid] Unsupported DID: " << std::hex << dataIdentifier;
    //    promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
    //    break;
    //}
    //}
    return future;
}

ara::core::Future<void>
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
DiagDownloadDid::Write(std::uint16_t dataIdentifier, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    Log_Info(m_paraRef.log) << "[DiagDownloadDid] Write, sid: " << std::hex << static_cast<Int32>(dataIdentifier);
    ara::core::Promise<void> promise;
    // we make a promise of OperationOutput and ErrorCode (default if not written)
    const ara::diag::GenericDataIdentifier::OperationOutput operationOutput{};
    // Response data of positive respone message
    auto future = promise.get_future();

    constexpr uint16_t kWriteDataByIdentifierSid = 0x2Eu;
    const checker::ServiceCheckStrategy* strategyPtr = FindStrategy(kWriteDataByIdentifierSid);

    if (strategyPtr == nullptr) {
        Log_Error(m_paraRef.log) << "Config Error: No strategy found for SID 0x2E.";
        promise.SetError(MakeNrcError(ara::diag::DiagUdsNrcErrc::kServiceNotSupported));
        return future;
    }

    checker::CheckContext ctx{};
    ctx.hasData = false;
    ctx.progStateMask = 0xFFFFFFFFu;    // TODO: Retrieve actual program state
    ctx.isFunctionalRequest = false;
    ctx.isSuppressPosRespMsgBitSet = false;
    ctx.identifiedSubId = dataIdentifier;

    const checker::UdsNrc writeCheck = checker::ExecuteChecks(*strategyPtr, ctx);
    if (writeCheck != checker::kNoError) {
        Log_Warn(m_paraRef.log) << "Policy Check Failed for DID 0x" << std::hex << dataIdentifier
                                << " (Parsed SubID: 0x" << ctx.identifiedSubId
                                << "). NRC: 0x" << static_cast<int>(writeCheck);
        promise.SetError(MakeNrcError(writeCheck));
        return future;
    }
    Log_Debug(m_paraRef.log) << "Policy Check Passed for DID Write 0x" << std::hex << dataIdentifier;

    return future;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
