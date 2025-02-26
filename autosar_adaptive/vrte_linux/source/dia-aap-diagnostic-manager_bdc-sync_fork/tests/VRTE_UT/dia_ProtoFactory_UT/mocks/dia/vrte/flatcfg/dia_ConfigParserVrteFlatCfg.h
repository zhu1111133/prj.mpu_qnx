//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//! @file dia_ConfigParserVrteFlatCfg.h
//! @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef DIA_VRTE_FLATCFG_DIA_CONFIGPARSERVRTEFLATCFG_H_INCLUDED
#define DIA_VRTE_FLATCFG_DIA_CONFIGPARSERVRTEFLATCFG_H_INCLUDED


#include <dia_core.h>
#include <dia_ConfigurationParser.h>


namespace dia {

namespace vrte {

namespace flatcfg {

class ConfigParserVrteFlatCfg
   : public ukernel::ConfigurationParser
{
public:

   ConfigParserVrteFlatCfg() = delete;

   ConfigParserVrteFlatCfg( std::string const& )
   {
   };

   ~ConfigParserVrteFlatCfg() override = default;

   MOCK_METHOD( tDiaResult, parseConfiguration, ( std::unique_ptr<ukernel::Configuration>& f_upCfg ) );
};

} // namespace flatcfg

} // namespace vrte

} // namespace dia

#endif // include protection
