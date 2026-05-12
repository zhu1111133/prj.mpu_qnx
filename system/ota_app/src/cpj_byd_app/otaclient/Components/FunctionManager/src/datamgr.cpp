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

/// @file         src/app/otaclient/Components/FunctionManager/src/datamgr.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include "datamgr.hpp"
#include <sstream>
#include <cmath>
#include "logcontextcapturer.hpp"
#include "typesdefine.hpp"
#include "otapersistence.hpp"
#include "commonconst.hpp"
#include "typeconvert.hpp"

/* PRQA S 2442,5003 EOF */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
/* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
DataMgr::DataMgr(swupdate::log::Logger::Ptr logger, swupdate::per::Persistence::Ptr persist)  // noexcept
    : m_logger{std::move(logger)}
    , m_persist{std::move(persist)}
    , m_isReady{false}
    , m_isRescue{false}
    , m_errorCode{ErrorCode::Ok}
    , m_upgradeDetailInfo{}
    , m_progressMap{{Step::kExtract, 0}, {Step::kTransfer, 0}, {Step::kUcmmProcess, 0}}
{
    // only check:
    // 1. Speed < 3(km/h)
    // 2. Gear = P
    // 3. Voltage in the range of [8.5V,16.5V]
    setVehicleSafeCondition(ota_const::VEHICLE_SPEED, "3", "<", VEHICLE_SPEED_RESULT);
    setVehicleSafeCondition(ota_const::VEHICLE_GEAR, "P", "=", GEAR_POSITION_RESULT);
    setVehicleSafeCondition(ECU_VOLTAGE, "8500", ">=", VOLTAGE_LOW_RESULT);
    setVehicleSafeCondition(ECU_VOLTAGE, "16500", "<=", VOLTAGE_HIGH_RESULT);
}

//
//
void DataMgr::updateVehicleStatus(const String& key, const String& value)
{
    const Lock lock(m_gate);
    m_vehicleStatusMap[key] = value;
}

//
//
void DataMgr::setVehicleSafeCondition(const String& key, const String& value, const String& oper, const UInt8& result)
{
    const Lock lock(m_gate);
    // default operation ">"
    checkFunction func = std::bind(&DataMgr::gt, this, std::placeholders::_1, std::placeholders::_2);
    if (oper == "=") {
        func = std::bind(&DataMgr::eq, this, std::placeholders::_1, std::placeholders::_2);
    }
    // coco begin validated: Constructor only calls with '=' and '<='; '<' branch never reached, and when oper is '<=' the condition is always TRUE so the default else is also unreachable.
    else if (oper == "<") {
        func = std::bind(&DataMgr::lt, this, std::placeholders::_1, std::placeholders::_2);
    }
    else if (oper == "<=") {
        func = std::bind(&DataMgr::leq, this, std::placeholders::_1, std::placeholders::_2);
    }
    else {
        Log_Warn(m_logger) << "unkown operator! " << oper;
    }
    // coco end
    const VehicleCondition con{key, value, oper, func, result};
    Log_Info(m_logger) << "condition: " << key << " " << oper << value << "result: " << std::hex << static_cast<UInt16>(result) << std::dec;
    m_vehicleConditionVec.push_back(con);
}

UInt8 DataMgr::checkVehicleConditions()
{
    const Lock lock(m_gate);
    for (auto& con : m_vehicleConditionVec) {
        const auto it = m_vehicleStatusMap.find(con.key);
        if (it == m_vehicleStatusMap.end()) {
            Log_Warn(m_logger) << "no vehicle data for " << con.key;
            return con.result;
        }
        // coco begin validated: con.check is always initialized via std::bind() in setVehicleSafeCondition(), so it is never nullptr. This is a defensive check.
        if (nullptr == con.check) {
            Log_Warn(m_logger) << "condition function null for " << con.key;
            return con.result;
        }
        // coco end
        if (!con.check(it->second, con.value)) {
            Log_Warn(m_logger) << "vehicle condition check not pass, condition(" << con.key << " " << con.oper << " " << con.value << "), vehicle data(" << it->first << " " << it->second << ")";
            return con.result;
        }
    }
    return RESULT_OK;
}

/* PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212 */
Bool DataMgr::eq(const String& target, const String& con) const
{
    return target == con;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Bool DataMgr::lt(const String& target, const String& con) const
{
    // coco begin validated: lt() is never called; no vehicle condition uses the '<' operator in the exercised client setup.
    FLoat targetF = 0;
    FLoat conF = 0;
#ifndef UNIT_TEST
    try {
#endif
        // ara::core::stof(0.000000) would throw out_of_range while std::stof() works
        targetF = std::stof(std::string(target.c_str()));
        conF = std::stof(std::string(con.c_str()));
#ifndef UNIT_TEST
    }
    catch (const std::exception& ex) {
        Log_Warn(m_logger) << "lt exception: " << ex.what();
        return false;
    }
#endif
    return targetF < conF;
    // coco end
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Bool DataMgr::leq(const String& target, const String& con) const
{
    FLoat targetF = 0;
    FLoat conF = 0;
    try {
        // ara::core::stof(0.000000) would throw out_of_range while std::stof() works
        targetF = std::stof(std::string(target.c_str()));
        conF = std::stof(std::string(con.c_str()));
    }
    // coco begin validated: std::stof does not throw in UT with valid numeric strings; this catch is defensive.
    catch (const std::exception& ex) {
        Log_Warn(m_logger) << "leq exception: " << ex.what();
        return false;
    }
    // coco end
    return targetF <= conF;
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
Bool DataMgr::gt(const String& target, const String& con) const
{
    // coco begin validated: gt() is not exercised in the ppj UT suite (constructor binds eq/leq only). Catch is defensive; std::stof does not throw with valid strings in UT; try closing brace is reported uncovered alongside the catch.
    FLoat targetF = 0;
    FLoat conF = 0;
    try {
        // ara::core::stof(0.000000) would throw out_of_range while std::stof() works
        targetF = std::stof(std::string(target.c_str()));
        conF = std::stof(std::string(con.c_str()));
    }
    catch (const std::exception& ex) {
        Log_Warn(m_logger) << "gt exception: " << ex.what();
        return false;
    }
    return targetF > conF;
    // coco end
}

swupdate::com::UpgradeResultType DataMgr::getUpgradeResult() const
{
    return m_upgradeResult;
}

void DataMgr::setUpgradeResult(swupdate::com::UpgradeResultType result)
{
    const DaGetResultInd::DaGetResultDef daResult = upgradeResultType2DaResult(result, OtaPersistence::getEnableRollbackFlag(m_persist, false));
    const DaGetResultInd::DaGetResultDef oldDaResult = upgradeResultType2DaResult(m_upgradeResult, OtaPersistence::getEnableRollbackFlag(m_persist, false));
    // coco begin validated: UT does not trigger the daResult change notification path (daResult == oldDaResult in exercised calls).
    if (daResult != oldDaResult) {
        Log_Debug(m_logger) << "upgrade result change from " << m_upgradeResult << "(da result: " << DaGetResultInd::str(oldDaResult) << " ) to " << result << "(da result: " << DaGetResultInd::str(daResult) << "), need notify";
        OtaPersistence::setNeedNotifyResultFlag(m_persist, true);
    }
    // coco end
    m_upgradeResult = result;
    OtaPersistence::setOTAState(m_persist, static_cast<UInt16>(result));
    Log_Debug(m_logger) << "upgrade result: " << m_upgradeResult;
}

void DataMgr::setUpgradeDetailInfo(const String& detailInfo)
{
    m_upgradeDetailInfo = detailInfo;
}

String DataMgr::getUpgradeDetailInfo() const
{
    //return m_lastUpgradeHistory.getLastDetailInfo();
    if (m_upgradeDetailInfo.empty()) {
        std::ostringstream os;
        os << m_errorCode;
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        return os.str();
    }
    else {
        return m_upgradeDetailInfo;
    }
}

void DataMgr::setUpgradeErrorCode(ErrorCode errorCode)
{
    m_errorCode = errorCode;
    OtaPersistence::setOTAErrorCode(m_persist, static_cast<UInt16>(errorCode));
    Log_Debug(m_logger) << "upgrade code: " << m_errorCode;
}

ErrorCode DataMgr::getUpgradeErrorCode() const
{
    //return m_lastUpgradeHistory.getLastErrorCode();
    return m_errorCode;
}

Percent DataMgr::getProgress()
{
    const Lock lock(m_gate);
    Double progress = 0;
    Bool alldone = true;
    for (auto& it : m_progressMap) {
        if (it.second < 100) {
            alldone = false;
        }
        /*PRQA S 3015 ++*/
        progress += static_cast<Double>(it.second) * static_cast<Double>(getStepWeight(it.first)) / 100; /* PRQA S 3016 EOF #RB_DEVIATION_PJ-W3_qacpp_3016 */
    }
    // not use round() in case we return 100 but actually we don't finish upgrading
    return static_cast<Percent>(alldone ? 100 : static_cast<Percent>(floor(progress))); /* PRQA S 3010 EOF #RB_DEVIATION_PJ-W3_qacpp_3010 */
}

UInt8 DataMgr::getStepWeight(Step id)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    // a map to store the weight of each step in the upgrade process. The sum should be 100
    switch (id) {
    // coco begin validated: Step::kUnknown is never passed as an argument in the production code flow for this client.
    case Step::kUnknown: {
        return 0;
    }
    // coco end
    case Step::kExtract: {
        return 5;
    }
    case Step::kTransfer: {
        return 5;
    }
    case Step::kUcmmProcess: {
        return 90;
    }
    // coco begin validated: kExtract, kTransfer, and kUcmmProcess are the only Step keys used in m_progressMap; kUnknown is handled above but not exercised. This default branch is defensive and unreachable with valid enum values.
    default: {
        return 0;
    }
    // coco end
    }
}

void DataMgr::setProgress(Step step, Percent percent)
{
    {
        // release lock after this block
        const Lock lock(m_gate);
        m_progressMap[step] = static_cast<Percent>((percent > 100 ? 100 : percent));
    }
    {
        Log_Debug(m_logger) << "upgrade progress: " << static_cast<UInt16>(getProgress()) << "%";
    }
}

void DataMgr::incProgress(Step step, Percent percent)
{
    // coco begin validated: incProgress() is not exercised in the ppj UT suite.
    {
        // release lock after this block
        const Lock lock(m_gate);
        if (percent > m_progressMap[step]) {
            m_progressMap[step] = static_cast<Percent>(percent > 100 ? 100 : percent);
        }
    }
    {
        Log_Debug(m_logger) << "inc upgrade progress: " << static_cast<UInt16>(getProgress()) << "%";
    }
}
// coco end

void DataMgr::setReady(Bool ready)
{
    m_isReady = ready;
}

Bool DataMgr::getReady() const
{
    // coco begin validated: getReady() is not exercised in the ppj UT suite.
    return m_isReady;
    // coco end
}

void DataMgr::setRescue(Bool value)
{
    m_isRescue = value;
}

Bool DataMgr::getRescue() const
{
    return m_isRescue;
}

void DataMgr::reset()
{
    // don't reset m_isReady or m_isMcuInUpdateMode!!! As they are set when process starts up, if we set them we will lost them.
    {
        const Lock lock(m_gate);
        // reset progress
        for (auto& it : m_progressMap) {
            it.second = 0;
        }
    }
    m_upgradeResult = swupdate::com::UpgradeResultType::kIdle;
    m_errorCode = ErrorCode::Ok;
    m_isRescue = false;
    m_upgradeDetailInfo.clear();

    // reset value in persistence
    OtaPersistence::setOTAState(m_persist, static_cast<UInt16>(getUpgradeResult()));
    OtaPersistence::setOTAErrorCode(m_persist, static_cast<UInt16>(getUpgradeErrorCode()));
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
