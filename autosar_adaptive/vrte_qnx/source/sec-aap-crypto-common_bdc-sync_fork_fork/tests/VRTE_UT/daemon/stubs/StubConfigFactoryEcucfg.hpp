#ifndef STUB_CONFIGFACTORY_ECUCFG_HPP
#define STUB_CONFIGFACTORY_ECUCFG_HPP

#include "config/IKeyManagerConfig.hpp"
#include "MockIKeyManagerConfig.hpp"

namespace svc
{
namespace crypto
{
namespace config
{

bool Init(const std::string& keyParserType)
{
    static_cast<void>(keyParserType);
    return true;
}

IKeyManagerConfig& GetInstance()
{
    static test::MockIKeyManagerConfig iKeyM;
    return iKeyM;
}

void resetInstance()
{
    // Helper API to Delete and Re-Create static IKeyManagerConfig instance
    // Manual call to the Dtor + usage of placement new to target the instance returned by GetInstance
    auto& instance = GetInstance();
    static_cast<test::MockIKeyManagerConfig&>(instance).~MockIKeyManagerConfig();
    new (&instance) test::MockIKeyManagerConfig();
}

} // namespace config
} // namespace crypto
} // namespace svc

#endif /* STUB_CONFIGFACTORY_ECUCFG_HPP */
