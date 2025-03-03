#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKVOLATILETRUSTEDCONTAINER_HPP_
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKVOLATILETRUSTEDCONTAINER_HPP_

#include "gmock/gmock.h"

#include "volatile_trusted_container.h"

using namespace ::testing;

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
class MockVolatileTrustedContainer : public VolatileTrustedContainer
{
public:
    MOCK_METHOD(IOInterface&, GetIOInterface, (), (const, noexcept));
};
} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif // SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKVOLATILETRUSTEDCONTAINER_HPP_
