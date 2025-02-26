#ifndef DAEMON_MOCKS_MOCKDEPLOYMENTMANAGER_HPP
#define DAEMON_MOCKS_MOCKDEPLOYMENTMANAGER_HPP

#include <gmock/gmock.h>

#include "ksp/IDeploymentManager.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{

using namespace ::testing;


class MockIDeploymentManager : public IDeploymentManager
{

};

} // namespace ksp
} // namespace crypto
} // namespace svc

#endif // end of DAEMON_MOCKS_MOCKDEPLOYMENTMANAGER_HPP
