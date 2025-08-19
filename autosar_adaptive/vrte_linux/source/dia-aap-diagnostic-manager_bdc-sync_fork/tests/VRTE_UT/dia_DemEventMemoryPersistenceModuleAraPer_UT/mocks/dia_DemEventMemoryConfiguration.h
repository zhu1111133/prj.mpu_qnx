/*!
 * \file
 *
 * \brief      Configuration Class for EventMemory
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DEM_EVENT_MEMORY_CONFIGURATION_H_INCLUDED
#define DIA_PLUGIN_DEM_EVENT_MEMORY_CONFIGURATION_H_INCLUDED

#include "gmock/gmock.h"

namespace dia {

namespace dem {

class EventMemoryConfiguration
{
public:
   EventMemoryConfiguration() {}
   virtual ~EventMemoryConfiguration(){}

   std::string getFileName() const;
   //TODO getFileName() should be MOCK_METHOD, but I could not reove the build error.
   //MOCK_METHOD0( getFileName, std::string() );

private:
   std::string m_FileName { "dem.log" };
};

} // namespace dem

} // namespace dia

#endif // DIA_PLUGIN_DEM_EVENT_MEMORY_CONFIGURATION_H_INCLUDED
