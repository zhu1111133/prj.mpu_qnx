#ifndef UCMM_VPKGFUNCTIONMANAGER_DATAMGR_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_DATAMGR_STUB_HPP

#include "typesdefine.hpp"
#include "logcontextcapturer.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using bosch::bsw::swupdate::log::Logger;
using Percent = swupdate::com::Percent;

using checkFunction = std::function<Bool(const String& target, const String& con)>;

struct VehicleCondition
{
    String key;
    String value;
    String oper;
    checkFunction check;
    UInt8 result;
};

class DataMgr final
{
public:
    using Ptr = std::shared_ptr<DataMgr>;
    using Lock = std::lock_guard<Mutex>;
    enum class Step : UInt8
    {
        kUnknown = 0,
        kExtract = 1,
        kTransfer = 2,
        kUcmmProcess = 3,
    };

    explicit DataMgr(Logger::Ptr) noexcept;
    DataMgr(const DataMgr&) = delete;
    DataMgr(DataMgr&&) noexcept = delete;
    DataMgr& operator=(const DataMgr&) = delete;
    DataMgr& operator=(DataMgr&&) = delete;
    ~DataMgr() = default;

    void updateVehicleStatus(const String& key, const String& value);
    void setVehicleSafeCondition(const String& key, const String& value, const String& oper, const UInt8& result);
    UInt8 checkVehicleConditions();

    Percent getProgress();
    void setProgress(Step step, Percent percent);
    void incProgress(Step step, Percent percent);
    void setReady(Bool ready);
    Bool getReady() const;
    void reset();

    /* UT-only: private members exposed as public in this stub header
       to allow direct injection of test data (e.g. null check functions). */
    UInt8 getStepWeight(Step id);
    Bool eq(const String& target, const String& con) const;
    Bool lt(const String& target, const String& con) const;
    Bool leq(const String& target, const String& con) const;
    Bool gt(const String& target, const String& con) const;

    Mutex m_gate{};
    Logger::Ptr m_logger;
    std::atomic<Bool> m_isReady{false};
    Map<String, String> m_vehicleStatusMap{};
    Vector<VehicleCondition> m_vehicleConditionVec{};
    Map<Step, Percent> m_progressMap{};
};

inline std::ostringstream& operator<<(std::ostringstream& out, const DataMgr::Step& id)
{
    out << "stepId::";
    switch (id) {
    case DataMgr::Step::kUnknown: {
        out << "kUnknown";
        break;
    }
    case DataMgr::Step::kExtract: {
        out << "kExtract";
        break;
    }
    case DataMgr::Step::kTransfer: {
        out << "kTransfer";
        break;
    }
    case DataMgr::Step::kUcmmProcess: {
        out << "kUcmmProcess";
        break;
    }
    default: {
        out << "Unknown";
        break;
    }
    }
    return out;
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
