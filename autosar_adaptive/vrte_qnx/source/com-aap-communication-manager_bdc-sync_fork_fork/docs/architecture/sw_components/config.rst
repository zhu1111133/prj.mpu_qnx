######
config
######

.. sw_comp:: config
    :id: SC_COM_CONFIG_CLIENT_FLATCFG
    :status: accepted
 
    Component used by COM Lib to retrieve information about configured services using Flatbuffers.

    Detailed Design: :doc:`../../detailed_design/config/detailed_design`.

****************
Design Decisions
****************

.. des_dec:: Flatbuffer usage for user lib configuration
    :id: DD_CONF_FLATBUFFER
    :status: accepted
    :relates_to: SC_COM_CONFIG_CLIENT_FLATCFG

    | In order to fulfill requirements like :need:`SWS_CM_EXT_10384_1` and :need:`SWS_CM_EXT_10385_1` it is necessary to change the deployment configuration without re-compilation.
    | Therefore instead of including the deployment information in the generated code of the user library, the configuration has to be stored externally in a serialized format and read during runtime.

    | Storage and reading of the deployment configuration data could be achieved in multiple ways and formats: 

        - JSON
        - Protocol Buffers
        - Flatbuffers
        - ...

    | There was a project-wide decision to use Flatbuffers for such configuration tasks.
    | `Flatbuffer Concept Conclusion <https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-EcuConfiguration/flatcfg-lib/latest/docs/architecture/concept.html#conclusion>`_


Requirement :need:`SWS_CM_EXT_00202` and `SWS_CM_EXT_00203` specify that a Special Data Element (called SD in the AUTOSAR meta model) shall be used from which the ServiceID and InstanceID shall be derived in an IPC Explicit Deployment.
Design Decision :need:`DD_COM_DERIVE_IPC_EXPLICIT_IDS` addresses this aspect.

.. des_dec:: UserDefined Elements to derive Service- and Instance-ID of an IPC Explicit Deployment.
    :id: DD_COM_DERIVE_IPC_EXPLICIT_IDS
    :status: accepted
    :relates_to: SC_COM_BINDING

    | **Question:**

    | How to obtain the ServiceID and the InstanceID in an IPC Explicit Deployment?

    | **Decision:**
    
    | Besides the SOMEIP deployment the AUTOSAR Standard defines a UserDefined- and a DDS-deployment currently. 
    | To realize the configurability for IPC communication the UserDefined deployment has to be used. The AUTOSAR standard defines for the UserDefined deployment type just the basic AUTOSAR schema elements. 
    | Those are for example the UserDefinedServiceInterfaceDeployment and the UserDefinedServiceInstance. And the basic components of these elements like events or method references. 
    | But no arxml schema elements to define the properties of such an element like the ServiceInstanceID for the UserDefinedServiceInstance, where the SOMEIP deployment provides such a arxml schema element. 
    | So the UserDefined deployment does not provide a direct way to define the ServiceID and the InstanceID which can be checked against some standardized AUTOSAR xml rules. 
    | Such that, COM has to define a way to derive the ServiceID and the InstanceID from the UserDefined deployment configuration.
    | The easiest and most intuitive concept is to align the extended schema with the SOMEIP deployment. Thus, just this way is discussed as a possible solution. 
    |
    | The design will look like following points below.
    | SD = Special Data Element specified by the AUTOSAR meta model, a SD is always a child node of a SDG = Special Data Group. Its also known as Admin Data. 
    
    1. The ServiceId is a SD (Special Data arxml element) of the UserDefinedServiceInterfaceDeployment
    2. The InstanceId is a SD of the ProvidedUserDefinedServiceInstance
    3. The RequiredServiceInstanceId is a SD of the RequiredUserDefinedServiceInstance
    4. The EventId is a SD of an Event Deployment element of the UserDefinedServiceInterfaceDeployment
    5. The MethodId is a SD of a Method Deployment element of the UserDefinedServiceInterfaceDeployment
    6. The EventId and MethodId of a Field Deployment element is a SD of a Field Deployment element of the UserDefinedServiceInterfaceDeployment
    7. The Mapping elements which are required by the AUTOSAR schema are required to ensure that the deployment is correctly generated. These are the ServiceInstanceToPortPrototypeMapping and the ServiceInstanceToMachineMapping.

    | With this design, the ServiceID and the InstanceID can be derived from the UserDefined deployment configuration and does not derive from what is already known by the customer. 
    | The place where to find which deployment information is equal to the SOMEIP deployment. 
    | Therewith also the split requirements and the configuration rules from SOMEIP are automatically supported by the configuration schema, like multiple Instances per UserDefinedServiceInterfaceDeployment.
    | As such, this design enables the extension of the COM feature set without basic changes in the configuration schema which would lead to a breaking change on customer side. 

    | **Rationale:**
    
    | With the design of aligning the UserDefined Service deployment with the SOMEIP deployment, COM supports the configuration of IPC configuration in a way, that the configuration is intuitive and easy to understand.
    | Additionally, the design enables the extension of the COM feature set without basic changes in the configuration schema which would lead to a breaking change on customer side.


Requirement :need:`SWS_CM_EXT_00204` and `SWS_CM_EXT_00205` specify that the ServiceID and InstanceID shall be derived from the application design in an IPC Implicit Deployment.
Design Decision :need:`DD_COM_DERIVE_IPC_IMPLICIT_IDS` addresses this aspect.

.. des_dec:: Generation of Service- and Instance-ID of an IPC Implicit Deployment.
    :id: DD_COM_DERIVE_IPC_IMPLICIT_IDS
    :status: accepted
    :relates_to: SC_COM_BINDING

    | **Question:**

    | The original question is, is it possible to provide a mechanism for our Users which is AUTOSAR compliant and does not require the configuration of an ipc deployment?
    | By analyzing this question, the question which has to be answered for COM is, can we generate the deployment configuration uniquely based on the application design?

    | **Decision:**
    
    | The AUTOSAR Application Design provides the following information:

    1. Adaptive Application Software Component Type
    2. A Port Prototype which is either a R-Port, a P-Port or a PR-Port
    3. The Service Interface which is referenced by the Port Prototype
    4. The Service Interface provides a Shortname, its Components and respective Shortname as well as the respective Datatype. 

    | Thus, is it possible to generate the ServiceId and InstanceId based on this information? It has to be ensured, that after a restart of the application or even a recompilation of the code without changing the configuration, the generated deployment does not change, see :need:`SWS_CM_EXT_00201`. 
    | Yes, but with a limitation for some design (there are more):
    
    - We can generate an Identifier based on the Shortname of the Service Interface.
    - We cannot prevent that a User designs two Applications with a P-Port of the same Service Interface. Its explicitly allowed by AUTOSAR, because a User can distinguish between the service based on the ServiceId + InstanceId tuple. If we use the design information to generate the ServiceId, we would have two equal ServiceIds for the same Service Interface.

    | So is there a way to further improve the granularity on which the generation can base? Therefore, we have to check the AUTOSAR APIs. The APIs allow the following entry points for a potential deployment generation:

    1. The skeleton creation requires an instanceSpecifier or instanceIdentifier.
    2. The proxy FindService() function requires an instanceSpecifier or InstanceIdentifier.
    
    | All other functions do not require information which can be used to generate a deployment. Also from the usage point of view, just the object creation point is interesting for the deployment generation, because afterwards it would be too late to ensure a stable and working service discovery.
    | So, is it possible to generate a unique but stable ServiceId, InstanceId and Service Component IDs based on this information?

    | Yes, because:
    
    - We can additionally use the InstanceIdentifier which is passed to the skeleton constructor and the proxy FindService() function. It gives the possibility to distinguish between different instances of the same Service Interface on ServiceId level.

    | In summary, we are able to provide a mechanism to generate the ipc deployment configuration based on the application design. It should be a combination of the hashed Service Interface Shortname and the InstanceIdentifier. That the InstanceIdentifier is unique for each implicitly generated instance of a Service Interface the application developer is responsible. 
    
    | In addition we have to ensure that we do not interfere with the UserDefined deployment configuration, because the UserDefined configuration has to be used in case of an Explicit IPC deployment.
    | Therefore we can use the explicitly forbidden InstanceId value zero (0). By setting the InstanceId to zero and not to any other value, we can ensure that the generated IPC configuration is not used in conflict with an explicit IPC deployment.

    | Disadvantages/Risks using the functionality:

    | There are several points which have to be addressed and handled by the User
    1. If the Service Interface Shortname changes, the ServiceId changes and also the other Applications have to be regenerated and recompiled. 
    2. If the InstanceIdentifier is not unique, the ServiceId is not unique and the Service Component IDs are not unique. This can lead to a Service Discovery issue.
    3. If point 1. or 2. happens, the User might observe that the Service Discovery is successful, but De-Serializers fail or even worse, the wrong De-Serializer is used. That might lead to undetected wrong data usage.

    | **Rationale:**
    
    | Providing an implicit IPC deployment enables a developer to prototype a configuration, generate the sources and start the application without the need to configure the deployment. This is a huge benefit for the developer, because he can focus on the application design and does not have to care about the deployment configuration.
    | Afterwards, the configuration can be added to the application to ensure a stable and reliable service discovery.
    | In conjunction with the Design Decision :need:`DD_COM_GEN_MAPPING_IDS`, also the Service Component IDs are stable. 
    | Thus, the generation of the implicit IPC deployment ServiceID based on the hashed Service Interface Shortname plus the InstanceIdentifier improves the developer journey of a COM User significantly.
    | But the User has to know what he/she does.

.. des_dec:: Passing the threadpool size to the SD Runtime
    :id: DD_COM_PASS_THREADPOOL_SIZE_TO_RUNTIME
    :status: accepted
    :relates_to: SC_COM_CONFIG_CLIENT_FLATCFG, SC_COM_ARA_COM

    | **Question:**

    | How to pass the threadpool size read from the configuration to the SD Runtime?

    | **Decision:**

    | The theadpool size should be passed to the SD Runtime before creating proxies and skeletons.
    | The threadpool size will be passed to the SD Runtime right after loading the configuration files. 

    | **Rationale:**

    | Loading of the configuration files is done upon construction of the ClientFlatConfig singleton class, so the Runtime will contain the threadpool size at the moment of creating the first proxy or skeleton.

**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_COM_CONFIG_CLIENT_FLATCFG" in satisfied_by
   :style: table
   :columns: id;content

*********
Tested by
*********

.. needtable::
   :filter: type == "test_spec" and "SC_COM_CONFIG_CLIENT_FLATCFG" in tests
   :style: table
   :columns: id;status
