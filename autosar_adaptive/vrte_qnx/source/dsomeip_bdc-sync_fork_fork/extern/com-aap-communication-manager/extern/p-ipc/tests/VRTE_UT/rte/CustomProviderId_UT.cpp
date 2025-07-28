//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#define private public
#include "pipc/rte/ProviderId.hpp"
#undef private

#include <gtest/gtest.h>

using namespace pipc;
using namespace rte;
using namespace ::testing;

namespace test
{
namespace rte_UT
{

/// @defgroup CustomProviderId_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CustomProviderId_UT
///     :id: TS_UT_CustomProviderId
///     :status: accepted
///     :tests: SC_PIPC_RTE
///     :tags: test_equi_class, test_boundary, test_interface
///
///
///     **Test design**
///
///         This test is about checking the construction and the initialisation of the rte CustomProviderId object.
///         It contains a single test that creates the object, being further initialised by the class constructor,
///         its fields being checked (the data and the context).
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. The object is being created with its specific parameters which present some restrictions upon initialisation of the object. See extended rationale.
///         - **boundary testing**: not applicable. No superior nor inferior limit values are involved.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The fields of the object after its initialisation are being asserted.
///
///     *Extended test techniques rationale*
///
///     - pipc::rte::CustomProviderId<Format, Context>::CustomProviderId(TArgs \&\&...args)
///         - equi class testing: applicable. Identified equi classes:
///             - alignment of the format is \<= 8 : creation happens successfully
///                 - size of the alignment \<= 16 : creation happens successfully
///                 - size of the alignment \> 16 : creation fails
///
///             - alignment of the format is \> 8 : creation fails
///                 - with the subclasses above
///
///             - args{nullptr} : creation fails
///
///         In this UT, only the corresponding classes for the success cases are being tested.
///         - boundary testing: not applicable. Just valid values are tested, not crossing the limits.
///         - interface testing: applicable. The fields that are being set by the class constructor are further asserted. 
///
///     .. doxygengroup:: CustomProviderId_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim


/**
 * @brief Empty struct for testing.
 */
struct Format
{
    void init()
    {
    }
};

/**
 * @brief Basic function test.
 */
class CustomProviderId_UT : public ::testing::Test
{
public:
};


/// @addtogroup CustomProviderId_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: All values initialized to zero.**
///
/// **Test Steps**
///     #. Make sure that memory areas, which are not covered by the ProviderIdFormat, are initialized to zero.
///     #. Make sure the context of the provider ID is set to 2.
///
/// **Expected Result**
///     #. The memory areas, which are not covered by the ProviderIdFormat, are properly initialized. 
///
/// @endverbatim
TEST_F(CustomProviderId_UT, ZeroInitialization)
{
    CustomProviderId<Format, 2> providerId;
    ASSERT_EQ(providerId.data_[0], 0);
    ASSERT_EQ(providerId.data_[1], 0);
    ASSERT_EQ(providerId.context_, 2);
}

} // namespace rte_UT
} // namespace test
