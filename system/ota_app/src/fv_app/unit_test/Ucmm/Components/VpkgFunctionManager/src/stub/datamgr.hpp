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

struct VehicleCondition
{
    String key;
    String value;
    String oper;
};

class DataMgr final
{
public:
    using Ptr = std::shared_ptr<DataMgr>;
    using Lock = std::lock_guard<Mutex>;
    explicit DataMgr(Logger::Ptr) noexcept;
    DataMgr(const DataMgr&) = delete;
    DataMgr(DataMgr&&) noexcept = delete;
    DataMgr& operator=(const DataMgr&) = delete;
    DataMgr& operator=(DataMgr&&) = delete;
    ~DataMgr() = default;

private:
    Mutex m_gate{};
    Logger::Ptr m_logger;
    Map<String, String> m_vehicleStatusMap{};
    Vector<VehicleCondition> m_vehicleConditionVec{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
