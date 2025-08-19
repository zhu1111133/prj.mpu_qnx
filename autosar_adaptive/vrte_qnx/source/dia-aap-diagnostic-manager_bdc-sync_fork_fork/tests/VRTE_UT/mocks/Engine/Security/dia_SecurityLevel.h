//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_ENGINE_SECURITY_DIA_SECURITYLEVEL_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_ENGINE_SECURITY_DIA_SECURITYLEVEL_H_INCLUDED

namespace dia {

namespace ukernel {

class Message;

} // namespace ukernel

namespace security {

class SecurityLevel
{
public:
   SecurityLevel( uint8_t securityLevelValue )
   {
      mSecurityLevelValue = securityLevelValue;
   }

   virtual ~SecurityLevel()
   {
   }

   uint8_t getSecurityLevelValue() const
   {
      return mSecurityLevelValue;
   }

   bool isActive() const
   {
      return m_isActive;
   }

   void setActive( bool const l_isActive )
   {
      m_isActive = l_isActive;
   }

   MOCK_METHOD( std::shared_ptr<ukernel::Message>, getMessage, ( ), ( const ) );

private:
   uint8_t mSecurityLevelValue;
   bool    m_isActive = true;
};

}

}

#endif // TESTS_VRTE_UT_MOCKS_ENGINE_SECURITY_DIA_SECURITYLEVEL_H_INCLUDED
