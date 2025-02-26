/*!
 * \file       dia_SecurityManager.h
 *
 * \brief      Entry point to the security framework. Responsible for maintaining system security
 *             levels.
 *
 * \details    Class dia_SecurityManager is the central entry point to the security framework
 *             of the diagnosis core. maintaining system security levels.
 *
 * \component  dia_coreplugin_security
 *
 * \ingroup    dia_coreplugin_security
 *
 * \copyright  (c) 2015 Robert Bosch Car Multimedia
 *
 */

#ifndef TESTS_VRTE_UT_INCLUDED_DIA_SECURITY_MANAGER__
#define TESTS_VRTE_UT_INCLUDED_DIA_SECURITY_MANAGER__
#include <dia_SecurityLevel.h>

#include <gmock/gmock.h>

namespace dia {

namespace security {

class SecurityManager
{
public:
   //! class destructor
   virtual ~SecurityManager()
   {
   }

   static SecurityManager* mpInstance;
   static bool             m_force_instance_null;

   static SecurityManager* getInstance( void )
   {
      if( m_force_instance_null )
      {
         return nullptr;
      }

      if( nullptr == mpInstance )
      {
         mpInstance = new SecurityManager();
      }

      return mpInstance;
   }

   static void deleteInstance()
   {
      if( nullptr != mpInstance )
      {
         delete mpInstance;
      }
      mpInstance = nullptr;
   }

   static void force_instance_null()
   {
      m_force_instance_null = true;
   }

   static void force_instance_null_reset()
   {
      m_force_instance_null = false;
   }

   MOCK_METHOD1( addSecurityLevel, tDiaResult( std::shared_ptr<SecurityLevel> secLevel_sp ) );
};
SecurityManager* getInstanceOfSecurityManager();

} // namespace security

} // namespace dia

#endif /* __INCLUDED_DIA_SECURITY_MANAGER__ */
