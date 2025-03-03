// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#include "grantstore.hpp"
#include <gmock/gmock.h>

template <typename GrantType>
class GrantStoreMock : public ara::iam::grantstore::GrantStore<GrantType>
{
public:
    GrantStoreMock() = default;

    ~GrantStoreMock() = default;

    MOCK_METHOD1_T(IsGrantExists, bool(GrantType &));
};