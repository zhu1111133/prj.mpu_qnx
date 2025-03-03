/*!
 * \file
 *
 * \brief      Classes for ContextManager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_ContextManagerTypes.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

// ----------------------------------------------------------------------------------------------------------------- //

ContextItem::ContextItem( std::string const& f_itemName, removeFunction_t const& f_removeFunction_fp )
   : m_itemName( f_itemName ),
     m_removeFunction_fp( f_removeFunction_fp )
{
}

ContextItem::~ContextItem()
{
}

tDiaResult ContextItem::clear() const
{
   DIA_TR_SCOPE();

   return m_removeFunction_fp();
}

std::string ContextItem::getItemName() const
{
   return m_itemName;
}

// ----------------------------------------------------------------------------------------------------------------- //

ContextConfiguration::ContextConfiguration()
{
}

ContextConfiguration::~ContextConfiguration()
{
}

void ContextConfiguration::setConfigurationLoader( loadFunction_t const& f_loadFunction_fp )
{
   DIA_TR_SCOPE();
   m_loadFunction_fp = f_loadFunction_fp;
}

tDiaResult ContextConfiguration::load()
{
   DIA_TR_SCOPE();

   if( nullptr == m_loadFunction_fp )
   {
      return DIA_FAILED;
   }

   m_configTree_sp = m_loadFunction_fp();

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //
Context::Context( std::string const& f_name, std::shared_ptr<ContextConfiguration> const& f_config_sp )
   : Object(),
     ObjectWithUID( f_name ),
     m_config_sp( f_config_sp )
{
}

Context::~Context()
{
}

void Context::addContextItem( ContextItem& f_item )
{
   DIA_TR_SCOPE();
   m_itemRepo.push_back( f_item );
}

tDiaResult Context::load() const
{
   DIA_TR_SCOPE();

   if( nullptr == m_config_sp )
   {
      DIA_TR_ERR( "m_config_sp is nullptr" );

      return DIA_FAILED;
   }

   return m_config_sp->load();
}

tDiaResult Context::clear()
{
   DIA_TR_SCOPE();
   tDiaResult returnValue { DIA_SUCCESS };

   bool errorOccurred { false };

   for( auto item_it = m_itemRepo.rbegin(); item_it != m_itemRepo.rend(); ++item_it )
   {
      if( DIA_SUCCESS != item_it->clear() )
      {
         errorOccurred = true;
      }
   }

   if( errorOccurred )
   {
      returnValue = DIA_FAILED;
   }

   return returnValue;
}

} // namespace ukernel

} // namespace dia
