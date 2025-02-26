/*!
 * \file    dia_EcuResetManager.h
 *
 * \class   EcuResetManager
 *
 * \brief   Fake EcuResetManager class for testing purposes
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

#ifndef TESTS_VRTE_UT_DIA_VRTEPLUGINDCM_UT_MOCKS_DIA_ECURESETMANAGER_H_
#define TESTS_VRTE_UT_DIA_VRTEPLUGINDCM_UT_MOCKS_DIA_ECURESETMANAGER_H_

#include <dia_core.h>

namespace dia{

namespace ecureset{

typedef uint8_t ResetType;

class EcuResetStrategy;

class EcuResetManager{
public:
	EcuResetManager(){};
	~EcuResetManager(){};
	tDiaResult addEcuResetStrategy (std::shared_ptr<EcuResetStrategy>){return DIA_SUCCESS;}
	tDiaResult removeEcuResetStrategy (const dia::UID /*uid*/){return DIA_SUCCESS;}
	tDiaResult queryEcuResetStrategy (const dia::UID /*uid*/, std::shared_ptr<EcuResetStrategy>& ){return DIA_SUCCESS;}
	tDiaResult queryEcuResetStrategyByResetType (const ResetType /*typeOfReset*/, std::shared_ptr<EcuResetStrategy>& ){return DIA_SUCCESS;}

	static EcuResetManager* getInstance ( void ){
	DIA_TR_INF("Calling getInstanceOfEcuResetManager from MOCK");
		if(ecuResetMng == nullptr){
			ecuResetMng = new EcuResetManager();
		}
		return ecuResetMng;
	}
protected:
	static EcuResetManager* ecuResetMng;
};

extern EcuResetManager* getInstanceOfEcuResetManager ( void );

}
}


#endif /* TESTS_VRTE_UT_DIA_VRTEPLUGINDCM_UT_MOCKS_DIA_ECURESETMANAGER_H_ */
