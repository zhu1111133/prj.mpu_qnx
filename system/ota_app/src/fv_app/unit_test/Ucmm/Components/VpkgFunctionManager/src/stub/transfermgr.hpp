#ifndef UCMM_VPKGFUNCTIONMANAGER_TRANSFERMGR_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_TRANSFERMGR_STUB_HPP

#include <algorithm>
#include <cmath>
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "aratypes.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using Percent = std::uint8_t;
using RsvProcList = Vector<ARATypes::TransferIdType>;
using ProcessingList = Vector<ARATypes::TransferIdType>;
using PercentList = Vector<Percent>;

class RsvXferMgr
{
    using RsvMap = Map<SwNameType, bool>;
    using RequestedMap = Map<SwNameType, bool>;

public:
    RsvXferMgr() = default;
    virtual ~RsvXferMgr() = default;
    void registerRsv(const SwNameType& name);
    void unregisterRsv(const SwNameType& name);
    bool isRsvd(const SwNameType& name) const;
    bool isStartedTransfer() const;
    SwNameType getNextSwName();
    Vector<SwNameType> allRsvdSwNames();
    void registerRequested(const SwNameType& name);
    void unregisterRequested(const SwNameType& name);
    bool isRequested(const SwNameType& name) const;

private:
    RsvMap m_rsvMap{};
    RequestedMap m_requestedMap{};
    bool m_startedTransfer{false};
};

class XferStsMgr
{
    using XferringMap = Map<ARATypes::TransferIdType, bool>;
    using XferredMap = Map<ARATypes::TransferIdType, bool>;

public:
    XferStsMgr() = default;
    virtual ~XferStsMgr() = default;
    bool isXferring(const ARATypes::TransferIdType& tid) const;
    bool isXferred(const ARATypes::TransferIdType& tid) const;
    void xferStarted(const ARATypes::TransferIdType& tid);
    void xferCompleted(const ARATypes::TransferIdType& tid);

private:
    XferringMap m_xferringMap{};
    XferredMap m_xferredMap{};
};

class ProcessStsMgr
{
    using ProcessingMap = Map<ARATypes::TransferIdType, Percent>;
    using ProcessedMap = Map<ARATypes::TransferIdType, bool>;
    using RsvProcMap = Map<ARATypes::TransferIdType, bool>;

public:
    ProcessStsMgr() = default;
    virtual ~ProcessStsMgr() = default;
    bool isStartedProcess() const;
    bool isProcessing(const ARATypes::TransferIdType& tid) const;
    bool isProcessed(const ARATypes::TransferIdType& tid) const;
    void processReserve(const ARATypes::TransferIdType& tid);
    void processStarted(const ARATypes::TransferIdType& tid);
    void processCompleted(const ARATypes::TransferIdType& tid);
    RsvProcList getRsvProcList();
    ProcessingList getProcessingList();
    PercentList getPercentList();
    std::size_t getProcessedNum() const;
    void setProgress(const ARATypes::TransferIdType& tid, Percent progress);
    ProcessingMap getProcessingMap() const { return m_processingMap; }

private:
    RsvProcMap m_rsvProcMap{};
    ProcessingMap m_processingMap{};
    ProcessedMap m_processedMap{};
    bool m_startedProcess{false};
};

class TransferMgr : public RsvXferMgr, public XferStsMgr, public ProcessStsMgr
{
public:
    TransferMgr(ComponentParameterRef& paraRef, std::size_t totalnum, Double totalbytes)
        : m_paraRef{paraRef}
        , m_totalNum{totalnum}
        , m_totalBytes{totalbytes}
    {
    }
    ~TransferMgr() override = default;
    void xferredData(std::size_t bytes);
    Percent getSwTransferProgress() const;
    Percent getSwProcessProgress();

private:
    static constexpr Double m_percent{100.0};
    ComponentParameterRef& m_paraRef;
    Double m_processProgress{0.0};
    std::size_t m_totalNum{0U};
    Double m_totalBytes{0.0};
    Double m_xferrdBytes{0.0};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
