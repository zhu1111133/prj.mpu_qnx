/*!
 * \file
 *
 * \brief      Contains unit tests for class dia::engine::GetterDefaultSession
 *
 * \details    -
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_GetterDefaultSession.h>
#include <dia_defsUds.h>
#include <dia_MockPropertyManager.h>

// 3rd library headers
#include <gtest/gtest.h>

// C++ standard library headers


using namespace ::testing;

namespace dia {

namespace engine {

class MyTestGetterDefaultSession
   : public GetterDefaultSession
{
public:
   //! c'tor
   MyTestGetterDefaultSession()
   {
   }

   //! d'tor
   ~MyTestGetterDefaultSession()
   {
   }
};


class UTGetterDefaultSession
   : public ::testing::Test
{
public:
   void SetUp() override
   {
      m_propertyManager_p = (props::MockPropertyManager*) props::getInstanceOfPropertyManager();
   }

   void TearDown() override
   {
      m_propertyManager_p = nullptr;
      props::releaseInstanceOfPropertyManager();
   }

   MyTestGetterDefaultSession m_testObj;
   props::MockPropertyManager* m_propertyManager_p { nullptr };
};

// ------------------------------------------------------------------------------------------------

tDiaResult fakePropertyGetSessionNoProperty( uint32_t /*f_propId*/, props::tPropBackendU8& f_propValue_r )
{
   f_propValue_r = 0x1U;

   return DIA_FAILED;
}

// ------------------------------------------------------------------------------------------------

tDiaResult fakePropertyGetSessionFromProperty( uint32_t /*f_propId*/, props::tPropBackendU8& f_propValue_r )
{
   f_propValue_r = 0x42U;

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Try to read default session from PropertyManager but is not configured, thus we will get
///    ISO defined default session.
///
/// Expected result:
///    defsUds::DIA_C_U8_UDS_SESSION_DEFAULT should be returned
TEST_F( UTGetterDefaultSession, noPropertyForDefaultSession )
{
   EXPECT_CALL( *m_propertyManager_p,
                getProperty( props::DIA_PROP_DEFAULT_SESSION, testing::An<props::tPropBackendU8&>() )
                ).WillOnce( testing::Invoke( fakePropertyGetSessionNoProperty ) );

   EXPECT_EQ( defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, m_testObj.getDefaultSessionId() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Try to read default session from PropertyManager which is configured.
///
/// Expected result:
///    42 should be returned as default session
TEST_F( UTGetterDefaultSession, propertyConfiguredForDefaultSession )
{
   EXPECT_CALL( *m_propertyManager_p,
                getProperty( props::DIA_PROP_DEFAULT_SESSION, testing::An<props::tPropBackendU8&>() )
                ).WillOnce( testing::Invoke( fakePropertyGetSessionFromProperty ) );

   EXPECT_EQ( 0x42U, m_testObj.getDefaultSessionId() );
}

// ------------------------------------------------------------------------------------------------

} // namespace engine

} // namespace dia
