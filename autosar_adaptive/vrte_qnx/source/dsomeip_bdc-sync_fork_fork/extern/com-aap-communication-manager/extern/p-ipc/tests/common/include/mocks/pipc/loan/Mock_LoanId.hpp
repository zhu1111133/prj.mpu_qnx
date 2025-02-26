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
