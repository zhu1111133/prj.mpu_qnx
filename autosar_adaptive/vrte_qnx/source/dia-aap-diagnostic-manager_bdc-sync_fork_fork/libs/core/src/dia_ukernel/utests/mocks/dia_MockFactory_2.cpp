/*!
 * \file
 *
 * \brief This is a 2nd implementation of the MockFactory class which is used by some UTs
 *        because the 1st MockFactory implementation is not suitable for these UTs.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// Project header
#include "dia_MockFactory_2.h"

// 3rd library headers
#include "gmock/gmock.h"

MockFactory_2* MockFactory_2::mockFactory_p { nullptr };

tDiaResult MockFactory_2::setup()
{
   if( nullptr == mockFactory_p )
   {
      DIA_TR_ERR( "Initialize mockFactory_p" );

      return DIA_E_ERROR;
   }

   return mockFactory_p->mock_setup();
}

tDiaResult MockFactory_2::tearDown()
{
   if( nullptr == mockFactory_p )
   {
      DIA_TR_ERR( "Initialize mockFactory_p" );

      return DIA_E_ERROR;
   }

   return mockFactory_p->mock_tearDown();
}

tDiaResult MockFactory_2::makeAdapters()
{
   if( nullptr == mockFactory_p )
   {
      DIA_TR_ERR( "Initialize mockFactory_p" );

      return DIA_E_ERROR;
   }

   return mockFactory_p->mock_makeAdapters();
}

std::list<std::shared_ptr<Adapter>> const& MockFactory_2::getAdapters() const
{
   if( nullptr == mockFactory_p )
   {
      DIA_TR_ERR( "Initialize mockFactory_p" );

      return m_adapterRep;
   }

   return mockFactory_p->mock_getAdapters();
}

tDiaResult MockFactory_2::makeConfigurations()
{
   if( nullptr == mockFactory_p )
   {
      DIA_TR_ERR( "Initialize mockFactory_p" );

      return DIA_E_ERROR;
   }

   return mockFactory_p->mock_makeConfigurations();
}

tDiaResult MockFactory_2::makePlugins()
{
   if( nullptr == mockFactory_p )
   {
      DIA_TR_ERR( "Initialize mockFactory_p" );

      return DIA_E_ERROR;
   }

   return mockFactory_p->mock_makePlugins();
}

std::list<std::shared_ptr<Plugin>> const& MockFactory_2::getPlugins() const
{
   if( nullptr == mockFactory_p )
   {
      DIA_TR_ERR( "Initialize mockFactory_p" );

      return m_pluginRep;
   }

   return mockFactory_p->mock_getPlugins();
}

tDiaResult MockFactory_2::makeEngines()
{
   if( nullptr == mockFactory_p )
   {
      DIA_TR_ERR( "Initialize mockFactory_p" );

      return DIA_E_ERROR;
   }

   return mockFactory_p->mock_makeEngines();
}

tDiaResult MockFactory_2::makeProperties()
{
   if( nullptr == mockFactory_p )
   {
      DIA_TR_ERR( "Initialize mockFactory_p" );

      return DIA_E_ERROR;
   }

   return mockFactory_p->mock_makeProperties();
}

tDiaResult MockFactory_2::makeServiceHandlers()
{
   if( nullptr == mockFactory_p )
   {
      DIA_TR_ERR( "Initialize mockFactory_p" );

      return DIA_E_ERROR;
   }

   return mockFactory_p->mock_makeServiceHandlers();
}

tDiaResult MockFactory_2::makeEvents()
{
   if( nullptr == mockFactory_p )
   {
      DIA_TR_ERR( "Initialize mockFactory_p" );

      return DIA_E_ERROR;
   }

   return mockFactory_p->mock_makeEvents();
}

uint8_t MockFactory_2::makeNRC( tDiaResult const f_errorCode ) const
{
   if( nullptr == mockFactory_p )
   {
      DIA_TR_ERR( "Initialize mockFactory_p" );

      return 0U;
   }

   return mockFactory_p->mock_makeNRC( f_errorCode );
}

tDiaResult MockFactory_2::loadNRCMapping( NRCConfig const& f_mapping )
{
   if( nullptr == mockFactory_p )
   {
      DIA_TR_ERR( "Initialize mockFactory_p" );

      return DIA_E_ERROR;
   }

   return mockFactory_p->mock_loadNRCMapping( f_mapping );
}

tDiaResult MockFactory_2::loadNRCMappings( NRCConfig const f_mapping[], uint16_t const f_numOfItems )
{
   if( nullptr == mockFactory_p )
   {
      DIA_TR_ERR( "Initialize mockFactory_p" );

      return DIA_E_ERROR;
   }

   return mockFactory_p->mock_loadNRCMappings( f_mapping, f_numOfItems );
}

tDiaResult MockFactory_2::loadNRCMappings( std::vector<NRCConfig> const& f_mapping )
{
   if( nullptr == mockFactory_p )
   {
      DIA_TR_ERR( "Initialize mockFactory_p" );

      return DIA_E_ERROR;
   }

   return mockFactory_p->mock_loadNRCMappings1( f_mapping );
}

void MockFactory_2::clearNRCmappings()
{
   if( nullptr == mockFactory_p )
   {
      DIA_TR_ERR( "Initialize mockFactory_p" );

      return;
   }
   mockFactory_p->mock_clearNRCmappings();
}

void MockFactory_2::addFactoryMethod( std::string const& f_name, CbFuncFactoryMethod f_function )
{
   if( nullptr == mockFactory_p )
   {
      DIA_TR_ERR( "Initialize mockFactory_p" );

      return;
   }
   mockFactory_p->mock_addFactoryMethod( f_name, f_function );
}

CbFuncFactoryMethod MockFactory_2::getFactoryMethod( std::string const& f_name ) const
{
   if( nullptr == mockFactory_p )
   {
      DIA_TR_ERR( "Initialize mockFactory_p" );

      return nullptr;
   }

   return mockFactory_p->mock_getFactoryMethod( f_name );
}
