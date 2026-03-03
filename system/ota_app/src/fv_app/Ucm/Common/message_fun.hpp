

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
#include "pkginfo.hpp"
#include "upgradehistory.hpp"
#include "common_types.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2328, 2336, 2524, 2659 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2659 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucm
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
    explicit MessageFunc(const MessageInfo& msgInfo)
        : Message{msgInfo}
    {
    }

    explicit MessageFunc(const MessageInfo& msgInfo, SeqId seqId)
        : Message{msgInfo, seqId, false}
    {
    }

    /// Copy Semantics
    MessageFunc(const MessageFunc&) = default;
    /// Move Semantics
    MessageFunc(MessageFunc&& that) noexcept = delete;
    /// Copy Semantics
    MessageFunc& operator=(const MessageFunc& that) = default;
    /// Move Semantics
    MessageFunc& operator=(MessageFunc&&) = delete;
    ~MessageFunc() override = default; /*PRQA S 0204 EOF*/
};

class FuncStartUpdatingReq : public MessageFunc
{
public:
    explicit FuncStartUpdatingReq(SeqId seqId, const Artifact& artifact, const String& paraZipFile = "", const String& paraManifestFile = "")
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartUpdating), seqId}
        , m_artifact{artifact}
        , m_paraZipPath{paraZipFile}
        , m_paraManifestPath{paraManifestFile}
    {
    }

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
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncStartUpdating), seqId}
        , m_artifactType{artifactType}
        , m_result{result}
    {
    }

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
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncGetVariantInfo)}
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
    explicit FuncGetUpdateInfoRes(const UpdateInfo& info)
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetVariantInfo)}
        , m_info{info}
    {
    }

    void getUpdateInfo() && = delete;
    const UpdateInfo& getUpdateInfo() const&
    {
        return m_info;
    }

private:
    UpdateInfo m_info;
};

class FuncStartActivatingReq : public MessageFunc
{
public:
    explicit FuncStartActivatingReq(const Artifact& artifact)
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartActivating)}
        , m_artifact{artifact}
    {
    }

    Artifact getArtifact() const
    {
        return m_artifact;
    }

private:
    Artifact m_artifact;
};

class FuncStartActivatingRes : public MessageFunc
{
public:
    explicit FuncStartActivatingRes(ArtifactType artifactType, Bool result)
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncStartActivating)}
        , m_artifactType{artifactType}
        , m_result{result}
    {
    }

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

class FuncStartFinishingReq : public MessageFunc
{
public:
    explicit FuncStartFinishingReq(const Artifact& artifact)
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartFinishing)}
        , m_artifact{artifact}
    {
    }

    Artifact getArtifact() const
    {
        return m_artifact;
    }

private:
    Artifact m_artifact;
};

class FuncStartFinishingRes : public MessageFunc
{
public:
    explicit FuncStartFinishingRes(ArtifactType artifactType, Bool result)
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncStartFinishing)}
        , m_artifactType{artifactType}
        , m_result{result}
    {
    }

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

class FuncUpdateResultInd : public MessageFunc
{
public:
    explicit FuncUpdateResultInd(swupdate::com::UpgradeResultType result = swupdate::com::UpgradeResultType::kIdle, UInt8 progress = 0u, const String& info = {""}, ErrorCode code = ErrorCode::Ok)
        : MessageFunc{MessageInfo(MsgType::kEvtInd, MsgId::kFuncUpdateResult)}
        , m_result{result}
        , m_info{info}
        , m_code{code}
        , m_progress{progress}
    {
    }
    swupdate::com::UpgradeResultType getResult() const
    {
        return m_result;
    }

    String getInfo() const
    {
        return m_info;
    }

    ErrorCode getCode() const
    {
        return m_code;
    }

    UInt8 getProgress() const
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
    explicit FuncCancelAsRevertReq(const Artifact& artifact)
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncCancelAsRevert)}
        , m_artifact{artifact}
    {
    }

    Artifact getArtifact() const
    {
        return m_artifact;
    }

private:
    Artifact m_artifact;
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
    explicit FuncCancelAsRevertRes(ArtifactType type, RevertResultType result)
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncCancelAsRevert)}
        , m_artifactType{type}
        , m_result{result}
    {
    }

    ArtifactType getArtifactType() const
    {
        return m_artifactType;
    }

    RevertResultType getResult() const
    {
        return m_result;
    }

private:
    ArtifactType m_artifactType;
    RevertResultType m_result;
};

inline std::ostringstream& operator<<(std::ostringstream& out, const FuncCancelAsRevertRes::RevertResultType& result)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static const Map<FuncCancelAsRevertRes::RevertResultType, String> revertResultToStrMap{
        {FuncCancelAsRevertRes::RevertResultType::kSucceed, "Succeed"},
        {FuncCancelAsRevertRes::RevertResultType::kSetNextBootChainError, "SetNextBootChainError"},
        {FuncCancelAsRevertRes::RevertResultType::kCloneError, "CloneError"},
        {FuncCancelAsRevertRes::RevertResultType::kInvalid, "Invalid"},
    };
    const auto& it = revertResultToStrMap.find(result);
    if (it != revertResultToStrMap.end()) {
        out << it->second;
    }
    else {
        out << "Unknown";
    }
    return out;
}

class FuncCancelAsRollbackReq : public MessageFunc
{
public:
    explicit FuncCancelAsRollbackReq(const Artifact& artifact, OtaPersistence::UCM_State lastUcmState)
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncCancelAsRollback)}
        , m_artifact{artifact}
        , m_lastUcmState{lastUcmState}
    {
    }

    Artifact getArtifact() const
    {
        return m_artifact;
    }

    OtaPersistence::UCM_State getLastUcmState() const
    {
        return m_lastUcmState;
    }

private:
    Artifact m_artifact;
    OtaPersistence::UCM_State m_lastUcmState;
};

class FuncCancelAsRollbackRes : public MessageFunc
{
public:
    enum class RollbackResultType : UInt8
    {
        kSucceed = 0x01,
        kSetNextBootChainError = 0x02,  // set next boot chain error
        kRollbackNorFlashError = 0x03,
        kInvalid = 0xFF,
    };
    explicit FuncCancelAsRollbackRes(ArtifactType type, RollbackResultType result)
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncCancelAsRollback)}
        , m_artifactType{type}
        , m_result{result}
    {
    }

    ArtifactType getArtifactType() const
    {
        return m_artifactType;
    }

    RollbackResultType getResult() const
    {
        return m_result;
    }

private:
    ArtifactType m_artifactType;
    RollbackResultType m_result;
};

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif  //MESSAGEFUN_HPP
