/*!
 * \file
 *
 * \brief      This file contains the definition of the base class for all kinds of
 *             service handlers
 *
 * \details    This file contains the definition of the base class for all kinds of
 *             service handlers
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_DIA_SERVICE_HANDLER_H_INCLUDED
#define DIA_PLUGIN_ENGINE_DIA_SERVICE_HANDLER_H_INCLUDED

// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers
#include <vector>
#include <map>

class amt_tclServiceData; // needed as long as we don't have removed method vOnCompRes

namespace dia {

namespace ukernel { class Factory; }
namespace engine {

class LookupKey;
class EngineServer;

//! The actual processing time is calculated based on session info or set explicitly in the constructor
//! Time is set in milliseconds
constexpr uint32_t DIA_DEFAULT_MAX_PROCESSING_TIME_SERVICE_U32 { 15000U };


/**
 * \class   ServiceHandler
 *
 * \brief   Base class for all kinds of service handlers
 *
 *          A service handler is responsible to process an incoming service request.
 *          Subclasses will be defined to handle protocol specific diagnostic services
 *          (like UDS).
 *
 * \ingroup diaCoreEngine
 */

class ServiceHandler
   : public virtual ukernel::Object
{
public:
   //! default class constructor
   ServiceHandler();

   //! class constructor ( that takes a name )
   ServiceHandler( char const* f_name_p );

   //! class constructor ( that takes a name and timeoutValue )
   ServiceHandler( char const* f_name_p, uint32_t f_timeoutVal );


   //! class destructor
   ~ServiceHandler() override;

   //! assign the engine that processes this service
   tDiaResult setEngine( EngineServer& f_engine );

   //! generic preprocess for vProcessRequest , default: no operation
   virtual void vPreProcessRequest();

   //! method called to start processing of the given request
   virtual void vProcessRequest( std::vector<tArgsType> const& f_vecArgs );

   //! generic postprocess for vProcessRequest , default: no operation
   virtual void postProcessRequest();

   //! indicate that this service-handler is default-service-handler for the returned sid.
   virtual uint8_t getGenericSid() const
   {
      return 0U;
   }

   //! method case if the processing timer has been elapsed
   virtual void vOnTimeout()
   {
      DIA_TR_WRN( "Default implementation of ServiceHandler::vOnTimeout() called. Please implement it !" );
   } //= 0;  (shall be implemented in derived class, the default implementation exists only for compatibility purposes!)

   //! method case if the service should be canceled (shall be implemented in derived class)
   virtual void vOnCancel()
   {
      DIA_TR_WRN( "Default implementation of ServiceHandler::vOnCancel() called. Please Implement it !" );
   } //=0 (shall be implemented in derived class, the default implementation exists only for compatibility purposes!)

   //! \brief Notify timeout for the cancelling
   //!
   //! \details method case if the cancelling timer has been elapsed
   virtual void vOnCancellingTimeout()
   {
      DIA_TR_WRN( " Default implementation of ServiceHandler::vOnCancellingTimeout() called. Please implement it !" );
   } //= 0;  (shall be implemented in derived class, the default implementation exists only for compatibility purposes!)

   //! retrieve the service handlers name
   virtual const char* getName() const;

   //! retrieve the service handlers name
   virtual tDiaResult setName( char const* f_name_p );

   //! retrieve the value of the processing timeout value in ms
   //!
   //! \return -- uint32_t returns either session specific timeout value or explucit timeout value set by a service
   virtual uint32_t getProcessingTimeoutValue() const;

   //! assign a new value to the local processing timeout value in ms
   //! for global setting of processing timeout, use the static variable directly
   //!
   //! \param[in] f_Value -- specific processing timeout value for a particular service that is set via constructor
   virtual void setSpecificProcessingTimeoutValue( uint32_t f_value );

   //! setup a lookup key for the lookup table
   virtual tDiaResult makeLookupKeys( std::vector<LookupKey*>& /*f_keys*/ )
   {
      return DIA_SUCCESS;
   }                                                                                               //= 0;

   //
   // deprecated methods (this class provides default implementations in order to ensure backward compatibility)
   //

   //! old method used to start processing of a request \deprecated this method is obsolete
   virtual void vOnReqRx();

   //! old method used to deliver a response from a CCA component \deprecated this method is obsolete
   virtual void vOnCompRes( amt_tclServiceData* f_msg_p );

   //! obsolete method \deprecated this method is obsolete
   virtual void vOnCallBack( uint8_t f_msgBuffer_au8[], uint16_t const f_msgLength );

   //! obsolete method \deprecated this method is obsolete
   virtual bool bOnNewReq( uint8_t* f_buffer_p, uint16_t f_msgLen );

   //! deprecated method used to begin post processing \deprecated this method is obsolete
   virtual void vOnBeginPpg();

   //! obsolete method \deprecated this method is obsolete
   [[deprecated("Use getProcessingTimeoutValue() instead.")]]
   virtual uint32_t u32MaxPpgTime() const;

   virtual const ukernel::Factory* getFactory() const;

   virtual void setFactory( ukernel::Factory* f_factory_p );

   //! method that stores a specific processing time
   virtual bool hasSpecificTimeoutValue() const
   {
      return m_hasSpecificProcessingTimeoutValue;
   }

   //! method to calculate the processing time in ms from the P2 value and the MaxNoOfResponsePending when session is changed
   //!
   //! \param[in] f_p2ExtValueReducedByThreshold -- session specific P2 Ext value that is reduced by threshold (ms)
   static void calculateAndSetProcessingTimeoutValue( uint32_t f_p2ExtValueReducedByThreshold );

   //! Set instance id of this service
   //!
   //! \param[in] f_value -- new instance id value
   void setInstanceId( UID const f_value )
   {
      m_instanceId = f_value;
   }

   //! Get instance id of this service
   //!
   //! \return UID of this service
   UID getInstanceId() const
   {
      return m_instanceId;
   }

private:
   //! Read processing time information from ConfigurationTree
   void getProcessingTimeFromConfigTree();

public:
   //! Max processing time set in ms, calculated based on session
   static uint32_t mMaxProcessingTime;

protected:
   //! repository of lookup keys generated for this service handler
   std::vector<LookupKey*> mLookupKeys;
   //! engine that processes this service
   EngineServer* mpEngine { nullptr };

   //! flag to identify if a specific service-handler has its own timeout value that is set during constructor call
   bool m_hasSpecificProcessingTimeoutValue { false };

   //! Processing timeout value that is specific to a certain service handler object
   //! this holds priority over the global processing time for a particular session
   uint32_t m_specificProcessingTimeoutValue { DIA_DEFAULT_MAX_PROCESSING_TIME_SERVICE_U32 };

private:
   //! name of the service handler
   const char* m_name_p { nullptr };

   //! factory used by this service
   ukernel::Factory* m_factory_p { nullptr };

   UID m_instanceId { 0U };
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_DIA_SERVICE_HANDLER_H_INCLUDED
