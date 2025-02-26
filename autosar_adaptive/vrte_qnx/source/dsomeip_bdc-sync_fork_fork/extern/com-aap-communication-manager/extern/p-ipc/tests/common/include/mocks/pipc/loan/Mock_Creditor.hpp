//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
template<size_t MaxLoans>
class Mock_Creditor
{
public:
    MOCK_METHOD0(getActiveLoans, size_t());
    MOCK_METHOD1(restitute, ReturnCode(Mock_LoanId));
    MOCK_METHOD1(reclaim, void(DebitorId));
    MOCK_METHOD1(init, void(size_t));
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
