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

   If the watchdog is triggered within the main thread of PHM daemon once per cycle, than the watchdog timeout must be
   equal to or greater than the configured cycle time. If this is not the case,
   a warning should be logged and initialization fails.

   Rationale: Detect non-obvious watchdog configuration issues early.

.. des_dec:: Watchdog Configuration Interface
   :id: DD_WATCHDOG_CONFIGURATION_INTERFACE
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_WATCHDOG

   The watchdog implementation relies upon a factory interface for watchdog device configurations.

   Rationale: Easily add different ways of watchdog device configuration in the future.

.. des_dec:: Watchdog Interface functionality bundled in dedicated library
   :id: DD_WATCHDOG_DEDICATED_LIBRARY_FOR_WATCHDOG_INTERFACE
   :status: draft
   :relates_to: SC_BOSCH_VRTE_SAF_WATCHDOG

   The whole functionality of the Watchdog, also known as Watchdog Interface, shall be packaged in a dedicated shared
   library.

   Rationale: A shared library can be used by more than one executable.

.. des_dec:: Watchdog Interface library is always linked
   :id: DD_WATCHDOG_DEDICATED_LIBRARY_ALWAYS_LINKED
   :status: draft
   :relates_to: SC_BOSCH_VRTE_SAF_WATCHDOG, SB_EXE_RB-PHMD

   The Watchdog Interface library shall always linked to the PHM daemon.

   Rationale: Neither additional PHM binary variant is needed nor dynamically loaded library
   mechanism has to be supported by PHM to load the library on demand.

.. des_dec:: PHM daemon is abstracted from watchdog devices
   :id: DD_WATCHDOG_ABSTRACT_DAEMON_FROM_WATCHDOG
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_DAEMON, SC_BOSCH_VRTE_SAF_WATCHDOG

   The PHM daemon shall be completely abstracted from watchdog devices and configuration.
   Only the Watchdog Interface is aware of watchdog configurations.

   Rationale: PHM daemon is independent of the used watchdogs.
   That means the Watchdog Interface has the complete "knowhow" which watchdog devices are configured
   and how to interact with them.

.. des_dec:: watchdog-init calls enable interface when EM is started too late
   :id: DD_WATCHDOG_WATCHDOGINIT_CALLS_ENABLE
   :status: draft

   The binary "watchdog-init" shall call the "enable" interface of the Watchdog Interface if at least
   one configured watchdog device has to be enabled before EM is started.

   Rationale: PHM daemon is running after EM is started. Therefore a separate binary is necessary if
   the watchdog devices are not already enabled before OS is started. As resource manager and
   Linux kernel device driver are not part of xAAP we cannot assume that it will setup or enable
   the watchdogs nor it can read, evaluate and apply xAAP watchdog configuration.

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
