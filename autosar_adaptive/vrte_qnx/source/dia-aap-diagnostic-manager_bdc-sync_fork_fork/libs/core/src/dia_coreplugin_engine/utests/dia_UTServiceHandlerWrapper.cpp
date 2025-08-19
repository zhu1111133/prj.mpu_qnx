/*!
 * \file
 *
 * \brief      unittests for class ServiceHandlerWrapper
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include <limits.h>
#include "gtest/gtest.h"
#include <dia_ServiceHandlerWrapper.h>
#include <dia_LookupKey.h>
#include <dia_MockServiceHandler.h>

#include <gmock/gmock.h> // Brings in Google Mock.

using namespace ::testing;

namespace dia {

namespace engine {

class dia_UTServiceHandlerWrapper
   : public ::testing::Test
{
public:
   dia_UTServiceHandlerWrapper()
      : m_SrvHandlerMock( "MyMockHandler" ),
        m_SrvHandlerWrapper( &m_SrvHandlerMock ),
        m_SrvHandlerWrapperNullPtr( nullptr )
   {
   }

   void SetUp() override
   {
   }

   void TearDown() override
   {
   }

protected:
   dia_MockServiceHandler m_SrvHandlerMock;
   ServiceHandlerWrapper  m_SrvHandlerWrapper;
   ServiceHandlerWrapper  m_SrvHandlerWrapperNullPtr;
};

/// Description:
///    Test for method vPreProcessRequest()
///
/// Expected result:
///    Dedicated method of linked (Mock-)Servicehandler will be called.
TEST_F( dia_UTServiceHandlerWrapper, test_vPreProcessRequest )
{
   EXPECT_CALL( m_SrvHandlerMock, vPreProcessRequest() ).Times( 1 );
   m_SrvHandlerWrapper.vPreProcessRequest();
}

/// Description:
///    Test for failed method vPreProcessRequest()
///
/// Expected result:
///    Dedicated method of linked (Mock-)Servicehandler will not be called.
TEST_F( dia_UTServiceHandlerWrapper, test_vPreProcessRequest_failed )
{
   m_SrvHandlerWrapperNullPtr.vPreProcessRequest();
}

/// Description:
///    Test for method vProcessRequest(const std::vector<tArgsType>&)
///
/// Expected result:
///    Dedicated method of linked (Mock-)Servicehandler will be called.
TEST_F( dia_UTServiceHandlerWrapper, test_vProcessRequest )
{
   EXPECT_CALL( m_SrvHandlerMock, vProcessRequest( An<const std::vector<tArgsType>&>() ) ).Times( 1 );
   std::vector<tArgsType> dummy;

   m_SrvHandlerWrapper.vProcessRequest( dummy );
}

/// Description:
///    Test for failed method vProcessRequest(const std::vector<tArgsType>&)
///
/// Expected result:
///    Dedicated method of linked (Mock-)Servicehandler will not be called.
TEST_F( dia_UTServiceHandlerWrapper, test_vProcessRequest_failed )
{
   std::vector<tArgsType> dummy;

   m_SrvHandlerWrapperNullPtr.vProcessRequest( dummy );
}

/// Description:
///    Test for method postProcessRequest()
///
/// Expected result:
///    Dedicated method of linked (Mock-)Servicehandler will be called.
TEST_F( dia_UTServiceHandlerWrapper, test_postProcessRequest )
{
   EXPECT_CALL( m_SrvHandlerMock, postProcessRequest() ).Times( 1 );
   m_SrvHandlerWrapper.postProcessRequest();
}

/// Description:
///    Test for failed method postProcessRequest()
///
/// Expected result:
///    Dedicated method of linked (Mock-)Servicehandler will not be called.
TEST_F( dia_UTServiceHandlerWrapper, test_postProcessRequest_failed )
{
   m_SrvHandlerWrapperNullPtr.postProcessRequest();
}

/// Description:
///    Test for method vOnTimeout()
///
/// Expected result:
///    Dedicated method of linked (Mock-)Servicehandler will be called.
TEST_F( dia_UTServiceHandlerWrapper, test_vOnTimeout )
{
   EXPECT_CALL( m_SrvHandlerMock, vOnTimeout() ).Times( 1 );
   m_SrvHandlerWrapper.vOnTimeout();
}

/// Description:
///    Test for failed method vOnTimeout()
///
/// Expected result:
///    Dedicated method of linked (Mock-)Servicehandler will not be called.
TEST_F( dia_UTServiceHandlerWrapper, test_vOnTimeout_failed )
{
   m_SrvHandlerWrapperNullPtr.vOnTimeout();
}

/// Description:
///    Test for method vOnCancellingTimeout()
TEST_F( dia_UTServiceHandlerWrapper, test_vOnCancellingTimeout_failed )
{
   m_SrvHandlerWrapperNullPtr.ServiceHandlerWrapper::vOnCancellingTimeout();
}

/// Description:
///    Test for method vOnCancellingTimeout()
TEST_F( dia_UTServiceHandlerWrapper, test_vOnCancellingTimeout_succeed )
{
   m_SrvHandlerWrapper.ServiceHandlerWrapper::vOnCancellingTimeout();
}

/// Description:
///    Test for method vOnCancel()
///
/// Expected result:
///    Dedicated method of linked (Mock-)Servicehandler will be called.
TEST_F( dia_UTServiceHandlerWrapper, test_vOnCancel )
{
   EXPECT_CALL( m_SrvHandlerMock, vOnCancel() ).Times( 1 );
   m_SrvHandlerWrapper.vOnCancel();
}

/// Description:
///    Test for failed method vOnCancel()
///
/// Expected result:
///    Dedicated method of linked (Mock-)Servicehandler will not be called.
TEST_F( dia_UTServiceHandlerWrapper, test_vOnCancel_failed )
{
   m_SrvHandlerWrapperNullPtr.vOnCancel();
}

/// Description:
///    Test for method getName()
///
/// Expected result:
///    Dedicated method of linked (Mock-)Servicehandler will be called.
TEST_F( dia_UTServiceHandlerWrapper, test_getName )
{
   EXPECT_CALL( m_SrvHandlerMock, getName() ).WillOnce( Return( "Dummy" ) );
   EXPECT_STREQ( "Dummy", m_SrvHandlerWrapper.getName() );
}

/// Description:
///    Test for failed method getName()
///
/// Expected result:
///    Dedicated method of linked (Mock-)Servicehandler will not be called. Returnvalue is an empty string.
TEST_F( dia_UTServiceHandlerWrapper, test_getName_failed )
{
   EXPECT_STREQ( "", m_SrvHandlerWrapperNullPtr.getName() );
}

/// Description:
///    Test for method setName(const char* name)
///
/// Expected result:
///    Dedicated method of linked (Mock-)Servicehandler will be called.
TEST_F( dia_UTServiceHandlerWrapper, test_setName )
{
   EXPECT_CALL( m_SrvHandlerMock, setName( "Dummy" ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_SrvHandlerWrapper.setName( "Dummy" ) );
}

/// Description:
///    Test for failed method setName(const char* name)
///
/// Expected result:
///    Dedicated method of linked (Mock-)Servicehandler will not be called.
TEST_F( dia_UTServiceHandlerWrapper, test_setName_failed )
{
   EXPECT_EQ( DIA_FAILED, m_SrvHandlerWrapperNullPtr.setName( "Dummy" ) );
}


/// Description:
///    Test for method getProcessingTimeoutValue()
///
/// Expected result:
///    Dedicated method of linked (Mock-)Servicehandler will be called.
TEST_F( dia_UTServiceHandlerWrapper, test_getProcessingTimeoutValue )
{
   EXPECT_CALL( m_SrvHandlerMock, getProcessingTimeoutValue() ).WillOnce( Return( 1234u ) );
   EXPECT_EQ( 1234u, m_SrvHandlerWrapper.getProcessingTimeoutValue() );
}

/// Description:
///    Test for failed method getProcessingTimeoutValue()
///
/// Expected result:
///    Dedicated method of linked (Mock-)Servicehandler will not be called. Returnvalue is equal to ServiceHandlerWrapper::mMaxProcessingTime.
TEST_F( dia_UTServiceHandlerWrapper, test_getProcessingTimeoutValue_failed )
{
   EXPECT_EQ( ServiceHandlerWrapper::mMaxProcessingTime, m_SrvHandlerWrapperNullPtr.getProcessingTimeoutValue() );
}

/// Description:
///    Test for method setSpecificProcessingTimeoutValue(uint32_t value)
///
/// Expected result:
///    Dedicated method of linked (Mock-)Servicehandler will be called.
TEST_F( dia_UTServiceHandlerWrapper, test_setSpecificProcessingTimeoutValue )
{
   EXPECT_CALL( m_SrvHandlerMock, setSpecificProcessingTimeoutValue( 1234u ) );
   m_SrvHandlerWrapper.setSpecificProcessingTimeoutValue( 1234u );
}

/// Description:
///    Test for failed method setSpecificProcessingTimeoutValue(uint32_t value)
///
/// Expected result:
///    Dedicated method of linked (Mock-)Servicehandler will not be called.
TEST_F( dia_UTServiceHandlerWrapper, test_setSpecificProcessingTimeoutValue_failed )
{
   m_SrvHandlerWrapperNullPtr.setSpecificProcessingTimeoutValue( 1234u );
}

/// Description:
///    Test for method makeLookupKeys(std::vector<LookupKey*>& keys)
///
/// Expected result:
///    Dedicated method of linked (Mock-)Servicehandler will be called.
TEST_F( dia_UTServiceHandlerWrapper, test_makeLookupKeys )
{
   EXPECT_CALL( m_SrvHandlerMock, makeLookupKeys( An<std::vector<LookupKey*>&>() ) ).WillOnce( Return( DIA_SUCCESS ) );
   std::vector<LookupKey*> dummy;

   EXPECT_EQ( DIA_SUCCESS, m_SrvHandlerWrapper.makeLookupKeys( dummy ) );
}

/// Description:
///    Test for failed method makeLookupKeys(std::vector<LookupKey*>& keys)
///
/// Expected result:
///    Dedicated method of linked (Mock-)Servicehandler will not be called. Expect DIA_FAILED as return value.
TEST_F( dia_UTServiceHandlerWrapper, test_makeLookupKeys_failed )
{
   std::vector<LookupKey*> dummy;

   EXPECT_EQ( DIA_FAILED, m_SrvHandlerWrapperNullPtr.makeLookupKeys( dummy ) );
}

} // namespace engine

} // namespace dia
