/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_VRTE_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_ENGINECONFIG_H_
#define DIA_ENGINECONFIG_H_

#include <dia_EngineServerConfiguration.h>

class dia_EngineConfig : public dia::engine::EngineServerConfiguration
{
public:
   dia_EngineConfig() {}
   virtual ~dia_EngineConfig() {}
};

#endif
