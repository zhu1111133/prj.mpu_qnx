//! @copyright 2021-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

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

   virtual void update( const std::string& /*message_from_subject*/, const std::string& /*key*/ )
   {
   }

   virtual void update( const std::string& /*message_from_subject*/, uint32_t /*f_id*/ )
   {
   }

   virtual void update( std::vector<uint8_t> /*values*/, const std::string& /*key*/ )
   {
   }
};

#endif // RBDIAG_UDSSERVICES_TEST_APP_IOBSERVER_H_DEF
