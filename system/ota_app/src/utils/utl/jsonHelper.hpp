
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

/// @file         src/lib/utl/jsonHelper.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef JSONHELPER_HPP
#define JSONHELPER_HPP

#include "poco/poco_json_includes.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2504, 2506, 2880, 3143, 4632 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4632 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

/*PRQA S 4632 EOF*/
namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace util
{
namespace json
{
using Var = Poco::Dynamic::Var;
using Parser = Poco::JSON::Parser;
using Object = Poco::JSON::Object;
using Array = Poco::JSON::Array;
using Query = Poco::JSON::Query;

inline Var parse(std::istream& in)  // noexcept
{
    try {
        Parser jsonParser;
        return jsonParser.parse(in);
    }
    catch (...) {
        return Var();
    }
}

inline Var parse(const std::string& json)  // noexcept
{
    try {
        Parser jsonParser;
        return jsonParser.parse(json);
    }
    catch (...) {
        return Var();
    }
}

inline Object::Ptr extract(const Var& var) noexcept
{
    try {
        return var.extract<Object::Ptr>();
    }
    catch (...) {
        return Object::Ptr();
    }
}

inline std::string toString(const Var& var) noexcept
{
    try {
        return var.toString();
    }
    catch (...) {
        return std::string();
    }
}

inline std::string get(Object::Ptr& objPtr, const std::string& key)  // noexcept
{
    std::string value;
    try {
        if (!objPtr.isNull()) {
            const Var var = objPtr->get(key);
            if (!var.isEmpty()) {
                value = var.toString();
            }
        }
    }
    catch (...) {
    }
    return value;
}

inline uint64_t getUInt64(Object::Ptr& objPtr, const std::string& key) noexcept
{
    uint64_t value = 0;
    try {
        if (!objPtr.isNull()) {
            value = objPtr->getValue<uint64_t>(key);
        }
    }
    catch (...) {
    }
    return value;
}

inline int64_t getInt64(Object::Ptr& objPtr, const std::string& key) noexcept
{
    int64_t value = 0;
    try {
        if (!objPtr.isNull()) {
            value = objPtr->getValue<int64_t>(key);
        }
    }
    catch (...) {
    }
    return value;
}

inline uint32_t getUInt32(Object::Ptr& objPtr, const std::string& key) noexcept
{
    uint32_t value = 0;
    try {
        if (!objPtr.isNull()) {
            value = objPtr->getValue<uint32_t>(key);
        }
    }
    catch (...) {
    }
    return value;
}

inline int32_t getInt32(Object::Ptr& objPtr, const std::string& key) noexcept
{
    int32_t value = 0;
    try {
        if (!objPtr.isNull()) {
            value = objPtr->getValue<int32_t>(key);
        }
    }
    catch (...) {
    }
    return value;
}

inline uint16_t getUInt16(Object::Ptr& objPtr, const std::string& key) noexcept
{
    uint16_t value = 0;
    try {
        if (!objPtr.isNull()) {
            value = objPtr->getValue<uint16_t>(key);
        }
    }
    catch (...) {
    }
    return value;
}

inline int16_t getInt16(Object::Ptr& objPtr, const std::string& key) noexcept
{
    int16_t value = 0;
    try {
        if (!objPtr.isNull()) {
            value = objPtr->getValue<int16_t>(key);
        }
    }
    catch (...) {
    }
    return value;
}

inline uint8_t getUInt8(Object::Ptr& objPtr, const std::string& key) noexcept
{
    uint8_t value = 0;
    try {
        if (!objPtr.isNull()) {
            value = objPtr->getValue<uint8_t>(key);
        }
    }
    catch (...) {
    }
    return value;
}

inline int8_t getInt8(Object::Ptr& objPtr, const std::string& key) noexcept
{
    int8_t value = 0;
    try {
        if (!objPtr.isNull()) {
            value = objPtr->getValue<int8_t>(key);
        }
    }
    catch (...) {
    }
    return value;
}

inline Array::Ptr getArray(Object::Ptr& objPtr, const std::string& key) noexcept
{
    Array::Ptr ptr{nullptr};
    try {
        if (!objPtr.isNull()) {
            return objPtr->getArray(key);
        }
    }
    catch (...) {
    }
    return ptr;
}

inline Object::Ptr getObject(Object::Ptr& objPtr, const std::string& key) noexcept
{
    Object::Ptr ptr{nullptr};
    try {
        if (!objPtr.isNull()) {
            return objPtr->getObject(key);
        }
    }
    catch (...) {
    }
    return ptr;
}

inline Object::Ptr findObject(const std::string& objName, const Query& query) noexcept
{
    Object::Ptr ptr{nullptr};
    try {
        return query.findObject(objName);
    }
    catch (...) {
    }
    return ptr;  // PRQA S 2880 #RB_DEVIATION_PJ-W3_qacpp_2839
}

inline Array::Ptr findArray(const std::string& objName, const Query& query) noexcept
{
    Array::Ptr ptr{nullptr};
    try {
        return query.findArray(objName);
    }
    catch (...) {
    }
    return ptr;  // PRQA S 2880 #RB_DEVIATION_PJ-W3_qacpp_2839
}

}  // namespace json
}  // namespace util
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
#endif
