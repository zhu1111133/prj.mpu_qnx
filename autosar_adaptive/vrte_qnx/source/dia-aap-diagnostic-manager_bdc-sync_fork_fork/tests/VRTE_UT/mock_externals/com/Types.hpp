#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_COM_TYPES_HPP_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_COM_TYPES_HPP_INCLUDED

#include <ara/com/types.h>

namespace com {

class ServiceHandle
   : public ara::com::InstanceIdentifier
{
public:
   /** @brief Constructor with an id, minor version and a deployment type. */
   ServiceHandle( ara::com::DeploymentType deploymentType, uint32_t instanceId, uint16_t serviceId, uint32_t minorVersion )
      : ara::com::InstanceIdentifier( instanceId, serviceId, deploymentType ),
        minorVersion_( minorVersion )
   {
   }

   // Backward compatibility with SimpleProxyMock
   ServiceHandle( const ara::com::InstanceIdentifier& f_instance )
      : ara::com::InstanceIdentifier( f_instance ),
        minorVersion_()
   {
   }

   /**
    * @brief Get the underlying InstanceId.
    *
    * @todo
    * Check relationship between ServiceHandle and InstanceIdentifier.
    * Having to return a const reference means we have to store the instance id, but
    * it's not that useful.
    */
   const ara::com::InstanceIdentifier& GetInstanceId() const
   {
      return *this;
   }

private:
   /** @brief The minor version of the service instance. */
   uint32_t minorVersion_;
};

}

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_COM_TYPES_HPP_INCLUDED
