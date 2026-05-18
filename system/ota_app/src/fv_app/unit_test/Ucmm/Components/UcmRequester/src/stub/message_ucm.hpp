#ifndef UCMM_UCMREQUESTER_MESSAGE_UCM_STUB_HPP
#define UCMM_UCMREQUESTER_MESSAGE_UCM_STUB_HPP

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

using UcmIdList = Vector<UcmId>;

class UcmTransferStartReq : public swupdate::com::Message
{
public:
    UcmTransferStartReq(const UcmId& id = UcmId{}, std::uint64_t size = 0U)
        : Message(swupdate::com::MsgId::kPmTransferStart)
        , m_ucmId(id)
        , m_size(size)
    {
    }

    const UcmId& getUcmId() const { return m_ucmId; }
    std::uint64_t getSize() const { return m_size; }

private:
    UcmId m_ucmId{};
    std::uint64_t m_size{0U};
};

class UcmTransferStartRes : public swupdate::com::Message
{
public:
    explicit UcmTransferStartRes(const UcmId& id, TransferIdType tid = {})
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmTransferStart)
        , m_ucmId(id)
        , m_tid(std::move(tid))
    {
    }

private:
    UcmId m_ucmId{};
    TransferIdType m_tid{};
};

class UcmTransferDataReq : public swupdate::com::Message
{
public:
    UcmTransferDataReq(const UcmId& id = UcmId{}, TransferIdType tid = {}, ByteVectorType data = {}, std::uint64_t blockCounter = 0U)
        : Message(swupdate::com::MsgId::kPmTransferData)
        , m_ucmId(id)
        , m_id(std::move(tid))
        , m_data(std::move(data))
        , m_blockCounter(blockCounter)
    {
    }

    const UcmId& getUcmId() const { return m_ucmId; }
    TransferIdType getId() const { return m_id; }
    ByteVectorType getData() const { return m_data; }
    std::uint64_t getBlockCounter() const { return m_blockCounter; }

private:
    UcmId m_ucmId{};
    TransferIdType m_id{};
    ByteVectorType m_data{};
    std::uint64_t m_blockCounter{0U};
};

class UcmTransferDataRes : public swupdate::com::Message
{
public:
    explicit UcmTransferDataRes(const UcmId& id)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmTransferData)
        , m_ucmId(id)
    {
    }

private:
    UcmId m_ucmId{};
};

class UcmTransferExitReq : public swupdate::com::Message
{
public:
    UcmTransferExitReq(const UcmId& id = UcmId{}, TransferIdType tid = {})
        : Message(swupdate::com::MsgId::kPmTransferExit)
        , m_ucmId(id)
        , m_id(std::move(tid))
    {
    }

    const UcmId& getUcmId() const { return m_ucmId; }
    TransferIdType getId() const { return m_id; }

private:
    UcmId m_ucmId{};
    TransferIdType m_id{};
};

class UcmTransferExitRes : public swupdate::com::Message
{
public:
    explicit UcmTransferExitRes(const UcmId& id)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmTransferExit)
        , m_ucmId(id)
    {
    }

private:
    UcmId m_ucmId{};
};

class UcmProcessSwPackageReq : public swupdate::com::Message
{
public:
    UcmProcessSwPackageReq(const UcmId& id = UcmId{}, TransferIdType tid = {})
        : Message(swupdate::com::MsgId::kPmProcessSwPackage)
        , m_ucmId(id)
        , m_id(std::move(tid))
    {
    }

    const UcmId& getUcmId() const { return m_ucmId; }
    TransferIdType getId() const { return m_id; }

private:
    UcmId m_ucmId{};
    TransferIdType m_id{};
};

class UcmProcessSwPackageRes : public swupdate::com::Message
{
public:
    explicit UcmProcessSwPackageRes(const UcmId& id)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmProcessSwPackage)
        , m_ucmId(id)
    {
    }

private:
    UcmId m_ucmId{};
};

class UcmRevertProcessedSwPackagesReq : public swupdate::com::Message
{
public:
    explicit UcmRevertProcessedSwPackagesReq(const UcmId& id = UcmId{})
        : Message(swupdate::com::MsgId::kPmRevertProcessedSwPackages)
        , m_ucmId(id)
    {
    }

    const UcmId& getUcmId() const { return m_ucmId; }

private:
    UcmId m_ucmId{};
};

class UcmRevertProcessedSwPackagesRes : public swupdate::com::Message
{
public:
    explicit UcmRevertProcessedSwPackagesRes(const UcmId& id)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmRevertProcessedSwPackages)
        , m_ucmId(id)
    {
    }

private:
    UcmId m_ucmId{};
};

class UcmRollbackReq : public swupdate::com::Message
{
public:
    explicit UcmRollbackReq(const UcmId& id = UcmId{})
        : Message(swupdate::com::MsgId::kPmRollback)
        , m_ucmId(id)
    {
    }

    const UcmId& getUcmId() const { return m_ucmId; }

private:
    UcmId m_ucmId{};
};

class UcmRollbackRes : public swupdate::com::Message
{
public:
    explicit UcmRollbackRes(const UcmId& id)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmRollback)
        , m_ucmId(id)
    {
    }

private:
    UcmId m_ucmId{};
};

class UcmActivateReq : public swupdate::com::Message
{
public:
    explicit UcmActivateReq(const UcmId& id = UcmId{})
        : Message(swupdate::com::MsgId::kPmActivate)
        , m_ucmId(id)
    {
    }

    const UcmId& getUcmId() const { return m_ucmId; }

private:
    UcmId m_ucmId{};
};

class UcmActivateRes : public swupdate::com::Message
{
public:
    explicit UcmActivateRes(const UcmId& id)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmActivate)
        , m_ucmId(id)
    {
    }

private:
    UcmId m_ucmId{};
};

class UcmFinishReq : public swupdate::com::Message
{
public:
    explicit UcmFinishReq(const UcmId& id = UcmId{})
        : Message(swupdate::com::MsgId::kPmFinish)
        , m_ucmId(id)
    {
    }

    const UcmId& getUcmId() const { return m_ucmId; }

private:
    UcmId m_ucmId{};
};

class UcmFinishRes : public swupdate::com::Message
{
public:
    explicit UcmFinishRes(const UcmId& id)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmFinish)
        , m_ucmId(id)
    {
    }

private:
    UcmId m_ucmId{};
};

class UcmGetSwClusterInfoReq : public swupdate::com::Message
{
public:
    UcmGetSwClusterInfoReq()
        : Message(swupdate::com::MsgId::kPmGetSwClusterInfo)
    {
    }
};

class UcmGetSwClusterInfoRes : public swupdate::com::Message
{
public:
    UcmGetSwClusterInfoRes(const UcmId&, ARATypes::SwClusterInfoVectorType)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmGetSwClusterInfo)
    {
    }
};

class UcmGetSwClusterChangeInfoReq : public swupdate::com::Message
{
public:
    explicit UcmGetSwClusterChangeInfoReq(const UcmId& id = UcmId{})
        : Message(swupdate::com::MsgId::kPmGetSwClusterChangeInfo)
        , m_ucmId(id)
    {
    }

    const UcmId& getUcmId() const { return m_ucmId; }

private:
    UcmId m_ucmId{};
};

class UcmGetSwClusterChangeInfoRes : public swupdate::com::Message
{
public:
    UcmGetSwClusterChangeInfoRes(const UcmId&, ARATypes::SwClusterInfoVectorType = {})
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmGetSwClusterChangeInfo)
    {
    }
};

class UcmGetSwPackagesReq : public swupdate::com::Message
{
public:
    explicit UcmGetSwPackagesReq(const UcmId& id = UcmId{})
        : Message(swupdate::com::MsgId::kPmGetSwPackages)
        , m_ucmId(id)
    {
    }

    const UcmId& getUcmId() const { return m_ucmId; }

private:
    UcmId m_ucmId{};
};

class UcmGetSwPackagesRes : public swupdate::com::Message
{
public:
    UcmGetSwPackagesRes(const UcmId&, ARATypes::SwPackageInfoVectorType = {})
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmGetSwPackages)
    {
    }
};

class UcmDeleteTransferReq : public swupdate::com::Message
{
public:
    UcmDeleteTransferReq(const UcmId& id = UcmId{}, TransferIdType tid = {})
        : Message(swupdate::com::MsgId::kPmDeleteTransfer)
        , m_ucmId(id)
        , m_id(std::move(tid))
    {
    }

    const UcmId& getUcmId() const { return m_ucmId; }
    TransferIdType getId() const { return m_id; }

private:
    UcmId m_ucmId{};
    TransferIdType m_id{};
};

class UcmDeleteTransferRes : public swupdate::com::Message
{
public:
    explicit UcmDeleteTransferRes(const UcmId&)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmDeleteTransfer)
    {
    }
};

class UcmGetSwProcessProgressReq : public swupdate::com::Message
{
public:
    UcmGetSwProcessProgressReq(const UcmId& id = UcmId{}, TransferIdType tid = {})
        : Message(swupdate::com::MsgId::kPmGetSwProcessProgress)
        , m_ucmId(id)
        , m_id(std::move(tid))
    {
    }

    const UcmId& getUcmId() const { return m_ucmId; }
    TransferIdType getId() const { return m_id; }

private:
    UcmId m_ucmId{};
    TransferIdType m_id{};
};

class UcmGetSwProcessProgressRes : public swupdate::com::Message
{
public:
    UcmGetSwProcessProgressRes(const UcmId&, std::uint8_t = 0U)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmGetSwProcessProgress)
    {
    }
};

class UcmCancelReq : public swupdate::com::Message
{
public:
    UcmCancelReq(const UcmId& id = UcmId{}, TransferIdType tid = {})
        : Message(swupdate::com::MsgId::kPmCancel)
        , m_ucmId(id)
        , m_id(std::move(tid))
    {
    }

    const UcmId& getUcmId() const { return m_ucmId; }
    TransferIdType getId() const { return m_id; }

private:
    UcmId m_ucmId{};
    TransferIdType m_id{};
};

class UcmCancelRes : public swupdate::com::Message
{
public:
    explicit UcmCancelRes(const UcmId&)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmCancel)
    {
    }
};

class UcmGetHistoryReq : public swupdate::com::Message
{
public:
    explicit UcmGetHistoryReq(UcmIdList ids = {})
        : Message(swupdate::com::MsgId::kPmGetHistory)
        , m_ids(std::move(ids))
    {
    }

    UcmIdList getUcmIds() const { return m_ids; }
    std::uint64_t getTimestampGE() const { return 0U; }
    std::uint64_t getTimestampLT() const { return 0U; }

private:
    UcmIdList m_ids{};
};

class UcmGetHistoryRes : public swupdate::com::Message
{
public:
    explicit UcmGetHistoryRes(const CampaignHistoryType&)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmGetHistory)
    {
    }
};

class UcmGetUpgradeResultReq : public swupdate::com::Message
{
public:
    explicit UcmGetUpgradeResultReq(UcmIdList ids = {})
        : Message(swupdate::com::MsgId::kPmGetUpgradeResult)
        , m_ids(std::move(ids))
    {
    }

    UcmIdList getUcmIds() const { return m_ids; }

private:
    UcmIdList m_ids{};
};

class UcmGetUpgradeResultRes : public swupdate::com::Message
{
public:
    explicit UcmGetUpgradeResultRes(ARATypes::UpgradeResultVectorType)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmGetUpgradeResult)
    {
    }
};

class UcmCurrentStatusInd : public swupdate::com::Message
{
public:
    UcmCurrentStatusInd(const UcmId&, ARATypes::PackageManagerStatusType)
        : Message(MsgType::kEvtInd, swupdate::com::MsgId::kPmCurrentStatus)
    {
    }
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
