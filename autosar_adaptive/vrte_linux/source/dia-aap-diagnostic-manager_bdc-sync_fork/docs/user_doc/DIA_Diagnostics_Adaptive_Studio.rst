..
   (c) 2021 Robert Bosch GmbH. All rights reserved.

.. _sect:diag_adaptiveeditor_integration:

Workflow
^^^^^^^^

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

- PER Configuration
   - Diagnostic Manager uses the ara::per to manage the Event Memory. The ara::per interface definition as well as its port instantiation is provided in the conan package of ``dia-diagnostic-manager``. Integrators have to create an ara::per deployment configuration.
   - Use the Adaptive Studio Persistency Deployments Creation Wizard to map Persistency Interface

- Configuration of DoIP
   - Apart from the configuration done in DEXT, the Diagnostic Manager has some custom configuration required for configuring the DoIP TP. This is done in the dm_config.json file. A sample of this file is delivered in the conan package of ``dia-diagnostic-manager``.
   - Edit dm_config.json file for TCP/DoIP settings. (Section :ref:`sect:doip_config`)

- EcuCfg flatbuffers files generation
   - Use Adaptive Studio or ``vrte_fs`` cli tool to generate flatbuffers schemas (.fbs) and flatbuffer data files (.json) from Diagnostic Configuration arxmls. Then use ``flatc`` compiler to generate Flatbuffers (.bin) files from generated .fbs and .json for deployment to the Target ECU. (Section :ref:`sect:config_gen`)

- Application Handler
   - Implement the Adaptive Application handler for the diagnostic element, by sub-classing the relevant API class (Section :ref:`sect:diag_app_handler`).

- Build System
   - Build Diagnostic applications by cmake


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

And to execute rb-dm, following Arguments and Environment Variables should be configured

Arguments:

.. code-block::

   -c /opt/vrte/dia-diagnostic-manager/etc/dm_config.bin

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

To start the mapping, click on the ``Create Diagnostic Service Data identifier Port Mapping`` button in the DEXT Editor.

.. image:: images/scr_map_services.png

In the Diagnostic Mapping table, select the elements that have been created in the previous steps; **DiagnosticDataIdentifier** , **ProcessDesign** and **Port Prototype** .


.. _sect:dext_validations:

Validations
"""""""""""

Adaptive Studio supports validation of the DEXT configuration. To execute the
validations, right click on the project name and select ( **VRTE Validations** :math:`\rightarrow` **DEXT Validation** ).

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

.. _sect:doip_config:

Configuration of DoIP
^^^^^^^^^^^^^^^^^^^^^

The xAAP Diagnostic Manager process is configured using an flatcfg file that
defines the diagnostic configuration and an additional **configuration file** that specifies
settings that are independent of the Diagnostic Extract information, for
example, the main TCP/DoIP settings.
It can be changed in the file 'dm_config.json'.

.. note::

   The JSON file must be configured correctly for your Target ECU. For
   example, setting ``EthernetName`` in accordance with your Ethernet
   target device name. In examples the device ``eth0`` is used by
   default but this should be verified as appropriate before use on a
   target device.

.. _sect:config_gen:

EcuCfg flatbuffers files generation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

xAAP Diagnostic Management uses an flatbuffers
based diagnostic configuration. The run-time Diagnostic Management
process loads the configuration from a deployed data file "aradiagd__<swcl_name>_flatcfg.bin" during process startup.

FLATCFG configuration is used by multiple xAAP Functional Clusters and as with
all such files the aradiagd__<swcl_name>_flatcfg.bin flatcfg configuration file(s) can be created either
interactively using Adaptive Studio or at build time by the command-line vrte_fs tool and flatc compiler. In either
case the generated FLATCFG configuration file must be deployed to the
Target ECU folder /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/
(see Figure :ref:`diagnostic_workflow <diagnostic_workflow>`)

First, generate flatbuffers schema files with extension .fbs and flatbuffer json data files with extension .json by using either the command-line tool or Adaptive Studio.
The .fbs files and the json files are then provided as input to the *flatc* compiler to obtain the header and the binary files.

.. figure:: images/AR2111_dext_processing_workflow.png
   :alt: Deriving run-time configuration (ECUCFG) from DEXT
   :name: diagnostic_workflow

For dm_config.json, the schema file 'DmConfig.fbs' is provided. A binary configuraton file 'dm_config.bin' can be generated with the flatc tool using that schema file.

.. code-block::

   flatc --binary DmConfig.fbs dm_config.json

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
