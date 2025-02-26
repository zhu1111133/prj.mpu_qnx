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
#include <dia_TesterPresentListener.h>
namespace dia {

class VrtePluginDcm
   : public ukernel::Plugin
{
public:
   VrtePluginDcm();

   ~VrtePluginDcm() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;

protected:
   dia::TesterPresentListener mObjTesterPresentListener;
   tDiaResult factoryMethodInstall( UID f_uid ) override;
   tDiaResult factoryMethodDeinstall( UID f_uid ) override;
};

}/* namespace dia */

#endif /* DIA_VRTEPLUGINDCM_H_ */
