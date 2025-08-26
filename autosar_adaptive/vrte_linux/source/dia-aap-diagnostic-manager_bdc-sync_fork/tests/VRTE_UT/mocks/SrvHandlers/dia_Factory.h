/*!
 * \file    dia_Factory.h
 *
 * \class   Factory
 *
 * \brief  	Fake Class for Factory Class
 *
 * \ingroup  mock
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef DIA_FACTORY_MOCK_H_
#define DIA_FACTORY_MOCK_H_

#include <dia_core.h>
#include <map>
#include "gmock/gmock.h"

#define  DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT                                ((tU8) 0x22)

namespace dia {
namespace ukernel {

class Factory {
public:
    Factory() {}

    uint8_t makeNRC(tDiaResult retCode) { return (uint8_t) retCode; }

    virtual ~Factory() {};

    static std::shared_ptr<Factory> getInstance(){
        if (!mpInstance){
            mpInstance = std::make_shared<Factory>();
        }
        return mpInstance;

    }
    static void deleteInstance(void) { mpInstance.reset(); }

	static std::shared_ptr<Factory> mpInstance;
};

}
}


#endif /* DIA_FACTORY_MOCK_H_ */
