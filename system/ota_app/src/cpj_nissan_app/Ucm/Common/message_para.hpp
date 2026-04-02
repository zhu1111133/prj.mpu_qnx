/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucm/Common/message_para.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef MESSAGEPARA_HPP
#define MESSAGEPARA_HPP

#include <vector>

#include "message.hpp"
#include "messageinfo.hpp"
#include "common_types.hpp"

namespace bosch
{
namespace bsw
{
namespace ucm
{
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;

class MessageParameter : public Message
{
public:
    explicit MessageParameter(const MessageInfo& msgInfo)
        : Message(msgInfo)
    {
    }

    /// Copy Semantics
    MessageParameter(const MessageParameter&) = default;
    /// Move Semantics
    MessageParameter(MessageParameter&& that) noexcept = delete;
    /// Copy Semantics
    MessageParameter& operator=(const MessageParameter& that) = default;
    /// Move Semantics
    MessageParameter& operator=(MessageParameter&&) = delete;
    ~MessageParameter() override {} /*PRQA S 2635, 0204 EOF*/
};

class ParameterStartUpdatingReq : public MessageParameter
{
public:
    explicit ParameterStartUpdatingReq(const Artifact& artifact, const String& paraZipFile = "", const String& paraManifestFile = "")
        : MessageParameter(MessageInfo(MsgType::kPrcReq, MsgId::kParameterProviderStartUpdating))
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

class ParameterStartUpdatingRes : public MessageParameter
{
public:
    explicit ParameterStartUpdatingRes(ArtifactType type, Bool result)
        : MessageParameter(MessageInfo(MsgType::kPrcRes, MsgId::kParameterProviderStartUpdating))
        , m_artifactType{type}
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

class ParameterStartFinishingReq : public MessageParameter
{
public:
    explicit ParameterStartFinishingReq(const Artifact& artifact)
        : MessageParameter(MessageInfo(MsgType::kPrcReq, MsgId::kParameterProviderStartFinishing))
        , m_artifact(artifact)
    {
    }

    Artifact getArtifact() const
    {
        return m_artifact;
    }

private:
    Artifact m_artifact;
};

class ParameterStartFinishingRes : public MessageParameter
{
public:
    explicit ParameterStartFinishingRes(ArtifactType artifactType, Bool result)
        : MessageParameter(MessageInfo(MsgType::kPrcRes, MsgId::kParameterProviderStartFinishing))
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

class ParameterCancelAsRevertReq : public MessageParameter
{
public:
    explicit ParameterCancelAsRevertReq(const Artifact& artifact)
        : MessageParameter(MessageInfo(MsgType::kPrcReq, MsgId::kParameterProviderCancelAsRevert))
        , m_artifact(artifact)
    {
    }

    Artifact getArtifact() const
    {
        return m_artifact;
    }

private:
    Artifact m_artifact;
};

class ParameterCancelAsRevertRes : public MessageParameter
{
public:
    explicit ParameterCancelAsRevertRes(ArtifactType artifactType, Bool result)
        : MessageParameter(MessageInfo(MsgType::kPrcRes, MsgId::kParameterProviderCancelAsRevert))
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

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
#endif  //MESSAGEPARA_HPP
