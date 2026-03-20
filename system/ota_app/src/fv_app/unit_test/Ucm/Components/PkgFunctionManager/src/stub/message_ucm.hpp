#ifndef PKGFUNCTIONMANAGER_MESSAGE_UCM_STUB_HPP
#define PKGFUNCTIONMANAGER_MESSAGE_UCM_STUB_HPP

#include "test_types.hpp"

namespace bosch
{
namespace bsw
{
namespace ucm
{

class UcmGetUpgradeResultReq : public swupdate::com::Message
{
public:
    UcmGetUpgradeResultReq()
        : Message(swupdate::com::MsgId::kPmGetUpgradeResult)
    {
    }
};

class UcmTransferStartReq : public swupdate::com::Message
{
public:
    UcmTransferStartReq()
        : Message(swupdate::com::MsgId::kPmTransferStart)
    {
    }
};

class UcmTransferStartRes : public swupdate::com::Message
{
public:
    explicit UcmTransferStartRes(Bool)
        : Message(swupdate::com::MsgId::kPmTransferStart)
    {
    }
};

class UcmTransferDataReq : public swupdate::com::Message
{
public:
    UcmTransferDataReq(UInt64 blockCounter = 0U, const Vector<UInt8>& data = {})
        : Message(swupdate::com::MsgId::kPmTransferData)
        , m_blockCounter(blockCounter)
        , m_data(data)
    {
    }

    UInt64 getBlockCounter() const { return m_blockCounter; }
    const Vector<UInt8>& getData() const { return m_data; }

private:
    UInt64 m_blockCounter{0U};
    Vector<UInt8> m_data{};
};

class UcmTransferDataRes : public swupdate::com::Message
{
public:
    explicit UcmTransferDataRes(Bool)
        : Message(swupdate::com::MsgId::kPmTransferData)
    {
    }

    void setErrCode(swupdate::com::ErrorCode errCode)
    {
        m_errCode = errCode;
    }

private:
    swupdate::com::ErrorCode m_errCode{swupdate::com::ErrorCode::Ok};
};

class UcmTransferExitReq : public swupdate::com::Message
{
public:
    UcmTransferExitReq()
        : Message(swupdate::com::MsgId::kPmTransferExit)
    {
    }
};

class UcmTransferExitRes : public swupdate::com::Message
{
public:
    UcmTransferExitRes()
        : Message(swupdate::com::MsgId::kPmTransferExit)
    {
    }
};

class UcmProcessSwPackageReq : public swupdate::com::Message
{
public:
    UcmProcessSwPackageReq()
        : Message(swupdate::com::MsgId::kPmProcessSwPackage)
    {
    }
};

class UcmProcessSwPackageRes : public swupdate::com::Message
{
public:
    explicit UcmProcessSwPackageRes(Bool)
        : Message(swupdate::com::MsgId::kPmProcessSwPackage)
    {
    }

    void setErrCode(swupdate::com::ErrorCode errCode)
    {
        m_errCode = errCode;
    }

private:
    swupdate::com::ErrorCode m_errCode{swupdate::com::ErrorCode::Ok};
};

class UcmGetUpgradeResultRes : public swupdate::com::Message
{
public:
    explicit UcmGetUpgradeResultRes(swupdate::com::UpgradeResultType)
        : Message(swupdate::com::MsgId::kPmGetUpgradeResult)
    {
    }
};

class UcmActivateReq : public swupdate::com::Message
{
public:
    UcmActivateReq()
        : Message(swupdate::com::MsgId::kPmActivate)
    {
    }
};

class UcmActivateRes : public swupdate::com::Message
{
public:
    explicit UcmActivateRes(Bool)
        : Message(swupdate::com::MsgId::kPmActivate)
    {
    }
};

class UcmFinishReq : public swupdate::com::Message
{
public:
    UcmFinishReq()
        : Message(swupdate::com::MsgId::kPmFinish)
    {
    }
};

class UcmFinishRes : public swupdate::com::Message
{
public:
    explicit UcmFinishRes(Bool)
        : Message(swupdate::com::MsgId::kPmFinish)
    {
    }
};

class UcmRollbackReq : public swupdate::com::Message
{
public:
    UcmRollbackReq()
        : Message(swupdate::com::MsgId::kPmRollback)
    {
    }
};

class UcmRevertProcessedSwPackagesReq : public swupdate::com::Message
{
public:
    UcmRevertProcessedSwPackagesReq()
        : Message(swupdate::com::MsgId::kPmRevertProcessedSwPackages)
    {
    }
};

class UcmRevertProcessedSwPackagesRes : public swupdate::com::Message
{
public:
    explicit UcmRevertProcessedSwPackagesRes(Bool)
        : Message(swupdate::com::MsgId::kPmRevertProcessedSwPackages)
    {
    }
};

class UcmRollbackRes : public swupdate::com::Message
{
public:
    explicit UcmRollbackRes(Bool)
        : Message(swupdate::com::MsgId::kPmRollback)
    {
    }
};

class UcmUpgradeResultNotify : public swupdate::com::Message
{
public:
    UcmUpgradeResultNotify(swupdate::com::UpgradeResultType,
                           swupdate::com::ErrorCode,
                           UInt8)
        : Message(swupdate::com::MsgId::kPmCurrentStatus)
    {
    }
};

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif
