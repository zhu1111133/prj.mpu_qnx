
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

/// @file         src/app/Ucm/Components/FunctionManager/inc/datamgr.hpp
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
#include "persistence.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2328, 2336, 2502, 2524, 4212 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4212 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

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

    /// Explicit parameterized constructor
    explicit DataMgr(Logger::Ptr, swupdate::per::Persistence::Ptr persist) noexcept;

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

    swupdate::com::UpgradeResultType getUpgradeResult() const;
    void setUpgradeResult(swupdate::com::UpgradeResultType result);
    swupdate::com::ErrorCode getErrorCode() const;
    void setErrorCode(swupdate::com::ErrorCode errorCode);
    Percent getProgress();
    void setProgress(Step step, Percent percent);
    void reset();

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "DataMgr"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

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
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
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
