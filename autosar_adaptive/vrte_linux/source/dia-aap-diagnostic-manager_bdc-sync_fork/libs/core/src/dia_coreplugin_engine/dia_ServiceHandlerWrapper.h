/*!
 * \file
 *
 * \brief   This file contains the definition of the wrapper class for all kinds of
 *          service handlers. It forwards request directly to the associated handler.
 *          Objects of this class are used if we need objects with limited lifetime.
 *          The wrapper object can be destroyed, but the associated object is kept
 *          alive.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_PLUGIN_ENGINE_SERVICE_HANDLER_WRAPPER_H_INCLUDED
#define DIA_PLUGIN_ENGINE_SERVICE_HANDLER_WRAPPER_H_INCLUDED

// project headers
#include "dia_ServiceHandler.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace engine {

class LookupKey;

/**
 * \class   ServiceHandlerWrapper
 *
 * \brief   wrapper class for all kinds of service handlers. It forwards request
 *          directly to the associated handler. Objects of this class are used if
 *          we need objects with limited lifetime. The wrapper object can be
 *          destroyed, but the associated object is kept alive.
 *
 * \ingroup diaCoreEngine
 */

class ServiceHandlerWrapper
   : public ServiceHandler
{
public:
   ServiceHandlerWrapper() = delete;

   //! default class constructor
   ServiceHandlerWrapper( ServiceHandler* f_handler_p )
      : ukernel::Object(),
        ServiceHandler(),
        mpHandler( f_handler_p )
   {
   }

   //! class destructor
   ~ServiceHandlerWrapper() override
   {
      mpHandler = nullptr;
   }

   //! method called to start processing of the given request
   void vPreProcessRequest() override
   {
      if( nullptr != mpHandler )
      {
         mpHandler->vPreProcessRequest();
      }
   }

   //! method called to start processing of the given request
   void vProcessRequest( const std::vector<tArgsType>& f_vecArgs ) override
   {
      if( nullptr != mpHandler )
      {
         mpHandler->vProcessRequest( f_vecArgs );
      }
   }

   //! method called to start post processing of the given request
   void postProcessRequest() override
   {
      if( nullptr != mpHandler )
      {
         mpHandler->postProcessRequest();
      }
   }

   //! method case if the processing timer has been elapsed
   void vOnTimeout() override
   {
      if( nullptr != mpHandler )
      {
         mpHandler->vOnTimeout();
      }
   }

   //! method case if the processing was cancelled
   void vOnCancel() override
   {
      if( nullptr != mpHandler )
      {
         mpHandler->vOnCancel();
      }
   }

   //! \brief Notify timeout for the cancelling
   //!
   //! \details method case if the cancelling timer has been elapsed
   void vOnCancellingTimeout() override
   {
      if( nullptr != mpHandler )
      {
         mpHandler->vOnCancellingTimeout();
      }
   }

   //! retrieve the service handlers name
   const char* getName() const override
   {
      return ( nullptr != mpHandler ) ? mpHandler->getName() : "";
   }

   //! retrieve the service handlers name
   tDiaResult setName( const char* f_name_p ) override
   {
      return ( nullptr != mpHandler ) ? mpHandler->setName( f_name_p ) : DIA_FAILED;
   }

   //! retrieve the value of the processing timeout
   uint32_t getProcessingTimeoutValue() const override
   {
      return ( nullptr != mpHandler ) ? mpHandler->getProcessingTimeoutValue() : mMaxProcessingTime;
   }

   //! assign a new value to the timeout value
   void setSpecificProcessingTimeoutValue( uint32_t f_value ) override
   {
      if( nullptr != mpHandler )
      {
         mpHandler->setSpecificProcessingTimeoutValue( f_value );
      }
   }

   //! setup a lookup key for the lookup table
   tDiaResult makeLookupKeys( std::vector<LookupKey*>& f_keys ) override
   {
      return ( nullptr != mpHandler ) ? mpHandler->makeLookupKeys( f_keys ) : DIA_FAILED;
   }

#if !defined ( __QNXNTO__ )
   //
   // deprecated methods (this class provides default implementations in order to ensure backward compatibility)
   //

   //! deprecated old method used to start processing of a request
   void vOnReqRx() override
   {
      if( nullptr != mpHandler )
      {
         mpHandler->vOnReqRx();
      }
   }

   //! deprecated old method used to deliver a response from a CCA component
   void vOnCompRes( amt_tclServiceData* f_msg_p ) override
   {
      if( nullptr != mpHandler )
      {
         mpHandler->vOnCompRes( f_msg_p );
      }
   }

   //! deprecated method
   void vOnCallBack( uint8_t f_msgBuffer_a[], const uint16_t f_msgLength ) override
   {
      if( nullptr != mpHandler )
      {
         mpHandler->vOnCallBack( f_msgBuffer_a, f_msgLength );
      }
   }

   //! deprecated method
   bool bOnNewReq( uint8_t* f_buffer_p, uint16_t f_msgLength ) override
   {
      return ( nullptr != mpHandler ) ? mpHandler->bOnNewReq( f_buffer_p, f_msgLength ) : false;
   }

   //! deprecated method used to begin post processing
   void vOnBeginPpg() override
   {
      if( nullptr != mpHandler )
      {
         mpHandler->vOnBeginPpg();
      }
   }

   //! deprecated method
   uint32_t u32MaxPpgTime() const override
   {
      return ( nullptr != mpHandler ) ? mpHandler->getProcessingTimeoutValue() : DIA_DEFAULT_MAX_PROCESSING_TIME_SERVICE_U32;
   }
#endif

protected:
   //! pointer to the concrete service handler
   ServiceHandler* mpHandler { nullptr };
};

} // namespace engine

} // namespace dia
#endif // DIA_PLUGIN_ENGINE_SERVICE_HANDLER_WRAPPER_H_INCLUDED
