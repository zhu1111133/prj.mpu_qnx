//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mocks
#include "mocks/pipc/rte/Mock_IRuntime.hpp"

// Unit under Test
#include "pipc/loan/ServerConfiguration.hpp"
#include "pipc/rpc/LoanServerFireAndForgetUntyped.hpp"

// Regular includes
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace rte::mock;
using namespace rpc;

namespace test
{
namespace rpc_ut
{
/// @defgroup LoanServerFireAndForgetUntyped_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanServerFireAndForgetUntyped_UT
///     :id: TS_UT_LoanServerFireAndForgetUntyped
///     :status: accepted
///     :tests: SC_PIPC_RPC
///     :tags: test_equi_class, test_boundary
///
///     **Test Design**
///
///         The main scope of this test is to check the constructor of the LoanServerFireAndForgetUntyped class.
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable. The function that is being tested, different classes are identified. See extended rationale.
///         - **boundary testing**  is applicable, different values that are either smaller than the inferior limit or bigger than the superior limit are involved. See extended rationale.
///         - **requirement based testing** is not applicable, the requirements are tested in COM.
///         - **interface testing** is not applicable, the return code of public methods of the LoanServerFireAndForgetUntyped class is not asserted.
///
///     **Extended test techniques rationale**
///
///         - pipc::rpc::LoanServerFireAndForgetUntyped<...>::LoanServerFireAndForgetUntyped(pipc::session::ProviderId providerId, pipc::rte::IRuntime &runtime, pipc::loan::ServerConfiguration serverConfiguration && pipc::session::ProviderId providerId, pipc::rte::IRuntime &runtime, size_t sampleSize)
///             - equivalence classes testing: applicable. Identified equi classes:
///                 - Call LoanServerFireAndForgetUntyped constructor with parameter *size_t*.
///                 - Call LoanServerFireAndForgetUntyped with parameter *loan::ServerConfiguration*.
///
///             - boundary testing: applicable, the constructor receives the maximum allowed value for *sampleSize* (*PIPC_MAX_PENDING_RPC_REQUESTS*), this is applicable for the first equi class.
/// 
///
///     .. doxygengroup:: LoanServerFireAndForgetUntyped_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class LoanServerFireAndForgetUntyped_UT : public ::testing::Test
{
public:
    LoanServerFireAndForgetUntyped_UT()
    {
    }
};

/// @addtogroup LoanServerFireAndForgetUntyped_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call the LoanServerFireAndForgetUntyped constructor.**
///
/// **Test Steps**
///     #. Call the constructor with the size specified as an argument.
///     #. Call the constructor with config as the argument.
///
/// **Expected Result**
///     #. It completes without error.
///     #. It completes without error.
///
/// @endverbatim
TEST_F(LoanServerFireAndForgetUntyped_UT, Constructors)
{
    session::ProviderId MyProviderId{1, 2, 3};
    Mock_IRuntime runtime;

    // Call LoanServerFireAndForgetUntyped with parameter "size_t".
    LoanServerFireAndForgetUntyped<> test1serverFireAndForgetUntyped{MyProviderId,
                                                                     runtime,
                                                                     PIPC_MAX_PENDING_RPC_REQUESTS};

    // Call LoanServerFireAndForgetUntyped with parameter "loan::ServerConfiguration".
    loan::ServerConfiguration serverConfig{4U, 10U};
    LoanServerFireAndForgetUntyped<> test2serverFireAndForgetUntyped{MyProviderId, runtime, serverConfig};
}

} // namespace rpc_ut
} // namespace test
