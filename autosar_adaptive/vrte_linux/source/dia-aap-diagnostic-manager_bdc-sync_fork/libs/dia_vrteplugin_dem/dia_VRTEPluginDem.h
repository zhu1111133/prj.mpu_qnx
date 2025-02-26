//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef DIA_VRTEPLUGINDEM_H_
#define DIA_VRTEPLUGINDEM_H_

#include <dia_core.h>
#include <dia_Plugin.h>
#include <dia_IDemEventMemoryPersistenceModule.h>

namespace dia {

//! VRTE Plugin Wrapper for DEM
//!
class VrtePluginDem
   : public ukernel::Plugin
{
public:
   VrtePluginDem();

   ~VrtePluginDem() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;

protected:
   tDiaResult factoryMethodInstall( UID f_uid ) override;
};

} // namespace dia

#endif /* DIA_VRTEPLUGINDEM_H_ */
