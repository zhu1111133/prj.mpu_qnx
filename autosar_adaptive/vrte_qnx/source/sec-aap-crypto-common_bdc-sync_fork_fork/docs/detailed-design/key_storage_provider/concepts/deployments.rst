..
    ==================================================================================
    C O P Y R I G H T
    ----------------------------------------------------------------------------------
    © 2023 ETAS GmbH
    
    The reproduction, distribution and utilization of this file as
    well as the communication of its contents to others without express
    authorization is prohibited. Offenders will be held liable for the
    payment of damages. All rights reserved in the event of the grant
    of a patent, utility model or design.


Key Deployments
^^^^^^^^^^^^^^^

In order to support different types of  key objects under KSP, various deployment styles are defined.
It is primarily divided into two cataegories:

  * Persistent Deployments, implemented as either KeyDeploymentType::FILESYSTEM or KeyDeploymentType::HARDWARE
  * Runtime Deployments, implemented as either KeyDeploymentType::MEMORY or KeyDeploymentType::RT_HARDWARE

All keyslots and volatile container are associated with a deployment. Any operation involving key handling is then handled by the respective deployment handlers.
The class DeploymentManager returns the correct deployment handlers according to the configured deployment type.

**Persistent Deployments**

Persistent deployment is associated with keyslots which differentiate the persistent key handling behaviour of the keyslots.
The implemetation realises the 'IPersistantKeyManager' interface. The interface consist of the key slot handling functions UpdateKeySlot, ImportKey, CopyToKeySlot, ExportKey etc.
The following Persistent Deployment handlers are supported:

* **FileSystemKeyStoreManager** 
  
  * DeploymentType is FILESYSTEM when crypto configuration is ecucfg
  * Handles key data stored in the file system
  * Used when keyslot is configured with deploymentType value as "SWKeyFile" in the configuration
  * It is also the DEFAULT deployment for persistent storage handling.

  .. uml:: ../class_diagrams/ClassFileSystemKeyStoreManager.plantuml
  ..   :scale: 100 %
  
* **KeyStoreManager**

  * DeploymentType is FILESYSTEM when crypto configuration is seccfg
  * For Denso use-cases used only when crypto daemon in running with seccfg configuration
  * Instead of FileSystemKeyStoreManager, SecCfg KeyStoreManager instance is handling the key data.
  * Considered as the DEFAULT persistent keyhandler when seccfg configuration is selected

* **HardwareKeyStoreManager** 

  * DeploymentType is HARDWARE
  * Handles the key data stored in the Hardware like HSMs
  * Used when keyslot is configured with deploymentType value as "HWKeyFile" in the configuration
  * The deployment handler requires the PersistentKeystorage implementation to be implemented by the respective crypto provider

  .. uml:: ../class_diagrams/ClassHardwareKeyStoreManager.plantuml
  ..   :scale: 100 %
  
**Runtime Deployments**

Runtime deployment is associated with the RuntimeKeyContainer. RuntimeKeyContainer manages all the runtime objects and its respective key handling is done by the corresponding runtime handler.
Runtime deployments are not always selected by the configuration. In case of keydata loaded into the RuntimeKeyContainer from a keyslot, the runtime deployments is decided based on the deployment type of the keyslot.
In case of a volatile container, there exist no configuration for the deployment and its deployment type is decided by the crypto provider implementation which creates the volatile container. So a runtime deployment may be identified with the same persistent deployment type names, but it can also be identified by a runtime only deployment which is used for handling the functionality of ephemeral keys. 
The implementation realises the 'IRuntimeObject' interface. 
The interface consist of various runtime data handling functions like AllocateRuntimeHandle, GetCapacityOfRuntimeHandle, ClearRuntimeHandle, DuplicateRuntimeHandle etc.
The following runtime deplyoment handlers are available:

* **HeapRuntimeObject**

  * DeploymentType is FILESYSTEM/DEFAULT
  * Handles the keydata stored in Heap memory
  * It is the default runtime object handler and is used as runtime handler when the deployment is of type FILESYSTEM
  * The volatile container can also use HeapRuntimeObject when the key needs to be stored in heap only

  .. uml:: ../class_diagrams/ClassHeapRuntimeObject.plantuml
  ..   :scale: 100 %
  
* **HardwareRuntimeObject**

  * DeploymentType is HARDWARE
  * Handles the runtime data of the keyslot with hardware deployment
  * It is similar to HeapRuntimeObject except when exporting data form the container
  * It routes the export API to the underlying PersistentKeystorage implementation by the provider
  
  .. uml:: ../class_diagrams/ClassHardwareRuntimeObject.plantuml
  ..   :scale: 100 %
  
* **HardwareEphemeralObject**

  * DeploymentType is RT_HARDWARE
  * Handles the hardware ephemeral keys where the key data is stored inside hardware
  * It uses the EphemeralKeyStorage implementation of the provider
  * It routes all the key handling related calls to the EphemeralKeyStorage interface implemented by the respective provider implementation
  
  .. uml:: ../class_diagrams/ClassHardwareEphemeralObject.plantuml
  ..   :scale: 100 %
  
  The HardwareEphemeralObject uses the HardwareEphemeralObjectManager class to arbitrate the access to the EphemeralKeyStorage implementation of the crypto provider.
  HardwareEphemeralObjectManager maintains a reference count for each ephemeral object, which is the total number of HardwareEphemeralObject referencing the hardware ephemeral key.
  When the reference is decremented to zero, the corresponding ephemeral key is deleted from the hardware provider.

**DeploymentManager**
  
  * Selects the correct persistent key handler and runtime key handler with the help of the DeploymentConfig class
  * Selection of handler is based on the deployment type
  * The class determines the compatibility between the key handlers based on the ContainerProps which contains Deployment Type, Target Provider and Encoding Format
  * DeploymentConfig class instantiates the supported deployment handlers and determines potential compatibility between deployments

  .. uml:: ../class_diagrams/ClassDeploymentManagerandConfig.plantuml
  ..   :scale: 100 %
  
  **Deployment Compatibility**

  Below table shows the potential compatibility between deployments:

  .. list-table::
   :header-rows: 1
   :widths: 5 5 5 5 5 5 5
   :stub-columns: 1

   *  -  DeploymentType To
      -  TargetProvider To
      -  Format To
      -  DeploymentType From
      -  TargetProvider From
      -  Format From
      -  Compatibility
   *  -  FILESYSTEM
      -  DON'T CARE
      -  DON'T CARE
      -  DON'T CARE
      -  DON'T CARE
      -  DER/PEM/RAW
      -  YES
   *  -  FILESYSTEM
      -  PROVIDER-X
      -  DON'T CARE
      -  DON'T CARE
      -  PROVIDER-Y
      -  CUSTOM
      -  NO
   *  -  FILESYSTEM
      -  PROVIDER-X
      -  DON'T CARE
      -  DEFAULT
      -  DON'T CARE
      -  CUSTOM
      -  NO
   *  -  FILESYSTEM
      -  PROVIDER-X
      -  DON'T CARE
      -  FILESYSTEM
      -  PROVIDER-X
      -  CUSTOM
      -  YES
   *  -  FILESYSTEM
      -  PROVIDER-X
      -  UNDEFINED
      -  FILESYSTEM/DEFAULT
      -  PROVIDER-X
      -  UNDEFINED
      -  YES
   *  -  DEFAULT
      -  DON'T CARE
      -  DON'T CARE
      -  DON'T CARE
      -  DON'T CARE
      -  DER/PEM/RAW
      -  YES
   *  -  DEFAULT
      -  PROVIDER-X
      -  DON'T CARE
      -  DON'T CARE
      -  PROVIDER-Y
      -  CUSTOM
      -  NO
   *  -  DEFAULT
      -  PROVIDER-X
      -  DON'T CARE
      -  DEFAULT
      -  DON'T CARE
      -  CUSTOM
      -  NO
   *  -  DEFAULT
      -  PROVIDER-X
      -  DON'T CARE
      -  FILESYSTEM
      -  PROVIDER-X
      -  CUSTOM
      -  YES
   *  -  DEFAULT
      -  PROVIDER-X
      -  UNDEFINED
      -  FILESYSTEM/DEFAULT
      -  PROVIDER-X
      -  UNDEFINED
      -  YES
   *  -  HARDWARE
      -  DON'T CARE
      -  DON'T CARE
      -  DON'T CARE
      -  DON'T CARE
      -  DER/PEM/RAW
      -  YES
   *  -  HARDWARE
      -  PROVIDER-X
      -  DON'T CARE
      -  DON'T CARE
      -  PROVIDER-Y
      -  CUSTOM
      -  NO
   *  -  HARDWARE
      -  PROVIDER-X
      -  DON'T CARE
      -  RT_HARDWARE
      -  DON'T CARE
      -  CUSTOM
      -  NO
   *  -  HARDWARE
      -  PROVIDER-X
      -  DON'T CARE
      -  HARDWARE
      -  PROVIDER-X
      -  CUSTOM
      -  YES
   *  -  HARDWARE
      -  PROVIDER-X
      -  UNDEFINED
      -  HARDWARE
      -  PROVIDER-X
      -  UNDEFINED
      -  YES
   *  -  RT_HARDWARE
      -  DON'T CARE
      -  DON'T CARE
      -  DON'T CARE
      -  DON'T CARE
      -  DER/PEM/RAW
      -  YES
   *  -  RT_HARDWARE
      -  PROVIDER-X
      -  DON'T CARE
      -  DON'T CARE
      -  PROVIDER-Y
      -  CUSTOM
      -  NO
   *  -  RT_HARDWARE
      -  PROVIDER-X
      -  DON'T CARE
      -  HARDWARE
      -  DON'T CARE
      -  CUSTOM
      -  NO
   *  -  RT_HARDWARE
      -  PROVIDER-X
      -  DON'T CARE
      -  RT_HARDWARE
      -  PROVIDER-X
      -  CUSTOM
      -  YES
   *  -  RT_HARDWARE
      -  PROVIDER-X
      -  UNDEFINED
      -  RT_HARDWARE
      -  PROVIDER-X
      -  UNDEFINED
      -  YES


The compatibility check is also there within the respective deployment handlers.
The final compatibility check is subject to the provider implementation and may fail even for assignments testing as compatible in above matrix.
