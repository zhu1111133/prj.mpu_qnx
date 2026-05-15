#ifndef DIAGHANDLERBASE_HPP
#define DIAGHANDLERBASE_HPP

#include "ota_ut_types.hpp"

namespace bosch {
namespace bsw {
namespace otaclient {

using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

enum class DiagHanderRequestSequence : UInt8 {
    kStateInit = 0x00,
    kStateReqTrasferFile = 0x01,
    kStateTransferData = 0x02,
    kStateReqExitDownload = 0x03,
    kStateUnkown = 0x04,
};

class DiagHandlerBase {
public:
    using DoPromiseType = Variant<
        Promise<UDS_38_RequestingtoTransferFileAck>,
        Promise<UDS_34_RequestingtoDownloadAck>,
        Promise<UDS_36_TransmittingDataAck>,
        Promise<UDS_37_RequestingtoExitDownloadingModeAck>,
        Promise<void>>;

    using Ptr = std::shared_ptr<DiagHandlerBase>;

    explicit DiagHandlerBase(ComponentParameterRef& paraRef);

    DiagHandlerBase(const DiagHandlerBase&) = delete;
    DiagHandlerBase(DiagHandlerBase&&) noexcept = delete;
    DiagHandlerBase& operator=(const DiagHandlerBase&) = delete;
    DiagHandlerBase& operator=(DiagHandlerBase&&) = delete;

    virtual ~DiagHandlerBase() = default;

    virtual Future<UDS_38_RequestingtoTransferFileAck> transferFile(UDS_38_RequestingtoTransferFile&) = 0;
    virtual Future<UDS_34_RequestingtoDownloadAck> transferReq(UDS_34_RequestingtoDownload&) = 0;
    virtual Future<UDS_36_TransmittingDataAck> transferData(UDS_36_TransmittingData&) = 0;
    virtual Future<UDS_37_RequestingtoExitDownloadingModeAck> transferExit(UInt64) = 0;

protected:
    void safeMapEmplace(SeqId seqId, DoPromiseType&& pr);
    bool safeMapContains(SeqId seqId);
    DoPromiseType&& safeMapAt(SeqId seqId);
    void safeMapErase(SeqId seqId);

    Map<SeqId, DoPromiseType> m_promiseMap{};
    std::mutex m_promiseMapMutex{};
    ComponentParameterRef& m_paraRef;
    DiagHanderRequestSequence m_diagRequestSeq{DiagHanderRequestSequence::kStateInit};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  // DIAGHANDLERBASE_HPP
