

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

/// @file         src/app/otaclient/Components/DiagProvider/inc/diaghandlerbase.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef DIAGHANDLERBASE_HPP
#define DIAGHANDLERBASE_HPP

#include "udsmessage.hpp"
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"

#include "ara/core/future.h"  /*PRQA S 1012 ++*/
#include "ara/core/promise.h" /*PRQA S 1012 ++*/
#if 0
#include <iostream>
#include <utility>
#include <typeinfo>
#include <type_traits>
#include <string>
#endif
namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

enum class DiagHanderRequestSequence : UInt8
{
    kStateInit = 0x00,             // initial state
    kStateReqTrasferFile = 0x01,   // sid38
    kStateTransferData = 0x02,     // sid36
    kStateReqExitDownload = 0x03,  // sid37
    kStateUnkown = 0x04,
};

class DiagHandlerBase
{
public:
    using DoPromiseType = void*;

    using Ptr = std::shared_ptr<DiagHandlerBase>;

    /// Explicit parameterized constructor
    explicit DiagHandlerBase(ComponentParameterRef& paraRef);

    /// Copy Semantics
    DiagHandlerBase(const DiagHandlerBase&) = delete;
    /// Move Semantics
    DiagHandlerBase(DiagHandlerBase&& that) noexcept = delete;
    /// Copy Semantics
    DiagHandlerBase& operator=(const DiagHandlerBase& that) = delete;
    /// Move Semantics
    DiagHandlerBase& operator=(DiagHandlerBase&&) = delete;

    /// Virtual destructor
    virtual ~DiagHandlerBase() = default;

    virtual Future<UDS_38_RequestingtoTransferFileAck> transferFile(UDS_38_RequestingtoTransferFile& transferFile) = 0;
    virtual Future<UDS_36_TransmittingDataAck> transferData(UDS_36_TransmittingData& transmittingData) = 0;
    virtual Future<UDS_37_RequestingtoExitDownloadingModeAck> transferExit(UInt64 size) = 0;

protected:
    void safeMapEmplace(SeqId seqId, DoPromiseType pr);
    DoPromiseType safeMapAt(SeqId seqId);
    void safeMapErase(SeqId seqId);

    Map<SeqId, DoPromiseType> m_promiseMap{};  /// promise map of SeqId and DoPromiseType
    std::mutex m_promiseMapMutex{};            /// protects m_promiseMap
    ComponentParameterRef& m_paraRef;
    DiagHanderRequestSequence m_diagRequestSeq{DiagHanderRequestSequence::kStateInit};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //DIAGHANDLERBASE_HPP
