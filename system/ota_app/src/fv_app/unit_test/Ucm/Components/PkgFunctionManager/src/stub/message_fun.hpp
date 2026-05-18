#ifndef PKGFUNCTIONMANAGER_MESSAGE_FUN_STUB_HPP
#define PKGFUNCTIONMANAGER_MESSAGE_FUN_STUB_HPP

#include "test_types.hpp"

namespace bosch
{
namespace bsw
{
namespace ucm
{

class FuncStartActivatingReq : public swupdate::com::Message
{
public:
    explicit FuncStartActivatingReq(const Artifact& artifact)
        : Message(swupdate::com::MsgId::kFuncStartActivating)
        , m_artifact(artifact)
    {
    }

    Artifact getArtifact() const { return m_artifact; }

private:
    Artifact m_artifact;
};

class FuncStartActivatingRes : public swupdate::com::Message
{
public:
    FuncStartActivatingRes(ArtifactType artifactType, Bool result)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kFuncStartActivating)
        , m_artifactType(artifactType)
        , m_result(result)
    {
    }

    ArtifactType getArtifactType() const { return m_artifactType; }
    Bool getResult() const { return m_result; }
    swupdate::com::ErrorCode getErrCode() const { return m_errorCode; }

private:
    ArtifactType m_artifactType{ArtifactType::kMasterSoc};
    Bool m_result{false};
    swupdate::com::ErrorCode m_errorCode{swupdate::com::ErrorCode::Ok};
};

class FuncStartFinishingReq : public swupdate::com::Message
{
public:
    explicit FuncStartFinishingReq(const Artifact& artifact)
        : Message(swupdate::com::MsgId::kFuncStartFinishing)
        , m_artifact(artifact)
    {
    }

private:
    Artifact m_artifact;
};

class FuncStartFinishingRes : public swupdate::com::Message
{
public:
    FuncStartFinishingRes(ArtifactType artifactType, Bool result)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kFuncStartFinishing)
        , m_artifactType(artifactType)
        , m_result(result)
    {
    }

    ArtifactType getArtifactType() const { return m_artifactType; }
    Bool getResult() const { return m_result; }
    swupdate::com::ErrorCode getErrCode() const { return m_errorCode; }

private:
    ArtifactType m_artifactType{ArtifactType::kMasterSoc};
    Bool m_result{false};
    swupdate::com::ErrorCode m_errorCode{swupdate::com::ErrorCode::Ok};
};

class FuncStartUpdatingReq : public swupdate::com::Message
{
public:
    FuncStartUpdatingReq(swupdate::com::SeqId seqId,
                         const Artifact& artifact,
                         const String& pkgPath,
                         const String& manifestPath = "")
        : Message(swupdate::com::MsgId::kFuncStartUpdating, seqId)
        , m_artifact(artifact)
        , m_pkgPath(pkgPath)
        , m_manifestPath(manifestPath)
    {
    }

private:
    Artifact m_artifact;
    String m_pkgPath;
    String m_manifestPath;
};

class FuncStartUpdatingRes : public swupdate::com::Message
{
public:
    FuncStartUpdatingRes(ArtifactType artifactType,
                         Bool result,
                         swupdate::com::ErrorCode errCode = swupdate::com::ErrorCode::Ok,
                         swupdate::com::SeqId seqId = 0U)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kFuncStartUpdating, seqId)
        , m_artifactType(artifactType)
        , m_result(result)
        , m_errorCode(errCode)
    {
    }

    ArtifactType getArtifactType() const { return m_artifactType; }
    Bool getResult() const { return m_result; }
    swupdate::com::ErrorCode getErrCode() const { return m_errorCode; }

private:
    ArtifactType m_artifactType{ArtifactType::kMasterSoc};
    Bool m_result{false};
    swupdate::com::ErrorCode m_errorCode{swupdate::com::ErrorCode::Ok};
};

class FuncUpdateResultInd : public swupdate::com::Message
{
public:
    FuncUpdateResultInd(swupdate::com::UpgradeResultType result,
                        UInt8 progress,
                        const String& info,
                        swupdate::com::ErrorCode code)
        : Message(MsgType::kEvtInd, swupdate::com::MsgId::kFuncUpdateResult)
        , m_result(result)
        , m_progress(progress)
        , m_info(info)
        , m_code(code)
    {
    }

    swupdate::com::UpgradeResultType getResult() const { return m_result; }
    const String& getInfo() const { return m_info; }
    swupdate::com::ErrorCode getCode() const { return m_code; }

private:
    swupdate::com::UpgradeResultType m_result{swupdate::com::UpgradeResultType::kIdle};
    UInt8 m_progress{0U};
    String m_info{};
    swupdate::com::ErrorCode m_code{swupdate::com::ErrorCode::Ok};
};

class FuncCancelAsRevertReq : public swupdate::com::Message
{
public:
    explicit FuncCancelAsRevertReq(const Artifact& artifact)
        : Message(swupdate::com::MsgId::kFuncCancelAsRevert)
        , m_artifact(artifact)
    {
    }

private:
    Artifact m_artifact;
};

class FuncCancelAsRollbackReq : public swupdate::com::Message
{
public:
    FuncCancelAsRollbackReq(const Artifact& artifact, OtaPersistence::UCM_State)
        : Message(swupdate::com::MsgId::kFuncCancelAsRollback)
        , m_artifact(artifact)
    {
    }

private:
    Artifact m_artifact;
};

class FuncCancelAsRevertRes : public swupdate::com::Message
{
public:
    enum class RevertResultType : UInt8
    {
        kFailed = 0U,
        kSucceed,
    };

    FuncCancelAsRevertRes(ArtifactType artifactType,
                          RevertResultType result,
                          swupdate::com::ErrorCode errCode = swupdate::com::ErrorCode::Ok,
                          swupdate::com::SeqId seqId = 0U)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kFuncCancelAsRevert, seqId)
        , m_artifactType(artifactType)
        , m_result(result)
        , m_errorCode(errCode)
    {
    }

    ArtifactType getArtifactType() const { return m_artifactType; }
    RevertResultType getResult() const { return m_result; }
    swupdate::com::ErrorCode getErrCode() const { return m_errorCode; }

private:
    ArtifactType m_artifactType{ArtifactType::kMasterSoc};
    RevertResultType m_result{RevertResultType::kFailed};
    swupdate::com::ErrorCode m_errorCode{swupdate::com::ErrorCode::Ok};
};

class FuncCancelAsRollbackRes : public swupdate::com::Message
{
public:
    enum class RollbackResultType : UInt8
    {
        kFailed = 0U,
        kSucceed,
    };

    FuncCancelAsRollbackRes(ArtifactType artifactType,
                            RollbackResultType result,
                            swupdate::com::ErrorCode errCode = swupdate::com::ErrorCode::Ok,
                            swupdate::com::SeqId seqId = 0U)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kFuncCancelAsRollback, seqId)
        , m_artifactType(artifactType)
        , m_result(result)
        , m_errorCode(errCode)
    {
    }

    ArtifactType getArtifactType() const { return m_artifactType; }
    RollbackResultType getResult() const { return m_result; }
    swupdate::com::ErrorCode getErrCode() const { return m_errorCode; }

private:
    ArtifactType m_artifactType{ArtifactType::kMasterSoc};
    RollbackResultType m_result{RollbackResultType::kFailed};
    swupdate::com::ErrorCode m_errorCode{swupdate::com::ErrorCode::Ok};
};

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif
