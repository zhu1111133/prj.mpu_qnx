..
   (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

.. _sect:diag_adaptiveeditor_integration:

Workflow
~~~~~~~~

To use a new Diagnostic Element, such as a Diagnostic Identifier
(DID), and to then use it in an Adaptive Application the main steps
necessary are:

- Executable and Process Configuration
   - The Executable config of ``rb-dm`` daemon is provided in the conan package of ``dia-diagnostic-manager``. This configuration is to be used by the Integrators to create a Process deployment configuration for ``rb-dm`` process.

- Application Design
   - Use the Adaptive Studio, Harmony Application Design Editor and the *Harmony Application Design Language* (Section :ref:`sect:diag_application_design`) to add the required SW Components, port prototypes and diagnostic interfaces.

- Diagnostic Configuration Extract
   - The primary configuration of Diagnostic Manager is done in the DEXT (Diagnositc Extract).
     Use the DEXT Editor of Adaptive Studio to add the required elements to the DEXT diagnostic configuration (Section :ref:`sect:add_did_dext_editor`) (for the purposes of the example this will be to add a new Diagnostic Identifier (DID) to the DEXT file). Additionally, the editor is also used to add a new **DiagnosticMapping** (Section :ref:`sect:diagnostic_mapping`) connecting the Adaptive Application's Process Design and the port prototype.
   - :code:`maxConversations` defines the number of potential parallel diagnostic clients. :code:`maxConversations` is configured as SDG under DiagnosticContributionSet in DEXT.
     Use the xAAP Editor of Adaptive Studio and edit SDG :code:`maxConversations` under DiagnosticContributionSet.

- PER Configuration
   - Diagnostic Manager uses the ara::per to manage the Event Memory. The ara::per interface definition as well as its port instantiation is provided in the conan package of ``dia-diagnostic-manager``. Integrators have to create an ara::per deployment configuration.
   - Use the Adaptive Studio Persistency Deployments Creation Wizard to map Persistency Interface

- DoIp configuration
   - The custom configuration required for configuring the DoIP TP, Thread attributes, and specific timeout values has been migrated from ``dm_config.json`` to flatcfg.
     Some elements are mapped to existing AUTOSAR parameters, while some others need the definition of Sdgs (special data groups) (Section :ref:`sect:migration_json_to_flatcfg`).
   - Use the xAAP Editor of Adaptive Studio to edit machine-specific configuration settings for DoIP under DoIpInstantiation and communication-related aspects under MachineDesign.

- EcuCfg flatbuffers files generation
   - Use Adaptive Studio or ``vrte_fs`` cli tool to generate flatbuffers (.bin) files for deployment to the Target ECU from Diagnostic Configuration arxmls. (Section :ref:`sect:config_gen`)

- Application Handler
   - Implement the Adaptive Application handler for the diagnostic element, by sub-classing the relevant API class (Section :ref:`sect:diag_app_handler`).

- Build System
   - Build Diagnostic applications by cmake


Configuration with Adaptive Studio tool
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

For the purposes of illustration, this section presents the use of Adaptive Studio in
the context of the addition of Data Identifier ``F073`` (``61555``). The
instructions can, however, be generalized to the addition of arbitrary
DIDs or other standard Diagnostic features.

.. note::

   This section should be considered as indicative only, Adaptive Studio remains in
   active development and both the editors and generators will be
   enhanced in the next release.

.. _sect:diag_execution_config:

Executable and Process Configuration
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The Adaptive Studio **Execution Manager Configuration Editor** is opened by right-clicking on the project and selecting **VRTE Editors**
:math:`\rightarrow` **Execution Editor**. By **Execution Editor** , executables and processes for rb-dm and Diagnositc Applications should be configured. Log And Trace configuration should also be done here.
How to configure them, see `VRTE Adaptive Studio 4.4. Execution Manager Configuration <../../../../VRTE-AdaptiveTooling/vrte-adaptive-studio/ud-edtr-exm.html>`_ .

rb-dm
"""""

The xAAP Diagnostic Manager (DM) daemon process must be started by
Execution Management as part of xAAP platform startup.
rb-dm process has a dependency on Communication Management, so it should be started beforehand.

To realize that execution order, dependencies to Communication Management should be configured for rb-dm process.
For details, see `VRTE Adaptive Studio 4.4.1.2.7. Adding dependencies <../../../../VRTE-AdaptiveTooling/vrte-adaptive-studio/ud-edtr-exm.html#adding-dependencies>`_.

Environment Variables:

.. code-block::

   LD_LIBRARY_PATH=/opt/vrte/dia-diagnostic-manager/lib:/opt/vrte/usr/lib:/opt/vrte/lib:/usr/lib:/lib:/proc/boot
   ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/dia-diagnostic-manager/etc/ecu-cfg

Also, Log&Trace should be configured.
How to configure, see `Log & Trace Product Documentation <../../../../VRTE-DevelopmentSupport/log-framework-core/docs/product_doc/product_doc.html#configuration-and-integration>`_.

Diagnostic Application
""""""""""""""""""""""

Diagnostic Application process must be started by Execution Management.
Diagnostic Application process has a dependency on rb-dm, so the rb-dm should be started beforehand.

.. note::
   In case dynamic VIN is used (see Section :ref:`sect:vin_handling`) it is relevant, that the Diagnostic Application providing the VIN is available before starting the DM.
   This is necessary as the VIN is already used in vehicle announcement message which is broadcasted by rb-dm to DoIP clients at startup.

To realize that execution order, dependencies to rb-dm should be configured for Diagnostic Application process.
For details, see `VRTE Adaptive Studio 4.4.1.2.7. Adding dependencies <../../../../VRTE-AdaptiveTooling/vrte-adaptive-studio/ud-edtr-exm.html#adding-dependencies>`_.

.. _sect:diag_application_design:

Application Design
^^^^^^^^^^^^^^^^^^

The Adaptive Studio **Harmony Application Design Editor** includes the Harmony Application Design Language (HADL). HADL is a
Domain Specific Language (DSL) that has been optimized for the creation
of ARXML manifest elements including Adaptive SWCs, port prototypes and diagnostic interfaces
required for the Adaptive Application to
interact with the diagnostic configuration.

Each **PortPrototype**
within the Adaptive SWC is categorized by an interface. The HADL DSL interface<type>
definition supports the definition of AUTOSAR interfaces for the
Diagnostic services, for example:

The following HADL file will create two ARXML elements:

A **DiagnosticDataIdentifierGenericInterface** called ``exampleDID`` within namespace *MyNamespace*.

An **AdaptiveApplicationSwComponentType** with a single provided port prototype categorized by diagnostic interface *exampleDID*.

.. code-block::

   package MyPkg namespace MyNamespace {

      interface<DiagnosticDataIdentifierGenericInterface> exampleDID

      component etasDiagExample {
         provide DID61555 for exampleDID
      }
   }

For complete documentation on the HADL Domain Specific Language see
Section :ref:`sect:diag_application_design`.

The following diagnostic interfaces are supported in this release:

* Generic Data Identifier

* Generic Data Element

* Generic UDS (used for download services: ``RequestDownload``, ``TransferData`` , ``RequestTransferExit``, ``RequestFileTransfer``, ``CommunicationControl`` and ``system supplier specific services``)

* Generic Routine

* Security Level

* Monitor

* Typed Data Element

* Typed Data Identifier

* Typed Routine

* EcuReset

* Cancellation Handler

* Event

* Condition

* DTC Information

* Conversation

* Operation Cycle

* Service Validation

The following diagnostic interfaces will be supported in a future
release:

*   Indicator

The following diagnostic interfaces are not supported:

*   DoIP Group Identification

*   DoIP Power Mode

*   Download (note: UCM uses ``GenericUDSInterface`` instead)

*   Upload

.. _sect:dext_editor:

Diagnostic Configuration
^^^^^^^^^^^^^^^^^^^^^^^^

The Adaptive Studio **DEXT Editor** is opened by right-clicking on the project and selecting **VRTE Editors**
:math:`\rightarrow` **DEXT Editor**. The **DEXT Editor** supports both DCM and DEM configuration as both these are supported by
Adaptive Platform Diagnostics Management.

When opened the **DEXT Editor** shows the current Diagnostic configuration available. A
selector shows whether DCM or DEM configuration is displayed. A
drop-down enables the DEXT contribution set to be changed.

.. _sect:add_did_dext_editor:

Configure/View Services
"""""""""""""""""""""""

The existing services can be viewed and new services added by selecting
the appropriate service type. For example, to create a Data Identifier
or to view existing ones ensure that ``Configure DIDs`` use-case is
selected from the drop-down on the DEXT Editor’s DCM page. Other use-cases that can
be selected include configuration of Diagnostic Routines, Diagnostic
Memory and Control Services etc.

.. image:: images/scr_as_dexteditor_dcm_configure_usecase.png

With ``Configure DIDs`` selected from the drop-down, the ``Create Data Identifier`` button opens the “Create Data Identifier” dialog.

.. image:: images/scr_dexteditor_create_did.png

Additional service elements can be created when different use-cases are selected in the drop-down.

As its name suggests the “Create Data Identifier” dialog permits the creation of a new element that defines the new DID value and name.

The “Create Data Identifier” dialog enables specification of the DID Value (in this case, 61555) and the DID Name. It also enables selection of the UDS service, e.g. ``ReadDataByIdentifier`` {``0x22``}, that is applicable – this will also affect the
implementation of the handler methods in the application code  (Section :ref:`sect:diag_app_handler`)

.. image:: images/scr_dexteditor_create_new_did.png

Having created the **DataIdentifier** DEXT element the next step is to configure it and
create a new **DataElement**. In the dialog, configure the DID’s data element by
clicking button ``+ Create PARAM`` and ``+ Create Data Element``.

The **DataIdentifier** DEXT element is created in the DEXT when the dialog’s ``OK`` is clicked.

.. image:: images/scr_isolar_dexteditor_new_DataElement_created.png
   :align: center

The parameters of the DID’s **DataElement** can then be set including the ``BaseType``, etc.

.. _sect:diagnostic_mapping:

Diagnostic Mapping
""""""""""""""""""

The DEXT Editor also supports creation of the link between the Adaptive Application
process (that provides the handler for the Diagnostic Identifier) with
Diagnostic Management. The link takes the form of a *Diagnostic Mapping*
that associates a **ProcessDesign** with the **Port Prototype**.

For the example of the Data Identifier, the editor is used to configure
the **DiagnosticDataPortMapping** to map port prototype of DiagnosticDataIdentifierInterface or DiagnosticDataIdentifierGenericInterface.
The editor can also be used to create other diagnostic mappings for **DiagnosticSecurityLevels** , etc.

Below Table shows the DEXT elements and mappings for AUTOSAR AP21-11.

.. _tbl:dext_elements_ar2111:

.. list-table:: dext_elements_ar2111
   :widths: 25 25 25
   :header-rows: 1

   *  - **DEXT Element (AR21-11)**
      - **PortInterface**
      - **Mapping**
   *  - DiagnosticSecurityLevel
      - DiagnosticSecurityLevelInterface
      - DiagnosticSecurityLevelPortMapping
   *  - DiagnosticDataIdentifier
      - DiagnosticDataIdentifierGenericInterface
      - DiagnosticDataPortMapping
   *  - DiagnosticDataIdentifier
      - DiagnosticDataIdentifierInterface
      - DiagnosticDataPortMapping
   *  - DiagnosticServiceInstance (RID)
      - DiagnosticRoutineGenericInterface
      - DiagnosticServiceGenericMapping
   *  - DiagnosticServiceInstance (RID)
      - DiagnosticRoutineInterface
      - DiagnosticServiceGenericMapping
   *  - DiagnosticServiceInstance (download services)
      - DiagnosticGenericUdsInterface
      - DiagnosticServiceGenericMapping
   *  - DiagnosticServiceInstance (RequestFileTransfer)
      - DiagnosticGenericUdsInterface
      - DiagnosticServiceGenericMapping
   *  - DiagnosticDataElement
      - DiagnosticDataElementInterface
      - DiagnosticDataPortMapping
   *  - DiagnosticServiceInstance (EcuReset)
      - DiagnosticEcuResetInterface
      - DiagnosticServiceGenericMapping
   *  - DiagnosticServiceInstance (CustomDiagnosticService)
      - DiagnosticGenericUdsInterface
      - DiagnosticServiceGenericMapping
   *  - DiagnosticEvent
      - DiagnosticEventInterface
      - DiagnosticEventPortMapping
   *  - DiagnosticCondition (EnableCondition)
      - DiagnosticConditionInterface
      - DiagnosticEnableConditionPortMapping
   *  - DiagnosticEvent
      - DiagnosticMonitorInterface
      - DiagnosticMonitorPortMapping
   *  - DiagnosticOperationCycle
      - DiagnosticOperationCycleInterface
      - DiagnosticOperationCyclePortMapping
   *  - DiagnosticMemoryDestination
      - DiagnosticDTCInformationInterface
      - DiagnosticMemoryDestinationPortMapping
   *  - DiagnosticServiceInstance (CommunicationControl)
      - DiagnosticGenericUdsInterface
      - DiagnosticServiceGenericMapping
   *  - DiagnosticServiceValidationConfiguration (per SoftwareCluster)
      - DiagnosticServiceValidationInterface
      - DiagnosticServiceValidationMapping
   *  - DiagnosticServiceInstance (DiagnosticAuthentication)
      - DiagnosticAuthenticationInterface
      - DiagnosticAuthenticationPortMapping
   *  - DiagnosticAuthentication
      - DiagnosticExternalAuthenticationInterface
      - DiagnosticExternalAuthenticationPortMapping

To start the mapping, click on the ``Create Diagnostic Service Data identifier Port Mapping`` button in the DEXT Editor.

.. image:: images/scr_map_services.png

In the Diagnostic Mapping table, select the elements that have been created in the previous steps; **DiagnosticDataIdentifier** , **ProcessDesign** and **Port Prototype** .

Moreover, the editor can configure **DiagnosticProvidedDataMapping** to map **DiagnosticDataElement** of extended data records with **Data Provider** of the internal data.

Below Table shows the current supported internal DiagnosticDataElements for ExtendedDataRecord

.. list-table:: dext_internal_elements_ar2111
   :widths: 25 25 25
   :header-rows: 1

   *  - **Data Provider**
      - **Description**
      - **Mapping**
   *  - DEM_AGINGCTR_DOWNCNT
      - Down-counting aging counter of contextual DTC
      - DiagnosticProvidedDataMapping
   *  - DEM_AGINGCTR_UPCNT
      - Up-counting aging counter of contextual DTC
      - DiagnosticProvidedDataMapping
   *  - DEM_OCCCTR
      - Occurrence counter of contextual DTC
      - DiagnosticProvidedDataMapping
   *  - DEM_CURRENT_FDC
      - Fault Detection Counter of contextual DTC
      - DiagnosticProvidedDataMapping

In order to map, click on the ``Create Diagnostic Provided Data Mapping`` button in the DEXT Editor, then select **DiagnosticDataElement** and corresponding  **Data Provider**.

.. image:: images/scr_map_internals.png

.. _sect:dext_validations:

Validations
"""""""""""

Adaptive Studio supports validation of the DEXT configuration. To execute the
validations, right click on the project name and select ( **VRTE Validations** :math:`\rightarrow` **DEXT Validation** ).

.. _sect:max_conversations_configuration:

:code:`maxConversations` configuration
""""""""""""""""""""""""""""""""""""""

Currently :code:`maxConversations` is configured as SDG under DiagnosticContributionSet with xAAP Editor of Adaptive Studio.
:code:`maxConversations` can configure the number of potential parallel diagnostic clients.
:code:`maxConversations` is used for the number of conversations in the Diagnostic Server (= instances of :code:`ara::diag::Conversation` class).
The priority configuration of each client is configured in SDG DoIpInstantiation.GenericTpConnection.priority, please see Section :ref:`sect:migration_json_to_flatcfg`.

.. figure:: images/diagnostic_contribution_set.png
   :alt: :code:`maxConversations` configuration
   :name: max_conversations_config

Additionally, the maximum number of sockets can be configured. This is done implicitly by reserving an own socket for each configured tester.
The testers are configured via SDG GenericTpConnection under DoIpInstantiation. The maximum number of sockets is limited to 255.
If the number of testers, i.e. the number of sockets, is larger than the maximum number of conversations and if a new tester tries to connect,
for whom no free conversation is available anymore, a priority handling is applied. This means that the connection to the new tester is rejected,
if none of the connected testers are having a lower priority configured. Otherwise the already connected tester with lowest priority is replaced by the new tester.

Example: 3 testers are configured in DoIP -> 3 Sockets.
:code:`maxConversations` is set to 2 -> 2 conversations.
This means that in case that 2 testers are already in operation and then a third tester tries to connect, a priority check on the conversation will take place.

.. _sect:per_config:

PER Configuration
^^^^^^^^^^^^^^^^^

To store Diagnostic events or other data to persistent strage, PER should be configured.
First, configure bidirectional port prototype categorized by PersistencyFileStorage interface by **Harmony Application Design Editor** (see `VRTE Adaptive Studio 4.5.2. Harmony Application Design PER Interface <../../../../VRTE-AdaptiveTooling/vrte-adaptive-studio/ud-edtr-hadl-interface-per.html>`_).

The HADL file could look like this

.. code-block::

   package RB.VRTE.Diagnostics.rb_dm {
      interface<PerFileStorage> DemEventMemory  {
         fileType = BINARY_FILE
         updateStrategy = KEEP_EXISTING
      }
      component dia_vrteplugin_dem {
         bidirectional PRPort_DemEventMemoryPersistency  for DemEventMemory
   	}
   }

Then, create PER deployment by **Persistency Deployments Creation Wizard** (see `VRTE Adaptive Studio 4.7. Persistency Deployments Creation Wizard <../../../../VRTE-AdaptiveTooling/vrte-adaptive-studio/ud-edtr-persistency.html>`_).


.. _sect:config_gen:

EcuCfg flatbuffers files generation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

xAAP Diagnostic Management uses flatbuffers for its configuration.
More information about flatbuffers can be found at `integration manual <https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-EcuConfiguration/flatcfg-lib/latest/docs/user_docs/integration_manual.html>`_.

**Flatbuffer Files(*.bin) Generation**


CommunicationDeployment generator for dia-diagnostic-manager
""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

After the configuration of the dia-diagnostic-manager (daemon and apps) is completed in the adaptive tooling, and before the flatbuffer configuration `*.bin` files are generated,
the communication deployment configuration file `Cfgara-diag-communication-deployment.arxml` must be generated.
This is done using the Java file `CommunicationDeployment.java` provided with the dia-diagnostic-manager Conan package.

To find the location of the .java file responsible for the IPC port generation we use the CMake package ``dia-diagnostic-manager`` :

.. code-block::

   find_package(dia-diagnostic-manager REQUIRED)

After the package is found, access to the .java file is provided via the CMake variable `dia-diagnostic-manager_COMMUNICATION_DEPLOYMENT_GENERATOR`.
A custom CMake command similar to the following can be used:

.. code-block::

   # Collect all .arxml files in the specified directory at configure time
   file(GLOB ARXML_FILES "${CMAKE_SOURCE_DIR}/dia_config_arxml_folder/*.arxml")
   add_custom_command(
        OUTPUT ${CMAKE_BINARY_DIR}/output_arxml_folder/Cfgara-diag-communication-deployment.arxml
        COMMAND ${VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs
        ARGS -b ${CMAKE_SOURCE_DIR}/dia_config_arxml_folder -fp "*.arxml" --sortElementsDuringSave modelupdate -j ${dia-diagnostic-manager_COMMUNICATION_DEPLOYMENT_GENERATOR} -o ${CMAKE_BINARY_DIR}/output_arxml_folder
        DEPENDS ${ARXML_FILES}
        COMMENT "CommunicationDeployment generator for dia-diagnostic-manager"
        VERBATIM
    )
   # Add a custom target to ensure the custom command runs as part of the build
   add_custom_target(
      GenerateCfgaraDiag ALL
      DEPENDS ${CMAKE_BINARY_DIR}/output_arxml_folder/Cfgara-diag-communication-deployment.arxml
   )

Ensure that the output directory exists as this is not handled automatically by the command. When the timestamp of the generated file Cfgara-diag-communication-deployment.arxml is older than
the timestamp of the input ARXML files this command ensures that the regeneration of the file is triggered.

Configuration Files for Diagnostic Manager Daemon
"""""""""""""""""""""""""""""""""""""""""""""""""

The configuration of Diagnostic Manager daemon is generated using the ``ARADIAGD.ecucfgdsl`` file. The input arxml files includes the following:

1. DEXT file
2. Execution manifests of the processes which provide/require Diagnostic Ports (pPorts/rPorts)
3. SoftwareCluster configuration which refers to a DiagnosticContributionSet (defined in the DEXT file)
4. SoftwareCluster/MachineDesign configuration for DoIp and for some additional configuration parameters which are set as AUTOSAR parameters or as SDGs

Configuration Files for ara::diag Library
"""""""""""""""""""""""""""""""""""""""""

A configuration for ara::diag library is required for applications using it. It is generated using the ``LIBARADIAG.ecucfgdsl`` file. The input arxml files includes the following:

1. DEXT file
2. Execution manifest of the process.
3. SoftwareCluster configuration which refers to a DiagnosticContributionSet (defined in the DEXT file) and includes the process


*Note to integrators*

The two ecucfgdsl files ``ARADIAGD.ecucfgdsl`` and ``LIBARADIAG.ecucfgdsl`` are delivered with the adaptive tooling.

Process Configuration
"""""""""""""""""""""

At startup, the Diagnostic Manager daemon loads its configuration from the ``aradiagd__<swcl_name>_flatcfg.bin`` file.  The applications using the ara::diag library load their configuration for the ara::diag library from ``libaradiag_<process_name>_<swcl_name>_flatcfg.bin`` file.
The path to these .bin files is made available by setting the ``ECUCFG_ENV_VAR_ROOTFOLDER`` environment variable for the process in its Execution Manifest.

Flow diagram of the flatcfg generation

.. uml:: flatcfg.plantuml

.. _sect:diag_app_handler:

Application Handler
^^^^^^^^^^^^^^^^^^^

Once the Diagnostic Identifier has been defined in the DEXT (and the
DEXT processed to FLATCFG) it is available for use within the
Adaptive Application.

The application interface to Diagnostic Management uses two core
concepts; handler classes and InstanceSpecifiers.

An Adaptive Application defines a Diagnostic **handler class** using a
Diagnostic Management API class as the base. The base class provides
utility methods, to start and stop the handler, “notifier” call-back
methods that are invoked by Diagnostic Management and pure virtual
methods that define the signature of method implementations required in
the derived class. As an example, the following code fragment defines a
new handler class using the Diagnostic Management API :ref:`GenericDataIdentifier<ara::diag::GenericDataIdentifier>` class as the base:

.. code-block::

   #include <ara/diag/generic_data_identifier.h>

   class MyDID : public ara::diag::GenericDataIdentifier

   public: MyDID( ara::core::InstanceSpecifier is );

   // Define implementations of virtual methods

   ;

The API :ref:`GenericDataIdentifier<SWS_DM_00634.ara::diag::GenericDataIdentifier::GenericDataIdentifier>` constructor (and hence also the constructor for the derived class)
takes an InstanceSpecifier as a parameter. The InstanceSpecifier is constructed from the **shortName** of the Adaptive
SWC’s **PortPrototype** as this information is known to the application designer. The
created InstanceSpecifier is passed to the Diagnostic Management API when constructing the
derived handler class. Extending the above example, the following code
fragment instantiates the handler passing the InstanceSpecifier created using the port **shortName** :

.. code-block::

   MyDID did( InstanceSpecifier( "portname" ) );

Adaptive Applications create ports categorized by different diagnostic
interfaces to support various Diagnostic functionality including data
access, monitoring, operation cycles, data transfer and diagnostic
routine control etc.

Build System
^^^^^^^^^^^^

As a component of xAAP, the implementation of Diagnostic Management is subject to dependencies on other Functional Clusters including Execution
Management, Communication Management and Log and Trace. In particular, as with any other process started by Execution Management, the ``DiagnosticManager`` interacts
with Execution Management ( ara::exec ).

All the dependencies of Diagnostic Manager integrated using the CMake environment by the CMake package ``dia-diagnostic-manager`` :

.. code-block::

   find_package(dia-diagnostic-manager REQUIRED)

The ``dia-diagnostic-manager`` CMake package includes the xAAP library ``rb-diag``. The library is provided as a
CMake target ``rb-diag``, within the package and must be linked into your Diagnostic Adaptive Application as a target link library.

.. image:: images/scr_rb-diag_target_library.png
   :align: center


.. _sect:migration_json_to_flatcfg:

Migration of configuration with Json file
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The custom configuration such as TCP/DoIP settings, Thread attributes, specific Timeout values, etc. which were configured in ``dm_config.json``,
have been migrated to flatcfg file together with Diagnostic Extract information. The details of migration for each parameter are described in this section.

Attributes of DoIpInstantiation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The following DoIpInstantiation attributes are migrated from ``dm_config.json`` parameters:

.. list-table:: DoIpInstantiation attributes
   :widths: 25 50 25 25
   :header-rows: 1

   * - Attribute
     - Description
     - Default Value
     - Migrated dm_config.json element
   * - doIpProtocolVersion
     - Two protocol versions are currently supported: 0x02 for ISO 13400-2:2012 and 0x03 for ISO 13400-2:2019.

       If the protocol version is unset, incorrect (not 0x02 or 0x03), the default 0x03 is used.
     - 0x03U
     - DoIp.DoIpProtocolVersion
   * - ethernetName
     - Ethernet Name of the target ECU.

       Note: It is mandatory to explicitly define EthernetName in flatcfg as there's no default value.
     - none
     - DoIp.EthernetName
   * - oemSpecificRoutingActivationResponseBytesUsed
     - We will use 13 bytes if this is true and 9 bytes otherwise for response
       message of RoutingActivation.
     - false
     - DoIp.OemSpecificRoutingActivationResponseBytesUsed
   * - vin
     - Vehicle Identification Number.
       Its length is 17 bytes.
     - "00000000000000000"
     - DoIp.Vin
   * - tcpBufferSize
     - It is maximum TCP buffer size of DoIP messages.
     - 131072U
     - DoIp.Server.TcpBufferSize
   * - logicalAddress
     - Logical address of the DoIP entity, which is used for VehicleAnnouncement and RoutingActivation responses.
     - none
     - DoIp.DoIpSaLocal
   * - eid
     - Entity Identification, usually corresponds to the MAC address.
       Its length is 6 bytes.
     - "000000000000"
     - DoIp.Eid
   * - gid
     - Group Identification.
       Its length is 6 bytes.
     - "000000000000"
     - DoIp.Gid
   * - maxRequestBytes
     - It is the maximum size of TCP DoIP messages, excluding header bytes, that can be accepted

       by the diagnostic server. This maximum size is applied to both, request and response messages.

       The value is in byte with upper limit at 4294967296U (4GB).
     - none
     - DoIp.Server.TcpMaxMessageSize

************************************************************************************************************


Attributes of SDG DoIpInstantiation.GenericTpConnection
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The following SDG DoIpInstantiation.GenericTpConnection attributes are migrated from ``dm_config.json`` parameters:

.. list-table:: SDG DoIpInstantiation.GenericTpConnection attributes
   :widths: 25 50 25 25
   :header-rows: 1

   * - Attribute
     - Description
     - Default Value
     - Migrated dm_config.json element
   * - sourceAddress
     - Several simultaneously connected clients to one server can be differentiated
       by an individual source address.
     - none
     - DoIp.Server.TesterSaToTesterCfg.TesterSa
   * - priority
     - The priority of this tester (lower numeric value represents higher priority).
     - 0U
     - DoIp.Server.TesterSaToTesterCfg.Priority
   * - numEchoBytesDiagAckNack
     - Minimum number of bytes which are sent back to the tester from the original
       diagnostic message which is currently being ACK / NACK.
     - 20U
     - DoIp.Server.TesterSaToTesterCfg.NumEchoBytesDiagAckNack

************************************************************************************************************


Attributes of SDG DoIpInstantiation.DoIpServerThread
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The following SDG DoIpInstantiation.DoIpServerThread attributes are migrated from ``dm_config.json`` parameters:

.. list-table:: SDG DoIpInstantiation.DoIpServerThread attributes
   :widths: 25 50 25 25
   :header-rows: 1

   * - Attribute
     - Description
     - Default Value
     - Migrated dm_config.json element
   * - priority
     - Priority of the created thread. A higher value is considered as higher priority and vice versa.

       NOTE: The allowed priority range is dependent on the relative scheduler algorithm and on the operating system.
     - none
     - DoIp.Server.Thread.Priority
   * - scheduler
     - Scheduler algorithm for the created thread (0:SCHED_OTHER, 1:SCHED_FIFO, 2:SCHED_RR).
     - none
     - DoIp.Server.Thread.Scheduler
   * - stackSize
     - Stack size for the created thread.
     -
     - DoIp.Server.Thread.StackSize

************************************************************************************************************


Attributes of DoIpNetworkConfiguration
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The following DoIpNetworkConfiguration attributes are migrated from ``dm_config.json`` parameters:

.. list-table:: DoIpNetworkConfiguration attributes
   :widths: 25 50 25 25
   :header-rows: 1

   * - Attribute
     - Description
     - Default Value
     - Migrated dm_config.json element
   * - vehicleIdentificationSyncStatus
     - We will use 33 bytes if this is true and 32 bytes otherwise for vehicle
       announcement message.
     - none
     - DoIp.GidVinStatusByteUsed
   * - vehicleAnnouncementInterval
     - This timing parameter specifies the time between the vehicle announcement messages

       that are sent by the DoIP entities after a valid IP address has been configured.

       This value is in second.
     - 0.5
     - DoIp.Server.VehicleAnnouncementInterval
   * - vehicleAnnouncementCount
     - This parameter specifies the number of vehicle announcement messages, which are sent by

       the DoIP entity, after the configuration of a valid IP address.
     - 3U
     - DoIp.Server.VehicleAnnouncementRepetition
   * - tcpAliveCheckResponseTimeout
     - This timeout specifies the maximum time that a DoIP entity waits for an alive

       check response after having written an alive check request on the TCP DATA

       socket. Thus, the timer elapses if the underlying TCP stack is unable to deliver

       the alive check request message. (Unit: second).
     - 0.5
     - DoIp.Server.AliveCheckResponseTimeout
   * - tcpGeneralInactivityTime
     - This timeout specifies the maximum time of inactivity on a TCP DATA socket (no data

       received or sent) before it is closed by the DoIP entity. The value is in second.
     - 300.0
     - DoIp.Server.GeneralInactivityTime
   * - tcpInitialInactivityTime
     - This timeout specifies the maximum time of inactivity directly after a TCP DATA

       socket is established. After the specified time without routing activation, the

       TCP DATA socket is closed by the DoIP entity. The value is in second.
     - 2.0
     - DoIp.Server.InitialInactivityTime
   * - maxInitialVehicleAnnouncementTime
     - This timing parameter specifies the initial time that a DoIP entity waits until it

       responds to a vehicle identification request and the time that a DoIP entity waits

       until it transmits a vehicle announcement message after a valid IP address is

       configured. The value of this timing parameter shall be determined randomly between

       the minimum and the maximum value. The value is in second.
     - none
     - DoIp.Server.InitialVehicleAnnouncementTime

************************************************************************************************************


Attributes of MachineDesign.EthernetCommunicationConnector.ApApplicationEndpoints.TpConfiguration.TpPort
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The following MachineDesign.EthernetCommunicationConnector.ApApplicationEndpoints.TpConfiguration.TpPort attributes are migrated from ``dm_config.json`` parameters:

.. list-table:: MachineDesign.EthernetCommunicationConnector.ApApplicationEndpoints.TpConfiguration.TpPort attributes
   :widths: 25 50 25 25
   :header-rows: 1

   * - Attribute
     - Description
     - Default Value
     - Migrated dm_config.json element
   * - portNumber
     - DoIP UDP port or TCP port for unsecure communication.
     - 0U
     - DoIp.Port

************************************************************************************************************


Attributes of DoIpRequestConfiguration
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The following DoIpRequestConfiguration attributes are migrated from ``dm_config.json`` parameters:

.. list-table:: DoIpRequestConfiguration attributes
   :widths: 25 50 25 25
   :header-rows: 1

   * - Attribute
     - Description
     - Default Value
     - Migrated dm_config.json element
   * - startAddress
     - Source Address of Target.
     - none
     - DoIp.Server.RouteNumberToRouteTarget.TargetSa

************************************************************************************************************


Attributes of DiagnosticContributionSet
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The following DiagnosticContributionSet attributes are migrated from ``dm_config.json`` parameters:

.. list-table:: DiagnosticContributionSet attributes
   :widths: 25 50 25 25
   :header-rows: 1

   * - Attribute
     - Description
     - Default Value
     - Migrated dm_config.json element
   * - validationTimeout
     - Specific timeout for request validation handling. If the validation process reaches this

       maximum time, Diagnostic Management will return negative response DIA_E_GENERAL_REJECT

       to tester without further processing. (Unit: second).
     - 0.6
     - Uds.MaxTimeValidationAndConfirmation
   * - confirmationTimeout
     - Specific timeout for Diagnostic Management to wait for a confirmation notification

       after a response is sent. If the timeout is reached, Diagnostic Management will abort

       the waiting and return to a ready state for receiving new request. (Unit: second).
     - 0.6
     - Uds.MaxTimeWaitConfAndQuit
   * - udsServiceProcessingTimeout
     - Specific timeout value for service handler processing. If processing time reaches

       this maximum value, Diagnostic Management will cancel the current request handling and

       send negative response DIA_E_GENERAL_REJECT to tester. (Unit: second).

       NOTE: In case DEXT attribute **maxNumberOfRequestCorrectlyReceivedResponsePending** is configured

       larger than 0xFF, means infinite response pending, then Diagnostic Management will invalidate

       this **udsServiceProcessingTimeout**.
     - 4000000.0
     - Uds.ServiceHandler.MaxProcessingTime
   * - maxConversations
     - Maximum number of diagnostic Conversations supported by the Diagnostic Server Instance
     - 1U
     -

************************************************************************************************************


Attributes of SDG DiagnosticContributionSet.UdsConversationManagerThread
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The following SDG DiagnosticContributionSet.UdsConversationManagerThread attributes are migrated from ``dm_config.json`` parameters:

.. list-table:: SDG DiagnosticContributionSet.UdsConversationManagerThread attributes
   :widths: 25 50 25 25
   :header-rows: 1

   * - Attribute
     - Description
     - Default Value
     - Migrated dm_config.json element
   * - priority
     - Priority of the created thread. A higher value is considered as higher priority and vice versa.

       NOTE: The allowed priority range is dependent on the relative scheduler algorithm and the operating system.
     - none
     - Uds.ConversationManager.Thread.Priority
   * - scheduler
     - Scheduler algorithm for the created thread (0:SCHED_OTHER, 1:SCHED_FIFO, 2:SCHED_RR).
     - none
     - Uds.ConversationManager.Thread.Scheduler
   * - stackSize
     - Stack size for the created thread.
     -
     - Uds.ConversationManager.Thread.StackSize

************************************************************************************************************


Attributes of SDG DiagnosticContributionSet.UdsEngineThread
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The following SDG DiagnosticContributionSet.UdsEngineThread attributes are migrated from ``dm_config.json`` parameters:

.. list-table:: SDG DiagnosticContributionSet.UdsEngineThread attributes
   :widths: 25 50 25 25
   :header-rows: 1

   * - Attribute
     - Description
     - Default Value
     - Migrated dm_config.json element
   * - priority
     - Priority of the created thread. A higher value is considered as higher priority and vice versa.

       NOTE: The allowed priority range is dependent on the relative scheduler algorithm and the operating system.
     - none
     - Uds.Engine.Thread.Priority
   * - scheduler
     - Scheduler algorithm for the created thread (0:SCHED_OTHER, 1:SCHED_FIFO, 2:SCHED_RR).
     - none
     - Uds.Engine.Thread.Scheduler
   * - stackSize
     - Stack size for the created thread.
     -
     - Uds.Engine.Thread.StackSize

************************************************************************************************************


Attributes of SDG DiagnosticContributionSet.uCoreTimerThread
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The following SDG DiagnosticContributionSet.uCoreTimerThread attributes are migrated from ``dm_config.json`` parameters:

.. list-table:: SDG DiagnosticContributionSet.uCoreTimerThread attributes
   :widths: 25 50 25 25
   :header-rows: 1

   * - Attribute
     - Description
     - Default Value
     - Migrated dm_config.json element
   * - priority
     - Priority of the created thread. A higher value is considered as higher priority and vice versa.

       NOTE: The allowed priority range is dependent on the relative scheduler algorithm and the operating system.
     - none
     - uCore.Timer.Thread.Priority
   * - scheduler
     - Scheduler algorithm for the created thread (0:SCHED_OTHER, 1:SCHED_FIFO, 2:SCHED_RR).
     - none
     - uCore.Timer.Thread.Scheduler
   * - stackSize
     - Stack size for the created thread.
     -
     - uCore.Timer.Thread.StackSize

************************************************************************************************************


Others
^^^^^^
The remaining ``dm_config.json`` parameters which are not mapped to AUTOSAR elements will be generated as following:

.. list-table:: Generated parameters
   :widths: 25 50 25
   :header-rows: 1

   * - Name
     - Description
     - Generated value
   * - DoIp.BusNumberEthernet
     - It specifies the number of the ethernet bus.
     - Not used in VRTE. Can be set to 0U by default.
   * - DoIp.RouteNumberLocal
     - Local routing number.
     - Not used in VRTE. Can be set to 0U by default.
   * - DoIp.Server.UdpBufferSize
     - It is the maximum UDP buffer size of DoIP messages.
     - Not necessary to configure. Can be set to 128U by default.
   * - DoIp.Server.RouteNumberToRouteTarget.RouteNumber
     - Route number
     - Not used in VRTE. Can be set to 0U by default.
   * - DoIp.Server.TargetSaToRoutingActivationTarget
     - TargetSaToRoutingActivationTarget configuration
     - Can be generated in using the configuration from RouteNumberToRouteTarget.
   * - DoIp.Server.TesterSaToRouteNumber
     - TesterSaToRouteNumber configuration
     - Can be generated in using the configuration from TesterSaToTesterCfg.