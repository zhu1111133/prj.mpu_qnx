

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

/// @file         src/app/otaclient/Components/DiagProvider/diagdownloadrequster.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       mse1sgh
/// @version
/// @remarks
#ifndef DIAGDOWNLOADDID_HPP
#define DIAGDOWNLOADDID_HPP
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"

#include <ara/core/future.h>                  /*PRQA S 1012 ++*/
#include <ara/core/promise.h>                 /*PRQA S 1012 ++*/
#include <ara/diag/generic_data_identifier.h> /*PRQA S 1012 ++*/
namespace bosch
{
namespace bsw
{
namespace otaclient
{
class DiagProvider;
using swupdate::log::Logger;

using DiagGetActiveBootChainOutput = struct DiagGetActiveBootChain
{
    String bootchain{""};
};

constexpr UInt8 UDS_F184CMD_MONTHS_MIN_VALUE = 1;
constexpr UInt8 UDS_F184CMD_MONTHS_MAX_VALUE = 12;
constexpr UInt8 UDS_F184CMD_DAYS_MIN_VALUE = 1;
constexpr UInt8 UDS_F184CMD_DAYS_MAX_VALUE = 31;
constexpr UInt8 UDS_F184CMD_YEARS_DEFAULT_VALUE = 0;
constexpr UInt8 UDS_F184CMD_MONTHS_DEFAULT_VALUE = 1;
constexpr UInt8 UDS_F184CMD_DAYS_DEFAULT_VALUE = 1;
constexpr UInt8 UDS_F184CMD_FINGERPRINT_TOTAL_LEN = 10;
constexpr UInt8 UDS_F0FFCMD_YEARS_MIN_VALUE = 0;
constexpr UInt8 UDS_F0FFCMD_YEARS_MAX_VALUE = 99;
constexpr UInt8 UDS_F0FFCMD_HOURS_MIN_VALUE = 0;
constexpr UInt8 UDS_F0FFCMD_HOURS_MAX_VALUE = 23;
constexpr UInt8 UDS_F0FFCMD_MINUTES_MIN_VALUE = 0;
constexpr UInt8 UDS_F0FFCMD_MINUTES_MAX_VALUE = 59;
constexpr UInt8 UDS_F0FFCMD_SECONDS_MIN_VALUE = 0;
constexpr UInt8 UDS_F0FFCMD_SECONDS_MAX_VALUE = 59;
constexpr UInt8 UDS_F0FFCMD_FINGERPRINT_TOTAL_LEN = 48;

class DiagDownloadDid : public ara::diag::GenericDataIdentifier
{
public:
    using Ptr = std::unique_ptr<DiagDownloadDid>;

    DiagDownloadDid() = delete;
    /// Explicit parameterized constructor
    DiagDownloadDid(ComponentParameterRef& paraRef, ara::core::InstanceSpecifier insSpecifier, std::shared_ptr<DiagProvider> providerPtr);

    /// Copy Semantics
    DiagDownloadDid(const DiagDownloadDid&) = delete;
    /// Move Semantics
    DiagDownloadDid(DiagDownloadDid&& that) noexcept = delete;

    /// Copy Semantics
    DiagDownloadDid& operator=(const DiagDownloadDid& that) = delete;
    /// Move Semantics
    DiagDownloadDid& operator=(DiagDownloadDid&&) = delete;

    /// Virtual destructor
    ~DiagDownloadDid() override = default; /*PRQA S 0204 EOF*/

    ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput>
    Read(std::uint16_t dataIdentifier, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) override;

    ara::core::Future<void> Write(std::uint16_t dataIdentifier, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "DiagDid"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
    void handleFingerPrintReadData(UInt8& year, UInt8& month, UInt8& day, String& data);
    void handleFingerPrintF0FFReadData(UInt8& year, UInt8& month, UInt8& day, UInt8& hour, UInt8& minute, UInt8& second, String& data);
    void handleSwVersionRead(String& data);
    Bool JudgeFingerPrintWriteData(UInt8 month, UInt8 day, String data) const;
    Bool JudgeFingerPrintF0FFWriteData(UInt8 year,
                                       UInt8 month,
                                       UInt8 day,
                                       UInt8 hour,
                                       UInt8 minute,
                                       UInt8 second,
                                       const Vector<UInt8>& testerSupplierId,
                                       const Vector<UInt8>& testerSerialNumber,
                                       const Vector<UInt8>& shopOrGarageCoding,
                                       const Vector<UInt8>& supplierSpecificFingerPrintData,
                                       const Vector<UInt8>& fotaMasterNodeSerialNumber) const;
                                       
private:
    ComponentParameterRef& m_paraRef;
    std::shared_ptr<DiagProvider> m_providerPtr;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif
