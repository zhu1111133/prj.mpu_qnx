#include "MySkeleton.hpp"
#include "MyFactory.hpp"
/**********************************************************************************
 * 
 * GENERATED CODE (service-specific)
 * 
 ***********************************************************************************/
class MyFactory;

MySkeleton::MySkeleton(uint32_t _instanceId)
    : instanceId(_instanceId)
{
    MyFactory::createBindingFor(*this);
}