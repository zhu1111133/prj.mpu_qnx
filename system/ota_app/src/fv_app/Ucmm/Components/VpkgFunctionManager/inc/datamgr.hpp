
/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/datamgr.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef DATAMGR_HPP
#define DATAMGR_HPP

#include "typesdefine.hpp"
#include "logcontextcapturer.hpp"
#include "upgradehistory.hpp"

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

    /// Explicit parameterized constructor
    explicit DataMgr(Logger::Ptr) noexcept;

    /// Copy Semantics
    DataMgr(const DataMgr&) = delete;
    /// Move Semantics
    DataMgr(DataMgr&& that) noexcept = delete;
    /// Copy Semantics
    DataMgr& operator=(const DataMgr& that) = delete;
    /// Move Semantics
    DataMgr& operator=(DataMgr&&) = delete;

    /// destructor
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

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "DataMgr"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    UInt8 getStepWeight(Step id);
    Bool eq(const String& target, const String& con) const;
    Bool lt(const String& target, const String& con) const;
    Bool leq(const String& target, const String& con) const;
    Bool gt(const String& target, const String& con) const;

private:
    Mutex m_gate{};
    Logger::Ptr m_logger;
    std::atomic<Bool> m_isReady{false};

    Map<String, String> m_vehicleStatusMap{};
    Vector<VehicleCondition> m_vehicleConditionVec{};
    Map<Step, Percent> m_progressMap{};
};

inline std::ostringstream& operator<<(std::ostringstream& out, const DataMgr::Step& id)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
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
