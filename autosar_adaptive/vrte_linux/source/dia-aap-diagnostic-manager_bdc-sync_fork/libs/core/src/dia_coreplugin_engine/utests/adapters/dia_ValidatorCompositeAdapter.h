/*!
 * \file
 *
 * \brief     Adapter for ValidatorComposite
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_ADAPTERS_DIA_VALIDATION_COMPOSITE_ADAPTER_H_INCLUDED
#define DIA_PLUGIN_ENGINE_ADAPTERS_DIA_VALIDATION_COMPOSITE_ADAPTER_H_INCLUDED

#include <dia_Validator.h>

namespace dia {

namespace engine {

class ValidatorCompositeAdapter
   : public ValidatorComposite
{
public:
   std::list<std::shared_ptr<Validator>> & getSubValidators()
   {
      return m_subValidators;
   }
};

} // namespace engine

} // dia

#endif // DIA_PLUGIN_ENGINE_ADAPTERS_DIA_VALIDATION_COMPOSITE_ADAPTER_H_INCLUDED
