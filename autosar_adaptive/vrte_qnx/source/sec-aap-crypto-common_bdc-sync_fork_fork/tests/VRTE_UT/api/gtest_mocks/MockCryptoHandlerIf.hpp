/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKCRYPTOHANDLERIF_HPP_
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKCRYPTOHANDLERIF_HPP_

#include "CryptoHandlerIf.hpp"
#include "IpcCommonTypes.hpp"
#include "mem_region.h"
#include "gmock/gmock.h"

using namespace ::testing;

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
class MockCryptoHandlerIf : public CryptoHandlerIf
{
public:
    MOCK_METHOD(core::Result<bool>,
                digestCompare,
                (const ipc::ReqID, ReadOnlyMemRegion, std::size_t),
                (const, override));
};
} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
