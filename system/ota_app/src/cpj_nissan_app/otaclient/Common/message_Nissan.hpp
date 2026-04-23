#ifndef MESSAGE_NISSAN_HPP
#define MESSAGE_NISSAN_HPP

#include "message.hpp"
#include "messageinfo.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;

using StateType = enum class NissanState 
{
    kIdle = 0x00,
    kInstallationInProgress = 0x01,
    kCopyingInProgress = 0x02,
    kVehicleConditionCheckInProgress = 0x03,
    kReadyForActivation = 0x04,
    kSwitchInProgress = 0x05,
    kRebootInProgress = 0x06,
    kComponentVersionCheckInProgress = 0x07,
    kConfigurationInstallInProgress = 0x0A,
    kActivationComplete = 0x0B,
    kErrorDetected = 0x80,
    kCancelInProgress = 0x81,
    kUpdateErrorDetected = 0x82,
    kRollBackInProgress = 0x83,
    kRollbackComplete = 0x84,
    kUnkown = 0xFF
};

class MessageNissan : public Message
{
public:
    explicit MessageNissan(const MessageInfo& msgInfo)
        : Message{msgInfo}
    {
    }
};

class NissanFotaSessionReq : public MessageNissan
{
public:
    explicit NissanFotaSessionReq()
        : MessageNissan{MessageInfo(MsgType::kPrcReq, MsgId::kNissanFotaSession)}
    {
    }
};

class NissanFotaSessionRes : public MessageNissan
{
public:
    explicit NissanFotaSessionRes(Bool result)
        : MessageNissan{MessageInfo(MsgType::kPrcRes, MsgId::kNissanFotaSession)}
        , m_result{result}
    {
    }
    Bool getFotaSessionRequestResult() const{
        return m_result;
    }
private:
    Bool m_result{true};
};

class NissanBackToIdleReq : public MessageNissan
{
public:
    explicit NissanBackToIdleReq()
        : MessageNissan{MessageInfo(MsgType::kPrcReq, MsgId::kNissanBackToIdle)}
    {
    }
};

class NissanBackToIdleRes : public MessageNissan
{
public:
    explicit NissanBackToIdleRes(Bool result)
        : MessageNissan{MessageInfo(MsgType::kPrcRes, MsgId::kNissanBackToIdle)}
        , m_result{result}
    {
    }
    Bool getBackToIdleRequestResult() const{
        return m_result;
    }
private:
    Bool m_result{true};
};

class NissanCancelRequestReq : public MessageNissan
{
public:
    explicit NissanCancelRequestReq()
        : MessageNissan{MessageInfo(MsgType::kPrcReq, MsgId::kNissanCancelRequest)}
    {
    }
};

class NissanCancelRequestRes : public MessageNissan
{
public:
    explicit NissanCancelRequestRes(Bool result)
        : MessageNissan{MessageInfo(MsgType::kPrcRes, MsgId::kNissanCancelRequest)}
        , m_result{result}
    {
    }
    Bool getCancelRequestResult() const{
        return m_result;
    }
private:
    Bool m_result{true};
};

class NissanInstallationCompleteReq : public MessageNissan
{
public:
    explicit NissanInstallationCompleteReq()
        : MessageNissan{MessageInfo(MsgType::kPrcReq, MsgId::kNissanInstallationComplete)}
    {
    }
};

class NissanInstallationCompleteRes : public MessageNissan
{
public:
    explicit NissanInstallationCompleteRes(Bool result)
        : MessageNissan{MessageInfo(MsgType::kPrcRes, MsgId::kNissanInstallationComplete)}
        , m_result{result}
    {
    }
    Bool getInstallationCompleteRequestResult() const{
        return m_result;
    }
private:
    Bool m_result{true};
};

class NissanActivationCompleteReq : public MessageNissan
{
public:
    explicit NissanActivationCompleteReq()
        : MessageNissan{MessageInfo(MsgType::kPrcReq, MsgId::kNissanActivationComplete)}
    {
    }
};

class NissanActivationCompleteRes : public MessageNissan
{
public:
    explicit NissanActivationCompleteRes(Bool result)
        : MessageNissan{MessageInfo(MsgType::kPrcRes, MsgId::kNissanActivationComplete)}
        , m_result{result}
    {
    }
    Bool getActivationCompleteRequestResult() const{
        return m_result;
    }
private:
    Bool m_result{true};
};

class NissanChangeToCopyingInProgressReq : public MessageNissan
{
public:
    explicit NissanChangeToCopyingInProgressReq()
        : MessageNissan{MessageInfo(MsgType::kPrcReq, MsgId::kNissanChangeToCopyingInProgress)}
    {
    }
};

class NissanChangeToCopyingInProgressRes : public MessageNissan
{
public:
    explicit NissanChangeToCopyingInProgressRes(Bool result)
        : MessageNissan{MessageInfo(MsgType::kPrcRes, MsgId::kNissanChangeToCopyingInProgress)}
        , m_result{result}
    {
    }
    Bool getChangeToCopyingInProgressRequestResult() const{
        return m_result;
    }
private:
    Bool m_result{true};
};

class NissanSwitchRequestReq : public MessageNissan
{
public:
    explicit NissanSwitchRequestReq()
        : MessageNissan{MessageInfo(MsgType::kPrcReq, MsgId::kNissanSwitchRequest)}
    {
    }
};

class NissanSwitchRequestRes : public MessageNissan
{
public:
    explicit NissanSwitchRequestRes(Bool result)
        : MessageNissan{MessageInfo(MsgType::kPrcRes, MsgId::kNissanSwitchRequest)}
        , m_result{result}
    {
    }
    Bool getSwitchRequestResult() const{
        return m_result;
    }
private:
    Bool m_result{true};
};

class NissanRebootRequestReq : public MessageNissan
{
public:
    explicit NissanRebootRequestReq()
        : MessageNissan{MessageInfo(MsgType::kPrcReq, MsgId::kNissanRebootRequest)}
    {
    }
};

class NissanRebootRequestRes : public MessageNissan
{
public:
    explicit NissanRebootRequestRes(Bool result)
        : MessageNissan{MessageInfo(MsgType::kPrcRes, MsgId::kNissanRebootRequest)}
        , m_result{result}
    {
    }
    Bool getRebootRequestResult() const{
        return m_result;
    }
private:
    Bool m_result{true};
};

class NissanDiagReprogrammingReq : public MessageNissan
{
public:
    explicit NissanDiagReprogrammingReq()
        : MessageNissan{MessageInfo(MsgType::kPrcReq, MsgId::kNissanDiagReprogrammingRequest)}
    {
    }
};

class NissanDiagReprogrammingRes : public MessageNissan
{
public:
    explicit NissanDiagReprogrammingRes(Bool result)
        : MessageNissan{MessageInfo(MsgType::kPrcRes, MsgId::kNissanDiagReprogrammingRequest)}
        , m_result{result}
    {
    }
    Bool getDiagReprogrammingRequestResult() const{
        return m_result;
    }
private:
    Bool m_result{true};
};

class NissanRollbackRequestReq : public MessageNissan
{
public:
    explicit NissanRollbackRequestReq()
        : MessageNissan{MessageInfo(MsgType::kPrcReq, MsgId::kNissanRollbackRequest)}
    {
    }
};

class NissanRollbackRequestRes : public MessageNissan
{
public:
    explicit NissanRollbackRequestRes(Bool result)
        : MessageNissan{MessageInfo(MsgType::kPrcRes, MsgId::kNissanRollbackRequest)}
        , m_result{result}
    {
    }
    Bool getRollbackRequestResult() const{
        return m_result;
    }
private:
    Bool m_result{true};
};

class GetNissanStateReq : public MessageNissan
{
public:
    explicit GetNissanStateReq()
        : MessageNissan{MessageInfo(MsgType::kPrcReq, MsgId::kNissanGetState)}
    {
    }
};

class NissanCopyCompleteReq : public MessageNissan
{
public:
    explicit NissanCopyCompleteReq()
        : MessageNissan{MessageInfo(MsgType::kPrcReq, MsgId::kNissanCopyComplete)}
    {
    }
};

class NissanDetectFailedReq : public MessageNissan
{
public:
    explicit NissanDetectFailedReq()
        : MessageNissan{MessageInfo(MsgType::kPrcReq, MsgId::kNissanDetectFailed)}
    {
    }
};

class NissanDetectFailedRes : public MessageNissan
{
public:
    explicit NissanDetectFailedRes(Bool result)
        : MessageNissan{MessageInfo(MsgType::kPrcRes, MsgId::kNissanDetectFailed)}
        , m_result{result}
    {
    }
    Bool getDetectFailedResult() const{
        return m_result;
    }
private:
    Bool m_result{true};
};

class GetNissanStateRes : public MessageNissan
{
public:
    explicit GetNissanStateRes(StateType state)
        : MessageNissan{MessageInfo(MsgType::kPrcRes, MsgId::kNissanGetState)}
        , m_nissanState(state)
    {
    }

    void getNissanState() && = delete;
    StateType getNissanState() const&
    {
        return m_nissanState;
    }

private:
    StateType m_nissanState{StateType::kIdle};
};

class VehicleConditionCheckOutput
{
public:
    VehicleConditionCheckOutput()
        :m_result{true}
    {
    }

public:
    Bool m_result;
};

class InstallStartOutput
{
public:
    enum class IndicatesType : UInt8
    {
        Successful = 0x00,
        Failure = 0x01,
    };
    explicit InstallStartOutput(IndicatesType indicates)
        : m_indicates{indicates}
    {
    }
public:
    IndicatesType m_indicates{IndicatesType::Successful};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
#endif  //MESSAGE_NISSAN_HPP