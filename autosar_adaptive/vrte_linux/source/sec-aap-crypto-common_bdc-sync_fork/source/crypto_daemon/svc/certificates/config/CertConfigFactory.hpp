#ifndef CERTCONFIGFACTORY_HPP
#define CERTCONFIGFACTORY_HPP

#include <mutex>

#include "ICertManagerConfig.hpp"
#include "certificates/certlib/ICertLib.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{
ICertManagerConfig& GetCertManagerInstance(const ICertLib& lib);
} // namespace certstore
} // namespace crypto
} // namespace svc

#endif /* CERTCONFIGFACTORY_HPP */
