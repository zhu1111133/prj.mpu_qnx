

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Components/VariantRequester/variantrequester.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef VARIANTREQUESTER_HPP
#define VARIANTREQUESTER_HPP
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/sysinfo_includes.h" /*PRQA S 1012 ++*/
#include "requesterbase.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::log::Logger;
using swupdate::per::Persistence;

class VariantRequester : public EventService, public swupdate::app::RequesterBase<com::bosch::wave3::sysinfo::proxy::SysInfoInterfaceProxy>
{
public:
    using Ptr = std::unique_ptr<VariantRequester>;

    /// Explicit parameterized constructor
    VariantRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    VariantRequester(const VariantRequester&) = delete;
    /// Move Semantics
    VariantRequester(VariantRequester&& that) noexcept = delete;
    /// Copy Semantics
    VariantRequester& operator=(const VariantRequester& that) = delete;
    /// Move Semantics
    VariantRequester& operator=(VariantRequester&&) = delete;

    /// Virtual destructor
    ~VariantRequester() override = default;

    void start() override;
    void stop() override;

protected:
    void init() override;

private:
    void funcGetVariantInfoReq(Message& msg);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "VariantReq"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    std::mutex m_mutex{};
    ComponentParameterRef& m_paraRef;
    String m_logisticSoftwarePartNumber{};  // DID: 0xF013 logistic software part number
    String m_hardwareNumber{};              // DID: 0xF089 board id Mapping
    String m_bootSoftwareIdentification{};  // DID: 0xF180 MCU
    String m_sparePartNumber{};             // DID: 0xF187 spare part number
    String m_softwareVersionNumber{};       // DID: 0xF189 ECU software version
    String m_supplierIdentifier{};          // DID: 0xF18A supplier identifier
    String m_serialNumber{};                // DID: 0xF18C serial number
    String m_vinDataIdentifier{};           // DID: 0xF190 vin
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //VARIANTREQUESTER_HPP
