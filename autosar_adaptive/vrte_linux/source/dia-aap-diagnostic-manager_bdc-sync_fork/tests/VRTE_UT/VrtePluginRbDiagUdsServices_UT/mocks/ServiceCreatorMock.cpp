/*
 * ServiceCreatorMock.cpp
 *
 *  Created on: 08.26.2020
 *      Author: HSB3KOR
 */
#include "ServiceCreatorMock.h"

#include "dia_ConfigurationManager.h"
#include <dia/vrteplugin/rbdiag/udsservices/AraComUdsServiceFactory.h>
#include "gmock/gmock.h"

namespace dia {
namespace vrteplugin {
namespace rbdiag {
namespace udsservices {

ServiceCreatorMock *ServiceCreatorMock::ServiceCreatorMock_ptr = nullptr;
ServiceCreator::~ServiceCreator() {
}

dia::tDiaResult ServiceCreator::createServices(const ukernel::ConfigurationManager&, AbstractUdsServiceFactory&)
{
    const auto configuration_manager = ukernel::getInstanceOfConfigurationManager();
    AraComUdsServiceFactory service_factory;
    return ServiceCreatorMock::ServiceCreatorMock_ptr->createServices(*configuration_manager, service_factory);
}

dia::tDiaResult ServiceCreator::activateServices()
{
    return ServiceCreatorMock::ServiceCreatorMock_ptr->activateServices() ;
}

dia::tDiaResult ServiceCreator::deactivateServices()
{
    return ServiceCreatorMock::ServiceCreatorMock_ptr->deactivateServices() ;
}

} // namespace udsservices
} // namespace rbdiag
} // namespace vrteplugin
} // namespace dia
