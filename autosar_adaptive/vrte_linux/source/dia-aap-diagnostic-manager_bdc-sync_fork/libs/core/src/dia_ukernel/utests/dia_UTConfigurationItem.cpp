/*!
 * \file
 *
 * \brief      UT for ConfigurationItem
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_ConfigurationItem.h>

namespace dia {

namespace ukernel {

class UTConfigurationItem
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::string const                  m_ConfigItemName { "UT_TestConfigItem" };
   std::shared_ptr<ConfigurationItem> m_TestObj { std::make_shared<ConfigurationItem>( m_ConfigItemName ) };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTConfigurationItem::SetUp()
{
   ASSERT_EQ( 0U, m_TestObj->getNumberOfChildren() );

   // Records
   std::unique_ptr<ukernel::ConfigurationItem> configurationItemRecordData { std::make_unique<ukernel::ConfigurationItem>( "EventRecordData" ) };

   std::unique_ptr<ukernel::ConfigurationItem> configurationItemMemory1 { std::make_unique<ukernel::ConfigurationItem>( "Memory1" ) };

   configurationItemMemory1->setAttributeByID( "MemoryID", "TestEventMemory" );
   configurationItemMemory1->setAttributeByID( "UdsMemoryID", 0x01 );
   configurationItemMemory1->setAttributeByID( "ProtocolID", 0x01 );
   configurationItemMemory1->setAttributeByID( "StatusAvailabilityMask", 0x7F );
   configurationItemMemory1->setAttributeByID( "FileName", "/diaglog.log" );
   configurationItemMemory1->addChild( configurationItemRecordData );

   m_TestObj->addChild( configurationItemMemory1 );
   m_TestObj->traverse();
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTConfigurationItem::TearDown()
{
   // m_TestObj = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItem, getCategory )
{
   ASSERT_EQ( m_ConfigItemName, m_TestObj->getName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItem, getNumberOfChildren )
{
   ASSERT_EQ( 1U, m_TestObj->getNumberOfChildren() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItem, setAttribute )
{
   tDiaResult result { DIA_FAILED };

   result = m_TestObj->setAttributeByID( "TEST", "TestValue" );
   ASSERT_EQ( DIA_SUCCESS, result );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItem, setAttributeTwice )
{
   tDiaResult result { DIA_FAILED };

   result = m_TestObj->setAttributeByID( "TEST", "TestValue" );
   ASSERT_EQ( DIA_SUCCESS, result );
   result = m_TestObj->setAttributeByID( "TEST", "TestValue" );
   ASSERT_EQ( DIA_E_ALREADY_EXISTS, result );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItem, addChild )
{
   ASSERT_EQ( 1U, m_TestObj->getNumberOfChildren() );
   std::unique_ptr<ukernel::ConfigurationItem> newChild { std::make_unique<ukernel::ConfigurationItem>( "newChild" ) };

   m_TestObj->addChild( newChild );
   ASSERT_EQ( 2U, m_TestObj->getNumberOfChildren() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItem, queryConfigItem_exists )
{
   ASSERT_EQ( 1U, m_TestObj->getNumberOfChildren() );
   std::unique_ptr<ukernel::ConfigurationItem> newChild { std::make_unique<ukernel::ConfigurationItem>( "newChild" ) };
   std::unique_ptr<ukernel::ConfigurationItem> newChild1 { std::make_unique<ukernel::ConfigurationItem>( "newChild1" ) };
   std::unique_ptr<ukernel::ConfigurationItem> newChild2 { std::make_unique<ukernel::ConfigurationItem>( "newChild2" ) };
   std::unique_ptr<ukernel::ConfigurationItem> newChild3 { std::make_unique<ukernel::ConfigurationItem>( "newChild3" ) };

   newChild2->addChild( newChild3 );
   newChild1->addChild( newChild2 );
   newChild->addChild( newChild1 );

   m_TestObj->addChild( newChild );
   ASSERT_EQ( 2U, m_TestObj->getNumberOfChildren() );

   std::vector<std::string>                       queryString { "newChild" };
   std::shared_ptr<ConfigurationItem const> const queryItem { m_TestObj->queryConfigItem( queryString ) };

   ASSERT_NE( nullptr, queryItem );
   ASSERT_EQ( std::string( "newChild" ), queryItem->getName() );

   std::vector<std::string>                       queryString2 { "newChild", "newChild1", "newChild2", "newChild3" };
   std::shared_ptr<ConfigurationItem const> const queryItem2 { m_TestObj->queryConfigItem( queryString2 ) };

   ASSERT_NE( nullptr, queryItem2 );
   ASSERT_EQ( std::string( "newChild3" ), queryItem2->getName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItem, queryConfigItem_doesNotExist )
{
   ASSERT_EQ( 1U, m_TestObj->getNumberOfChildren() );
   std::vector<std::string>                       queryString { "newChild" };
   std::shared_ptr<ConfigurationItem const> const queryItem { m_TestObj->queryConfigItem( queryString ) };

   ASSERT_EQ( nullptr, queryItem );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItem, queryConfigItem_doesNotExist2 )
{
   ASSERT_EQ( 1U, m_TestObj->getNumberOfChildren() );
   std::vector<std::string>                       queryString {};
   std::shared_ptr<ConfigurationItem const> const queryItem { m_TestObj->queryConfigItem( queryString ) };

   ASSERT_EQ( nullptr, queryItem );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItem, addChildToChild_exists )
{
   ASSERT_EQ( 1U, m_TestObj->getNumberOfChildren() );

   std::string childName { "newChild" };

   ASSERT_EQ( 1U, m_TestObj->getNumberOfChildren() );
   std::unique_ptr<ukernel::ConfigurationItem> newChild { std::make_unique<ukernel::ConfigurationItem>( childName ) };

   m_TestObj->addChild( newChild );
   ASSERT_EQ( 2U, m_TestObj->getNumberOfChildren() );

   std::vector<std::string> queryString { childName };

   std::unique_ptr<ukernel::ConfigurationItem> newChild1 { std::make_unique<ukernel::ConfigurationItem>( "newChild1" ) };

   tDiaResult const result { m_TestObj->addChildToChild( queryString, newChild1 ) };

   ASSERT_EQ( DIA_SUCCESS, result );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItem, addChildToChild_doNotExist )
{
   ASSERT_EQ( 1U, m_TestObj->getNumberOfChildren() );
   std::vector<std::string> queryString { "newChild" };

   std::unique_ptr<ukernel::ConfigurationItem> newChild1 { std::make_unique<ukernel::ConfigurationItem>( "newChild1" ) };

   tDiaResult const result { m_TestObj->addChildToChild( queryString, newChild1 ) };

   ASSERT_NE( DIA_SUCCESS, result );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItem, getChildren_exists )
{
   std::string childName { "newChild" };

   ASSERT_EQ( 1U, m_TestObj->getNumberOfChildren() );
   std::unique_ptr<ukernel::ConfigurationItem> newChild { std::make_unique<ukernel::ConfigurationItem>( childName ) };
   std::unique_ptr<ukernel::ConfigurationItem> newChild1 { std::make_unique<ukernel::ConfigurationItem>( "newChild1" ) };
   std::unique_ptr<ukernel::ConfigurationItem> newChild2 { std::make_unique<ukernel::ConfigurationItem>( "newChild2" ) };
   std::unique_ptr<ukernel::ConfigurationItem> newChild3 { std::make_unique<ukernel::ConfigurationItem>( "newChild3" ) };

   newChild2->addChild( newChild3 );
   newChild1->addChild( newChild2 );
   newChild->addChild( newChild1 );

   m_TestObj->addChild( newChild );
   ASSERT_EQ( 2U, m_TestObj->getNumberOfChildren() );

   std::shared_ptr<ConfigurationItem const> const child { m_TestObj->getChildren( 1 ) };

   ASSERT_NE( nullptr, child );
   ASSERT_EQ( childName, child->getName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItem, getChildren_doesNotExist )
{
   ASSERT_EQ( 1U, m_TestObj->getNumberOfChildren() );
   std::shared_ptr<ConfigurationItem const> const child { m_TestObj->getChildren( 3 ) };

   ASSERT_EQ( nullptr, child );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItem, getChildrenByName_exists )
{
   std::string childName { "newChild" };

   ASSERT_EQ( 1U, m_TestObj->getNumberOfChildren() );
   std::unique_ptr<ukernel::ConfigurationItem> newChild { std::make_unique<ukernel::ConfigurationItem>( childName ) };
   std::unique_ptr<ukernel::ConfigurationItem> newChild1 { std::make_unique<ukernel::ConfigurationItem>( "newChild1" ) };
   std::unique_ptr<ukernel::ConfigurationItem> newChild2 { std::make_unique<ukernel::ConfigurationItem>( "newChild2" ) };
   std::unique_ptr<ukernel::ConfigurationItem> newChild3 { std::make_unique<ukernel::ConfigurationItem>( "newChild3" ) };

   newChild2->addChild( newChild3 );
   newChild1->addChild( newChild2 );
   newChild->addChild( newChild1 );

   m_TestObj->addChild( newChild );
   ASSERT_EQ( 2U, m_TestObj->getNumberOfChildren() );

   std::shared_ptr<ConfigurationItem const> const child { m_TestObj->getChildren( childName ) };

   ASSERT_NE( nullptr, child );
   ASSERT_EQ( childName, child->getName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationItem, getChildrenByName_doesNotExist )
{
   std::string childName { "newChild" };

   ASSERT_EQ( 1U, m_TestObj->getNumberOfChildren() );
   std::shared_ptr<ConfigurationItem const> const child { m_TestObj->getChildren( childName ) };

   ASSERT_EQ( nullptr, child );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace ukernel

} // namespace dia
