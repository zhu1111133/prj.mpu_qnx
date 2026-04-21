#ifndef SECREQUESTER_HPP
#define SECREQUESTER_HPP

#include <array>
#include <cstdint>
#include <chrono>
#include <functional>
#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#define Log_Debug(logger) if (false) std::cerr
#define Log_Info(logger)  if (false) std::cerr
#define Log_Error(logger) if (false) std::cerr
#define Log_Warn(logger)  if (false) std::cerr
#define STUB ((void)0)

namespace bosch {
namespace bsw {

using Bool = bool;
using Char = char;
using UInt8 = std::uint8_t;
using UInt16 = std::uint16_t;
using UInt32 = std::uint32_t;
using UInt64 = std::uint64_t;
using Int32 = std::int32_t;
using String = std::string;
template <typename T>
using Vector = std::vector<T>;
template <typename T, std::size_t N>
using Array = std::array<T, N>;
using Thread = std::thread;

namespace swupdate {
namespace log {

class Logger {
public:
    using Ptr = std::shared_ptr<Logger>;
};

}  // namespace log

namespace per {

class Persistence {
public:
    using Ptr = std::shared_ptr<Persistence>;
};

}  // namespace per

namespace com {

using SeqId = UInt32;

enum class EventId : UInt32 {
    EventFunctionManager = 1,
    EventDiagProvider = 2,
};

enum class MsgId : UInt16 {
    kError = 0,
    kDiagVerifyCheck = 0x0062,
    kDiagSecurityVerify = 0x0063,
};

enum class MsgType : UInt8 {
    kPrcReq = 0,
    kPrcRes = 1,
};

struct MessageInfo {
    MessageInfo(MsgType type, MsgId id) : msgType{type}, msgId{id} {}
    MsgType msgType;
    MsgId msgId;
};

class Message {
public:
    Message() = default;
    explicit Message(const MessageInfo& info) : m_info{info} {}
    virtual ~Message() = default;
    SeqId getSeqId() const { return m_seqId; }
    MsgId getMsgId() const { return m_info.msgId; }
    UInt32 getSrcId() const { return m_srcId; }

protected:
    MessageInfo m_info{MsgType::kPrcReq, MsgId::kError};
    SeqId m_seqId{0};
    UInt32 m_srcId{0};
};

class Event {
public:
    using Ptr = std::shared_ptr<Event>;
    bool setMsgId(const Message&) { return true; }
    void sendEvent(EventId, std::unique_ptr<Message>) {}
    void sendEvent(SeqId, EventId, std::unique_ptr<Message>) {}
    void sendEvent(SeqId, UInt32, std::unique_ptr<Message>) {}
};

}  // namespace com

namespace app {

class EventService {
public:
    EventService(com::Event::Ptr ptr, const char*) : m_event(*ptr), m_eventPtr(ptr) {}
    virtual ~EventService() = default;
    virtual void start() {}
    virtual void stop() { m_endflag = true; }

    using Callback = std::function<void(com::Message&)>;
    void registerEventCallback(com::MsgId, Callback) {}
    com::Event& getEvent() { return m_event; }

protected:
    com::Event& m_event;
    com::Event::Ptr m_eventPtr;
    bool m_endflag{false};
};

}  // namespace app

namespace utl {
inline bool deleteFile(const std::string&) { return true; }
}  // namespace utl

}  // namespace swupdate

namespace otaclient {

using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::EventId;
using swupdate::com::Message;
using swupdate::com::MsgId;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

class DataMgr {
public:
    using Ptr = std::shared_ptr<DataMgr>;
};

struct ComponentParameterRef {
    ComponentParameterRef(Logger::Ptr& log, Persistence::Ptr& per, DataMgr::Ptr& dm)
        : log{log}, persistence{per}, dataMgr{dm} {}
    Logger::Ptr& log;
    Persistence::Ptr& persistence;
    DataMgr::Ptr& dataMgr;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#include "security_otacontainer_signatureverify.hpp"
#include "security_otacontainer_decrypt.hpp"

namespace bosch {
namespace bsw {
namespace otaclient {

extern bool g_stub_dummy_security_container;

class OtaPersistence {
public:
    static bool getDummySecurityContainer(swupdate::per::Persistence::Ptr&, UInt8) { return g_stub_dummy_security_container; }
};

class DiagSecurityVerifyRes : public swupdate::com::Message {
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

class SecRequester : public EventService {
public:
    using Ptr = std::unique_ptr<SecRequester>;

    SecRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr);
    ~SecRequester() override = default;

    void start() override;
    void stop() override;
    void init();

    ComponentParameterRef& m_paraRef;

private:
    static constexpr std::size_t kSecureHeaderSizeBytes{4096U};
    static constexpr std::size_t kSecurePayloadCopyBufferSizeBytes{4096U};
    static constexpr std::size_t kSecureHeaderCrcSizeBytes{4U};
    static constexpr std::size_t kSecureHeaderEcdsaSizeBytes{351U};
    static constexpr std::size_t kSecureHeaderIvSizeBytes{16U};
    static constexpr std::size_t kSecureHeaderContainerHashSizeBytes{32U};
    static constexpr std::size_t kSecureHeaderIvOffsetBytes{0xF00U};
    static constexpr std::size_t kSecureHeaderContainerHashOffsetBytes{0xE00U};

    bool SecureContainerPreprocess(const String& container_file_path,
                                   const String& header_file_path,
                                   const String& encrypted_file_path,
                                   const String& ecdsa_file_path,
                                   Array<UInt8, kSecureHeaderIvSizeBytes>& iv,
                                   Array<UInt8, kSecureHeaderContainerHashSizeBytes>& container_hash,
                                   DiagSecurityVerifyRes::SecurityVerifyResult& verifyResult);
    bool ProcessSecureContainerHeader(const String& secureContainerPath,
                                      const String& headerPath,
                                      const String& encryptedContainerPath);
    bool ProcessDummySecureContainerPayload(const String& containerFilePath,
                                            const String& decryptedFilePath);
    bool VerifySecureHeaderCrc(const String& headerPath);
    bool ExtractSecureHeaderEcdsa(const String& headerPath, const String& ecdsaPath);
    bool ExtractIvFromSecureHeader(const String& headerPath,
                                   Array<UInt8, kSecureHeaderIvSizeBytes>& iv) const;
    bool ExtractContainerHashFromSecureHeader(const String& headerPath,
                                              Array<UInt8, kSecureHeaderContainerHashSizeBytes>& containerHash) const;
    bool isDummySecurityContainer(const Array<UInt8, kSecureHeaderIvSizeBytes>& iv) const;
    UInt32 CalculateCrc32(const Vector<UInt8>& data, std::size_t length) const;
    void SignatureVerification(const Message& msg);
    void SecureVerification(const Message& msg);
    inline const Char* logComponentName() const { return "SecRequester"; }

private:
    std::mutex m_mutex{};
    std::thread m_queryThread{};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  // SECREQUESTER_HPP
