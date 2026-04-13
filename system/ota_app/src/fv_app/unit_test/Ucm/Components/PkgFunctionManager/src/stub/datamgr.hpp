#ifndef DATAMGR_HPP
#define DATAMGR_HPP

#include "test_types.hpp"

namespace bosch
{
namespace bsw
{
namespace ucm
{
using bosch::bsw::swupdate::log::Logger;
using Percent = swupdate::com::Percent;

class DataMgr final
{
public:
    using Ptr = std::shared_ptr<DataMgr>;
    using Lock = std::lock_guard<Mutex>;
    enum class Step : UInt8
    {
        kUnknown = 0,
        kExtract = 1,
        kUcmInstall = 2,
    };

    explicit DataMgr(Logger::Ptr, swupdate::per::Persistence::Ptr persist) noexcept;
    DataMgr(const DataMgr&) = delete;
    DataMgr(DataMgr&& that) noexcept = delete;
    DataMgr& operator=(const DataMgr& that) = delete;
    DataMgr& operator=(DataMgr&&) = delete;
    ~DataMgr() = default;

    swupdate::com::UpgradeResultType getUpgradeResult() const;
    void setUpgradeResult(swupdate::com::UpgradeResultType result);
    swupdate::com::ErrorCode getErrorCode() const;
    void setErrorCode(swupdate::com::ErrorCode errorCode);
    Percent getProgress();
    void setProgress(Step step, Percent percent);
    void reset();

private:
    UInt8 getStepWeight(Step id);

private:
    Mutex m_gate{};
    Logger::Ptr m_logger;
    swupdate::per::Persistence::Ptr m_persist;
    std::atomic<swupdate::com::UpgradeResultType> m_upgradeResult{swupdate::com::UpgradeResultType::kIdle};
    std::atomic<swupdate::com::ErrorCode> m_errorCode{swupdate::com::ErrorCode::Ok};
    Map<Step, Percent> m_progressMap{};
};

inline std::ostringstream& operator<<(std::ostringstream& out, const DataMgr::Step& id)
{
    static Map<DataMgr::Step, String> stepMapStr =
        {
            {DataMgr::Step::kUnknown, "kUnknown"},
            {DataMgr::Step::kExtract, "kExtract"},
            {DataMgr::Step::kUcmInstall, "kUcmInstall"},
        };
    out << "stepId::" << stepMapStr[id];
    return out;
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif
