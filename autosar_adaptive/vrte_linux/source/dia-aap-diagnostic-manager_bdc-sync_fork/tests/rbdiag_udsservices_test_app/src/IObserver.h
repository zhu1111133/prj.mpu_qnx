/*!
 * \file
 *
 * \brief      Interface class for observer pattern (observer side)
 *
 * \details
 *
 * \component
 *
 * \ingroup
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef RBDIAG_UDSSERVICES_TEST_APP_IOBSERVER_H_DEF
#define RBDIAG_UDSSERVICES_TEST_APP_IOBSERVER_H_DEF

#include <string>
#include <vector>

class IObserver
{
public:
   virtual ~IObserver()
   {
   }

   virtual void update( const std::string& /*message_from_subject*/ )
   {
   }

   virtual void update( std::vector<uint8_t> /*values*/, const std::string& /*key*/ )
   {
   }
};

#endif // RBDIAG_UDSSERVICES_TEST_APP_IOBSERVER_H_DEF
