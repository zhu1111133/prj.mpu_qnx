/*!
 * \file
 *
 * \brief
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
#ifndef DIA_PLUGIN_PERSISTENCE_PERSISTENCE_MODULE_FILE_H_INCLUDED
#define DIA_PLUGIN_PERSISTENCE_PERSISTENCE_MODULE_FILE_H_INCLUDED

#include "dia_IPersistenceModule.h"

#include <iostream>

namespace dia {

namespace persistence {

class PersistenceModuleFile
   : public IPersistenceModule
{
public:
   ~PersistenceModuleFile() override
   {
   }

   tDiaResult persist( std::vector<uint8_t> const& f_db, std::string const& f_fileName ) override; // override final;
   tDiaResult restore( std::vector<uint8_t>& f_db, std::string const& f_fileName ) override;       // override final;
};

} // namespace persistence

} // namespace dia

#endif // DIA_PLUGIN_PERSISTENCE_PERSISTENCE_MODULE_FILE_H_INCLUDED