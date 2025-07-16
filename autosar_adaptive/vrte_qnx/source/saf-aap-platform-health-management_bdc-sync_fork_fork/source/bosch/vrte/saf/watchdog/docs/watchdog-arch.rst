########
Watchdog
########

.. sw_comp:: Watchdog
   :id: SC_BOSCH_VRTE_SAF_WATCHDOG
   :status: accepted

   The software component 'Watchdog' implements the connection to a watchdog device.
   Once enabled, the watchdog device needs to be petted repeatedly within a configured time
   interval to keep the system alive. In case of an error, either the watchdog timer expires when it is
   not petted anymore or the watchdog is directly fired, leading to a system reset.

   The software component contains the watchdog configuration as well as the interaction with a watchdog device.
   A configuration interface class allows to provide an implementation for retrieving the watchdog configuration.
   The watchdog device interaction is implemented according to the Linux Watchdog API description which is
   also valid for QNX.

   .. uml:: watchdog.puml

   **Provided Interface**:

   - :cpp:class:`bosch::vrte::saf::watchdog::IWatchdogIf`
   - :cpp:class:`bosch::vrte::saf::watchdog::WatchdogImpl`
   - :cpp:class:`bosch::vrte::saf::watchdog::IDeviceConfigFactory`

   **Detailed Design**:

   - :cpp:class:`bosch::vrte::saf::watchdog::IWatchdogIf`
   - :cpp:class:`bosch::vrte::saf::watchdog::WatchdogImpl`
   - :cpp:class:`bosch::vrte::saf::watchdog::IDeviceConfigFactory`
   - :cpp:class:`bosch::vrte::saf::watchdog::DeviceIf`


   The interaction with the Watchdog component works as follows:

   .. _seq-watchdog-servicing:

   Interaction in case of normal operation
   """"""""""""""""""""""""""""""""""""""""

   .. uml:: wdg_library_sequence.puml

   .. _seq-watchdog-validation:

   Validation of device configurations
   """""""""""""""""""""""""""""""""""

   .. uml:: wdg_library_sequence_validation.puml

   .. _seq-watchdog-firing:

   Interaction that leads to watchdog firing
   """"""""""""""""""""""""""""""""""""""""""

   .. uml:: wdg_library_sequence_wdg_reaction.puml

****************
Design Decisions
****************

.. des_dec:: Watchdog triggered in main thread
   :id: DD_WATCHDOG_MAIN_THREAD
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_WATCHDOG

   The watchdog is triggered in the main thread of the PHM daemon.
   This constraints the configurable watchdog timeouts to be greater or equal to the PHM daemon cycle time.

   Rationale: Usage of a separate thread leads to a more complex implementation.
   The additional watchdog triggers that would be possible because of that
   (i.e. more frequent than once per cycle) provide little value.

.. des_dec:: Watchdog timeout validation against cycle time
   :id: DD_WATCHDOG_CYCLE_TIME_VALIDATION
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_WATCHDOG

   If the watchdog is triggered within the main thread of PHM daemon once per cycle, then the watchdog timeout must be
   equal to or greater than the configured cycle time. If this is not the case,
   a tool warning should be logged (see constraint VRTE_FS_0127) and initialization fails. The warning is not expected 
   in embedded software implementation.

   Rationale: Detect non-obvious watchdog configuration issues early.

.. des_dec:: Watchdog Configuration Interface
   :id: DD_WATCHDOG_CONFIGURATION_INTERFACE
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_WATCHDOG

   The watchdog implementation relies upon a factory pattern interface for watchdog device configurations.

   Rationale: Easily add different ways of watchdog device configuration in the future.

.. des_dec:: PHM daemon is abstracted from watchdog devices
   :id: DD_WATCHDOG_ABSTRACT_DAEMON_FROM_WATCHDOG
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_DAEMON, SC_BOSCH_VRTE_SAF_WATCHDOG

   The PHM daemon shall be completely abstracted from watchdog devices and configuration.
   Only the Watchdog Interface is aware of watchdog configurations.

   Rationale: PHM daemon is independent of the used watchdogs.
   That means the Watchdog Interface has the complete "knowhow" which watchdog devices are configured
   and how to interact with them.

.. des_dec:: Compatibility to Linux watchdog drivers APIs
   :id: DD_WATCHDOG_LINUX_API_COMPATIBILITY
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_WATCHDOG

   Problem: How shall PHM daemon interface with the HW watchdog device driver?

   Solution alternatives:

   1. Define a proprietary PHM Daemon watchdog interface and force users of xAAP to implement a custom watchdog hardware driver.
   2. Reuse the available Linux Watchdog API for compatibility to existing Linux Watchdog drivers

   Solution alternative 2 is selected, since the Linux Watchdog API provides all required functionality (for kicker watchdog only) and has better
   interoperability with existing watchdog drivers.


**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_BOSCH_VRTE_SAF_WATCHDOG" in satisfied_by
   :style: table
   :columns: id;content

*********
Tested by
*********

.. needtable::
   :filter: type == "test_spec" and "SC_BOSCH_VRTE_SAF_WATCHDOG" in tests
   :style: table
   :columns: id;status
