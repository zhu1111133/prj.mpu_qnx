//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins
#include "mockins/pipc/sd/Runtime.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/sd/App.hpp"
#undef private
#undef protected

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace sd;
using namespace sd::mock;

namespace test
{
namespace sd_ut
{
// clang-format off    
/// @defgroup SD_App_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SD_App_UT
///     :id: TS_UT_SD_App_Test
///     :status: accepted
///     :tests: SC_PIPC_SD
///     :tags: test_interface
///
///     **Test Design**
///         The main scope of this test is to check the constructor of SD App class.
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is not applicable, this tests the only public function of the sd App class.
///         - **boundary testing** is not applicable, no superior nor inferior limits are involved.
///         - **requirement based testing** is not applicable, requirements are not present, but they are tested in COM.
///         - **interface testing** is applicable, all public functions tested.
///
///     **Extended test techniques rationale**
///         - App(TArgs&&.\.. args) : TApp(std::forward\<TArgs\>(args).\..)
///             - interface testing: applicable, this is a public function of the sd App class and it is tested
///
///     .. doxygengroup:: SD_App_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class SD_App_UT : public ::testing::Test
{
public:
    /** @brief Test Class for App. */
    class MockApp
    {
    public:
        MockApp(Mock_Runtime& runtime) : runtime_(runtime)
        {
            EXPECT_CALL(*this, doRegistration());
            EXPECT_CALL(*this, doUnregistration());
            EXPECT_CALL(runtime_, threadSync);
        }

    protected:
        MOCK_METHOD0(doRegistration, void());
        MOCK_METHOD0(doUnregistration, void());
        Mock_Runtime& runtime_;
    };

    /** @brief Mocked runtime. */
    Mock_Runtime runtime;
};
// clang-format off
/// @addtogroup SD_App_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Construction and destruction**
///
/// **Test Steps**
///     #. Declare and initialize sd::App\<MockApp\> app {runtime} which uses a mocked runtime.
///     #. The constructor calls doRegistration().
///     #. The destructor calls doUnregistration().
///
/// **Expected Result**
///     #. Construction and destruction works as intended and no errors are thrown.
///
/// @endverbatim
// clang-format on
TEST_F(SD_App_UT, Construction_Destruction)
{
    sd::App<MockApp> app{runtime};
}

} // namespace rte_ut
} // namespace test
