/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_SRC_LCP_DUMMY_HPP
#define CRYPTO_API_SRC_LCP_DUMMY_HPP

#include "Base.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace lcp
{

class Dummy final : public Base
{
public:
    using Base::Base;

    core::Result<void> Init() override;
};

} // namespace lcp
} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
