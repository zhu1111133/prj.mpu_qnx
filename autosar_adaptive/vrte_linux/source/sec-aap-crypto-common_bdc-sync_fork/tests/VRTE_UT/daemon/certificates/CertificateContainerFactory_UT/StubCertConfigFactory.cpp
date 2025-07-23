#include "MockCertManagerConfigCertFactory.hpp"
#include "certificates/config/CertConfigFactory.hpp"
#include "certificates/config/ICertManagerConfig.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{
ICertManagerConfig& GetCertManagerInstance(const ICertLib& lib)
{
    static MockCertManagerConfig obj(lib);
    return obj;
}

} // namespace certstore
} // namespace crypto
} // namespace svc
