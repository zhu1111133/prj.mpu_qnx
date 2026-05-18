#ifndef UCMM_VPKGFUNCTIONMANAGER_MESSAGE_FUN_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_MESSAGE_FUN_STUB_HPP

#include "aratypes.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

class CancelAsRevertInd : public swupdate::com::Message
{
public:
    CancelAsRevertInd()
        : Message(swupdate::com::MsgType::kEvtInd, swupdate::com::MsgId::kFuncCancelAsRevert)
    {
    }
};

class CancelAsRollbackInd : public swupdate::com::Message
{
public:
    explicit CancelAsRollbackInd(bool req = false)
        : Message(swupdate::com::MsgType::kEvtInd, swupdate::com::MsgId::kFuncCancelAsRollback)
        , m_req(req)
    {
    }

    bool GetCancelRequired() const { return m_req; }

private:
    bool m_req{false};
};

class VehicleCheckDoneInd : public swupdate::com::Message
{
public:
    explicit VehicleCheckDoneInd(bool r)
        : Message(swupdate::com::MsgType::kEvtInd, swupdate::com::MsgId::kVdaAllowCampaign)
        , m_result(r)
    {
    }

    bool getCheckResult() const { return m_result; }

private:
    bool m_result{false};
};

class RollbackDoneInd : public swupdate::com::Message
{
public:
    explicit RollbackDoneInd(bool r)
        : Message(swupdate::com::MsgType::kEvtInd, swupdate::com::MsgId::kVpmRollback)
        , m_result(r)
    {
    }

    bool getCheckResult() const { return m_result; }

private:
    bool m_result{false};
};

class AllStepDoneInd : public swupdate::com::Message
{
public:
    explicit AllStepDoneInd(bool rollback)
        : Message(swupdate::com::MsgType::kEvtInd, swupdate::com::MsgId::kFuncUpdateResult)
        , m_rollback(rollback)
    {
    }

    bool getRollbackRequired() const { return m_rollback; }

private:
    bool m_rollback{false};
};

class CampaignCmpVpInd : public swupdate::com::Message
{
public:
    CampaignCmpVpInd()
        : Message(swupdate::com::MsgType::kEvtInd, swupdate::com::MsgId::kCampaignCmpVp)
    {
    }
};

class CheckVPackageInd : public swupdate::com::Message
{
public:
    CheckVPackageInd(UInt64 expectedBytes, UInt64 receivedBytes, UInt64 expectedBlock)
        : Message(swupdate::com::MsgType::kEvtInd, swupdate::com::MsgId::kCheckVPackage)
        , m_expectedBytes(expectedBytes)
        , m_receivedBytes(receivedBytes)
        , m_expectedBlock(expectedBlock)
    {
    }

    UInt64 getExpectedBytes() const { return m_expectedBytes; }
    UInt64 getReceivedBytes() const { return m_receivedBytes; }
    UInt64 getExpectedBlock() const { return m_expectedBlock; }

private:
    UInt64 m_expectedBytes{0U};
    UInt64 m_receivedBytes{0U};
    UInt64 m_expectedBlock{0U};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
