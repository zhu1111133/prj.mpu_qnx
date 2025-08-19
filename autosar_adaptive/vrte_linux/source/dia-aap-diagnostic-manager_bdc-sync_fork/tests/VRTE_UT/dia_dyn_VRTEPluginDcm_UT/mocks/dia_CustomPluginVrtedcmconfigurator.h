/*!
 * \file    dia_CustomPluginVrtedcmconfigurator.h
 *
 * \brief   Fake implementation of dia_CustomPluginVrtedcmconfigurator
 *
 * \details    mock
 *
 * \copyright  (c) 2020 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef DIA_CUSTOMPLUGIN_VRTEDCMCONFIGURATOR_H_INCLUDED
#define DIA_CUSTOMPLUGIN_VRTEDCMCONFIGURATOR_H_INCLUDED

#include <dia_core.h>
#include <dia_Plugin.h>

namespace dia {

namespace vrtedcmconfigurator {

class CustomPluginVrtedcmconfigurator
   : public ukernel::Plugin
{
public:
   CustomPluginVrtedcmconfigurator()
      : Plugin( "CustomPluginVrtedcmconfigurator" )
   {
   };
   ~CustomPluginVrtedcmconfigurator() override
   {
   };

   tDiaResult setup override ( ) { return DIA_SUCCESS; }
   tDiaResult setupPlugin override ( ) { return DIA_SUCCESS; }
   tDiaResult shutdown override ( ) { return DIA_SUCCESS; }
   tDiaResult shutdownPlugin override ( ) { return DIA_SUCCESS; }

   tDiaResult install override ( ) { return DIA_SUCCESS; }
   tDiaResult installPlugin override ( ) { return DIA_SUCCESS; }
   tDiaResult deinstall override ( ) { return DIA_SUCCESS; }
   tDiaResult deinstallPlugin override ( ) { return DIA_SUCCESS; }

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

private:
   tDiaResult addProxyHandlersToFactory()
   {
      return DIA_SUCCESS;
   }
};

} // end namespace vrtedcmconfigurator

} // end namespace dia

#endif // DIA_CUSTOMPLUGIN_VRTEDCMCONFIGURATOR_H_INCLUDED
