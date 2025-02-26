#include "config/ConfigFactory.hpp"

#include "MockIKeyManagerConfig.hpp"

namespace svc
{
namespace crypto
{
namespace config
{

bool Init(const std::string& keyParserType)
{
    return true;
}

IKeyManagerConfig& GetInstance()
{
    static test::MockIKeyManagerConfig o;
    return o;
}

} // namespace config
} // namespace crypto
} // namespace svc
