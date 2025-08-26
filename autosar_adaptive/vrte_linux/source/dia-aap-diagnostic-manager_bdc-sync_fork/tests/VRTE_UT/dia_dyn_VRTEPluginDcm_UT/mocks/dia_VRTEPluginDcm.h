/*!
 * \file    dia_VRTEPluginDcm.h
 *
 * \class   VrtePluginDcm
 *
 * \brief  VRTE DCM plugin
 *
 * \ingroup  dia_vrteplugin_dcm
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */


#ifndef DIA_VRTEPLUGINDCM_H_
#define DIA_VRTEPLUGINDCM_H_

#include <dia_core.h>
#include <dia_Plugin.h>
#include <map>
#include <vector>

namespace dia {

class VrtePluginDcm
   : public ukernel::Plugin
{
public:
   VrtePluginDcm()
      : ukernel::Plugin( "VRTE" )
   {
   }

   ~VrtePluginDcm() override
   {
   }

   tDiaResult setup() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult setupPlugin() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult shutdown() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult shutdownPlugin() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult install() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult installPlugin() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult deinstall() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult deinstallPlugin() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult activate() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult activatePlugin() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult deactivate() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult deactivatePlugin() override
   {
      return DIA_SUCCESS;
   }
};

}/* namespace dia */

#endif /* DIA_VRTEPLUGINDCM_H_ */
