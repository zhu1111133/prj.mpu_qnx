/*!
 * \file
 *
 * \brief      This file contains the definition of the ServiceHandlerGenericIdentWrite class,
 *             that provides a generic service handler that can be used to process
 *             write requests for the ConfigManager.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_ENGINE_DIA_SERVICE_HANDLER_GENERIC_IDENT_WRITE_H_INCLUDED
#define DIA_COREPLUGIN_ENGINE_DIA_SERVICE_HANDLER_GENERIC_IDENT_WRITE_H_INCLUDED

#include <dia_core.h>
#include <dia_ServiceHandlerUDS.h>

namespace dia {

namespace engine {

/**
 * \class   ServiceHandlerGenericIdentWrite
 *
 * \brief   Generic service handler to process Identification request
 *
 *          This class provides a generic service handler that can be used to process
 *          identification requests that need to write one or more properties into
 *          the ConfigManager module.
 *
 * \ingroup diaServicesCommon
 */

class ServiceHandlerGenericIdentWrite
   : public engine::ServiceHandlerUDS
{
   friend class dia_UTServiceHandlerGenericIdentWrite;
   DECL_DEPRECATED_DEFAULT_CONSTRUCTOR( ServiceHandlerGenericIdentWrite );

public:
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerGenericIdentWrite );

   /**
    *
    * \brief      class constructor
    *
    *             class constructor with name, service identifier and 1 byte
    *             data identifier
    *
    * \param[in]  f_Name   -- name used to distinguish between multiple instances
    * \param[in]  f_SID    -- diagnostic service identifier (e.g. 0x22)
    * \param[in]  f_DID    -- diagnostic data identifier (1 byte)
    *
    * \return     none
    */
   ServiceHandlerGenericIdentWrite( const char* f_Name, uint8_t f_SID, uint8_t f_DID );

   /**
    *
    * \brief      class constructor
    *
    *             class constructor with name, service identifier and 2 byte
    *             data identifier
    *
    * \param[in]  name     name used to distinguish between multiple instances
    * \param[in]  sid      diagnostic service identifier (e.g. 0x22)
    * \param[in]  did      diagnostic data identifier (2 byte)
    */
   ServiceHandlerGenericIdentWrite( const char* name, uint8_t sid, uint16_t did );

   /**
    *
    * \brief      class destructor
    *
    *             class destructor
    */
   ~ServiceHandlerGenericIdentWrite() override;

   /**
    *
    * \brief      method called to start service processing
    *
    *             This method is used to start processing of a received diagnosis
    *             request. The additional parameters are parameters provided by
    *             the service handler itself during creation of its lookup key. The
    *             lookup key and up to two parameters are stored in the lookup table
    *             of a service dispatcher that dispatches incoming message to the
    *             associated service handler.
    *
    * \param[in]  sid      diagnostic service identifier (e.g. 0x22)
    *
    * \return     none
    */
   void vProcessRequest( const std::vector<tArgsType>& vecArgs ) override;

protected:
   //! validate incoming data for proper length and format
   virtual tDiaResult validateData( const uint8_t /*data*/[], uint32_t /*len*/ )
   {
      return DIA_SUCCESS;
   }

   //! check if length is inside of the given range
   virtual tDiaResult checkLength( uint32_t length, uint32_t minValue, uint32_t maxValue );

   //! check for ASCII values in the given range
   virtual tDiaResult checkASCII( const uint8_t data[], uint16_t length, uint16_t offset, uint16_t count );

   //! check for BCD values in the given range
//   virtual tDiaResult checkBCD ( const uint8_t data[], uint16_t length, uint16_t offset, uint16_t count );
   //! check for zero termination
   virtual tDiaResult checkZeroTerminated( const uint8_t data[], uint32_t length );
};

} // namespace engine

} // namespace dia

#endif // DIA_COREPLUGIN_ENGINE_DIA_SERVICE_HANDLER_GENERIC_IDENT_WRITE_H_INCLUDED
