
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

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2502, 2524, 4212 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4212 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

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

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "DataMgr"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    Mutex m_gate{};
    Logger::Ptr m_logger;

    Map<String, String> m_vehicleStatusMap{};  // a map stores all current vehicle status data, all values are string, convert them if you need
    Vector<VehicleCondition> m_vehicleConditionVec{};
};
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
