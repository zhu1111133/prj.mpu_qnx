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
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_ConfigurationItemData.h>

namespace dia {

namespace ukernel {

class UTConfigurationItemData
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::string const                      m_ConfigItemName { "UT_TestConfigItemData" };
   std::shared_ptr<ConfigurationItemData> m_TestObj { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTConfigurationItemData::SetUp()
{
   m_TestObj = std::make_shared<ConfigurationItemData>( m_ConfigItemName );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTConfigurationItemData::TearDown()
{
   // m_TestObj = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItemData, getName )
{
   ASSERT_EQ( m_ConfigItemName, m_TestObj->getName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItemData, setAttributeByID_UID )
{
   UID const      l_UID { 23U };
   uint32_t const l_value { 101U };
   uint32_t       l_valueOut { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->setAttributeByID( l_UID, l_value ) );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->getAttributeByID( l_UID, l_valueOut ) );

   ASSERT_EQ( l_value, l_valueOut );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItemData, setAttributeByID_UID_GetWrongType )
{
   UID const      l_UID { 23U };
   uint32_t const l_value { 101U };
   int32_t        l_valueOut { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->setAttributeByID( l_UID, l_value ) );
   ASSERT_EQ( DIA_FAILED, m_TestObj->getAttributeByID( l_UID, l_valueOut ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItemData, setAttributeByID_UID_TWICE )
{
   UID const      l_UID { 23U };
   uint32_t const l_value { 101U };

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->setAttributeByID( l_UID, l_value ) );
   ASSERT_EQ( DIA_E_ALREADY_EXISTS, m_TestObj->setAttributeByID( l_UID, l_value ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItemData, setAttributeByID_STR )
{
   std::string const l_UID { "TestID" };
   uint32_t const    l_value { 101U };
   uint32_t          l_valueOut { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->setAttributeByID( l_UID, l_value ) );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->getAttributeByID( l_UID, l_valueOut ) );

   ASSERT_EQ( l_value, l_valueOut );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItemData, setAttributeByID_STR_GetWrongType )
{
   std::string const l_UID { "TestID" };
   uint32_t const    l_value { 101U };
   int32_t           l_valueOut { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->setAttributeByID( l_UID, l_value ) );
   ASSERT_EQ( DIA_FAILED, m_TestObj->getAttributeByID( l_UID, l_valueOut ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItemData, setAttributeByID_STR_TWICE )
{
   std::string const l_UID { "TestID" };
   uint32_t const    l_value { 101U };

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->setAttributeByID( l_UID, l_value ) );
   ASSERT_EQ( DIA_E_ALREADY_EXISTS, m_TestObj->setAttributeByID( l_UID, l_value ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItemData, getAttributeByID_UID_NotExists )
{
   uint32_t const l_UID { 23 };
   uint32_t       l_valueOut { 0U };

   ASSERT_EQ( DIA_E_NOT_FOUND, m_TestObj->getAttributeByID( l_UID, l_valueOut ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItemData, getAttributeByID_STR_NotExists )
{
   std::string const l_UID { "TestID" };
   uint32_t          l_valueOut { 0U };

   ASSERT_EQ( DIA_E_NOT_FOUND, m_TestObj->getAttributeByID( l_UID, l_valueOut ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItemData, setAttributeByID_Vector )
{
   std::string const l_UID { "TestVector" };

   std::vector<uint8_t> l_inVec { 1U, 2U, 4U, 8U };
   std::vector<uint8_t> l_outVec;

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->setAttributeByID( l_UID, l_inVec ) );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->getAttributeByID( l_UID, l_outVec ) );

   ASSERT_EQ( l_inVec.size(), l_outVec.size() );

   for( size_t i = 0U; i < l_inVec.size(); ++i )
   {
      ASSERT_EQ( l_inVec[i], l_outVec[i] );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItemData, setAttributeByID_VectorClear )
{
   std::string const l_UID { "TestVector" };

   std::vector<uint8_t> l_inVecORG { 1U, 2U, 4U, 8U };
   std::vector<uint8_t> l_inVec { l_inVecORG };
   std::vector<uint8_t> l_outVec;

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->setAttributeByID( l_UID, l_inVec ) );
   l_inVec.clear();
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->getAttributeByID( l_UID, l_outVec ) );

   ASSERT_EQ( l_inVecORG.size(), l_outVec.size() );

   for( size_t i = 0U; i < l_inVecORG.size(); ++i )
   {
      ASSERT_EQ( l_inVecORG[i], l_outVec[i] );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace ukernel

} // namespace dia
