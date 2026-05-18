#ifndef OTA_UT_TYPES_HPP
#define OTA_UT_TYPES_HPP

#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iomanip>
#include <map>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <tuple>
#include <utility>
#include <optional>
#include <stdexcept>
#include <variant>
#include <vector>

#define STUB

// ============================================================================
// ara::core
// ============================================================================
namespace ara {
namespace core {

class ErrorDomain {
public:
    using CodeType = std::int32_t;
};

class ErrorCode {
public:
    ErrorCode() = default;
    ErrorCode(ErrorDomain::CodeType, const ErrorDomain&, int) {}
};

enum class future_status { ready, timeout };

inline std::size_t& stubFutureTimeoutCount()
{
    static std::size_t count{0U};
    return count;
}

inline void stubSetFutureTimeoutCount(std::size_t count)
{
    stubFutureTimeoutCount() = count;
}

inline void stubResetFutureTimeoutCount()
{
    stubFutureTimeoutCount() = 0U;
}

template<typename T, typename E = ErrorCode> class Future;

template<typename T, typename E = ErrorCode>
class Result {
public:
    Result() = default;
    explicit Result(const T& value) : hasValue_(true), value_(value) {}
    explicit Result(T&& value) : hasValue_(true), value_(std::move(value)) {}
    explicit Result(const E& error) : hasValue_(false), error_(error) {}

    bool HasValue() const { return hasValue_; }
    T& Value() { return value_; }
    const T& Value() const { return value_; }
    const E& Error() const { return error_; }

private:
    bool hasValue_{false};
    T value_{};
    E error_{};
};

template<typename E>
class Result<void, E> {
public:
    Result() : hasValue_(true) {}
    explicit Result(const E& error) : hasValue_(false), error_(error) {}

    bool HasValue() const { return hasValue_; }
    void Value() const {}
    const E& Error() const { return error_; }

private:
    bool hasValue_{false};
    E error_{};
};

template<typename T, typename E = ErrorCode>
class Promise {
public:
    Future<T, E> get_future();
    void set_value(const T& v) { if (state_) state_->value = v; }
    void set_value(T&& v) { if (state_) state_->value = std::move(v); }
    template<typename Err> void SetError(Err) { if (state_) state_->hasError = true; }
    struct State {
        T value{};
        bool hasError{false};
        E error{};
    };
    std::shared_ptr<State> state_ = std::make_shared<State>();
};

template<typename E>
class Promise<void, E> {
public:
    Future<void, E> get_future();
    void set_value() {}
    template<typename Err> void SetError(Err) { hasError_ = true; }
    bool hasError_{false};
    E error_{};
};

template<typename T, typename E>
class Future {
public:
    Future() = default;
    T get() { return state_ ? state_->value : T{}; }
    Result<T, E> GetResult() {
        if (!state_) {
            return Result<T, E>{E{}};
        }
        if (state_->hasError) {
            return Result<T, E>{state_->error};
        }
        return Result<T, E>{state_->value};
    }
    void wait() {}
    future_status wait_for(std::chrono::seconds)
    {
        auto& count = stubFutureTimeoutCount();
        if (count > 0U) {
            --count;
            return future_status::timeout;
        }
        return future_status::ready;
    }
    std::shared_ptr<typename Promise<T, E>::State> state_;
};

template<typename E>
class Future<void, E> {
public:
    Future() = default;
    void get() {}
    Result<void, E> GetResult() { return hasError_ ? Result<void, E>{error_} : Result<void, E>{}; }
    void wait() {}
    future_status wait_for(std::chrono::seconds)
    {
        auto& count = stubFutureTimeoutCount();
        if (count > 0U) {
            --count;
            return future_status::timeout;
        }
        return future_status::ready;
    }
    bool hasError_{false};
    E error_{};
};

template<typename T, typename E>
Future<T, E> Promise<T, E>::get_future() { Future<T, E> f; f.state_ = state_; return f; }
template<typename E>
Future<void, E> Promise<void, E>::get_future() { Future<void, E> f; f.hasError_ = hasError_; f.error_ = error_; return f; }

template<typename T, typename V>
T& get(V& v) { return std::get<T>(v); }

template<typename T>
class Span {
public:
    Span() : data_(nullptr), size_(0) {}
    Span(const T* d, std::size_t s) : data_(d), size_(s) {}
    template<typename C> Span(const C& c) : data_(c.data()), size_(c.size()) {}
    const T* data() const { return data_; }
    std::size_t size() const { return size_; }
    const T* begin() const { return data_; }
    const T* end() const { return data_ + size_; }
    bool empty() const { return size_ == 0; }
    const T& operator[](std::size_t i) const { return data_[i]; }
private:
    const T* data_;
    std::size_t size_;
};

using InstanceSpecifier = std::string;

}  // namespace core
}  // namespace ara

// ============================================================================
// ara::diag
// ============================================================================
namespace ara {
namespace diag {

enum class DiagUdsNrcErrc : std::uint8_t {
    kGeneralReject = 0x10,
    kServiceNotSupported = 0x11,
    kSubfunctionNotSupported = 0x12,
    kIncorrectMessageLengthOrInvalidFormat = 0x13,
    kConditionsNotCorrect = 0x22,
    kRequestSequenceError = 0x24,
    kRequestOutOfRange = 0x31,
    kSecurityAccessDenied = 0x33,
    kUploadDownloadNotAccepted = 0x70,
    kGeneralProgrammingFailure = 0x72,
    kWrongBlockSequenceCounter = 0x73,
    kServiceNotSupportedInActiveSession = 0x7F,
};

inline ara::core::ErrorDomain& GetDiagUdsNrcDomain() {
    static ara::core::ErrorDomain domain;
    return domain;
}

class MetaInfo {
public:
    MetaInfo() = default;
};

class CancellationHandler {
public:
    CancellationHandler() = default;
};

class GenericUDSService {
public:
    struct OperationOutput { std::vector<std::uint8_t> responseData; };
    explicit GenericUDSService(ara::core::InstanceSpecifier) {}
    virtual ~GenericUDSService() = default;
    virtual ara::core::Future<OperationOutput>
    HandleMessage(std::uint8_t, ara::core::Span<const std::uint8_t>,
                  const MetaInfo&, CancellationHandler) = 0;
    int Offer() { return 0; }
    void StopOffer() {}
};

class GenericRoutine {
public:
    struct OperationOutput { std::vector<std::uint8_t> responseData; };
    explicit GenericRoutine(ara::core::InstanceSpecifier) {}
    virtual ~GenericRoutine() = default;
    virtual ara::core::Future<OperationOutput>
    Start(std::uint16_t, ara::core::Span<const std::uint8_t>,
          const MetaInfo&, CancellationHandler) = 0;
    virtual ara::core::Future<OperationOutput>
    RequestResults(std::uint16_t, ara::core::Span<const std::uint8_t>,
                   const MetaInfo&, CancellationHandler) = 0;
    int Offer() { return 0; }
    void StopOffer() {}
};

class GenericDataIdentifier {
public:
    struct OperationOutput { std::vector<std::uint8_t> responseData; };
    explicit GenericDataIdentifier(ara::core::InstanceSpecifier) {}
    virtual ~GenericDataIdentifier() = default;
    virtual ara::core::Future<OperationOutput>
    Read(std::uint16_t, const MetaInfo&, CancellationHandler) = 0;
    virtual ara::core::Future<void>
    Write(std::uint16_t, ara::core::Span<const std::uint8_t>,
          const MetaInfo&, CancellationHandler) = 0;
    int Offer() { return 0; }
    void StopOffer() {}
};

}  // namespace diag
}  // namespace ara

// ============================================================================
// bosch::bsw basic type aliases (from typesdefine.hpp)
// ============================================================================
namespace bosch {
namespace bsw {

using Bool = bool;
using UInt8 = std::uint8_t;
using UInt16 = std::uint16_t;
using UInt32 = std::uint32_t;
using UInt64 = std::uint64_t;
using Int8 = std::int8_t;
using Int32 = std::int32_t;
using Char = char;
using String = std::string;
template<typename T>
class Vector : public std::vector<T> {
public:
    using std::vector<T>::vector;
    Vector() = default;
    Vector(const std::vector<T>& other) : std::vector<T>(other) {}
    Vector(std::vector<T>&& other) : std::vector<T>(std::move(other)) {}
};
template<typename K, typename V> using Map = std::map<K, V>;
template<typename... Ts> using Variant = std::variant<Ts...>;
template<typename T, typename E = ara::core::ErrorCode>
using Promise = ara::core::Promise<T, E>;
template<typename T, typename E = ara::core::ErrorCode>
using Future = ara::core::Future<T, E>;

constexpr UInt8 SID_REQ_TRANSFER_FILE_38 = 0x38;
constexpr UInt8 SID_REQ_DOWNLOAD_34 = 0x34;
constexpr UInt8 SID_TRANS_DATA_36 = 0x36;
constexpr UInt8 SID_REQ_EXIT_DOWNLOAD_37 = 0x37;
constexpr std::size_t SID_36_MINIUM_DATA_LENGTH_DOWNLOAD = 3;

constexpr UInt16 DID_SOFTWARE_FINGERPRINT = 0xF184;
constexpr UInt16 DID_SW_VERSION = 0x198D;
constexpr UInt16 DID_CURRENT_RUNNING_PATITION_INFO = 0xF0F0;
constexpr UInt16 DID_NUMBER_OF_PROGRAM_ATTEMPTS = 0xF0F1;
constexpr UInt16 DID_INSTALLATION_PROGRESS = 0xF0F2;
constexpr UInt16 DID_NUMBER_OF_PROGRAM_SUCCESS = 0xF0F3;
constexpr UInt16 DID_HASH_VALUE = 0xF0F4;

constexpr UInt16 RID_PROGRAM_DEPENDENCY_CHECK = 0xFF01;
constexpr UInt16 RID_SECURITY_SIGNATURE_VERIFY = 0xDD02;
constexpr UInt16 RID_VERSION_INSTALLATION = 0xDD03;
constexpr UInt16 RID_PARTITION_SWITCH = 0xDD04;
constexpr UInt16 RID_BLOCK_PARTITION_SWITCH = 0xDD0F;

inline const char* SW_VERSION_FILE_PATH = "/tmp/sw_version.txt";

enum class WorkMode : UInt16 {
    AddFile = 0x01,
    ReplaceFile = 0x03,
    ReadFile = 0x04,
    DeleteFile = 0x05,
    ResumeFile = 0x06,
};

}  // namespace bsw
}  // namespace bosch

// ============================================================================
// Logging (bosch::bsw::swupdate::log)
// ============================================================================
namespace bosch {
namespace bsw {
namespace swupdate {
namespace log {

class Logger {
public:
    using Ptr = std::shared_ptr<Logger>;
};

class LogSink {
public:
    template<typename T> LogSink& operator<<(const T&) { return *this; }
};

inline LogSink WriteLevel(const Logger::Ptr&) { return {}; }

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#define Log_Trace(logger) bosch::bsw::swupdate::log::WriteLevel(logger)
#define Log_Debug(logger) bosch::bsw::swupdate::log::WriteLevel(logger)
#define Log_Info(logger)  bosch::bsw::swupdate::log::WriteLevel(logger)
#define Log_Warn(logger)  bosch::bsw::swupdate::log::WriteLevel(logger)
#define Log_Error(logger) bosch::bsw::swupdate::log::WriteLevel(logger)

// ============================================================================
// Communication (bosch::bsw::swupdate::com)
// ============================================================================
namespace bosch {
namespace bsw {
namespace swupdate {
namespace com {

using SeqId = std::uint32_t;

enum class EventId {
    EventFunctionManager,
    EventDiagSlaveRequester,
    EventBootChainProvider,
    EventSecRequester,
};

enum class MsgId {
    kDiagSlaveFileTransferDelete,
    kDiagSlaveFileTransferUpload,
    kDiagSlaveFileTransferData,
    kDiagSlaveFileTransferExit,
    kDiagRequestFile,
    kDiagRequestFileResume,
    kDiagRequestDownload,
    kDiagTransferData,
    kDiagTransferExit,
    kDiagGetResultInd,
    kDiagUpgradeStart,
    kDiagVerifyCheck,
    kDiagGetActiveBootChain,
    kDiagVehicleStatusCheck,
    kDiagSecurityVerify,
    kDiagChangeBootChain,
};

enum class ErrorCode : std::uint16_t {
    Ok = 0x0000,
    InsufficientMemory = 1,
    IncorrectBlock = 2,
    TransferFailed = 38,
    WrongMessageType = 1003,
    InsufficientSpace = 1010,
    FileNotOpen = 1013,
    FilePathInvalid = 1014,
    CreateFolderFailed = 1016,
};

class Message {
public:
    virtual ~Message() = default;
    bool isError() const { return error_; }
    MsgId getMsgId() const { return msgId_; }
    SeqId getSeqId() const { return seqId_; }
    void setSeqId(SeqId id) { seqId_ = id; }
    void setErrCode(ErrorCode errCode) {
        errCode_ = errCode;
        error_ = (errCode != ErrorCode::Ok);
    }
    ErrorCode getErrCode() const { return errCode_; }
    void setErrCode(ara::diag::DiagUdsNrcErrc) {
        errCode_ = ErrorCode::WrongMessageType;
        error_ = true;
    }
    bool error_{false};
    ErrorCode errCode_{ErrorCode::Ok};
    MsgId msgId_{};
    SeqId seqId_{0};
};

class Event {
public:
    using Ptr = std::shared_ptr<Event>;
    struct SentEvent {
        SeqId seqId;
        EventId eventId;
        std::unique_ptr<Message> message;
    };

    SeqId setMsgId(Message& msg) {
        const SeqId assigned = seqId_++;
        msg.setSeqId(assigned);
        return assigned;
    }

    void sendEvent(EventId eventId, std::unique_ptr<Message> msg) {
        SeqId seq = seqId_;
        if (msg) {
            seq = msg->getSeqId();
            if (seq == 0U) {
                seq = setMsgId(*msg);
            }
        }
        else {
            seq = seqId_++;
        }
        record(seq, eventId, std::move(msg));
    }

    void sendEvent(SeqId seq, EventId eventId, std::unique_ptr<Message> msg) {
        if (msg && msg->getSeqId() == 0U) {
            msg->setSeqId(seq);
        }
        record(seq, eventId, std::move(msg));
    }

    void setThrowOnNextSend(bool flag) { throwOnNextSend_ = flag; }
    void setThrowUnknownOnNextSend(bool flag) { throwUnknownNextSend_ = flag; }
    void clearSentEvents() { sentEvents.clear(); }

    std::vector<SentEvent> sentEvents;

private:
    void record(SeqId seq, EventId eventId, std::unique_ptr<Message> msg) {
        sentEvents.push_back(SentEvent{seq, eventId, std::move(msg)});
        if (throwOnNextSend_) {
            throwOnNextSend_ = false;
            throw std::runtime_error("stub event forced failure");
        }
        if (throwUnknownNextSend_) {
            throwUnknownNextSend_ = false;
            throw 0;
        }
    }

    bool throwOnNextSend_{false};
    bool throwUnknownNextSend_{false};
    SeqId seqId_{1};
};

enum class UpgradeResultType : std::uint16_t {
    kSuccess = 0,
    kInstallSucceed = 1,
    kActivateSucceed = 2,
    kFinalSucceed = 3,
    kCloneSucceed = 4
};

}  // namespace com
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

// ============================================================================
// Persistence (bosch::bsw::swupdate::per)
// ============================================================================
namespace bosch {
namespace bsw {
namespace swupdate {
namespace per {

class Persistence {
public:
    using Ptr = std::shared_ptr<Persistence>;
};

}  // namespace per
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

// ============================================================================
// EventService (bosch::bsw::swupdate::app)
// ============================================================================
namespace bosch {
namespace bsw {
namespace swupdate {
namespace app {

class EventService {
public:
    EventService(com::Event::Ptr eventPtr, const std::string&)
        : m_eventPtr(eventPtr != nullptr ? eventPtr : std::make_shared<com::Event>())
        , m_event(*m_eventPtr) {}
    virtual ~EventService() = default;
    virtual void start() {}
    virtual void stop() {}
    void registerEventCallback(com::MsgId, std::function<void(com::Message&)>) {}
    com::Event& getEvent() { return m_event; }
protected:
    com::Event::Ptr m_eventPtr;
    com::Event& m_event;
};

}  // namespace app
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

// ============================================================================
// ComponentParameterRef (bosch::bsw::otaclient)
// ============================================================================
namespace bosch {
namespace bsw {
namespace otaclient {

class DataMgr;

struct ComponentParameterRef {
    ComponentParameterRef(swupdate::log::Logger::Ptr& l,
                          swupdate::per::Persistence::Ptr& p,
                          swupdate::per::Persistence::Ptr&)
        : log(l), persistence(p), dataMgr(std::make_shared<DataMgr>()) {}
    swupdate::log::Logger::Ptr& log;
    swupdate::per::Persistence::Ptr& persistence;
    std::shared_ptr<DataMgr> dataMgr;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

// ============================================================================
// UDS message types (bosch::bsw::otaclient)
// ============================================================================
namespace bosch {
namespace bsw {
namespace otaclient {

struct UDSMessage {
    enum class UDSErrorDef { UDSNG };
    using UDSError = UDSErrorDef;
};

struct UDS_38_RequestingtoTransferFile {
    UInt16 workmode{0};
    Vector<UInt8> filePath;
    UInt8 dataForamt{0};
    UInt8 fileSizeParameterLen{0};
    UInt64 fileSize{0};
    Bool deserialzeMsg(const Vector<UInt8>&) { return true; }
    Vector<UInt8> getPayload() const { return {}; }
};

struct UDS_38_RequestingtoTransferFileAck {
    WorkMode workmode{};
    UInt8 dataFormat{0};
    UInt8 fileSizeParameterLen{0};
    Vector<UInt8> uncompressedFileSize;
    Vector<UInt8> compressedFileSize;
    Vector<UInt8> FilePosition;
    void setError(UDSMessage::UDSErrorDef) { error_ = true; }
    void setUdsNrcError(ara::diag::DiagUdsNrcErrc err) { udsNrcError_ = err; hasUdsNrcError_ = true; }
    Bool hasError() const { return error_; }
    Bool getUdsNrcError(ara::diag::DiagUdsNrcErrc& err) const
    {
        if (!hasUdsNrcError_) {
            return false;
        }
        err = udsNrcError_;
        return true;
    }
    Vector<UInt8> getPayload() const { return {}; }
    UInt64 getMaxNumberOfBlockLength() const { return 0; }
    Bool error_{false};
    Bool hasUdsNrcError_{false};
    ara::diag::DiagUdsNrcErrc udsNrcError_{ara::diag::DiagUdsNrcErrc::kGeneralReject};
};

struct UDS_34_RequestingtoDownload {
    UInt8 dataForamtId{0};
    UInt8 addressAndLengthForamtId{0};
    UInt64 fileSize{0};
    Bool deserialzeMsg(const Vector<UInt8>&) { return true; }
    Vector<UInt8> getPayload() const { return {}; }
};

struct UDS_34_RequestingtoDownloadAck {
    void setError(UDSMessage::UDSErrorDef) { error_ = true; }
    void setUdsNrcError(ara::diag::DiagUdsNrcErrc err) { udsNrcError_ = err; hasUdsNrcError_ = true; }
    Bool hasError() const { return error_; }
    Bool getUdsNrcError(ara::diag::DiagUdsNrcErrc& err) const
    {
        if (!hasUdsNrcError_) {
            return false;
        }
        err = udsNrcError_;
        return true;
    }
    Vector<UInt8> getPayload() const { return {}; }
    UInt64 getMaxNumberOfBlockLength() const { return 0; }
    Bool error_{false};
    Bool hasUdsNrcError_{false};
    ara::diag::DiagUdsNrcErrc udsNrcError_{ara::diag::DiagUdsNrcErrc::kGeneralReject};
};

struct UDS_36_TransmittingData {
    UInt8 blockSequenceCounter{0};
    Vector<UInt8> data;
    Bool deserialzeMsg(const Vector<UInt8>&) { return true; }
    Vector<UInt8> getPayload() const { return payload; }
    Vector<UInt8> payload;
};

struct UDS_36_TransmittingDataAck {
    UInt8 blockSequenceCounter{0};
    Vector<UInt8> transferResponseParameterRecord;
    void setError(UDSMessage::UDSErrorDef) { error_ = true; }
    void setUdsNrcError(ara::diag::DiagUdsNrcErrc err) { udsNrcError_ = err; hasUdsNrcError_ = true; }
    Bool hasError() const { return error_; }
    Bool getUdsNrcError(ara::diag::DiagUdsNrcErrc& err) const
    {
        if (!hasUdsNrcError_) {
            return false;
        }
        err = udsNrcError_;
        return true;
    }
    Vector<UInt8> getPayload() const { return {}; }
    Bool error_{false};
    Bool hasUdsNrcError_{false};
    ara::diag::DiagUdsNrcErrc udsNrcError_{ara::diag::DiagUdsNrcErrc::kGeneralReject};
};

struct UDS_37_RequestingtoExitDownloadingModeAck {
    void setError(UDSMessage::UDSErrorDef) { error_ = true; }
    void setUdsNrcError(ara::diag::DiagUdsNrcErrc err) { udsNrcError_ = err; hasUdsNrcError_ = true; }
    Bool hasError() const { return error_; }
    Bool getUdsNrcError(ara::diag::DiagUdsNrcErrc& err) const
    {
        if (!hasUdsNrcError_) {
            return false;
        }
        err = udsNrcError_;
        return true;
    }
    Vector<UInt8> getPayload() const { return {}; }
    Bool error_{false};
    Bool hasUdsNrcError_{false};
    ara::diag::DiagUdsNrcErrc udsNrcError_{ara::diag::DiagUdsNrcErrc::kGeneralReject};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

// ============================================================================
// Diag message types (bosch::bsw::otaclient)
// ============================================================================
namespace bosch {
namespace bsw {
namespace otaclient {

using swupdate::com::Message;
using swupdate::com::MsgId;

class DiagFileTransferDeleteReq : public Message {
public:
    void setFilepath(const String&) {}
};
class DiagFileTransferDeleteRes : public Message {
public:
    Bool getdeleteResult() const { return true; }
};
class DiagFileTransferUploadReq : public Message {
public:
    void setFilepath(const String&) {}
};
class DiagFileTransferUploadRes : public Message {
public:
    UInt64 fileSize() const { return 0; }
};
class DiagFileTransferDataReq : public Message {
public:
    void setblockCounter(UInt64) {}
};
class DiagFileTransferDataRes : public Message {
public:
    UInt64 blockCounter() const { return 0; }
    Vector<UInt8> data() const { return {}; }
};
class DiagFileTransferExitReq : public Message {};
class DiagFileTransferExitRes : public Message {
public:
    Bool geteixtResult() const { return true; }
};
class DiagRequestFileReq : public Message {
public:
    void setFilepath(const String&) {}
    void setFileSize(UInt64) {}
    void setWorkMode(UInt16) {}
    void setdataFormat(UInt8) {}
};
class DiagRequestFileRes : public Message {
public:
    UInt16 workmode() const { return 0; }
    UInt8 dataformat() const { return 0; }
};
class DiagRequestFileResumeReq : public Message {
public:
    void setFilepath(const String&) {}
    void setFileSize(UInt64) {}
    void setDataFormat(UInt8) {}
};
class DiagRequestFileResumeRes : public Message {
public:
    UInt64 fileposition() const { return 0; }
    UInt8 dataformat() const { return 0; }
};
class DiagRequestDownloadReq : public Message {
public:
    void setFilepath(const String&) {}
    void setFileSize(UInt64) {}
};
class DiagTransferDataReq : public Message {
public:
    void setBlockCounter(UInt8) {}
    void setData(const Vector<UInt8>&) {}
};
class DiagTransferDataRes : public Message {
public:
    UInt8 blockCounter() const { return 0; }
};
class DiagTransferExitReq : public Message {};
class DiagUpgradeStartReq : public Message {
public:
    DiagUpgradeStartReq(bool = false, bool = false, bool = false,
                        bool = false, bool = false, const String& = "") {}
};
class DiagVerifyReq : public Message {
public:
    explicit DiagVerifyReq(const Vector<UInt8>&) {}
};
class DiagVerifyRes : public Message {
public:
    Bool getVerifyResult() const { return true; }
};
class DiagGetVehicleStatusReq : public swupdate::com::Message {
public:
    DiagGetVehicleStatusReq() { msgId_ = swupdate::com::MsgId::kDiagVehicleStatusCheck; }
};
class DiagGetVehicleStatusRes : public swupdate::com::Message {
public:
    DiagGetVehicleStatusRes() { msgId_ = swupdate::com::MsgId::kDiagVehicleStatusCheck; }
    Bool getVehicleStatus() const { return true; }
};

class DiagGetActiveBootChainReq : public swupdate::com::Message {
public:
    DiagGetActiveBootChainReq() { msgId_ = swupdate::com::MsgId::kDiagGetActiveBootChain; }
};
class DiagGetActiveBootChainRes : public swupdate::com::Message {
public:
    explicit DiagGetActiveBootChainRes(const String& activeBootChain = "A")
        : activeBootChain_(activeBootChain) {
        msgId_ = swupdate::com::MsgId::kDiagGetActiveBootChain;
    }
    const String& getActiveBootChain() const { return activeBootChain_; }
private:
    String activeBootChain_;
};

class DiagChangeBootChainReq : public swupdate::com::Message {
public:
    DiagChangeBootChainReq() { msgId_ = swupdate::com::MsgId::kDiagChangeBootChain; }
};
class DiagChangeBootChainRes : public swupdate::com::Message {
public:
    explicit DiagChangeBootChainRes(Bool result = false)
        : switchResult_(result) {
        msgId_ = swupdate::com::MsgId::kDiagChangeBootChain;
    }
    Bool getSwitchResult() const { return switchResult_; }
private:
    Bool switchResult_{false};
};

class StmEnterUpdateModeReq : public Message {};
class DiagSecurityVerifyReq : public Message {};
class DiagSecurityVerifyRes : public Message {
public:
    enum class SecurityVerifyResult : uint8_t {
        E_SUCCESS = 0,
        E_ProcessSecureContainerHeader_FAIL,
        E_VerifySecureHeaderCrc_FAIL,
        E_ExtractSecureHeaderEcdsa_FAIL,
        E_ExtractIvFromSecureHeader_FAIL,
        E_ExtractContainerHashFromSecureHeader_FAIL,
        E_SignatureVerifyResult_FAIL,
        E_AesDecryptResult_FAIL
    };
    explicit DiagSecurityVerifyRes(SecurityVerifyResult = SecurityVerifyResult::E_SUCCESS) {}
    SecurityVerifyResult getSecurityVerifyResult() const { return SecurityVerifyResult::E_SUCCESS; }
};

class DiagGetResultInd : public Message {
public:
    enum class DiagGetResultDef : UInt8 {
        kInstalling = 0,
        kInstallSucceed = 1,
        kInstallFailed = 2,
        kVerifying = 3,
    };
    UInt8 installProgress() const { return 0; }
    DiagGetResultDef installStatus() const { return DiagGetResultDef::kInstalling; }
    static const char* str(DiagGetResultDef) { return ""; }
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

// ============================================================================
// RID message types (bosch::bsw::otaclient)
// ============================================================================
namespace bosch {
namespace bsw {
namespace otaclient {

struct RID_FF01_ProgramDepedenceCheckStart {
    Bool deserialzeMsg(const Vector<UInt8>&) { return true; }
};
struct RID_FF01_ProgramDepedenceCheckStartAck {
    enum class IndicatesType { Successful, VehicleStatusFail, ProgramCounterFail };
    RID_FF01_ProgramDepedenceCheckStartAck() = default;
    explicit RID_FF01_ProgramDepedenceCheckStartAck(IndicatesType indicates) : indicates_{indicates} {}
    Vector<UInt8> getPayload() const { return {static_cast<UInt8>(indicates_)}; }
    UInt8 getIndicates() const { return static_cast<UInt8>(indicates_); }
private:
    IndicatesType indicates_{IndicatesType::Successful};
};
struct RID_DD02_SecuritySignatureVerifyStart {
    Vector<UInt8> securitySignatureValue;
    Bool deserialzeMsg(const Vector<UInt8>&) { return true; }
};
struct RID_DD02_SecuritySignatureVerifyStartAck {
    enum class IndicatesType { Successful, OEMSignatureFails };
    RID_DD02_SecuritySignatureVerifyStartAck() = default;
    explicit RID_DD02_SecuritySignatureVerifyStartAck(IndicatesType indicates) : indicates_{indicates} {}
    Vector<UInt8> getPayload() const { return {static_cast<UInt8>(indicates_)}; }
    UInt8 getIndicates() const { return static_cast<UInt8>(indicates_); }
private:
    IndicatesType indicates_{IndicatesType::Successful};
};
struct RID_DD03_VersionInstallationStart {
    Bool deserialzeMsg(const Vector<UInt8>&) { return true; }
};
struct RID_DD03_VersionInstallationStartAck {
    enum class IndicatesType { Successful, Failure, SignatureVerifyResult_FAIL };
    RID_DD03_VersionInstallationStartAck() = default;
    explicit RID_DD03_VersionInstallationStartAck(IndicatesType indicates) : indicates_{indicates} {}
    Vector<UInt8> getPayload() const { return {static_cast<UInt8>(indicates_)}; }
    UInt8 getIndicates() const { return static_cast<UInt8>(indicates_); }
private:
    IndicatesType indicates_{IndicatesType::Successful};
};
struct RID_DD04_PartitionSwitchStart {
    Bool deserialzeMsg(const Vector<UInt8>&) { return true; }
};
struct RID_DD04_PartitionSwitchStartAck {
    enum class IndicatesType : UInt8 { Success = 0x00, Failure = 0x01, Pending = 0x02 };
    RID_DD04_PartitionSwitchStartAck() = default;
    explicit RID_DD04_PartitionSwitchStartAck(IndicatesType indicates) : indicates_{indicates} {}
    Vector<UInt8> getPayload() const { return {static_cast<UInt8>(indicates_)}; }
    UInt8 getIndicates() const { return static_cast<UInt8>(indicates_); }
private:
    IndicatesType indicates_{IndicatesType::Success};
};
struct RID_DD04_PartitionSwitchResultAck {
    enum class IndicatesType : UInt8 { Completed = 0x00, Failed = 0x01, InProgress = 0x02 };
    RID_DD04_PartitionSwitchResultAck() = default;
    explicit RID_DD04_PartitionSwitchResultAck(IndicatesType indicates) : indicates_{indicates} {}
    Vector<UInt8> getPayload() const { return {static_cast<UInt8>(indicates_)}; }
    UInt8 getIndicates() const { return static_cast<UInt8>(indicates_); }
private:
    IndicatesType indicates_{IndicatesType::Completed};
};
struct RID_DD0F_BlockPartitionSwitchStart {
    Bool deserialzeMsg(const Vector<UInt8>&) { return true; }
};
struct RID_DD0F_BlockPartitionSwitchStartAck {
    enum class IndicatesType : UInt8 { Successful = 0x00, AlreadySet = 0x01 };
    RID_DD0F_BlockPartitionSwitchStartAck() = default;
    explicit RID_DD0F_BlockPartitionSwitchStartAck(IndicatesType indicates) : indicates_{indicates} {}
    Vector<UInt8> getPayload() const { return {static_cast<UInt8>(indicates_)}; }
    UInt8 getIndicates() const { return static_cast<UInt8>(indicates_); }
private:
    IndicatesType indicates_{IndicatesType::Successful};
};
struct SecurityVerifyStartAck {
    enum class IndicatesType : UInt8 {
        Successful = 0,
        ProcessSecureContainerHeader_FAIL = 0x01,
        SignatureVerifyResult_FAIL = 0x02
    };
    static inline UInt8 stubIndicates = static_cast<UInt8>(IndicatesType::Successful);
    SecurityVerifyStartAck() = default;
    explicit SecurityVerifyStartAck(IndicatesType indicates)
    {
        stubIndicates = static_cast<UInt8>(indicates);
    }
    Vector<UInt8> getPayload() const { return {}; }
    uint8_t getIndicates() const { return stubIndicates; }
};

inline void stubSetSecurityVerifyIndicates(SecurityVerifyStartAck::IndicatesType indicates)
{
    SecurityVerifyStartAck::stubIndicates = static_cast<UInt8>(indicates);
}

inline void stubResetSecurityVerifyIndicates()
{
    stubSetSecurityVerifyIndicates(SecurityVerifyStartAck::IndicatesType::Successful);
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

// ============================================================================
// DID message types (bosch::bsw::otaclient)
// ============================================================================
namespace bosch {
namespace bsw {
namespace otaclient {

struct DID_F184_FingerPrintDataReadingAck {
    DID_F184_FingerPrintDataReadingAck() = default;
    DID_F184_FingerPrintDataReadingAck(UInt8, UInt8, UInt8, UInt8, Vector<UInt8>) {}
    Vector<UInt8> getPayload() const { return {}; }
};
struct DID_F184_FingerPrintDataWriting {
    UInt8 supplierId{0};
    UInt8 year{0};
    UInt8 month{0};
    UInt8 day{0};
    Vector<UInt8> data;
    Bool deserialzeMsg(const Vector<UInt8>& msg) {
        if (msg.size() >= 4U) {
            supplierId = msg[0];
            year = msg[1];
            month = msg[2];
            day = msg[3];
            if (msg.size() > 4U) {
                data.assign(msg.begin() + 4, msg.end());
            }
        }
        return true;
    }
};
struct DID_198D_SwVersionReadingAck {
    explicit DID_198D_SwVersionReadingAck(Vector<UInt8>) {}
    Vector<UInt8> getPayload() const { return {}; }
};
struct DID_F0F1_ProgrammingCounterReadAck {
    explicit DID_F0F1_ProgrammingCounterReadAck(UInt32) {}
    Vector<UInt8> getPayload() const { return {}; }
};
struct DID_F0F2_InstallProgressObtainingReadAck {
    UInt8 installProgress{0};
    UInt8 installStatus{0};
    Vector<UInt8> getPayload() const { return {}; }
};
struct DID_F0F3_InstallSuccessCounterObtainingReadAck {
    explicit DID_F0F3_InstallSuccessCounterObtainingReadAck(UInt32) {}
    Vector<UInt8> getPayload() const { return {}; }
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

// ============================================================================
// OtaPersistence, utilities, type conversions
// ============================================================================
namespace bosch {
namespace bsw {
namespace otaclient {

using result_type = ara::core::future_status;

namespace detail {
struct OtaPersistenceOverrides {
    std::optional<Bool> needNotifyResultFlag;
    std::optional<Bool> blockPartitionSwitchFlag;
    std::optional<Bool> startUpdateFlag;
    std::optional<Bool> startActivateFlag;
    std::optional<Bool> startRevertFlag;
    std::optional<Bool> doingCampaignFlag;
    std::optional<UInt8> secureBootMode;
    std::optional<String> fingerprintData;
};

inline OtaPersistenceOverrides& otaPersistenceOverrides() {
    static OtaPersistenceOverrides overrides{};
    return overrides;
}
}  // namespace detail

class OtaPersistence {
public:
    static void resetOverrides() {
        detail::otaPersistenceOverrides() = detail::OtaPersistenceOverrides{};
    }
    static void setSecureBootModeOverride(UInt8 value) {
        detail::otaPersistenceOverrides().secureBootMode = value;
    }
    static UInt16 getOTAState(swupdate::per::Persistence::Ptr&, UInt16 d) { return d; }
    static Bool getEnableRollbackFlag(swupdate::per::Persistence::Ptr&, Bool d) { return d; }
    static Bool getStartUpdateFlag(swupdate::per::Persistence::Ptr&, Bool d) {
        auto& store = detail::otaPersistenceOverrides();
        return store.startUpdateFlag.value_or(d);
    }
    static void setStartUpdateFlag(swupdate::per::Persistence::Ptr&, Bool value) {
        detail::otaPersistenceOverrides().startUpdateFlag = value;
    }
    static Bool getStartActivateFlag(swupdate::per::Persistence::Ptr&, Bool d) {
        auto& store = detail::otaPersistenceOverrides();
        return store.startActivateFlag.value_or(d);
    }
    static void setStartActivateFlag(swupdate::per::Persistence::Ptr&, Bool value) {
        detail::otaPersistenceOverrides().startActivateFlag = value;
    }
    static Bool getStartRevertFlag(swupdate::per::Persistence::Ptr&, Bool d) {
        auto& store = detail::otaPersistenceOverrides();
        return store.startRevertFlag.value_or(d);
    }
    static void setStartRevertFlag(swupdate::per::Persistence::Ptr&, Bool value) {
        detail::otaPersistenceOverrides().startRevertFlag = value;
    }
    static Bool getDoingCampaignFlag(swupdate::per::Persistence::Ptr&, Bool d) {
        auto& store = detail::otaPersistenceOverrides();
        return store.doingCampaignFlag.value_or(d);
    }
   static void setDoingCampaignFlag(swupdate::per::Persistence::Ptr&, Bool value) {
        detail::otaPersistenceOverrides().doingCampaignFlag = value;
    }
   static String getFingerprintData(swupdate::per::Persistence::Ptr&, String d) {
        auto& store = detail::otaPersistenceOverrides();
        return store.fingerprintData.value_or(d);
    }
    static void setFingerprintData(swupdate::per::Persistence::Ptr&, const String& value) {
        detail::otaPersistenceOverrides().fingerprintData = value;
    }
    static UInt8 getFingerPrintYear(swupdate::per::Persistence::Ptr&, UInt8 d) { return d; }
    static void setFingerPrintYear(swupdate::per::Persistence::Ptr&, UInt8) {}
    static UInt8 getFingerPrintMonth(swupdate::per::Persistence::Ptr&, UInt8 d) { return d; }
    static void setFingerPrintMonth(swupdate::per::Persistence::Ptr&, UInt8) {}
    static UInt8 getFingerPrintDay(swupdate::per::Persistence::Ptr&, UInt8 d) { return d; }
    static void setFingerPrintDay(swupdate::per::Persistence::Ptr&, UInt8) {}
    static UInt32 getProgrammingAttemptsCounter(swupdate::per::Persistence::Ptr&, UInt32 d) { return d; }
    static void setProgrammingAttemptsCounter(swupdate::per::Persistence::Ptr&, UInt32) {}
    static UInt32 getProgrammingDependencyCheckCounter(swupdate::per::Persistence::Ptr&, UInt32 d) { return d; }
    static String getPackageHashA(swupdate::per::Persistence::Ptr&, const String& d) { return d; }
    static String getPackageHashB(swupdate::per::Persistence::Ptr&, const String& d) { return d; }
    static UInt8 getSecureBootMode(const swupdate::per::Persistence::Ptr&, UInt8 d) {
        auto& store = detail::otaPersistenceOverrides();
        return store.secureBootMode.value_or(d);
    }
    static Bool getNeedNotifyResultFlag(swupdate::per::Persistence::Ptr&, Bool d) {
        auto& store = detail::otaPersistenceOverrides();
        return store.needNotifyResultFlag.value_or(d);
    }
    static void setNeedNotifyResultFlag(swupdate::per::Persistence::Ptr&, Bool value) {
        detail::otaPersistenceOverrides().needNotifyResultFlag = value;
    }
    static Bool getBlockPartitionSwitchFlag(swupdate::per::Persistence::Ptr&, Bool d) {
        auto& store = detail::otaPersistenceOverrides();
        return store.blockPartitionSwitchFlag.value_or(d);
    }
    static void setBlockPartitionSwitchFlag(swupdate::per::Persistence::Ptr&, Bool value) {
        detail::otaPersistenceOverrides().blockPartitionSwitchFlag = value;
    }
};

inline DiagGetResultInd::DiagGetResultDef upgradeResultType2DiagResult(
    swupdate::com::UpgradeResultType, Bool, Bool) {
    return DiagGetResultInd::DiagGetResultDef::kInstalling;
}

class DataMgr {
public:
    swupdate::com::UpgradeResultType getUpgradeResult() const { return upgradeResult_; }
    void setUpgradeResult(swupdate::com::UpgradeResultType result) { upgradeResult_ = result; }
private:
    swupdate::com::UpgradeResultType upgradeResult_{swupdate::com::UpgradeResultType::kSuccess};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

namespace bosch {
namespace bsw {
namespace swupdate {
namespace utl {

inline bool fileExists(const std::string&) { return false; }
inline bool dirExists(const std::string&) { return false; }
inline bool createDir(const std::string&) { return false; }
inline bool deleteFile(const std::string&) { return false; }
inline std::string fileGetDir(const std::string&) { return ""; }
inline uint64_t getDiskSpace(const std::string&) { return 0; }

class Serialzers {
public:
    template<typename T>
    static bool setValue2Vec(std::vector<uint8_t>&, T) { return true; }
};

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

// ============================================================================
// OTA paths
// ============================================================================
namespace bosch {
namespace bsw {
namespace otaclient {
namespace ota_paths {
inline const char* SW_PACKAGE_PATH = "/tmp/sw_package";
inline const char* SECURE_CONTAINER_PATH = "/tmp/sw_package_enc_signed";
inline const char* SECURE_DECRYPT_CONTAINER_PATH = "/tmp/sw_package_dec";
}  // namespace ota_paths
}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  // OTA_UT_TYPES_HPP
