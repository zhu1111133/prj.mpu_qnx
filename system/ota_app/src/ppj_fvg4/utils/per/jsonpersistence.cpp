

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
#include "jsonpersistence.hpp"
#include "fileUtility.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace per
{
static String json_path{"/ota/ota_db.json"};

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
    if (m_config == nullptr) {
        init();
    }
    return m_config != nullptr;
}

void JsonPersistence::init()
{
    if (m_config == nullptr) {
        loadFile();
    }
    // check again, in case that the json file broken, we remove it and reload again
    if (m_config == nullptr) {
        loadFile();
    }
}

void JsonPersistence::loadFile()
{
    if (m_type == JsonType::kFile) {
        json_path = m_name;
        if (!utl::fileExists(json_path.c_str())) {
            if (!utl::createPath(json_path.c_str())) {
                std::cout << "[Error] : can't create persist" << std::endl;
            }

            try {
                std::ofstream ofs;
                ofs.open(json_path.c_str(), std::ofstream::out);
                if (ofs.good()) {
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
    else {
        std::stringstream ss;
        ss << m_name;
        m_config = std::make_shared<JSONConfiguration>(ss);
    }
}

String JsonPersistence::GetValue(const String& key, const String& default_value)
{
    try {
        if (checkInit()) {
            return m_config->getRawString(key.c_str(), default_value.c_str());
        }
        else {
            return "";
        }
    }
    catch (...) {
        return "";
    }
}

UInt8 JsonPersistence::GetValue(const String& key, UInt8 default_value)
{
    try {
        if (checkInit()) {
            return static_cast<UInt8>(m_config->getUInt(key.c_str(), default_value));
        }
        else {
            return 0;
        }
    }
    catch (...) {
        return 0;
    }
}

UInt16 JsonPersistence::GetValue(const String& key, UInt16 default_value)
{
    try {
        if (checkInit()) {
            return static_cast<UInt16>(m_config->getUInt(key.c_str(), default_value));
        }
        else {
            return 0;
        }
    }
    catch (...) {
        return 0;
    }
}

UInt32 JsonPersistence::GetValue(const String& key, UInt32 default_value)
{
    try {
        if (checkInit()) {
            return m_config->getUInt(key.c_str(), default_value);
        }
        else {
            return 0;
        }
    }
    catch (...) {
        return 0;
    }
}

UInt64 JsonPersistence::GetValue(const String& key, UInt64 default_value)
{
    try {
        if (checkInit()) {
            return m_config->getUInt64(key.c_str(), default_value);
        }
        else {
            return 0;
        }
    }
    catch (...) {
        return 0;
    }
}

Bool JsonPersistence::GetValue(const String& key, Bool default_value)
{
    try {
        if (checkInit()) {
            return m_config->getBool(key.c_str(), default_value);
        }
        else {
            return false;
        }
    }
    catch (...) {
        return false;
    }
}

Bool JsonPersistence::StoreValue(const String& key, const String& value)
{
    try {
        if (checkInit()) {
            m_config->setString(key.c_str(), value.c_str());
            std::ofstream config{json_path.c_str(), std::ofstream::out};
            m_config->save(config);
            config.close();
            return true;
        }
        else {
            return false;
        }
    }
    catch (...) {
        return false;
    }
}

Bool JsonPersistence::StoreValue(const String& key, UInt8 value)
{
    try {
        if (checkInit()) {
            m_config->setUInt(key.c_str(), value);
            std::ofstream config{json_path.c_str(), std::ofstream::out};
            m_config->save(config);
            config.close();
            return true;
        }
        else {
            return false;
        }
    }
    catch (...) {
        return false;
    }
}

Bool JsonPersistence::StoreValue(const String& key, UInt16 value)
{
    try {
        if (checkInit()) {
            m_config->setUInt(key.c_str(), value);
            std::ofstream config{json_path.c_str(), std::ofstream::out};
            m_config->save(config);
            config.close();
            return true;
        }
        else {
            return false;
        }
    }
    catch (...) {
        return false;
    }
}

Bool JsonPersistence::StoreValue(const String& key, UInt32 value)
{
    try {
        if (checkInit()) {
            m_config->setUInt(key.c_str(), value);
            std::ofstream config{json_path.c_str(), std::ofstream::out};
            m_config->save(config);
            config.close();
            return true;
        }
        else {
            return false;
        }
    }
    catch (...) {
        return false;
    }
}

Bool JsonPersistence::StoreValue(const String& key, UInt64 value)
{
    try {
        if (checkInit()) {
            m_config->setUInt64(key.c_str(), value);
            std::ofstream config{json_path.c_str(), std::ofstream::out};
            m_config->save(config);
            config.close();
            return true;
        }
        else {
            return false;
        }
    }
    catch (...) {
        return false;
    }
}

Bool JsonPersistence::StoreValue(const String& key, Bool value)
{
    try {
        if (checkInit()) {
            m_config->setBool(key.c_str(), value);
            std::ofstream config{json_path.c_str(), std::ofstream::out};
            m_config->save(config);
            config.close();
            return true;
        }
        else {
            return false;
        }
    }
    catch (...) {
        return false;
    }
}

void JsonPersistence::Remove(const String& key)
{
    try {
        if (checkInit()) {
            m_config->remove(key.c_str());
        }
    }
    catch (...) {
    }
}

void JsonPersistence::save(std::ostream& ostr, UInt32 indent) const
{
    try {
        if (m_config != nullptr) {
            m_config->save(ostr, indent);
        }
    }
    catch (...) {
    }
}

}  // namespace per
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
