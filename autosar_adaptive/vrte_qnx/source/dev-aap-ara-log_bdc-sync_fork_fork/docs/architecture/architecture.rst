#####################
Software Architecture
#####################

.. needflow:: Architectural Overview
    :filter: is_need and (type == "sw_bin" or type == "pub_if" or type == "sw_comp")
    :link_types: includes
    :show_link_names:
    :scale: 60%
    :config: lefttoright


****************************************
OSS Usage - Architecture Decision Record
****************************************

The AUTOSAR Adaptive standard specifies the LOG service APIs, but abstracts away the backend service process as "LT backend".
Since this leaves the door open for interpretation as an implementation-detail, the LOG cluster nonetheless needs a Logging
Backend process to collect all generated log messages and transfer them to file/remote client destinations.

We currently we have three options:

- OSS COVESA DLT implementation
- Existing DLT implementation from other project, e.g., Autosar Classic
- DLT Reimplementation

In comparison with others, using the COVESA DLT implementation was identified as the best option because of its:

- Low maintenance cost in terms of engineering effort
- Early market availability, while fulfilling all Adaptive Autosar requirements

.. hint::
   A more detailed overview on the Decision Analysis can be found in the vrte-subsystem repository, as part of the recorded
   `architectural decisions <https://dev.azure.com/bosch-denso-common/VRTE-SystemArchitecture/_git/vrte-sw-subsystem-joint-platform?path=/docs/product-arc/09_architectural_decisions/2020_01_DecisionLoggingBackend>`_.


********
Binaries
********

librb-aralog-core.so
====================

.. sw_bin:: librb-aralog-core.so
    :id: SB_LOG-FRAMEWORK-CORE
    :status: accepted
    :safety_level: ASIL-B
    :bin_type: dynamic_lib
    :includes: SC_LOG_CORE,
               SC_LOG_CONFIG,
               SC_LOG_MSG_PARSER,
               SC_LOG_MSG_HANDLER,
               SC_LOG_DLT_MGR

    Description
    ===========

    | :need:`SB_LOG-FRAMEWORK-CORE` denotes the Log&Trace Core library, which provides the core functionality of the logging
      framework that is ideally not subject to change with AUTOSAR Adaptive version updates.
    |
    | It implements the AUTOSAR DLT Protocol and is used by applications as a transient dependency via :need:`SB_LOG-FRAMEWORK-IF`.

    Composition
    ===========

    .. needflow::
        :filter: ('SB_LOG-FRAMEWORK-CORE' in id) or ('SB_LOG-FRAMEWORK-CORE' in includes_back) and (type == "sw_bin" or type == "sw_comp")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

    Provided Interfaces
    ===================

    .. needflow::
        :filter: (('SB_LOG-FRAMEWORK-CORE' in id) or ('SB_LOG-FRAMEWORK-CORE' in includes_back)) and (type == "sw_bin" or type == "pub_if")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

    Required Interfaces
    ===================

    .. uml:: diagrams/dependencies/interface-dependencies-corelib.puml
        :align: center
        :scale: 80%

    Dynamic Behavior
    ================

    .. uml:: diagrams/sw-binaries/log-core-interaction.puml
        :align: center
        :scale: 80%


librb-aralog-if.so
==================

.. sw_bin:: librb-aralog-if.so
    :id: SB_LOG-FRAMEWORK-IF
    :status: accepted
    :safety_level: ASIL-B
    :bin_type: dynamic_lib
    :includes: SB_LOG-FRAMEWORK-CORE,
               SC_LOG_ADAPTER_R21-11,
               PUB_ARA_LOG_LOGGER,
               PUB_ARA_LOG_LOGGING,
               PUB_ARA_LOG_LOGSTREAM,
               PUB_ARA_LOG_SYNC

    Description
    ===========

    | :need:`SB_LOG-FRAMEWORK-IF` denotes the Log&Trace Interface library, which provides the APIs as specified by the AUTOSAR Adaptive
      standard R21-11 to consumers of the logging service.
    |
    | Internally, due to the implementation of :need:`DD_LOG_ADAPTER`, the interface library pulls in :need:`SB_LOG-FRAMEWORK-CORE`
      as a direct dependency to access the implementation of the interfaces it provides.

    Composition
    ===========

    .. needflow::
        :filter: ('SB_LOG-FRAMEWORK-IF' in id) or ('SB_LOG-FRAMEWORK-IF' in includes_back) and (type == "sw_bin" or type == "sw_comp")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

    Provided Interfaces
    ===================

    .. needflow::
        :filter: (('SB_LOG-FRAMEWORK-IF' in id) or ('SB_LOG-FRAMEWORK-IF' in includes_back)) and (type == "sw_bin" or type == "pub_if")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

    Required Interfaces
    ===================

    .. uml:: diagrams/dependencies/interface-dependencies-ifacelib.puml
        :align: center
        :scale: 80%

    Static Class View
    =================

    .. uml:: ../detailed_design/diagrams/cd_core_public_apis.puml

    .. TODO: Dynamic behavior of public APIs not modelled, refer to the guidelines in the process-work-instructions DataModel FC-Level templates


LOG Libraries - Overview
========================

.. image:: images/librb-aralog-overview.drawio.png

Please note that ``IF_LOG_IPC`` and ``IF_IMPL`` are internal implementation details that are depicted in the picture
for the sake of clarity, and are not actual modelled SW elements.

.. note::
    Since all of the SW Binaries modelled henceforth are from Open Source Software - they only have Descriptions and
    Dynamic Behavior modelled, omitting information regarding Provided/Required interfaces.


DLT-Daemon
==========

.. sw_bin:: rb-dltd
    :id: SB_LOG-DLT-DAEMON
    :status: accepted
    :safety_level: QM
    :bin_type: executable
    :includes: SC_LOG_DLT_MGR

    Description
    ===========

    | :need:`SB_LOG-DLT-DAEMON` is the Log & Trace backend daemon process. It collects and buffers log messages from one
      or more users of the LOG service running on the ECU and forwards them to either DLT client applications (or) writes
      the log messages into a file on the target filesystem.
    |
    | The Daemon also accepts control "injection" messages from DLT Clients to modify its own (or) any user application's
      behavior at runtime, by changing the configured ``loglevel`` for each context/Logger instance.

    Dynamic Behavior
    ================

    .. uml:: diagrams/sw-binaries/dlt-daemon-interaction.puml
        :align: center
        :scale: 80%


DLT-Library
===========

.. sw_bin:: librb-dlt.so
    :id: SB_LOG-DLT-LIB
    :status: accepted
    :safety_level: QM
    :bin_type: shared_lib
    :includes: SC_LOG-DLT-LIB

    Description
    ===========

    | :need:`SB_LOG-DLT-LIB` exposes the OSS DLT APIs to **Non-Adaptive** user-applications to create DLT log messages
      and forward them to :need:`SB_LOG-DLT-DAEMON` via the IPC interface.
    |
    | It is required **only** by :need:`SB_LOG-DLT-QNXSYSTEM` and :need:`SB_LOG-DLT-SYSTEM`, and is **NOT** meant to be
      used directly by any AUTOSAR Adaptive Application.

    Dynamic Behavior
    ================

    .. uml:: diagrams/sw-binaries/dlt-library-interaction.puml
        :align: center
        :scale: 80%


DLT-QNX-System
==============

.. sw_bin:: dlt-qnx-system
    :id: SB_LOG-DLT-QNXSYSTEM
    :status: accepted
    :safety_level: QM
    :bin_type: executable
    :includes: SC_LOG-DLT-LIB,
               SC_LOG-DLT-QNXSYSTEM

    Description
    ===========

    | :need:`SB_LOG-DLT-QNXSYSTEM` manages the QNX-specific logging features of the DLT logging solution. It currently
      contains the message forwarder from ``slog2`` to DLT. When launched, this daemon process reads the system logs
      on QNX (from the slog2 buffer) and forwards them to DLT. The prerequisite is that :need:`SB_LOG-DLT-DAEMON` is
      already started and running.
    |
    | :need:`SB_LOG-DLT-QNXSYSTEM` loads by default the configuration file ``dlt-qnx-system.conf``. In order to capture
      all logs via ``slog2``, the syslog needs to forward to slogger2 in ``syslog.conf`` file. To change the log level,
      use the Application ID and Context ID set inside the config file when sending an "injection" command.
    |
    | The ``DLT_INITIAL_LOG_LEVEL`` environment variable can be set during the startup phase (or) a control message can
      be sent from a DLT client application (e.g. dlt-control, DLT Viewer) at runtime, to change the default loglevel.

    Dynamic Behavior
    ================

    .. TODO: Refer to the guidelines in the process-work-instructions DataModel FC-Level templates


DLT-System
==========

.. sw_bin:: dlt-system
    :id: SB_LOG-DLT-SYSTEM
    :status: accepted
    :safety_level: QM
    :bin_type: executable
    :includes: SC_LOG-DLT-LIB,
               SC_LOG-DLT-SYSTEM

    Description
    ===========

    | :need:`SB_LOG-DLT-SYSTEM` manages the Linux-specific logging features of the DLT logging solution. It currently
      contains the message forwarder from ``syslog`` to DLT. When launched, this daemon process reads the system logs
      on Linux (from the syslog buffer) and forwards them to DLT. The prerequisite is that :need:`SB_LOG-DLT-DAEMON` is
      already started and running.
    |
    | :need:`SB_LOG-DLT-SYSTEM` loads by default the configuration file ``dlt-system.conf``. It also supports the forwarding
      of ``Journal`` logs from the Linux system via a configuration parameter in the same file. To change the log level, use
      the Application ID and Context ID set inside the config file when sending an "injection" command.
    |
    | The ``DLT_INITIAL_LOG_LEVEL`` environment variable can be set during the startup phase (or) a control message can
      be sent from a DLT client application (e.g. dlt-control, DLT Viewer) at runtime, to change the default loglevel.

    Dynamic Behavior
    ================

    .. TODO: Refer to the guidelines in the process-work-instructions DataModel FC-Level templates


.. note::
    :need:`SB_LOG-DLT-LIB`, :need:`SB_LOG-DLT-QNXSYSTEM` and :need:`SB_LOG-DLT-SYSTEM` are OSS deliveries. The xAAP Platform
    does not own these components & is **not** responsible for their maintenance. Please refer to the :ref:`DISCLAIMER<product_doc_disclaimer>`
    section in the product documentation for more details.


*************
Configuration
*************

.. config:: log_dltd_<SWCL>_flatcfg.bin
    :id: CFG_LOG_DAEMON
    :status: accepted
    :cfg_type: file
    :realized_by: SC_LOG_CONFIG

    Description
    ===========

    | LOG DLT-Daemon configuration specifying processes and their log-configuration attributes for a single Software
      Cluster, based on the definitions of AUTOSAR TPS_ManifestSpecification.
    |
    | Such a configuration file is generated for every Software Cluster that has at least one application using the logging
      service and is required by :need:`SB_LOG-DLT-DAEMON`, which it parses using the static library ``librb-cfg-adaptor.a``
      that is compiled into it during the build process.
    |
    | No configuration file is required for a Software Cluster that has no applications configured to use the logging service.

    Integration
    ===========

    Please refer to the Configuration section as part of the :ref:`Detailed Design<dd_logcore_config>`.


.. config:: log_<Process>_<SWCL>_flatcfg.bin
    :id: CFG_LOG_PROCESS
    :status: accepted
    :cfg_type: file
    :realized_by: SC_LOG_CONFIG

    Description
    ===========

    | Process-specific log configuration specifying the Application/Context/LogSink instances and their attribute values,
      used inside an application process.
    |
    | This configuration is required by any application that uses :need:`PUB_ARA_LOG_LOGGING` APIs and is read by
      :need:`SB_LOG-FRAMEWORK-CORE` and :need:`SB_LOG-FRAMEWORK-IF` during the Initialization phase, upon invocation
      of the ``ara::core::Initialize()`` call by the user of the Logging service.

    Integration
    ===========

    Please refer to the Configuration section as part of the :ref:`Detailed Design<dd_logcore_config>`.


.. config:: log__<MACHINE>_flatcfg.bin
    :id: CFG_LOG_MACHINE
    :status: accepted
    :cfg_type: file
    :realized_by: SC_LOG_CONFIG

    Description
    ===========

    | LOG application-specific configuration relevant to DLT-Daemon as well, which contains processes and their log-configuration
      attributes for the Adaptive Machine/MachineDesign, based on the definitions of AUTOSAR TPS_ManifestSpecification.
    |
    | Such a configuration file is generated for every Machine/MachineDesign that has at least one application using the logging
      service and is required by :need:`SB_LOG-DLT-DAEMON`, which it parses using the static library ``librb-cfg-adaptor.a`` that
      is compiled into it during the build process.

    Integration
    ===========

    Please refer to the Configuration section as part of the :ref:`Detailed Design<dd_logcore_config>`.


.. config:: dlt.conf
    :id: CFG_DLT
    :status: accepted
    :cfg_type: file
    :realized_by: SC_LOG_CONFIG

    Description
    ===========

    | The configuration file dlt.conf allows to configure the different runtime behaviour of the dlt-daemon. 
    | It is loaded during startup of :need:`SB_LOG-DLT-DAEMON`.

    Integration
    ===========

    Please refer to the Configuration section as part of the :ref:`Detailed Design<dd_logcore_config>`.


.. config:: dlt_logstorage.conf
    :id: CFG_DLT_STR
    :status: accepted
    :cfg_type: file
    :realized_by: SC_LOG_CONFIG

    Description
    ===========

    | The Logstorage configuration file provides options to setup device settings, log filters and storage locations of the log messages.
    | Such a configuration file can be used for :need:`SB_LOG-DLT-DAEMON`.
    | Partially its configuration is replaced by log_dltd_<SWCL>_flatcfg.bin, therefore it becomes optional when starting :need:`SB_LOG-DLT-DAEMON`.

    Integration
    ===========

    Please refer to the Configuration section as part of the :ref:`Detailed Design<dd_logcore_config>`.


.. config:: dlt-system.conf
    :id: CFG_DLT_SYS
    :status: accepted
    :cfg_type: file
    :realized_by: SC_LOG-DLT-SYSTEM

    Description
    ===========

    | The configuration file dlt-system.conf allows to configure the different runtime behaviour of dlt-system. The configuration file is loaded during startup of dlt-system.
    | Dlt-system can load configuration file with the command line option ``-c``.
    | Such a configuration file is used in the Linux system log service and is required by :need:`SB_LOG-DLT-SYSTEM`.

    Integration
    ===========

    Please refer to the Configuration section as part of the :ref:`Detailed Design<dd_logcore_config>`.


.. config:: dlt-qnx-system.conf
    :id: CFG_DLT_QNX_SYS
    :status: accepted
    :cfg_type: file
    :realized_by: SC_LOG-DLT-QNXSYSTEM

    Description
    ===========

    | Specific system log configuration relevant to the Application/Context of QNX system log and QNX slogger2 adapter.
    | Such a configuration file is used in QNX system log service and is required by :need:`SB_LOG-DLT-QNXSYSTEM`.

    Integration
    ===========

    Please refer to the Configuration section as part of the :ref:`Detailed Design<dd_logcore_config>`.


*******************
Software Components
*******************

.. toctree::
   :maxdepth: 1

   sw-components.rst


*****************
Public Interfaces
*****************

.. toctree::
   :maxdepth: 1

   public-interfaces.rst


****************
Design Decisions
****************

.. toctree::
   :maxdepth: 1

   design-decisions.rst
