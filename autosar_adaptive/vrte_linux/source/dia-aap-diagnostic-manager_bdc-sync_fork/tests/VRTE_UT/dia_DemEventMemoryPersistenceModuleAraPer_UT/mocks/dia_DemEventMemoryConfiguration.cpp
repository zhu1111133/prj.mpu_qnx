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
 * \copyright  (c) 2018-2020 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_DemEventMemoryConfiguration.h>

namespace dia {

namespace dem {

std::string EventMemoryConfiguration::getFileName() const
{
   return m_FileName;
}

// ----------------------------------------------------------------------------

} // namespace dem

} // namespace dia
