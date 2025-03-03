/*
 * dia_SecurityLevelConfiguration.h
 *
 * \copyright  (c) 2015-2023 Robert Bosch Car Multimedia
 */

#ifndef __INCLUDED_DIA_SECURITY_LEVEL_CONFIGURATION__
#define __INCLUDED_DIA_SECURITY_LEVEL_CONFIGURATION__

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <dia_core.h>

namespace dia {

namespace security {

class SecurityLevelConfigurationMock
{
public:
   virtual ~SecurityLevelConfigurationMock()
   {
   }

   MOCK_METHOD1( setAccessTypeSeed, void (uint16_t) );
   MOCK_METHOD1( setAccessTypeKey, void (uint16_t) );
   MOCK_METHOD1( setMaxNumberOfLogins, void (uint16_t) );
   MOCK_METHOD1( setLoginLockTime, void (uint16_t) );
   MOCK_METHOD1( setSeedSize, void (uint16_t) );
   MOCK_METHOD1( setKeySize, void (uint16_t) );
   MOCK_METHOD1( setLoginLockTimeOnBoot, void (uint16_t) );
};

class SecurityLevelConfiguration
{
public:
   static std::shared_ptr<SecurityLevelConfigurationMock> SecurityLevelConfigurationMockPtr;
   //! default class constructor
   SecurityLevelConfiguration( void )
   {
   }

   //! class destructor
   virtual ~SecurityLevelConfiguration()
   {
   }

   //! set/get UDS id used for seed request
   void setAccessTypeSeed( uint16_t id )
   {
      SecurityLevelConfigurationMockPtr->setAccessTypeSeed( id );
   }

   //! set/get UDS id used for key request
   void setAccessTypeKey( uint16_t id )
   {
      SecurityLevelConfigurationMockPtr->setAccessTypeKey( id );
   }

   //! set/get the maximum number of login attempts before the device is getting locked
   void setMaxNumberOfLogins( uint16_t maxAttempts )
   {
      SecurityLevelConfigurationMockPtr->setMaxNumberOfLogins( maxAttempts );
   }

   //! set/get the time the system is getting locked before the user can retry to login
   void setLoginLockTime( uint16_t lockTime )
   {
      SecurityLevelConfigurationMockPtr->setLoginLockTime( lockTime );
   }

   void setSeedSize( uint16_t numOfBytes )
   {
      SecurityLevelConfigurationMockPtr->setSeedSize( numOfBytes );
   }

   void setKeySize( uint16_t numOfBytes )
   {
      SecurityLevelConfigurationMockPtr->setKeySize( numOfBytes );
   }

   //! set/get the time the system is getting locked before the user can retry to login
   void setLoginLockTimeOnBoot( uint16_t f_lockTimeOnBoot )
   {
      SecurityLevelConfigurationMockPtr->setLoginLockTimeOnBoot( f_lockTimeOnBoot );
   }
};

} // namespace security

} // namespace dia

#endif /* __INCLUDED_DIA_SECURITY_LEVEL_CONFIGURATION__ */
