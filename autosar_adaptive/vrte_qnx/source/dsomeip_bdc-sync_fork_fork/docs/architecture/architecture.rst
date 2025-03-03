Architecture
======================



*********************
BuildPackages
*********************
.. package:: com-someip 
    :id: BP_COM_SOMEIP
    :status: accepted
    :includes: SB_LIB_SOMEIP, SB_LIB_SOMEIP_SD
    
        ``com-someip`` Conan Package.
        
        Here are the provided binaries:

        .. needflow::
            :filter: ('BP_COM_SOMEIP' in id) or ('BP_COM_SOMEIP' in includes_back)
            :link_types: includes
            :show_link_names:
            :scale: 70%

*********************
Binaries
*********************

.. sw_bin:: lib-someip
    :id: SB_LIB_SOMEIP
    :status: accepted
    :includes: SC_DSOMEIP_LIB, SC_DSOMEIP_CFG_MNGR_LIB, PUB_SOMEIP_Interface
    :bin_type: shared_lib
    :safety_level: QM

        ``lib-someip`` provides the SOME/IP protocol functionality and uses Configuration Manager for configuring

        Content of lib-someip:

        .. needflow::
            :filter: ('SB_LIB_SOMEIP' in id) or ('SB_LIB_SOMEIP' in includes_back)
            :link_types: includes, realized_by
            :show_link_names:
            :scale: 70%

.. sw_bin:: lib-someip-sd
    :id: SB_LIB_SOMEIP_SD
    :status: accepted
    :includes: SC_DSOMEIP_SD_LIB, SC_DSOMEIP_CFG_MNGR_LIB, PUB_SOMEIP_Interface
    :bin_type: shared_lib
    :safety_level: QM

        ``lib-someip-sd`` provides the SOME/IP Service Discovery functionality and uses SOME/IP protocol

        Content of lib-someip-sd:

        .. needflow::
            :filter: ('SB_LIB_SOMEIP_SD' in id) or ('SB_LIB_SOMEIP_SD' in includes_back)
            :link_types: includes, realized_by
            :show_link_names:
            :scale: 70%

*******************
Software Components
*******************

SOME/IP component diagram
^^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: dsomeip_component_diagram.puml


SOME/IP Components
^^^^^^^^^^^^^^^^^^

.. sw_comp:: dsomeip_library
    :id: SC_DSOMEIP_LIB
    :status: accepted
 
    Library containing the implementation of SOME/IP embedded communication protocol.

.. sw_comp:: dsomeip_sd_library
    :id: SC_DSOMEIP_SD_LIB
    :status: accepted
 
    Library containing the implementation of SOME/IP Service Discovery protocol.

.. sw_comp:: dsomeip_cfg_mngr_library
    :id: SC_DSOMEIP_CFG_MNGR_LIB
    :status: accepted
 
    Implementation of SOME/IP configuration manager.

******************
Public Interfaces
******************

.. pub_if:: SOMEIP Interface
    :id: PUB_SOMEIP_Interface
    :status: accepted
    :realized_by: SC_DSOMEIP_LIB, SC_DSOMEIP_SD_LIB, SC_DSOMEIP_CFG_MNGR_LIB
    
    These are the generated files provided by SOMEIP for user interaction.
    SOMEIP API will be called by Gateway, when the skeleton performs OfferService().
    Someip services support the following messages: Request/Response/Fire and Forget methods, Event, Field.
    Service Discovery module offers functionality to detect and offer available services using Someip SD messages.
    Also, Service Discovery is used to detect if service instances are running as well as implementing the Publish/Subscribe handling.

.. toctree::
    :maxdepth: 1

    SOMEIPInterface.rst

*************
Dependencies
*************

These packages are added to provide linkable references for external dependencies.

.. package:: ara::core library
    :id: BP_DEP_ARA_CORE
    :status: in clarification

    ara::core library as defined in AUTOSAR.

.. package:: Adaptive Tooling
    :id: BP_DEP_ADAPTIVE_TOOLING
    :status: in clarification

    Reference to all elements of the tooling, which are not part of the proxy skeleton generator.

.. package:: dsomeip_ext_com_mngr
    :id: BP_DSOMEIP_EXT_COM_MNGR
    :status: in clarification
 
    Communication manager is an external component that uses SOME/IP libraries. We use it to be able to run our tests.

*****************
Design decisions
*****************

The internal design was documented into design decisions:

.. toctree::
    :maxdepth: 1

    architecture_design.rst