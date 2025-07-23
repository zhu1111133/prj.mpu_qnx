###########################
Detailed Design for ARA_COM
###########################

.. _INSTANCE_IDENTIFIER_DESIGN:

Instance Identifier
**********************

Users can create instance identifiers locally and use them for ``FindService`` calls on proxy side and construction on skeleton side. It is recommended to use InstanceSpecifiers instead of Instance Identifiers because it allows configuration without recompilation.

The format of the InstanceIdentifier must have the following format: ara::com::InstanceIdentifier("<deployment type>:<instance id>:<service id>")

- <deployment type> should be one of the following strings: "implicit", "ipc" or "someip". This parameter is optional. If its not mentioned then "implicit" will be used by default.

- <instance id> must be a valid uint16 number in case of "someip" and "ipc", a valid uint32 number in case of "implicit", or strings "any" or "all" can be used. This is a mandatory parameter.

- <service id> should be a valid uint16 number (it cannot be 0 because its reserved). This is optional parameter. If its not provided, then any found service will be used.


Examples of valid InstanceIdentifier:

- ara::com::InstanceIdentifier("someip:1234:11") -> creates a InstanceIdentifier with instance id 1234 and service id 11 that will be used with SOMEIP binding.

- ara::com::InstanceIdentifier("someip:any:11") -> creates a InstanceIdentifier with instance id 0xFFFFFFFF and service id 11 that will be used with SOMEIP binding.

- ara::com::InstanceIdentifier("ipc:1234:99") -> creates a InstanceIdentifier with instance id 1234 and service id 99 that will be used with IPC binding.

The <deployment type> and <instance id> strings are case insensitive. ara::com::InstanceIdentifier("someip:1234") is the same as ara::com::InstanceIdentifier("SOMEIP:1234"), and ara::com::InstanceIdentifier("someip:any:111") is the same as ara::com::InstanceIdentifier("SOMEIP:ANY:111") 

The difference between the implicit and ipc deployment is based on how the arxmls are configured. If the arxml files contain only the ServiceInterface configured, then ara::com::InstanceIdentifier("implicit:1234") should be used. If the arxml files have configured UserDefined elements (eg: UserDefinedProvidedInstance, UserDefinedRequiredInstance, UserDefinedDeployment ...), then ara::com::InstanceIdentifier("ipc:1234") should be used used.

InstanceIdentifiers with words is no longer allowed(eg: ara::com::InstanceIdentifier("myIdentifier"))

The optional <service id> is needed in case the same process has configured multiple Provided/Required Instances that have the same instance IDs and the same ServiceInterface, but with different service ID. This will help distinguish which Provided/Required Instance configuration shall be used.

The InstanceIdentifier also provides operator== and operator<. The order of operator< is as follows:

- First, the <deployment type> is compared. implicit < ipc < someip.

- Second, if the <deployment type> is the same, the <service id> is compared. If a InstanceIdentifier is created without a <service id>, then default 0 is used.

- Third, if the <service id> is the same, the <instance id> is compared.

.. warning:: 
   The backward compatible InstanceIdentifier format is deprecated and shall not be used anymore.

   For backward compatibility, the InstanceIdentifier can be created without specifying the <service id>. The format is then ara::com::InstanceIdentifier("<deployment type>:<instance id>").
   Examples for valid backward compatible InstanceIdentifier:

   - ara::com::InstanceIdentifier("someip:1234") -> creates a InstanceIdentifier with instance id 1234 that will be used with SOMEIP binding.

   - ara::com::InstanceIdentifier("someip:any") -> creates a InstanceIdentifier with instance id 0xFFFFFFFF that will be used with SOMEIP binding.

   - ara::com::InstanceIdentifier("ipc:1234") -> creates a InstanceIdentifier with instance id 1234 that will be used with IPC binding.

   - ara::com::InstanceIdentifier("ipc:any") -> creates a InstanceIdentifier with instance id 0xFFFFFFFF that will be used with IPC binding.

   - ara::com::InstanceIdentifier("1234") is the same as ara::com::InstanceIdentifier("implicit:1234").

   - ara::com::InstanceIdentifier("implicit:1234") -> creates a InstanceIdentifier with value 1234 that will be used with IPC. Note: service id for "implicit" is ignored, this is because there is no deployment information configured in arxmls for this type.


Examples of operator comparison:

- ara::com::InstanceIdentifier("someip:1234") == ara::com::InstanceIdentifier("SOMEIP:1234") -> will return TRUE
   
- ara::com::InstanceIdentifier("someip:1234") == ara::com::InstanceIdentifier("someip:1234:11") -> will return FALSE

- ara::com::InstanceIdentifier("ipc:1234") == ara::com::InstanceIdentifier("someip:1234") -> will return FALSE

- ara::com::InstanceIdentifier("someip:1234") < ara::com::InstanceIdentifier("someip:1234") -> will return FALSE

- ara::com::InstanceIdentifier("someip:1234:11") < ara::com::InstanceIdentifier("someip:1234") -> will return FALSE. This is because the default service id in the second InstanceIdentifier is set to 0

- ara::com::InstanceIdentifier("someip:1234") < ara::com::InstanceIdentifier("someip:1234:11") -> will return TRUE. This is because the default service id in the first InstanceIdentifier is set to 0

- ara::com::InstanceIdentifier("ipc:1234") < ara::com::InstanceIdentifier("someip:1234") -> will return TRUE, because ipc < someip


Be careful when comparing created InstanceIdentifiers with the ones provided by COM. For example:

.. code-block:: cpp

   ara::com::InstanceIdentifier instance1("someip:1234");
   ara::com::InstanceIdentifier instance2("someip:1235")
   ServiceHandleContainer<::com::ServiceHandle> serviceHandles;

   auto serviceHandles1 = proxyType::FindService(instance1);
   serviceHandles.insert(serviceHandles.end(), serviceHandles1.begin(), serviceHandles1.end());
   auto serviceHandles2 = proxyType::FindService(instance2);
   serviceHandles.insert(serviceHandles.end(), serviceHandles2.begin(), serviceHandles2.end());

   for(auto& serviceHandle : serviceHandles) {
      if(serviceHandle.GetInstanceId() == instance1)
      {
         // create proxy ...
      }
   }

In the above example, the if condition will never be true. This is because the InstanceIdentifier created by user has the default service Id set to 0 while the InstanceIdentifier provided by COM has service Id set to an existing Service(eg: 11). To avoid this comparison mistake, the InstanceIdentifier created by user must also include the <service id>, or the comparison must be done like this(to compare only the instance id's):

.. code-block:: cpp

   for(auto& serviceHandle : serviceHandles) {
      if(serviceHandle.GetInstanceId().getInstanceId() == instance1.getInstanceId())
      {
         // create proxy ...
      }
   }
   

For further details, see the doxygen documentation.

.. doxygennamespace:: ara::com
   :project: VRTE
