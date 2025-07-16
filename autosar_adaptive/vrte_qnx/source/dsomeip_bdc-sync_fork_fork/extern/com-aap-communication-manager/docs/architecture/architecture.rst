#####################
Software Architecture
#####################

The communication management (com) architecture provides means for adaptive applications to communicate with different **communication bindings**.
Communication shall happen via the standardized ``ara::com`` API.

Main transport and thus binding for events is via the **pipc** ipc middleware.
SOME/IP binding is supported via serialized pipc messages and a gateway application.

.. uml:: diagrams/big_picture.plantuml


The main communication paths between COM's daemons and the user apps are shown in the next diagram:

- arapipcd contains the server for ARA SD (IPC bindings) and PIPC SD
- The SOME/IP gateway contains the server for ARA SD (SOME/IP bindings) and the "delegates", which represent remote Skeletons and Proxies on the local machine.
  Note that the gateway does not have a separate PIPC SD server, so from PIPC perspective it is just another user app
- The user apps communicate to the arapipcd resp. SOME/IP gateway for ARA SD and to other user apps resp. the SOME/IP gateway for exchanging data.
  The communication path for exchanging SOME/IP data depends on whether the SOME/IP Proxy/Skeleton originates from the local machine (another user app) or a remote machine (the gateway).

.. figure:: diagrams/communication_overview.drawio.svg


********
Packages
********

.. package:: com-communication-manager
    :id: BP_COM_COMMUNICATION_MANAGER
    :status: accepted
    :safety_level: ASIL-B
    :includes: SB_EXE_ARAPIPCD, SB_EXE_SOMEIP_GATEWAY, SB_LIB_COM_MNGR, SB_LIB_PIPC

    Description:
    """"""""""""

    TODO

********
Binaries
********

Communication Management delivers a number of daemons, as well as a set of libraries to provide COM functionality.
The direct user-facing code however, is generated out of the user-provided service definitions.

The generated parts then use the COM libraries to communicate with other adaptive applications or COM daemons.


.. uml:: diagrams/code_generation.plantuml

COM Daemons
-------------

.. sw_bin:: arapipcd
    :id: SB_EXE_ARAPIPCD
    :status: accepted
    :bin_type: executable
    :safety_level: ASIL-B
    :includes: SB_LIB_PIPC, SB_LIB_COM_MNGR, BP_DEP_EXM-EXECUTIONCLIENT-LIB, SC_COM_SD, SC_COM_IAM

    Daemon ARA on PIPC. Manages Shared Memory and IPC Service Discovery between processes, as well as IPC Service Discovery
    for ARA Services with IPC deployments. ExM-Lib-dependency is not due to COM functionality, it's only relevant for the system-integration.

.. sw_bin:: someip_domain_gateway
    :id: SB_EXE_SOMEIP_GATEWAY
    :status: accepted
    :bin_type: executable
    :safety_level: QM
    :includes: SB_LIB_COM_MNGR, SB_LIB_PIPC, SC_COM_SIPGW_CONFIG_READER, SC_COM_SIPGW_GATEWAY, BP_DEP_ARA_SOMEIP, BP_DEP_EXM-EXECUTIONCLIENT-LIB, SC_COM_SECOC, SC_COM_IAM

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
    :safety_level: ASIL-B
    :includes: SC_COM_ARA_COM, SC_COM_S2S, SC_COM_E2E, SC_COM_BINDING, SC_COM_BINDING_PIPC, SC_COM_SERVICE_DEPLOYMENT, SC_COM_SD, SC_COM_CONFIG_CLIENT_FLATCFG, PUB_COM_PROXY_SKELETON

    COM main library containing the communication management stack.

*****************
Public Interfaces
*****************

.. toctree::
    :maxdepth: 1

    /docs/architecture/public_interfaces.rst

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

    .. uml:: /docs/architecture/diagrams/ServiceSkeleton.puml

    The service contains the following methods:

    .. uml:: /docs/architecture/diagrams/skeleton.plantuml
    

**************
Configurations
**************

.. toctree::
    :maxdepth: 1

    /docs/architecture/configurations.rst

*******************
Software Components
*******************

.. toctree::
    :maxdepth: 1

    sw_components/ara_com.rst
    sw_components/binding_pipc.rst
    sw_components/binding.rst
    sw_components/config.rst
    sw_components/e2e.rst
    sw_components/gen_mapping.rst
    sw_components/gen_serializers.rst
    sw_components/gen_service_interfaces.rst
    sw_components/iam.rst
    sw_components/pipc.rst
    sw_components/s2s.rst
    sw_components/secoc.rst
    sw_components/sd.rst
    sw_components/service_deployment.rst
    sw_components/someip_config_reader.rst
    sw_components/someip_gateway.rst

Note: Linking the COM components to the used PIPC components is not supported yet.


**************
Dependencies
**************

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
    :status: accepted

    AUTOSAR SOMEIP library.

.. package:: pipc
    :id: BP_DEP_PIPC
    :status: in clarification

    PIPC middleware library.

.. sw_bin:: pipc_lib
    :id: SB_LIB_PIPC
    :status: accepted
    :bin_type: dynamic_lib
    :safety_level: ASIL-B
    :includes: SC_COM_PIPC

    Pipc lib containing the ipc protocol stack.
