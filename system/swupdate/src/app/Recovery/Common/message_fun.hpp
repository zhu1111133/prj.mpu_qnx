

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

/// @file         src/app/Ucm/Common/messagefun.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAGEFUN_HPP
#define MESSAGEFUN_HPP

#include "message.hpp"
#include "messageinfo.hpp"
#include "upgradehistory.hpp"
#include "recoverypersistence.hpp"
#include "common_types.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using swupdate::com::ErrorCode;
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;
using swupdate::com::SeqId;

class MessageFunc : public Message
{
public:
    MessageFunc(const MessageInfo& msgInfo)
        : Message(msgInfo)
    {
    }

    MessageFunc(const MessageInfo& msgInfo, SeqId seqId)
        : Message(msgInfo, seqId, false)
    {
    }

    /// Copy Semantics
    MessageFunc(const MessageFunc& that)
        : Message(that)
    {
    }
    /// Move Semantics
    MessageFunc(MessageFunc&& that) noexcept = delete;
    /// Copy Semantics
    MessageFunc& operator=(const MessageFunc& that)
    {
        if (this == &that) return *this;
        *this = that;
        return *this;
    }
    /// Move Semantics
    MessageFunc& operator=(MessageFunc&&) = delete;
};

class FuncStartUpdatingReq : public MessageFunc
{
public:
    explicit FuncStartUpdatingReq(SeqId seqId, const Artifact& artifact, const String& paraZipFile = "", const String& paraManifestFile = "")
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartUpdating), seqId)
        , m_artifact{artifact}
        , m_paraZipPath{paraZipFile}
        , m_paraManifestPath{paraManifestFile}
    {
    }
    ~FuncStartUpdatingReq() noexcept override = default;

    Artifact getArtifact() const
    {
        return m_artifact;
    }

    String getParaZipPath() const
    {
        return m_paraZipPath;
    }

    String getParaManifestPath() const
    {
        return m_paraManifestPath;
    }

private:
    Artifact m_artifact;
    String m_paraZipPath;
    String m_paraManifestPath;
};

class FuncStartUpdatingRes : public MessageFunc
{
public:
    explicit FuncStartUpdatingRes(SeqId seqId, ArtifactType artifactType, Bool result)
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncStartUpdating), seqId)
        , m_artifactType{artifactType}
        , m_result{result}
    {
    }
    ~FuncStartUpdatingRes() noexcept override = default;

    ArtifactType getArtifactType() const
    {
        return m_artifactType;
    }

    Bool getResult() const
    {
        return m_result;
    }

private:
    ArtifactType m_artifactType;
    Bool m_result{false};
};

class FuncGetUpdateInfoReq : public MessageFunc
{
public:
    FuncGetUpdateInfoReq()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncGetVariantInfo))
    {
    }
};

struct UpdateInfo
{
    String Active_sparePartNumber;
    String Active_ecuSerialNumber;
    String Active_softwareVersionNumber;
    String Active_hardwareNumber;
    String Active_supplierIdentifier;
    String Active_bootloaderVersion;
    String Inactive_sparePartNumber;
    String Inactive_ecuSerialNumber;
    String Inactive_softwareVersionNumber;
    String Inactive_hardwareNumber;
    String Inactive_supplierIdentifier;
    String Inactive_bootloaderVersion;
};

class FuncGetUpdateInfoRes : public MessageFunc
{
public:
    FuncGetUpdateInfoRes(const UpdateInfo& info)
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetVariantInfo))
        , m_info{info}
    {
    }

    const UpdateInfo& getUpdateInfo() const
    {
        return m_info;
    }

private:
    UpdateInfo m_info;
};

class FuncStartActivatingReq : public MessageFunc
{
public:
    FuncStartActivatingReq()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartActivating))
    {
    }

private:
};

class FuncStartActivatingRes : public MessageFunc
{
public:
    FuncStartActivatingRes(Bool result)
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncStartActivating))
        , m_result(result)
    {
    }

    Bool getResult()
    {
        return m_result;
    }

private:
    Bool m_result;
};

class FuncStartFinishingReq : public MessageFunc
{
public:
    FuncStartFinishingReq()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartFinishing))
    {
    }

private:
};

class FuncStartFinishingRes : public MessageFunc
{
public:
    FuncStartFinishingRes(Bool result)
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncStartFinishing))
        , m_result(result)
    {
    }

    Bool getResult()
    {
        return m_result;
    }

private:
    Bool m_result;
};

class FuncUpdateResultInd : public MessageFunc
{
public:
    FuncUpdateResultInd(swupdate::com::UpgradeResultType result = swupdate::com::UpgradeResultType::kIdle, UInt8 progress = 0u, const String& info = {""}, ErrorCode code = ErrorCode::Ok)
        : MessageFunc(MessageInfo(MsgType::kEvtInd, MsgId::kFuncUpdateResult))
        , m_result{result}
        , m_info{info}
        , m_code{code}
        , m_progress{progress}
    {
    }
    swupdate::com::UpgradeResultType getResult()
    {
        return m_result;
    }

    String getInfo()
    {
        return m_info;
    }

    ErrorCode getCode()
    {
        return m_code;
    }

    UInt8 getProgress()
    {
        return m_progress;
    }

private:
    swupdate::com::UpgradeResultType m_result;
    String m_info;
    ErrorCode m_code;
    UInt8 m_progress;
};

class FuncCancelAsRevertReq : public MessageFunc
{
public:
    FuncCancelAsRevertReq()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncCancelAsRevert))
    {
    }
};

class FuncCancelAsRevertRes : public MessageFunc
{
public:
    enum class RevertResultType : UInt8
    {
        kSucceed = 0x01,
        kSetNextBootChainError = 0x02,  // set next boot chain error
        kCloneError = 0x03,             // clone error
        kInvalid = 0xFF,
    };
    FuncCancelAsRevertRes(RevertResultType result)
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncCancelAsRevert))
        , m_result{result}
    {
    }

    RevertResultType getResult() const
    {
        return m_result;
    }

private:
    RevertResultType m_result;
};

class FuncCancelAsRollbackReq : public MessageFunc
{
public:
    FuncCancelAsRollbackReq(OtaPersistence::UCM_State lastUcmState)
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncCancelAsRollback))
        , m_lastUcmState{lastUcmState}
    {
    }

    OtaPersistence::UCM_State getLastUcmState() const
    {
        return m_lastUcmState;
    }

private:
    OtaPersistence::UCM_State m_lastUcmState;
};

class FuncCancelAsRollbackRes : public MessageFunc
{
public:
    enum class RollbackResultType : UInt8
    {
        kSucceed = 0x01,
        kSetDefaultBootChainError = 0x02,  // set default boot chain error
        kInvalid = 0xFF,
    };
    FuncCancelAsRollbackRes(RollbackResultType result)
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncCancelAsRollback))
        , m_result{result}
    {
    }

    RollbackResultType getResult() const
    {
        return m_result;
    }

private:
    RollbackResultType m_result;
};

class FuncStartVehiclePackageReq : public MessageFunc
{
public:
    FuncStartVehiclePackageReq()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartVehiclePackage))
    {
    }
};

class FuncStartVehiclePackageRes : public MessageFunc
{
public:
    FuncStartVehiclePackageRes()
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncStartVehiclePackage))
    {
    }
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //MESSAGEFUN_HPP
