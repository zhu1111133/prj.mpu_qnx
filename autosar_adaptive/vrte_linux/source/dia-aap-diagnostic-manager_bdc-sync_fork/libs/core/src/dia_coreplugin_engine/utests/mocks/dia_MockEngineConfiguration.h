/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2013-2019 Robert Bosch GmbH. All rights reserved.
 */


#ifndef DIA_MOCKENGINECONFIGURATION_H_
#define DIA_MOCKENGINECONFIGURATION_H_

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_EngineConfiguration.h>
#include <dia_MessageBuffer.h>

namespace dia {

namespace engine {

class dia_MockEngineConfiguration
   : public EngineConfiguration
{
public:
   //! class constructor
   dia_MockEngineConfiguration( void );

   //! class destructor
   ~dia_MockEngineConfiguration() override
   {
   }

   MOCK_METHOD0( loadConfiguration, tDiaResult() );
   MOCK_CONST_METHOD1( validateProtocol, tDiaResult( const MessageBuffer& request ) );
   MOCK_CONST_METHOD1( validateRequest, tDiaResult( const MessageBuffer& request ) );
};

} // namespace engine

} // namespace dia
#endif /* DIA_MOCKENGINECONFIGURATION_H_ */
