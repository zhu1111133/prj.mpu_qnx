#ifndef DATAMGR_HPP
#define DATAMGR_HPP

#include "mock_core_base.hpp"
#include "log/logcontextcapturer.hpp"
#include "persistence.hpp"
#include <atomic>
#include <map>
#include <vector>
#include <sstream>

namespace bosch { namespace bsw { namespace otaclient {

using Percent = swupdate::com::Percent;
using ErrorCode = swupdate::com::ErrorCode;
using Logger = swupdate::log::Logger;
using Persistence = swupdate::per::Persistence;

class DataMgr final {
public:
    using Ptr  = std::shared_ptr<DataMgr>;
    enum class Step : UInt8 { kUnknown=0, kExtract=1, kTransfer=2, kUcmmProcess=3 };

    explicit DataMgr(Logger::Ptr, Persistence::Ptr) {}

    // Minimal API used by FunctionManager / otapersistence interactions
    swupdate::com::UpgradeResultType getUpgradeResult() const { return m_upgradeResult.load(); }
    void setUpgradeResult(swupdate::com::UpgradeResultType r) { m_upgradeResult.store(r); }

    void setUpgradeErrorCode(ErrorCode ec) { m_errorCode.store(ec); }
    ErrorCode getUpgradeErrorCode() const { return m_errorCode.load(); }

    void setReady(Bool v) { m_isReady.store(v); }
    Bool getReady() const { return m_isReady.load(); }

    void setRescue(Bool v) { m_isRescue.store(v); }
    Bool getRescue() const { return m_isRescue.load(); }

    Percent getProgress() { return 0; }
    void setProgress(Step, Percent) {}
    void incProgress(Step, Percent) {}

    void setUpgradeDetailInfo(const String& s) { m_detail = s; }
    String getUpgradeDetailInfo() const { return m_detail; }

    void reset() {
        m_upgradeResult.store(swupdate::com::UpgradeResultType::kIdle);
        m_errorCode.store(ErrorCode::Ok);
        m_detail.clear();
        m_isReady.store(false);
        m_isRescue.store(false);
    }

private:
    std::atomic<swupdate::com::UpgradeResultType> m_upgradeResult{swupdate::com::UpgradeResultType::kIdle};
    std::atomic<Bool>        m_isReady{false};
    std::atomic<Bool>        m_isRescue{false};
    std::atomic<ErrorCode>   m_errorCode{ErrorCode::Ok};
    String                   m_detail;
};

// Provide operator<< expected by original header
inline std::ostringstream& operator<<(std::ostringstream& out, const DataMgr::Step& id) {
    switch(id){
        case DataMgr::Step::kUnknown:     out<<"stepId::kUnknown"; break;
        case DataMgr::Step::kExtract:     out<<"stepId::kExtract"; break;
        case DataMgr::Step::kTransfer:    out<<"stepId::kTransfer"; break;
        case DataMgr::Step::kUcmmProcess: out<<"stepId::kUcmmProcess"; break;
    }
    return out;
}

}}} // namespaces

#endif // DATAMGR_HPP