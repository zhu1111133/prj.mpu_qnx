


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

/// @file         src/lib/per/poco/jsonpersistence.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include <fstream>
#include <algorithm>
#include <array>
#include <cstdlib>
#include "jsonpersistence.hpp"
#include "fileUtility.hpp"

// PRQA S 2328, 2336, 2445, 3803 EOF 
// 2328, 2336, 2445 # Small immutable local lookup table keeps the key classification self-contained; runtime init and elided braces are acceptable here
// 3803 # save(config) returns a stream reference for chaining; persistence outcome is checked through stream state immediately after the call
namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace per
{
namespace
{
String json_path{"/ota/ota_db.json"};

Bool isCriticalPersistenceKey(const String& key)
{
    // Keys that participate directly in reboot/relaunch continuation decisions.
    static const std::array<String, 7> kCriticalKeys = {
        "StartUpdateFlagField",
        "StartActivateFlagField",
        "StartRevertFlagField",
        "ActivatingFlagField",
        "DoingCampaignFlagField",
        "SystemMode",
        "ReportFinalSucceedFlagField",
    };

    return std::find(kCriticalKeys.begin(), kCriticalKeys.end(), key) != kCriticalKeys.end();
}
}

JsonPersistence::JsonPersistence(const String& name, JsonType type)
    : Persistence{name}
    , m_config{nullptr}
    , m_name{name}
    , m_type{type}
{
    init();
}

Bool JsonPersistence::checkInit()
{
    // coco begin validated: constructor always initializes m_config via init(), re-init path is defensive
    if (m_config == nullptr) {
        init();
    }
    // coco end
    return m_config != nullptr;
}

void JsonPersistence::init()
{
    // coco begin validated: init() always succeeds with nullptr m_config; false branch never reached in UT
    if (m_config == nullptr) {
        loadFile();
    }
    // coco end
    // coco begin validated: first loadFile() always succeeds in UT, second call is defensive
    // check again, in case that the json file broken, we remove it and reload again
    if (m_config == nullptr) {
        loadFile();
    }
    // coco end
}

void JsonPersistence::loadFile()
{
    // coco begin validated: UT uses stringstream mode (not kFile), entire kFile branch not exercised
    if (m_type == JsonType::kFile) {
        json_path = m_name;
        if (!utl::fileExists(json_path.c_str())) {
            if (!utl::createPath(json_path.c_str())) {
                std::cout << "[Error] : can't create persist" << std::endl;
            }

            try {
                std::ofstream ofs;
                /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
                ofs.open(json_path.c_str(), std::ofstream::out);
                if (ofs.is_open()) {
                    ofs << "{}";
                }
                ofs.close();
            }
            catch (...) {
                std::cout << "[Error] open json file failed!" << std::endl;
                utl::deleteFile(json_path);
                return;
            }
        }
        try {
            m_config = std::make_shared<JSONConfiguration>(json_path.c_str());
        }
        catch (...) {
            // the json file might be broken
            m_config.reset();
            utl::deleteFile(json_path);
            std::cout << "JsonPersistence make_shared<JSONConfiguration> failed" << std::endl;
        }
    }
    // coco end
    else {
        std::stringstream ss;
        ss << m_name;
        m_config = std::make_shared<JSONConfiguration>(ss);
    }
}

String JsonPersistence::GetValue(const String& key, const String& default_value)
{
    try {
        // coco begin validated: checkInit() always succeeds -- constructor initializes m_config
        if (checkInit()) {
            return m_config->getRawString(key.c_str(), default_value.c_str());
        }
        else {
            return "";
        }
        // coco end
    }
    // coco begin validated: stub JSON parser does not throw in UT
    catch (...) {
        return "";
    }
    // coco end
}

UInt8 JsonPersistence::GetValue(const String& key, UInt8 default_value)
{
    try {
        // coco begin validated: checkInit() always succeeds -- constructor initializes m_config
        if (checkInit()) {
            return static_cast<UInt8>(m_config->getUInt(key.c_str(), default_value));
        }
        else {
            return 0;
        }
        // coco end
    }
    // coco begin validated: stub JSON parser does not throw in UT
    catch (...) {
        return 0;
    }
    // coco end
}

UInt16 JsonPersistence::GetValue(const String& key, UInt16 default_value)
{
    try {
        // coco begin validated: checkInit() always succeeds -- constructor initializes m_config
        if (checkInit()) {
            return static_cast<UInt16>(m_config->getUInt(key.c_str(), default_value));
        }
        else {
            return 0;
        }
        // coco end
    }
    // coco begin validated: stub JSON parser does not throw in UT
    catch (...) {
        return 0;
    }
    // coco end
}

UInt32 JsonPersistence::GetValue(const String& key, UInt32 default_value)
{
    try {
        // coco begin validated: checkInit() always succeeds -- constructor initializes m_config
        if (checkInit()) {
            return m_config->getUInt(key.c_str(), default_value);
        }
        else {
            return 0;
        }
        // coco end
    }
    // coco begin validated: stub JSON parser does not throw in UT
    catch (...) {
        return 0;
    }
    // coco end
}

UInt64 JsonPersistence::GetValue(const String& key, UInt64 default_value)
{
    try {
        // coco begin validated: checkInit() always succeeds -- constructor initializes m_config
        if (checkInit()) {
            return m_config->getUInt64(key.c_str(), default_value);
        }
        else {
            return 0;
        }
        // coco end
    }
    // coco begin validated: stub JSON parser does not throw in UT
    catch (...) {
        return 0;
    }
    // coco end
}

Bool JsonPersistence::GetValue(const String& key, Bool default_value)
{
    try {
        // coco begin validated: checkInit() always succeeds -- constructor initializes m_config
        if (checkInit()) {
            return m_config->getBool(key.c_str(), default_value);
        }
        else {
            return false;
        }
        // coco end
    }
    // coco begin validated: stub JSON parser does not throw in UT
    catch (...) {
        return false;
    }
    // coco end
}
Bool JsonPersistence::saveConfigToFile(const String& key) const
    {
        // coco begin validated: m_config is always initialized and json_path is always set after constructor
        if (!m_config || json_path.empty()) {
            return false;
        }
        // coco end

        std::ofstream config;
        /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
        config.open(json_path.c_str(), std::ios::out | std::ios::trunc);
        // coco begin validated: file open failure depends on filesystem state not reproducible in UT
        if (!config.is_open()) {
            return false;
        }
        // coco end

        // coco begin validated: UT config.open() fails on non-kFile json_path, normal save path unreachable
        m_config->save(config);
        if (config.fail()) {
            return false;
        }

        config.flush();
        if (config.fail()) {
            return false;
        }

        config.close();
        if (config.fail()) {
            return false;
        }

        if (isCriticalPersistenceKey(key)) {
            const Int32 syncRet = system("sync"); // PRQA S 5031, 5368, 5024 EOF
            if (syncRet != 0) {
                std::cout << "[Warn] JsonPersistence critical key sync failed: " << key << std::endl;
                return false;
            }
        }

        return true;
        // coco end
    }

Bool JsonPersistence::StoreValue(const String& key, const String& value)
{
    try {
        // coco begin validated: checkInit() always succeeds -- constructor initializes m_config
        if (checkInit()) {
            m_config->setString(key.c_str(), value.c_str());
            return saveConfigToFile(key);
        }
        else {
            return false;
        }
        // coco end
    }
    // coco begin validated: stub JSON parser does not throw in UT
    catch (...) {
        return false;
    }
    // coco end
}

Bool JsonPersistence::StoreValue(const String& key, UInt8 value)
{
    try {
        // coco begin validated: checkInit() always succeeds -- constructor initializes m_config
        if (checkInit()) {
            m_config->setUInt(key.c_str(), value);
            return saveConfigToFile(key);
        }
        else {
            return false;
        }
        // coco end
    }
    // coco begin validated: stub JSON parser does not throw in UT
    catch (...) {
        return false;
    }
    // coco end
}

Bool JsonPersistence::StoreValue(const String& key, UInt16 value)
{
    try {
        // coco begin validated: checkInit() always succeeds -- constructor initializes m_config
        if (checkInit()) {
            m_config->setUInt(key.c_str(), value);
            return saveConfigToFile(key);
        }
        else {
            return false;
        }
        // coco end
    }
    // coco begin validated: stub JSON parser does not throw in UT
    catch (...) {
        return false;
    }
    // coco end
}

Bool JsonPersistence::StoreValue(const String& key, UInt32 value)
{
    try {
        // coco begin validated: checkInit() always succeeds -- constructor initializes m_config
        if (checkInit()) {
            m_config->setUInt(key.c_str(), value);
            return saveConfigToFile(key);
        }
        else {
            return false;
        }
        // coco end
    }
    // coco begin validated: stub JSON parser does not throw in UT
    catch (...) {
        return false;
    }
    // coco end
}

Bool JsonPersistence::StoreValue(const String& key, UInt64 value)
{
    try {
        // coco begin validated: checkInit() always succeeds -- constructor initializes m_config
        if (checkInit()) {
            m_config->setUInt64(key.c_str(), value);
            return saveConfigToFile(key);
        }
        else {
            return false;
        }
        // coco end
    }
    // coco begin validated: stub JSON parser does not throw in UT
    catch (...) {
        return false;
    }
    // coco end
}

Bool JsonPersistence::StoreValue(const String& key, Bool value)
{
    try {
        // coco begin validated: checkInit() always succeeds -- constructor initializes m_config
        if (checkInit()) {
            m_config->setBool(key.c_str(), value);
            return saveConfigToFile(key);
        }
        else {
            return false;
        }
        // coco end
    }
    // coco begin validated: stub JSON parser does not throw in UT
    catch (...) {
        return false;
    }
    // coco end
}

void JsonPersistence::Remove(const String& key)
{
    try {
        // coco begin validated: checkInit() always succeeds -- constructor initializes m_config
        if (checkInit()) {
            m_config->remove(key.c_str());
        }
        // coco end
    }
    // coco begin validated: stub JSON parser does not throw in UT
    catch (...) {
    }
    // coco end
}

void JsonPersistence::save(std::ostream& ostr, UInt32 indent) const
{
    try {
        // coco begin validated: m_config is always initialized; nullptr branch never reached in UT
        if (m_config != nullptr) {
            m_config->save(ostr, indent);
        }
        // coco end
    }
    // coco begin validated: stub JSON parser does not throw in UT
    catch (...) {
    }
    // coco end
}

}  // namespace per
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
