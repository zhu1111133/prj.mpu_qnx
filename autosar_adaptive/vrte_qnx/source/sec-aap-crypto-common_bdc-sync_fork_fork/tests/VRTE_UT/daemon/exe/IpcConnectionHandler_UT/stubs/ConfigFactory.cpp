#include "config/ConfigFactory.hpp"

#include "MockIKeyManagerConfig.hpp"

namespace svc
{
namespace crypto
{
namespace config
{

IKeyManagerConfig& GetInstance()
{
    static testing::NiceMock<test::MockIKeyManagerConfig> o;
    return o;
}

} // namespace config
} // namespace crypto
} // namespace svc
