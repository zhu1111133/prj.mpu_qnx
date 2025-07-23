/*!
 * \file
 *
 * \brief   This file contains the definition of the base class for all kinds of
 *          service handlers using the UDS protocol with SPR (SuppressPositiveResponse)
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_PLUGIN_ENGINE_SERVICE_HANDLER_UDS_WITH_SPR_H_INCLUDED
#define DIA_PLUGIN_ENGINE_SERVICE_HANDLER_UDS_WITH_SPR_H_INCLUDED

// project headers
#include <dia_core.h>
#include "dia_ServiceHandlerUDS.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace engine {

class ServiceHandlerUDSWithSPR
   : public engine::ServiceHandlerUDS
{
protected:
   //! protected class constructor, because this class is an abstract base class
   ServiceHandlerUDSWithSPR( const char* f_name, uint32_t f_timeoutVal )
      : ukernel::Object(),
        ServiceHandlerUDS( f_name, f_timeoutVal )
   {
   }

   //! protected class constructor, because this class is an abstract base class
   ServiceHandlerUDSWithSPR( const char* f_name )
      : ukernel::Object(),
        ServiceHandlerUDS( f_name )
   {
   }

   //! protected class constructor, because this class is an abstract base class
   ServiceHandlerUDSWithSPR( const char* f_name_p, uint8_t f_sid, uint32_t f_timeoutVal )
      : ukernel::Object(),
        ServiceHandlerUDS( f_name_p, f_sid, f_timeoutVal )
   {
   }

   //! protected class constructor, because this class is an abstract base class
   ServiceHandlerUDSWithSPR( const char* f_name_p, uint8_t f_sid )
      : ukernel::Object(),
        ServiceHandlerUDS( f_name_p, f_sid )
   {
   }

   //! protected class constructor, because this class is an abstract base class
   ServiceHandlerUDSWithSPR( const char* f_name_p, uint8_t f_sid, uint8_t f_did, uint32_t f_timeoutVal )
      : ukernel::Object(),
        ServiceHandlerUDS( f_name_p, f_sid, f_did, f_timeoutVal )
   {
   }

   //! protected class constructor, because this class is an abstract base class
   ServiceHandlerUDSWithSPR( const char* f_name_p, uint8_t f_sid, uint8_t f_did )
      : ukernel::Object(),
        ServiceHandlerUDS( f_name_p, f_sid, f_did )
   {
   }

   //! protected class constructor, because this class is an abstract base class
   ServiceHandlerUDSWithSPR( const char* f_name_p, uint8_t f_sid, uint16_t f_did, uint32_t f_timeoutVal )
      : ukernel::Object(),
        ServiceHandlerUDS( f_name_p, f_sid, f_did, f_timeoutVal )
   {
   }

   //! protected class constructor, because this class is an abstract base class
   ServiceHandlerUDSWithSPR( const char* f_name_p, uint8_t f_sid, uint16_t f_did )
      : ukernel::Object(),
        ServiceHandlerUDS( f_name_p, f_sid, f_did )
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
   void vPreProcessRequest() override;

protected:
   void evaluateSuppressPositiveResponse();
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_SERVICE_HANDLER_UDS_WITH_SPR_H_INCLUDED
