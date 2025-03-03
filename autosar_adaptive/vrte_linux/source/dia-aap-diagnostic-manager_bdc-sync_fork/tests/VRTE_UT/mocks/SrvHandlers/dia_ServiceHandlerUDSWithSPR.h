/*!
 * \file dia_ServiceHandlerUDSWithSPR.h
 *
 * \brief mock class for ServiceHandlerUDSWithSPR
 *
 * \details
 *
 * \component  UT
 *
 * \ingroup
 *
 * \copyright  (c) 2013 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef DIA_SERVICEHANDLERUDS_WITH_SPR_MOCK_H_
#define DIA_SERVICEHANDLERUDS_WITH_SPR_MOCK_H_

//#include <dia_core.h>
#include "dia_ServiceHandlerUDS.h"

namespace dia {

namespace engine {

constexpr uint32_t DIA_C_U32_MAX_PROCESSING_TIME_SERVICE_UDS = 15000U;

class ServiceHandlerUDSWithSPR
   : public engine::ServiceHandlerUDS
{
   DECL_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerUDSWithSPR );
protected:
   //! protected class constructor, because this class is an abstract base class
   ServiceHandlerUDSWithSPR( const char* f_name_p, uint32_t f_timeoutVal = DIA_C_U32_MAX_PROCESSING_TIME_SERVICE_UDS )
      : ServiceHandlerUDS( f_name_p, f_timeoutVal )
   {
   }

   //! protected class constructor, because this class is an abstract base class
   ServiceHandlerUDSWithSPR( const char* f_name_p, uint8_t f_sid, uint32_t f_timeoutVal = DIA_C_U32_MAX_PROCESSING_TIME_SERVICE_UDS )
      : ServiceHandlerUDS( f_name_p, f_sid, f_timeoutVal )
   {
   }

   //! protected class constructor, because this class is an abstract base class
   ServiceHandlerUDSWithSPR( const char* f_name_p, uint8_t f_sid, uint8_t f_did, uint32_t f_timeoutVal = DIA_C_U32_MAX_PROCESSING_TIME_SERVICE_UDS )
      : ServiceHandlerUDS( f_name_p, f_sid, f_did, f_timeoutVal )
   {
   }

   //! protected class constructor, because this class is an abstract base class
   ServiceHandlerUDSWithSPR( const char* f_name_p, uint8_t sid, uint16_t did, uint32_t f_timeoutVal = DIA_C_U32_MAX_PROCESSING_TIME_SERVICE_UDS )
      : ServiceHandlerUDS( f_name_p, sid, did, f_timeoutVal )
   {
   }

   //! deprecated copy constructor (no implementation)
   ServiceHandlerUDSWithSPR( const ServiceHandlerUDS& f_value_r ) = delete;

   //! deprecated assignment operator (no implementation)
   ServiceHandlerUDSWithSPR& operator =( const ServiceHandlerUDS& ) = delete;

   //! protected class constructor, because this class is an abstract base class
   ~ServiceHandlerUDSWithSPR() override = default;

public:
   //! implement preprocess
   void vPreProcessRequest()
   {
      evaluateSuppressPositiveResponse();
   }

protected:
   void evaluateSuppressPositiveResponse()
   {
   }
};

} // namespace engine

} // namespace dia
#endif /* DIA_SERVICEHANDLERUDS_MOCK_H_ */
