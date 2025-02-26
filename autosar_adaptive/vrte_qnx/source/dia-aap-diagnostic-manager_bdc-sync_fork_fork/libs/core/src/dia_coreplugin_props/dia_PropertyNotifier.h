/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_props
 *
 * \copyright  (c) 2013-2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_PLUGIN_PROPS_PROPERTY_NOTIFIER_H_INCLUDED
#define DIA_PLUGIN_PROPS_PROPERTY_NOTIFIER_H_INCLUDED
// project headers
#include <dia_core.h>
#include "dia_defsProps.h"

// 3rd library headers

// C++ standard library headers
#include <vector>
#include <set>


namespace dia {

namespace props {

class PropertyNotifier
{
public:
   //! default class constructor
   PropertyNotifier( char const* f_name_p, UID f_propId = DIA_PROP_INVALID_IDENTIFIER );

   PropertyNotifier() = delete;

   //! class destructor
   virtual ~PropertyNotifier();

   //! return the name of the config notifier object
   const std::string& getName() const
   {
      return m_configNotifierName;
   }

   //! check if the given property is handled by the notifier object
   bool queryProperty( UID f_propId ) const;

   //! return the list of property identifiers managed by the notifier object
   void getProperties( std::vector<UID>& f_props ) const;

   //! add a property to the list of monitored properties
   tDiaResult addProperty( UID f_propId );

   //! remove a property from the list of monitored properties
   tDiaResult removeProperty( UID f_propId );

   //! send notification for property propID to system settings listener identified by systemSetID
   virtual tDiaResult onPropertyUpdate( UID f_propId ) = 0;

private:
   //! name for this feature
   std::string m_configNotifierName;
   //! list of monitored properties
   std::set<UID> m_propRep;
};

} // namespace props

} // namespace dia

#endif // DIA_PLUGIN_PROPS_PROPERTY_NOTIFIER_H_INCLUDED
