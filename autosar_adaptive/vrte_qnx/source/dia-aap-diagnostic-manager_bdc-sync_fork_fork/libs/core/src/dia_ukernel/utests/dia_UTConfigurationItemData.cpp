/*!
 * \file
 *
 * \brief      UT for ConfigurationItemData
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_ConfigurationItemData.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

// C++ standard library headers
#include <memory>


namespace dia {

namespace ukernel {

class UTConfigurationItemData
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::string const                      m_configItemName { "UT_TestConfigItemData" };
   std::shared_ptr<ConfigurationItemData> m_testObj_sp { nullptr };
};

// ------------------------------------------------------------------------------------------------

void UTConfigurationItemData::SetUp()
{
   m_testObj_sp = std::make_shared<ConfigurationItemData>( m_configItemName );
}

// ------------------------------------------------------------------------------------------------

void UTConfigurationItemData::TearDown()
{
   m_testObj_sp = nullptr;
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTConfigurationItemData, getName )
{
   ASSERT_EQ( m_configItemName, m_testObj_sp->getName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTConfigurationItemData, setAttributeByID_UID )
{
   UID const      l_UID { 23U };
   uint32_t const l_value { 101U };
   uint32_t       l_valueOut { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setAttributeByID( l_UID, l_value ) );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->getAttributeByID( l_UID, l_valueOut ) );

   ASSERT_EQ( l_value, l_valueOut );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTConfigurationItemData, setAttributeByID_UID_GetWrongType )
{
   UID const      l_UID { 23U };
   uint32_t const l_value { 101U };
   int32_t        l_valueOut { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setAttributeByID( l_UID, l_value ) );
   ASSERT_EQ( DIA_FAILED, m_testObj_sp->getAttributeByID( l_UID, l_valueOut ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTConfigurationItemData, setAttributeByID_UID_TWICE )
{
   UID const      l_UID { 23U };
   uint32_t const l_value { 101U };
   uint32_t const l_value2 { 102U };
   uint32_t       l_value2Out { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setAttributeByID( l_UID, l_value ) );
   ASSERT_EQ( DIA_E_ALREADY_EXISTS, m_testObj_sp->setAttributeByID( l_UID, l_value, false ) );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setAttributeByID( l_UID, l_value2 ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->getAttributeByID( l_UID, l_value2Out ) );
   ASSERT_EQ( l_value2, l_value2Out );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTConfigurationItemData, setAttributeByID_STR )
{
   std::string const l_UID { "TestID" };
   uint32_t const    l_value { 101U };
   uint32_t          l_valueOut { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setAttributeByID( l_UID, l_value ) );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->getAttributeByID( l_UID, l_valueOut ) );

   ASSERT_EQ( l_value, l_valueOut );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTConfigurationItemData, setAttributeByID_STR_GetWrongType )
{
   std::string const l_UID { "TestID" };
   uint32_t const    l_value { 101U };
   int32_t           l_valueOut { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setAttributeByID( l_UID, l_value ) );
   ASSERT_EQ( DIA_FAILED, m_testObj_sp->getAttributeByID( l_UID, l_valueOut ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTConfigurationItemData, setAttributeByID_STR_TWICE )
{
   std::string const l_UID { "TestID" };
   uint32_t const    l_value { 101U };
   uint32_t const    l_value2 { 102U };
   uint32_t          l_value2Out { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setAttributeByID( l_UID, l_value ) );
   ASSERT_EQ( DIA_E_ALREADY_EXISTS, m_testObj_sp->setAttributeByID( l_UID, l_value, false ) );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setAttributeByID( l_UID, l_value2 ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->getAttributeByID( l_UID, l_value2Out ) );
   ASSERT_EQ( l_value2, l_value2Out );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTConfigurationItemData, getAttributeByID_UID_NotExists )
{
   uint32_t const l_UID { 23U };
   uint32_t       l_valueOut { 0U };

   ASSERT_EQ( DIA_E_NOT_FOUND, m_testObj_sp->getAttributeByID( l_UID, l_valueOut ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTConfigurationItemData, getAttributeByID_STR_NotExists )
{
   std::string const l_UID { "TestID" };
   uint32_t          l_valueOut { 0U };

   ASSERT_EQ( DIA_E_NOT_FOUND, m_testObj_sp->getAttributeByID( l_UID, l_valueOut ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTConfigurationItemData, setAttributeByID_Vector )
{
   std::string const l_UID { "TestVector" };

   std::vector<uint8_t> l_inVec { 1U, 2U, 4U, 8U };
   std::vector<uint8_t> l_outVec;

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setAttributeByID( l_UID, l_inVec ) );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->getAttributeByID( l_UID, l_outVec ) );

   ASSERT_EQ( l_inVec.size(), l_outVec.size() );

   for( size_t i { 0U }; i < l_inVec.size(); ++i )
   {
      ASSERT_EQ( l_inVec[i], l_outVec[i] );
   }
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTConfigurationItemData, setAttributeByID_VectorClear )
{
   std::string const l_UID { "TestVector" };

   std::vector<uint8_t> l_inVecORG { 1U, 2U, 4U, 8U };
   std::vector<uint8_t> l_inVec { l_inVecORG };
   std::vector<uint8_t> l_outVec;

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setAttributeByID( l_UID, l_inVec ) );
   l_inVec.clear();
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->getAttributeByID( l_UID, l_outVec ) );

   ASSERT_EQ( l_inVecORG.size(), l_outVec.size() );

   for( size_t i = 0U; i < l_inVecORG.size(); ++i )
   {
      ASSERT_EQ( l_inVecORG[i], l_outVec[i] );
   }
}

// ------------------------------------------------------------------------------------------------

#if not defined( DIA_ENABLE_DBG_TRACE )
TEST_F( UTConfigurationItemData, configurationItemData_toString_empty )
{
   m_testObj_sp->setAttributeByID( "strAttr", std::string( "strVal" ) );

   ASSERT_EQ( std::string( "" ), m_testObj_sp->toString() );
}
#endif

// ------------------------------------------------------------------------------------------------

// This test is for coverage of getNumberOfAttributes()
TEST_F( UTConfigurationItemData, getNumberOfAttributes )
{
   ASSERT_EQ( 0U, m_testObj_sp->getNumberOfAttributes() );

   m_testObj_sp->setAttributeByID( "strAttr", std::string( "strVal" ) );
   m_testObj_sp->setAttributeByID( "intAttr", 42 );
   m_testObj_sp->setAttributeByID( "dblAttr", 3.14 );

   EXPECT_EQ( 3U, m_testObj_sp->getNumberOfAttributes() );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of getListOfAttributes()
// Hint: getListOfAttributes() will be filled by m_uidMapRev which holds the elements
// in reverse order. Therefore the order of the elements in the vector is reversed.
TEST_F( UTConfigurationItemData, getListOfAttributes )
{
   m_testObj_sp->setAttributeByID( "strAttr", std::string( "strVal" ) );
   m_testObj_sp->setAttributeByID( "intAttr", 42 );
   m_testObj_sp->setAttributeByID( "dblAttr", 3.14 );

   auto attrList = m_testObj_sp->getListOfAttributes();

   ASSERT_EQ( 3U, attrList.size() );
   EXPECT_EQ( std::string( "strAttr" ), attrList[2] );
   EXPECT_EQ( std::string( "intAttr" ), attrList[1] );
   EXPECT_EQ( std::string( "dblAttr" ), attrList[0] );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of printDataValues()
// No automatic check is possible because printDataValues() is a void method
TEST_F( UTConfigurationItemData, printDataValues )
{
   m_testObj_sp->setAttributeByID( "strAttr", std::string( "strVal" ) );
   m_testObj_sp->setAttributeByID( "intAttr", 42 );
   m_testObj_sp->setAttributeByID( "dblAttr", 3.14 );

   m_testObj_sp->printDataValues( "" );
}

// This test is for coverage of printDataValues() for the case that it_type is not found
// No automatic check is possible because printDataValues() is a void method
TEST_F( UTConfigurationItemData, printDataValues_NoType )
{
   class myMockConfigurationItemData
      : public ConfigurationItemData
   {
public:
      myMockConfigurationItemData( std::string const& f_name )
         : ConfigurationItemData( f_name )
      {
      }

      void clearAnyMapType()
      {
         m_anyMapType.clear();
      }
   };

   std::shared_ptr<myMockConfigurationItemData> testObj_sp { std::make_shared<myMockConfigurationItemData>( m_configItemName ) };

   testObj_sp->setAttributeByID( "strAttr", std::string( "strVal" ) );
   testObj_sp->setAttributeByID( "intAttr", 42 );
   testObj_sp->setAttributeByID( "dblAttr", 3.14 );

   testObj_sp->clearAnyMapType();

   testObj_sp->printDataValues( "" );
}

} // namespace ukernel

} // namespace dia
