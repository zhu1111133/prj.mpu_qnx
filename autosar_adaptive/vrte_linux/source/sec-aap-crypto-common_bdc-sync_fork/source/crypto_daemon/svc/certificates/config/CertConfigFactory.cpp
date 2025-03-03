#include "CertConfigFactory.hpp"

#include "CryptoLog.hpp"
#include "EcuCfgCertManagerConfig.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{
/* RULECHECKER_comment(8, 1, check_static_object_dynamic_initialization,
"even if in general, using non-const global and static variables obscures the true dependencies of \
an API, and makes the code more difficult to maintain, in this case it is ok as \
CertConfigFactory is a singleton design pattern, and GetInstance is the standard name \
for the getter method of a singleton class. therefore it is not less readable in this \
particular case", true) */
ICertManagerConfig& GetCertManagerInstance(const ICertLib& lib)
{
    static EcuCfgCertManagerConfig o(lib);
    return o;
}

} // namespace certstore
} // namespace crypto
} // namespace svc
