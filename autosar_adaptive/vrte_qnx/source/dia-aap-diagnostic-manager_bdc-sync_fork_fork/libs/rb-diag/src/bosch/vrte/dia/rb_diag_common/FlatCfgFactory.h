/// @file
/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef BOSCH_VRTE_DIA_RB_DIAG_COMMON_FLATCFGFACTORY_H_INCLUDED
#define BOSCH_VRTE_DIA_RB_DIAG_COMMON_FLATCFGFACTORY_H_INCLUDED

#include <memory>
#include <mutex>
#include "libaradiag_flatcfg_generated.h"
#include "flatcfg/flatcfg.h"
#include "ara/core/string.h"

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_common {

/// This is the factory class to retrieve the applications configuration via its static method getFlatCfg().
class FlatCfgFactory
{
public:

   /// The method getFlatCfg() returns the pointer to the applications configuration.
   /// In case the configuration is not available, execution is aborted.
   static std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> getFlatCfg();

private:

   /// The static method createFlatCfg() creates and returns the pointer to the flatbuffer containing the applications configuration.
   /// In case the configuration is not available, a nullptr is returned.
   static std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> createFlatCfg();
};

} // namespace rb_diag_common

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
