/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_LOAN_MOCK_LOAN_ID_HPP
#define PIPC_LOAN_MOCK_LOAN_ID_HPP

#include <gmock/gmock.h>

namespace pipc
{
namespace loan
{
namespace mock
{
using DebitorId = uint8_t;

class Mock_LoanId
{
public:
    Mock_LoanId get(size_t) const
    {
        return Mock_LoanId();
    }
};

} // namespace mock
} // namespace loan
} // namespace pipc

#endif
