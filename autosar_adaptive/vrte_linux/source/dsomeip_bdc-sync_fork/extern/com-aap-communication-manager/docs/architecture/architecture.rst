******************
Architecture
******************

The communication management (com) architecture provides means for adaptive applications to communicate with different **communication bindings**.
Communication shall happen via the standardized ``ara::com`` API.

Main transport and thus binding for events is via the **pipc** ipc middleware.
SOME/IP binding is supported via serialized pipc messages and a gateway application.

.. uml:: /docs/architecture/big_picture.plantuml


COM Binaries
=============

Communication Management delivers a number of daemons, as well as a set of libraries to provide COM functionality.
The direct user-facing code however, is generated out of the user-provided service definitions.

The generated parts then use the COM libraries to communicate with other adaptice applications or COM daemons.


.. uml:: /docs/architecture/code_generation.plantuml


COM Daemons
-------------

.. sw_bin:: arapipcd
    :id: SB_EXE_ARAPIPCD
    :status: accepted
    :bin_type: executable
    :safety_level: QM
    :includes: SB_LIB_PIPC, SB_LIB_PIPC_DAEMON, SB_LIB_COM_MNGR, BP_DEP_EXM-EXECUTIONCLIENT-LIB

    Daemon ARA on PIPC. Manages Shared Memory and IPC Service Discovery between processes, as well as IPC Service Discovery
    for ARA Services with IPC deployments. ExM-Lib-dependency is not due to COM functionality, it's only relevant for the system-integration.

.. sw_bin:: someip_domain_gateway
    :id: SB_EXE_SOMEIP_GATEWAY
    :status: accepted
    :bin_type: executable
    :safety_level: QM
    :includes: SB_LIB_COM_MNGR, SB_LIB_PIPC, SB_LIB_DSOMEIP, SC_COM_SIPGW_CONFIG_READER, SC_COM_SIPGW_GATEWAY, BP_DEP_EXM-EXECUTIONCLIENT-LIB

    SOME-IP gateway. Bridges pipc and SOME/IP communication. ExM-Lib-dependency is not due to COM functionality, it's only relevant for the system-integration.
    
    .. needflow::
        :filter: ('SB_EXE_SOMEIP_GATEWAY' in id) or ('SB_EXE_SOMEIP_GATEWAY' in includes_back)
        :link_types: includes
        :show_link_names:
        :scale: 70%


COM Libraries
---------------

.. sw_bin:: libcom-communication-manager
    :id: SB_LIB_COM_MNGR
    :status: accepted
    :bin_type: dynamic_lib
    :safety_level: QM
    :includes: SC_COM_ARA_COM, SC_COM_S2S, SC_COM_E2E, SC_COM_BINDING, SC_COM_BINDING_PIPC, SC_COM_SERVICE_DEPLOYMENT, SC_COM_SD

    COM main library containing the communication management stack.


COM Public Interfaces
----------------------

.. pub_if:: <MyService>Proxy_Skeleton
    :id: PUB_COM_PROXY_SKELETON
    :status: accepted
    :realized_by: SC_COM_ARA_COM, SC_COM_SERVICE_DEPLOYMENT, SC_COM_GEN_SERVICE_IF, SC_COM_GEN_MAPPING, SC_COM_GEN_SERIALIZERS

    These are the generated files provided by COM for user interaction.
    One proxy and one skeleton class per service interface is created as defined in Adaptive AUTOSAR.
    Users instantiate these classes.
    Representation in the repository and used for code generation are the ftl files.
    Main elements are the proxy and skeleton classes .
    These proxys and skeletons have events, methods, fields which are provided by :need:`SC_COM_ARA_COM`.

    Illustration of the aggregation of a ServiceSkeleton class:

    .. uml:: /docs/architecture/ServiceSkeleton.puml
    


COM Components
=================

Note: Linking the COM components to the used PIPC components is not supported yet.

.. sw_comp:: generated_service_interfaces
    :id: SC_COM_GEN_SERVICE_IF
    :status: accepted
 
    Proxy and Skeleton code generated out of user defined **service interface definitions**.
    Currently, code is located in com-aap-generator-templates


.. sw_comp:: generated_mapping
    :id: SC_COM_GEN_MAPPING
    :status: accepted
 
    Generated configuration files, which contain **service interface and instance deployment** information of services.
    Currently, code is located in com-aap-generator-templates


.. sw_comp:: generated_serializers
    :id: SC_COM_GEN_SERIALIZERS
    :status: accepted
    
    Generated serializers/deserializer for all types defined in **service interface definitions**.
    Currently, code is located in com-aap-generator-templates


.. sw_comp:: ara_com
    :id: SC_COM_ARA_COM
    :status: accepted

    Provides user-facing classes for the ara::com API.
    Not instantiated directly by end users.
    Instances are created as parts of :need:`SC_COM_GEN_SERVICE_IF`.

    Detailed Design: :doc:`../detailed_design/ara_com/detailed-design`.

.. sw_comp:: binding
    :id: SC_COM_BINDING
    :status: accepted
 
    Generic, reusable parts of ara::com bindings.

    Detailed Design: :doc:`../detailed_design/binding/detailed-design`.

.. sw_comp:: binding_pipc
    :id: SC_COM_BINDING_PIPC
    :status: accepted
 
    COM binding for pipc for IPC transport with publish-subscribe and RPC communication patterns.

    Detailed Design: :doc:`../detailed_design/binding_pipc/detailed_design`.

.. sw_comp:: e2e
    :id: SC_COM_E2E
    :status: accepted
 
    Classes for end-to-end protection profiles.

    Detailed Design: :doc:`../detailed_design/e2e/detailed-design`

.. sw_comp:: com_s2s
    :id: SC_COM_S2S
    :status: accepted

    Utilities to support signal-to-service and service-to-signal serialization for events.
    
    Detailed Design: :doc:`../detailed_design/s2s/detailed-design`

.. sw_comp:: service_deployment
    :id: SC_COM_SERVICE_DEPLOYMENT
    :status: accepted
 
    Factory classes to create and configure a specific user deployment.

    Detailed Design: :doc:`../detailed_design/service_deployment/detailed-design`

.. sw_comp:: config_reader
    :id: SC_COM_SIPGW_CONFIG_READER
    :status: accepted
 
    Component used by SOME/IP gateway to collect the service configurations.
    Configuration is read in from flatcfg config files.

    Detailed Design: :doc:`../detailed_design/someip/configReader/detailed-design`

.. sw_comp:: someip gateway
    :id: SC_COM_SIPGW_GATEWAY
    :status: accepted
 
    Main code of the SOME/IP domain gateway.

    Service Versioning design: :doc:`../detailed_design/someip/service_versioning/design_decisions`

.. sw_comp:: pipc
    :id: SC_COM_PIPC
    :status: accepted
 
    IPC implementation with zero-copy, safety & security capabilities.


.. sw_comp:: com_sd
    :id: SC_COM_SD
    :status: accepted
 
    Provision of the ARA:COM SD API and redirection to a configured binding.

    Detailed Design: :doc:`../detailed_design/sd/sd`


Dependencies
=============

These packages and binaries are added to provide linkable references for external dependencies.

.. package:: ara::core library
    :id: BP_DEP_ARA_CORE
    :status: in clarification

    ara::core library as defined in AUTOSAR.

.. package:: Adaptive Tooling
    :id: BP_DEP_ADAPTIVE_TOOLING
    :status: in clarification

    Reference to all elements of the tooling, which are not part of the proxy skeleton generator.
    These elements are mapped to :need:`SC_COM_GEN_SERVICE_IF` and :need:`SC_COM_GEN_MAPPING`

.. package:: exm-executionclient-lib
    :id: BP_DEP_EXM-EXECUTIONCLIENT-LIB
    :status: accepted

    Package containing ExM Execution Client library. The library is used by ARA applications to report their internal execution states to ExM.

.. package:: ara::someip 
    :id: BP_DEP_ARA_SOMEIP
    :status: in clarification

    AUTOSAR SOMEIP library.

.. sw_bin:: pipc_lib
    :id: SB_LIB_PIPC
    :status: accepted
    :bin_type: dynamic_lib
    :safety_level: QM
    :includes: SC_COM_PIPC

    Pipc lib containing the ipc protocol stack.

.. sw_bin:: dsomeip_lib
    :id: SB_LIB_DSOMEIP
    :status: accepted
    :bin_type: dynamic_lib
    :safety_level: QM

    Main library of dsomeip. Located in dedicated dsomeip repository.

.. sw_bin:: pipc_daemon_lib
    :id: SB_LIB_PIPC_DAEMON
    :status: accepted
    :bin_type: header_only
    :safety_level: QM

    Pipc lib containing the daemon code.
