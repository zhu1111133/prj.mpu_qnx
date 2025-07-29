General description
===================

The AUTOSAR Adaptive architecture organizes the software of the AUTOSAR Adaptive foundation as functional clusters. These clusters offer common functionality as services to the applications. The Communication Management (CM) for AUTOSAR Adaptive is such a functional cluster and is part of "AUTOSAR Runtime for Adaptive Applications" - ARA. It is responsible for the construction and supervision of communication paths between applications, both local and remote.

The CM provides the infrastructure that enables communication between Adaptive AUTOSAR Applications within one machine and with software entities on other machines, e.g. other Adaptive AUTOSAR applications or Classic AUTOSAR SWCs. All communication paths can be established at design- , start-up- or run-time.

This specification includes the syntax of the API, the relationship of API to the model and describes semantics, e.g. through state machines, and assumption of pre-, post-conditions and use of APIs. The specification does not provide constraints on the SW architecture of a platform implementation, so there is no definition of basic software modules and no specification of implementation or internal technical architecture of the Communication Management.


Architectural concepts
----------------------

The Communication management of AUTOSAR Adaptive can be logically divided into the following sub-parts:

- Language binding
- End-to-end communication protection
- Communication / Network binding
- Communication Management software

.. _`Technical Architecture of Communication Management`:

.. figure:: img/TechnicalArchitecture.png
   
   Technical Architecture of Communication Management
   
In the context of Communication Management, the following types of interfaces are defined:

- Public Application Interface: Part of the Adaptive AUTOSAR API and specified in the SWS. This is the standardized ara::com API.
- Functional Cluster Interactions: Interaction between functional clusters. Not normative, intended to make specification more readable and to support integration of SW into demonstrator. (dotted arrow in `Technical Architecture of Communication Management`_\ ) And also interactions between elements within a functional cluster. Not used in specifications, so it is a non-standardized interface. Used for communication inside Communication Management software (grey arrow in `Technical Architecture of Communication Management`_\ )

Please note, that Language Binding and Communication Binding depend on a specific configuration by the integrator, but they need to be deployed within the application binary. This results in the fact that the serialization of the Communication Binding will run in the execution context of the Adaptive Application.

For the design of ARA API the following constraints apply:

- Support the independence of application software components
- Use of Service-oriented communication without dependency on a specific communication protocol
- Make the API as lean as possible, neither supporting very specific use cases which could also be done on top of the API, nor supporting component model or higher level concepts. The API is restricted to support core communication mechanisms.
- Support for dynamic communication:

  - No discovery by application middleware, the clients know the server but the Server does not know the clients. Event subscription is the only dynamic communication pattern in the application.
  - Full service discovery in the application. No communication paths are known at configuration time. An API for Service discovery allows the application code to choose the service instance.

- Support both Event/Callback and Polling style usage of the API to enable classic RTE style paradigms. To support high determinism demands in case of callback-based / event-based interaction, there shall be the possibility to avoid uncontrolled context switches.
- Support both synchronous callback-based communication and asynchronous communication philosophy.
- Support of client/server communication.
- Support of sender/receiver communication with queued semantics where the receiver caches are configurable.
- Support of selection of trigger conditions for task activation.
- Extensions for security.
- Extensions for Quality Of Service QoS.
- Scalability for real-time systems.
- Support of built-in end-to-end communication protection, where a use-case-specific behavior can be done on top of ARA API.


Design decisions
----------------

The design of the ARA API covers the following principles:

- It uses the Proxy\ _`Proxy`/Skeleton\ _`Skeleton` pattern:

  - The (service) proxy is the representative of the possibly remote (i.e. other process, other core, other node) service. It is an instance of a C++ class local to the application/client, which uses the service.
  - The (service) skeleton is the connection of the user provided service implementation to the middleware transport infrastructure. Service implementation class is derived from the (service) skeleton.
  - Beside proxies/skeletons, there might exist a so-called "Runtime" (singleton) class to provide some essentials to manage proxies and skeletons. But this is communication management software implementation specific and therefore not specified in this document, but may be specified in a future version.


  Regarding proxy/skeleton design pattern in general and its role in middleware implementations, see `DOC_Schmidt_3a_2002_3a_MRE_3a_508448_2e_508472`_ `DOC_Schmidt_3a_2003_3a_PFM_3a_776816_2e_776917`_.
- It supports callback mechanisms on data reception.
- The API has zero-copy capabilities including the possibility for memory management in the middleware.
- It is aligned with the AUTOSAR service model (services, instances, events, methods, ...) to allow the generation of proxies and skeletons out of this model.
- Full discovery and service instance selection support on API level.
- Client/Server Communication uses concepts introduced by C++11 language, e.g. std::future, std::promise, to fully support method calls between different contexts.
- Abstract from SOME/IP specific behavior, but support SOME/IP service mechanisms, as methods, events and fields.
- Support/implement the standard end-to-end protection protocols, as specified in `DOC_RS_2d_RSE2E`_ and `DOC_PRS_2d_E2EProtocol`_.
- Support of Service contract versioning.
- Support Event and Polling style usage of the API equally to enable classic RT style paradigms.
- Fully exploit C++11/14 features in API design to provide usability and comfort for the application developer.

See ARAComAPI explanatory `DOC_EXP_2d_ARAComAPI`_ for more details and explanations on the ARA API design.


Communication paradigms
-----------------------

Service-Oriented Communication (SoC) as a part of Service-Oriented Architecture (SOA) `DOC_SOA_2d_RM_2d_CS`_ is the main communication pattern for Adaptive AUTOSAR Applications. It allows establishing communication paths both at run-time, so it can be used to build up dynamic communication with unknown number of participants. Figure `Service-Oriented Communication`_ shows the basic operation principle of Service-Oriented Communication.

.. _`Service-Oriented Communication`:

.. figure:: img/SoC_Basics.png
   
   Service-Oriented Communication
   
Service Discovery decides whether external and internal service-oriented communication is established. The discovery strategy shall allow either returning a specific service instance or all available instances providing the requested service at the time of the request, no matter if they are available locally or remote. The Communication Management software should provide an optimized implementation for both the Service discovery and the communication connection, depending on the location where the service provider resides. More about Service Discovery can be found in *SOME/IP Service Discovery Protocol Specification* `DOC_PRS_2d_SOMEIPServiceDiscoveryProtocol`_.

The service class is the central element of the Service-Oriented Communication pattern applied in Adaptive AUTOSAR. It represents the service by collecting the methods and events which are provided or requested by the applications implementing the concrete service functionality.


Service contract versioning
---------------------------

In Service Oriented Architecture (SOA) environments the client and the provider of a service rely on a contract which covers the service interface and behavior. The interface and the behavior of a service may change over time. Therefore, service contract versioning has been introduced to differentiate between the different versions of a service.

.. _`Service contract versioning over time`:

.. figure:: img/VersioningOverTime.png
   
   Service contract versioning over time
   
The AUTOSAR Adaptive platform supports service contract versioning. The service contract versioning is separated between the design phase and the deployment phase. This means that any service at design level may have its own version number which is mapped to a version number of the used network binding and vice versa. The mapping process is manually done by the service designer or integrator.

.. _`Service contract versioning flow`:

.. figure:: img/VersioningMapping.png
   
   Service contract versioning flow
   
Note:

1. The contract version of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` consists of a `ServiceInterface.majorVersion`_ and a `ServiceInterface.minorVersion`_ number. The `ServiceInterface.majorVersion`_ number indicates backwards-incompatible service changes. The `ServiceInterface.minorVersion`_ number indicates backwards-compatible service changes.

- for backwards-incompatible interface or behavior changes the `ServiceInterface.majorVersion`_ number is increased and the `ServiceInterface.minorVersion`_ number is set to 0.
- for backwards-compatible interface or behavior changes the `ServiceInterface.majorVersion`_ number is unchanged and the `ServiceInterface.minorVersion`_ number is increased.

2. The contract version of a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` is mapped to a version of the :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>`. This version mapping may be done several times resulting in several :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>`\ s for the same :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`. Such a mapping will result in unambiguous identification on each VLAN according to the [constr_1723] in `DOC_TPS_2d_ManifestSpecification`_.

.. sw_req:: SWS_CM_99003
   :id: SWS_CM_99003
   :status: verified
   :satisfied_by: SC_COM_GEN_SERVICE_IF, SC_COM_GEN_MAPPING, SC_COM_SERVICE_DEPLOYMENT, SC_COM_SIPGW_CONFIG_READER, SC_COM_SIPGW_GATEWAY, BP_DEP_ARA_SOMEIP
   :safety_level: QM
   
   The version of :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>` shall be evaluated by the Service Discovery in terms of backwards-compatibility based on the used network binding for service connection.
   
   (`RS_CM_00500`_, `RS_CM_00501`_, `RS_CM_00700`_)
   
   .. verify:: Service discovery works for newer and backwards-compatible service interface on the used network binding.
      :id: VC_SWS_CM_99003
      
      - In case of the SOME/IP network binding

        - In any of the following cases, application can find service

          - Major versions of the SomeipRequiredServiceInstance and the SomeipProvidedSeviceInstance are the same, minor versions of the SomeipRequiredServiceInstance and the SomeipProvidedSeviceInstance are the same and versionDrivenFindBehavior is exactOrAnyMinorVersion
          - Major versions of the SomeipRequiredServiceInstance and the SomeipProvidedSeviceInstance are the same, minor version of the SomeipRequiredServiceInstance is ANY and versionDrivenFindBehavior is exactOrAnyMinorVersion
          - Major versions of the SomeipRequiredServiceInstance and the SomeipProvidedSeviceInstance are the same, minor version of the SomeipRequiredServiceInstance is smaller than or equal to minor version of the SomeipProvidedSeviceInstance and versionDrivenFindBehavior is minimumMinorVersion

        - In any of the following cases, application can not find service

          - Major versions of the SomeipRequiredServiceInstance and the SomeipProvidedSeviceInstance are different
          - Major versions of the SomeipRequiredServiceInstance and the SomeipProvidedSeviceInstance are the same, minor versions of the SomeipRequiredServiceInstance and the SomeipProvidedSeviceInstance are different and versionDrivenFindBehavior is exactOrAnyMinorVersion
          - Major versions of the SomeipRequiredServiceInstance and the SomeipProvidedSeviceInstance are the same, minor version of the SomeipRequiredServiceInstance is bigger than minor version of the SomeipProvidedSeviceInstance and versionDrivenFindBehavior is minimumMinorVersion

      Here, **major version of the SomeipProvidedSeviceInstance** indecates the majorVersion defined in the SomeipServiceInterfaceDeployment referenced by the offered ProvidedSomeipServiceInstance, 
      **minor version of the SomeipProvidedSeviceInstance** indecates the minorVersion defined in the SomeipServiceInterfaceDeployment referenced by the offered ProvidedSomeipServiceInstance, 
      **major version of the SomeipRequiredServiceInstance** indecates the majorVersion defined in the SomeipServiceInterfaceDeployment referenced by the searched RequiredSomeipServiceInstance and 
      **minor version of the SomeipRequiredServiceInstance** indecates the requiredMinorVersion defined in the searched RequiredSomeipServiceInstance.

