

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/funcsync.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef FUNCSYNC_HPP
#define FUNCSYNC_HPP
#include "functionbase.hpp"
#include "typesdefine.hpp"
#include "message.hpp"
#include "messageinfo.hpp"
#include "componentParameterRef.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using bosch::bsw::swupdate::com::MsgId;
using swupdate::log::Logger;

class FuncSync : public FunctionBase
{
public:
    using Ptr = std::shared_ptr<FuncSync>;

    /// Explicit parameterized constructor
    FuncSync(ComponentParameterRef& paraRef, Event& event)
        : FunctionBase(paraRef, FuncId::kSync, event)
    {
        Log_Debug(m_paraRef.log) << "create FuncSync";
    }

    /// Copy Semantics
    FuncSync(const FuncSync&) = delete;
    /// Move Semantics
    FuncSync(FuncSync&& that) noexcept = delete;
    /// Copy Semantics
    FuncSync& operator=(const FuncSync& that) = delete;
    /// Move Semantics
    FuncSync& operator=(FuncSync&&) = delete;

    virtual ~FuncSync() override = default;
    FuncId proc(Message& msg) override;

private:
private:
    FuncId daGetInfo(Message& msg);
    FuncId daGetReady(Message& msg);
    FuncId getVariantInfoRes(Message& msg);
    FuncId getMCUInfoRes(Message& msg);
    FuncId ucmmReset(Message& msg);

    FuncId getStmCheckModeRes(Message& msg);

    inline const Char* logComponentName() const { return "FuncSync"; }

private:
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,             ///< enum value 0 kIdle
        kSyncVariantInfo = 1U,  ///< enum value 1 kSyncPersistInfo
        kSyncMcuInfo = 2U,      ///< enum value 2 kSyncPersistInfo
        kStmMode = 3U,          ///< enum value 3 kStmMode
    };

    FuncId changeSts(const StsId stsId);

private:
    StsId m_stsId{StsId::kIdle};  /// variable that holds the status id

    String m_softwareVersionNumber{"00.10.00"};  // DID: 0xF189 Variant service
    String m_hardwareNumber{"0.0.1"};            // DID: 0xF089 board id Mapping
    String m_bootSoftwareIdentification{"FF"};   // DID:0xF180 MCU
    String m_serialNumber{"FF"};                 // DID:0xF18C Persistency
    String m_sparePartNumber{"702000045AA"};     // DID:0xF187 persistency
    String m_supplierIdentifier{"1ME"};          // DID: 0xF18A Variant service

    Map<MsgId, std::function<FuncId(Message&)>> m_funcMap = {
        {MsgId::kUcmmReset, [this](Message& m) -> FuncId { return ucmmReset(m); }},
    };

    Map<MsgId, std::function<FuncId(Message&)>> m_idleMap = {
        {MsgId::kError,
         [this](Message& m) -> FuncId { return Error(m); }},  /// function map kError: FuncIdle::Error
        {MsgId::kDaGetInfo,
         [this](Message& m) -> FuncId { return daGetInfo(m); }},
        {MsgId::kDaGetReady,
         [this](Message& m) -> FuncId { return daGetReady(m); }},
    };

    Map<MsgId, std::function<FuncId(Message&)>> m_syncVariantMap = {
        {MsgId::kError,
         [this](Message& m) -> FuncId { return Error(m); }},  /// function map kError: FuncIdle::Error
        {MsgId::kFuncGetVariantInfo,
         [this](Message& m) -> FuncId { return getVariantInfoRes(m); }},
    };

    Map<MsgId, std::function<FuncId(Message&)>> m_syncMcuInfo = {
        {MsgId::kError,
         [this](Message& m) -> FuncId { return Error(m); }},  /// function map kError: FuncIdle::Error
        {MsgId::kFuncGetMCUInfo,
         [this](Message& m) -> FuncId { return getMCUInfoRes(m); }},
    };

    Map<MsgId, std::function<FuncId(Message&)>> m_stmModeInfo = {
        {MsgId::kError,
         [this](Message& m) -> FuncId { return Error(m); }},  /// function map kError: FuncIdle::Error
        {MsgId::kFuncCheckMode,
         [this](Message& m) -> FuncId { return getStmCheckModeRes(m); }},
    };

    Map<StsId, Map<MsgId, std::function<FuncId(Message&)>>> m_stsMap = {
        {StsId::kIdle, m_idleMap},
        {StsId::kSyncVariantInfo, m_syncVariantMap},
        {StsId::kSyncMcuInfo, m_syncMcuInfo},
        {StsId::kStmMode, m_stmModeInfo},
    };
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //FUNCSYNC_HPP
