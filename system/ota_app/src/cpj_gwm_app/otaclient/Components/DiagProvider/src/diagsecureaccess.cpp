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

/// @file         src/app/otaclient/Components/DiagProvider/diagsecureaccess.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       cea3wx
/// @version
/// @remarks
#include "diagsecureaccess.hpp"
#include "diagprovider.hpp"
#include "typesdefine.hpp"

#include <ara/diag/diag_uds_nrc_error_domain.h> /*PRQA S 1012 ++*/
#include <ara/diag/security_access.h>   /*PRQA S 1012 ++*/
#include <memory>
#include <cctype>
#include <fstream>
#include <array>

#include "didmessage.hpp"

#ifdef __cplusplus
extern "C" {
#endif
#ifdef __cplusplus
}
#endif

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
}  // namespace

namespace bosch
{
namespace bsw
{
namespace otaclient
{
/* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
/* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
DiagSecLevel31::DiagSecLevel31(ComponentParameterRef& paraRef, ara::core::InstanceSpecifier insSpecifier, std::shared_ptr<DiagProvider> providerPtr)
    : ara::diag::SecurityAccess{std::move(insSpecifier)}
    , m_paraRef{paraRef}
    , m_providerPtr{std::move(providerPtr)}
{
    Log_Debug(m_paraRef.log) << "DiagSecLevel31 constructed";
}

ara::core::Future<ara::core::Span<std::uint8_t>>
DiagSecLevel31::GetSeed(ara::core::Span<const std::uint8_t> securityAccessDataRecord, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    Log_Debug(m_paraRef.log) << "DiagSecLevel31::GetSeed called";
    // Log_Debug(m_paraRef.log) << "Service ID: 0x" << std::hex << static_cast<int>(metaInfo.service_id)
    //                          << " SubFunction: 0x" << static_cast<int>(metaInfo.sub_function);
    if (!securityAccessDataRecord.empty()) {
        Log_Debug(m_paraRef.log) << "SecurityAccessDataRecord[0]=0x" << std::hex << static_cast<int>(securityAccessDataRecord[0]);
    }

    // Provide a minimal, deterministic 4-byte seed placeholder.
    static std::array<std::uint8_t, 4> sSeed{};

    // Simple mixing: fold input bytes to fill the seed buffer deterministically
    std::uint8_t acc = 0x5AU;  // arbitrary start value
    for (auto b : securityAccessDataRecord) {
        acc ^= b;
        acc = static_cast<std::uint8_t>((acc << 1) | (acc >> 7));
    }
    for (std::size_t i = 0; i < sSeed.size(); ++i) {
        sSeed[i] = static_cast<std::uint8_t>(acc + static_cast<std::uint8_t>(i * 13U));
    }

    ara::core::Promise<ara::core::Span<std::uint8_t>, ara::core::ErrorCode> promise;
    promise.set_value(ara::core::Span<std::uint8_t>(sSeed.data(), sSeed.size()));

    Log_Debug(m_paraRef.log) << "DiagSecLevel31::GetSeed completed";

    return promise.get_future();
}

ara::core::Future<ara::diag::KeyCompareResultType>
DiagSecLevel31::CompareKey(ara::core::Span<const std::uint8_t> key, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    Log_Debug(m_paraRef.log) << "DiagSecLevel31::CompareKey called";
    // Log_Debug(m_paraRef.log) << "Service ID: 0x" << std::hex << static_cast<int>(metaInfo.service_id)
    //                          << " SubFunction: 0x" << static_cast<int>(metaInfo.sub_function);
    if (!key.empty()) {
        Log_Debug(m_paraRef.log) << "SecurityAccessDataRecord[0]=0x" << std::hex << static_cast<int>(key[0]);
    }

    // Enforce 4-byte key length; placeholder logic accepts any 4-byte key.
    if (key.size() != 4U) {
        ara::core::Promise<ara::diag::KeyCompareResultType, ara::core::ErrorCode> badLenPromise;
        badLenPromise.SetError(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat);
        return badLenPromise.get_future();
    }

    ara::core::Promise<ara::diag::KeyCompareResultType, ara::core::ErrorCode> promise;
    promise.set_value(ara::diag::KeyCompareResultType::kKeyValid);

    Log_Debug(m_paraRef.log) << "DiagSecLevel31::CompareKey completed";
    return promise.get_future();
}
}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

