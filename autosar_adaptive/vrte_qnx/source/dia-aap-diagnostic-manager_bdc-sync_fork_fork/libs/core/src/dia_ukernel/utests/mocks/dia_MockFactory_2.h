/*!
 * \file
 *
 * \brief This is a 2nd implementation of the MockFactory class which is used by some UTs
 *        because the 1st MockFactory implementation is not suitable for these UTs.
 *
 * \details
 *
 * \todo try to use one mock factory class for all UTs
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_MOCK_FACTORY_REAL_MOCK_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_FACTORY_REAL_MOCK_H_INCLUDED

#include "gmock/gmock.h"
#include <dia_Factory.h>

using namespace dia::ukernel;
using namespace dia;

class MockFactory_2
   : public Factory
{
public:
   MOCK_METHOD( tDiaResult, mock_setup, ( ), ( ) );
   MOCK_METHOD( tDiaResult, mock_tearDown, ( ), ( ) );
   MOCK_METHOD( tDiaResult, mock_makeAdapters, ( ), ( ) );
   MOCK_METHOD( std::list<std::shared_ptr<Adapter>> const&, mock_getAdapters, ( ), ( const ) );
   MOCK_METHOD( tDiaResult, mock_makeConfigurations, ( ), ( ) );
   MOCK_METHOD( tDiaResult, mock_makePlugins, ( ), ( ) );
   MOCK_METHOD( std::list<std::shared_ptr<Plugin>> const&, mock_getPlugins, ( ), ( const ) );
   MOCK_METHOD( tDiaResult, mock_makeEngines, ( ), ( ) );
   MOCK_METHOD( tDiaResult, mock_makeProperties, ( ), ( ) );
   MOCK_METHOD( tDiaResult, mock_makeServiceHandlers, ( ), ( ) );
   MOCK_METHOD( tDiaResult, mock_makeEvents, ( ), ( ) );
   MOCK_METHOD( uint8_t, mock_makeNRC, ( tDiaResult const ), ( const ) );
   MOCK_METHOD( tDiaResult, mock_loadNRCMapping, ( NRCConfig const& ), ( ) );
   MOCK_METHOD( tDiaResult, mock_loadNRCMappings, ( NRCConfig const[], uint16_t const ), ( ) );
   MOCK_METHOD( tDiaResult, mock_loadNRCMappings1, ( std::vector<NRCConfig> const& ), ( ) );
   MOCK_METHOD( void, mock_clearNRCmappings, ( ), ( ) );
   MOCK_METHOD( void, mock_addFactoryMethod, ( std::string const&, CbFuncFactoryMethod ), ( ) );
   MOCK_METHOD( CbFuncFactoryMethod, mock_getFactoryMethod, ( std::string const& ), ( const ) );

   tDiaResult setup() override;
   tDiaResult tearDown()  override;
   tDiaResult makeAdapters()  override;
   std::list<std::shared_ptr<Adapter>> const& getAdapters() const override;
   tDiaResult makeConfigurations()  override;
   tDiaResult makePlugins()  override;
   std::list<std::shared_ptr<Plugin>> const& getPlugins() const override;
   tDiaResult makeEngines() override;
   tDiaResult makeProperties() override;
   tDiaResult makeServiceHandlers() override;
   tDiaResult makeEvents() override;
   uint8_t makeNRC( tDiaResult const f_errorCode ) const override;
   tDiaResult loadNRCMapping( NRCConfig const& f_mapping ) override;
   tDiaResult loadNRCMappings( NRCConfig const f_mapping[], uint16_t const f_numOfItems ) override;
   tDiaResult loadNRCMappings( std::vector<NRCConfig> const& f_mapping ) override;
   void clearNRCmappings() override;
   void addFactoryMethod( std::string const& f_name, CbFuncFactoryMethod f_function ) override;
   CbFuncFactoryMethod getFactoryMethod( std::string const& f_name ) const override;

   std::list<std::shared_ptr<Adapter>> m_adapterRep;    //!< adapter repository
   std::list<std::shared_ptr<Plugin>>  m_pluginRep;

   static MockFactory_2* mockFactory_p;
};

#endif // DIA_UCORE_DIA_MOCK_FACTORY_REAL_MOCK_H_INCLUDED
