/*
 * ServiceCreatorMock.h
 *
 *  Created on: 08.26.2020
 *      Author: HSB3KOR
 */
#ifndef __INCLUDED_SERVICE_CREATOR_MOCK__
#define __INCLUDED_SERVICE_CREATOR_MOCK__

#include "dia_ConfigurationManager.h"
#include <dia/vrteplugin/rbdiag/udsservices/ServiceCreator.h>
#include "gmock/gmock.h"

namespace dia {
namespace vrteplugin {
namespace rbdiag {
namespace udsservices {

class ServiceCreatorMock{
public :
    static ServiceCreatorMock *ServiceCreatorMock_ptr;
    ServiceCreatorMock(){ServiceCreatorMock_ptr = this;}
    ~ServiceCreatorMock(){ServiceCreatorMock_ptr = nullptr;}
    MOCK_METHOD0(activateServices , dia::tDiaResult());
    MOCK_METHOD0(deactivateServices ,dia::tDiaResult());
    MOCK_METHOD2(createServices,dia::tDiaResult(const ukernel::ConfigurationManager&, AbstractUdsServiceFactory&));
};

} // namespace udsservices
} // namespace rbdiag
} // namespace vrteplugin
} // namespace dia

#endif // include protection
