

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

/// @file         src/app/otaclient/Components/DiagProvider/diagsecureaccess.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       cea3wx
/// @version
/// @remarks
#ifndef DIAGSECUREACCESS_HPP
#define DIAGSECUREACCESS_HPP
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"

#include <ara/core/future.h>                  /*PRQA S 1012 ++*/
#include <ara/core/promise.h>                 /*PRQA S 1012 ++*/
#include <ara/diag/security_access.h>         /*PRQA S 1012 ++*/
namespace bosch
{
namespace bsw
{
namespace otaclient
{
class DiagProvider;
using swupdate::log::Logger;


class DiagSecLevel31 : public ara::diag::SecurityAccess
{
public:
    using Ptr = std::unique_ptr<DiagSecLevel31>;

    DiagSecLevel31() = delete;
    /// Explicit parameterized constructor
    DiagSecLevel31(ComponentParameterRef& paraRef, ara::core::InstanceSpecifier insSpecifier, std::shared_ptr<DiagProvider> providerPtr);

    /// Copy Semantics
    DiagSecLevel31(const DiagSecLevel31&) = delete;
    /// Move Semantics
    DiagSecLevel31(DiagSecLevel31&& that) noexcept = delete;

    /// Copy Semantics
    DiagSecLevel31& operator=(const DiagSecLevel31& that) = delete;
    /// Move Semantics
    DiagSecLevel31& operator=(DiagSecLevel31&&) = delete;

    /// Virtual destructor
    ~DiagSecLevel31() override = default; /*PRQA S 0204 EOF*/

    // for SecurityAccess
    ara::core::Future<ara::core::Span<std::uint8_t>>
    GetSeed(ara::core::Span<const std::uint8_t> securityAccessDataRecord, const ara::diag::MetaInfo& metaInfo,
            ara::diag::CancellationHandler cancellationHandler ) override;

    ara::core::Future<ara::diag::KeyCompareResultType>
    CompareKey(ara::core::Span<const std::uint8_t> key,const ara::diag::MetaInfo& metaInfo,
               ara::diag::CancellationHandler cancellationHandler ) override;

private:
    ComponentParameterRef& m_paraRef;
    std::shared_ptr<DiagProvider> m_providerPtr;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif
