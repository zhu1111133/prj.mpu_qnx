#ifndef UCMM_VPKGFUNCTIONMANAGER_MESSAGE_VPM_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_MESSAGE_VPM_STUB_HPP

#include "aratypes.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

class VpmTransferVehiclePackageReq : public swupdate::com::Message
{
public:
    explicit VpmTransferVehiclePackageReq(UInt64 size = 0U)
        : Message(swupdate::com::MsgId::kVpmTransferVehiclePackage)
        , m_size(size)
    {
    }

    UInt64 getSize() const { return m_size; }

private:
    UInt64 m_size{0U};
};

class VpmTransferVehiclePackageRes : public swupdate::com::Message
{
public:
    explicit VpmTransferVehiclePackageRes(ARATypes::TransferIdType id = {})
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmTransferVehiclePackage)
        , m_id(std::move(id))
    {
    }

    ARATypes::TransferIdType getId() const { return m_id; }

private:
    ARATypes::TransferIdType m_id{};
};

class VpmTransferStartReq : public swupdate::com::Message
{
public:
    explicit VpmTransferStartReq(SwNameType swname = {})
        : Message(swupdate::com::MsgId::kVpmTransferStart)
        , m_swname(std::move(swname))
    {
    }

    SwNameType getSoftwarePackageName() const { return m_swname; }

private:
    SwNameType m_swname{};
};

class VpmTransferStartRes : public swupdate::com::Message
{
public:
    explicit VpmTransferStartRes(ARATypes::TransferIdType id = {})
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmTransferStart)
        , m_id(std::move(id))
    {
    }

private:
    ARATypes::TransferIdType m_id{};
};

class VpmTransferDataReq : public swupdate::com::Message
{
public:
    VpmTransferDataReq(ARATypes::TransferIdType id = {}, Vector<UInt8> data = {}, UInt64 block = 0U)
        : Message(swupdate::com::MsgId::kVpmTransferData)
        , m_id(std::move(id))
        , m_data(std::move(data))
        , m_block(block)
    {
    }

    ARATypes::TransferIdType getId() const { return m_id; }
    Vector<UInt8> getData() const { return m_data; }
    UInt64 getBlockCounter() const { return m_block; }

private:
    ARATypes::TransferIdType m_id{};
    Vector<UInt8> m_data{};
    UInt64 m_block{0U};
};

class VpmTransferDataRes : public swupdate::com::Message
{
public:
    VpmTransferDataRes()
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmTransferData)
    {
    }
};

class VpmTransferExitReq : public swupdate::com::Message
{
public:
    explicit VpmTransferExitReq(ARATypes::TransferIdType id = {})
        : Message(swupdate::com::MsgId::kVpmTransferExit)
        , m_id(std::move(id))
    {
    }

    ARATypes::TransferIdType getId() const { return m_id; }

private:
    ARATypes::TransferIdType m_id{};
};

class VpmTransferExitRes : public swupdate::com::Message
{
public:
    VpmTransferExitRes()
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmTransferExit)
    {
    }
};

class VpmDeleteTransferReq : public swupdate::com::Message
{
public:
    explicit VpmDeleteTransferReq(ARATypes::TransferIdType id = {})
        : Message(swupdate::com::MsgId::kVpmDeleteTransfer)
        , m_id(std::move(id))
    {
    }

    ARATypes::TransferIdType getId() const { return m_id; }

private:
    ARATypes::TransferIdType m_id{};
};

class VpmDeleteTransferRes : public swupdate::com::Message
{
public:
    VpmDeleteTransferRes()
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmDeleteTransfer)
    {
    }
};

class VpmRequestedPackageReq : public swupdate::com::Message
{
public:
    explicit VpmRequestedPackageReq(ARATypes::SwNameVersionType sw)
        : Message(swupdate::com::MsgType::kEvtReq, swupdate::com::MsgId::kVpmRequestedPackage)
        , m_sw(std::move(sw))
    {
    }

private:
    ARATypes::SwNameVersionType m_sw{};
};

class VpmActivateReq : public swupdate::com::Message
{
public:
    VpmActivateReq()
        : Message(swupdate::com::MsgId::kVpmActivate)
    {
    }
};

class VpmCancelReq : public swupdate::com::Message
{
public:
    explicit VpmCancelReq(ARATypes::TransferIdType id = {})
        : Message(swupdate::com::MsgId::kVpmCancel)
        , m_id(std::move(id))
    {
    }

    ARATypes::TransferIdType getId() const { return m_id; }

private:
    ARATypes::TransferIdType m_id{};
};

class VpmRevertReq : public swupdate::com::Message
{
public:
    VpmRevertReq()
        : Message(swupdate::com::MsgId::kVpmRevert)
    {
    }
};

class VpmActivateRes : public swupdate::com::Message
{
public:
    VpmActivateRes()
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmActivate)
    {
    }
};

class VpmRevertRes : public swupdate::com::Message
{
public:
    VpmRevertRes()
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmRevert)
    {
    }
};

class VpmRollbackRes : public swupdate::com::Message
{
public:
    VpmRollbackRes()
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmRollback)
    {
    }
};

class VpmFinishRes : public swupdate::com::Message
{
public:
    VpmFinishRes()
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmFinish)
    {
    }
};

class VpmTransferStateReq : public swupdate::com::Message
{
public:
    explicit VpmTransferStateReq(ARATypes::TransferStateType state)
        : Message(swupdate::com::MsgType::kEvtReq, swupdate::com::MsgId::kVpmTransferState)
        , m_state(state)
    {
    }

private:
    ARATypes::TransferStateType m_state{ARATypes::TransferStateType::kIdle};
};

class VpmSafetyConditionsReq : public swupdate::com::Message
{
public:
    explicit VpmSafetyConditionsReq(ARATypes::SafetyConditionsVectorType conditions)
        : Message(swupdate::com::MsgType::kEvtReq, swupdate::com::MsgId::kVpmSafetyConditions)
        , m_conditions(std::move(conditions))
    {
    }

private:
    ARATypes::SafetyConditionsVectorType m_conditions{};
};

class VpmGetUpgradeResultRes : public swupdate::com::Message
{
public:
    explicit VpmGetUpgradeResultRes(ARATypes::UpgradeResultsType results)
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmGetUpgradeResult)
        , m_results(std::move(results))
    {
    }

private:
    ARATypes::UpgradeResultsType m_results{};
};

class VpmGetCampaignHistoryReq : public swupdate::com::Message
{
public:
    VpmGetCampaignHistoryReq(UInt64 ge = 0U, UInt64 lt = 0U)
        : Message(swupdate::com::MsgId::kVpmGetCampaignHistory)
        , m_ge(ge)
        , m_lt(lt)
    {
    }

    UInt64 getTimestampGE() const { return m_ge; }
    UInt64 getTimestampLT() const { return m_lt; }

private:
    UInt64 m_ge{0U};
    UInt64 m_lt{0U};
};

class VpmGetCampaignHistoryRes : public swupdate::com::Message
{
public:
    explicit VpmGetCampaignHistoryRes(ARATypes::CampaignHistoryType history)
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVpmGetCampaignHistory)
        , m_history(std::move(history))
    {
    }

private:
    ARATypes::CampaignHistoryType m_history{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
