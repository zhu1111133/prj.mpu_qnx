/*!
 * \file
 *
 * \brief      Event Memory Persistence Module Interface
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_persistence
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_PERSISTENCE_DIA_IPERSISTENCE_MODULE_H_INCLUDED
#define DIA_PLUGIN_PERSISTENCE_DIA_IPERSISTENCE_MODULE_H_INCLUDED

// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers
#include <vector>
#include <stdint.h>


namespace dia {

namespace persistence {

class IPersistenceModule
{
public:
   IPersistenceModule() = default;

   virtual ~IPersistenceModule()
   {
   }

   //! Persistence
   virtual tDiaResult persist( std::vector<uint8_t> const& f_db, const std::string& f_config ) = 0;

   //! Restore
   virtual tDiaResult restore( std::vector<uint8_t>& f_db, const std::string& f_config ) = 0;
};

} // namespace persistence

} // namespace dia

#endif // DIA_PLUGIN_PERSISTENCE_DIA_IPERSISTENCE_MODULE_H_INCLUDED
