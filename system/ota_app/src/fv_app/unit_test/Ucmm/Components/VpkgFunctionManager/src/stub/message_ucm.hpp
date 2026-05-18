#ifndef UCMM_VPKGFUNCTIONMANAGER_MESSAGE_UCM_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_MESSAGE_UCM_STUB_HPP

#include "typesdefine.hpp"
#include "aratypes.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

using UcmSubList = Vector<String>;

class UcmActivateReq : public swupdate::com::Message
{
public:
    explicit UcmActivateReq(UcmId id = {})
        : Message(swupdate::com::MsgId::kPmActivate)
        , m_ucmId(std::move(id))
    {
    }

private:
    UcmId m_ucmId{};
};

class UcmActivateRes : public swupdate::com::Message
{
public:
    explicit UcmActivateRes(UcmId id = {})
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kPmActivate)
        , m_ucmId(std::move(id))
    {
    }

    UcmId getUcmId() const { return m_ucmId; }

private:
    UcmId m_ucmId{};
};

class UcmCurrentStatusInd : public swupdate::com::Message
{
public:
    UcmCurrentStatusInd(UcmId id = {}, ARATypes::PackageManagerStatusType st = ARATypes::PackageManagerStatusType::kIdle)
        : Message(swupdate::com::MsgType::kEvtInd, swupdate::com::MsgId::kPmCurrentStatus)
        , m_ucmId(std::move(id))
        , m_status(st)
    {
    }

    UcmId getUcmId() const { return m_ucmId; }
    ARATypes::PackageManagerStatusType getCurrentStatus() const { return m_status; }

private:
    UcmId m_ucmId{};
    ARATypes::PackageManagerStatusType m_status{ARATypes::PackageManagerStatusType::kIdle};
};

class UcmTransferStartReq : public swupdate::com::Message
{
public:
    UcmTransferStartReq(UcmId id = {}, Double size = 0.0)
        : Message(swupdate::com::MsgId::kPmTransferStart)
        , m_ucmId(std::move(id))
        , m_size(size)
    {
    }

private:
    UcmId m_ucmId{};
    Double m_size{0.0};
};

class UcmTransferStartRes : public swupdate::com::Message
{
public:
    explicit UcmTransferStartRes(ARATypes::TransferIdType id = {})
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kPmTransferStart)
        , m_id(std::move(id))
    {
    }

    ARATypes::TransferIdType getId() const { return m_id; }

private:
    ARATypes::TransferIdType m_id{};
};

class UcmTransferDataReq : public swupdate::com::Message
{
public:
    UcmTransferDataReq(UcmId id = {}, ARATypes::TransferIdType tid = {}, Vector<UInt8> data = {}, UInt64 block = 0U)
        : Message(swupdate::com::MsgId::kPmTransferData)
        , m_ucmId(std::move(id))
        , m_tid(std::move(tid))
        , m_data(std::move(data))
        , m_block(block)
    {
    }

private:
    UcmId m_ucmId{};
    ARATypes::TransferIdType m_tid{};
    Vector<UInt8> m_data{};
    UInt64 m_block{0U};
};

class UcmTransferDataRes : public swupdate::com::Message
{
public:
    UcmTransferDataRes()
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kPmTransferData)
    {
    }
};

class UcmTransferExitReq : public swupdate::com::Message
{
public:
    UcmTransferExitReq(UcmId id = {}, ARATypes::TransferIdType tid = {})
        : Message(swupdate::com::MsgId::kPmTransferExit)
        , m_ucmId(std::move(id))
        , m_tid(std::move(tid))
    {
    }

private:
    UcmId m_ucmId{};
    ARATypes::TransferIdType m_tid{};
};

class UcmTransferExitRes : public swupdate::com::Message
{
public:
    UcmTransferExitRes()
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kPmTransferExit)
    {
    }
};

class UcmDeleteTransferReq : public swupdate::com::Message
{
public:
    UcmDeleteTransferReq(UcmId id = {}, ARATypes::TransferIdType tid = {})
        : Message(swupdate::com::MsgId::kPmDeleteTransfer)
        , m_ucmId(std::move(id))
        , m_tid(std::move(tid))
    {
    }

private:
    UcmId m_ucmId{};
    ARATypes::TransferIdType m_tid{};
};

class UcmDeleteTransferRes : public swupdate::com::Message
{
public:
    UcmDeleteTransferRes()
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kPmDeleteTransfer)
    {
    }
};

class UcmProcessSwPackageReq : public swupdate::com::Message
{
public:
    UcmProcessSwPackageReq(UcmId id = {}, ARATypes::TransferIdType tid = {})
        : Message(swupdate::com::MsgId::kPmProcessSwPackage)
        , m_ucmId(std::move(id))
        , m_tid(std::move(tid))
    {
    }

private:
    UcmId m_ucmId{};
    ARATypes::TransferIdType m_tid{};
};

class UcmProcessSwPackageRes : public swupdate::com::Message
{
public:
    UcmProcessSwPackageRes()
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kPmProcessSwPackage)
    {
    }
};

class UcmGetSwProcessProgressReq : public swupdate::com::Message
{
public:
    UcmGetSwProcessProgressReq(UcmId id = {}, ARATypes::TransferIdType tid = {})
        : Message(swupdate::com::MsgId::kPmGetSwProcessProgress)
        , m_ucmId(std::move(id))
        , m_tid(std::move(tid))
    {
    }

private:
    UcmId m_ucmId{};
    ARATypes::TransferIdType m_tid{};
};

class UcmGetSwProcessProgressRes : public swupdate::com::Message
{
public:
    explicit UcmGetSwProcessProgressRes(UInt8 p = 0U)
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kPmGetSwProcessProgress)
        , m_progress(p)
    {
    }

    UInt8 getProgress() const { return m_progress; }

private:
    UInt8 m_progress{0U};
};

class UcmRevertProcessedSwPackagesReq : public swupdate::com::Message
{
public:
    explicit UcmRevertProcessedSwPackagesReq(UcmId id = {})
        : Message(swupdate::com::MsgId::kPmRevertProcessedSwPackages)
        , m_ucmId(std::move(id))
    {
    }

private:
    UcmId m_ucmId{};
};

class UcmRevertProcessedSwPackagesRes : public swupdate::com::Message
{
public:
    explicit UcmRevertProcessedSwPackagesRes(UcmId id = {})
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kPmRevertProcessedSwPackages)
        , m_ucmId(std::move(id))
    {
    }

    UcmId getUcmId() const { return m_ucmId; }

private:
    UcmId m_ucmId{};
};

class UcmRollbackReq : public swupdate::com::Message
{
public:
    explicit UcmRollbackReq(UcmId id = {})
        : Message(swupdate::com::MsgId::kPmRollback)
        , m_ucmId(std::move(id))
    {
    }

private:
    UcmId m_ucmId{};
};

class UcmRollbackRes : public swupdate::com::Message
{
public:
    explicit UcmRollbackRes(UcmId id = {})
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kPmRollback)
        , m_ucmId(std::move(id))
    {
    }

    UcmId getUcmId() const { return m_ucmId; }

private:
    UcmId m_ucmId{};
};

class UcmFinishReq : public swupdate::com::Message
{
public:
    explicit UcmFinishReq(UcmId id = {})
        : Message(swupdate::com::MsgId::kPmFinish)
        , m_ucmId(std::move(id))
    {
    }

private:
    UcmId m_ucmId{};
};

class UcmFinishRes : public swupdate::com::Message
{
public:
    explicit UcmFinishRes(UcmId id = {})
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kPmFinish)
        , m_ucmId(std::move(id))
    {
    }

    UcmId getUcmId() const { return m_ucmId; }

private:
    UcmId m_ucmId{};
};

class UcmGetUpgradeResultReq : public swupdate::com::Message
{
public:
    explicit UcmGetUpgradeResultReq(UcmSubList subList = {})
        : Message(swupdate::com::MsgId::kPmGetUpgradeResult)
        , m_subList(std::move(subList))
    {
    }

private:
    UcmSubList m_subList{};
};

class UcmGetUpgradeResultRes : public swupdate::com::Message
{
public:
    explicit UcmGetUpgradeResultRes(ARATypes::UpgradeResultsType results = {})
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kPmGetUpgradeResult)
        , m_results(std::move(results))
    {
    }

    ARATypes::UpgradeResultsType getResults() const { return m_results; }

private:
    ARATypes::UpgradeResultsType m_results{};
};

class UcmGetHistoryReq : public swupdate::com::Message
{
public:
    UcmGetHistoryReq(UcmSubList subList = {}, UInt64 ge = 0U, UInt64 lt = 0U)
        : Message(swupdate::com::MsgId::kPmGetHistory)
        , m_subList(std::move(subList))
        , m_ge(ge)
        , m_lt(lt)
    {
    }

private:
    UcmSubList m_subList{};
    UInt64 m_ge{0U};
    UInt64 m_lt{0U};
};

class UcmGetHistoryRes : public swupdate::com::Message
{
public:
    explicit UcmGetHistoryRes(ARATypes::CampaignHistoryType history = {})
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kPmGetHistory)
        , m_history(std::move(history))
    {
    }

    ARATypes::CampaignHistoryType getHistory() const { return m_history; }

private:
    ARATypes::CampaignHistoryType m_history{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
