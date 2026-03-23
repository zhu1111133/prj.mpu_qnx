#pragma once

#include <map>
#include <ostream>
#include <string>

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

    unsigned int getUInt(const char* key, unsigned int defaultValue = 0) const
    {
        auto it = m_data.find(key);
        return (it != m_data.end()) ? it->second : defaultValue;
    }

    void setUInt(const char* key, unsigned int value)
    {
        m_data[key] = value;
    }

    void save(std::ostream&) const {}

private:
    std::map<std::string, unsigned int> m_data;
};

}  // namespace Util
}  // namespace Poco
