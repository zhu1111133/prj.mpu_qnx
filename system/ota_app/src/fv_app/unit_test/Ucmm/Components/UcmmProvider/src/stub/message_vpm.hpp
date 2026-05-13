#ifndef UCMM_PROVIDER_MESSAGE_VPM_STUB_HPP
#define UCMM_PROVIDER_MESSAGE_VPM_STUB_HPP

#include "typesdefine.hpp"
#include "ara/ara_ucm_ucmm_includes.h"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

class VpmSwPackageInventoryReq : public swupdate::com::Message
{
public:
    explicit VpmSwPackageInventoryReq(ara::ucm::vpkgmgr::SwNameVersionVectorType)
        : Message(swupdate::com::MsgId::kVpmTransferStart)
    {
    }
};

class VpmGetSwClusterInfoReq : public swupdate::com::Message
{
public:
    VpmGetSwClusterInfoReq()
        : Message(swupdate::com::MsgId::kVpmTransferStart)
    {
    }
};

class VpmGetSwPackagesReq : public swupdate::com::Message
{
public:
    VpmGetSwPackagesReq()
        : Message(swupdate::com::MsgId::kVpmTransferStart)
    {
    }
};

class VpmTransferStartReq : public swupdate::com::Message
{
public:
    explicit VpmTransferStartReq(ara::ucm::vpkgmgr::SwNameType)
        : Message(swupdate::com::MsgId::kVpmTransferStart)
    {
    }
};

class VpmTransferVehiclePackageReq : public swupdate::com::Message
{
public:
    explicit VpmTransferVehiclePackageReq(uint64_t)
        : Message(swupdate::com::MsgId::kVpmTransferVehiclePackage)
    {
    }
};

class VpmTransferDataReq : public swupdate::com::Message
{
public:
    VpmTransferDataReq(ara::ucm::vpkgmgr::TransferIdType,
                       ara::ucm::vpkgmgr::ByteVectorType,
                       uint64_t)
        : Message(swupdate::com::MsgId::kVpmTransferData)
    {
    }
};

class VpmTransferExitReq : public swupdate::com::Message
{
public:
    explicit VpmTransferExitReq(ara::ucm::vpkgmgr::TransferIdType)
        : Message(swupdate::com::MsgId::kVpmTransferExit)
    {
    }
};

class VpmDeleteTransferReq : public swupdate::com::Message
{
public:
    explicit VpmDeleteTransferReq(ara::ucm::vpkgmgr::TransferIdType)
        : Message(swupdate::com::MsgId::kVpmTransferExit)
    {
    }
};

class VpmCancelReq : public swupdate::com::Message
{
public:
    explicit VpmCancelReq(ara::ucm::vpkgmgr::TransferIdType)
        : Message(swupdate::com::MsgId::kVpmTransferExit)
    {
    }
};

class VpmGetCampaignHistoryReq : public swupdate::com::Message
{
public:
    VpmGetCampaignHistoryReq(uint64_t, uint64_t)
        : Message(swupdate::com::MsgId::kVpmGetCampaignHistory)
    {
    }
};

class VpmAllowCampaignReq : public swupdate::com::Message
{
public:
    VpmAllowCampaignReq()
        : Message(swupdate::com::MsgId::kVpmGetCampaignHistory)
    {
    }
};

class VpmCancelCampaignReq : public swupdate::com::Message
{
public:
    explicit VpmCancelCampaignReq(bool)
        : Message(swupdate::com::MsgId::kVpmGetCampaignHistory)
    {
    }
};

class VpmGetUpgradeResultReq : public swupdate::com::Message
{
public:
    VpmGetUpgradeResultReq()
        : Message(swupdate::com::MsgId::kVpmGetUpgradeResult)
    {
    }
};

class VpmActivateReq : public swupdate::com::Message
{
public:
    VpmActivateReq()
        : Message(swupdate::com::MsgId::kVpmActivate)
    {
    }
};

class VpmFinishReq : public swupdate::com::Message
{
public:
    VpmFinishReq()
        : Message(swupdate::com::MsgId::kVpmFinish)
    {
    }
};

class VpmRevertReq : public swupdate::com::Message
{
public:
    VpmRevertReq()
        : Message(swupdate::com::MsgId::kVpmRevert)
    {
    }
};

class VpmRollbackReq : public swupdate::com::Message
{
public:
    VpmRollbackReq()
        : Message(swupdate::com::MsgId::kVpmRollback)
    {
    }
};

class VpmTransferStartRes : public swupdate::com::Message
{
public:
    explicit VpmTransferStartRes(const ara::ucm::vpkgmgr::TransferIdType& tid = {})
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmTransferStart)
        , m_tid(tid)
    {
    }

    ara::ucm::vpkgmgr::TransferIdType getTransferId() const { return m_tid; }

private:
    ara::ucm::vpkgmgr::TransferIdType m_tid{};
};

class VpmTransferVehiclePackageRes : public swupdate::com::Message
{
public:
    explicit VpmTransferVehiclePackageRes(const ara::ucm::vpkgmgr::TransferIdType& tid = {})
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmTransferVehiclePackage)
        , m_tid(tid)
    {
    }

    ara::ucm::vpkgmgr::TransferIdType getTransferId() const { return m_tid; }

private:
    ara::ucm::vpkgmgr::TransferIdType m_tid{};
};

class VpmGetCampaignHistoryRes : public swupdate::com::Message
{
public:
    explicit VpmGetCampaignHistoryRes(const ara::ucm::vpkgmgr::CampaignHistoryType& h = {})
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmGetCampaignHistory)
        , m_history(h)
    {
    }

    const ara::ucm::vpkgmgr::CampaignHistoryType& GetCampaignHistory() const { return m_history; }

private:
    ara::ucm::vpkgmgr::CampaignHistoryType m_history{};
};

class VpmTransferStateReq : public swupdate::com::Message
{
public:
    explicit VpmTransferStateReq(ara::ucm::vpkgmgr::TransferStateType s = ara::ucm::vpkgmgr::TransferStateType::kIdle)
        : Message(swupdate::com::MsgType::kEvtReq, swupdate::com::MsgId::kVpmTransferState)
        , m_state(s)
    {
    }

    ara::ucm::vpkgmgr::TransferStateType GetTransferState() const { return m_state; }

private:
    ara::ucm::vpkgmgr::TransferStateType m_state{};
};

class VpmRequestedPackageReq : public swupdate::com::Message
{
public:
    explicit VpmRequestedPackageReq(const ara::ucm::vpkgmgr::SwNameVersionType& pkg = {})
        : Message(swupdate::com::MsgType::kEvtReq, swupdate::com::MsgId::kVpmRequestedPackage)
        , m_pkg(pkg)
    {
    }

    ara::ucm::vpkgmgr::SwNameVersionType GetRequestedPackage() const { return m_pkg; }

private:
    ara::ucm::vpkgmgr::SwNameVersionType m_pkg{};
};

class VpmSafetyConditionsReq : public swupdate::com::Message
{
public:
    explicit VpmSafetyConditionsReq(const ara::ucm::vpkgmgr::SafetyConditionsVectorType& c = {})
        : Message(swupdate::com::MsgType::kEvtReq, swupdate::com::MsgId::kVpmSafetyConditions)
        , m_conds(c)
    {
    }

    ara::ucm::vpkgmgr::SafetyConditionsVectorType getSafetyConditions() const { return m_conds; }

private:
    ara::ucm::vpkgmgr::SafetyConditionsVectorType m_conds{};
};

class VpmGetUpgradeResultRes : public swupdate::com::Message
{
public:
    explicit VpmGetUpgradeResultRes(const ara::ucm::vpkgmgr::UpgradeResultVectorType& r = {})
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmGetUpgradeResult)
        , m_results(r)
    {
    }

    ara::ucm::vpkgmgr::UpgradeResultVectorType getResults() const { return m_results; }

private:
    ara::ucm::vpkgmgr::UpgradeResultVectorType m_results{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
