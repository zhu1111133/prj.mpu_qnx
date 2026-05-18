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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/src/datamng.cpp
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

namespace bosch
{
namespace bsw
{
namespace ucmm
{
/* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
/* PRQA S 4632 5 # Map initializer may allocate; constructor is noexcept for AUTOSAR compliance */
DataMgr::DataMgr(swupdate::log::Logger::Ptr logger) noexcept
    : m_logger{std::move(logger)}
    , m_isReady{false}
    , m_progressMap{{Step::kExtract, 0}, {Step::kTransfer, 0}, {Step::kUcmmProcess, 0}}
{
}

void DataMgr::updateVehicleStatus(const String& key, const String& value)
{
    const Lock lock(m_gate);
    m_vehicleStatusMap[key] = value;
}

void DataMgr::setVehicleSafeCondition(const String& key, const String& value, const String& oper, const UInt8& result)
{
    const Lock lock(m_gate);
    checkFunction func = std::bind(&DataMgr::gt, this, std::placeholders::_1, std::placeholders::_2);
    if (oper == "=") {
        func = std::bind(&DataMgr::eq, this, std::placeholders::_1, std::placeholders::_2);
    }
    else if (oper == "<") {
        func = std::bind(&DataMgr::lt, this, std::placeholders::_1, std::placeholders::_2);
    }
    else if (oper == "<=") {
        func = std::bind(&DataMgr::leq, this, std::placeholders::_1, std::placeholders::_2);
    }
    else if (oper == ">=") {
        func = std::bind(&DataMgr::gt, this, std::placeholders::_1, std::placeholders::_2);
    }
    else {
        Log_Warn(m_logger) << "unkown operator! " << oper;
    }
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
        if (nullptr == con.check) {
            Log_Warn(m_logger) << "condition function null for " << con.key;
            return con.result;
        }
        if (!con.check(it->second, con.value)) {
            Log_Warn(m_logger) << "vehicle condition check not pass, condition(" << con.key << " " << con.oper << " " << con.value << "), vehicle data(" << it->first << " " << it->second << ")";
            return con.result;
        }
    }
    return 0x00;
}

/* PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212 */
Bool DataMgr::eq(const String& target, const String& con) const
{
    return target == con;
}

Bool DataMgr::lt(const String& target, const String& con) const
{
    Double targetF = 0;
    Double conF = 0;
    try {
        targetF = std::stof(std::string(target.c_str()));
        conF = std::stof(std::string(con.c_str()));
    }
    catch (const std::exception& ex) {
        Log_Warn(m_logger) << "lt exception: " << ex.what();
        return false;
    }
    return targetF < conF;
}

Bool DataMgr::leq(const String& target, const String& con) const
{
    Double targetF = 0;
    Double conF = 0;
    try {
        targetF = std::stof(std::string(target.c_str()));
        conF = std::stof(std::string(con.c_str()));
    }
    catch (const std::exception& ex) {
        Log_Warn(m_logger) << "leq exception: " << ex.what();
        return false;
    }
    return targetF <= conF;
}

Bool DataMgr::gt(const String& target, const String& con) const
{
    Double targetF = 0;
    Double conF = 0;
    try {
        targetF = std::stof(std::string(target.c_str()));
        conF = std::stof(std::string(con.c_str()));
    }
    catch (const std::exception& ex) {
        Log_Warn(m_logger) << "gt exception: " << ex.what();
        return false;
    }
    return targetF > conF;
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
        progress += static_cast<Double>(it.second) * static_cast<Double>(getStepWeight(it.first)) / 100.0;
    }
    /* PRQA S 3016 1 # Intentional: floor() ensures safe truncation before cast to Percent */
    return static_cast<Percent>(alldone ? 100 : static_cast<Percent>(floor(progress)));
}

UInt8 DataMgr::getStepWeight(Step id)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    switch (id) {
    case Step::kUnknown: {
        return 0;
    }
    case Step::kExtract: {
        return 5;
    }
    case Step::kTransfer: {
        return 5;
    }
    case Step::kUcmmProcess: {
        return 90;
    }
    default: {
        return 0;
    }
    }
}

void DataMgr::setProgress(Step step, Percent percent)
{
    {
        const Lock lock(m_gate);
        m_progressMap[step] = static_cast<Percent>((percent > 100 ? 100 : percent));
    }
    {
        Log_Debug(m_logger) << "upgrade progress: " << static_cast<UInt16>(getProgress()) << "%";
    }
}

void DataMgr::incProgress(Step step, Percent percent)
{
    {
        const Lock lock(m_gate);
        if (percent > m_progressMap[step]) {
            m_progressMap[step] = static_cast<Percent>(percent > 100 ? 100 : percent);
        }
    }
    {
        Log_Debug(m_logger) << "inc upgrade progress: " << static_cast<UInt16>(getProgress()) << "%";
    }
}

void DataMgr::setReady(Bool ready)
{
    m_isReady = ready;
}

Bool DataMgr::getReady() const
{
    return m_isReady;
}

void DataMgr::reset()
{
    {
        const Lock lock(m_gate);
        for (auto& it : m_progressMap) {
            it.second = 0;
        }
    }
    m_isReady = false;
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
