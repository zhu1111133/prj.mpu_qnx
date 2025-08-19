/*!
 * \file
 *
 * \brief      This file contains the definition of the ServiceHandlerGenericIdentRead class,
 *             that provides a generic service handler that can be used to process
 *             identification requests that require to retrieve a single property from
 *             the ConfigManager.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_ENGINE_DIA_SERVICE_HANDLER_GENERIC_IDENT_READ_H_INCLUDED
#define DIA_COREPLUGIN_ENGINE_DIA_SERVICE_HANDLER_GENERIC_IDENT_READ_H_INCLUDED

#include <dia_core.h>
#include <dia_ServiceHandlerUDS.h>
#include <vector>

namespace dia {

namespace engine {

/**
 * \class   ServiceHandlerGenericIdentRead
 *
 * \brief   Generic service handler to process Identification request
 *
 *          This class provides a generic service handler that can be used to process
 *          identification requests that need to read a single property from
 *          the ConfigManager module.
 *
 * \ingroup diaServicesCommon
 */

class ServiceHandlerGenericIdentRead
   : public engine::ServiceHandlerUDS
{
   DECL_DEPRECATED_DEFAULT_CONSTRUCTOR( ServiceHandlerGenericIdentRead );
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerGenericIdentRead );

public:

   /**
    *
    * \brief      class constructor
    *
    *             class constructor with name, service identifier and 1 byte
    *             data identifier
    *
    * \param[in]  name     name used to distinguish between multiple instances
    * \param[in]  sid      diagnostic service identifier (e.g. 0x22)
    * \param[in]  did      diagnostic data identifier (1 byte)
    *
    * \return     none
    */
   ServiceHandlerGenericIdentRead( const char* name, uint8_t sid, uint8_t did );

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
   ServiceHandlerGenericIdentRead( const char* name, uint8_t sid, uint16_t did );

   /**
    *
    * \brief      class destructor
    *
    *             class destructor
    */
   ~ServiceHandlerGenericIdentRead() override;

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
    * \param[in]  pArname     name used to distinguish between multiple instances
    * \param[in]  sid      diagnostic service identifier (e.g. 0x22)
    * \param[in]  did      diagnostic data identifier (2 byte)
    *
    * \return     none
    */
   void vProcessRequest( const std::vector<tArgsType>& vecArgs ) override;
};

} // namespace engine

} // namespace dia
#endif // DIA_COREPLUGIN_ENGINE_DIA_SERVICE_HANDLER_GENERIC_IDENT_READ_H_INCLUDED
