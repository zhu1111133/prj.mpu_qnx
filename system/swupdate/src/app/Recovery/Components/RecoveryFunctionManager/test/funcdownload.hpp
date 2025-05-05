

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/funcdownload.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef FUNCDOWNLOAD_HPP
#define FUNCDOWNLOAD_HPP
#include "functionbase.hpp"
#include "typesdefine.hpp"
#include "message.hpp"
#include "messageinfo.hpp"
#include "message_fun.hpp"
#include "componentParameterRef.hpp"
#include "pkgmgr.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::Message;
using bosch::bsw::swupdate::com::MsgId;
using swupdate::log::Logger;

class FuncDownload : public FunctionBase
{
public:
    using Ptr = std::unique_ptr<FuncDownload>;

    /// Explicit parameterized constructor
    FuncDownload(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
        : FunctionBase(paraRef, FuncId::kDownload, event)
        , m_pkgMgr{pkgMgr}
    {
        Log_Debug(m_paraRef.log) << "create FuncDownload";
    }
    /// Copy Semantics
    FuncDownload(const FuncDownload&) = delete;
    /// Move Semantics
    FuncDownload(FuncDownload&& that) noexcept = delete;
    /// Copy Semantics
    FuncDownload& operator=(const FuncDownload& that) = delete;
    /// Move Semantics
    FuncDownload& operator=(FuncDownload&&) = delete;

    /// Virtual destructor
    virtual ~FuncDownload() = default;

    inline const Char* logComponentName() const { return "FuncDownload"; }

    FuncId diagCreateFile(Message& msg);
    FuncId diagTransferData(Message& msg);
    FuncId diagTransferExit(Message& msg);
    FuncId proc(Message& msg) override;

private:
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,          ///< enum value 0 kIdle
        kDataTransfer = 1U,  ///< enum value 1 kDataTransfer
        kTransferExit = 2U,  ///< enum value 2 kTransferExit
    };
    FuncId changeSts(const StsId stsId);

    StsId m_stsId{StsId::kIdle};  /// variable that holds the status id

private:
    PkgMgr::Ptr m_pkgMgr;  /// package manager object

    Map<MsgId, std::function<FuncId(Message&)>> m_idleMap = {
        {MsgId::kError,
         [this](Message& m) -> FuncId { return Error(m); }},  /// function map kError: FuncIdle::Error
        {MsgId::kDiagRequestFile,
         [this](Message& m) -> FuncId { return diagCreateFile(m); }},
    };

    Map<MsgId, std::function<FuncId(Message&)>> m_transferDataMap = {
        {MsgId::kError,
         [this](Message& m) -> FuncId { return Error(m); }},  /// function map kError: FuncIdle::Error
        {MsgId::kDiagTransferData,
         [this](Message& m) -> FuncId { return diagTransferData(m); }},
        {MsgId::kDiagTransferExit,
         [this](Message& m) -> FuncId { return diagTransferExit(m); }},
    };

    Map<MsgId, std::function<FuncId(Message&)>> m_transferExitMap = {
        {MsgId::kError,
         [this](Message& m) -> FuncId { return Error(m); }},  /// function map kError: FuncIdle::Error
    };

    Map<StsId, Map<MsgId, std::function<FuncId(Message&)>>> m_stsMap = {
        {StsId::kIdle, m_idleMap},
        {StsId::kDataTransfer, m_transferDataMap},
        {StsId::kTransferExit, m_transferExitMap},
    };

private:
    std::fstream m_fs;
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //FUNCDOWNLOAD_HPP
