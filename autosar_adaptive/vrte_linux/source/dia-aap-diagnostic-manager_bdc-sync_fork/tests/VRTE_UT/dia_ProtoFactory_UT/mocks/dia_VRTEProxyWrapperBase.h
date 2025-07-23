//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================


#ifndef LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTEPLUGIN_DCM_PROXY_WRAPPERS_DIA_VRTEPROXYWRAPPERBASE_H_
#define LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTEPLUGIN_DCM_PROXY_WRAPPERS_DIA_VRTEPROXYWRAPPERBASE_H_

#include <dia_core.h>
#include <impl_type_udsnegativeresponsecode.h>
#include <cstring>
#include <vector>
#include <ara/com/types.h>
#include "gmock/gmock.h"


namespace dia {

	//@brief: This enumeration defines the method ids for all the possible required service interfaces
	enum class MethodId: uint8_t
	{
        enRead = 0x01,
        enWrite = 0x02,
        enGetSeed = 0x03,
        enCompareKey = 0x04,
        enHandleMessage = 0x05,
        enRoutineControlStart = 0x06,
        enRoutineControlStop = 0x07,
        enRoutineControlReqResults = 0x08,
        enCommCtrl = 0x09,
        enRequestRestart = 0x0A,
        enManufacturerSupplierValidationValidate = 0x0B,
        enManufacturerSupplierValidationConfirmation = 0x0C,
	};

	class dia_VRTEProxyWrapperBase
	{
	public:
		dia_VRTEProxyWrapperBase(ara::com::InstanceIdentifier){};
		dia_VRTEProxyWrapperBase(){};
		~dia_VRTEProxyWrapperBase(){};
		MOCK_METHOD0(SubscribeService, void ( void ));
		MOCK_METHOD0(getSubscriptonStatus, bool ( void ));
		tDiaResult processDiagRequest (const MethodId, std::vector<uint8_t>& data){
			data.push_back(1);
			return processDiagRequestResult();
		}
		MOCK_METHOD0(processDiagRequestResult, tDiaResult ( void ));
	};

} //namespace dia

#endif /* LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTEPLUGIN_DCM_PROXY_WRAPPERS_DIA_VRTEPROXYWRAPPERBASE_H_ */
