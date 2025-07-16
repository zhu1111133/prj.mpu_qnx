/*!
 * \file
 *
 * \brief      This is a debug extension used for tracing the contents of the ConfigTree.
 *
 * \details    Can be activated with setting of DIA_ENABLE_DBG_TRACE.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_TRACE_CONFIG_MANAGER_PARAMETERS_H_INCLUDED
#define DIA_UCORE_TRACE_CONFIG_MANAGER_PARAMETERS_H_INCLUDED

// project headers
#include "dia_core.h"

#ifdef DIA_ENABLE_DBG_TRACE
#include <dia_ConfigurationManager.h>

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace ukernel {

class TraceParameters
{
public:
   TraceParameters( std::string const& f_rootNameDoip, std::string const& f_rootNameUds, std::string const& f_rootNameUCore );

private:
   void handleDoIp();
   void handleUds();
   void handleUcore();

   void traceSearchPath( const std::vector<std::string>& searchPath )
   {
      std::string searchPathString;

      for(auto it = std::next( searchPath.begin() ); it != searchPath.end(); ++it)
      {
         searchPathString += *it + "/";
      }
      DIA_TR_INF( "EXTFLATCFG: ### SearchPath: %s ###", searchPathString.c_str() );
   }

   template<typename T>
   bool readAttribute( std::shared_ptr<ukernel::ConfigurationItem const> const& f_configItem_sp, const std::string& f_attributeName, T& f_attributeValue )
   {
      if( DIA_SUCCESS != f_configItem_sp->getAttributeByID( f_attributeName, f_attributeValue ) )
      {
         DIA_TR_WRN( "EXTFLATCFG: Attribute '%s' not found", f_attributeName.c_str() );

         return false;
      }

      return true;
   }

   void handleStringValue( std::shared_ptr<ukernel::ConfigurationItem const> const& f_configItem_sp, const std::string& f_attributeName )
   {
      std::string stringValue;

      if( readAttribute( f_configItem_sp, f_attributeName, stringValue ) )
      {
         DIA_TR_INF( "EXTFLATCFG: %s: '%s'", f_attributeName.c_str(), stringValue.c_str() );
      }
   }

   void handleBooleanValue( std::shared_ptr<ukernel::ConfigurationItem const> const& f_configItem_sp, const std::string& f_attributeName )
   {
      bool value { false };

      if( readAttribute( f_configItem_sp, f_attributeName, value ) )
      {
         DIA_TR_INF( "EXTFLATCFG: %s: '%u'", f_attributeName.c_str(), value );
      }
   }

   template<typename T>
   void handleNumericalValue( std::shared_ptr<ukernel::ConfigurationItem const> const& f_configItem_sp, const std::string& f_attributeName )
   {
      T value;

      if( readAttribute( f_configItem_sp, f_attributeName, value ) )
      {
         if( std::is_signed<T>::value )
         {
            DIA_TR_INF( "EXTFLATCFG: %s: %d", f_attributeName.c_str(), value );
         }
         else
         {
            DIA_TR_INF( "EXTFLATCFG: %s: %u", f_attributeName.c_str(), value );
         }
      }
   }

   std::string m_rootNameDoip;
   std::string m_rootNameUds;
   std::string m_rootNameUCore;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_ENABLE_DBG_TRACE

#endif // DIA_UCORE_TRACE_CONFIG_MANAGER_PARAMETERS_H_INCLUDED