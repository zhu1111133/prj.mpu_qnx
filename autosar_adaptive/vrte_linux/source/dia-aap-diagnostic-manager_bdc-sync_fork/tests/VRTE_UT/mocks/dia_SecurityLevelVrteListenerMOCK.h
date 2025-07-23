/*
 * dia_ISecurityLevelVrteListenerMOCK.h
 *
 *  Created on: 10.04.2019
 *      Author: FEB6SI
 */

#ifndef TEST_VRTE_UT_MOCKS_DIA_SECURITYLEVELVRTELISTENERMOCK_H_
#define TEST_VRTE_UT_MOCKS_DIA_SECURITYLEVELVRTELISTENERMOCK_H_

#include "gmock/gmock.h"
#include <vector>
#include <dia_ISecurityLevelVrteListener.h>

namespace dia{

class SecurityLevelVrteListenerMock : public ISecurityLevelVrteListener
{
public:
//	MOCK_METHOD1(onSeed, void ( const std::vector<uint8_t>& seedData ));
//	MOCK_METHOD1(onKeyValidationResult, void ( tDiaResult retCode ));
	void onSeed ( const std::vector<uint8_t>& ) {};
	void onKeyValidationResult ( tDiaResult ) {};
};
}

#endif /* TEST_VRTE_UT_MOCKS_DIA_SECURITYLEVELVRTELISTENERMOCK_H_ */
