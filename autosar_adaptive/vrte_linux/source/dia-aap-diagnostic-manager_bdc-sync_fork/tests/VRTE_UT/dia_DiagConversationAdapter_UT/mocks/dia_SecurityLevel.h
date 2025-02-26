/*!
 * \file    dia_SecurityLevel.h
 *
 * \class   SecurityLevel
 *
 * \brief   This is a fake SecurityLevel class for testing purposes
 *
 * \ingroup  dia_vrteplugin_dcm
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */
#ifndef TEST_VRTE_UT_DIA_DIAGCONVERSATIONADAPTER_UT_DIA_SECURITYLEVEL_H_
#define TEST_VRTE_UT_DIA_DIAGCONVERSATIONADAPTER_UT_DIA_SECURITYLEVEL_H_

namespace dia{
namespace security {
class SecurityLevel
{
public:
   SecurityLevel ( uint8_t securityLevelValue) { mSecurityLevelValue = securityLevelValue; }
   virtual ~SecurityLevel() {}
   uint8_t getSecurityLevelValue() const { return mSecurityLevelValue; }
   bool isActive() const { return m_isActive; }
   void setActive(bool const l_isActive) { m_isActive = l_isActive; }
private:
   uint8_t mSecurityLevelValue;
   bool m_isActive = true;
};

}

}

#endif // include protection
