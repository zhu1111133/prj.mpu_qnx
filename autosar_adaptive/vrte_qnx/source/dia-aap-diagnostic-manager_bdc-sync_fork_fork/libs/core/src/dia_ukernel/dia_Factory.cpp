/*!
 * \file
 *
 * \brief      Factory base class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_Factory.h"
#include <dia_FeatureToggle.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------

tDiaResult Factory::setup()
{
   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult Factory::tearDown()
{
   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

std::list<std::shared_ptr<Adapter>> const& Factory::getAdapters() const
{
   return m_adapterRep;
}

//-----------------------------------------------------------------------------

std::list<std::shared_ptr<Plugin>> const& Factory::getPlugins() const
{
   return m_pluginRep;
}

//-----------------------------------------------------------------------------

uint8_t Factory::makeNRC( tDiaResult const f_errorCode ) const
{
   DIA_TR_SCOPE();

   uint8_t nrc { FeatureToggle::DEFAULT_U8_UDS_NRC_ERROR_CODE };

   auto const& nrcIterator { m_nrcRepository.find( f_errorCode ) };

   if( nrcIterator != m_nrcRepository.end() )
   {
      nrc = nrcIterator->second.mNRC;
   }
   else
   {
      DIA_TR_WRN( "NRC Mapping not possible, code (%u) 0x%08X not found inside m_nrcRepository.", f_errorCode, f_errorCode );
   }

   DIA_TR_INF( "Returning NRC 0x%02X for f_errorCode: (%u) 0x%08X", nrc, f_errorCode, f_errorCode );

   return nrc;
}

//-----------------------------------------------------------------------------

tDiaResult Factory::loadNRCMapping( NRCConfig const& f_mapping )
{
   DIA_TR_SCOPE();

   m_nrcRepository[f_mapping.mErrCode] = f_mapping;

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

//! \deprecated Obsolete ... will be removed later use std::vector version!
tDiaResult Factory::loadNRCMappings( NRCConfig const f_mapping[], uint16_t const f_numOfItems )
{
   DIA_TR_SCOPE();
   DIA_TR_WRN( "Obsolete function will be removed soon" );

   tDiaResult retCode { DIA_FAILED };

   if( nullptr != f_mapping )
   {
      for( size_t indexOfCurrentItem { 0U }; indexOfCurrentItem < f_numOfItems; ++indexOfCurrentItem )
      {
         m_nrcRepository[f_mapping[indexOfCurrentItem].mErrCode] = f_mapping[indexOfCurrentItem];
      }
      retCode = DIA_SUCCESS;
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult Factory::loadNRCMappings( std::vector<NRCConfig> const& f_mapping )
{
   DIA_TR_SCOPE();

   for( auto currentNRCConfig : f_mapping )
   {
      m_nrcRepository[currentNRCConfig.mErrCode] = currentNRCConfig;
   }

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

void Factory::clearNRCmappings()
{
   DIA_TR_SCOPE();

   m_nrcRepository.clear();
}

//-----------------------------------------------------------------------------

void Factory::addFactoryMethod( std::string const& f_name, std::function<tDiaResult ( std::vector<std::string> const& )> f_function )
{
   DIA_TR_SCOPE();
   m_factoryMethodRepo[f_name] = f_function;
}

//-----------------------------------------------------------------------------

std::function<tDiaResult ( std::vector<std::string> const& )> Factory::getFactoryMethod( std::string const& f_name ) const
{
   DIA_TR_SCOPE();
   auto const& iter { m_factoryMethodRepo.find( f_name ) };

   if( iter != m_factoryMethodRepo.end() )
   {
      // could be a nullptr
      return iter->second;
   }

   return nullptr;
}

//-----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
