//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef DIA_VRTEPLUGINDEM_H_
#define DIA_VRTEPLUGINDEM_H_

#include <dia_core.h>
#include <dia_Plugin.h>

namespace dia {

//! VRTE Plugin Wrapper for DEM
//!
class VrtePluginDem
   : public ukernel::Plugin
{
public:
   VrtePluginDem()
      : ukernel::Plugin( "VRTE" )
   {
   }

   ~VrtePluginDem() override
   {
   }

   tDiaResult setup() override
   {
      return dia::DIA_SUCCESS;
   }

   tDiaResult setupPlugin() override
   {
      return dia::DIA_SUCCESS;
   }

   tDiaResult shutdown() override
   {
      return dia::DIA_SUCCESS;
   }

   tDiaResult shutdownPlugin() override
   {
      return dia::DIA_SUCCESS;
   }

   tDiaResult install() override
   {
      return dia::DIA_SUCCESS;
   }

   tDiaResult installPlugin() override
   {
      return dia::DIA_SUCCESS;
   }

   tDiaResult deinstall() override
   {
      return dia::DIA_SUCCESS;
   }

   tDiaResult deinstallPlugin() override
   {
      return dia::DIA_SUCCESS;
   }

   tDiaResult activate() override
   {
      return dia::DIA_SUCCESS;
   }

   tDiaResult activatePlugin() override
   {
      return dia::DIA_SUCCESS;
   }

   tDiaResult deactivate() override
   {
      return dia::DIA_SUCCESS;
   }

   tDiaResult deactivatePlugin() override
   {
      return dia::DIA_SUCCESS;
   }
};

} // namespace dia

#endif /* DIA_VRTEPLUGINDEM_H_ */
