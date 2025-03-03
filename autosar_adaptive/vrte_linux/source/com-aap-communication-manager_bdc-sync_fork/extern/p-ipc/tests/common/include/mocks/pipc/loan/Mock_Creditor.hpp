/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_LOAN_MOCK_CREDITOR_HPP
#define PIPC_LOAN_MOCK_CREDITOR_HPP

#include "mocks/pipc/loan/Mock_LoanId.hpp"
#include "mocks/pipc/loan/Mock_SamplePtr.hpp"
// #include "pipc/loan/LoanId.hpp"
// #include "pipc/loan/SamplePtr.hpp"
#include "pipc/ReturnCode.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace loan
{
namespace mock
{
template<size_t NLoans>
class Mock_Creditor
{
public:
    MOCK_METHOD0(getActiveLoans, size_t());
    MOCK_METHOD1(restitute, ReturnCode(Mock_LoanId));
    MOCK_METHOD1(reclaim, void(DebitorId));
    MOCK_METHOD2(addDebitors, ReturnCode(Mock_LoanId, uint64_t));

    MOCK_METHOD0(loan_, Mock_LoanId&());
    template<typename T>
    Mock_LoanId& loan(Mock_SamplePtr<T>&, uint64_t)
    {
        return loan_();
    }
};

} // namespace mock
} // namespace loan
} // namespace pipc

#endif
