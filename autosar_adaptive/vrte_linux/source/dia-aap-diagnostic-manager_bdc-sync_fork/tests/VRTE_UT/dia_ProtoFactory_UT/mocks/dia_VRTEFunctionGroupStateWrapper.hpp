/*!
 * \file    dia_VRTEFunctionGroupStateWrapper.hpp
 *
 * \class   dia_VRTEFunctionGroupStateWrapper
 *
 * \brief  This is the wrapper class for the FunctionGroupStateWrapper Interface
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

#ifndef LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTEPLUGIN_DCM_PROXY_WRAPPERS_DIA_VRTEFUNCTIONGROUPSTATE_HPP_
#define LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTEPLUGIN_DCM_PROXY_WRAPPERS_DIA_VRTEFUNCTIONGROUPSTATE_HPP_
#include <dia_VRTEProxyWrapperBase.h>
namespace dia{

template <class _TProxy>
class dia_VRTEFunctionGroupStateWrapper : public dia_VRTEProxyWrapperBase {

public:
    _TProxy obj;
    dia_VRTEFunctionGroupStateWrapper(ara::com::InstanceIdentifier instanceId){};

};
}



#endif /* LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTEFUNCTIONGROUPSTATE_HPP_ */
