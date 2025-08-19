##########################
Detailed Design for Config
##########################

The following chapters describe the design of the flatbuffers based configuration of a COM user/client in terms of stored configuration data and reading it.


Stored data
***********

Based on requirements like :need:`SWS_CM_EXT_10384_1` and :need:`SWS_CM_EXT_10385_1` it is required that certain configuration data can be changed without the need for re-compilation of the user application.
Therefore the following data is stored within a flatbuffer .bin file for each process:

- someipDeployments
- ipcDeployments
- providedSomeipInstances
- providedIpcInstances
- requiredSomeipInstances
- requiredIpcInstances
- fieldSomeipNotifiers
- fieldIpcNotifiers
- fieldSomeipMethods
- fieldIpcMethods
- e2eProfileConfigs
- iSignalTriggerings
- iSignals
- iSignalGroups
- iSignalIPdus
- iSignalIPduMappings
- instanceSpecifiers


Reading the config data
***********************

The flatbuffer is read upon construction of the ClientFlatConfig singleton class. 
That means that the .bin file is read when ClientFlatConfig is referenced for the first time via GetInstance().

On the Proxy side this is done in the following function calls:
    - FindService(...)
    - StartFindService(...)
    - ResolveInstanceIDs(...)

On the Skeleton side this is done during construction of the Skeleton for a service instance with SOMEIP or explicit IPC deployment.

.. doxygenclass:: com::config::ClientFlatConfig
   :project: VRTE
   :members:


Service and Service Component definitions
*****************************************

Explicit IPC and SOMEIP
-----------------------

For Explicit IPC and SOMEIP, the Service and Service Component definitions from the generated flatbuffer C++ files are used.

For example for explicit IPC:

.. code-block:: cpp

   using Event  = COMCLIENTFlatBuffer::IpcEvent;
   using Method = COMCLIENTFlatBuffer::IpcMethod;
   using Field  = COMCLIENTFlatBuffer::IpcField;

   using ProvidedServiceInstance = COMCLIENTFlatBuffer::ProvidedIpcInstance;
   using RequiredServiceInstance = COMCLIENTFlatBuffer::RequiredIpcInstance;


Implicit IPC Service
--------------------

To match the flatbuffer APIs also for the Service and Service Component definitions for the implicit IPC, where there is no deployment, 
the following structs were defined.

.. doxygenstruct:: com::config::implicit::Event
   :project: VRTE
   :members:

.. doxygenstruct:: com::config::implicit::Method
   :project: VRTE
   :members:

.. doxygenstruct:: com::config::implicit::Field
   :project: VRTE
   :members:

.. doxygenstruct:: com::config::implicit::Deployment
   :project: VRTE
   :members:

.. doxygenstruct:: com::config::implicit::ProvidedServiceInstance
   :project: VRTE
   :members:

.. doxygenstruct:: com::config::implicit::RequiredServiceInstance
   :project: VRTE
   :members:


Common Elements for all deployments
-----------------------------------

.. doxygenstruct:: com::config::VersionedServiceId
   :project: VRTE
   :members:

.. doxygenstruct:: com::config::VersionedInstanceId
   :project: VRTE
   :members:

.. doxygenstruct:: com::config::RequiredVersionedInstanceId
   :project: VRTE
   :members:

.. doxygenstruct:: com::config::DeploymentContext
   :project: VRTE
   :members:
