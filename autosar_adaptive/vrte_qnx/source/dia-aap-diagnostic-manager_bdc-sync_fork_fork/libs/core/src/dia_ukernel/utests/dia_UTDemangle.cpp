/*!
 * \file
 *
 * \brief      UT for demangle-function
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include <dia_Demangle.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

// C++ standard library headers


namespace dia {

namespace ukernel {

class TestClass
{
};

class UTDemangle
   : public ::testing::Test
{
};

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemangle, demangle_unkown_type )
{
   auto demangledTypeName { demangleTypeName( "this is not a type" ) };

   EXPECT_EQ( std::string( "this is not a type" ), demangledTypeName );
}

// ------------------------------------------------------------------------------------------------

#ifdef __GNUG__
TEST_F( UTDemangle, demangle_char )
{
   char myVar {};

   auto demangledTypeName { demangleTypeName( typeid( myVar ).name() ) };

   EXPECT_EQ( std::string( "char" ), demangledTypeName );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemangle, demangle_TestClass )
{
   TestClass myVar {};

   auto demangledTypeName { demangleTypeName( typeid( myVar ).name() ) };

   EXPECT_EQ( std::string( "dia::ukernel::TestClass" ), demangledTypeName );
}
#endif

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
