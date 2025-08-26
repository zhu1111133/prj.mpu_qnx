/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_MOCK_FACTORY_REAL_MOCK_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_FACTORY_REAL_MOCK_H_INCLUDED

#include "gmock/gmock.h"
#include <dia_Factory.h>

using namespace dia::ukernel;
using namespace dia;

class MockFactory;
MockFactory* mockFactory_p = nullptr;

class MockFactory
   : public Factory
{
public:
   //mock methods
   MOCK_METHOD0( mock_setup, tDiaResult() );
   tDiaResult setup()
   {
      if( nullptr == mockFactory_p )
      {
         DIA_TR_ERR( "Initialize mockFactory_p" );

         return DIA_E_ERROR;
      }

      return mockFactory_p->mock_setup();
   }

   MOCK_METHOD0( mock_tearDown, tDiaResult() );
   tDiaResult tearDown()
   {
      if( nullptr == mockFactory_p )
      {
         DIA_TR_ERR( "Initialize mockFactory_p" );

         return DIA_E_ERROR;
      }

      return mockFactory_p->mock_tearDown();
   }

   MOCK_METHOD0( mock_makeAdapters, tDiaResult() );
   tDiaResult makeAdapters()
   {
      if( nullptr == mockFactory_p )
      {
         DIA_TR_ERR( "Initialize mockFactory_p" );

         return DIA_E_ERROR;
      }

      return mockFactory_p->mock_makeAdapters();
   }

   MOCK_CONST_METHOD0( mock_getAdapters, std::list<std::shared_ptr<Adapter>> const & ( ) );
   std::list<std::shared_ptr<Adapter>> const& getAdapters() const
   {
      if( nullptr == mockFactory_p )
      {
         DIA_TR_ERR( "Initialize mockFactory_p" );

         return m_adapterRep;
      }

      return mockFactory_p->mock_getAdapters();
   }

   MOCK_METHOD0( mock_makeConfigurations, tDiaResult() );
   tDiaResult makeConfigurations()
   {
      if( nullptr == mockFactory_p )
      {
         DIA_TR_ERR( "Initialize mockFactory_p" );

         return DIA_E_ERROR;
      }

      return mockFactory_p->mock_makeConfigurations();
   }

   MOCK_METHOD0( mock_makePlugins, tDiaResult() );
   tDiaResult makePlugins()
   {
      if( nullptr == mockFactory_p )
      {
         DIA_TR_ERR( "Initialize mockFactory_p" );

         return DIA_E_ERROR;
      }

      return mockFactory_p->mock_makePlugins();
   }

   MOCK_CONST_METHOD0( mock_getPlugins, std::list<std::shared_ptr<Plugin>> const & ( ) );
   std::list<std::shared_ptr<Plugin>> const& getPlugins() const
   {
      if( nullptr == mockFactory_p )
      {
         DIA_TR_ERR( "Initialize mockFactory_p" );

         return m_pluginRep;
      }

      return mockFactory_p->mock_getPlugins();
   }

   MOCK_METHOD0( mock_makeEngines, tDiaResult() );
   tDiaResult makeEngines()
   {
      if( nullptr == mockFactory_p )
      {
         DIA_TR_ERR( "Initialize mockFactory_p" );

         return DIA_E_ERROR;
      }

      return mockFactory_p->mock_makeEngines();
   }

   MOCK_METHOD0( mock_makeProperties, tDiaResult() );
   tDiaResult makeProperties()
   {
      if( nullptr == mockFactory_p )
      {
         DIA_TR_ERR( "Initialize mockFactory_p" );

         return DIA_E_ERROR;
      }

      return mockFactory_p->mock_makeProperties();
   }

   MOCK_METHOD0( mock_makeServiceHandlers, tDiaResult() );
   tDiaResult makeServiceHandlers()
   {
      if( nullptr == mockFactory_p )
      {
         DIA_TR_ERR( "Initialize mockFactory_p" );

         return DIA_E_ERROR;
      }

      return mockFactory_p->mock_makeServiceHandlers();
   }

   MOCK_METHOD0( mock_makeEvents, tDiaResult() );
   tDiaResult makeEvents()
   {
      if( nullptr == mockFactory_p )
      {
         DIA_TR_ERR( "Initialize mockFactory_p" );

         return DIA_E_ERROR;
      }

      return mockFactory_p->mock_makeEvents();
   }

   MOCK_CONST_METHOD1( mock_makeNRC, uint8_t( tDiaResult const ) );
   uint8_t makeNRC( tDiaResult const f_ErrorCode ) const
   {
      if( nullptr == mockFactory_p )
      {
         DIA_TR_ERR( "Initialize mockFactory_p" );

         return 0U;
      }

      return mockFactory_p->mock_makeNRC( f_ErrorCode );
   }

   MOCK_METHOD1( mock_loadNRCMapping, tDiaResult( NRCConfig const& ) );
   tDiaResult loadNRCMapping( NRCConfig const& f_Mapping )
   {
      if( nullptr == mockFactory_p )
      {
         DIA_TR_ERR( "Initialize mockFactory_p" );

         return DIA_E_ERROR;
      }

      return mockFactory_p->mock_loadNRCMapping( f_Mapping );
   }

   MOCK_METHOD2( mock_loadNRCMappings, tDiaResult( NRCConfig const f_Mapping[], uint16_t const f_NumOfItems ) );
   tDiaResult loadNRCMappings( NRCConfig const f_Mapping[], uint16_t const f_NumOfItems )
   {
      if( nullptr == mockFactory_p )
      {
         DIA_TR_ERR( "Initialize mockFactory_p" );

         return DIA_E_ERROR;
      }

      return mockFactory_p->mock_loadNRCMappings( f_Mapping, f_NumOfItems );
   }

   MOCK_METHOD1( mock_loadNRCMappings1, tDiaResult( std::vector<NRCConfig> const& ) );
   tDiaResult loadNRCMappings( std::vector<NRCConfig> const& f_Mapping )
   {
      if( nullptr == mockFactory_p )
      {
         DIA_TR_ERR( "Initialize mockFactory_p" );

         return DIA_E_ERROR;
      }

      return mockFactory_p->mock_loadNRCMappings1( f_Mapping );
   }

   MOCK_METHOD0( mock_clearNRCmappings, void() );
   void clearNRCmappings()
   {
      if( nullptr == mockFactory_p )
      {
         DIA_TR_ERR( "Initialize mockFactory_p" );
      }
      mockFactory_p->mock_clearNRCmappings();
   }

   MOCK_METHOD2( mock_addFactoryMethod, void ( std::string const&, CbFuncFactoryMethod) );
   void addFactoryMethod( std::string const& f_Name, CbFuncFactoryMethod f_Function )
   {
      if( nullptr == mockFactory_p )
      {
         DIA_TR_ERR( "Initialize mockFactory_p" );
      }
      mockFactory_p->mock_addFactoryMethod( f_Name, f_Function );
   }

   MOCK_CONST_METHOD1( mock_getFactoryMethod, CbFuncFactoryMethod( std::string const& ) );
   CbFuncFactoryMethod getFactoryMethod( std::string const& f_Name ) const
   {
      if( nullptr == mockFactory_p )
      {
         DIA_TR_ERR( "Initialize mockFactory_p" );

         return nullptr;
      }

      return mockFactory_p->mock_getFactoryMethod( f_Name );
   }

   std::list<std::shared_ptr<Adapter>> m_adapterRep;    //!< adapter repository
   std::list<std::shared_ptr<Plugin>>  m_pluginRep;
};


#endif // DIA_UCORE_DIA_MOCK_FACTORY_REAL_MOCK_H_INCLUDED
