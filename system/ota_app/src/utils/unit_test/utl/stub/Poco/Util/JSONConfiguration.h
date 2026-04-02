#pragma once

#include <map>
#include <ostream>
#include <string>
#include <sstream>

namespace Poco {
namespace Util {

class AbstractConfiguration {
public:
    virtual ~AbstractConfiguration() = default;
};

class JSONConfiguration : public AbstractConfiguration {
public:
    JSONConfiguration() = default;
    explicit JSONConfiguration(const char*) {}
    explicit JSONConfiguration(std::istream&) {}

    std::string getRawString(const char* key, const char* defaultValue) const
    {
        auto it = m_strData.find(key);
        return (it != m_strData.end()) ? it->second : defaultValue;
    }

    void setString(const char* key, const char* value)
    {
        m_strData[key] = value;
    }

    unsigned int getUInt(const char* key, unsigned int defaultValue = 0) const
    {
        auto it = m_uintData.find(key);
        return (it != m_uintData.end()) ? it->second : defaultValue;
    }

    void setUInt(const char* key, unsigned int value)
    {
        m_uintData[key] = value;
    }

    unsigned long long getUInt64(const char* key, unsigned long long defaultValue = 0) const
    {
        auto it = m_uint64Data.find(key);
        return (it != m_uint64Data.end()) ? it->second : defaultValue;
    }

    void setUInt64(const char* key, unsigned long long value)
    {
        m_uint64Data[key] = value;
    }

    bool getBool(const char* key, bool defaultValue = false) const
    {
        auto it = m_boolData.find(key);
        return (it != m_boolData.end()) ? it->second : defaultValue;
    }

    void setBool(const char* key, bool value)
    {
        m_boolData[key] = value;
    }

    void remove(const char* key)
    {
        m_strData.erase(key);
        m_uintData.erase(key);
        m_uint64Data.erase(key);
        m_boolData.erase(key);
    }

    void save(std::ostream&) const {}
    void save(std::ostream&, unsigned int) const {}

private:
    mutable std::map<std::string, std::string> m_strData;
    mutable std::map<std::string, unsigned int> m_uintData;
    mutable std::map<std::string, unsigned long long> m_uint64Data;
    mutable std::map<std::string, bool> m_boolData;
};

}  // namespace Util
}  // namespace Poco
