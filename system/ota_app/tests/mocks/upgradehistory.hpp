#pragma once
#include "mock_core_base.hpp"
#include <vector>
#include <sstream>

namespace bosch { namespace bsw { namespace swupdate { namespace com {

// // Minimal enums (trimmed)
// enum class UpgradeResultType : UInt8 {
//     kIdle = 0,
//     kInstalling = 1,
//     kInstallSucceed = 2,
//     kInstallFailed = 3
// };

struct OTAGetHistoryType {
    UInt64    Time{0};
    String    Name;
    String    Version;
    UInt16    FailureError{0};
};

using OTAGetHistoryVectorType = std::vector<OTAGetHistoryType>;

class UpgradeHistory {
public:
    using Ptr = std::shared_ptr<UpgradeHistory>;
    UpgradeHistory() = default;

    UpgradeResultType getUpgradeResult() const { return m_res; }
    String getLastDetailInfo() const {
        std::ostringstream out;
        for(auto& h: m_hist) out<<h.Time<<':'<<h.Name<<':'<<h.Version<<';';
        return out.str();
    }
    ErrorCode getLastErrorCode() const { return m_err; }

private:
    UpgradeResultType        m_res{UpgradeResultType::kIdle};
    ErrorCode                m_err{ErrorCode::Ok};
    OTAGetHistoryVectorType  m_hist{};
};

}}}} // namespaces