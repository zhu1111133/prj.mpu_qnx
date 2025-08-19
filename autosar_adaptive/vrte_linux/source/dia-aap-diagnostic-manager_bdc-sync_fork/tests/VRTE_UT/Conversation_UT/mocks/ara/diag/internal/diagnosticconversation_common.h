/*!
 * \file    diagnosticconversation_common.h
 *
 * \class   DiagnosticConversation
 *
 * \brief   This is a fake DiagnosticConversation for testing purposes to be ara-com independent
 *
 * \ingroup  TODO: add
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef TEST_VRTE_UT_DIA_CONVERSATION_UT_MOCKS_ARA_DIAG_DIAGNOSTICCONVERSATION_H_
#define TEST_VRTE_UT_DIA_CONVERSATION_UT_MOCKS_ARA_DIAG_DIAGNOSTICCONVERSATION_H_

#include <ara/com/types.h>
#include "ara/core/future.h"
#include <string>

namespace ara {

namespace com {

using ServiceVersion = std::string;

}

}

namespace ara {

namespace diag {

namespace internal {

class DiagnosticConversation
{
public:
   static const ara::com::ServiceIdentifier& GetServiceIdentifier()
   {
      static const ara::com::ServiceIdentifier identifier = "diagnosticconversation";

      return identifier;
   }

   static const ara::com::ServiceIdentifier& GetServiceVersion()
   {
      static const ara::com::ServiceVersion version = "0.0";

      return version;
   }
};

} // namespace internal

} // namespace diag

} // namespace ara

#endif /* TEST_VRTE_UT_DIA_CONVERSATION_UT_MOCKS_ARA_DIAG_DIAGNOSTICCONVERSATION_H_ */
