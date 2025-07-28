..
   (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Changelog
=========


2024-05-06
----------

* Add design decision regaring configuration of maximum number of concurrent sockets.


2024-02-29
----------

* Add information about static and dynamic VIN handling.


2023-05-05
----------

* In DoIpConfig remove entries: :code:`AuthenticationRequired` and :code:`Confirmation_Required`.

* In DoIpConfig renaming of the remaining variable names (CamelCase style): :code:`UDS` → :code:`Uds`.

* In DoIpConfig fix wrong usage of :code:`TargetSa`

   * In section `TesterSaToRouteNumber`

      * `TargetSa` → :code:`TesterSa`

   * In section `TesterSaToTesterCfg`

      * `TargetSa` → `TesterSa`


2023-03-01
----------

* :term:`DoIP` - Configurable protocol version

   * :term:`DoIP` protocol version is configurable for different projects

   * Currently two protocol versions are supported: 0x02 for :term:`ISO` 13400-2:2012 and 0x03 for :term:`ISO` 13400-2:2019

   * In case the protocol version parameter is not configured or a wrong value (neither 0x02 nor 0x03) is provided, then the default protocol version value 0x02 is used


2023-02-23
----------

* FIX: S3 Timer is not stopped at :term:`DoIP` Message Rx Start

* FIX: rxStartOfReception in :term:`DoIP`-Stack is called too late


2022-08-25
----------

* FIX: Provide thread attributes for the timer at creation

   * Thread attributes are set for the DoIP_Timer and dia_Timer thread when creating the timer object

   * The ThreadPriority is set to 30, scheduler SCHED_FIFO is used and the StackSize is set to 49152 Bytes for dia_Thread and to 16384 Bytes for DoIP_Thread.


2022-03-15
----------

* FIX: :term:`DoIP`: Req DoIP-051 :term:`DoIP` entity A_DoIP_Announce_Wait Implementation

   * The DoIP entity sends a delayed vehicle identification response message after reception of a vehicle identification request message

   * The parameter A_DoIP_Announce_Wait time (InitialVehicleAnnouncementTime) is configurable and used before sending Vehicle Announcement Message


2021-07-29
----------

* Removed dependency of the :term:`DoIP` plugin to the engine plugin : Technical Debt Reduction

   * Benefit: The :term:`DoIP` plugin can be started in a minimal system for an incremental startup before the UDS server parts are loaded.