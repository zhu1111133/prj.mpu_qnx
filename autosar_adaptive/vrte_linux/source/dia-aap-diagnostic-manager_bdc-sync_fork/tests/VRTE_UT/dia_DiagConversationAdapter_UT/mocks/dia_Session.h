/*!
 * \file    dia_Session.h
 *
 * \class   dia_Session
 *
 * \brief   This is a fake dia_Session class for testing purposes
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

#ifndef TEST_VRTE_UT_DIA_DIAGCONVERSATIONADAPTER_UT_MOCKS_DIA_SESSION_H_
#define TEST_VRTE_UT_DIA_DIAGCONVERSATIONADAPTER_UT_MOCKS_DIA_SESSION_H_

namespace dia {

namespace engine {

class Session
{
public:
   Session( uint8_t sessionID )
   {
      mID = sessionID;
   }

   virtual ~Session()
   {
   };

   uint8_t getID( void ) const
   {
      return mID;
   }

private:
   uint8_t mID;
};

}

}


#endif /* TEST_VRTE_UT_DIA_DIAGCONVERSATIONADAPTER_UT_MOCKS_DIA_SESSION_H_ */
