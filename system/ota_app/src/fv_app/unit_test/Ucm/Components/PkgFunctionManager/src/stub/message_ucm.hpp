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
    explicit UcmTransferStartRes(Bool result)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmTransferStart)
        , m_result(result)
    {
    }

    Bool getResult() const { return m_result; }

private:
    Bool m_result{false};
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

    UcmTransferDataReq(const Vector<UInt8>& data, UInt64 blockCounter)
        : UcmTransferDataReq(blockCounter, data)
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
    explicit UcmTransferDataRes(Bool result)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmTransferData)
        , m_result(result)
    {
    }

    void setErrCode(swupdate::com::ErrorCode errCode)
    {
        m_errCode = errCode;
    }

    Bool getResult() const { return m_result; }

private:
    Bool m_result{false};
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
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmTransferExit)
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
    explicit UcmProcessSwPackageRes(Bool result)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmProcessSwPackage)
        , m_result(result)
    {
    }

    void setErrCode(swupdate::com::ErrorCode errCode)
    {
        m_errCode = errCode;
    }

    Bool getResult() const { return m_result; }

private:
    Bool m_result{false};
    swupdate::com::ErrorCode m_errCode{swupdate::com::ErrorCode::Ok};
};

class UcmGetUpgradeResultRes : public swupdate::com::Message
{
public:
    explicit UcmGetUpgradeResultRes(swupdate::com::UpgradeResultType)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmGetUpgradeResult)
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
    explicit UcmActivateRes(Bool result)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmActivate)
        , m_result(result)
    {
    }

    Bool getResult() const { return m_result; }

private:
    Bool m_result{false};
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
    explicit UcmFinishRes(Bool result)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmFinish)
        , m_result(result)
    {
    }

    Bool getResult() const { return m_result; }

private:
    Bool m_result{false};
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
    explicit UcmRevertProcessedSwPackagesRes(Bool result)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmRevertProcessedSwPackages)
        , m_result(result)
    {
    }

    Bool getResult() const { return m_result; }

private:
    Bool m_result{false};
};

class UcmRollbackRes : public swupdate::com::Message
{
public:
    explicit UcmRollbackRes(Bool result)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kPmRollback)
        , m_result(result)
    {
    }

    Bool getResult() const { return m_result; }

private:
    Bool m_result{false};
};

class UcmUpgradeResultNotify : public swupdate::com::Message
{
public:
    UcmUpgradeResultNotify(swupdate::com::UpgradeResultType result,
                           swupdate::com::ErrorCode code,
                           UInt8 progress)
        : Message(swupdate::com::MsgId::kPmCurrentStatus)
        , m_result(result)
        , m_code(code)
        , m_progress(progress)
    {
    }

    swupdate::com::UpgradeResultType getResult() const { return m_result; }
    swupdate::com::ErrorCode getCode() const { return m_code; }
    UInt8 getProgress() const { return m_progress; }

private:
    swupdate::com::UpgradeResultType m_result{swupdate::com::UpgradeResultType::kIdle};
    swupdate::com::ErrorCode m_code{swupdate::com::ErrorCode::Ok};
    UInt8 m_progress{0U};
};

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif
