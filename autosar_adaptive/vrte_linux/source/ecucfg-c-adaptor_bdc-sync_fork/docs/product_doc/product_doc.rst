#####################
Product Documentation
#####################

************
Introduction
************

The log-cfg-adaptor module is a non-AUTOSAR component, that exposes C-style wrapper interfaces around flatcfg for DLT Daemon.
Since DLT is a pure C implementation, it was necessary to introduce this module for seamless integration of central ECU configuration.

***********
Interaction
***********

.. uml:: ../detailed_design/flatcfg_open_sequence.puml
   :caption: Sequence Diagram: Runtime interaction with log-cfg-adaptor while initialization

.. uml:: ../detailed_design/flatcfg_load_sequence.puml
   :caption: Sequence Diagram: Runtime interaction with log-cfg-adaptor while loading configuration

.. uml:: ../detailed_design/flatcfg_unload_sequence.puml
   :caption: Sequence Diagram: Runtime interaction with log-cfg-adaptor while unloading configuration

*******
Updates
*******

AR21-11 Model changes
=====================
.. list-table:: Model changes
   :widths: 15 5 5 50
   :header-rows: 1

   * - Change Description
     - WI Reference
     - Status
     - Comments
   * - DltCfgLogChannel removed, it is replaced by LogCfgLogSink
     - --
     - New
     - Not all attributes of DltCfgLogChannel are moved to LogCfgLogSink, see other rows for location of other attributes. LogCfgLogSink is no longer aggregated by LogAndTraceInstantiation. A new default package has to be defined.
   * - DltLogChannelToProcessMapping removed
     - --
     - New
     - It is not needed anymore, since library use-case is out-of-scope for the adaptor module (flatcfg used directly in ara-log)
   * - LogTraceLogModeEnum removed
     - --
     - New
     - Replaced by CATEGORY value in LogCfgLogSink (see TPS_MANI_03283)
   * - buffer_output will not exist in LogCfgLogSink
     - --
     - New
     - Buffer output is not needed
   * - logChannelId will not be added in LogCfgLogSink
     - --
     - New
     - LogChannelId is not needed currently
   * - Log mode is refactored
     - --
     - New
     - Log Mode is renamed to Log Category, additional mode/category is added: dlt mode. This mode isn't applicable now, but for used later.
   * - session ID support and session ID is removed
     - --
     - New
     - session id is removed since it is not used.
   * - log_cfg_load_lib will not be supported
     - --
     - New
     - library mode was previously used by ara-log. (Since AR21-11, ara-log directly uses flatcfg instead of log-cfg-adaptor)
   * - LOGFlatBuffer has only one DaemonConfig
     - --
     - New
     - This will simplify the model of DaemonConfig, since all DltSinkDaemon existing in LOGFlatBuffer will belongs to the DaemonConfig.
