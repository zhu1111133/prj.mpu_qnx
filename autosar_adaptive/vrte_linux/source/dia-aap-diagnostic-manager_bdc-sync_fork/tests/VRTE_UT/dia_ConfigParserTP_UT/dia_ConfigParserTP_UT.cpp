//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//! @file dia_ConfigParserVrteFlatCfg_UT.cpp
//! @copyright 2022 Robert Bosch GmbH. All rights reserved.


#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "dia_ConfigParserTP.h"

using ::testing::Return;
using ::testing::_;

namespace dia {

class dia_ConfigParserTP_UT
   : public ::testing::Test
{
public:

   ~dia_ConfigParserTP_UT() override = default;

   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }

   dia::ukernel::ConfigurationMock         m_configMock;
   dia::ukernel::ConfigurationItemDataMock m_configItemMock;

   std::unique_ptr<ukernel::Configuration> m_upCfg = nullptr;
};

/// Verify that parseConfiguration function returns DIA_SUCCESS
TEST_F( dia_ConfigParserTP_UT, parseConfiguration_load_successful )
{
   std::unique_ptr<ukernel::Configuration> m_upCfg        = nullptr;
   auto                                    configParserTP = std::make_unique<ConfigParserTP>( "TPLayerConfigParser" );

   EXPECT_CALL( m_configItemMock, setAttributeByID( "TransportProtocol" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "FactoryMethod" ) ).Times( 1 );
   EXPECT_CALL( m_configItemMock, setAttributeByID( "InstanceIdentifier" ) ).Times( 1 );

   EXPECT_CALL( m_configMock, addConfigItem( _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, configParserTP->parseConfiguration( m_upCfg ) );
   ASSERT_NE( nullptr, m_upCfg );
}

} // namespace dia
