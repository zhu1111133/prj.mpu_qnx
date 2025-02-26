/*!
 * \file
 *
 * \brief      Mock for ServiceAccessInfo class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_MOCK_SERVICE_ACCESS_INFO_H_INCLUDED
#define DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_MOCK_SERVICE_ACCESS_INFO_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_ServiceAccessInfo.h>

namespace dia {

namespace engine {

class MockServiceAccessInfo
   : public ServiceAccessInfo
{
public:
   MOCK_CONST_METHOD1( getMinBytes, uint32_t( uint16_t const ) );
   MOCK_CONST_METHOD1( getMaxBytes, uint32_t( uint16_t const ) );
   MOCK_CONST_METHOD1( checkSession, bool ( uint8_t const ) );
   MOCK_CONST_METHOD0( getSubDIDSize, uint8_t() );
   MOCK_METHOD( bool, getSecurityAccessConfigured, ( ), ( const ) );
   MOCK_METHOD( bool, supportsSubfunction, ( uint16_t key ), ( const ) );
};

} // namespace engine

} // namespace dia
#endif // DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_MOCK_SERVICE_ACCESS_INFO_H_INCLUDED
